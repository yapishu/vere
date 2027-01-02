// Probe for offline play with a 32-bit noun build. Store no nouns on disk.
// One entry per aligned home address is empty, a copy's event sequence
// (low half), or a reference into the append-only arena (high half).
extern c3_w* u3a_History;
extern c3_w  u3a_Sequence;
extern c3_d  u3a_Copies[2];

#define HIST_BIT 0x80000000u
#define HIST_IDX(r) ((r) & (HIST_BIT - 1))

typedef struct { c3_w root, top; } _hist_version;
typedef struct { u3_noun noun; c3_w ref; } _hist_frame;
typedef struct { c3_d cells, atoms, atom_bytes, fresh; } _hist_counts;

static FILE* _hist_file;
static c3_d _hist_start, _hist_now;
static _hist_frame* _hist_stack;
static size_t _hist_capacity;
static c3_w* _hist_data;
static c3_w _hist_top;
static _hist_version* _hist_roots;
static size_t _hist_limit;

static void
_hist_push(size_t* depth, u3_noun n, c3_w ref)
{
  if ( *depth == _hist_capacity ) {
    _hist_capacity = _hist_capacity ? 2 * _hist_capacity : 4096;
    _hist_stack = c3_realloc(_hist_stack, _hist_capacity * sizeof(_hist_frame));
  }
  _hist_stack[(*depth)++] = (_hist_frame){ n, ref };
}

static c3_w
_hist_ref(u3_noun n)
{
  if ( c3y == u3a_is_cat(n) ) return n;
  c3_w ref = u3a_History[u3a_to_off(n) >> u3a_min_log];
  return ref & HIST_BIT ? ref : 0;
}

static c3_w
_hist_mug(c3_w ref)
{
  return (ref & HIST_BIT) ? HIST_IDX(_hist_data[HIST_IDX(ref)])
                          : u3r_mug_words(&ref, 1);
}

// The high bit of an indirect reference distinguishes it from a cat.
// Its low bits address the last word of a record. The high bit there
// distinguishes a cell from an atom, leaving 31 bits for the mug.
// A cell stores head, tail, tagged mug. An atom stores words, length, mug.
static c3_w
_hist_append(u3_noun n, c3_d words)
{
  if ( !_hist_data ) return UINT32_MAX;
  if ( _hist_top + words > HIST_BIT ) {
    fprintf(stderr, "history: 8 GiB arena exhausted\n");
    exit(2);
  }
  c3_w* dest = _hist_data + _hist_top;
  if ( c3y == u3a_is_cell(n) ) {
    const u3a_cell* cell = u3a_to_ptr(n);
    dest[0] = _hist_ref(cell->hed);
    dest[1] = _hist_ref(cell->tel);
    dest[2] = HIST_BIT | u3r_mug_both(_hist_mug(dest[0]), _hist_mug(dest[1]));
  }
  else {
    const u3a_atom* a = u3a_to_ptr(n);
    memcpy(dest, a->buf_w, (size_t)a->len_w * 4);
    dest[a->len_w] = a->len_w;
    dest[a->len_w + 1] = u3r_mug_words(dest, a->len_w);
  }
  _hist_top += words;
  return HIST_BIT | (_hist_top - 1);
}

