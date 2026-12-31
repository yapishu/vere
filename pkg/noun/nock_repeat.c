/// Offline repeat census. Included in nock.c with U3_REPEAT_PROFILE.
enum { rr_slots = 1024, rr_limit = 1 << 16 };

typedef struct {
  c3_h formula, axis, bat, bytes;
  c3_d calls, hits, own, repeated, outer, outside, roots, native, hints;
} _rr_row;

typedef struct {
  u3_noun core;
  u3_post prog;
  c3_d frame;
  c3_h axis, depth;
} _rr_entry;

typedef struct {
  _rr_row *row, *root;
  c3_d frame;
  int repeat, squash;
} _rr_frame;

typedef struct {
  _rr_frame local[8], *stack;
  _rr_entry small[8], *table;
  c3_h depth, room, size, used;
  c3_d ops, mark, serial;
} _rr_scope;

static struct {
  _rr_row rows[rr_limit];
  c3_h ids[rr_limit], used;
  c3_d instructions, calls, eligible, hits, evictions, skipped, jets;
  int active, show;
} _rr;

void
u3n_repeat_begin(void)
{
  memset(&_rr, 0, sizeof(_rr));
  _rr.show = !!getenv("U3_REPEAT_FORMULAS");
  _rr.active = 1;
}

void
u3n_repeat_end(const char* kind, c3_d event)
{
  _rr.active = 0;
  fprintf(stderr, "repeats %s event=%" PRIc3_d " ops=%" PRIc3_d
          " calls=%" PRIc3_d " eligible=%" PRIc3_d " hits=%" PRIc3_d
          " evictions=%" PRIc3_d " skipped=%" PRIc3_d " jets=%" PRIc3_d "\n",
          kind, event, _rr.instructions, _rr.calls, _rr.eligible, _rr.hits,
          _rr.evictions, _rr.skipped, _rr.jets);
  for ( c3_h i = 0; i < _rr.used; i++ ) {
    _rr_row* r = &_rr.rows[_rr.ids[i]];
    if ( !r->hits ) continue;
    fprintf(stderr, "repeat-arm %u %u %u %u %" PRIc3_d " %" PRIc3_d " %" PRIc3_d
            " %" PRIc3_d " %" PRIc3_d " %" PRIc3_d " %" PRIc3_d
            " %" PRIc3_d " %" PRIc3_d "\n", r->formula, r->axis, r->bat,
            r->bytes, r->calls, r->hits, r->own, r->repeated, r->outer,
            r->outside, r->roots, r->native, r->hints);
  }
}

static void
_rr_start(_rr_scope* s)
{
  s->stack = s->local;
  s->room = s->size = 8;
  s->depth = s->used = 0;
  s->ops = s->mark = s->serial = 0;
  s->stack[0] = (_rr_frame){0};
  s->table = s->small;
  memset(s->small, 0, sizeof(s->small));
}

static inline void
_rr_charge(_rr_scope* s)
{
  _rr_frame* f = s->stack + s->depth;
  c3_d ops = s->ops - s->mark;
  s->mark = s->ops;
  if ( f->row ) {
    f->row->own += ops;
    if ( f->repeat ) f->row->repeated += ops;
  }
  if ( f->root ) {
    f->root->outer += ops;
    if ( !f->squash ) f->root->outside += ops;
  }
}

static void
_rr_return(_rr_scope* s)
{
  _rr_charge(s);
  if ( s->depth ) {
    s->depth--;
    return;
  }
  _rr.instructions += s->ops;
  for ( c3_h i = 0; i < s->size; i++ ) {
    if ( s->table[i].core ) u3z(s->table[i].core);
  }
  if ( s->table != s->small ) u3a_free(s->table);
  if ( s->stack != s->local ) u3a_free(s->stack);
}

static inline c3_h
_rr_slot(u3_noun bat, u3_noun sam, u3_noun con, c3_h axis)
{
  return (c3_h)vt_hash_integer(bat ^ (sam * 31u) ^ (con * 65537u) ^ axis);
}

