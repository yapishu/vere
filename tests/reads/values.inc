// Offline observer, Linux x86-64 with 32-bit nouns. No cached result is
// ever returned to Vere. Hashes only describe earlier observations.
_Static_assert(sizeof(u3_noun) == 4, "32-bit nouns required");

uint64_t reads_ops, reads_calls, reads_jets, reads_burns, reads_ford[2];
uint64_t* rd_cache;
static int rd_active;
static uint64_t rd_seed;

static inline uint64_t
rd_mix(uint64_t x)
{
  x = (x ^ (x >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
  x = (x ^ (x >> 27)) * UINT64_C(0x94d049bb133111eb);
  return x ^ (x >> 31);
}

static inline uint64_t
rd_pair(uint64_t a, uint64_t b)
{
  return rd_mix(a + UINT64_C(0x9e3779b97f4a7c15) + ((b << 23) | (b >> 41)));
}

static uint64_t
rd_bytes(uint64_t domain, const void* data, size_t len)
{
  const uint8_t* p = data;
  uint64_t h = rd_pair(domain ^ rd_seed, len);
  while ( len ) {
    uint64_t x = 0;
    size_t count = len < 8 ? len : 8;
    memcpy(&x, p, count);
    h = rd_pair(h, rd_mix(x));
    p += count;
    len -= count;
  }
  return h ? h : 1;
}

// Cache by address only for the lifetime of the noun. Constructors,
// copied nouns, in-place edits and program allocations clear the slot.
static inline uint64_t
rd_known(u3_noun n)
{
  return n & 0x80000000u ? rd_cache[n & 0x3fffffffu] : rd_mix(rd_seed + n);
}

static __attribute__((noinline)) uint64_t
rd_walk(u3_noun root)
{
  static u3_noun* stack;
  static size_t cap;
  size_t depth = 0;
  u3_noun n = root;
  for (;;) {
    if ( depth == cap ) {
      cap = cap ? 2 * cap : 4096;
      stack = c3_realloc(stack, cap * sizeof(*stack));
    }
    uint64_t* slot = &rd_cache[n & 0x3fffffffu];
    if ( c3y == u3a_is_cell(n) ) {
      u3a_cell* cell = u3a_to_ptr(n);
      uint64_t h = rd_known(cell->hed);
      if ( !h ) {
        stack[depth++] = n;
        n = cell->hed;
        continue;
      }
      uint64_t t = rd_known(cell->tel);
      if ( !t ) {
        stack[depth++] = n;
        n = cell->tel;
        continue;
      }
      *slot = rd_pair(rd_mix(h ^ rd_seed), t);
    }
    else {
      const u3a_atom* a = u3a_to_ptr(n);
      *slot = rd_bytes(1, a->buf_w, (size_t)a->len_w * 4);
    }
    if ( !*slot ) *slot = 1;
    if ( !depth ) return *slot;
    n = stack[--depth];
  }
}

static inline uint64_t
rd_value(u3_noun n)
{
  uint64_t key = rd_known(n);
  return key ? key : rd_walk(n);
}

// Only immutable program data identify a computation. The site caches
// and instruction addresses differ between otherwise identical runs.
static uint64_t
rd_code(u3n_prog* p)
{
  uint64_t* key = rd_cache + (u3a_outa(p) >> u3a_min_log);
  if ( *key ) return *key;
  uint64_t h = rd_bytes(2, p->byc_u.ops_y, p->byc_u.len_w);
  h = rd_pair(h, p->lit_u.len_w);
  for ( unsigned i=0; i<p->lit_u.len_w; i++ ) {
    h = rd_pair(h, rd_value(p->lit_u.non[i]));
  }
  h = rd_pair(h, p->cal_u.len_w);
  for ( unsigned i=0; i<p->cal_u.len_w; i++ ) {
    h = rd_pair(h, rd_value(p->cal_u.sit_u[i].axe));
  }
  h = rd_pair(h, p->mem_u.len_w);
  for ( unsigned i=0; i<p->mem_u.len_w; i++ ) {
    u3n_memo* m = &p->mem_u.sot_u[i];
    h = rd_pair(h, rd_pair(m->cid, rd_value(m->key)));
    h = rd_pair(h, m->sip_l);
  }
  return *key = h ? h : 1;
}

static void
rd_init(void)
{
  if ( !rd_cache ) {
    rd_seed = getenv("READS_SEED") ? strtoull(getenv("READS_SEED"), 0, 0)
                                   : UINT64_C(0xae975104ea47c165);
    u3_assert(rd_seed && rd_seed + UINT32_MAX > rd_seed);
    rd_cache = c3_calloc((u3C.wor_i >> u3a_min_log) * sizeof(uint64_t));
  }
}