// Postorder. Never follow a value already in the history. Equal rewrites
// inside such a subtree do not require serializing its replacement.
static _hist_counts
_hist_walk(u3_noun root)
{
  _hist_counts h = {0};
  c3_w start = _hist_top;
  size_t depth = 0;
  _hist_push(&depth, root, 0);
  while ( depth ) {
    u3_noun n = _hist_stack[depth-1].noun;
    if ( c3y == u3a_is_cat(n) || _hist_ref(n) ) {
      depth--;
      continue;
    }
    c3_d bytes;
    if ( c3y == u3a_is_cell(n) ) {
      const u3a_cell* cell = u3a_to_ptr(n);
      if ( c3n == u3a_is_cat(cell->hed) && !_hist_ref(cell->hed) ) {
        _hist_push(&depth, cell->hed, 0);
        continue;
      }
      if ( c3n == u3a_is_cat(cell->tel) && !_hist_ref(cell->tel) ) {
        _hist_push(&depth, cell->tel, 0);
        continue;
      }
      h.cells++;
      bytes = sizeof(*cell);
    }
    else {
      const u3a_atom* a = u3a_to_ptr(n);
      bytes = sizeof(*a) + (c3_d)a->len_w * 4;
      h.atoms++;
      h.atom_bytes += bytes;
    }
    c3_w* mark = &u3a_History[u3a_to_off(n) >> u3a_min_log];
    if ( u3a_Sequence && *mark == u3a_Sequence ) h.fresh += bytes;
    *mark = _hist_append(n, bytes / 4 - 1);
    depth--;
  }
  if ( _hist_data ) {
    u3_assert((_hist_top - start) * 4ULL == h.cells * 12 + h.atom_bytes - 4 * h.atoms);
    if ( u3a_Sequence == _hist_limit ) {
      _hist_limit = _hist_limit ? _hist_limit * 2 : 4096;
      _hist_roots = c3_realloc(_hist_roots, _hist_limit * sizeof(_hist_version));
    }
    _hist_roots[u3a_Sequence] = (_hist_version){ _hist_ref(root), _hist_top };
  }
  return h;
}

// Full comparison against the live core, independent of the address memo.
// A home address can correspond to several equal records after unification.
static void
_hist_compare(u3_noun root)
{
  size_t depth = 0;
  c3_w* seen = c3_calloc((u3C.wor_i >> u3a_min_log) * sizeof(c3_w));
  _hist_push(&depth, root, _hist_roots[u3a_Sequence].root);
  while ( depth ) {
    _hist_frame frame = _hist_stack[--depth];
    u3_noun n = frame.noun;
    if ( c3y == u3a_is_cat(n) ) {
      u3_assert(frame.ref == n);
      continue;
    }
    u3_assert((frame.ref & HIST_BIT) && HIST_IDX(frame.ref) < _hist_top);
    c3_w* memo = seen + (u3a_to_off(n) >> u3a_min_log);
    if ( *memo == frame.ref ) continue;
    *memo = frame.ref;
    c3_w* end = _hist_data + HIST_IDX(frame.ref);
    if ( c3y == u3a_is_cell(n) ) {
      const u3a_cell* cell = u3a_to_ptr(n);
      u3_assert(*end & HIST_BIT);
      _hist_push(&depth, cell->tel, end[-1]);
      _hist_push(&depth, cell->hed, end[-2]);
    }
    else {
      const u3a_atom* a = u3a_to_ptr(n);
      u3_assert(!(*end & HIST_BIT) && end[-1] == a->len_w);
      u3_assert(!memcmp(end - 1 - a->len_w, a->buf_w, (size_t)a->len_w * 4));
    }
  }
  c3_free(seen);
  fprintf(stderr, "history: exact comparison at %u passed\n", u3a_Sequence);
}

static c3_w
_hist_mark(c3_y* bits, c3_w ref, c3_w bound)
{
  if ( !(ref & HIST_BIT) ) return 0;
  c3_w idx = HIST_IDX(ref);
  u3_assert(idx < bound);
  c3_y bit = 1u << (idx % 8);
  if ( bits[idx / 8] & bit ) return 0;
  bits[idx / 8] |= bit;
  return 1;
}

