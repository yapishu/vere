// Each cacheable subtrace contributes the same token on a hit and a miss.
// Diagnostic streams remove one class of observations at a time.
#include "lemma.h"
#include "members.inc"
#include <time.h>

static uint64_t selected;

int lm_on;
uint64_t lm_ops;
typedef uint64_t U;
typedef struct {
  U a, b, bare, no_mint, no_nest, no_ut, local, simple;
} digest;
typedef struct {
  digest parent;
  U start, ns;
  unsigned call, slot;
  c3_h kind, gene, erased, goal, bat, vet, sut;
} scope;
static digest acc;
static scope frames[65536];
static unsigned depth, serial, active, known, capacity;
static unsigned ford_hit, ford_miss, unknown;
typedef struct {
  U key, check;
  digest value;
} entry;
static entry *cache;
static struct {
  c3_h mug, code;
} normalized[1 << 22];
static entry *lookup(unsigned slot, u3_noun key) {
  U id = ((U)slot << 32) | u3r_mug(key);
  U check = ((U)u3r_mug(u3h(key)) << 32) | u3r_mug(u3t(key));
  unsigned i = ((id * 0x9e3779b97f4a7c15ULL) >> 32) & (capacity - 1);
  while (cache[i].key && (cache[i].key != id || cache[i].check != check))
    i = (i + 1) & (capacity - 1);
  return &cache[i];
}
static void remember(unsigned slot, u3_noun key) {
  if (known * 3 >= capacity * 2) {
    entry *old = cache;
    unsigned n = capacity;
    capacity *= 2;
    cache = calloc(capacity, sizeof(*cache));
    u3_assert(cache);
    for (unsigned i = 0; i < n; i++)
      if (old[i].key) {
        unsigned j =
            ((old[i].key * 0x9e3779b97f4a7c15ULL) >> 32) & (capacity - 1);
        while (cache[j].key)
          j = (j + 1) & (capacity - 1);
        cache[j] = old[i];
      }
    free(old);
  }
  entry *e = lookup(slot, key);
  if (!e->key) {
    known++;
    e->key = ((U)slot << 32) | u3r_mug(key);
    e->check = ((U)u3r_mug(u3h(key)) << 32) | u3r_mug(u3t(key));
  }
  e->value = acc;
}
static FILE *output, *detail;
static u3a_road *road;

static U now_ns(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return (U)t.tv_sec * 1000000000 + t.tv_nsec;
}

static inline U mix(U h, U x) {
  h ^= x + 0x9e3779b97f4a7c15ULL;
  return ((h << 23) | (h >> 41)) * 0x94d049bb133111ebULL;
}

static inline void event(U tag, c3_h val) {
  if (detail && active && tag < 10) {
    c3_h e[] = {serial, tag, val, 0};
    u3_assert(fwrite(e, sizeof e, 1, detail) == 1);
  }
  U x = (tag << 32) | val;
  acc.a = mix(acc.a, x);
  acc.b = (acc.b + x + 1) * 0xd6e8feb86659fd93ULL;
  acc.b ^= acc.b >> 27;
  if (tag != 11)
    acc.local = mix(acc.local, x);
  if (tag < 10) {
    acc.bare = mix(acc.bare, x);
    if (tag < 7)
      acc.simple = mix(acc.simple, x);
  }
  if (tag != 11)
    acc.no_mint = mix(acc.no_mint, x);
  if (tag != 12)
    acc.no_nest = mix(acc.no_nest, x);
  if (tag <= 10)
    acc.no_ut = mix(acc.no_ut, x);
}

static c3_h erase(u3_noun x);
static int clean;
void lm_jet(u3_noun product, int kind, const char *name) {
  if (depth && product != u3_none) {
    c3_h mug = clean ? erase(product) : u3r_mug(product);
    event(10 + kind, mug);
    if (detail && active) {
      c3_h e[] = {serial, 10 + kind, mug, 0};
      if (selected && (uint64_t)ftello(detail) == selected * sizeof e) {
        u3_assert(c3y == u3du(product) && u3h(product) == c3__fork);
        unsigned index = 0;
        u3p(u3h_root) table = u3h_new();
        dump_members(u3t(product), &index, table);
        u3h_free(table);
      }
      memcpy(&e[3], name, strlen(name) < 4 ? strlen(name) : 4);
      u3_assert(fwrite(e, sizeof e, 1, detail) == 1);
    }
  }
}

