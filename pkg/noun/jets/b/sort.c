/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"
#include "../c/order.h"


//  c3_w must be able to represent all possible list lengths
//
static_assert( (c3_w_max > u3a_cells),
               "length precision" );

static_assert(
  (u3a_cells < (SIZE_MAX / (3 * sizeof(u3_noun)))),
  "allocation size overflow"
);

// The first partition can start with a comparison already consumed by the caller.
static void
_quicksort(u3_noun* arr_u, c3_w len_w, u3_noun* lef_u, u3_noun* rit_u,
           u3j_site* sit_u, c3_w lef_w, c3_w rit_w)
{
  if ( len_w <= 1 ) return;
  u3_noun pivot = arr_u[0];
  for ( c3_w i_w = 1 + lef_w + rit_w; i_w < len_w; i_w++ ) {
    c3_o before = u3x_loob(u3j_gate_pair(sit_u, u3k(arr_u[i_w]), u3k(pivot)));
    if ( c3y == before ) lef_u[lef_w++] = arr_u[i_w];
    else                 rit_u[rit_w++] = arr_u[i_w];
  }
  arr_u[lef_w] = pivot;
  memcpy(arr_u, lef_u, lef_w * sizeof(u3_noun));
  memcpy(arr_u + lef_w + 1, rit_u, rit_w * sizeof(u3_noun));
  _quicksort(arr_u, lef_w, lef_u, rit_u, sit_u, 0, 0);
  _quicksort(arr_u + lef_w + 1, rit_w, lef_u, rit_u, sit_u, 0, 0);
}

typedef struct {
  u3_noun noun;
  c3_w    pre_w;
} _sort_key;

typedef enum {
  _sort_custom, _sort_alpha, _sort_depth, _sort_asc, _sort_desc,
  _sort_mug, _sort_priority,
  _sort_field_lth, _sort_field_lte, _sort_field_gth, _sort_field_gte
} _sort_kind;

/* Gate preparation resolves the actual jet and checks its parent axis.
** The recognized noun orders are total. Handles that tie denote equal
** nouns, so changing their order produces the same Nock list.
*/
static _sort_kind
_sort_site(const u3j_site* sit_u)
{
#ifndef U3_MEMORY_DEBUG
  if ( !(u3C.wag_h & (u3o_trace | u3o_debug_cpu)) &&
       u3_none != sit_u->loc && c3y == sit_u->jet_o &&
       c3y == sit_u->ham_u->liv && c3y == sit_u->ham_u->ice ) {
    if ( u3wc_gor == sit_u->ham_u->fun_f ) return _sort_mug;
    if ( u3wc_mor == sit_u->ham_u->fun_f ) return _sort_priority;
    if ( u3wc_aor == sit_u->ham_u->fun_f ) return _sort_alpha;
    if ( u3wc_dor == sit_u->ham_u->fun_f ) return _sort_depth;
    if ( !(u3C.wag_h & u3o_debug_ram) ) {
      if ( u3wa_lth == sit_u->ham_u->fun_f || u3wa_lte == sit_u->ham_u->fun_f ) return _sort_asc;
      if ( u3wa_gth == sit_u->ham_u->fun_f || u3wa_gte == sit_u->ham_u->fun_f ) return _sort_desc;
    }
  }
#endif
  return _sort_custom;
}

/* A normalized prefix of noun order fits in one word. On the left
** spine an atom sorts before a cell, so depth comes first. At the
** first atom +aor compares low bytes, and +dor compares size then
** high bytes. Saturation or truncation can only produce a tie.
** Normalized keys: https://www.wild-inter.net/publications/kuhrt-seeger-wild-graefe-2025
*/
static c3_w
_sort_prefix(u3_noun a, _sort_kind kin_e)
{
  // +gor and +mor use +dor on a key collision, as does _sort_before.
  if ( _sort_mug == kin_e ) return u3r_mug(a);
  if ( _sort_priority == kin_e ) return u3r_mug_word(u3r_mug(a));
  c3_w dep_w = 0;
  while ( c3y == u3du(a) ) {
    if ( 255 == ++dep_w ) return dep_w << (u3a_word_bits - 8);
    a = u3h(a);
  }

  c3_w pre_w = dep_w << (u3a_word_bits - 8);
  c3_w len_w;
  const c3_w* buf_w = u3r_word_buffer(&a, &len_w);

  if ( _sort_alpha == kin_e ) {
    c3_w low_w = *buf_w;
    c3_w rev_w = (4 == sizeof(c3_w)) ? __builtin_bswap32((c3_h)low_w)
                                     : (c3_w)__builtin_bswap64(low_w);
    return pre_w | (rev_w >> 8);
  }

  c3_w byt_w = u3r_met(3, a);
  pre_w |= c3_min(byt_w, 255) << (u3a_word_bits - 16);
  if ( byt_w < 255 ) {
    const c3_y* buf_y = (const c3_y*)buf_w;
    for ( c3_w i_w = 0; i_w < c3_min(byt_w, sizeof(c3_w) - 2); i_w++ ) {
      pre_w |= (c3_w)buf_y[byt_w - 1 - i_w] << (u3a_word_bits - 24 - 8*i_w);
    }
  }
  return pre_w;
}

