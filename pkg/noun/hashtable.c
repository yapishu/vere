/// @file

#include "hashtable.h"
#include "allocate.h"
#include "imprison.h"
#include "retrieve.h"
#include "xtract.h"

/* CUT_END(): extract [b_w] low bits from [a_w]
*/
#define CUT_END(a_w, b_w) ((a_w) & (((c3_h)1 << (b_w)) - 1))

/* BIT_SET(): [1] if bit [b_w] is set in [a_w]
*/
#define BIT_SET(a_w, b_w) ((a_w) & ((c3_h)1 << (b_w)))

// The probes between a miss and its save estimate recomputation cost.
// A matching mug only grants extra CLOCK passes. Lookup still compares keys.
// https://www.usenix.org/legacy/publications/library/proceedings/usits97/full_papers/cao/cao.pdf
typedef struct {
  c3_h tick_h;
  struct { c3_h mug_h, tick_h; } miss[1 << 13];
  struct { c3_h mug_h, passes_h; } keep[1 << 12];
} _ch_work;

static inline c3_h
_ch_keep_index(c3_h mug_h)
{
  return (mug_h ^ (mug_h >> 12)) & 0xfff;
}

static u3_weak
_ch_trim_slot(_ch_work* work, u3h_root* har_u, u3h_slot *sot_w, c3_h lef_h, c3_h rem_h);

static u3_weak
_ch_trim_root(_ch_work* work, u3h_root* har_u);

c3_h
_ch_skip_slot(c3_h mug_h, c3_h lef_h);

/* u3h_new_cache(): create hashtable with bounded size.
*/
u3p(u3h_root)
u3h_new_cache(c3_w max_w)
{
  u3h_root*     har_u = u3a_walloc(c3_wiseof(u3h_root));
  u3p(u3h_root) har_p = u3of(u3h_root, har_u);
  c3_h        i_h;

  har_u->max_w       = max_w;
  har_u->use_w       = 0;
  har_u->arm_u.mug_h = 0;
  har_u->arm_u.inx_h = 0;
  har_u->arm_u.hit_t = har_u->arm_u.ret_t = har_u->arm_u.dep_t = 0;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    har_u->sot_w[i_h] = 0;
  }
  return har_p;
}

/* u3h_new(): create hashtable.
*/
u3p(u3h_root)
u3h_new(void)
{
  return u3h_new_cache(0);
}

/* _ch_popcount(): number of bits set in word.  A standard intrinsic.
*/
static c3_h
_ch_popcount(c3_h num_h)
{
  return c3_pc_w(num_h);
}

/* _ch_buck_new(): create new bucket.
*/
static u3h_buck*
_ch_buck_new(c3_h len_h)
{
  u3h_buck* hab_u = u3a_walloc(c3_wiseof(u3h_buck) +
                               (len_h * c3_wiseof(u3h_slot)));
  hab_u->len_h = len_h;
  return hab_u;
}

/* _ch_node_new(): create new node.
*/
static u3h_node*
_ch_node_new(c3_h len_h)
{
  u3h_node* han_u = u3a_walloc(c3_wiseof(u3h_node) +
                               (len_h * c3_wiseof(u3h_slot)));
  han_u->map_h = 0;
  return han_u;
}

static void _ch_slot_put(u3h_slot*, u3h_slot, c3_h, c3_h, c3_w*);

/* _ch_node_add(): add to node.
*/
static u3h_node*
_ch_node_add(u3h_node* han_u, c3_h lef_h, c3_h rem_h, u3h_slot add_w, c3_w *use_w)
{
  c3_h bit_h, inx_h, map_h;

  lef_h -= 5;
  bit_h = (rem_h >> lef_h);
  rem_h = CUT_END(rem_h, lef_h);
  map_h = han_u->map_h;
  inx_h = _ch_popcount(CUT_END(map_h, bit_h));

  if ( BIT_SET(map_h, bit_h) ) {
    _ch_slot_put(&(han_u->sot_w[inx_h]), add_w, lef_h, rem_h, use_w);
    return han_u;
  }
  else {
    c3_h len_h = _ch_popcount(map_h);
    c3_w old_w = c3_wiseof(u3h_node) + len_h * c3_wiseof(u3h_slot);
    han_u = u3a_wealloc(han_u, old_w, old_w + c3_wiseof(u3h_slot));

    memmove(han_u->sot_w + inx_h + 1, han_u->sot_w + inx_h,
            (len_h - inx_h) * sizeof(u3h_slot));
    han_u->sot_w[inx_h] = add_w;
    han_u->map_h = map_h | ((c3_h)1 << bit_h);
    *use_w += 1;
    return han_u;
  }
}

/* ch_buck_add(): add to bucket.
*/
static u3h_buck*
_ch_buck_add(u3h_buck* hab_u, u3h_slot add_w, c3_w *use_w)
{
  c3_h i_h;
  u3_noun kev = u3h_slot_to_noun(add_w);

  //  if our key is equal to any of the existing keys in the bucket,
  //  then replace that key-value pair with kev.
  //
  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    u3_noun kov = u3h_slot_to_noun(hab_u->sot_w[i_h]);
    if ( c3y == u3r_sing(u3h(kev), u3h(kov)) ) {
      hab_u->sot_w[i_h] = add_w;
      u3z(kov);
      return hab_u;
    }
  }

  //  create mutant bucket with added key-value pair.
  //  Optimize: use u3a_wealloc().
  {
    u3h_buck* bah_u = _ch_buck_new(1 + hab_u->len_h);
    bah_u->sot_w[0] = add_w;

    for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
      bah_u->sot_w[i_h + 1] = hab_u->sot_w[i_h];
    }

    u3a_wfree(hab_u);
    *use_w += 1;
    return bah_u;
  }
}

/* _ch_some_add(): add to node or bucket.
*/
static void*
_ch_some_add(void* han_v, c3_h lef_h, c3_h rem_h, u3h_slot add_w, c3_w *use_w)
{
  if ( 0 == lef_h ) {
    return _ch_buck_add((u3h_buck*)han_v, add_w, use_w);
  }
  else return _ch_node_add((u3h_node*)han_v, lef_h, rem_h, add_w, use_w);
}

/* _ch_two(): create a new node with two leaves underneath
*/
u3h_slot
_ch_two(u3h_slot had_w, u3h_slot add_w, c3_h lef_h, c3_h ham_h, c3_h mad_h)
{
  void* ret;

  if ( 0 == lef_h ) {
    u3h_buck* hab_u = _ch_buck_new(2);
    ret = hab_u;
    hab_u->sot_w[0] = had_w;
    hab_u->sot_w[1] = add_w;
  }
  else {
    c3_h hop_h, tad_h;
    lef_h -= u3a_half_bits_log;
    hop_h = ham_h >> lef_h;
    tad_h = mad_h >> lef_h;
    if ( hop_h == tad_h ) {
      // fragments collide: store in a child node.
      u3h_node* han_u = _ch_node_new(1);
      ret             = han_u;
      han_u->map_h    = (c3_h)1 << hop_h;
      ham_h           = CUT_END(ham_h, lef_h);
      mad_h           = CUT_END(mad_h, lef_h);
      han_u->sot_w[0] = _ch_two(had_w, add_w, lef_h, ham_h, mad_h);
    }
    else {
      u3h_node* han_u = _ch_node_new(2);
      ret             = han_u;
      han_u->map_h    = ((c3_h)1 << hop_h) | ((c3_h)1 << tad_h);
      // smaller mug fragments go in earlier slots
      if ( hop_h < tad_h ) {
        han_u->sot_w[0] = had_w;
        han_u->sot_w[1] = add_w;
      }
      else {
        han_u->sot_w[0] = add_w;
        han_u->sot_w[1] = had_w;
      }
    }
  }

  return u3h_node_to_slot(ret);
}

