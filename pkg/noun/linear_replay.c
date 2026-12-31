/// Optional, non-security replay telemetry. Included by vortex.c.
//  F([a b]) = L F(a) + R F(b). The zero vector represents an absent
//  branch (u3_none), which is distinct from the Nock atom zero.
//  Fixed public coefficients make runs comparable. A match proves nothing
//  about equality. This probe never replaces a mug check or names a noun.
#include "urcrypt.h"
#include <time.h>
#define LINEAR_PRIME ((1ULL << 61) - 1)
#define LINEAR_SLOTS (1u << 16)

typedef struct { c3_d x_d, y_d; } _linear_vec;
typedef __uint128_t _linear_wide;

static inline c3_d
_linear_reduce(_linear_wide a)
{
  //  At most four products of elements below 2^61.
  c3_d b = (a & LINEAR_PRIME) + (a >> 61);
  b = (b & LINEAR_PRIME) + (b >> 61);
  return (b >= LINEAR_PRIME) ? b - LINEAR_PRIME : b;
}

static inline _linear_vec
_linear_add(_linear_vec a, _linear_vec b)
{
  return (_linear_vec){_linear_reduce(a.x_d + b.x_d),
                       _linear_reduce(a.y_d + b.y_d)};
}

static inline _linear_vec
_linear_sub(_linear_vec a, _linear_vec b)
{
  return (_linear_vec){_linear_reduce(a.x_d + LINEAR_PRIME - b.x_d),
                       _linear_reduce(a.y_d + LINEAR_PRIME - b.y_d)};
}

static inline _linear_vec
_linear_cell(_linear_vec h, _linear_vec t)
{
  _linear_wide a = h.x_d, b = h.y_d, c = t.x_d, d = t.y_d;
  return (_linear_vec){
    _linear_reduce(0x0a39378e1e7ea419ULL * a + 0x1e7165ff80a4df5aULL * b
                 + 0x1c4ab5991a466884ULL * c + 0x1ca2429039292d22ULL * d),
    _linear_reduce(0x14b5d8f28306d03bULL * a + 0x1e7e9249dc28ff90ULL * b
                 + 0x13e332a099dd251dULL * c + 0x0d75ad7c8e7aa6e9ULL * d)
  };
}

//  Match linhash.py's BLAKE2b-128 of the minimal little-endian bytes.
//  urcrypt reverses the message, key and output at its API boundary.
static _linear_vec
_linear_atom(u3_noun a)
{
  if ( u3_none == a ) return (_linear_vec){0};
  c3_w len_w = u3r_met(3, a);
  c3_y buf_y[128], key_y[64] = {'p','i','h','s'}, out_y[16];
  c3_y* dat_y = len_w <= sizeof(buf_y) ? buf_y : c3_malloc(len_w);
  u3r_bytes(0, len_w, dat_y, a);
  for ( c3_w i_w = 0; i_w < len_w / 2; i_w++ ) {
    c3_y tmp_y = dat_y[i_w];
    dat_y[i_w] = dat_y[len_w - i_w - 1];
    dat_y[len_w - i_w - 1] = tmp_y;
  }
  int err = urcrypt_blake2(len_w, dat_y, 4, key_y, sizeof(out_y), out_y);
  if ( buf_y != dat_y ) c3_free(dat_y);
  u3_assert(!err);
  _linear_wide val = 0;
  for ( int i = 0; i < 16; i++ ) val = (val << 8) | out_y[i];
  val = _linear_reduce((val & LINEAR_PRIME) + (val >> 61));
  return (_linear_vec){_linear_reduce(val * 0x12527bd1c88b2875ULL),
                       _linear_reduce(val * 0x1af4f4798c3d5f16ULL)};
}

typedef struct {
  u3_noun old, now;
  _linear_vec val_u;
} _linear_pair;

typedef struct {
  _linear_pair par_u;
  int          tel_i;
} _linear_frame;

typedef struct {
  c3_d work_d, skip_d, hit_d, saved_d, reuse_d;
} _linear_stats;

static inline int
_linear_is_cell(u3_noun a)
{
  return u3_none != a && c3y == u3du(a);
}

static inline size_t
_linear_slot(u3_noun old, u3_noun now)
{
  c3_h mix_h = (c3_h)old * 2246822519u + (c3_h)now * 2654435769u;
  return mix_h >> 16;
}