static inline c3_t
_sort_before(_sort_key a, _sort_key b, _sort_kind kin_e)
{
  if ( kin_e >= _sort_field_lth ) {
    int cmp = u3r_comp(a.pre_w, b.pre_w);
    // A first-pivot partition preserves strict ties and reverses inclusive ties.
    if ( !cmp ) return kin_e == _sort_field_lth || kin_e == _sort_field_gth;
    return kin_e < _sort_field_gth ? cmp < 0 : cmp > 0;
  }
  if ( a.pre_w != b.pre_w ) return a.pre_w < b.pre_w;
  return c3y == _order_nouns(a.noun, b.noun, _sort_alpha == kin_e);
}

/* Merge with scratch for the left half. The right half stays ahead of
** the write position until the left is exhausted.
*/
static void
_sort_range(_sort_key* arr_u, _sort_key* tmp_u, c3_w len_w, _sort_kind kin_e)
{
  if ( len_w <= 12 ) {
    for ( c3_w i_w = 1; i_w < len_w; i_w++ ) {
      _sort_key key_u = arr_u[i_w];
      c3_w      j_w = i_w;
      while ( j_w && !_sort_before(arr_u[j_w - 1], key_u, kin_e) ) {
        arr_u[j_w] = arr_u[j_w - 1];
        j_w--;
      }
      arr_u[j_w] = key_u;
    }
    return;
  }

  c3_w mid_w = len_w / 2;
  _sort_range(arr_u, tmp_u, mid_w, kin_e);
  _sort_range(arr_u + mid_w, tmp_u, len_w - mid_w, kin_e);
  if ( _sort_before(arr_u[mid_w - 1], arr_u[mid_w], kin_e) ) return;

  memcpy(tmp_u, arr_u, mid_w * sizeof(*tmp_u));
  c3_w lef_w = 0, rit_w = mid_w, pos_w = 0;
  while ( lef_w < mid_w && rit_w < len_w ) {
    if ( _sort_before(tmp_u[lef_w], arr_u[rit_w], kin_e) ) {
      arr_u[pos_w++] = tmp_u[lef_w++];
    }
    else arr_u[pos_w++] = arr_u[rit_w++];
  }
  memcpy(arr_u + pos_w, tmp_u + lef_w, (mid_w - lef_w) * sizeof(*tmp_u));
}

