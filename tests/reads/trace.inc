static int rd_probe;
static uint64_t rd_effects, rd_number, rd_closed, rd_reentries;
static uint64_t rd_total, rd_stream;

// Split on the top 16 bits and store the other 48 in each shard. Exact
// membership of the 64-bit fingerprints, without sampling or eviction.
typedef struct __attribute__((packed)) { uint32_t low; uint16_t high; } rd_key;
typedef struct { rd_key* slots; uint32_t size, used; int zero; } rd_shard;
typedef struct {
  rd_shard shard[65536];
  uint64_t recent[1<<20], keys;
} rd_table;
static rd_table rd_old, rd_new;
static uint64_t rd_bytes_used;

static inline rd_key*
rd_lookup(rd_shard* s, rd_key k)
{
  uint32_t i = ((uint64_t)k.low * s->size) >> 32;
  for (;;) {
    rd_key* slot = s->slots + i;
    if ( (!slot->low && !slot->high) ||
         (slot->low == k.low && slot->high == k.high) ) return slot;
    if ( ++i == s->size ) i = 0;
  }
}

static void
rd_grow(rd_shard* s)
{
  rd_key* old = s->slots;
  uint32_t size = s->size;
  s->size = size ? size + (size >> 1) : 32;
  rd_bytes_used += (s->size - size) * sizeof(rd_key);
  if ( rd_bytes_used > (UINT64_C(32) << 30) ) {
    fprintf(stderr, "read index exceeds 32 GiB\n");
    _exit(5);
  }
  s->slots = c3_calloc((size_t)s->size * sizeof(rd_key));
  for ( uint32_t i=0; i<size; i++ ) {
    if ( old[i].low || old[i].high ) *rd_lookup(s, old[i]) = old[i];
  }
  if ( old ) c3_free(old);
}

static inline int
rd_match(rd_table* t, uint64_t x, int lookup)
{
  uint64_t* recent = &t->recent[x & ((1<<20) - 1)];
  if ( x && x == *recent ) return 1;
  rd_shard* s = &t->shard[x >> 48];
  rd_key k = {x, x >> 32};
  if ( !k.low && !k.high ) {
    if ( lookup || s->zero ) return s->zero;
    t->keys++;
    s->zero = 1;
    return 0;
  }
  if ( !s->size ) {
    if ( lookup ) return 0;
    rd_grow(s);
  }
  rd_key* slot = rd_lookup(s, k);
  int found = slot->low || slot->high;
  if ( !found && lookup ) return 0;
  *recent = x;
  if ( !found ) {
    *slot = k;
    t->keys++;
    if ( ++s->used * 5 >= s->size * 4 ) rd_grow(s);
  }
  return found;
}

enum {
  RD_WHOLE, RD_SLOTS, RD_SAME, RD_USED, RD_USED_SAME, RD_LOOSE, RD_OUTPUT,
  RD_INDEXED, RD_UNION = RD_INDEXED, RD_CLEAN, RD_REPEAT, RD_EITHER, RD_COUNT
};
static const char* rd_label[RD_COUNT] = {
  "whole", "slots", "slots_result", "used", "used_result", "loose_result",
  "output", "combined", "quiet", "repeat", "either"
};
typedef struct { uint64_t ops, calls, medium, large, outside; } rd_span;
static rd_span rd_cover[RD_COUNT];
static uint64_t rd_squash_ops, rd_squash_calls;
static unsigned rd_in_squash;

typedef struct {
  uint64_t code, whole, slots, used, loose, start, effects;
  uint64_t squashed;
  int tail, squash, prior;
  rd_span before[RD_COUNT];
} rd_frame;
static rd_frame* rd_frames;
static size_t rd_depth, rd_capacity;
#define RD_TOP (&rd_frames[rd_depth-1])