// One reverse pass. Distinct outstanding references must all land on
// record boundaries. Report reachable bytes without moving any records.
static c3_d
_hist_live(c3_w keep)
{
  c3_w top = _hist_top, pending = 0, left = u3a_Sequence + 1 - keep;
  c3_d live = 0;
  c3_y* bits = c3_calloc((top + 7ULL) / 8);
  for ( c3_w i = left; i <= u3a_Sequence; i++ ) {
    pending += _hist_mark(bits, _hist_roots[i].root, _hist_roots[i].top);
  }
  while ( top ) {
    u3_assert(top >= 3);
    c3_w idx = top - 1;
    c3_w* end = _hist_data + idx;
    c3_w words = (*end & HIST_BIT) ? 3 : 2 + end[-1];
    u3_assert(words <= top && words >= 3);
    top -= words;
    if ( bits[idx / 8] & (1u << (idx % 8)) ) {
      pending--;
      live += words;
      if ( *end & HIST_BIT ) {
        pending += _hist_mark(bits, end[-1], top);
        pending += _hist_mark(bits, end[-2], top);
      }
    }
  }
  u3_assert(!pending && (left || live == _hist_top));
  c3_free(bits);
  fprintf(stderr, "history: roots=%u live_bytes=%" PRIu64 "\n", keep, live * 4);
  return live;
}

static void
_history_begin(const u3_fact* event)
{
  if ( !_hist_file ) {
    const char* path = getenv("U3_HISTORY");
    if ( !path ) return;
    u3_assert(sizeof(c3_w) == 4 && !u3R->cel.cel_p);
    _hist_file = fopen(path, "wx");
    if ( !_hist_file ) { perror("U3_HISTORY"); exit(2); }
    _hist_start = u3r_chub(1, u3h(event->job));
    u3a_History = c3_calloc((u3C.wor_i >> u3a_min_log) * sizeof(c3_w));
    if ( getenv("U3_HISTORY_ARENA") ) {
      _hist_data = c3_malloc((size_t)HIST_BIT * sizeof(c3_w));
    }
    _hist_counts base = _hist_walk(u3A->roc);
    fprintf(stderr, "history: initial cells=%" PRIu64 " atoms=%" PRIu64
                    " atom_bytes=%" PRIu64 "\n", base.cells, base.atoms, base.atom_bytes);
    if ( _hist_data ) _hist_compare(u3A->roc);
    fputs("event,seconds,checked,cells,atoms,atom_bytes,fresh,plain_take,cache_take\n",
          _hist_file);
  }
  _hist_now = u3r_chub(1, u3h(event->job));
  if ( ++u3a_Sequence >= HIST_BIT ) exit(2);
  u3a_Copies[0] = u3a_Copies[1] = 0;
}

static void
_history_end(const u3_fact* event, u3_noun root)
{
  if ( !_hist_file ) return;
  _hist_counts h = _hist_walk(root);
  u3_assert(h.fresh <= u3a_Copies[0] + u3a_Copies[1]);
  if ( _hist_data ) {
    u3_assert(!event->mug_h || _hist_mug(_hist_ref(root)) == event->mug_h);
    if ( !(u3a_Sequence % 65536) ) _hist_compare(root);
  }
  if ( fprintf(_hist_file, "%" PRIu64 ",%" PRId64 ",%d,%" PRIu64 ",%" PRIu64
               ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 "\n",
               event->eve_d, (int64_t)(_hist_now - _hist_start), !!event->mug_h,
               h.cells, h.atoms, h.atom_bytes, h.fresh, u3a_Copies[0], u3a_Copies[1]) < 0
    || (!(u3a_Sequence % 1024) && fflush(_hist_file)) ) exit(2);
}

static void
_history_finish(void)
{
  if ( !_hist_file ) return;
  if ( fclose(_hist_file) ) exit(2);
  if ( _hist_data ) {
    _hist_compare(u3A->roc);
    _hist_live(u3a_Sequence + 1);
    if ( u3a_Sequence >= 18000 ) _hist_live(18000);
    if ( u3a_Sequence >= 1024 ) _hist_live(1024);
    _hist_live(1);
    c3_free(_hist_data);
    c3_free(_hist_roots);
  }
  c3_free(_hist_stack);
  c3_free(u3a_History);
  u3a_History = 0;
}