/* _30ch_slot_put(): store a key-value pair in a non-null slot
*/
void _hbreak() {}
static void
_ch_slot_put(u3h_slot* sot_w, u3h_slot add_w, c3_h lef_h, c3_h rem_h, c3_w* use_w)
{
  if ( c3n == u3h_slot_is_noun(*sot_w) ) {
    void* hav_v = _ch_some_add(u3h_slot_to_node(*sot_w),
                               lef_h,
                               rem_h,
                               add_w,
                               use_w);

    u3_assert( c3y == u3h_slot_is_node(*sot_w) );
    *sot_w = u3h_node_to_slot(hav_v);
    _hbreak();
  }
  else {
    u3_noun  kov   = u3h_slot_to_noun(*sot_w);
    u3_noun  kev   = u3h_slot_to_noun(add_w);
    if ( c3y == u3r_sing(u3h(kev), u3h(kov)) ) {
      // replace old value
      u3z(kov);
      *sot_w = add_w;
    }
    else {
      c3_h ham_h = CUT_END(u3r_mug(u3h(kov)), lef_h);
      *sot_w     = _ch_two(*sot_w, add_w, lef_h, ham_h, rem_h);
      *use_w    += 1;
    }
    _hbreak();
  }
}

static u3_weak
_ch_put(_ch_work* work, u3h_root* har_u, u3_noun key, u3_noun val, c3_t cold_t)
{
  u3h_slot  add_w = u3h_noun_to_slot(u3nc(u3k(key), val));
  c3_h      mug_h = u3r_mug(key);
  c3_h      inx_h = (mug_h >> 25);  //  6 bits
  c3_h      rem_h = CUT_END(mug_h, 25);
  u3h_slot* sot_w = &(har_u->sot_w[inx_h]);

  if ( work ) {
    c3_h i_h = mug_h & (c3_array_len(work->miss) - 1);
    if ( mug_h == work->miss[i_h].mug_h ) {
      // Each doubling above 256 probes earns another pass, up to four.
      c3_h cost_h = (work->tick_h - work->miss[i_h].tick_h) >> 8;
      work->miss[i_h].mug_h = 0;
      if ( cost_h ) {
        i_h = _ch_keep_index(mug_h);
        work->keep[i_h].mug_h = mug_h;
        work->keep[i_h].passes_h = c3_min(4u, c3_bits_half(cost_h));
      }
    }
  }

  if ( cold_t ) {
    add_w = u3h_noun_be_cold(add_w);
  }

  if ( c3y == u3h_slot_is_null(*sot_w) ) {
    *sot_w = add_w;
    har_u->use_w += 1;
  }
  else {
    _ch_slot_put(sot_w, add_w, 25, rem_h, &(har_u->use_w));
  }

  {
    u3_weak ret = u3_none;

    if ( har_u->max_w && (har_u->use_w > har_u->max_w) ) {
      do {
        ret = _ch_trim_root(work, har_u);
      }
      while ( u3_none == ret );
      har_u->use_w -= 1;
    }

    return ret;
  }
}

/* u3h_put_get(): insert in caching hashtable, returning deleted key-value pair
**
** `key` is RETAINED; `val` is transferred.
*/
u3_weak
u3h_put_get(u3p(u3h_root) har_p, u3_noun key, u3_noun val)
{
  return _ch_put(NULL, u3to(u3h_root, har_p), key, val, 0);
}

/* u3h_put(): insert in hashtable.
**
** `key` is RETAINED; `val` is transferred.
*/
void
u3h_put(u3p(u3h_root) har_p, u3_noun key, u3_noun val)
{
  u3_weak del = u3h_put_get(har_p, key, val);
  if ( u3_none != del ) {
    u3z(del);
  }
}

// Start the directory only after observing one expensive completed miss.
static _ch_work*
_ch_memo_work(u3p(u3h_root) har_p, u3_noun key)
{
  if ( !u3R->par_p || har_p != u3R->cax.har_p ) return NULL;

  u3a_child_road* kid_u = (u3a_child_road*)u3R;
  if ( kid_u->memo.work_p ) return u3to(_ch_work, kid_u->memo.work_p);
  c3_h mug_h = kid_u->memo.mug_h;
  if ( !mug_h || mug_h != u3r_mug(key) ) return NULL;
  kid_u->memo.mug_h = 0;
  if ( kid_u->memo.probes_h < 256 || u3a_open(u3R) < 2 * c3_wiseof(_ch_work) ) {
    return NULL;
  }

  _ch_work* work = u3a_walloc(c3_wiseof(_ch_work));
  memset(work, 0, sizeof(*work));
  work->tick_h = kid_u->memo.probes_h;
  work->miss[mug_h & (c3_array_len(work->miss) - 1)].mug_h = mug_h;
  kid_u->memo.work_p = u3of(_ch_work, work);
  return work;
}

/* Leave room for the next 15 inserts in a full cache of at least 4,096.
** All discarded pairs lose their references before returning to Nock.
*/
void
u3h_put_batched(u3p(u3h_root) har_p, u3_noun key, u3_noun val)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  u3_noun   kev[16];
  c3_t      bat_t = har_u->max_w >= 256 * c3_array_len(kev);

  // A stream of miss/save pairs admits warm entries. A save following
  // a hit or another save suggests nested work. If this group also has
  // a hit, admit cold entries until the next trim.
  // https://jaleels.org/ajaleel/publications/isca2007-dip.pdf
  c3_t cold_t = 0;
  if ( bat_t && har_u->use_w >= har_u->max_w - (c3_array_len(kev) - 1) ) {
    har_u->arm_u.dep_t |= har_u->arm_u.ret_t;
    har_u->arm_u.ret_t = 1;
    cold_t = har_u->arm_u.dep_t && har_u->arm_u.hit_t;
  }
  _ch_work* work = _ch_memo_work(har_p, key);
  u3_weak del = _ch_put(work, har_u, key, val, cold_t);
  if ( u3_none != del ) {
    har_u->arm_u.hit_t = har_u->arm_u.ret_t = har_u->arm_u.dep_t = 0;
    if ( !bat_t ) {
      u3z(del);
      return;
    }
    kev[0] = del;
    for ( c3_w i_w = 1; i_w < c3_array_len(kev); i_w++ ) {
      do {
        kev[i_w] = _ch_trim_root(work, har_u);
      } while ( u3_none == kev[i_w] );
      har_u->use_w--;
    }
    u3a_lose_many(c3_array_len(kev), kev);
  }
}

