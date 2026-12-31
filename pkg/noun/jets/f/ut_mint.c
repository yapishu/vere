/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

#ifdef U3_MINT_TRACE
#include <time.h>

c3_h u3a_Epoch_h, u3a_Read_h[1 << 21][2];
c3_d u3j_Kicks_d;
static c3_h _mint_seq_h;

static c3_d
_mint_time(void)
{
  struct timespec now_u;
  clock_gettime(CLOCK_MONOTONIC, &now_u);
  return (c3_d)now_u.tv_sec * 1000000000 + now_u.tv_nsec;
}

//  Partition sut into the subtrees at axes 16..31, stopping at atoms.
//  Keep the shallow shape even when an edge is never observed.
typedef struct {
  c3_h shp_h, msk_h, mug_h[16];
} _mint_view;

static void
_mint_cut(_mint_view* vie_u, u3_noun sut, c3_h axe_h, c3_h beg_h, int saw_i)
{
  if ( axe_h >= 16 || c3n == u3du(sut) ) {
    while ( axe_h < 16 ) axe_h <<= 1;
    vie_u->mug_h[axe_h - 16] = u3r_mug(sut);
    if ( saw_i ) vie_u->msk_h |= 1u << (axe_h - 16);
  }
  else {
    c3_h* red_h = u3a_Read_h[u3a_trace_slot(sut)];
    vie_u->shp_h |= 1u << (axe_h - 1);
    _mint_cut(vie_u, u3h(sut), axe_h * 2,     beg_h, red_h[0] >= beg_h);
    _mint_cut(vie_u, u3t(sut), axe_h * 2 + 1, beg_h, red_h[1] >= beg_h);
  }
}

static void
_mint_report(c3_h beg_h, c3_d dur_d, c3_d jet_d, int hit_i, u3_noun vet,
             u3_noun sut, u3_noun gol, u3_noun gen, u3_noun bat, u3_noun pro)
{
  _mint_view vie_u = {0};
  u3_noun p, q, axe, typ, fol;
  c3_h bas_h = 0, way_h = 0, tag_h = 0;
  _mint_cut(&vie_u, sut, 1, beg_h, 1);
  if ( c3y == u3r_pq(sut, c3__face, &p, &q) ) {
    bas_h = u3r_mug(q);
    way_h = 1;
  }
  else if ( c3y == u3r_pq(sut, c3__cell, &p, &q) ) {
    bas_h = u3r_mug(q);
    way_h = 3;
  }
  if ( c3y == u3du(gen) && c3y == u3a_is_cat(u3h(gen)) ) tag_h = u3h(gen);
  u3x_cell(pro, &typ, &fol);
  if ( c3n == u3r_p(fol, 0, &axe) || c3n == u3a_is_cat(axe) ) axe = 0;

  fprintf(stderr, "mint-view %u %u %d %" PRIc3_d " %" PRIc3_d
          " %x %x %x %x %x %x %x %x %x %u %x %" PRIc3_w " %x %x",
          beg_h, _mint_seq_h, hit_i, dur_d, jet_d,
          u3r_mug(vet), u3r_mug(sut), u3r_mug(gol), u3r_mug(gen), u3r_mug(bat),
          u3r_mug(pro), u3r_mug(typ), u3r_mug(fol), tag_h,
          way_h, bas_h, (c3_w)axe, vie_u.shp_h, vie_u.msk_h);
  for ( int i = 0; i < 16; i++ ) fprintf(stderr, " %x", vie_u.mug_h[i]);
  fprintf(stderr, "\n");
}
#endif

u3_noun
u3wfu_mint(u3_noun cor)
{
  u3_noun bat, sut, gol, gen, van;

  if (  (c3n == u3r_mean(cor, {u3x_sam_2, &gol},
                              {u3x_sam_3, &gen},
                              {u3x_con, &van}))
     || (u3_none == (bat = u3r_at(u3x_bat, van)))
     || (u3_none == (sut = u3r_at(u3x_sam, van))) )
  {
    return u3m_bail(c3__fail);
  }
  else {
    c3_m  fun_m = 141 + c3__mint;
    u3_weak vet = u3r_at(u3qfu_van_vet, van);
    if ( u3_none == vet ) return u3m_bail(c3__fail);
    u3_noun key = u3z_key_5(fun_m, vet, sut, gol, gen, bat);
    u3_weak pro = u3z_find(u3z_memo_toss, key);

#ifdef U3_MINT_TRACE
    //  Exclude the initial cache probe from this body's reads.
    c3_h beg_h = ++_mint_seq_h, par_h = u3a_Epoch_h;
    c3_d jet_d = u3j_Kicks_d, tim_d = _mint_time();
    int hit_i = (u3_none != pro);
    u3_assert(beg_h);
    u3a_Epoch_h = beg_h;
    if ( !hit_i ) {
      pro = u3n_nock_on(u3k(cor), u3k(u3x_at(u3x_bat, cor)));
      pro = u3z_save(u3z_memo_toss, u3k(key), pro);
    }
    u3a_Epoch_h = 0;
    _mint_report(beg_h, _mint_time() - tim_d, u3j_Kicks_d - jet_d, hit_i,
                 vet, sut, gol, gen, bat, pro);
    u3a_Epoch_h = par_h ? _mint_seq_h : 0;
    u3z(key);
    return pro;
#else
    if ( u3_none != pro ) {
      u3z(key);
      return pro;
    }
    else {
      pro = u3n_nock_on(u3k(cor), u3k(u3x_at(u3x_bat, cor)));
      return u3z_save(u3z_memo_toss, key, pro);
    }
#endif
  }
}
