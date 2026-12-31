/// Optional offline profile, included in nock.c after the opcode enum.
#include <time.h>

//  One tag per operand, measured in waves of call dispatch. An activation
//  can start when its subject, computed formula and controlling tests are
//  ready. Native entries into the evaluator form separate schedules.
typedef struct {
  c3_d id, parent, start, own, ops;
  u3_post prog;
  c3_h wave, gate, finish, base, first;
  int effect;
} _sw_frame;

typedef struct {
  u3_post prog;
  c3_h wave, count;
  c3_d ns, ops, plain;
} _sw_group;

typedef struct {
  c3_h left, right, ready;
} _sw_cell;

typedef struct {
  _sw_cell local[16], *cells;
  c3_h len, room;
  _sw_frame cur, frames[8], *stack;
  _sw_group small[16], *rows;
  c3_h tags[32], *values, depth, used, top, size, cap, slots;
  c3_d began, scope;
} _sw_eval;

static struct {
  c3_d start, covered, serial, scopes, jets, native, splits, inst;
  c3_d groups[6], count[6], ns[6], ops[6], plain[6];
  c3_h max;
  int active, trace;
} _sw;

static inline c3_d
_sw_clock(void)
{
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return (c3_d)now.tv_sec * 1000000000 + now.tv_nsec;
}

void
u3n_width_begin(void)
{
  memset(&_sw, 0, sizeof(_sw));
  _sw.trace = !!getenv("U3_WIDTH_LOG");
  _sw.active = 1;
  _sw.start = _sw_clock();
}

void
u3n_width_end(const char* name, c3_d event)
{
  c3_d elapsed = _sw_clock() - _sw.start;
  _sw.active = 0;
  fprintf(stderr, "width %s event=%llu elapsed=%llu scopes=%llu jets=%llu native=%llu"
                  " splits=%llu max=%u instructions=%llu",
          name, (unsigned long long)event, (unsigned long long)elapsed,
          (unsigned long long)_sw.scopes, (unsigned long long)_sw.jets,
          (unsigned long long)_sw.native, (unsigned long long)_sw.splits,
          _sw.max, (unsigned long long)_sw.inst);
  for ( int i = 0; i < 6; i++ ) {
    fprintf(stderr, " w%u=%llu,%llu,%llu,%llu,%llu", 1u << i,
            (unsigned long long)_sw.groups[i], (unsigned long long)_sw.count[i],
            (unsigned long long)_sw.ns[i], (unsigned long long)_sw.ops[i],
            (unsigned long long)_sw.plain[i]);
  }
  fprintf(stderr, "\n");
}

static void
_sw_flush(_sw_eval* s)
{
  for ( c3_h i = 0; i < s->slots; i++ ) {
    _sw_group* r = &s->rows[i];
    if ( r->count ) {
      int b = c3_min(5, 31 - __builtin_clz(r->count));
      _sw.groups[b]++;
      _sw.count[b] += r->count;
      _sw.ns[b] += r->ns;
      _sw.ops[b] += r->ops;
      _sw.plain[b] += r->plain;
      _sw.max = c3_max(_sw.max, r->count);
    }
  }
}

static inline _sw_group*
_sw_row(_sw_eval* s, u3_post prog, c3_h wave)
{
  c3_h i = ((c3_h)prog * 2654435769u) ^ (wave * 2246822519u);
  for (;;) {
    _sw_group* g = &s->rows[i & (s->slots - 1)];
    if ( !g->count || (g->wave == wave && g->prog == prog) ) return g;
    i++;
  }
}

//  Scratch allocations live on this road so that a bail releases them.
static void
_sw_expand(_sw_eval* s)
{
  c3_h n = s->slots;
  _sw_group* old = s->rows;
  if ( n >= (1u << 19) ) {
    _sw_flush(s);
    _sw.splits++;
    s->used = 0;
    memset(old, 0, n * sizeof(*old));
    return;
  }
  s->slots *= 2;
  s->rows = u3a_malloc(s->slots * sizeof(*old));
  memset(s->rows, 0, s->slots * sizeof(*old));
  for ( c3_h i = 0; i < n; i++ ) {
    if ( old[i].count ) *_sw_row(s, old[i].prog, old[i].wave) = old[i];
  }
  if ( old != s->small ) u3a_free(old);
}

static void
_sw_record(_sw_eval* s)
{
  _sw_frame* f = &s->cur;
  if ( 2 * s->used >= s->slots ) _sw_expand(s);
  _sw_group* g = _sw_row(s, f->prog, f->wave);
  if ( !g->count++ ) {
    g->prog = f->prog;
    g->wave = f->wave;
    s->used++;
  }
  g->ns += f->own;
  g->ops += f->ops;
  if ( !f->effect ) g->plain += f->own;
  if ( _sw.trace ) {
    if ( g->count == 16 ) {
      u3n_prog* prog = u3to(u3n_prog, f->prog);
      fprintf(stderr, "width-program %llu %llu %u ",
              (unsigned long long)s->scope, (unsigned long long)f->prog,
              prog->byc_u.len_w);
      for ( c3_h i = 0; i < c3_min(128, prog->byc_u.len_w); i++ ) {
        fprintf(stderr, "%02x", prog->byc_u.ops_y[i]);
      }
      fprintf(stderr, "\n");
    }
    fprintf(stderr, "width-call %llu %llu %llu %llu %u %u %llu %llu %d\n",
            (unsigned long long)s->scope, (unsigned long long)f->id,
            (unsigned long long)f->parent, (unsigned long long)f->prog,
            f->wave, f->finish, (unsigned long long)f->own,
            (unsigned long long)f->ops, f->effect);
  }
}