/* _ch_buck_del(): delete from bucket
*/
static c3_o
_ch_buck_del(u3h_slot* sot_w, u3_noun key)
{
  u3h_buck* hab_u = u3h_slot_to_node(*sot_w);
  c3_h fin_h = hab_u->len_h;
  c3_h i_h;
  //
  //  find index of key to be deleted
  //
  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    u3_noun kov = u3h_slot_to_noun(hab_u->sot_w[i_h]);
    if ( c3y == u3r_sing(key, u3h(kov)) ) {
      fin_h = i_h;
      u3z(kov);
      break;
    }
  }

  // no key found, no-op
  if ( fin_h == hab_u->len_h ) {
    return c3n;
  }

  {
    hab_u->len_h--;
    // u3_assert(c3y == u3h_slot_is_noun(hab_u->sot_w[fin_w]));
    for ( i_h = fin_h;  i_h < hab_u->len_h; i_h++ ) {
      hab_u->sot_w[i_h] = hab_u->sot_w[i_h + 1];
    }

    return c3y;
  }
}

static c3_o _ch_some_del(u3h_slot*, u3_noun, c3_h, c3_h);

/* _ch_slot_del(): delete from slot
*/
static c3_o
_ch_slot_del(u3h_slot* sot_w, u3_noun key, c3_h lef_h, c3_h rem_h)
{
  if ( c3y == u3h_slot_is_noun(*sot_w) ) {
    u3_noun kev = u3h_slot_to_noun(*sot_w);
    *sot_w = 0;
    u3z(kev);
    return c3y;
  }
  else {
    return _ch_some_del(sot_w, key, lef_h, rem_h);
  }
}

/* _ch_slot_del(): delete from node
*/
static c3_o
_ch_node_del(u3h_slot* sot_w, u3_noun key, c3_h lef_h, c3_h rem_h)
{
  u3h_node* han_u = (u3h_node*) u3h_slot_to_node(*sot_w);
  u3h_slot* tos_w;

  c3_h bit_h, inx_h, map_h, i_h;

  lef_h -= 5;
  bit_h = (rem_h >> lef_h);
  rem_h = CUT_END(rem_h, lef_h);
  map_h = han_u->map_h;
  inx_h = _ch_popcount(CUT_END(map_h, bit_h));

  tos_w = &(han_u->sot_w[inx_h]);

  // nothing at slot, no-op
  if ( !BIT_SET(map_h, bit_h) ) {
    return c3n;
  }

  if ( c3n == _ch_slot_del(tos_w, key, lef_h, rem_h) ) {
    // nothing deleted
    return c3n;
  }
  else if ( 0 != *tos_w  ) {
    // something deleted, but slot still has value
    return c3y;
  }
  else {
    // shrink!
    c3_h i_h, ken_h, len_h = _ch_popcount(map_h);
    u3h_slot  kes_w;

    if ( 2 == len_h && ((ken_h = (0 == inx_h) ? 1 : 0),
                        (kes_w = han_u->sot_w[ken_h]),
                        (c3y == u3h_slot_is_noun(kes_w))) )
    {
      // only one side left, and the other is a noun. debucketize.
      *sot_w = kes_w;
      u3a_wfree(han_u);
    }
    else {
      // shrink node in place; don't reallocate, we could be low on memory
      //
      han_u->map_h &= ~((c3_h)1 << bit_h);
      --len_h;

      for ( i_h = inx_h; i_h < len_h; i_h++ ) {
        han_u->sot_w[i_h] = han_u->sot_w[i_h + 1];
      }
    }
    return c3y;
  }
}

/* _ch_some_del(): delete from node or buck
*/
static c3_o
_ch_some_del(u3h_slot* sot_w, u3_noun key, c3_h lef_h, c3_h rem_h)
{
  if ( 0 == lef_h ) {
    return _ch_buck_del(sot_w, key);
  }

  return _ch_node_del(sot_w, key, lef_h, rem_h);
}

/* u3h_del(); delete from hashtable.
** `key` is RETAINED
*/
void
u3h_del(u3p(u3h_root) har_p, u3_noun key)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_h      mug_h = u3r_mug(key);
  c3_h      inx_h = (mug_h >> 25);
  c3_h      rem_h = CUT_END(mug_h, 25);
  u3h_slot* sot_w = &(har_u->sot_w[inx_h]);

  if (  (c3n == u3h_slot_is_null(*sot_w))
     && (c3y == _ch_slot_del(sot_w, key, 25, rem_h)) )
  {
    har_u->use_w--;
  }
}

static void _ch_prune_slot(u3h_slot*, c3_h, c3_o (*)(u3_noun, void*),
  void*, c3_w*);

/* _ch_prune_buck(): prune entries from bucket, collapsing or freeing it
*/
static void
_ch_prune_buck(u3h_slot* sot_w,
  c3_o (*fun_f)(u3_noun, void*),
  void* wit,
  c3_w* del_w)
{
  u3h_buck* hab_u = u3h_slot_to_node(*sot_w);
  c3_h      i_h, len_h = 0;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    u3h_slot kes_w = hab_u->sot_w[i_h];
    u3_noun  kev   = u3h_slot_to_noun(kes_w);

    if ( c3y == fun_f(kev, wit) ) {
      u3z(kev);
      *del_w += 1;
    }
    else {
      hab_u->sot_w[len_h++] = kes_w;
    }
  }

  if ( len_h == hab_u->len_h ) {
    // nothing deleted
    return;
  }
  else if ( 0 == len_h ) {
    // empty: free bucket
    *sot_w = 0;
    u3a_wfree(hab_u);
  }
  else if ( 1 == len_h ) {
    // debucketize to key-value pair
    *sot_w = hab_u->sot_w[0];
    u3a_wfree(hab_u);
  }
  else {
    // shrink bucket in place; don't reallocate.
    hab_u->len_h = len_h;
  }
}

/* _ch_prune_node(): prune entries from node, collapsing or freeing it
*/
static void
_ch_prune_node(u3h_slot* sot_w,
  c3_h lef_h,
  c3_o (*fun_f)(u3_noun, void*),
  void* wit,
  c3_w* del_w)
{
  u3h_node* han_u = (u3h_node*) u3h_slot_to_node(*sot_w);
  c3_h      map_h = han_u->map_h;
  c3_h      len_h = _ch_popcount(map_h);
  c3_h      rem_h, bit_h, i_h, out_h = 0;

  lef_h -= 5;

  //  (for each set bit)
  //  "rem_h &= rem_h - 1" unsets the lowest bit.
  for ( rem_h = map_h, i_h = 0; rem_h; rem_h &= rem_h - 1, i_h++ ) {
    u3h_slot* tos_w = &(han_u->sot_w[i_h]);

    bit_h = c3_tz_h(rem_h);
    _ch_prune_slot(tos_w, lef_h, fun_f, wit, del_w);

    if ( 0 == *tos_w ) {
      // child emptied: drop it from the map
      han_u->map_h &= ~((c3_h)1 << bit_h);
    }
    else {
      // shift child left over any dropped slots
      han_u->sot_w[out_h++] = *tos_w;
    }
  }

  if ( out_h == len_h ) {
    // nothing deleted
    return;
  }
  else if ( 0 == out_h ) {
    // empty: free node
    *sot_w = 0;
    u3a_wfree(han_u);
  }
  else if ( (1 == out_h) && (c3y == u3h_slot_is_noun(han_u->sot_w[0])) ) {
    // only one side left, and it's a noun. debucketize.
    *sot_w = han_u->sot_w[0];
    u3a_wfree(han_u);
  }
  // else: node was shrunk in place; don't reallocate, we could be low on memory
}