static inline void
rd_enter(u3n_prog* p, uint64_t subject, int tail)
{
  if ( rd_depth == rd_capacity ) {
    rd_capacity = rd_capacity ? 2 * rd_capacity : 1024;
    rd_frames = c3_realloc(rd_frames, rd_capacity * sizeof(*rd_frames));
  }
  rd_frame* f = &rd_frames[rd_depth++];
  f->code = f->slots = f->used = f->loose = rd_code(p);
  f->whole = rd_pair(f->code, subject);
  f->start = reads_ops;
  f->tail = tail;
  f->effects = rd_effects;
  f->squash = 0;
  f->squashed = rd_squash_ops;
  if ( rd_probe ) {
    memcpy(f->before, rd_cover, sizeof(rd_cover));
    // Only calls complete before entry can satisfy an ordinary memo hit.
    f->prior = rd_match(&rd_new, rd_mix(f->whole), 1);
  }
  rd_number++;
}

static inline void
rd_kick(u3n_prog* p, uint64_t subject, int tail, u3_noun axis, u3_noun core)
{
  rd_enter(p, subject, tail);
  // This label only splits attribution. It never determines a match.
  if ( axis == 2 && u3r_mug(u3h(core)) == 414281671 ) {
    RD_TOP->squash = 1;
    rd_in_squash++;
    rd_squash_calls++;
  }
}

static inline void
rd_slot(u3_noun n)
{
  if ( rd_active ) RD_TOP->slots = rd_pair(RD_TOP->slots ^ 11, rd_value(n));
}

static inline void
rd_observe(unsigned kind, uint64_t value)
{
  rd_frame* f = RD_TOP;
  f->slots = rd_pair(f->slots ^ kind, value);
  f->used = rd_pair(f->used ^ kind, value);
  f->loose = rd_pair(f->loose ^ kind, value);
}

static inline void
rd_opaque(unsigned kind, uint64_t input, uint64_t output)
{
  rd_frame* f = RD_TOP;
  uint64_t value = rd_pair(input, output);
  f->slots = rd_pair(f->slots ^ kind, value);
  f->used = rd_pair(f->used ^ kind, value);
  f->loose = rd_pair(f->loose ^ kind, output);
}

static inline void
rd_operand(unsigned kind, u3_noun input)
{
  if ( rd_active ) rd_observe(kind, rd_value(input));
}

static inline void
rd_equal(u3_noun x, u3_noun y)
{
  if ( rd_active ) {
    uint64_t a = rd_value(x), b = rd_value(y);
    rd_opaque(5, rd_pair(a, b), a == b);
  }
}

static inline void
rd_effect(unsigned kind, u3_noun n)
{
  if ( rd_active ) {
    rd_effects++;
    rd_operand(kind, n);
  }
}