// Structural screen only. Keep %dbug, replace its spot with zero.
static c3_h erase(u3_noun x) {
  if (c3n == u3du(x))
    return u3r_mug(x);
  unsigned i = x & ((1 << 22) - 1);
  c3_h mug = u3r_mug(x);
  if (normalized[i].mug == mug)
    return normalized[i].code;
  u3_noun l = u3h(x), r = u3t(x);
  c3_h a = erase(l);
  c3_h b = (l == c3__dbug && c3y == u3du(r))
               ? u3r_mug_both(u3r_mug(0), erase(u3t(r)))
               : erase(r);
  if (clean && l == c3__spot && c3y == u3du(r) && u3h(r) == 1)
    b = u3r_mug_both(u3r_mug(1), u3r_mug(0));
  c3_h h = u3r_mug_both(a, b);
  normalized[i].mug = mug;
  normalized[i].code = h;
  return h;
}

static void enter(unsigned kind, unsigned slot, u3_noun key, u3_weak hit) {
  u3_assert(depth < c3_array_len(frames));
  scope *f = &frames[depth++];
  f->parent = acc;
  f->slot = slot;
  f->kind = kind;
  acc = (digest){0};
  if (kind == 1) {
    u3_noun fields = u3t(key), tail = u3t(fields), rest = u3t(tail);
    u3_noun gen = u3h(u3t(rest));
    f->call = ++serial;
    f->gene = u3r_mug(gen);
    f->erased = erase(gen);
    f->vet = u3h(fields);
    f->sut = u3r_mug(u3h(tail));
    f->goal = u3r_mug(u3h(rest));
    f->bat = u3r_mug(u3t(u3t(rest)));
    f->start = lm_ops;
    f->ns = now_ns();
    ++active;
  }
  if (hit != u3_none) {
    entry *e = lookup(slot, key);
    if (e->key)
      acc = e->value;
    else {
      if (active)
        ++unknown;
      event(8, u3r_mug(hit));
    }
    lm_end(key, hit, -1);
  }
}

void lm_ut(int kind, u3_noun key, u3_weak hit) { enter(kind, 3, key, hit); }

void lm_end(u3_noun key, u3_noun product, int save) {
  u3_assert(depth);
  scope *f = &frames[--depth];
  if (save > 0)
    remember(f->slot, key);
  if (f->kind == 1) {
    --active;
    U row[] = {f->call,
               serial,
               lm_ops - f->start,
               now_ns() - f->ns,
               save < 0,
               f->vet,
               f->sut,
               f->goal,
               f->gene,
               f->erased,
               f->bat,
               u3r_mug(product),
               u3r_mug(u3h(product)),
               u3r_mug(u3t(product)),
               acc.a,
               acc.b,
               acc.bare,
               acc.no_mint,
               acc.no_nest,
               acc.no_ut,
               acc.local,
               acc.simple};
    u3_assert(1 == fwrite(row, sizeof row, 1, output));
  }
  digest sub = acc;
  acc = f->parent;
  if (depth) {
    U tag = 0xa5f9819a2937d811ULL + f->kind;
#define MERGE(field) acc.field = mix(acc.field, sub.field ^ tag)
    MERGE(a);
    acc.b = (acc.b ^ (sub.b + tag)) * 0xd6e8feb86659fd93ULL;
    MERGE(bare);
    MERGE(no_mint);
    MERGE(simple);
    if (f->kind >= 4)
      MERGE(no_ut);
    if (f->kind != 2)
      MERGE(no_nest);
    if (f->kind != 1)
      MERGE(local);
#undef MERGE
  }
}

void lm_begin(const char *file) {
  if (!road) {
    road = u3R;
    capacity = 1 << 17;
    cache = calloc(capacity, sizeof(*cache));
    u3_assert(cache);
  }
  u3_assert(road == u3R && !depth);
  if (getenv("LM_DETAIL")) {
    char name[512];
    snprintf(name, sizeof name, "%s.events", file);
    if (getenv("LM_FORK"))
      selected = strtoull(getenv("LM_FORK"), NULL, 10);
    detail = fopen(name, "wx");
    u3_assert(detail);
  }
  output = fopen(file, "wx");
  u3_assert(output);
  ford_hit = ford_miss = unknown = serial = 0;
  lm_ops = 0;
  clean = getenv("LM_CLEAN") != NULL;
  lm_on = getenv("LM_PLAIN") == NULL;
}

void lm_finish(void) {
  lm_on = 0;
  u3_assert(!depth && !active);
  u3_assert(!fclose(output));
  if (detail) {
    u3_assert(!fclose(detail));
    detail = 0;
  }
  fprintf(stderr, "calls=%u ops=%llu ford=%u/%u unknown=%u traces=%u\n", serial,
          (unsigned long long)lm_ops, ford_hit, ford_hit + ford_miss, unknown,
          known);
}

void lm_reset(void) {
  if (u3R->cax.har_p)
    u3h_free(u3R->cax.har_p);
  u3R->cax.har_p = 0;
}