/* _ch_prune_slot(): prune entries from a non-null slot
*/
static void
_ch_prune_slot(u3h_slot* sot_w,
  c3_h lef_h,
  c3_o (*fun_f)(u3_noun, void*),
  void* wit,
  c3_w* del_w)
{
  if ( c3y == u3h_slot_is_noun(*sot_w) ) {
    u3_noun kev = u3h_slot_to_noun(*sot_w);

    if ( c3y == fun_f(kev, wit) ) {
      *sot_w = 0;
      u3z(kev);
      *del_w += 1;
    }
  }
  else if ( 0 == lef_h ) {
    _ch_prune_buck(sot_w, fun_f, wit, del_w);
  }
  else {
    _ch_prune_node(sot_w, lef_h, fun_f, wit, del_w);
  }
}

/* u3h_prune_with(): traverse hashtable, deleting every key-value pair for
** which [fun_f] returns yes. Never allocates. fun_f RETAINS.
*/
void
u3h_prune_with(u3p(u3h_root) har_p, c3_o (*fun_f)(u3_noun, void*), void* wit)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_w      del_w = 0;
  c3_h      i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot* sot_w = &(har_u->sot_w[i_h]);

    if ( c3n == u3h_slot_is_null(*sot_w) ) {
      _ch_prune_slot(sot_w, 25, fun_f, wit, &del_w);
    }
  }

  har_u->use_w -= del_w;
}

/* _ch_uni_with(): key/value callback, put into [*wit]
*/
static void
_ch_uni_with(u3_noun kev, void* wit)
{
  u3p(u3h_root) har_p = *(u3p(u3h_root)*)wit;
  u3_noun key, val;
  u3x_cell(kev, &key, &val);

  u3h_put(har_p, key, u3k(val));
}

/* u3h_uni(): unify hashtables, copying [rah_p] into [har_p]
*/
void
u3h_uni(u3p(u3h_root) har_p, u3p(u3h_root) rah_p)
{
  u3h_walk_with(rah_p, _ch_uni_with, &har_p);
}

/* _ch_trim_node(): trim one entry from a node slot or its children
*/
static u3_weak
_ch_trim_node(_ch_work* work, u3h_root* har_u, u3h_slot* sot_w, c3_h lef_h, c3_h rem_h)
{
  c3_h bit_h, map_h, inx_h;
  u3h_slot* tos_w;
  u3h_node* han_u = (u3h_node*) u3h_slot_to_node(*sot_w);

  lef_h -= 5;
  bit_h = (rem_h >> lef_h);
  map_h = han_u->map_h;

  // Walk the occupied children in hash order using Bagwell's HAMT bitmap.
  // https://infoscience.epfl.ch/entities/publication/b892b2ce-7bf0-41d2-b68c-fb44a3c64a33
  // A warm leaf takes its second chance in place before the hand advances.
  c3_h mug_h = har_u->arm_u.mug_h;
  c3_h set_h = map_h & (~(c3_h)0 << bit_h);
  c3_h pre_h = mug_h - CUT_END(mug_h, lef_h + 5);
  inx_h = _ch_popcount(map_h ^ set_h);
  rem_h = CUT_END(rem_h, lef_h);

  for (;;) {
    if ( !set_h ) {
      har_u->arm_u.mug_h = _ch_skip_slot(mug_h, lef_h + 5);
      return u3_none;
    }

    c3_h nex_h = c3_tz_h(set_h);
    if ( bit_h != nex_h ) {
      bit_h = nex_h;
      har_u->arm_u.mug_h = pre_h | (bit_h << lef_h);
      rem_h = 0;
    }

    tos_w = &(han_u->sot_w[inx_h]);
    if ( c3n == u3h_slot_is_noun(*tos_w) || c3n == u3h_slot_is_warm(*tos_w) ) {
      break;
    }
    *tos_w = u3h_noun_be_cold(*tos_w);
    set_h &= set_h - 1;
    inx_h++;
  }

  u3_weak ret = _ch_trim_slot(work, har_u, tos_w, lef_h, rem_h);
  if ( (u3_none != ret) && (0 == *tos_w) ) {
    // shrink!
    c3_h i_h, ken_h, len_h = _ch_popcount(map_h);
    u3h_slot  kes_w;

    if ( 2 == len_h && ((ken_h = (0 == inx_h) ? 1 : 0),
                        (kes_w = han_u->sot_w[ken_h]),
                        (c3y == u3h_slot_is_noun(kes_w))) ) {
      // only one side left, and the other is a noun. debucketize.
      *sot_w = kes_w;
      u3a_wfree(han_u);
    }
    else {
      // shrink node in place; don't reallocate, we could be low on memory
      //
      han_u->map_h &= ~((c3_h)1 << bit_h);
      --len_h;

      for ( i_h = inx_h; i_h < len_h; i_h++ ) {
        han_u->sot_w[i_h] = han_u->sot_w[i_h + 1];
      }
    }
  }
  return ret;
}

/* _ch_trim_kev(): trim a single entry slot
*/
static u3_weak
_ch_trim_kev(_ch_work* work, u3h_slot *sot_w)
{
  if ( _(u3h_slot_is_warm(*sot_w)) ) {
    *sot_w = u3h_noun_be_cold(*sot_w);
    return u3_none;
  }
  else {
    u3_noun kev = u3h_slot_to_noun(*sot_w);
    if ( work ) {
      c3_h mug_h = u3r_mug(u3h(kev));
      c3_h i_h = _ch_keep_index(mug_h);
      if ( work->keep[i_h].mug_h == mug_h && work->keep[i_h].passes_h ) {
        work->keep[i_h].passes_h--;
        return u3_none;
      }
    }
    *sot_w = 0;
    return kev;
  }
}

/* _ch_trim_node(): trim one entry from a bucket slot
*/
static u3_weak
_ch_trim_buck(_ch_work* work, u3h_root* har_u, u3h_slot* sot_w)
{
  c3_h i_h, len_h;
  u3h_buck* hab_u = u3h_slot_to_node(*sot_w);

  for ( len_h = hab_u->len_h;
        har_u->arm_u.inx_h < len_h;
        har_u->arm_u.inx_h += 1 )
  {
    u3_weak ret = _ch_trim_kev(work, &(hab_u->sot_w[har_u->arm_u.inx_h]));
    if ( u3_none != ret ) {
      if ( 2 == len_h ) {
        // 2 things in bucket: debucketize to key-value pair, the next
        // run will point at this pair (same mug_h, no longer in bucket)
        *sot_w = hab_u->sot_w[ (0 == har_u->arm_u.inx_h) ? 1 : 0 ];
        u3a_wfree(hab_u);
        har_u->arm_u.inx_h = 0;
      }
      else {
        // shrink bucket in place; don't reallocate, we could be low on memory
        hab_u->len_h = --len_h;

        for ( i_h = har_u->arm_u.inx_h; i_h < len_h; ++i_h ) {
          hab_u->sot_w[i_h] = hab_u->sot_w[i_h + 1];
        }
        // leave the arm pointing at the next index in the bucket
        ++(har_u->arm_u.inx_h);
      }
      return ret;
    }
  }

  har_u->arm_u.mug_h = (har_u->arm_u.mug_h + 1) & 0x7FFFFFFF; // modulo 2^31
  har_u->arm_u.inx_h = 0;
  return u3_none;
}