// Stable least-significant-digit sort for direct atom fields. A digit's
// buckets fit in the input array. Each row holds its destination until
// scatter frees the buckets, then the same array holds the output nouns.
// https://algs4.cs.princeton.edu/51radix/
static c3_t
_sort_digits(u3_noun* out, _sort_key* rows, c3_w len, c3_w axis,
             c3_t descending, c3_t inclusive)
{
  if ( len <= 64 ) return 0;
  c3_w lo = rows[0].pre_w, hi = lo, diff = 0;
  for ( c3_w i = 0; i < len; i++ ) {
    c3_w key = rows[i].pre_w;
    if ( c3n == u3a_is_cat(key) ) return 0;
    lo = c3_min(lo, key);
    hi = c3_max(hi, key);
    diff |= rows[0].pre_w ^ key;
  }
  if ( !diff ) {
    for ( c3_w i = 0; i < len; i++ ) {
      out[i] = rows[inclusive ? len - 1 - i : i].noun;
    }
    return 1;
  }

  c3_w bits = u3x_dep(len), mask = ((c3_w)1 << bits) - 1;
  c3_w shift = __builtin_ctzll(diff), remaining = (hi - lo) >> shift;
  for (;;) {
    c3_w digit_mask = remaining < len ? c3_w_max : mask;
    c3_w span = c3_min(remaining, digit_mask) + 1;
    memset(out, 0, span * sizeof(*out));
    for ( c3_w i = 0; i < len; i++ ) {
      rows[i].pre_w = ((rows[i].pre_w - lo) >> shift) & digit_mask;
      ++out[rows[i].pre_w];
    }
    c3_w pos = 0;
    for ( c3_w i = 0; i < span; i++ ) {
      c3_w digit = descending ? span - 1 - i : i;
      c3_w count = out[digit];
      out[digit] = pos;
      pos += count;
    }
    for ( c3_w i = 0; i < len; i++ ) {
      _sort_key* row = &rows[inclusive ? len - 1 - i : i];
      row->pre_w = out[row->pre_w]++;
    }
    for ( c3_w i = 0; i < len; i++ ) out[rows[i].pre_w] = rows[i].noun;
    if ( remaining < len ) return 1;

    // Only the first pass reverses inclusive ties. The rows own the same
    // nouns throughout, so their complete fields can be read again.
    inclusive = 0;
    remaining >>= bits;
    shift += bits;
    for ( c3_w i = 0; i < len; i++ ) {
      rows[i] = (_sort_key){out[i], u3r_at(axis, out[i])};
    }
  }
}

// Validate every field before reusing the input array as merge scratch.
static c3_t
_sort_fields(u3_noun* arr_u, c3_w len_w, c3_o first, const u3j_site* site)
{
  c3_t descending, inclusive;
  c3_w axis = u3n_sort_field(site, &descending, &inclusive);
  if ( !axis ) return 0;
  static_assert(sizeof(_sort_key) == 2 * sizeof(u3_noun), "row scratch size");
  _sort_key* rows = (_sort_key*)(arr_u + len_w);
  for ( c3_w i = 0; i < len_w; i++ ) {
    u3_weak key = u3r_at(axis, arr_u[i]);
    if ( key == u3_none || c3n == u3ud(key) ) return 0;
    rows[i] = (_sort_key){arr_u[i], key};
  }

  _sort_kind kind = descending ? (inclusive ? _sort_field_gte : _sort_field_gth)
                               : (inclusive ? _sort_field_lte : _sort_field_lth);
  // The first call compares row 1 to row 0. Merge order accounts for ties.
  if ( first != __(!_sort_before(rows[0], rows[1], kind)) ) return 0;
  u3n_arm_effect();
  if ( _sort_digits(arr_u, rows, len_w, axis, descending, inclusive) ) return 1;
  _sort_range(rows, (_sort_key*)arr_u, len_w, kind);
  for ( c3_w i = 0; i < len_w; i++ ) arr_u[i] = rows[i].noun;
  return 1;
}

static u3_noun
_sort_known(u3_noun list, c3_w len_w, _sort_kind kin_e)
{
  _sort_key* arr_u = u3a_malloc((len_w + len_w / 2) * sizeof(*arr_u));
  for ( c3_w i_w = 0; i_w < len_w; i_w++ ) {
    arr_u[i_w].noun = u3k(u3h(list));
    arr_u[i_w].pre_w = _sort_prefix(arr_u[i_w].noun, kin_e);
    list = u3t(list);
  }

  _sort_range(arr_u, arr_u + len_w, len_w, kin_e);
  u3_noun pro = u3_nul;
  for ( c3_w i_w = len_w; i_w--; ) {
    c3_w pos_w = (_sort_desc == kin_e) ? len_w - 1 - i_w : i_w;
    pro = u3nc(arr_u[pos_w].noun, pro);
  }
  u3a_free(arr_u);
  return pro;
}

