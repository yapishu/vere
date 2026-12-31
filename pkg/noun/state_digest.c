/// Optional replay measurement. Included by vortex.c with U3_STATE_DIGEST.
#include "urcrypt.h"
#include <time.h>

//  The fold returns fixed-size data, never a noun reference.
typedef struct { c3_y raw_y[32]; } _cv_value;

//  Small gaps can have many parents. Remember recent results during a
//  single walk, including their original gap so placement stays identical.
//  No noun is allocated, freed or relocated during the walk.
typedef struct {
  u3_noun   key;
  c3_h      gap_h, gen_h;
  _cv_value val_u;
} _cv_recent;

static _cv_recent* _cv_buf_u;
static c3_h _cv_gen_h;

static inline _cv_recent*
_cv_slot(_cv_recent* buf_u, u3_noun som)
{
  c3_h mix_h = (c3_h)som * 2654435769u;
  return &buf_u[mix_h >> 16];
}

//  One bit per home allocation unit. The set bits index a packed vector
//  in increasing address order. Never retain a pointer into this vector
//  across a mutation, including the evaluation of a sibling.
typedef struct {
  c3_d       map_d;
  _cv_value* val_u;
} _cv_group;

typedef struct {
  size_t     len_i;
  _cv_group* grp_u;
  c3_d       liv_d;
} _cv_cache;

static _cv_cache _cv_names;

static inline size_t
_cv_pos(u3_noun som)
{
  return u3a_to_off(som) >> u3a_min_log;
}

static inline size_t
_cv_rank(c3_d map_d, c3_d bit_d)
{
  return __builtin_popcountll(map_d & (bit_d - 1));
}

static inline int
_cv_get(size_t pos_i, _cv_value* out_u)
{
  _cv_group* grp_u = &_cv_names.grp_u[pos_i >> 6];
  c3_d bit_d = 1ULL << (pos_i & 63);
  if ( !(grp_u->map_d & bit_d) ) return 0;
  *out_u = grp_u->val_u[_cv_rank(grp_u->map_d, bit_d)];
  return 1;
}

static void
_cv_add(size_t pos_i, _cv_value val_u)
{
  _cv_group* grp_u = &_cv_names.grp_u[pos_i >> 6];
  c3_d bit_d = 1ULL << (pos_i & 63);
  size_t off_i = _cv_rank(grp_u->map_d, bit_d);
  size_t len_i = __builtin_popcountll(grp_u->map_d);
  u3_assert( !(grp_u->map_d & bit_d) );
  _cv_value* vec_u = c3_realloc(grp_u->val_u, (len_i + 1) * sizeof(val_u));
  memmove(vec_u + off_i + 1, vec_u + off_i, (len_i - off_i) * sizeof(val_u));
  vec_u[off_i] = val_u;
  grp_u->val_u = vec_u;
  grp_u->map_d |= bit_d;
  _cv_names.liv_d++;
}

void
u3v_digest_forget(u3_noun som)
{
  size_t pos_i = _cv_pos(som);
  if ( (pos_i >> 6) >= _cv_names.len_i ) return;
  _cv_group* grp_u = &_cv_names.grp_u[pos_i >> 6];
  c3_d bit_d = 1ULL << (pos_i & 63);
  if ( grp_u->map_d & bit_d ) {
    size_t off_i = _cv_rank(grp_u->map_d, bit_d);
    size_t len_i = __builtin_popcountll(grp_u->map_d);
    _cv_value* vec_u = grp_u->val_u;
    memmove(vec_u + off_i, vec_u + off_i + 1, (len_i - off_i - 1) * sizeof(*vec_u));
    grp_u->map_d ^= bit_d;
    if ( !grp_u->map_d ) {
      c3_free(vec_u);
      grp_u->val_u = 0;
    }
    _cv_names.liv_d--;
  }
}

void
u3v_digest_clear(void)
{
  for ( size_t i_i = 0; i_i < _cv_names.len_i; i_i++ ) {
    c3_free(_cv_names.grp_u[i_i].val_u);
  }
  c3_free(_cv_names.grp_u);
  memset(&_cv_names, 0, sizeof(_cv_names));
  c3_free(_cv_buf_u);
  _cv_buf_u = 0;
  _cv_gen_h = 0;
}

static void
_cv_grow(void)
{
  size_t len_i = 1 + (u3R->hat_p >> (u3a_min_log + 6));
  if ( len_i > _cv_names.len_i ) {
    size_t old_i = _cv_names.len_i;
    len_i = (len_i + 1023) & ~(size_t)1023;
    _cv_names.grp_u = c3_realloc(_cv_names.grp_u, len_i * sizeof(_cv_group));
    memset(_cv_names.grp_u + old_i, 0, (len_i - old_i) * sizeof(_cv_group));
    _cv_names.len_i = len_i;
  }
}

typedef struct {
  u3_noun   cel;
  _cv_value hed_u;
  c3_h      gap_h;
} _cv_frame;

typedef struct {
  c3_d cel_d, atm_d, hit_d, loc_d;
} _cv_stats;