//  A walk owns its stack and a bounded, direct-mapped scratch table.
//  Pair identity, never a fingerprint, authorizes a scratch hit.
//  Compute F(now) - F(old). On a budget overrun discard the partial sum.
static int
_linear_walk(u3_noun old, u3_noun now, c3_d lim_d,
             _linear_vec* out_u, _linear_stats* sta_u)
{
  _linear_frame loc_u[128];
  _linear_frame* stk_u = loc_u;
  size_t dep_i = 0, cap_i = sizeof(loc_u) / sizeof(*loc_u);
  _linear_pair* tab_u = 0;
  _linear_vec res_u;
  int ok_i = 0;
  for (;;) {
    if ( old == now ) {
      sta_u->skip_d++;
      res_u = (_linear_vec){0};
    }
    else {
      if ( sta_u->work_d >= lim_d ) break;
      if ( 1024 == sta_u->work_d ) {
        tab_u = c3_calloc(LINEAR_SLOTS * sizeof(*tab_u));
      }
      sta_u->work_d++;
      _linear_pair* p = tab_u ? &tab_u[_linear_slot(old, now)] : 0;
      if ( p && p->old == old && p->now == now ) {
        sta_u->hit_d++;
        res_u = p->val_u;
      }
      else if ( _linear_is_cell(old) || _linear_is_cell(now) ) {
        if ( dep_i == cap_i ) {
          cap_i *= 2;
          _linear_frame* tmp_u = c3_malloc(cap_i * sizeof(*stk_u));
          memcpy(tmp_u, stk_u, dep_i * sizeof(*stk_u));
          if ( stk_u != loc_u ) c3_free(stk_u);
          stk_u = tmp_u;
        }
        stk_u[dep_i++] = (_linear_frame){.par_u = {.old=old, .now=now}};
        old = _linear_is_cell(old) ? u3h(old) : u3_none;
        now = _linear_is_cell(now) ? u3h(now) : u3_none;
        continue;
      }
      else {
        res_u = _linear_sub(_linear_atom(now), _linear_atom(old));
      }
    }

    while ( dep_i ) {
      _linear_frame* top_u = &stk_u[dep_i - 1];
      old = top_u->par_u.old;
      now = top_u->par_u.now;
      if ( !top_u->tel_i ) {
        top_u->tel_i = 1;
        top_u->par_u.val_u = res_u;
        old = _linear_is_cell(old) ? u3t(old) : u3_none;
        now = _linear_is_cell(now) ? u3t(now) : u3_none;
        break;
      }
      res_u = _linear_cell(top_u->par_u.val_u, res_u);
      //  A cell replacing an atom also removes the atom at this axis.
      if ( !_linear_is_cell(old) && u3_none != old ) {
        res_u = _linear_sub(res_u, _linear_atom(old));
      }
      if ( !_linear_is_cell(now) && u3_none != now ) {
        res_u = _linear_add(res_u, _linear_atom(now));
      }
      if ( tab_u ) tab_u[_linear_slot(old, now)] = (_linear_pair){old, now, res_u};
      dep_i--;
    }
    if ( !dep_i ) {
      *out_u = res_u;
      ok_i = 1;
      break;
    }
  }
  c3_free(tab_u);
  if ( stk_u != loc_u ) c3_free(stk_u);
  return ok_i;
}

static _linear_vec _linear_state;
static c3_d _linear_limit;
static unsigned _linear_rem, _linear_div;

//  Optional sparse column for full walks. A zero cut disables it. A slot
//  can only name a live home cell, and never owns a reference to it.
typedef struct {
  u3_noun key;
  _linear_vec val_u;
} _linear_saved;

static _linear_saved* _linear_tab_u;
static c3_h _linear_cut_h;

void
u3v_linear_clear(void)
{
  c3_free(_linear_tab_u);
  _linear_tab_u = 0;
}

void
u3v_linear_forget(u3_noun som)
{
  if ( _linear_tab_u ) {
    _linear_saved* p = &_linear_tab_u[_linear_slot(0, som)];
    if ( p->key == som ) p->key = 0;
  }
}

typedef struct {
  u3_noun     cel;
  _linear_vec hed_u;
  c3_h        gap_h;
  int         shared_i;
} _linear_node;

//  A full walk uses a temporary map only for multiply referenced cells.
//  A small direct-mapped atom cache avoids mixing common atoms repeatedly.
#define NAME _linear_shared
#define KEY_TY u3_noun
#define VAL_TY _linear_vec
#define HASH_FN vt_hash_integer
#define CMPR_FN vt_cmpr_integer
#include "verstable.h"