// Each entry owns its core until eviction or return. Reading its current
// fields again tolerates unification. A suspended frame cannot supply a
// result yet. Tail transfers share its completion token through HALT.
static int
_rr_seen(_rr_scope* s, u3p(u3n_prog) prog, u3_noun cor, c3_h axis,
         u3_noun bat, u3_noun sam, u3_noun con)
{
  if ( s->size == 8 && ++s->used == 9 ) {
    s->size = rr_slots;
    s->table = u3a_calloc(rr_slots, sizeof(*s->table));
    for ( c3_h i = 0; i < 8; i++ ) {
      _rr_entry e = s->small[i];
      if ( !e.core ) continue;
      u3_noun pay = u3t(e.core);
      c3_h k = _rr_slot(u3h(e.core), u3h(pay), u3t(pay), e.axis);
      _rr_entry* d = &s->table[k & (rr_slots - 1)];
      if ( d->core ) { u3z(d->core); _rr.evictions++; }
      *d = e;
    }
  }
  c3_h h = _rr_slot(bat, sam, con, axis);
  _rr_entry* e = s->table + (h & (s->size - 1));
  if ( e->core ) {
    if ( e->prog == prog && e->axis == axis && u3h(e->core) == bat &&
         u3h(u3t(e->core)) == sam && u3t(u3t(e->core)) == con ) {
      return e->depth > s->depth || e->frame != s->stack[e->depth].frame;
    }
    u3z(e->core);
    _rr.evictions++;
  }
  *e = (_rr_entry){u3k(cor), prog, s->stack[s->depth].frame, axis, s->depth};
  return 0;
}

// Bytecode length does not bound the size of a literal. Bound the
// expanded tree before invoking the recursive pretty printer.
static int
_rr_small(u3_noun noun, c3_h* left)
{
  if ( !*left ) return 0;
  --*left;
  if ( c3n == u3du(noun) ) return u3r_met(3, noun) <= 32;
  return _rr_small(u3h(noun), left) && _rr_small(u3t(noun), left);
}

static void
_rr_enter(_rr_scope* s, int tail, u3j_site* site, u3_noun core)
{
  _rr_charge(s);
  if ( !tail ) {
    if ( s->depth + 1 == s->room ) {
      _rr_frame* arr = u3a_malloc(2 * s->room * sizeof(*arr));
      memcpy(arr, s->stack, s->room * sizeof(*arr));
      if ( s->stack != s->local ) u3a_free(s->stack);
      s->stack = arr;
      s->room *= 2;
    }
    s->stack[s->depth + 1] = s->stack[s->depth];
    s->stack[++s->depth].frame = ++s->serial;
  }
  _rr_frame* f = s->stack + s->depth;
  f->row = 0;
  f->repeat = 0;
  if ( !site ) return;
  _rr.calls++;
  u3_noun bat, sam, con;
  if ( c3n == u3a_is_cat(site->axe) || site->axe > UINT32_MAX ||
       c3n == u3r_trel(core, &bat, &sam, &con) ) return;
  c3_h axis = site->axe;
  u3_weak fol = u3r_at(axis, core);
  if ( fol == u3_none ) return;
  c3_h id = u3r_mug(fol);
  c3_h slot = (id ^ (axis * 2654435769u)) & (rr_limit - 1);
  for (;;) {
    _rr_row* r = _rr.rows + slot;
    if ( !r->calls ) {
      if ( _rr.used >= rr_limit * 3 / 4 ) { _rr.skipped++; return; }
      _rr.ids[_rr.used++] = slot;
      r->formula = id;
      r->axis = axis;
      r->bat = u3r_mug(bat);
      r->bytes = u3to(u3n_prog, site->pog_p)->byc_u.len_w;
    }
    if ( r->formula == id && r->axis == axis ) {
      _rr.eligible++;
      r->calls++;
      f->row = r;
      if ( id == 414281671u && axis == 2 ) f->squash = 1;
      if ( _rr_seen(s, site->pog_p, core, axis, bat, sam, con) ) {
        f->repeat = 1;
        _rr.hits++;
        if ( !f->root ) { f->root = r; r->roots++; }
        if ( ++r->hits == 4096 && _rr.show && _rr_small(fol, &(c3_h){512}) ) {
          fprintf(stderr, "repeat-example %u %u ", id, axis);
          u3m_p("formula", fol);
        }
      }
      return;
    }
    slot = (slot + 1) & (rr_limit - 1);
  }
}
