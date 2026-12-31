/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

#ifdef U3_MINT_REUSE
c3_d u3z_Mint_effect_d;

//  In [%tsgr a b], +mint compiles a with goal %noun. Its type
//  becomes the subject of b. Feed the exact [type formula] back via
//  %hand so Hoon still performs the composition and checks b.
static u3_weak
_mint_prefix(u3_noun cor, u3_noun sut, u3_noun gen)
{
  u3_noun left;
  if (  c3__void == sut || !u3R->par_p || u3R->ski.gul
     || (u3R->how.fag_w & u3a_flag_cash)
     || (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram))
     || c3n == u3r_pq(gen, c3__tsgr, &left, 0)
     || c3n == u3du(left) )
  {
    return u3_none;
  }

  switch ( u3h(left) ) {
    case 0: case c3__hand: case c3__limb: case c3__wing:
    case c3__rock: case c3__sand: return u3_none;
  }

  u3a_road* par_u = u3to(u3a_road, u3R->par_p);
  c3_t send_t = par_u->par_p && c3y == u3a_is_senior(u3R, left)
                             && c3y == u3a_is_senior(u3R, sut);

  //  Preserve the complete compiler core, including vet, recursion
  //  guards, subject, battery and context. Only the sample changes.
  u3_noun gate = u3i_edit(u3k(cor), 6, u3nc(c3__noun, u3k(left)));
  u3_noun key = u3z_key(c3_s4('m','p','f','x'), gate);
  u3_weak out = u3z_find(u3z_memo_toss, key);
  if ( u3_none == out && send_t ) {
    u3_weak old = u3h_git(par_u->cax.har_p, u3z_mint_in);
    if ( u3_none != old && c3y == u3r_sing(gate, u3h(old)) ) {
      out = u3k(u3t(old));
#ifdef U3_MINT_STATS
      fprintf(stderr, "mint sibling\n");
#endif
    }
  }

  if ( u3_none == out ) {
    c3_d effect_d = u3z_Mint_effect_d;
    out = u3n_nock_on(u3k(gate), u3k(u3h(gate)));
    if ( effect_d == u3z_Mint_effect_d ) {
      u3z_save(u3z_memo_toss, u3k(key), out);
      if ( send_t ) {
        u3_noun item = u3nc(u3k(gate), u3k(out));
        u3z_save(u3z_memo_toss, u3z_mint_out, item);
        u3z(item);
      }
    }
#ifdef U3_MINT_STATS
    fprintf(stderr, "mint miss\n");
#endif
  }
#ifdef U3_MINT_STATS
  else fprintf(stderr, "mint hit\n");
#endif
  u3z(key);
  u3z(gate);
  u3_noun next = u3i_edit(u3k(cor), 54, u3nc(c3__hand, out));
  return u3n_nock_on(next, u3k(u3h(cor)));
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

    if ( u3_none != pro ) {
      u3z(key);
      return pro;
    }
    else {
#ifdef U3_MINT_REUSE
      pro = _mint_prefix(cor, sut, gen);
#ifdef U3_MINT_VERIFY
      //  Compare the entire inferred type and formula on eligible calls.
      if ( u3_none != pro ) {
        u3_noun ref = u3n_nock_on(u3k(cor), u3k(u3h(cor)));
        u3_assert( c3y == u3r_sing(ref, pro) );
        u3z(ref);
        fprintf(stderr, "mint verified\n");
      }
#endif
      if ( u3_none == pro )
#endif
      {
        pro = u3n_nock_on(u3k(cor), u3k(u3x_at(u3x_bat, cor)));
      }
      return u3z_save(u3z_memo_toss, key, pro);
    }
  }
}