static _linear_vec
_linear_full(u3_noun now, _linear_stats* sta_u, c3_h cut_h)
{
  _linear_shared map_u;
  _linear_shared_init(&map_u);
  if ( cut_h && !_linear_tab_u ) {
    _linear_tab_u = c3_calloc(LINEAR_SLOTS * sizeof(*_linear_tab_u));
  }
  _linear_saved* atm_u = c3_calloc(LINEAR_SLOTS * sizeof(*atm_u));
  size_t dep_i = 0, cap_i = 1024;
  _linear_node* stk_u = c3_malloc(cap_i * sizeof(*stk_u));
  _linear_vec val_u;
  c3_h gap_h;
  for (;;) {
    gap_h = 0;
    sta_u->work_d++;
    if ( c3n == u3du(now) ) {
      _linear_saved* p = &atm_u[_linear_slot(0, now)];
      if ( p->key == now + 1 ) {
        val_u = p->val_u;
      }
      else {
        val_u = _linear_atom(now);
        *p = (_linear_saved){now + 1, val_u};
      }
    }
    else if ( cut_h && _linear_tab_u[_linear_slot(0, now)].key == now ) {
      val_u = _linear_tab_u[_linear_slot(0, now)].val_u;
      sta_u->reuse_d++;
    }
    else {
      int shared = !u3a_lose_ends(now);
      _linear_shared_itr it;
      if ( shared && !_linear_shared_is_end(it = _linear_shared_get(&map_u, now)) ) {
        sta_u->hit_d++;
        val_u = it.data->val;
      }
      else {
        if ( dep_i == cap_i ) {
          cap_i *= 2;
          stk_u = c3_realloc(stk_u, cap_i * sizeof(*stk_u));
        }
        stk_u[dep_i++] = (_linear_node){.cel=now, .gap_h=UINT32_MAX, .shared_i=shared};
        now = u3h(now);
        continue;
      }
    }
    while ( dep_i ) {
      _linear_node* p = &stk_u[dep_i - 1];
      if ( UINT32_MAX == p->gap_h ) {
        p->gap_h = gap_h;
        p->hed_u = val_u;
        now = u3t(p->cel);
        break;
      }
      val_u = _linear_cell(p->hed_u, val_u);
      if ( cut_h ) {
        gap_h += 1 + p->gap_h;
        if ( gap_h >= cut_h ) {
          _linear_tab_u[_linear_slot(0, p->cel)] = (_linear_saved){p->cel, val_u};
          sta_u->saved_d++;
          gap_h = 0;
        }
      }
      if ( p->shared_i ) {
        _linear_shared_itr it = _linear_shared_insert(&map_u, p->cel, val_u);
        u3_assert(!_linear_shared_is_end(it));
      }
      dep_i--;
    }
    if ( !dep_i ) break;
  }
  _linear_shared_cleanup(&map_u);
  c3_free(atm_u);
  c3_free(stk_u);
  return val_u;
}

static c3_d
_linear_time(void)
{
  struct timespec now_u;
  clock_gettime(CLOCK_MONOTONIC, &now_u);
  return (c3_d)now_u.tv_sec * 1000000000 + now_u.tv_nsec;
}

void
u3v_linear_event(c3_d eve_d, u3_noun old, u3_noun now)
{
  u3_assert(&u3H->rod_u == u3R);
  c3_d beg_d = _linear_time();
  _linear_stats dif_u = {0}, ful_u = {0};
  _linear_vec del_u;
  const char* how_c;
  if (  _linear_limit && u3_none != old
     && _linear_walk(old, now, _linear_limit, &del_u, &dif_u) ) {
    _linear_state = _linear_add(_linear_state, del_u);
    how_c = "delta";
  }
  else {
    _linear_state = _linear_full(now, &ful_u, _linear_cut_h);
    how_c = (u3_none == old) ? "initial" : "fallback";
  }
  fprintf(stderr, "linear event=%" PRIc3_d " ns=%" PRIc3_d " mode=%s"
                  " pairs=%" PRIc3_d " skipped=%" PRIc3_d " full=%" PRIc3_d
                  " hits=%" PRIc3_d " saved=%" PRIc3_d " reuse=%" PRIc3_d
                  " value=%016" PRIx64 "%016" PRIx64 "\n",
          eve_d, _linear_time() - beg_d, how_c, dif_u.work_d, dif_u.skip_d,
          ful_u.work_d, dif_u.hit_d + ful_u.hit_d,
          ful_u.saved_d, ful_u.reuse_d, _linear_state.x_d, _linear_state.y_d);
  if ( _linear_div && eve_d % _linear_div == _linear_rem ) {
    _linear_stats chk_u = {0};
    _linear_vec ref_u = _linear_full(now, &chk_u, 0);
    if ( ref_u.x_d != _linear_state.x_d || ref_u.y_d != _linear_state.y_d ) {
      fprintf(stderr, "linear mismatch at %" PRIc3_d "\n", eve_d);
      exit(1);
    }
    fprintf(stderr, "linear verified=%" PRIc3_d "\n", eve_d);
  }
}