//  Iterative postorder. A result carries the amount of work that must
//  be repeated to reconstruct it. Cached children contribute zero.
static _cv_value
_cv_fold(u3_noun som, c3_h cut_h, _cv_stats* sta_u,
         void (*atom_f)(u3_atom, _cv_value*),
         void (*cell_f)(const _cv_value*, _cv_value*))
{
  size_t cap_i = 1024, dep_i = 0;
  _cv_frame* stk_u = c3_malloc(cap_i * sizeof(*stk_u));
  _cv_value res_u;
  c3_h gap_h;
  _cv_grow();
  if ( !_cv_buf_u || UINT32_MAX == _cv_gen_h ) {
    c3_free(_cv_buf_u);
    _cv_buf_u = c3_calloc(65536 * sizeof(*_cv_buf_u));
    _cv_gen_h = 0;
  }
  c3_h gen_h = ++_cv_gen_h;
  for (;;) {
    gap_h = 0;
    _cv_recent* rec_u = _cv_slot(_cv_buf_u, som);
    if ( rec_u->gen_h == gen_h && rec_u->key == som ) {
      res_u = rec_u->val_u;
      gap_h = rec_u->gap_h;
      sta_u->loc_d++;
    }
    else if ( c3n == u3a_is_cat(som) && _cv_get(_cv_pos(som), &res_u) ) {
      sta_u->hit_d++;
    }
    else if ( c3y == u3du(som) ) {
      if ( dep_i == cap_i ) {
        cap_i *= 2;
        stk_u = c3_realloc(stk_u, cap_i * sizeof(*stk_u));
      }
      stk_u[dep_i].cel = som;
      stk_u[dep_i++].gap_h = UINT32_MAX;
      som = u3h(som);
      continue;
    }
    else {
      atom_f(som, &res_u);
      sta_u->atm_d++;
      if ( c3n == u3a_is_cat(som) && (1 == cut_h || u3r_met(3, som) >= 64) ) {
        _cv_add(_cv_pos(som), res_u);
      }
      else {
        *rec_u = (_cv_recent){som, 0, gen_h, res_u};
      }
    }
    while ( dep_i ) {
      _cv_frame* top_u = &stk_u[dep_i - 1];
      if ( UINT32_MAX == top_u->gap_h ) {
        top_u->hed_u = res_u;
        top_u->gap_h = gap_h;
        som = u3t(top_u->cel);
        break;
      }
      cell_f(&top_u->hed_u, &res_u);
      sta_u->cel_d++;
      gap_h += 1 + top_u->gap_h;
      if ( gap_h >= cut_h ) {
        _cv_add(_cv_pos(top_u->cel), res_u);
        gap_h = 0;
      }
      else {
        *_cv_slot(_cv_buf_u, top_u->cel) = (_cv_recent){top_u->cel, gap_h, gen_h, res_u};
      }
      dep_i--;
    }
    if ( !dep_i ) break;
  }
  c3_free(stk_u);
  return res_u;
}

static void
_cv_cell(const _cv_value* hed_u, _cv_value* tel_u)
{
  c3_y buf_y[65] = {1};
  memcpy(buf_y + 1, hed_u->raw_y, 32);
  memcpy(buf_y + 33, tel_u->raw_y, 32);
  urcrypt_shay(buf_y, sizeof(buf_y), tel_u->raw_y);
}

static void
_cv_atom(u3_atom a, _cv_value* out_u)
{
  c3_w len_w = u3r_met(3, a);
  c3_y buf_y[128];
  c3_y* dat_y = len_w < sizeof(buf_y) ? buf_y : c3_malloc((size_t)len_w + 1);
  dat_y[0] = 0;
  u3r_bytes(0, len_w, dat_y + 1, a);
  urcrypt_shay(dat_y, (size_t)len_w + 1, out_u->raw_y);
  if ( buf_y != dat_y ) c3_free(dat_y);
}

static c3_d
_cv_time(void)
{
  struct timespec now_u;
  clock_gettime(CLOCK_MONOTONIC, &now_u);
  return (c3_d)now_u.tv_sec * 1000000000 + now_u.tv_nsec;
}

void
u3v_digest(void)
{
  //  For differential tests, rebuild every Nth root from scratch.
  const char* mod_c = getenv("U3_DIGEST_FRESH");
  if ( mod_c ) {
    unsigned off_i, div_i;
    if (  2 != sscanf(mod_c, "%u/%u", &off_i, &div_i)
       || off_i >= div_i )
    {
      fprintf(stderr, "U3_DIGEST_FRESH expects remainder/divisor\n");
      exit(1);
    }
    if ( u3A->eve_d % div_i != off_i ) return;
    u3v_digest_clear();
  }
  c3_d beg_d = _cv_time();
  u3_assert( &u3H->rod_u == u3R );
  const char* gap_c = getenv("U3_DIGEST_GAP");
  unsigned cut_i = 8;
  char end_c;
  if ( gap_c && (1 != sscanf(gap_c, "%u%c", &cut_i, &end_c)
              || cut_i < 1 || cut_i > 1024) ) {
    fprintf(stderr, "U3_DIGEST_GAP expects an integer from 1 through 1024\n");
    exit(1);
  }
  c3_d old_d = _cv_names.liv_d;
  _cv_stats sta_u = {0};
  _cv_value res_u = _cv_fold(u3A->roc, cut_i, &sta_u, _cv_atom, _cv_cell);
  fprintf(stderr, "digest event=%" PRIc3_d " ns=%" PRIc3_d
                  " new=%" PRIc3_d " cached=%" PRIc3_d " sha256=",
          u3A->eve_d, _cv_time() - beg_d, _cv_names.liv_d - old_d, _cv_names.liv_d);
  for ( size_t i_i = 0; i_i < 32; i_i++ ) fprintf(stderr, "%02x", res_u.raw_y[i_i]);
  fprintf(stderr, " gap=%u cells=%" PRIc3_d " atoms=%" PRIc3_d " hits=%" PRIc3_d " local=%" PRIc3_d "\n",
          cut_i, sta_u.cel_d, sta_u.atm_d, sta_u.hit_d, sta_u.loc_d);
}