// Fold a child's observations into its parent, even on tail transfer.
// A matching parent replaces every charge made inside it, once.
static void
rd_leave(u3_noun result)
{
  uint64_t out = rd_value(result);
  int tail;
  do {
    u3_assert(rd_depth);
    rd_frame* f = &rd_frames[--rd_depth];
    uint64_t len = reads_ops - f->start;
    if ( f->squash && !--rd_in_squash ) rd_squash_ops += len;
    uint64_t outside = rd_in_squash ? 0 : len - (rd_squash_ops - f->squashed);
    uint64_t s = rd_pair(f->slots, len), u = rd_pair(f->used, len);
    uint64_t l = rd_pair(f->loose, len);
    uint64_t keys[RD_INDEXED] = {
      rd_pair(f->whole, out), s, rd_pair(s,out), u, rd_pair(u,out),
      rd_pair(l,out), rd_pair(f->code,out)
    };
    unsigned hit[RD_COUNT];
    for ( unsigned i=0; i<RD_INDEXED; i++ ) {
      hit[i] = rd_match(&rd_old, rd_mix(keys[i] ^ rd_mix(i + 17)), rd_probe);
    }
    if ( rd_probe ) {
      hit[RD_UNION] = hit[RD_WHOLE] || hit[RD_SAME] || hit[RD_USED_SAME];
      hit[RD_CLEAN] = hit[RD_UNION] && f->effects == rd_effects;
      rd_match(&rd_new, rd_mix(f->whole), 0);
      int same = rd_match(&rd_new, rd_mix(keys[RD_WHOLE] ^ rd_mix(42)), 0);
      hit[RD_REPEAT] = f->prior && same;
      hit[RD_EITHER] = hit[RD_REPEAT] || hit[RD_UNION];
      for ( unsigned i=0; i<RD_COUNT; i++ ) {
        if ( !hit[i] ) continue;
        rd_span b = f->before[i];
        rd_cover[i] = (rd_span){b.ops + len, b.calls + 1,
                                b.medium + (len >= 64 ? len : 0),
                                b.large + (len >= 1024 ? len : 0),
                                b.outside + outside};
      }
    }
    if ( rd_depth ) {
      rd_frame* parent = RD_TOP;
      parent->slots = rd_pair(parent->slots ^ 21, s);
      parent->used = rd_pair(parent->used ^ 21, u);
      parent->loose = rd_pair(parent->loose ^ 21, l);
    }
    else {
      rd_total += len;
      rd_stream = rd_pair(rd_stream, rd_pair(s, out));
    }
    rd_closed++;
    tail = f->tail;
  } while ( tail );
}

void
reads_begin(unsigned rev, unsigned phase)
{
  u3_assert(!rd_depth && !rd_active);
  rd_init();
  rd_probe = phase;
  rd_squash_ops = rd_squash_calls = rd_in_squash = 0;
  rd_active = 1;
  rd_number = rd_closed = rd_effects = rd_reentries = rd_total = rd_stream = 0;
  memset(rd_cover, 0, sizeof(rd_cover));
  reads_ops = reads_calls = reads_jets = reads_burns = 0;
  reads_ford[0] = reads_ford[1] = 0;
}

void
reads_end(void)
{
  rd_active = 0;
  fprintf(stderr, "TRACE %" PRIu64 " %" PRIu64 " %zu %" PRIu64 " %" PRIu64
          " %" PRIu64 " %" PRIu64 " %" PRIu64 " %016" PRIx64 "\n",
          rd_number, rd_closed, rd_depth, rd_total, rd_effects, rd_reentries,
          rd_old.keys, rd_bytes_used, rd_stream);
  u3_assert(!rd_in_squash && rd_squash_ops <= reads_ops);
  fprintf(stderr, "SCOPE %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
          rd_squash_calls, rd_squash_ops, rd_new.keys);
  u3_assert(!rd_depth && rd_number == rd_closed && rd_total == reads_ops);
  if ( rd_probe ) {
    for ( unsigned i=0; i<RD_COUNT; i++ ) {
      rd_span s = rd_cover[i];
      u3_assert(s.large <= s.medium && s.medium <= s.ops && s.ops <= reads_ops);
      u3_assert(s.outside <= reads_ops - rd_squash_ops && s.outside <= s.ops);
      fprintf(stderr, "COVER %s %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64
              " %" PRIu64 "\n", rd_label[i], s.ops, s.calls, s.medium, s.large, s.outside);
    }
  }
}

// Controls run in a separate process so they cannot warm a measured table.
static void
rd_eval(unsigned phase, u3_noun subject, u3_noun formula, u3_noun expected)
{
  reads_begin(phase + 2, phase);
  u3_noun result = u3n_nock_on(subject, formula);
  reads_end();
  u3_assert(c3y == u3r_sing(result, expected));
  u3z(result);
  u3z(expected);
}

