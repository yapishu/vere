/// Optional replay measurement. Included by vortex.c with U3_STATE_DIGEST.
#include "urcrypt.h"
#include <time.h>

//  An atom names its minimal little-endian bytes, prefixed by 0.
//  A cell names 1 followed by the two ordered 32-byte child names.
//  Nothing here participates in evaluation, equality or persistence.
typedef union {
  c3_y raw_y[32];
  c3_h nex_h;
} _cv_hash;

//  Map a home noun's allocation unit to a 32-bit index. Index zero
//  means absent. Keep hashes in blocks so growth leaves them in place.
typedef struct {
  size_t   len_i;
  c3_h*    idx_h;
  _cv_hash* blk_u[65536];
  c3_h     top_h, fre_h;
  c3_d     liv_d;
} _cv_cache;

static _cv_cache _cv_names;

static inline _cv_hash*
_cv_get(c3_h idx_h)
{
  return &_cv_names.blk_u[idx_h >> 16][idx_h & 65535];
}

static inline size_t
_cv_pos(u3_noun som)
{
  return u3a_to_off(som) >> u3a_min_log;
}

void
u3v_digest_forget(u3_noun som)
{
  size_t pos_i = _cv_pos(som);
  if ( pos_i < _cv_names.len_i ) {
    c3_h idx_h = _cv_names.idx_h[pos_i];
    if ( idx_h ) {
      _cv_names.idx_h[pos_i] = 0;
      _cv_get(idx_h)->nex_h = _cv_names.fre_h;
      _cv_names.fre_h = idx_h;
      _cv_names.liv_d--;
    }
  }
}

void
u3v_digest_clear(void)
{
  for ( size_t i_i = 0; i_i < 65536 && _cv_names.blk_u[i_i]; i_i++ ) {
    c3_free(_cv_names.blk_u[i_i]);
  }
  c3_free(_cv_names.idx_h);
  memset(&_cv_names, 0, sizeof(_cv_names));
}

static _cv_hash*
_cv_add(u3_noun som)
{
  c3_h idx_h = _cv_names.fre_h;
  if ( idx_h ) {
    _cv_names.fre_h = _cv_get(idx_h)->nex_h;
  }
  else {
    u3_assert( UINT32_MAX != _cv_names.top_h );
    idx_h = ++_cv_names.top_h;
    if ( !_cv_names.blk_u[idx_h >> 16] ) {
      _cv_names.blk_u[idx_h >> 16] = c3_malloc(65536 * sizeof(_cv_hash));
    }
  }
  _cv_names.idx_h[_cv_pos(som)] = idx_h;
  _cv_names.liv_d++;
  return _cv_get(idx_h);
}

static void
_cv_atom(u3_atom a, c3_y out_y[32])
{
  c3_w len_w = u3r_met(3, a);
  c3_y buf_y[128];
  c3_y* dat_y = len_w < sizeof(buf_y) ? buf_y : c3_malloc((size_t)len_w + 1);
  dat_y[0] = 0;
  u3r_bytes(0, len_w, dat_y + 1, a);
  urcrypt_shay(dat_y, (size_t)len_w + 1, out_y);
  if ( buf_y != dat_y ) c3_free(dat_y);
}

static void
_cv_read(u3_noun som, c3_y out_y[32])
{
  if ( c3y == u3a_is_cat(som) ) {
    _cv_atom(som, out_y);
  }
  else {
    c3_h idx_h = _cv_names.idx_h[_cv_pos(som)];
    u3_assert( idx_h );
    memcpy(out_y, _cv_get(idx_h)->raw_y, 32);
  }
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
  size_t len_i = 1 + (u3R->hat_p >> u3a_min_log);
  if ( len_i > _cv_names.len_i ) {
    size_t old_i = _cv_names.len_i;
    len_i = (len_i + 65535) & ~(size_t)65535;
    _cv_names.idx_h = c3_realloc(_cv_names.idx_h, len_i * sizeof(c3_h));
    memset(_cv_names.idx_h + old_i, 0, (len_i - old_i) * sizeof(c3_h));
    _cv_names.len_i = len_i;
  }

  //  Iterative postorder. A hit prunes an entire unchanged subgraph.
  size_t cap_i = 1024, dep_i = 0;
  u3_noun* stk = c3_malloc(cap_i * sizeof(*stk));
  c3_d old_d = _cv_names.liv_d;
  stk[dep_i++] = u3A->roc;
  while ( dep_i ) {
    u3_noun som = stk[--dep_i];
    if ( u3_none == som ) {
      som = stk[--dep_i];
      c3_y buf_y[65] = {1};
      _cv_read(u3h(som), buf_y + 1);
      _cv_read(u3t(som), buf_y + 33);
      urcrypt_shay(buf_y, sizeof(buf_y), _cv_add(som)->raw_y);
    }
    else if ( c3n == u3a_is_cat(som) ) {
      u3_assert( _cv_pos(som) < _cv_names.len_i );
      if ( _cv_names.idx_h[_cv_pos(som)] ) continue;
      if ( c3y == u3du(som) ) {
        if ( dep_i + 4 > cap_i ) {
          cap_i *= 2;
          stk = c3_realloc(stk, cap_i * sizeof(*stk));
        }
        stk[dep_i++] = som;
        stk[dep_i++] = u3_none;
        stk[dep_i++] = u3t(som);
        stk[dep_i++] = u3h(som);
      }
      else {
        _cv_atom(som, _cv_add(som)->raw_y);
      }
    }
  }
  c3_free(stk);
  c3_y res_y[32];
  _cv_read(u3A->roc, res_y);
  fprintf(stderr, "digest event=%" PRIc3_d " ns=%" PRIc3_d
                  " new=%" PRIc3_d " cached=%" PRIc3_d " sha256=",
          u3A->eve_d, _cv_time() - beg_d, _cv_names.liv_d - old_d, _cv_names.liv_d);
  for ( size_t i_i = 0; i_i < 32; i_i++ ) fprintf(stderr, "%02x", res_y[i_i]);
  fprintf(stderr, "\n");
}