//  Keep the measurement beside the disposable checkpoint in the replay
//  log. Restoring it is explicit. Never read it during normal boot.
void
u3v_linear_snapshot(void)
{
  fprintf(stderr, "linear snapshot=v1-%" PRIc3_d "-%x-%" PRIx64 "-%" PRIx64 "\n",
          u3A->eve_d, u3r_mug(u3A->roc), _linear_state.x_d, _linear_state.y_d);
}

void
u3v_linear_start(void)
{
  u3v_linear_clear();
  _linear_cut_h = _linear_rem = _linear_div = 0;
  _linear_limit = 4096;
  const char* cut_c = getenv("U3_LINEAR_CUT");
  const char* lim_c = getenv("U3_LINEAR_LIMIT");
  const char* ver_c = getenv("U3_LINEAR_VERIFY");
  const char* sav_c = getenv("U3_LINEAR_START");
  char end_c;
  if ( cut_c && (1 != sscanf(cut_c, "%7u%c", &_linear_cut_h, &end_c)
              || _linear_cut_h > 1048576) ) {
    fprintf(stderr, "U3_LINEAR_CUT expects an integer from 0 through 1048576\n");
    exit(1);
  }
  if ( lim_c && (1 != sscanf(lim_c, "%10" SCNu64 "%c", &_linear_limit, &end_c)
              || _linear_limit > UINT32_MAX) ) {
    fprintf(stderr, "U3_LINEAR_LIMIT expects an unsigned 32-bit count\n");
    exit(1);
  }
  if ( ver_c && (2 != sscanf(ver_c, "%9u/%9u%c", &_linear_rem, &_linear_div, &end_c)
              || _linear_rem >= _linear_div) ) {
    fprintf(stderr, "U3_LINEAR_VERIFY expects remainder/divisor\n");
    exit(1);
  }
  if ( sav_c ) {
    c3_d eve_d;
    c3_h mug_h;
    if ( 4 != sscanf(sav_c, "v1-%20" SCNu64 "-%8x-%16" SCNx64 "-%16" SCNx64 "%c",
                     &eve_d, &mug_h, &_linear_state.x_d, &_linear_state.y_d, &end_c)
      || eve_d != u3A->eve_d || mug_h != u3r_mug(u3A->roc)
      || _linear_state.x_d >= LINEAR_PRIME || _linear_state.y_d >= LINEAR_PRIME ) {
      fprintf(stderr, "invalid U3_LINEAR_START for this checkpoint\n");
      exit(1);
    }
    fprintf(stderr, "linear resume=%" PRIc3_d "\n", eve_d);
  }
  else {
    u3v_linear_event(u3A->eve_d, u3_none, u3A->roc);
  }
  u3v_linear_snapshot();
}

//  Known answers from the Python definition, including a multi-block
//  indirect atom. Exercise both directions of atom/cell replacement.
void
u3v_linear_test(void)
{
  c3_y buf_y[140];
  for ( int i = 0; i < sizeof(buf_y); i++ ) buf_y[i] = i;
  u3_noun sh = u3nc(u3i_bytes(sizeof(buf_y), buf_y), 255);
  u3_noun a = u3nc(u3nc(0, 1), u3k(sh));
  u3_noun b = u3nc(256, u3nc(u3k(sh), sh));
  _linear_stats sta_u = {0};
  _linear_vec av = _linear_full(a, &sta_u, 0);
  _linear_vec bv = _linear_full(b, &sta_u, 1);
  _linear_vec d;
  u3_assert(av.x_d == 0x1d29507c3330cf27ULL && av.y_d == 0x0806e4f7e75cc773ULL);
  u3_assert(bv.x_d == 0x0c42955ca2a06a0aULL && bv.y_d == 0x0fc5d040e9378f46ULL);
  u3_assert(!_linear_walk(a, b, 1, &d, &(_linear_stats){0}));
  u3_assert(_linear_walk(a, b, 64, &d, &(_linear_stats){0}));
  u3_assert(_linear_add(av, d).x_d == bv.x_d && _linear_add(av, d).y_d == bv.y_d);
  u3_assert(_linear_walk(b, a, 64, &d, &(_linear_stats){0}));
  u3_assert(_linear_add(bv, d).x_d == av.x_d && _linear_add(bv, d).y_d == av.y_d);
  u3_assert(_linear_walk(b, b, 0, &d, &(_linear_stats){0}));
  u3_assert(!d.x_d && !d.y_d);
  size_t pos_i = _linear_slot(0, b);
  u3_assert(_linear_tab_u[pos_i].key == b);
  u3z(b);
  u3_assert(!_linear_tab_u[pos_i].key);
  u3z(a);
  u3v_linear_clear();
}