void
reads_test(void)
{
  // Equal values in distinct allocations. An unused tail may change.
  rd_eval(0, u3nc(7,8), u3nc(0,2), 7);
  rd_eval(1, u3nc(7,8), u3nc(0,2), 7);
  u3_assert(rd_cover[RD_WHOLE].ops == reads_ops);
  rd_eval(1, u3nc(7,9), u3nc(0,2), 7);
  u3_assert(!rd_cover[RD_WHOLE].ops && rd_cover[RD_SAME].ops == reads_ops);
  rd_eval(1, u3nc(6,8), u3nc(0,2), 6);
  u3_assert(!rd_cover[RD_SLOTS].ops && !rd_cover[RD_OUTPUT].ops);

  // Slot values differ. Only the atom/cell tag reaches the primitive.
  rd_eval(0, u3nc(42,0), u3nt(3,0,2), 1);
  rd_eval(1, u3nc(43,0), u3nt(3,0,2), 1);
  u3_assert(!rd_cover[RD_SLOTS].ops && rd_cover[RD_USED_SAME].ops == reads_ops);

  // Equal comparison result from distinct operands.
  rd_eval(0, u3nc(2,3), u3nt(5,u3nc(0,2),u3nc(0,3)), 1);
  rd_eval(1, u3nc(4,5), u3nt(5,u3nc(0,2),u3nc(0,3)), 1);
  u3_assert(!rd_cover[RD_USED].ops && rd_cover[RD_OUTPUT].ops == reads_ops);

  // Untaken branch and a dynamic tail call. A nested hit counts once.
  for ( unsigned phase=0; phase<2; phase++ ) {
    rd_eval(phase, u3nc(0, 2+phase),
            u3nq(6, u3nc(0,2), u3nc(1,9), u3nc(0,3)), 9);
  }
  u3_assert(rd_cover[RD_SAME].ops == reads_ops);
  for ( unsigned phase=0; phase<2; phase++ ) {
    rd_eval(phase, u3nc(u3nc(4,u3nc(0,1)),3),
            u3nt(2, u3nc(0,3), u3nc(0,2)), 4);
  }
  u3_assert(rd_number == 2 && rd_cover[RD_SAME].calls == 1);
  u3_assert(rd_cover[RD_SAME].ops == reads_ops);

  // A second occurrence in the edited build does not make the first
  // occurrence a match against the baseline.
  for ( unsigned i=0; i<2; i++ ) {
    rd_eval(1, u3nc(157,0), u3nc(0,2), 157);
    u3_assert(rd_cover[RD_REPEAT].ops == (i ? reads_ops : 0));
    u3_assert(!rd_cover[RD_UNION].ops);
  }

  // Reuse and edit addresses. Check independent whole-cell calculations.
  for ( unsigned i=0; i<100000; i++ ) {
    u3_noun x = u3nc(i, i+1);
    uint64_t h = rd_value(x);
    x = u3i_edit(x, 2, i+2);
    u3_assert(rd_value(x) != h);
    u3_assert(rd_value(x) == rd_pair(rd_mix(rd_value(i+2) ^ rd_seed), rd_value(i+1)));
    u3z(x);
    c3_w words[2] = {i, i+1};
    u3_noun a = u3i_words(2,words);
    u3_assert(rd_value(a) == rd_bytes(1,words,sizeof(words)));
    u3z(a);
  }
  // Growth and trimming can change the destination of an atom. Simulate
  // a fingerprint left at that address by its previous owner.
  u3i_slab slab;
  u3i_slab_init(&slab, 5, 2);
  u3i_slab_grow(&slab, 5, 32);
  slab.buf_w[31] = 345;
  rd_cache[u3a_outa(slab._._vat_u) >> u3a_min_log] = 1;
  u3_atom fresh = u3i_slab_moot(&slab);
  u3_assert(rd_value(fresh) == rd_bytes(1, slab.buf_w, 128));
  u3z(fresh);
  u3_assert(!rd_match(&rd_old, 0, 0));
  u3_assert(rd_match(&rd_old, 0, 0) && rd_match(&rd_old, 0, 1));
  fprintf(stderr, "read controls passed\n");
}