/* On atoms the strict and inclusive gates differ only on equal values.
** Preserve ordinary gate calls if any element is outside their domain.
*/
static u3_weak
_sort_atoms(u3_noun list, _sort_kind kin_e)
{
  c3_t descending = (_sort_desc == kin_e);
  c3_t ordered = 1;
  c3_w len_w = 0;
  u3_atom lo = u3_none, hi = 0, prev = 0;
  for ( u3_noun cur = list; cur != u3_nul; cur = u3t(cur) ) {
    u3_noun a = u3h(cur);
    if ( c3n == u3ud(a) ) return u3_none;
    if ( ordered && len_w ) {
      int cmp = u3r_comp(prev, a);
      ordered = descending ? cmp >= 0 : cmp <= 0;
    }
    lo = c3_min(lo, a);
    hi = c3_max(hi, a);
    prev = a;
    len_w++;
  }
  if ( len_w > 1 ) u3n_arm_effect();
  if ( ordered ) return u3k(list);

  // A direct atom is its own key. Count a dense interval in O(length) space.
  // https://ocw.mit.edu/courses/6-006-introduction-to-algorithms-fall-2011/resources/mit6_006f11_lec07/
  if ( c3y == u3a_is_cat(hi) && hi - lo < len_w ) {
    c3_w span = hi - lo + 1;
    c3_w* counts = u3a_calloc(span, sizeof(*counts));
    for ( u3_noun cur = list; cur != u3_nul; cur = u3t(cur) ) {
      counts[u3h(cur) - lo]++;
    }
    u3_noun pro = u3_nul;
    for ( c3_w i_w = 0; i_w < span; i_w++ ) {
      c3_w key = descending ? i_w : span - 1 - i_w;
      for ( c3_w n_w = counts[key]; n_w; n_w-- ) pro = u3nc(lo + key, pro);
    }
    u3a_free(counts);
    return pro;
  }
  // Numeric order on atoms is +dor. Emit the merged range in the requested order.
  return _sort_known(list, len_w, kin_e);
}

//  RETAINS list, transfers product
//
static u3_noun
_sort(u3j_site* sit_u, u3_noun list)
{
  if (u3_nul == list) return u3_nul;

  _sort_kind kin_e = _sort_site(sit_u);
  if ( _sort_asc == kin_e || _sort_desc == kin_e ) {
    u3_weak pro = _sort_atoms(list, kin_e);
    if ( u3_none != pro ) return pro;
    kin_e = _sort_custom;
  }
  c3_t       ord_t = (_sort_alpha == kin_e || _sort_depth == kin_e);
  c3_w       len_w = 1;

  for ( u3_noun cur = list, nex = u3t(cur); u3_nul != nex;
        cur = nex, nex = u3t(nex) ) {
    len_w++;
    if ( ord_t ) {
      ord_t = (c3y == _order_nouns(u3h(cur), u3h(nex), _sort_alpha == kin_e));
    }
  }
  if ( 1 == len_w ) return u3k(list);
  if ( _sort_custom != kin_e ) {
    u3n_arm_effect();
    return ord_t ? u3k(list) : _sort_known(list, len_w, kin_e);
  }

  u3_noun* arr_u = u3a_malloc(sizeof(u3_noun) * len_w * 3);
  u3_noun* lef_u = arr_u + len_w;
  u3_noun* rit_u = lef_u + len_w;
  for (c3_w i_w = 0; i_w < len_w; i_w++)
  {
    //  inlined u3r_cell without any checks
    //  since the list was already validated and measured
    //
    u3a_cell* cel_u = u3a_to_ptr(list);
    arr_u[i_w] = u3k(cel_u->hed);
    list = cel_u->tel;
  }

  c3_o first = u3x_loob(u3j_gate_pair(sit_u, u3k(arr_u[1]), u3k(arr_u[0])));
  if ( len_w <= 3 || !_sort_fields(arr_u, len_w, first, sit_u) ) {
    (c3y == first ? lef_u : rit_u)[0] = arr_u[1];
    _quicksort(arr_u, len_w, lef_u, rit_u, sit_u, c3y == first, c3n == first);
  }

  u3_noun pro = u3_nul;
  for (c3_w i_w = len_w; i_w--;)
  {
    pro = u3nc(arr_u[i_w], pro);
  }
  
  u3a_free(arr_u);

  return pro;
}

u3_noun
u3qb_sort(u3_noun a,
          u3_noun b)
{
  u3_noun  pro;
  u3j_site sit_u;
  u3j_gate_prep(&sit_u, u3k(b));
  pro = _sort(&sit_u, a);
  u3j_gate_lose(&sit_u);
  return pro;
}

u3_noun
u3wb_sort(u3_noun cor)
{
  u3_noun a, b;

  a = u3h(u3h(u3t(cor)));
  b = u3t(u3h(u3t(cor)));
  return u3qb_sort(a, b);
}