/* _ch_trim_some(): trim one entry from a bucket or node slot
*/
static u3_weak
_ch_trim_some(_ch_work* work, u3h_root* har_u, u3h_slot* sot_w, c3_h lef_h, c3_h rem_h)
{
  if ( 0 == lef_h ) {
    return _ch_trim_buck(work, har_u, sot_w);
  }
  else {
    return _ch_trim_node(work, har_u, sot_w, lef_h, rem_h);
  }
}

/* _ch_skip_slot(): increment arm over hash prefix.
*/
c3_h
_ch_skip_slot(c3_h mug_h, c3_h lef_h)
{
  c3_h hig_h = mug_h >> lef_h;
  c3_h new_h = CUT_END(hig_h + 1, (31 - lef_h)); // modulo 2^(31 - lef_w)
  return new_h << lef_h;
}

/* _ch_trim_slot(): trim one entry from a non-bucket slot
*/
static u3_weak
_ch_trim_slot(_ch_work* work, u3h_root* har_u, u3h_slot *sot_w, c3_h lef_h, c3_h rem_h)
{
  if ( c3y == u3h_slot_is_noun(*sot_w) ) {
    har_u->arm_u.mug_h = _ch_skip_slot(har_u->arm_u.mug_h, lef_h);
    return _ch_trim_kev(work, sot_w);
  }
  else {
    return _ch_trim_some(work, har_u, sot_w, lef_h, rem_h);
  }
}

/* _ch_trim_root(): trim one entry from a hashtable
*/
static u3_weak
_ch_trim_root(_ch_work* work, u3h_root* har_u)
{
  c3_h      mug_h = har_u->arm_u.mug_h;
  c3_h      inx_h = mug_h >> 25; // 6 bits
  u3h_slot* sot_w = &(har_u->sot_w[inx_h]);

  if ( c3y == u3h_slot_is_null(*sot_w) ) {
    har_u->arm_u.mug_h = _ch_skip_slot(har_u->arm_u.mug_h, 25);
    return u3_none;
  }

  return _ch_trim_slot(work, har_u, sot_w, 25, CUT_END(mug_h, 25));
}

/* u3h_trim_to(): trim to n key-value pairs
*/
void
u3h_trim_to(u3p(u3h_root) har_p, c3_h n_h)
{
  u3h_trim_with(har_p, n_h, u3a_lose);
}

/* u3h_trim_to(): trim to n key-value pairs
*/
void
u3h_trim_with(u3p(u3h_root) har_p, c3_h n_h, void (*del_cb)(u3_noun))
{
  u3h_root* har_u = u3to(u3h_root, har_p);

  while ( har_u->use_w > n_h ) {
    u3_weak del = _ch_trim_root(NULL, har_u);
    if ( u3_none != del ) {
      har_u->use_w -= 1;
      del_cb(del);
    }
  }
}

/* _ch_buck_hum(): read in bucket.
*/
static c3_o
_ch_buck_hum(u3h_buck* hab_u, c3_h mug_h)
{
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    if ( mug_h == u3r_mug(u3h(u3h_slot_to_noun(hab_u->sot_w[i_h]))) ) {
      return c3y;
    }
  }
  return c3n;
}

/* _ch_node_hum(): read in node.
*/
static c3_o
_ch_node_hum(u3h_node* han_u, c3_h lef_h, c3_h rem_h, c3_h mug_h)
{
  c3_h bit_h, map_h;

  lef_h -= 5;
  bit_h = (rem_h >> lef_h);
  rem_h = CUT_END(rem_h, lef_h);
  map_h = han_u->map_h;

  if ( !BIT_SET(map_h, bit_h) ) {
    return c3n;
  }
  else {
    c3_h inx_h = _ch_popcount(CUT_END(map_h, bit_h));
    u3h_slot sot_w = han_u->sot_w[inx_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3_noun kev = u3h_slot_to_noun(sot_w);

      if ( mug_h == u3r_mug(u3h(kev)) ) {
        return c3y;
      }
      else {
        return c3n;
      }
    }
    else {
      void* hav_v = u3h_slot_to_node(sot_w);

      if ( 0 == lef_h ) {
        return _ch_buck_hum(hav_v, mug_h);
      }
      else return _ch_node_hum(hav_v, lef_h, rem_h, mug_h);
    }
  }
}

/* u3h_hum(): check presence in hashtable.
**
** `key` is RETAINED.
*/
c3_o
u3h_hum(u3p(u3h_root) har_p, c3_h mug_h)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_h      inx_h = (mug_h >> 25);
  c3_h      rem_h = CUT_END(mug_h, 25);
  u3h_slot      sot_w = har_u->sot_w[inx_h];

  if ( _(u3h_slot_is_null(sot_w)) ) {
    return c3n;
  }
  else if ( _(u3h_slot_is_noun(sot_w)) ) {
    u3_noun kev = u3h_slot_to_noun(sot_w);

    if ( mug_h == u3r_mug(u3h(kev)) ) {
      return c3y;
    }
    else {
      return c3n;
    }
  }
  else {
    u3h_node* han_u = u3h_slot_to_node(sot_w);

    return _ch_node_hum(han_u, 25, rem_h, mug_h);
  }
}

/* _ch_git_slot(): follow a mug to its leaf, collision bucket or empty slot.
*/
static inline u3h_slot*
_ch_git_slot(u3h_slot* sot_w, c3_h mug_h)
{
  for ( c3_h rem_h = 25; rem_h && _(u3h_slot_is_node(*sot_w)); ) {
    u3h_node* han_u = u3h_slot_to_node(*sot_w);
    rem_h -= 5;
    c3_h bit_h = (mug_h >> rem_h) & 31;
    if ( !BIT_SET(han_u->map_h, bit_h) ) return 0;
    sot_w = &han_u->sot_w[_ch_popcount(CUT_END(han_u->map_h, bit_h))];
  }
  return sot_w;
}

// Specialize ordinary noun lookups to a direct equality check.
static inline __attribute__((always_inline)) u3_weak
_ch_git(u3p(u3h_root) har_p, c3_h mug_h,
        c3_o (*match_f)(u3_noun, void*), void* ptr_v)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  u3h_slot* top_w = &har_u->sot_w[mug_h >> 25];
  u3h_slot* sot_w = _ch_git_slot(top_w, mug_h);

  if ( !sot_w || _(u3h_slot_is_null(*sot_w)) ) return u3_none;
  if ( _(u3h_slot_is_noun(*sot_w)) ) {
    u3_noun kev = u3h_slot_to_noun(*sot_w);
    if ( c3n == match_f(u3h(kev), ptr_v) ) return u3_none;
    if ( sot_w == top_w ) *sot_w = u3h_noun_be_warm(*sot_w);
    return u3t(kev);
  }

  u3h_buck* hab_u = u3h_slot_to_node(*sot_w);
  for ( c3_h i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    u3_noun kev = u3h_slot_to_noun(hab_u->sot_w[i_h]);
    if ( c3y == match_f(u3h(kev), ptr_v) ) return u3t(kev);
  }
  return u3_none;
}