static void
_sw_open(_sw_eval* s, u3n_prog* p)
{
  s->began = _sw_clock() - _sw.covered;
  s->scope = ++_sw.scopes;
  s->len = 0;
  s->room = 16;
  s->cells = s->local;
  s->stack = s->frames;
  s->depth = s->used = 0;
  s->size = 8;
  s->slots = 16;
  s->rows = s->small;
  memset(s->rows, 0, sizeof(s->small));
  s->values = s->tags;
  s->cap = 32;
  s->top = s->values[1] = 1;
  s->cur = (_sw_frame){.prog=u3of(u3n_prog,p), .id=++_sw.serial,
                       .wave=1, .gate=1, .finish=1, .base=1,
                       .start=_sw_clock() - _sw.covered};
}

static inline c3_d
_sw_pause(_sw_eval* s)
{
  c3_d now = _sw_clock() - _sw.covered;
  s->cur.own += now - s->cur.start;
  return now;
}

//  A tag is a readiness wave or the index of a pair assembled during
//  this activation. Projecting the latter discards the unused field.
#define SW_PAIR (1u << 31)

static inline c3_h
_sw_ready(_sw_eval* s, c3_h tag)
{
  return tag & SW_PAIR ? s->cells[tag ^ SW_PAIR].ready : tag;
}

static inline c3_h
_sw_part(_sw_eval* s, c3_h tag, int right)
{
  if ( !(tag & SW_PAIR) ) return tag;
  _sw_cell* cel = &s->cells[tag ^ SW_PAIR];
  return right ? cel->right : cel->left;
}

static inline c3_h
_sw_join(_sw_eval* s, c3_h a, c3_h b)
{
  c3_h aw = _sw_ready(s, a), bw = _sw_ready(s, b);
  return c3_max(aw, bw);
}

static c3_h
_sw_cons(_sw_eval* s, c3_h a, c3_h b)
{
  if ( a == b && !(a & SW_PAIR) ) return a;
  if ( s->len == s->room ) {
    _sw_cell* more = u3a_malloc(2 * s->room * sizeof(*more));
    memcpy(more, s->cells, s->room * sizeof(*more));
    if ( s->cells != s->local ) u3a_free(s->cells);
    s->cells = more;
    s->room *= 2;
  }
  s->cells[s->len] = (_sw_cell){a, b, _sw_join(s, a, b)};
  return SW_PAIR | s->len++;
}

static inline void
_sw_frag(_sw_eval* s, u3_noun axis)
{
  c3_h tag = s->values[s->top];
  if ( tag & SW_PAIR ) {
    if ( c3y == u3a_is_cat(axis) && axis && axis <= UINT32_MAX ) {
      int i = 31 - __builtin_clz((c3_h)axis);
      while ( i && (tag & SW_PAIR) ) {
        tag = _sw_part(s, tag, 1 & (axis >> --i));
      }
    }
    else tag = _sw_ready(s, tag);
    s->values[s->top] = tag;
  }
}

static inline void
_sw_call(_sw_eval* s, u3n_prog* p, int tail)
{
  c3_h w = 1 + _sw_join(s, s->cur.gate, s->values[s->top]);
  u3_assert(w < SW_PAIR);
  c3_d parent = s->cur.id;
  if ( tail ) {
    u3_assert(s->top == s->cur.base);
    s->len = s->cur.first;
    _sw_record(s);
  }
  else {
    if ( s->depth == s->size ) {
      _sw_frame* arr = u3a_malloc(2 * s->size * sizeof(*arr));
      memcpy(arr, s->stack, s->size * sizeof(*arr));
      if ( s->stack != s->frames ) u3a_free(s->stack);
      s->stack = arr;
      s->size *= 2;
    }
    s->stack[s->depth++] = s->cur;
  }
  c3_h finish = tail ? c3_max(w, s->cur.finish) : w;
  s->values[s->top] = w;
  s->cur = (_sw_frame){.prog=u3of(u3n_prog,p), .id=++_sw.serial,
                       .parent=parent, .wave=w, .gate=w, .finish=finish, .first=s->len,
                       .base=s->top, .start=_sw_clock() - _sw.covered};
}

static void
_sw_return(_sw_eval* s)
{
  _sw_pause(s);
  u3_assert(s->top == s->cur.base);
  _sw_record(s);
  if ( s->depth ) {
    c3_h fin = s->cur.finish;
    s->len = s->cur.first;
    s->cur = s->stack[--s->depth];
    s->values[s->top] = fin;
    s->cur.finish = c3_max(s->cur.finish, fin);
    s->cur.start = _sw_clock() - _sw.covered;
  }
  else {
    _sw_flush(s);
    if ( s->cells != s->local ) u3a_free(s->cells);
    if ( s->stack != s->frames ) u3a_free(s->stack);
    if ( s->values != s->tags ) u3a_free(s->values);
    if ( s->rows != s->small ) u3a_free(s->rows);
    //  Nested burns are removed from the enclosing native interval.
    _sw.covered = _sw_clock() - s->began;
  }
}

static inline void
_sw_jet(_sw_eval* s, c3_d before, int hit)
{
  c3_d after = _sw_clock() - _sw.covered;
  if ( hit ) {
    c3_h w = 1 + _sw_join(s, s->cur.gate, s->values[s->top]);
    u3_assert(w < SW_PAIR);
    _sw.native += after - before;
    _sw.jets++;
    s->cur.finish = c3_max(s->cur.finish, w);
    s->values[s->top] = w;
    s->cur.start = after;
  }
  else {
    s->cur.own += after - before;
  }
}

static inline c3_h
_sw_edit(_sw_eval* s, c3_y op, c3_h old, c3_h val)
{
  switch ( op ) {
    case AUTO: case AULT: return _sw_cons(s, old, val);
    case MUTH: case KUTH: return _sw_cons(s, val, _sw_part(s, old, 1));
    case MUTT: case KUTT: return _sw_cons(s, _sw_part(s, old, 0), val);
    case MUSM: case KUSM: {
      c3_h ctx = _sw_part(s, _sw_part(s, old, 1), 1);
      c3_h hed = _sw_part(s, old, 0);
      return _sw_cons(s, hed, _sw_cons(s, val, ctx));
    }
    default: return _sw_join(s, old, val);
  }
}

//  Mirror operand flow, independent of the real stack's direction.
//  Generic edits and unrecognized projections keep the whole dependency.
static inline void
_sw_step(_sw_eval* s, c3_y op)
{
  _sw.inst++;
  s->cur.ops++;
  if ( s->top + 2 >= s->cap ) {
    c3_h* arr = u3a_malloc(2 * s->cap * sizeof(*arr));
    memcpy(arr, s->values, s->cap * sizeof(*arr));
    if ( s->values != s->tags ) u3a_free(s->values);
    s->values = arr;
    s->cap *= 2;
  }
  c3_h* p = &s->values[s->top];
  c3_h a = p[0];
  switch ( op ) {
    case HEAD: case TAIL:
      p[1] = _sw_part(s, a, op == TAIL); s->top++; break;
    case HELD: case TALL:
      p[0] = _sw_part(s, a, op == TALL); break;
    case COPY: case FABK: case FASK: case FIBK: case FISK:
      p[1] = a; s->top++; break;
    case LIT0: case LIT1: case LITB: case LITS: case LIBK: case LISK:
      p[1] = s->cur.gate; s->top++; break;
    case LIL0: case LIL1: case LILB: case LILS: case LIBL: case LISL:
      p[0] = s->cur.gate; break;
    case SWAP:
      p[0] = p[-1]; p[-1] = a; break;
    case TOSS:
      s->top--; break;
    case SNOC:
      p[0] = _sw_cons(s, a, p[-1]); break;
    case SNOL:
      p[-1] = _sw_cons(s, a, p[-1]); s->top--; break;
    case SAMC: case DEEP: case BUMP: case SAM0: case SAM1:
    case SAMB: case SAMS: case SANB: case SANS:
      p[0] = _sw_ready(s, a); break;
    case WILS: case BALT: case SALT: case HILL: case HINL: case SAVE:
      s->cur.effect = 1;
      __attribute__((fallthrough));
    case AULT: case NOLK: case NOCT: case SALM:
    case MUTH: case MUTT: case MUSM: case MUTB: case MUTS: case MITB: case MITS:
      p[-1] = _sw_edit(s, op, p[-1], a); s->top--; break;
    case WISH: case BAST: case SAST: case HILK: case HINK:
      s->cur.effect = 1;
      __attribute__((fallthrough));
    case AUTO: case SAME: case NOCK: case KUTH: case KUTT: case KUSM:
    case KUTB: case KUTS: case KITB: case KITS:
      a = _sw_edit(s, op, p[-2], a); p[-2] = p[-1]; p[-1] = a; s->top--; break;
    case SLOG: case HECK: case BUSH: case SUSH:
      s->cur.effect = 1;
      __attribute__((fallthrough));
    case SBIN: case SINS: case SWIN:
      s->cur.gate = _sw_join(s, s->cur.gate, a); s->top--; break;
    case SKIB: case SKIS:
      p[1] = a; s->top++;
      __attribute__((fallthrough));
    case SLIB: case SLIS: case DROP:
      s->cur.effect = 1; break;
    case HILB: case HILS:
      s->cur.effect = 1; p[1] = p[2] = a; s->top += 2; break;
    case HINB: case HINS:
      s->cur.effect = 1; p[1] = p[0] = _sw_join(s, a, p[-1]); s->top++; break;
    default: break;
  }
}