static c3_o
_ch_git_match(u3_noun ent, void* ptr_v)
{
  return u3r_sing(*(u3_noun*)ptr_v, ent);
}

u3_weak
u3h_git(u3p(u3h_root) har_p, u3_noun key)
{
  return _ch_git(har_p, u3r_mug(key), _ch_git_match, &key);
}

u3_weak
u3h_git_with(u3p(u3h_root) har_p, c3_h mug_h,
             c3_o (*match_f)(u3_noun, void*), void* ptr_v)
{
  return _ch_git(har_p, mug_h, match_f, ptr_v);
}

/* u3h_get(): read from hashtable, incrementing refcount.
**
** `key` is RETAINED; result is PRODUCED.
*/
u3_weak
u3h_get(u3p(u3h_root) har_p, u3_noun key)
{
  u3_noun pro = u3h_git(har_p, key);

  if ( u3_none != pro ) {
    u3k(pro);
  }
  return pro;
}

static inline u3_weak
_ch_memo_result(c3_h mug_h, u3_weak pro)
{
  u3a_child_road* kid_u = (u3a_child_road*)u3R;
  u3h_root* har_u = u3to(u3h_root, u3R->cax.har_p);

  har_u->arm_u.ret_t = u3_none != pro;
  har_u->arm_u.hit_t |= har_u->arm_u.ret_t;
  if ( u3_none != pro ) u3k(pro);

  if ( !kid_u->memo.work_p ) {
    if ( har_u->max_w >= 4096 && har_u->use_w >= har_u->max_w / 2 ) {
      // A miss need not be saved. Periodically sample a new one.
      if ( kid_u->memo.mug_h && ++kid_u->memo.probes_h == 32768 ) {
        kid_u->memo.mug_h = 0;
      }
      if ( !kid_u->memo.mug_h && u3_none == pro ) {
        kid_u->memo.mug_h = mug_h;
        kid_u->memo.probes_h = 0;
      }
    }
    return pro;
  }

  _ch_work* work = u3to(_ch_work, kid_u->memo.work_p);
  work->tick_h++;
  if ( u3_none == pro ) {
    c3_h i_h = mug_h & (c3_array_len(work->miss) - 1);
    work->miss[i_h].mug_h = mug_h;
    work->miss[i_h].tick_h = work->tick_h;
  }
  return pro;
}

u3_weak
u3h_get_memo(u3_noun key)
{
  c3_h mug_h = u3r_mug(key);
  return _ch_memo_result(mug_h, _ch_git(u3R->cax.har_p, mug_h, _ch_git_match, &key));
}

u3_weak
u3h_get_memo_with(c3_h mug_h, c3_o (*match_f)(u3_noun, void*), void* ptr_v)
{
  u3_weak pro = _ch_git(u3R->cax.har_p, mug_h, match_f, ptr_v);
  if ( u3R->par_p ) return _ch_memo_result(mug_h, pro);
  return pro == u3_none ? u3_none : u3k(pro);
}

/* _ch_free_buck(): free bucket
*/
static void
_ch_free_buck(u3h_buck* hab_u)
{
  //fprintf(stderr, "free buck\r\n");
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    u3z(u3h_slot_to_noun(hab_u->sot_w[i_h]));
  }
  u3a_wfree(hab_u);
}

/* _ch_free_node(): free node.
*/
static void
_ch_free_node(u3h_node* han_u, c3_h lef_h, c3_o pin_o)
{
  c3_h len_h = _ch_popcount(han_u->map_h);
  c3_h i_h;

  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot sot_w = han_u->sot_w[i_h];
    if ( _(u3h_slot_is_null(sot_w))) {
    }  else if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3z(u3h_slot_to_noun(sot_w));
    } else {
      void* hav_v = u3h_slot_to_node(sot_w);

      if ( 0 == lef_h ) {
        _ch_free_buck(hav_v);
      } else {
        _ch_free_node(hav_v, lef_h, pin_o);
      }
    }
  }
  u3a_wfree(han_u);
}

/* u3h_free(): free hashtable.
*/
void
u3h_free(u3p(u3h_root) har_p)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_h        i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot sot_w = har_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3z(u3h_slot_to_noun(sot_w));
    }
    else if ( _(u3h_slot_is_node(sot_w)) ) {
      u3h_node* han_u = u3h_slot_to_node(sot_w);

      _ch_free_node(han_u, 25, i_h == 57);
    }
  }
  u3a_wfree(har_u);
}

/* _ch_walk_buck_h(): walk 32-bit HAMT bucket.
*/
static void
_ch_walk_buck_h(u3h_buck_h* hab_u, void (*fun_f)(c3_h, void*), void* wit)
{
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    fun_f(u3h_slot_to_noun_h(hab_u->sot_w[i_h]), wit);
  }
}

/* _ch_walk_node_h(): walk 32-bit HAMT node.
*/
static void
_ch_walk_node_h(u3h_node_h* han_u, c3_h lef_h, void (*fun_f)(c3_h, void*), void* wit)
{
  c3_h len_h = _ch_popcount(han_u->map_h);
  c3_h i_h;

  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot_h sot_w = han_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun_h(sot_w)) ) {
      fun_f(u3h_slot_to_noun_h(sot_w), wit);
    }
    else {
      void* hav_v = u3h_slot_to_node_h(sot_w);

      if ( 0 == lef_h ) {
        _ch_walk_buck_h(hav_v, fun_f, wit);
      } else {
        _ch_walk_node_h(hav_v, lef_h, fun_f, wit);
      }
    }
  }
}

/* u3h_walk_with_h(): traverse 32-bit HAMT with key, value fn and data
 *                     argument; RETAINS.
*/
void
u3h_walk_with_h(c3_h har_p, void (*fun_f)(c3_h, void*), void* wit)
{
  u3h_root_h* har_u = (u3h_root_h *)u3a_into_h(har_p);
  c3_h         i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot_h sot_w = har_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun_h(sot_w)) ) {
      fun_f(u3h_slot_to_noun_h(sot_w), wit);
    }
    else if ( _(u3h_slot_is_node_h(sot_w)) ) {
      u3h_node_h* han_u = (u3h_node_h *)u3h_slot_to_node_h(sot_w);

      _ch_walk_node_h(han_u, 25, fun_f, wit);
    }
  }
}

/* _ch_walk_buck_d(): walk 64-bit HAMT bucket.
*/
static void
_ch_walk_buck_d(u3h_buck_d* hab_u, void (*fun_f)(c3_d, void*), void* wit)
{
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    fun_f(u3h_slot_to_noun_d(hab_u->sot_w[i_h]), wit);
  }
}

/* _ch_walk_node_d(): walk 64-bit HAMT node.
*/
static void
_ch_walk_node_d(u3h_node_d* han_u, c3_h lef_h, void (*fun_f)(c3_d, void*), void* wit)
{
  c3_h len_h = _ch_popcount(han_u->map_h);
  c3_h i_h;

  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot_d sot_w = han_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun_d(sot_w)) ) {
      fun_f(u3h_slot_to_noun_d(sot_w), wit);
    }
    else {
      void* hav_v = u3h_slot_to_node_d(sot_w);

      if ( 0 == lef_h ) {
        _ch_walk_buck_d(hav_v, fun_f, wit);
      } else {
        _ch_walk_node_d(hav_v, lef_h, fun_f, wit);
      }
    }
  }
}

/* u3h_walk_with_d(): traverse 64-bit HAMT with key, value fn and data
 *                     argument; RETAINS.
*/
void
u3h_walk_with_d(c3_d har_p, void (*fun_f)(c3_d, void*), void* wit)
{
  u3h_root_d* har_u = (u3h_root_d *)u3a_into_d(har_p);
  c3_h         i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot_d sot_w = har_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun_d(sot_w)) ) {
      fun_f(u3h_slot_to_noun_d(sot_w), wit);
    }
    else if ( _(u3h_slot_is_node_d(sot_w)) ) {
      u3h_node_d* han_u = (u3h_node_d *)u3h_slot_to_node_d(sot_w);

      _ch_walk_node_d(han_u, 25, fun_f, wit);
    }
  }
}

/* _ch_walk_plain(): use plain u3_noun fun_f for each node
 */
static void
_ch_walk_plain(u3_noun kev, void* wit)
{
  void (*fun_f)(u3_noun) = (void (*)(u3_noun))wit;
  fun_f(kev);
}

/* u3h_walk(): u3h_walk_with, but with no data argument
*/
void
u3h_walk(u3p(u3h_root) har_p, void (*fun_f)(u3_noun))
{
  u3h_walk_with(har_p, _ch_walk_plain, (void *)fun_f);
}

/* _ch_take_noun(): take key and call [fun_f] on val.
*/
static u3h_slot
_ch_take_noun(u3h_slot sot_w, u3_funk fun_f)
{
  u3_noun kov = u3h_slot_to_noun(sot_w);
  u3_noun kev = u3nc(u3a_take(u3h(kov)),
                     fun_f(u3t(kov)));

  return u3h_noun_to_slot(kev);
}

/* _ch_take_buck(): take bucket and contents
*/
static u3h_slot
_ch_take_buck(u3h_slot sot_w, u3_funk fun_f)
{
  u3h_buck* hab_u = u3h_slot_to_node(sot_w);
  u3h_buck* bah_u = _ch_buck_new(hab_u->len_h);
  c3_h        i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    bah_u->sot_w[i_h] = _ch_take_noun(hab_u->sot_w[i_h], fun_f);
  }

  return u3h_node_to_slot(bah_u);
}

/* _ch_take_node(): take node and contents
*/
static u3h_slot
_ch_take_node(u3h_slot sot_w, c3_h lef_h, u3_funk fun_f)
{
  u3h_node* han_u = u3h_slot_to_node(sot_w);
  c3_h      len_h = _ch_popcount(han_u->map_h);
  u3h_node* nah_u = _ch_node_new(len_h);
  c3_h       i_h;

  nah_u->map_h = han_u->map_h;
  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot    tos_w = han_u->sot_w[i_h];
    nah_u->sot_w[i_h] = ( c3y == u3h_slot_is_noun(tos_w) )
                        ? _ch_take_noun(tos_w, fun_f)
                        :  ( 0 == lef_h )
                           ? _ch_take_buck(tos_w, fun_f)
                           : _ch_take_node(tos_w, lef_h, fun_f);
  }

  return u3h_node_to_slot(nah_u);
}

/* u3h_take_with(): gain hashtable, copying junior keys
** and calling [fun_f] on values
*/
u3p(u3h_root)
u3h_take_with(u3p(u3h_root) har_p, u3_funk fun_f)
{
  u3h_root*     har_u = u3to(u3h_root, har_p);
  u3p(u3h_root) rah_p = u3h_new_cache(har_u->max_w);
  u3h_root*     rah_u = u3to(u3h_root, rah_p);
  c3_h            i_h;

  rah_u->use_w = har_u->use_w;
  rah_u->arm_u = har_u->arm_u;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot sot_w = har_u->sot_w[i_h];
    if ( c3n == u3h_slot_is_null(sot_w) ) {
      rah_u->sot_w[i_h] = ( c3y == u3h_slot_is_noun(sot_w) )
                          ? _ch_take_noun(sot_w, fun_f)
                          : _ch_take_node(sot_w, 25, fun_f);
    }
  }

  return rah_p;
}

/* u3h_take(): gain hashtable, copying junior nouns
*/
u3p(u3h_root)
u3h_take(u3p(u3h_root) har_p)
{
  return u3h_take_with(har_p, u3a_take);
}

static void
_ch_mark_kev(u3_noun kev, u3h_mass* mas_u)
{
  u3a_cell* kev_u = u3a_to_ptr(kev);
  c3_w      kev_w = u3a_mark_rptr(kev_u);

  //  size of 0 means "already marked"; skip children
  //
  if ( kev_w ) {
    mas_u->key_w += u3a_mark_noun(kev_u->hed);
    mas_u->val_w += u3a_mark_noun(kev_u->tel);
    mas_u->kev_w += kev_w;
  }
}

/* _ch_mark_buck(): mark bucket for gc.
*/
static void
_ch_mark_buck(u3h_buck* hab_u, u3h_mass* mas_u)
{
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    _ch_mark_kev(u3h_slot_to_noun(hab_u->sot_w[i_h]), mas_u);
  }

  mas_u->nod_w += u3a_mark_ptr(hab_u);
}

/* _ch_mark_node(): mark node for gc.
*/
static void
_ch_mark_node(u3h_node* han_u, c3_h lef_h, u3h_mass* mas_u)
{
  c3_h len_h = _ch_popcount(han_u->map_h);
  c3_h i_h;

  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot sot_w = han_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      _ch_mark_kev(u3h_slot_to_noun(sot_w), mas_u);
    }
    else {
      void* hav_v = u3h_slot_to_node(sot_w);

      if ( 0 == lef_h ) {
        _ch_mark_buck(hav_v, mas_u);
      } else {
        _ch_mark_node(hav_v, lef_h, mas_u);
      }
    }
  }

  mas_u->nod_w += u3a_mark_ptr(han_u);
}

/* u3h_mark(): mark hashtable for gc.
*/
void
u3h_mark(u3p(u3h_root) har_p, u3h_mass* mas_u)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_h        i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot sot_w = har_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      _ch_mark_kev(u3h_slot_to_noun(sot_w), mas_u);
    }
    else if ( _(u3h_slot_is_node(sot_w)) ) {
      _ch_mark_node(u3h_slot_to_node(sot_w), 25, mas_u);
    }
  }

  mas_u->nod_w += u3a_mark_ptr(har_u);
}

/* u3h_mark_tot(): mark hashtable for gc.
*/
c3_w
u3h_mark_tot(u3p(u3h_root) har_p)
{
  u3h_mass mas_u = {0};
  u3h_mark(har_p, &mas_u);
  return (mas_u.key_w + mas_u.val_w + mas_u.kev_w + mas_u.nod_w);
}

static void
_ch_relocate_noun(u3h_slot *sot_w)
{
  u3_noun kev = u3h_slot_to_noun(*sot_w);
  u3a_relocate_noun(&kev);
  *sot_w = u3h_noun_to_slot(kev);
}

static void
_ch_relocate_buck(u3h_slot *sot_w)
{
  u3h_buck *hab_u = u3h_slot_to_node(*sot_w);
  u3_post   new_p, sot_p = u3a_outa(hab_u);
  c3_t      fir_t;

  new_p  = u3a_mark_relocate_post(sot_p, &fir_t);
  *sot_w = u3h_node_to_slot(u3a_into(new_p));

  if ( !fir_t ) return;

  for ( c3_h i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    _ch_relocate_noun(&(hab_u->sot_w[i_h]));
  }
}

static void
_ch_relocate_slot(u3h_slot *sot_w, c3_h lef_h);

static void
_ch_relocate_node(u3h_slot *sot_w, c3_h lef_h)
{
  u3h_node* han_u = u3h_slot_to_node(*sot_w);
  u3_post   new_p, sot_p = u3a_outa(han_u);
  c3_h      len_h;
  c3_t      fir_t;

  new_p  = u3a_mark_relocate_post(sot_p, &fir_t);
  *sot_w = u3h_node_to_slot(u3a_into(new_p));

  if ( !fir_t ) return;

  len_h  = _ch_popcount(han_u->map_h);
  lef_h -= 5;

  for ( c3_h i_h = 0; i_h < len_h; i_h++ ) {
    _ch_relocate_slot(&(han_u->sot_w[i_h]), lef_h);
  }
}

static void
_ch_relocate_slot(u3h_slot *sot_w, c3_h lef_h)
{
  if ( c3y == u3h_slot_is_noun(*sot_w) ) {
    _ch_relocate_noun(sot_w);
  }
  else if ( !lef_h ) {
    _ch_relocate_buck(sot_w);
  }
  else {
    _ch_relocate_node(sot_w, lef_h);
  }
}

/* u3h_relocate(): relocate hashtable for compaction.
*/
void
u3h_relocate(u3p(u3h_root) *har_p)
{
  u3_post new_p, old_p = *har_p;
  u3h_root*      har_u = u3to(u3h_root, old_p);
  c3_h    i_h;
  c3_t    fir_t;

  new_p  = u3a_mark_relocate_post(old_p, &fir_t);
  *har_p = new_p;

  if ( !fir_t ) return;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot sot_w = har_u->sot_w[i_h];

    if ( c3n == u3h_slot_is_null(sot_w) ) {
      _ch_relocate_slot(&(har_u->sot_w[i_h]), 25);
    }
  }
}

/* _ch_count_buck(): count bucket for gc.
*/
c3_w
_ch_count_buck(u3h_buck* hab_u)
{
  c3_w tot_w = 0;
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    tot_w += u3a_count_noun(u3h_slot_to_noun(hab_u->sot_w[i_h]));
  }
  tot_w += u3a_count_ptr(hab_u);

  return tot_w;
}

/* _ch_count_node(): count node for gc.
*/
c3_w
_ch_count_node(u3h_node* han_u, c3_h lef_h)
{
  c3_w tot_w = 0;
  c3_h len_h = _ch_popcount(han_u->map_h);
  c3_h i_h;

  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot sot_w = han_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3_noun kev = u3h_slot_to_noun(sot_w);

      tot_w += u3a_count_noun(kev);
    }
    else {
      void* hav_v = u3h_slot_to_node(sot_w);

      if ( 0 == lef_h ) {
        tot_w += _ch_count_buck(hav_v);
      } else {
        tot_w += _ch_count_node(hav_v, lef_h);
      }
    }
  }

  tot_w += u3a_count_ptr(han_u);

  return tot_w;
}

/* u3h_count(): count hashtable for gc.
*/
c3_w
u3h_count(u3p(u3h_root) har_p)
{
  c3_w tot_w = 0;
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_h        i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot sot_w = har_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3_noun kev = u3h_slot_to_noun(sot_w);

      tot_w += u3a_count_noun(kev);
    }
    else if ( _(u3h_slot_is_node(sot_w)) ) {
      u3h_node* han_u = u3h_slot_to_node(sot_w);

      tot_w += _ch_count_node(han_u, 25);
    }
  }

  tot_w += u3a_count_ptr(har_u);

  return tot_w;
}

/* _ch_discount_buck(): discount bucket for gc.
*/
c3_w
_ch_discount_buck(u3h_buck* hab_u)
{
  c3_w tot_w = 0;
  c3_h i_h;

  for ( i_h = 0; i_h < hab_u->len_h; i_h++ ) {
    tot_w += u3a_discount_noun(u3h_slot_to_noun(hab_u->sot_w[i_h]));
  }
  tot_w += u3a_discount_ptr(hab_u);

  return tot_w;
}

/* _ch_discount_node(): discount node for gc.
*/
c3_w
_ch_discount_node(u3h_node* han_u, c3_h lef_h)
{
  c3_w tot_w = 0;
  c3_h len_h = _ch_popcount(han_u->map_h);
  c3_h i_h;

  lef_h -= 5;

  for ( i_h = 0; i_h < len_h; i_h++ ) {
    u3h_slot sot_w = han_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3_noun kev = u3h_slot_to_noun(sot_w);

      tot_w += u3a_discount_noun(kev);
    }
    else {
      void* hav_v = u3h_slot_to_node(sot_w);

      if ( 0 == lef_h ) {
        tot_w += _ch_discount_buck(hav_v);
      } else {
        tot_w += _ch_discount_node(hav_v, lef_h);
      }
    }
  }

  tot_w += u3a_discount_ptr(han_u);

  return tot_w;
}

/* u3h_discount(): discount hashtable for gc.
*/
c3_w
u3h_discount(u3p(u3h_root) har_p)
{
  c3_w tot_w = 0;
  u3h_root* har_u = u3to(u3h_root, har_p);
  c3_h        i_h;

  for ( i_h = 0; i_h < 64; i_h++ ) {
    u3h_slot sot_w = har_u->sot_w[i_h];

    if ( _(u3h_slot_is_noun(sot_w)) ) {
      u3_noun kev = u3h_slot_to_noun(sot_w);

      tot_w += u3a_discount_noun(kev);
    }
    else if ( _(u3h_slot_is_node(sot_w)) ) {
      u3h_node* han_u = u3h_slot_to_node(sot_w);

      tot_w += _ch_discount_node(han_u, 25);
    }
  }

  tot_w += u3a_discount_ptr(har_u);

  return tot_w;
}

/* u3h_wyt(): number of entries
*/
c3_w
u3h_wyt(u3p(u3h_root) har_p)
{
  u3h_root* har_u = u3to(u3h_root, har_p);
  return har_u->use_w;
}
