/// @file

#include "jets.h"

#include <stdatomic.h>

#include "allocate.h"
#include "hashtable.h"
#include "imprison.h"
#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"
#include "log.h"
#include "manage.h"
#include "nock.h"
#include "options.h"
#include "retrieve.h"
#include "serial.h"
#include "trace.h"
#include "urcrypt.h"
#include "vortex.h"
#include "xtract.h"

//static c3_d _calls_d = 0;

/**  Functions.
**/

/* _cj_count(): count and link dashboard entries.
*/
static c3_w
_cj_count(u3j_core* par_u, u3j_core* dev_u)
{
  c3_w len_l = 0;
  c3_w i_w;

  if ( dev_u ) {
    for ( i_w = 0; 0 != dev_u[i_w].cos_c; i_w++ ) {
      u3j_core* kid_u = &dev_u[i_w];

      if ( par_u ) {
        kid_u->par_u = par_u;
      }
      len_l += _cj_count(kid_u, kid_u->dev_u);
    }
  }
  return 1 + len_l;
}

/* _cj_core_loc(): location noun from u3j_core.
 */
static u3_noun
_cj_core_loc(u3_noun pel, u3j_core* cop_u)
{
  c3_w    i_w;
  u3_noun nam = u3i_string(cop_u->cos_c),
          huc = u3_nul,
          pat;

  if ( cop_u->huc_u ) {
    for ( i_w = 0; 0 != cop_u->huc_u[i_w].nam_c; ++i_w ) {
      u3j_hood* huc_u = &(cop_u->huc_u[i_w]);
      u3_noun   fol   = ( c3n == huc_u->kic_o )
                      ? u3nc(0, huc_u->axe_l)
                      : u3nt(9, huc_u->axe_l, u3nc(0,
                            (0 == huc_u->sax_l) ? 1 : huc_u->sax_l));
      huc = u3kdb_put(huc, u3i_string(huc_u->nam_c), fol);
    }
  }

  pat = ( 0 == cop_u->axe_l )
      ? u3nt(c3y, c3y, pel)
      : ( (3 == cop_u->axe_l) && (c3y == u3h(u3h(pel))) )
      ? u3nt(c3y, c3n, pel)
      : u3nt(c3n, cop_u->axe_l, pel);

  return u3nt(pat, nam, huc);
}

/* _cj_hash(): noun from pasted-in battery hash
 */
static u3_noun
_cj_hash(c3_c* has_c)
{
  c3_w i_w, len_w = strlen(has_c);
  if ( 64 != len_w ) {
    u3l_log("bash not 64 characters: %s", has_c);
    u3_assert(0);
  }
  u3_assert( 64 == len_w );
  c3_y dig_y[32];
  for ( i_w = 0; i_w < 64; ) {
    c3_y hi_y  = has_c[i_w++],
         lo_y  = has_c[i_w++],
         hid_y = hi_y >= 'a' ? (hi_y - 'a') + 10 : hi_y - '0',
         lod_y = lo_y >= 'a' ? (lo_y - 'a') + 10 : lo_y - '0';
    dig_y[32-(i_w>>1)] = hid_y << 4 | lod_y;
  }
  u3_noun pro = u3i_bytes(32, dig_y);
  return pro;
}

/* _cj_bash(): battery hash. RETAIN.
 */
static u3_noun
_cj_bash(u3_noun bat)
{
  if ( u3C.wag_h & u3o_hashless ) {
    return u3_nul;
  }

  u3_weak pro;
  u3a_road* rod_u = u3R;
  while ( 1 ) {
    pro = u3h_get(rod_u->jed.bas_p, bat);

    if ( u3_none != pro ) {
      break;
    }

    if ( rod_u->par_p ) {
      rod_u = u3to(u3_road, rod_u->par_p);
    }
    else {
      u3i_slab sab_u;
      c3_w     bit_w = u3s_jam_fib(&sab_u, bat);
      c3_w     met_w = (bit_w + 0x7) >> 3;
      //  XX assumes little-endian
      //
      c3_y*    fat_y = sab_u.buf_y;
      c3_y     dig_y[32];
      urcrypt_shay(fat_y, met_w, dig_y);

      pro = u3i_bytes(32, dig_y);
      u3_noun bat_sole = u3m_sole_home(u3k(bat));
      u3h_put(u3R->jed.bas_p, bat_sole, u3m_sole_home(u3k(pro)));
      u3z(bat_sole);
      u3i_slab_free(&sab_u);
      break;
    }
  }
  return pro;
}

/* _cj_mine_par_old(): register hooks and parent location within existing
 *                     axis in ancestor list or u3_none.
 */
static u3_weak
_cj_mine_par_old(u3_noun lan, u3_noun axe, u3_noun pel, u3_noun loc)
{
  u3_noun par;
  u3_weak pro;

  if ( u3_nul == lan ) {
    pro = u3_none;
    u3z(axe); u3z(pel); u3z(loc);
  }
  else if ( c3y == u3r_sing(axe, u3h(par = u3h(lan))) ) {
    u3_noun lol = u3kdb_put(u3k(u3t(par)), pel, loc),
            rap = u3nc(axe, lol);
    pro = u3nc(rap, u3k(u3t(lan)));
  }
  else {
    u3_weak nex = _cj_mine_par_old(u3k(u3t(lan)), axe, pel, loc);
    if ( u3_none == nex ) {
      pro = u3_none;
    }
    else {
      pro = u3nc(u3k(par), nex);
    }
  }

  u3z(lan);
  return pro;
}

/* _cj_mine_par_new(): insert ancestor within lan at sorted index.
 */
static u3_noun
_cj_mine_par_new(u3_noun lan, u3_noun axe, u3_noun pel, u3_noun loc)
{
  u3_weak pro;

  if ( (u3_nul == lan) || (c3y == u3qa_lth(axe, u3h(u3h(lan)))) ) {
    u3_noun par = u3nc(axe, u3kdb_put(u3_nul, pel, loc));
    pro = u3nc(par, lan);
  }
  else {
    pro = u3nc(u3k(u3h(lan)),
                _cj_mine_par_new(u3k(u3t(lan)), axe, pel, loc));
    u3z(lan);
  }

  return pro;
}

/* _cj_mine_par(): register a location as an ancestor
 *                 in a list of ancestors.
 */
static u3_noun
_cj_mine_par(u3_noun lan, u3_noun axe, u3_noun pel, u3_noun loc)
{
  u3_weak old = _cj_mine_par_old(u3k(lan), u3k(axe), u3k(pel), u3k(loc));
  if ( u3_none != old ) {
    u3z(lan); u3z(axe); u3z(pel); u3z(loc);
    return old;
  }
  else {
    return _cj_mine_par_new(lan, axe, pel, loc);
  }
}


/* _cj_gust(): add location to registry.
*/
static u3_noun
_cj_gust(u3_weak reg, u3_noun axe, u3_noun pel, u3_noun loc)
{
  u3_noun ger;
  if ( u3_none == reg ) {
    reg = u3nc(u3_nul, u3_nul);
  }

  ger = ( 0 == axe )
      ? u3nc(u3kdb_put(u3k(u3h(reg)), pel, loc), u3k(u3t(reg)))
      : u3nc(u3k(u3h(reg)), _cj_mine_par(u3k(u3t(reg)), axe, pel, loc));

  u3z(reg);
  return ger;
}

/* _cj_axis(): axis from formula, or 0.  `fol` is RETAINED.
*/
static c3_l
_cj_axis(u3_noun fol)
{
  u3_noun p_fol, q_fol, r_fol;

  while ( _(u3du(fol)) && (11 == u3h(fol)) )
    { fol = u3t(u3t(fol)); }

  if ( !_(u3r_trel(fol, &p_fol, &q_fol, &r_fol)) ) {
    if ( !_(u3r_cell(fol, &p_fol, &q_fol)) ||
         (0 != p_fol) ||
         (!_(u3a_is_cat(q_fol))) )
    {
      u3l_log("axis: bad a");
      return 0;
    }
    return q_fol;
  }
  else {
    if ( 9 != p_fol )
      { u3l_log("axis: bad b"); return 0; }
    if ( !_(u3a_is_cat(q_fol)) )
      { u3l_log("axis: bad c"); return 0; }
    if ( !_(u3du(r_fol)) || (0 != u3h(r_fol)) || (1 != u3t(r_fol)) )
      { u3l_log("axis: bad d"); return 0; }

    return q_fol;
  }
}

/* _cj_warm_hump(): generate axis-to-arm map.  RETAIN.
*/
static u3_noun
_cj_warm_hump(c3_l jax_l, u3_noun huc)
{
  u3_noun     hap = u3_nul;
  u3j_core* cop_u;

  /* Compute axes of all correctly declared arms.
  */
  if ( jax_l && (cop_u = &u3D.ray_u[jax_l])->arm_u ) {
    u3j_harm* jet_u;
    c3_l        i_l;

    for ( i_l = 0; (jet_u = &cop_u->arm_u[i_l])->fcs_c; i_l++ ) {
      c3_l axe_l = 0;

      if ( '.' == *(jet_u->fcs_c) ) {
        c3_d axe_d = 0;

        if ( (1 != sscanf(jet_u->fcs_c+1, "%" SCNu64, &axe_d)) ||
             axe_d >> 32ULL ||
             (((c3_w)1 << 31) & (axe_l = (c3_w)axe_d)) ||
             (axe_l < 2) )
        {
          u3l_log("jets: activate: bad fcs %s", jet_u->fcs_c);
        }
      }
      else {
        u3_noun nam = u3i_string(jet_u->fcs_c);
        u3_noun fol = u3kdb_get(u3k(huc), nam);

        if ( u3_none == fol ) {
          u3l_log("jets: activate: bad fcs %s", jet_u->fcs_c);
        }
        else {
          axe_l = _cj_axis(fol);
          u3z(fol);
        }
      }
      if ( 0 != axe_l ) {
        hap = u3kdb_put(hap, axe_l, i_l);
      }
    }
  }
  return hap;
}

static u3_noun
_cj_cap_arg(u3_noun a, u3_noun unused)
{
  return u3qc_cap(u3x_atom(a));
}

static u3_noun
_cj_mas_arg(u3_noun a, u3_noun unused)
{
  return u3qc_mas(u3x_atom(a));
}

static u3_noun
_cj_mug_arg(u3_noun sample, u3_noun unused)
{
  return u3r_mug(sample);
}

static u3_noun
_cj_flop_arg(u3_noun sample, u3_noun unused)
{
  return u3qb_flop(sample);
}

/* Every dashboard that selects the same wrapper can use its worker. */
static void
_cj_workers(u3j_harm* arm)
{
  static const u3j_worker workers[] = {
    { u3wa_add, u3qa_add, u3j_args_atoms },
    { u3wa_sub, u3qa_sub, u3j_args_atoms },
    { u3wa_mul, u3qa_mul, u3j_args_atoms },
    { u3wa_div, u3qa_div, u3j_args_atoms },
    { u3wa_mod, u3qa_mod, u3j_args_atoms },
    { u3wa_gth, u3qa_gth, u3j_args_atoms },
    { u3wa_gte, u3qa_gte, u3j_args_atoms },
    { u3wa_lth, u3qa_lth, u3j_args_atoms },
    { u3wa_lte, u3qa_lte, u3j_args_atoms },
    { u3wa_min, u3qa_min, u3j_args_atoms },
    { u3wa_max, u3qa_max, u3j_args_atoms },
    { u3wc_mix, u3qc_mix, u3j_args_atoms },
    { u3wc_peg, u3qc_peg, u3j_args_atoms },
    { u3wc_cap, _cj_cap_arg, u3j_args_sample },
    { u3wc_mas, _cj_mas_arg, u3j_args_sample },
    { u3wc_mug, _cj_mug_arg, u3j_args_sample },
    { u3wb_flop, _cj_flop_arg, u3j_args_sample },
    { u3we_pose, u3qe_pose, u3j_args_pair },
    { u3we_pfix, u3qe_pfix, u3j_args_pair },
    { u3we_plug, u3qe_plug, u3j_args_pair },
    { u3we_sfix, u3qe_sfix, u3j_args_pair },
    { u3wdi_has, u3qdi_has, u3j_args_context },
    { u3wdi_put, u3qdi_put, u3j_args_context },
    { u3wdb_get, u3qdb_get, u3j_args_context },
    { u3we_just_fun, u3qe_just_fun, u3j_args_context },
    { u3we_shim_fun, u3qe_shim_fun, u3j_args_context },
    { u3we_mask_fun, u3qe_mask_fun, u3j_args_context },
    { u3wb_murn, u3qb_murn, u3j_args_pair },
    { u3wb_skid, u3qb_skid, u3j_args_pair },
    { u3wb_skim, u3qb_skim, u3j_args_pair },
    { u3wb_skip, u3qb_skip, u3j_args_pair },
    { u3wb_turn, u3qb_turn, u3j_args_pair },
    { u3wb_weld, u3qb_weld, u3j_args_pair },
    { u3wb_mate, u3qb_mate, u3j_args_pair },
  };
  for ( ; arm && arm->fcs_c; ++arm ) {
    for ( size_t i = 0; i < c3_array_len(workers); ++i ) {
      if ( arm->fun_f == workers[i].wrap ) {
        arm->worker = &workers[i];
        break;
      }
    }
  }
}

/* _cj_install(): install dashboard entries.
*/
static c3_w
_cj_install(u3j_core* ray_u, c3_w jax_l, u3_noun pel, u3_noun lab, u3j_core* dev_u)
{
  c3_w i_w;
  u3_assert(u3R == &(u3H->rod_u));

  if ( dev_u ) {
    for ( i_w = 0; 0 != dev_u[i_w].cos_c; i_w++ ) {
      u3j_core* kid_u = &dev_u[i_w];
      u3_noun   loc   = _cj_core_loc(u3k(pel), kid_u),
                bal   = u3nc(u3k(u3h(u3t(loc))), u3k(lab));

      kid_u->jax_l   = jax_l;
      _cj_workers(kid_u->arm_u);
      ray_u[jax_l] = *kid_u;

      if ( kid_u->bas_u ) {
        c3_w j_w;
        for ( j_w = 0; 0 != kid_u->bas_u[j_w]; j_w++ ) {
          u3_noun key = u3m_sole_home(_cj_hash(kid_u->bas_u[j_w])),
                  hot = u3h_git(u3R->jed.hot_p, key),
                  old = ( u3_none == hot ) ? u3_none : u3k(u3h(hot)),
                  reg = _cj_gust(old, kid_u->axe_l, u3k(pel), u3k(loc)),
                  huc = u3t(u3t(loc)),
                  hap = _cj_warm_hump(jax_l, huc),
                  toh = u3nq(reg, jax_l, hap, u3k(bal));

          u3h_put(u3R->jed.hot_p, key, u3m_sole_home(toh));
          u3z(key);
        }
      }

      jax_l = _cj_install(ray_u, ++jax_l, loc, bal, kid_u->dev_u);
    }
  }
  u3z(pel);
  u3z(lab);
  return jax_l;
}

#if 0
/* _cj_by_gut(): (~(get by a) b), unifying; RETAINS a, b, AND result.
*/
static u3_weak
_cj_by_gut(u3_noun a, u3_noun b)
{
  if ( u3_nul == a ) {
    return u3_none;
  }
  else {
    u3_noun l_a, n_a, r_a;
    u3_noun pn_a, qn_a;

    u3x_trel(a, &n_a, &l_a, &r_a);
    u3x_cell(n_a, &pn_a, &qn_a);
    {
      if ( (c3y == u3r_sing(b, pn_a)) ) {
        return qn_a;
      }
      else {
        if ( c3y == u3qc_gor(b, pn_a) ) {
          return _cj_by_gut(l_a, b);
        }
        else return _cj_by_gut(r_a, b);
      }
    }
  }
}
#endif

/* _cj_chum(): decode chum as string.
*/
static c3_c*
_cj_chum(u3_noun chu)
{
  if ( _(u3ud(chu)) ) {
    return u3r_string(chu);
  }
  else {
    u3_noun h_chu = u3h(chu);
    u3_noun t_chu = u3t(chu);

    if ( !_(u3a_is_cat(t_chu)) ) {
      return 0;
    } else {
      c3_c* h_chu_c = u3r_string(h_chu);
      c3_c  buf[33];

      memset(buf, 0, 33);
      snprintf(buf, 32, "%s%"PRIc3_w, h_chu_c, t_chu);

      c3_free(h_chu_c);
      return strdup(buf);
    }
  }
}

/* _cj_je_fsck: fsck:je, or none.
*/
static u3_noun
_cj_je_fsck(u3_noun clu)
{
  u3_noun     p_clu, q_clu, r_clu;
  u3_noun     huk;
  c3_c*       nam_c;
  c3_l        axe_l;

  if ( c3n == u3r_trel(clu, &p_clu, &q_clu, &r_clu) ) {
    u3z(clu); return u3_none;
  }
  if ( 0 == (nam_c = _cj_chum(p_clu)) ) {
    u3z(clu); return u3_none;
  }
  while ( _(u3du(q_clu)) && (11 == u3h(q_clu)) ) {
    q_clu = u3t(u3t(q_clu));
  }
  if ( !_(u3du(q_clu)) ) {
    u3z(clu); c3_free(nam_c); return u3_none;
  }

  if ( (1 == u3h(q_clu)) && (0 == u3t(q_clu)) ) {
    axe_l = 0;
  }
  else {
    if ( (0 != u3h(q_clu)) || !_(u3a_is_cat(axe_l = u3t(q_clu))) ) {
      u3z(clu); c3_free(nam_c); return u3_none;
    }
  }

  {
    huk = 0;

    while ( _(u3du(r_clu)) ) {
      u3_noun ir_clu, tr_clu, pir_clu, qir_clu;

      if ( (c3n == u3r_cell(r_clu, &ir_clu, &tr_clu)) ||
           (c3n == u3r_cell(ir_clu, &pir_clu, &qir_clu)) ||
           (c3n == u3ud(pir_clu)) )
      {
        u3z(huk); u3z(clu); c3_free(nam_c); return u3_none;
      }
      huk = u3kdb_put(huk, u3k(pir_clu), u3k(qir_clu));
      r_clu = tr_clu;
    }
  }
  u3z(clu);

  {
    u3_noun pro = u3nt(u3i_string(nam_c), axe_l, huk);
    c3_free(nam_c);
    return pro;
  }
}

/* _cj_find_cold(): search cold state for `bat`s [bash registry].
 *                  RETAIN.
 */
static u3_weak
_cj_find_cold(u3_noun bat)
{
  u3a_road* rod_u = u3R;

  while ( rod_u->par_p ) {
    if ( u3h_wyt(rod_u->jed.cod_p) ) {
      u3_weak bar = u3h_get(rod_u->jed.cod_p, bat);
      if ( u3_none != bar ) {
        return bar;
      }
    }
    rod_u = u3to(u3a_road, rod_u->par_p);
  }
  return u3h_get(rod_u->jed.cod_p, bat);
}

/* _cj_find_warm(): search warm state for `loc`s activation.
 *                  RETAIN.
 */
static u3_weak
_cj_find_warm(u3_noun loc)
{
  u3a_road* rod_u = u3R;

  while ( 1 ) {
    u3_weak ank = u3h_get(rod_u->jed.war_p, loc);

    if ( u3_none != ank ) {
      return ank;
    }

    if ( rod_u->par_p ) {
      rod_u = u3to(u3_road, rod_u->par_p);
    }
    else return u3_none;
  }
}

static u3_weak _cj_spot(u3_noun cor, u3_weak* bas);

// The profiler can run Nock on the home road while a child is suspended.
static _Atomic c3_d _cj_registry_d;

c3_d
u3j_registry_generation(void)
{
  return atomic_load_explicit(&_cj_registry_d, memory_order_relaxed);
}

/* _cj_reg_change(): invalidate observations of the jet registry.
*/
static void
_cj_reg_change(void)
{
  u3n_arm_reset();
  atomic_fetch_add_explicit(&_cj_registry_d, 1, memory_order_relaxed);
}

static c3_d
_cj_reg_check(u3a_child_road* kid_u)
{
  c3_d gen_d = atomic_load_explicit(&_cj_registry_d, memory_order_relaxed);
  c3_o haz_o = __(u3C.wag_h & u3o_hashless);
  if ( kid_u->registry_d != gen_d || kid_u->hashless_o != haz_o ) {
    kid_u->gates_valid = 0;
    memset(kid_u->workers, 0, sizeof(kid_u->workers));
    memset(kid_u->parents, 0, sizeof(kid_u->parents));
    memset(kid_u->absent, 0, sizeof(kid_u->absent));
    kid_u->registry_d = gen_d;
    kid_u->hashless_o = haz_o;
  }
  return gen_d;
}

/* _cj_parent(): locate an enclosing core shared by successive calls.
**   The child road borrows both nouns from its ancestors. A lookup can
**   itself register a hot jet, changing the search order for this parent.
*/
static u3_weak
_cj_parent(u3_noun par)
{
  if ( !u3R->par_p || c3n == u3du(par) || c3n == u3a_is_ancestor(u3R, par) ) {
    return _cj_spot(par, NULL);
  }

  u3a_child_road* kid_u = (u3a_child_road*)u3R;
  size_t i = ((par >> 3) ^ (par >> 11)) % c3_array_len(kid_u->parents);
  u3a_jet_parent* ent_u = &kid_u->parents[i];
  c3_d gen_d = _cj_reg_check(kid_u);
  if ( ent_u->parent == par ) {
    return u3k(ent_u->location);
  }

  u3_weak loc = _cj_spot(par, NULL);
  if ( loc != u3_none &&
       gen_d == atomic_load_explicit(&_cj_registry_d, memory_order_relaxed) &&
       c3y == u3a_is_ancestor(u3R, loc) ) {
    u3m_hold();
    *ent_u = (u3a_jet_parent){par, loc};
    u3m_hold_done();
  }
  return loc;
}

/* _cj_reg_find(): locate core within registry. RETAIN.
 */
static u3_weak
_cj_reg_find(u3_noun reg, u3_noun cor)
{
  u3_noun pas = u3t(reg);
  u3_weak loc = u3qdb_git(u3h(reg), u3t(cor));
  if ( u3_none != loc ) {
    return u3k(loc);
  }
  else {
    while ( u3_nul != pas ) {
      u3_noun pap = u3h(pas),
              axe = u3h(pap),
              lol = u3t(pap);
      u3_weak par = u3r_at(axe, cor),
              pel;
      if ( u3_none != par ) {
        pel = _cj_parent(par);
        if ( u3_none != pel ) {
          loc = u3qdb_git(lol, pel);
          u3z(pel);
          if ( u3_none != loc ) {
            return u3k(loc);
          }
        }
      }
      pas = u3t(pas);
    }
    return u3_none;
  }
}

/* _cj_jit(): generate arbitrary warm jet-associated data.  RETAIN.
*/
static u3_noun
_cj_jit(c3_l jax_l, u3_noun bat)
{
  return u3_nul;
}

/* _cj_loc_axe(): axis-within-core from location (0 for root). RETAIN.
 */
static u3_noun
_cj_loc_axe(u3_noun loc)
{
  u3_noun pat = u3h(loc);
  return ( c3n == u3h(pat) )
    ? u3k(u3h(u3t(pat)))
    : (c3y == u3h(u3t(pat))) ? 0 : 3;
}

/* _cj_loc_pel(): parent location (or root noun, if root) of loc. RETAIN.
 */
static u3_noun
_cj_loc_pel(u3_noun loc)
{
  return u3k(u3t(u3t(u3h(loc))));
}

/* _cj_spot_cold(): spot, cold dashboard only. *bar is set to
 *                  the [bash registry] found for battery. RETAIN.
 */
static u3_weak
_cj_spot_cold(u3_noun cor, u3_weak* bar)
{
  *bar = _cj_find_cold(u3h(cor));
  if ( u3_none == *bar ) {
    return u3_none;
  }
  else {
    return _cj_reg_find(u3t(*bar), cor);
  }
}

/* _cj_spot_hot(): try to locate core by hot dashboard. if found,
 *                 the activation (warm state) is returned and the
 *                 location is produced at *loc. RETAIN.
 */
static u3_weak
_cj_spot_hot(u3_noun cor, u3_noun bas, u3_noun* loc)
{
  u3_noun bat = u3h(cor);
  u3_weak act = u3_none,
          hot = u3h_get(u3H->rod_u.jed.hot_p, bas);
  if ( u3_none != hot ) {
    u3_noun reg, jax, hap, bal;
    c3_l    jax_l;
    u3x_qual(hot, &reg, &jax, &hap, &bal);
    jax_l = (c3_l) jax;
    if ( u3_none != (*loc = _cj_reg_find(reg, cor)) ) {
      act = u3nq(jax_l, u3k(hap), u3k(bal), _cj_jit(jax_l, bat));
    }
    u3z(hot);
  }
  return act;
}

/* _cj_spot(): find location of cor. expensive. RETAIN.
 *             bas is complicated to make it easy to cache bashes.
 *             you can safely ignore it by passing NULL. Otherwise,
 *             if it points to u3_none, and no location is found,
 *             a bash will be PRODUCED there. if it contains a bash,
 *             that will be used instead of calling _cj_bash.
 */
static u3_weak
_cj_spot(u3_noun cor, u3_weak* bas)
{
  if ( c3y == u3ud(cor) ) return u3_none;

  u3_weak bak = u3_none,
          bar = u3_none,
          reg = u3_none,
          loc = _cj_spot_cold(cor, &bar);

  if ( NULL == bas ) {
    bas = &bak;
  }

  if ( u3_none != bar ) {
    if ( (u3_none == *bas) ) {
      *bas = u3k(u3h(bar));
    }
    reg = u3k(u3t(bar));
    u3z(bar);
  }

  if ( u3_none == loc ) {
    if ( u3_none == *bas ) {
      *bas = _cj_bash(u3h(cor));
    }

    if ( !(u3C.wag_h & u3o_hashless) ) {
      u3_weak act = _cj_spot_hot(cor, *bas, &loc);
      if ( u3_none != act ) {
        reg = _cj_gust(reg, _cj_loc_axe(loc), _cj_loc_pel(loc), u3k(loc));
        u3_noun bat_sole = u3m_sole_home(u3k(u3h(cor)));
        u3_noun val = u3m_sole_home(u3nc(u3k(*bas), u3k(reg)));
        _cj_reg_change();
        u3h_put(u3R->jed.cod_p, bat_sole, val);
        u3z(bat_sole);
        /* caution: could overwrites old value, debug batteries etc.
        **          old value contains old _cj_jit (from different
        **          battery). if we change jit to (map battery *),
        **          will need to merge with that map here.
        */
        loc = u3m_sole_home(loc);
        u3h_put(u3R->jed.war_p, loc, u3m_sole_home(act));
      }
    }
  }
  if ( u3_none != bak ) {
    u3z(bak);
  }
  if ( u3_none != reg ) {
    u3z(reg);
  }
  return loc;
}

/* _cj_cast(): create a u3j_fink that can be used to efficiently verify
 *             that another core is located where this one is. RETAIN.
 */
static u3p(u3j_fink)
_cj_cast(u3_noun cor, u3_noun loc)
{
  // Size the finder from the location and fill it in verification order.
  c3_w len_w = 0;
  for ( u3_noun pat = u3h(loc); c3n == u3h(pat); pat = u3h(u3t(u3t(pat))) ) {
    ++len_w;
  }

  u3j_fink* fin_u = u3a_walloc(c3_wiseof(u3j_fink) +
                               len_w * c3_wiseof(u3j_fist));
  fin_u->len_w = len_w;
  for ( c3_w i_w = 0; i_w < len_w; ++i_w ) {
    u3_noun dyn = u3t(u3h(loc));
    u3_noun pax = u3h(dyn);
    fin_u->fis_u[i_w].bat = u3k(u3h(cor));
    fin_u->fis_u[i_w].pax = u3k(pax);
    cor = u3r_at(pax, cor);
    loc = u3t(dyn);
  }
  fin_u->sat = u3k(cor);
  return u3of(u3j_fink, fin_u);
}

/* _cj_bat_sing(): [*bat] equals the battery of [cor]; if so, the slot
**   and the core's are unified (see u3r_sing_wed()). RETAIN.
*/
static inline c3_o
_cj_bat_sing(u3_noun* bat, u3_noun cor)
{
  return ( c3y == u3du(cor) )
         ? u3r_sing_wed(bat, &(((u3a_cell*)u3a_to_ptr(cor))->hed))
         : u3r_sing(*bat, u3h(cor));
}

// Axis 7 selects the enclosing core of a gate.
static inline u3_weak
_cj_step(u3_noun axis, u3_noun core)
{
  if ( axis == 7 ) {
    u3_noun pay = u3t(core);
    return c3y == u3du(pay) ? u3t(pay) : u3_none;
  }
  return u3r_at(axis, core);
}

/* _cj_fine(): check that a core matches a u3j_fink. RETAIN.
 */
static c3_o
_cj_fine(u3_noun cor, u3p(u3j_fink) fin_p)
{
  u3j_fink* fin_u = u3to(u3j_fink, fin_p);
  c3_w i_w;
  for ( i_w = 0; i_w < fin_u->len_w; ++i_w ) {
    u3j_fist* fis_u = &(fin_u->fis_u[i_w]);
    if ( c3n == _cj_bat_sing(&(fis_u->bat), cor) ) {
      return c3n;
    }
    else {
      cor = _cj_step(fis_u->pax, cor);
    }
  }
  return u3r_sing(fin_u->sat, cor);
}

/* _cj_nail(): resolve hot state for arm at axis within cores located
 *             at loc. a label will be PRODUCED at *lab, unconditionally.
 *             Arguments are RETAINED. Return value is yes if a jet driver
 *             is present.
 */
static c3_o
_cj_nail(u3_noun loc, u3_noun axe,
         u3_noun* lab, u3j_core** cop_u, u3j_harm** ham_u)
{
  c3_o ret_o;
  u3_noun jax, hap, bal, jit;
  u3_weak act;
  act = _cj_find_warm(loc);
  u3_assert(u3_none != act);
  u3x_qual(act, &jax, &hap, &bal, &jit);

  *lab = u3k(bal);
  if ( 0 == jax ) {
    ret_o = c3n;
  }
  else {
    u3_weak inx = u3qdb_git(hap, axe);
    if ( u3_none == inx ) {
      ret_o = c3n;
    }
    else {
      c3_l jax_l = jax,
           inx_l = inx;
      *cop_u = &(u3D.ray_u[jax_l]);
      *ham_u = &((*cop_u)->arm_u[inx_l]);
      ret_o = c3y;
    }
  }

  u3z(act);
  return ret_o;
}

c3_o
u3j_gate_is(u3_noun cor, u3_noun (*fun_f)(u3_noun))
{
  u3_weak loc = _cj_spot(cor, NULL);
  if ( loc == u3_none ) return c3n;
  u3_noun lab;
  u3j_core* core;
  u3j_harm* arm;
  c3_o jet = _cj_nail(loc, 2, &lab, &core, &arm);
  u3z(lab); u3z(loc);
  return __(jet == c3y && arm->liv == c3y && arm->fun_f == fun_f);
}

// A single context-relative parent and no static payload entries select
// the same native arm for every sample, until the registry changes.
const u3j_harm*
u3j_gate_fixed_driver(u3_noun gate)
{
  if ( c3n == u3du(gate) ) return NULL;
  u3_weak bar = _cj_find_cold(u3h(gate));
  if ( bar == u3_none ) return NULL;
  u3_noun reg = u3t(bar), paths = u3t(reg);
  const u3j_harm* driver = NULL;
  if ( !u3h(reg) && c3y == u3du(paths) && !u3t(paths) ) {
    u3_noun axis = u3h(u3h(paths));
    if ( c3y == u3a_is_cat(axis) && axis >= 7 && (axis >> (u3x_dep(axis) - 2)) == 7 ) {
      u3_weak loc = _cj_reg_find(reg, gate);
      if ( loc != u3_none ) {
        u3_noun lab;
        u3j_core* core;
        u3j_harm* arm;
        if ( c3y == _cj_nail(loc, 2, &lab, &core, &arm) &&
             arm->liv == c3y && arm->ice == c3y ) driver = arm;
        u3z(lab); u3z(loc);
      }
    }
  }
  u3z(bar);
  return driver;
}

/* _cj_hot_mean(): in parent, declare a core.  RETAINS.
*/
static c3_l
_cj_hot_mean(c3_l par_l, u3_noun nam)
{
  u3j_core* par_u;
  u3j_core* dev_u;

  if ( 0 != par_l ) {
    par_u = &u3D.ray_u[par_l];
    dev_u = par_u->dev_u;
  }
  else {
    par_u = 0;
    dev_u = u3D.dev_u;
  }

  {
    c3_w i_l = 0;
    u3j_core* cop_u;

    while ( (cop_u = &dev_u[i_l])->cos_c ) {
      if ( _(u3r_sing_c(cop_u->cos_c, nam)) ) {
#if 0
        u3l_log("hot: bound jet %"PRIc3_w"/%s/%s/",
                        cop_u->jax_l,
                        cop_u->cos_c,
                        par_u ? par_u->cos_c : "~");
#endif
        return cop_u->jax_l;
      }
      i_l++;
    }
  }
  return 0;
}

/* u3j_boot(): initialize jet system.
*/
c3_w
u3j_boot(c3_o nuu_o)
{
  _cj_reg_change();
  u3_assert(u3R == &(u3H->rod_u));

  u3D.len_l = _cj_count(0, u3D.dev_u);
  u3D.all_l = (2 * u3D.len_l) + 1024;     //  horrid heuristic

  u3D.ray_u = c3_malloc(u3D.all_l * sizeof(u3j_core));
  memset(u3D.ray_u, 0, (u3D.all_l * sizeof(u3j_core)));

  if ( c3n == nuu_o ) {
    u3h_free(u3R->jed.hot_p);
  }
  u3R->jed.hot_p = u3h_new();

  return _cj_install(u3D.ray_u, 1,
                     (c3_l) (long long) u3D.dev_u[0].par_u,
                     u3_nul,
                     u3D.dev_u);
}

/* _cj_soft(): kick softly by arm axis.
*/
static u3_noun
_cj_soft(u3_noun cor, u3_noun axe)
{
  u3_noun arm = u3x_at(axe, cor);

  return u3n_nock_on(cor, u3k(arm));
}

  void
  find_error(u3_noun cor,
             u3_noun old,
             u3_noun new);

/* _cj_kick_z(): try to kick by jet.  If no kick, produce u3_none.
**
** `cor` is RETAINED iff there is no kick, TRANSFERRED if one.
** `axe` is RETAINED.
*/
static u3_weak
_cj_kick_z(u3_noun cor, u3j_core* cop_u, u3j_harm* ham_u, u3_atom axe)
{
  u3n_arm_effect();
  if ( 0 == ham_u->fun_f ) {
    return u3_none;
  }

  if ( !_(ham_u->liv) ) {
    return u3_none;
  }
  else {
#ifdef U3_MEMORY_DEBUG
    c3_w cod_w;

    {
      char soc_c[5];

      memset(soc_c, 0, 5);
      strncpy(soc_c, cop_u->cos_c, 4);
      soc_c[4] = 0;
      cod_w = u3i_string(soc_c);
      cod_w = u3a_lush(cod_w);
    }
#endif

    if ( _(ham_u->ice) ) {
      u3_weak pro = ham_u->fun_f(cor);

#ifdef U3_MEMORY_DEBUG
      u3a_lop(cod_w);
#endif
      if ( u3_none != pro ) {
        u3z(cor);
        return pro;
      }
    }
    else {
      u3_weak pro, ame;

      ham_u->ice = c3y;
      pro = ham_u->fun_f(cor);
      ham_u->ice = c3n;

#ifdef U3_MEMORY_DEBUG
      u3a_lop(cod_w);
#endif
      if ( u3_none == pro ) {
        u3z(cor);
        return pro;
      }
      ham_u->liv = c3n;
      ame = _cj_soft(cor, axe);
      ham_u->liv = c3y;

      if ( c3n == u3r_sing(ame, pro) ) {
        u3l_log("test: %s %s: mismatch: good %x, bad %x",
               cop_u->cos_c,
               (!strcmp(".2", ham_u->fcs_c)) ? "$" : ham_u->fcs_c,
               u3r_mug(ame),
               u3r_mug(pro));
        ham_u->liv = c3n;

        return u3m_bail(c3__fail);
      }
      else {

#if 0
        u3l_log("test: %s %s",
               cop_u->cos_c,
               (!strcmp(".2", ham_u->fcs_c)) ? "$" : ham_u->fcs_c);
#endif
        u3z(ame);
        return pro;
      }
    }
    return u3_none;
  }
}

/* _cj_hook_in(): execute hook from core, or fail.
*/
static u3_noun
_cj_hook_in(u3_noun     cor,
            const c3_c* tam_c,
            c3_o        jet_o)
{
  u3_weak   loc, col;
  u3_noun   roc, tem, got, pat, nam, huc;

  if ( c3n == u3du(cor) ) {
    u3l_log("_cj_hook_in failure: c3n == u3du(cor)");
    return u3m_bail(c3__fail);
  }

  loc = _cj_spot(cor, NULL);
  if ( u3_none == loc ) {
    u3l_log("_cj_hook_in failure: u3_none == loc");
    return u3m_bail(c3__fail);
  }

  tem = u3i_string(tam_c);
  while ( 1 ) {
    u3x_trel(loc, &pat, &nam, &huc);
    got = u3qdb_git(huc, tem);
    if ( u3_none != got ) {
      c3_l axe_l;
      u3_noun pro, fol;
      u3j_core* cop_u;

      u3z(tem);
      fol = u3k(got);
      axe_l = _cj_axis(fol);
      if ( 0 == axe_l ) {
        u3t_off(glu_o);
        pro = u3n_nock_on(cor, fol);
        u3t_on(glu_o);
      }
      else {
        c3_l jax_l, inx_l;
        u3_noun hap, act;

        u3z(fol);
        act   = _cj_find_warm(loc);
        jax_l = u3h(act);
        hap   = u3h(u3t(act));
        cop_u = &u3D.ray_u[jax_l];

        //  Tricky: the above case would work here too, but would
        //  disable jet_o and create some infinite recursions.
        //
        u3t_off(glu_o);
        if ( (c3n == jet_o) ||
             (u3_none == (inx_l = u3qdb_git(hap, axe_l))) ||
             (u3_none == (pro = _cj_kick_z(cor,
                                           cop_u,
                                           &cop_u->arm_u[inx_l],
                                           axe_l))) ) {
          pro = u3n_nock_on(cor, u3k(u3x_at(axe_l, cor)));
        }
        u3t_on(glu_o);
        u3z(act);
      }
      u3z(loc);
      return pro;
    }
    else if ( c3n == u3h(pat) ) {
      u3_noun dyn = u3t(pat),
              axe = u3h(dyn),
              pel = u3t(dyn);
      // axe already known-valid
      roc = u3k(u3r_at(axe, cor));
      u3z(cor);
      cor = roc;
      col = u3k(pel);
      u3z(loc);
      loc = col;
    }
    else {
      u3_noun sat = u3t(pat);
      if ( c3y == u3h(sat) ) {
        u3l_log("_cj_hook_in failure: c3y == u3h(sat)");
        return u3m_bail(c3__fail);
      }
      else {
        col = u3k(u3t(sat));
        u3z(loc);
        loc = col;
        roc = u3k(u3t(cor));
        u3z(cor);
        cor = roc;
      }
    }
  }
}

/* u3j_soft(): execute soft hook.
*/
u3_noun
u3j_soft(u3_noun cor,
         const c3_c* tam_c)
{
  u3_noun pro;
  u3t_on(glu_o);
  pro = _cj_hook_in(cor, tam_c, c3n);
  u3t_off(glu_o);
  return pro;
}

/* u3j_hook(): execute hook from core, or fail.
*/
u3_noun
u3j_hook(u3_noun     cor,
         const c3_c* tam_c)
{
  u3_noun pro;
  u3t_on(glu_o);
  pro = _cj_hook_in(cor, tam_c, c3y);
  u3t_off(glu_o);
  return pro;
}

/* _cj_prog(): stop tracing glu and find a nock program
 */
static u3p(u3n_prog)
_cj_prog(u3_weak loc, u3_noun fol)
{
  u3p(u3n_prog) pog_p;
  u3t_off(glu_o);
  pog_p = u3n_find((loc == u3_none ? u3_nul : loc), fol);
  u3t_on(glu_o);
  return pog_p;
}

static inline c3_w
_cj_of_hank(u3j_hank *han_u)
{
  u3_post han_p = u3of(u3j_hank, han_u);
  return han_p >> u3a_vits;
}

static inline u3j_hank*
_cj_to_hank(c3_w han_w)
{
  u3_post han_p = han_w << u3a_vits;
  return u3to(u3j_hank, han_p);
}

/* cj_hank_find(): find cached hook information, keyed by arbitrary
 *                 prefix and term cords. RETAIN.
 */
static u3j_hank*
_cj_hank_find(u3_noun pre, u3_noun tam)
{
  u3_noun key = u3nc(u3k(pre), u3k(tam));
  u3_noun got = u3h_git(u3R->jed.han_p, key);

  if ( u3_none != got ) {
    u3z(key);
    return _cj_to_hank(got);
  }
  else {
    u3j_hank* new_u = u3a_walloc(c3_wiseof(u3j_hank));
    u3a_road* rod_u = u3R;

    while ( rod_u->par_p && u3_none == got ) {
      rod_u = u3to(u3a_road, rod_u->par_p);
      got   = u3h_git(rod_u->jed.han_p, key);
    }

    if ( u3_none == got ) {
      new_u->hax = u3_none;
    }
    else {
      u3j_hank* old_u = _cj_to_hank(got);
      if ( u3_none != (new_u->hax = old_u->hax) ) {
        //  it's unusual but safe to "take" here, because
        //  u3a_take will no-op on senior nouns (just as u3k would)
        //
        u3j_site_take(&(new_u->sit_u), &(old_u->sit_u));
      }
    }
    key = u3m_sole_home(key);
    u3h_put(u3R->jed.han_p, key, _cj_of_hank(new_u));
    u3z(key);
    return new_u;
  }
}

/* _cj_hank_fine(): check that cached hook information is valid
 *                  for given core. *inn will point to the hooked
 *                  core on return if valid. RETAIN.
 */
static c3_o
_cj_hank_fine(u3j_hank* han_u, u3_noun cor, u3_noun *inn)
{
  u3_noun hax = han_u->hax;
  if ( u3_none == hax ) {
    return c3n;
  }
  else {
    *inn = u3r_at(hax, cor);
    if ( u3_none == *inn ) {
      return c3n;
    }
    else {
      u3j_site* sit_u = &(han_u->sit_u);
      u3_assert(u3_none != sit_u->loc);
      return _cj_fine(*inn, sit_u->fin_p);
    }
  }
}

/* _cj_hank_lose(): release memory maintained in a hook cache.
*/
static void
_cj_hank_lose(u3j_hank* han_u)
{
  if ( u3_none != han_u->hax ) {
    u3z(han_u->hax);
    u3j_site_lose(&(han_u->sit_u));
  }
}

/* _cj_hank_fill(): slow path, populate han_u.
 */
static u3_noun
_cj_hank_fill(u3j_hank* han_u, u3_noun tam, u3_noun cor)
{
  u3_weak   loc, col;
  u3_noun   got, pat, nam, huc;
  u3_noun   hax = 1;
  u3j_site* sit_u = &(han_u->sit_u);

  if ( c3n == u3du(cor) ) {
    u3l_log("fail in _cj_hank_fill (c3n == u3du(cor))");
    return u3m_bail(c3__fail);
  }

  sit_u->bas = u3_none;
  if ( u3_none == (col = loc = _cj_spot(cor, NULL)) ) {
    u3l_log("fail in _cj_hank_fill (_cj_spot(cor, NULL))");
    return u3m_bail(c3__fail);
  }

  while ( 1 ) {
    u3x_trel(loc, &pat, &nam, &huc);
    got = u3qdb_git(huc, tam);
    if ( u3_none != got ) {
      u3_noun fol = u3k(got);
      sit_u->bat   = u3k(u3h(cor));
      sit_u->loc   = u3k(loc);
      sit_u->fin_p = _cj_cast(cor, loc);
      sit_u->fon_o = c3y;
      if ( 0 == (sit_u->axe = _cj_axis(fol)) ) {
        sit_u->jet_o = c3n;
        sit_u->pog_p = _cj_prog(loc, fol);
      }
      else {
        // loc already known-valid
        han_u->sit_u.pog_p = _cj_prog(loc, u3r_at(sit_u->axe, cor));
        han_u->sit_u.jet_o = _cj_nail(loc, sit_u->axe,
            &(sit_u->lab), &(sit_u->cop_u), &(sit_u->ham_u));
      }
      u3z(fol);
      u3z(col);
      han_u->hax = hax;
      return cor;
    }
    else if ( c3n == u3h(pat) ) {
      u3_noun dyn = u3t(pat),
              axe = u3h(dyn),
              xah;
      // axe already known-valid
      cor = u3r_at(axe, cor);
      loc = u3t(dyn);
      xah = u3qc_peg(axe, hax);
      u3z(hax);
      hax = xah;
    }
    else {
      u3_noun sat = u3t(pat);
      if ( c3y == u3h(sat) ) {
        u3l_log("fail in _cj_hank_fill (c3y == u3h(sat))");
        return u3m_bail(c3__fail);
      }
      else {
        u3_noun xah;
        cor = u3t(cor);
        loc = u3t(sat);
        xah = u3qc_peg(3, hax);
        u3z(hax);
        hax = xah;
      }
    }
  }
}

/* _cj_sink(): kick by nock.
 */
static u3_noun
_cj_sink(u3_noun cor, u3_noun axe)
{
  u3_noun fol = u3x_at(axe, cor);
  u3z(axe);
  return u3n_nock_on(cor, u3k(fol));
}

/* u3j_kick(): new kick.
**
** `axe` is RETAINED by the caller; `cor` is RETAINED iff there
** is no kick, TRANSFERRED if one.
*/
u3_weak
u3j_kick(u3_noun cor, u3_noun axe)
{
  u3t_on(glu_o);
  u3_weak loc = _cj_spot(cor, NULL);
  if ( u3_none == loc ) {
    u3t_off(glu_o);
    return u3_none;
  }
  else {
    u3_weak act = _cj_find_warm(loc);
    u3z(loc);
    if ( u3_none == act ) {
      u3t_off(glu_o);
      return u3_none;
    }
    else {
      c3_l jax_l;
      u3_noun hap, bal, jit, inx;

      u3x_qual(act, &jax_l, &hap, &bal, &jit);

      if ( u3_none == (inx = u3qdb_git(hap, axe)) ) {
        u3t_off(glu_o);
        {
          c3_o pof_o = __(u3C.wag_h & u3o_debug_cpu);
          c3_o trc_o = __(u3C.wag_h & u3o_trace);

          if ( _(pof_o) ) {
            pof_o = u3t_come(bal);
          }
          if ( _(trc_o) ) {
            trc_o = u3t_nock_trace_push(bal);
          }
          u3z(act);
          if ( _(pof_o) || _(trc_o) ) {
            u3_noun pro = _cj_sink(cor, u3k(axe));

            if (_(pof_o)) {
              u3t_flee();
            }
            if ( _(trc_o) ) {
              u3t_nock_trace_pop();
            }
            return pro;
          }
          else {
            return u3_none;
          }
        }
      }
      else {
        u3j_core* cop_u = &u3D.ray_u[jax_l];
        c3_l      inx_l = inx;
        u3j_harm* ham_u = &cop_u->arm_u[inx_l];
        c3_o      pof_o = __(u3C.wag_h & u3o_debug_cpu);
        c3_o      trc_o = __(u3C.wag_h & u3o_trace);
        u3_noun   pro;

        if ( _(pof_o) ) {
          pof_o = u3t_come(bal);
        }
        if ( _(trc_o) ) {
          trc_o = u3t_nock_trace_push(bal);
        }
        u3z(act);
        u3t_off(glu_o);
        pro = _cj_kick_z(cor, cop_u, ham_u, axe);

        if ( u3_none == pro ) {
          if ( _(pof_o) || _(trc_o) ) {
            pro = _cj_sink(cor, u3k(axe));

            if (_(pof_o)) {
              u3t_flee();
            }
            if ( _(trc_o) ) {
              u3t_nock_trace_pop();
            }
          }
          return pro;
        }
        else {
          if ( _(pof_o) ) {
            u3t_flee();
          }
          if ( _(trc_o) ) {
            u3t_nock_trace_pop();
          }
          return pro;
        }
      }
    }
  }
}

/* _cj_fink_take(): copy u3j_fink from junior road.
*/
static u3j_fink*
_cj_fink_take(u3j_fink* jun_u)
{
  c3_w     i_w, len_w = jun_u->len_w;
  u3j_fink* fin_u = u3a_walloc(c3_wiseof(u3j_fink) +
                   (len_w * c3_wiseof(u3j_fist)));

  fin_u->len_w = len_w;
  fin_u->sat   = u3a_take(jun_u->sat);
  for ( i_w = 0; i_w < len_w; ++i_w ) {
    u3j_fist* fis_u = &(fin_u->fis_u[i_w]);
    u3j_fist* sif_u = &(jun_u->fis_u[i_w]);
    fis_u->bat = u3a_take(sif_u->bat);
    fis_u->pax = u3a_take(sif_u->pax);
  }
  return fin_u;
}

/* _cj_fink_free(): lose and free everything in a u3j_fink.
*/
static void
_cj_fink_free(u3p(u3j_fink) fin_p)
{
  c3_w i_w;
  u3j_fink* fin_u = u3to(u3j_fink, fin_p);

  //  a reap frees a parent's fink during the takes of an exit
  //
  u3a_lose_later(fin_u->sat);
  for ( i_w = 0; i_w < fin_u->len_w; ++i_w ) {
    u3j_fist* fis_u = &(fin_u->fis_u[i_w]);
    u3a_lose_later(fis_u->bat);
    u3a_lose_later(fis_u->pax);
  }
  u3a_wfree(fin_u);
}

/* u3j_rite_take(): copy junior rite references. [dst_u] is uninitialized
*/
void
u3j_rite_take(u3j_rite* dst_u, u3j_rite* src_u)
{
  if ( u3_none == src_u->clu ) {
    dst_u->clu   = u3_none;
    dst_u->fin_p = 0;
    dst_u->own_o = c3n;
  }
  else {
    dst_u->clu   = u3a_take(src_u->clu);
    dst_u->own_o = src_u->own_o;
    dst_u->fin_p = ( c3n == src_u->own_o )
                   ? src_u->fin_p
                   : u3of(u3j_fink, _cj_fink_take(u3to(u3j_fink, src_u->fin_p)));
  }
}

/* u3j_site_take(): copy junior site references. [dst_u] is uninitialized
*/
void
u3j_site_take(u3j_site* dst_u, u3j_site* src_u)
{
  dst_u->axe   = u3a_take(src_u->axe);
  dst_u->bat   = u3_none;
  dst_u->bas   = u3_none;
  dst_u->pog_p = 0;

  if ( u3_none == src_u->loc ) {
    dst_u->loc   = u3_none;
    dst_u->lab   = u3_none;
    dst_u->jet_o = c3n;
    dst_u->cop_u = NULL;
    dst_u->ham_u = NULL;
    dst_u->fin_p = 0;
    dst_u->fon_o = c3n;
  }
  else {
    dst_u->loc   = u3a_take(src_u->loc);
    dst_u->lab   = u3a_take(src_u->lab);
    dst_u->jet_o = src_u->jet_o;
    dst_u->cop_u = src_u->cop_u;
    dst_u->ham_u = src_u->ham_u;

    if ( c3y == src_u->fon_o ) {
      dst_u->fin_p = u3of(u3j_fink, _cj_fink_take(u3to(u3j_fink, src_u->fin_p)));
      dst_u->fon_o = c3y;
    }
    else {
      dst_u->fin_p = src_u->fin_p;
      dst_u->fon_o = c3n;
    }
  }
}

/* u3j_site_merge(): copy site references from src_u to dst_u,
**                  losing old references
*/
void
u3j_site_merge(u3j_site* dst_u, u3j_site* src_u)
{
  u3n_arm_change(dst_u);
  u3z(dst_u->axe);
  dst_u->axe = src_u->axe;

  if ( u3_none != src_u->loc ) {
    u3z(dst_u->loc);  //  XX these may be u3_none
    u3z(dst_u->lab);
    dst_u->loc   = src_u->loc;
    dst_u->lab   = src_u->lab;
    dst_u->cop_u = src_u->cop_u;
    dst_u->ham_u = src_u->ham_u;
    dst_u->jet_o = src_u->jet_o;

    if ( dst_u->fin_p != src_u->fin_p ) {
      if ( c3y == dst_u->fon_o )  {
        _cj_fink_free(dst_u->fin_p);
      }

      dst_u->fin_p = src_u->fin_p;
      dst_u->fon_o = src_u->fon_o;
    }
  }
}

/* u3j_rite_reap(): merge junior rite [src_u] into [dst_u], reading
**                  junior memory, writing only what changed.
*/
void
u3j_rite_reap(u3j_rite* dst_u, u3j_rite* src_u)
{
  u3n_arm_change(dst_u);
  if ( u3_none == src_u->clu ) {
    return;
  }

  if ( dst_u->clu != src_u->clu ) {
    u3_noun clu = u3a_take(src_u->clu);

    if ( u3_none != dst_u->clu ) {
      u3a_lose_later(dst_u->clu);
    }

    dst_u->clu = clu;
  }

  if ( dst_u->fin_p != src_u->fin_p ) {
    u3p(u3j_fink) fin_p = ( c3y == src_u->own_o )
      ? u3of(u3j_fink, _cj_fink_take(u3to(u3j_fink, src_u->fin_p)))
      : src_u->fin_p;

    if ( c3y == dst_u->own_o ) {
      _cj_fink_free(dst_u->fin_p);
    }

    dst_u->fin_p = fin_p;
    dst_u->own_o = src_u->own_o;
  }
}

/* u3j_site_reap(): merge junior site [src_u] into [dst_u], reading
**                  junior memory, writing only what changed.
*/
void
u3j_site_reap(u3j_site* dst_u, u3j_site* src_u)
{
  u3n_arm_change(dst_u);
  if ( dst_u->axe != src_u->axe ) {
    u3_noun axe = u3a_take(src_u->axe);
    u3a_lose_later(dst_u->axe);
    dst_u->axe = axe;
  }

  if ( u3_none == src_u->loc ) {
    return;
  }

  if ( dst_u->loc != src_u->loc ) {
    u3_noun loc = u3a_take(src_u->loc);

    if ( u3_none != dst_u->loc ) {
      u3a_lose_later(dst_u->loc);
    }

    dst_u->loc = loc;
  }

  if ( dst_u->lab != src_u->lab ) {
    u3_noun lab = u3a_take(src_u->lab);

    if ( u3_none != dst_u->lab ) {
      u3a_lose_later(dst_u->lab);
    }

    dst_u->lab = lab;
  }

  if ( dst_u->cop_u != src_u->cop_u ) dst_u->cop_u = src_u->cop_u;
  if ( dst_u->ham_u != src_u->ham_u ) dst_u->ham_u = src_u->ham_u;
  if ( dst_u->jet_o != src_u->jet_o ) dst_u->jet_o = src_u->jet_o;

  if ( dst_u->fin_p != src_u->fin_p ) {
    u3p(u3j_fink) fin_p = ( c3y == src_u->fon_o )
      ? u3of(u3j_fink, _cj_fink_take(u3to(u3j_fink, src_u->fin_p)))
      : src_u->fin_p;

    if ( c3y == dst_u->fon_o ) {
      _cj_fink_free(dst_u->fin_p);
    }

    dst_u->fin_p = fin_p;
    dst_u->fon_o = src_u->fon_o;
  }
}

/* u3j_site_ream(): refresh u3j_site after restoring from checkpoint
*/
void
u3j_site_ream(u3j_site* sit_u)
{
  u3n_arm_change(sit_u);
  if ( u3_none != sit_u->loc ) {
    u3z(sit_u->lab);
    sit_u->jet_o = _cj_nail(sit_u->loc, sit_u->axe,
        &(sit_u->lab), &(sit_u->cop_u), &(sit_u->ham_u));
  }
}

/* _cj_site_lock(): ensure site has a valid program pointer
 */
static void
_cj_site_lock(u3_noun loc, u3_noun cor, u3j_site* sit_u)
{
  if ( (u3_none != sit_u->bat) &&
       (c3y == _cj_bat_sing(&(sit_u->bat), cor)) ) {
    return;
  }
  {
    u3p(u3n_prog) pog_p = _cj_prog(loc, u3x_at(sit_u->axe, cor));
    u3_noun       bat   = u3k(u3h(cor));
    u3_weak       old   = sit_u->bat;

    //  the program and battery change together: an interrupt between
    //  them would run the new program on the old battery's cores
    //
    u3m_hold();
    u3n_arm_change(sit_u);
    sit_u->pog_p = pog_p;
    sit_u->bat   = bat;
    u3m_hold_done();

    if ( u3_none != old ) {
      u3z(old);
    }
  }
}

/* _cj_burn(): stop tracing glu and call a nock program
 */
static u3_noun
_cj_burn(u3p(u3n_prog) pog_p, u3_noun cor)
{
  u3_noun pro;
  u3t_off(glu_o);
  pro = u3n_burn(pog_p, cor);
  u3t_on(glu_o);
  return pro;
}

/* _cj_site_kick_hot(): execute site's kick on located core
**                      (no validity checks).
*/
static u3_weak
_cj_site_kick_hot(u3_noun loc, u3_noun cor, u3j_site* sit_u, c3_o lok_o)
{
  u3_weak pro = u3_none;
  c3_o jet_o  = sit_u->jet_o;
  c3_o pof_o  =  __(u3C.wag_h & u3o_debug_cpu);
  c3_o trc_o  =  __(u3C.wag_h & u3o_trace);

  if ( c3n == pof_o && c3n == trc_o ) {
    if ( c3y == jet_o ) {
      u3t_off(glu_o);
      pro = _cj_kick_z(cor, sit_u->cop_u, sit_u->ham_u, sit_u->axe);
      u3t_on(glu_o);
    }
    if ( u3_none == pro ) {
      if ( c3y == lok_o ) {
        _cj_site_lock(loc, cor, sit_u);
      }
    }
  }
  else {
    if ( _(pof_o) ) {
      pof_o = u3t_come(sit_u->lab);
    }
    if ( _(trc_o) ) {
      trc_o = u3t_nock_trace_push(sit_u->lab);
    }

    if ( c3y == jet_o ) {
      u3t_off(glu_o);
      pro = _cj_kick_z(cor, sit_u->cop_u, sit_u->ham_u, sit_u->axe);
      u3t_on(glu_o);
    }
    if ( u3_none == pro ) {
      if ( c3y == lok_o ) {
        _cj_site_lock(loc, cor, sit_u);
      }
      pro = _cj_burn(sit_u->pog_p, cor);
    }

    if ( c3y == pof_o ) {
      u3t_flee();
    }
    if ( c3y == trc_o ) {
      u3t_nock_trace_pop();
    }
  }

  return pro;
}

/* A locked program applies to this exact battery. When both registries
** lack the battery, its sample and context cannot select a jet.
*/
static c3_o
_cj_site_absent(u3_noun cor, const u3j_site* sit_u)
{
  u3_noun bat = sit_u->bat, bas = sit_u->bas;
  if ( sit_u->loc != u3_none || bas == u3_none || !sit_u->pog_p ||
       !u3R->par_p || (u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ||
       c3n == u3du(cor) || u3h(cor) != bat || c3n == u3du(bat) ) {
    return c3n;
  }

  u3a_child_road* kid_u = (u3a_child_road*)u3R;
  size_t i = ((bat >> 3) ^ (bat >> 11)) % c3_array_len(kid_u->absent);
  u3a_jet_absence* ent_u = &kid_u->absent[i];
  c3_d gen_d = _cj_reg_check(kid_u);
  if ( ent_u->battery == bat && ent_u->bash == bas ) return c3y;

  // Borrow indirect handles only from ancestor roads.
  if ( c3n == u3a_is_ancestor(u3R, bat) || c3n == u3a_is_ancestor(u3R, bas) ||
       c3n == u3j_site_unregistered(sit_u) ||
       gen_d != atomic_load_explicit(&_cj_registry_d, memory_order_relaxed) ) {
    return c3n;
  }
  u3m_hold();
  *ent_u = (u3a_jet_absence){bat, bas};
  u3m_hold_done();
  return c3y;
}

/* A polymorphic kick can revisit a native worker. Keep the resolution
** on the calling road while its battery and parent live on an ancestor.
** See https://bibliography.selflanguage.org/pics.html
*/
static u3a_jet_worker*
_cj_worker_slot(const u3j_site* sit_u, u3_noun cor, c3_d* gen_d)
{
  if ( !u3R->par_p || sit_u->axe != 2 || sit_u->bas == u3_none ||
       sit_u->loc == u3_none || sit_u->jet_o != c3y || !sit_u->ham_u->worker ||
       c3n == u3du(cor) || c3n == u3du(u3t(cor)) ) return NULL;

  u3_noun bat = u3h(cor), par = u3t(u3t(cor));
  if ( c3n == u3du(bat) || c3n == u3du(par) ||
       c3n == u3a_is_ancestor(u3R, bat) || c3n == u3a_is_ancestor(u3R, par) ) return NULL;

  u3a_child_road* kid_u = (u3a_child_road*)u3R;
  size_t i = ((bat >> 3) ^ (bat >> 11) ^ (par >> 5)) % c3_array_len(kid_u->workers);
  *gen_d = _cj_reg_check(kid_u);
  return &kid_u->workers[i];
}

static void
_cj_worker_save(u3a_jet_worker* ent_u, c3_d gen_d, u3_noun cor, u3_noun loc,
                u3_noun lab, u3j_core* cop_u, u3j_harm* ham_u)
{
  if ( c3n == u3a_is_ancestor(u3R, loc) || c3n == u3a_is_ancestor(u3R, lab) ) return;
  u3_noun bat = u3h(cor);
  u3_weak bar = _cj_find_cold(bat);
  if ( bar == u3_none ) return;

  // With no static registrations and just axis 7, editing the sample
  // preserves the choice made by the ordinary registry search.
  u3_noun reg = u3t(bar), paths = u3t(reg);
  if ( u3_nul == u3h(reg) && c3y == u3du(paths) &&
       u3_nul == u3t(paths) && 7 == u3h(u3h(paths)) ) {
    u3m_hold();
    if ( gen_d == atomic_load_explicit(&_cj_registry_d, memory_order_relaxed) ) {
      *ent_u = (u3a_jet_worker){bat, u3t(u3t(cor)), loc, lab,
                                cop_u->jax_l, ham_u - cop_u->arm_u};
    }
    u3m_hold_done();
  }
  u3z(bar);
}

/* _cj_site_kick(): execute site's kick on core.
 */
static u3_weak
_cj_site_kick(u3_noun cor, u3j_site* sit_u)
{
  u3n_arm_watch(sit_u);
  if ( c3y == _cj_site_absent(cor, sit_u) ) return u3_none;
  u3_weak loc, pro;

  loc = pro = u3_none;

  if ( u3_none != sit_u->loc ) {
    if ( c3y == _cj_fine(cor, sit_u->fin_p) ) {
      // The interpreter can enter the locked program on this battery.
      if ( c3n == sit_u->jet_o && c3y == u3du(cor) && sit_u->bat == u3h(cor) &&
           !(u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ) return u3_none;
      return _cj_site_kick_hot(sit_u->loc, cor, sit_u, c3y);
    }
  }

  // Resolve the location and bind the site on a miss.
  {
    if ( u3_none == sit_u->bas ) {
      u3n_arm_change(sit_u);
    }
    c3_d gen_d;
    u3a_jet_worker* ent_u = _cj_worker_slot(sit_u, cor, &gen_d);
    c3_t hit = ent_u && ent_u->bat == u3h(cor) && ent_u->par == u3t(u3t(cor));
    loc = hit ? u3k(ent_u->loc) : _cj_spot(cor, &(sit_u->bas));
    if ( u3_none != loc ) {
      u3p(u3j_fink) fon_p = 0;
      u3_weak  lod   = u3_none;
      u3_weak  lob   = u3_none;

      if ( u3_none != sit_u->loc ) {
        lod = sit_u->loc;
        lob = sit_u->lab;
        if ( c3y == sit_u->fon_o ) {
          fon_p = sit_u->fin_p;
        }
      }

      //  compute the site's new state, then write it with signals held:
      //  an interrupt between writes would leave the new location with
      //  the old (or no) label, finder and jet, which the exit takes
      //
      {
        u3p(u3j_fink) fin_p = _cj_cast(cor, loc);
        u3_noun       lab   = u3_none;
        u3j_core*     cop_u = sit_u->cop_u;
        u3j_harm*     ham_u = sit_u->ham_u;
        c3_o          jet_o;
        if ( hit ) {
          lab = u3k(ent_u->lab);
          cop_u = &u3D.ray_u[ent_u->core_l];
          ham_u = &cop_u->arm_u[ent_u->arm_l];
          jet_o = c3y;
        }
        else {
          jet_o = _cj_nail(loc, sit_u->axe, &lab, &cop_u, &ham_u);
          if ( ent_u && jet_o == c3y && ham_u->worker && ham_u != sit_u->ham_u ) {
            _cj_worker_save(ent_u, gen_d, cor, loc, lab, cop_u, ham_u);
          }
        }

        u3m_hold();
        u3n_arm_change(sit_u);
        sit_u->loc   = loc;
        sit_u->fin_p = fin_p;
        sit_u->fon_o = c3y;
        sit_u->jet_o = jet_o;
        sit_u->lab   = lab;
        sit_u->cop_u = cop_u;
        sit_u->ham_u = ham_u;
        u3m_hold_done();
      }
      pro = _cj_site_kick_hot(loc, cor, sit_u, c3y);

      if ( u3_none != lod ) {
        u3z(lod);
        u3z(lob);
        if ( 0 != fon_p ) {
          _cj_fink_free(fon_p);
        }
      }
    }
  }

  if ( u3_none == pro ) {
    _cj_site_lock(loc, cor, sit_u);
  }

  return pro;
}

// Check all roads for the battery, independently of the current sample.
// This decision lasts only while executing a body with no registrations.
static c3_o
_cj_battery_absent(u3_noun bat, u3_weak bash)
{
  if ( bash == u3_none || (u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ) return c3n;
  if ( !(u3C.wag_h & u3o_hashless) &&
       u3_none != u3h_git(u3H->rod_u.jed.hot_p, bash) ) return c3n;
  u3_weak reg = _cj_find_cold(bat);
  if ( reg == u3_none ) return c3y;
  u3z(reg);
  return c3n;
}

c3_o
u3j_site_unregistered(const u3j_site* site)
{
  return site->loc == u3_none ? _cj_battery_absent(site->bat, site->bas) : c3n;
}

// Only inspect known battery hashes. Probing an unused alternative may
// neither register its parent nor run its formula.
c3_t
u3j_battery_unregistered(u3_noun bat)
{
  u3_weak bash = 0;
  if ( !(u3C.wag_h & u3o_hashless) ) {
    u3a_road* road = u3R;
    while ( (bash = u3h_git(road->jed.bas_p, bat)) == u3_none ) {
      if ( !road->par_p ) return 0;
      road = u3to(u3_road, road->par_p);
    }
  }
  return c3y == _cj_battery_absent(bat, bash);
}

// A polymorphic site can retain a native registration for a different
// battery. No sample can satisfy its first battery comparison.
c3_o
u3j_site_disjoint(const u3j_site* site)
{
  if ( site->loc == u3_none || !site->fin_p || site->bat == u3_none ) return c3n;
  const u3j_fink* fin = u3to(u3j_fink, site->fin_p);
  if ( !fin->len_w || c3y == u3r_sing(fin->fis_u[0].bat, site->bat) ) return c3n;
  if ( c3n == _cj_battery_absent(site->bat, site->bas) ) return c3n;
  if ( !(u3C.wag_h & u3o_hashless) ) {
    // A polymorphic site's saved bash may belong to its earlier battery.
    u3_noun bash = _cj_bash(site->bat);
    c3_o clear = __(u3_none == u3h_git(u3H->rod_u.jed.hot_p, bash));
    u3z(bash);
    return clear;
  }
  return c3y;
}

u3_weak
u3j_site_cue_return(u3_noun cor, u3j_site* site, u3_cue_plan** plan)
{
  if ( site->loc == u3_none || site->axe != 2 || site->jet_o != c3y ||
       site->ham_u->fun_f != u3we_cue || site->ham_u->liv != c3y ||
       site->ham_u->ice != c3y || (u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ||
       c3n == _cj_fine(cor, site->fin_p) ) return u3_none;

  u3_weak a = u3r_at(u3x_sam, cor);
  if ( a == u3_none || c3n == u3ud(a) || c3n == u3a_is_ancestor(u3R, a) )
    return u3_none;
  u3n_arm_watch(site);
  u3n_arm_effect();
  *plan = u3s_cue_plan_read(a);
  if ( !*plan ) return u3_none;
  u3z(cor);
  return a;
}

static const u3j_worker*
_cj_site_worker(const u3j_site* site)
{
  if ( site->loc == u3_none || site->axe != 2 || site->jet_o != c3y ||
       (u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) ) return NULL;
  const u3j_harm* arm = site->ham_u;
  const u3j_worker* worker = arm->worker;
  return (arm->liv == c3y && arm->ice == c3y && worker && worker->wrap == arm->fun_f)
       ? worker : NULL;
}

/* The registered parent at axis 7 and the battery survive editing axis 6.
** The worker receives the fields that the core wrapper would read.
** See https://doi.org/10.1017/S0956796809007175 for worker/wrapper unboxing.
*/
u3_weak
u3j_site_args(u3j_site* site, u3_noun gate, u3_noun a, u3_weak b)
{
  const u3j_worker* worker = _cj_site_worker(site);
  if ( !worker || c3n == u3du(gate) || c3n == u3du(u3t(gate)) ) return u3_none;
  if ( b != u3_none &&
       (worker->args == u3j_args_context || worker->args == u3j_args_sample) )
    return u3_none;
  u3j_fink* check = u3to(u3j_fink, site->fin_p);
  if ( !check->len_w || check->fis_u[0].pax != 7 ||
       c3n == _cj_fine(gate, site->fin_p) ) return u3_none;
  if ( worker->args == u3j_args_context ) {
    b = a;
    a = u3r_at(u3x_sam, u3t(u3t(gate)));
    if ( a == u3_none ) return u3_none;
  }
  else if ( worker->args != u3j_args_sample ) {
    if ( b == u3_none && c3n == u3r_cell(a, &a, &b) ) return u3_none;
    if ( worker->args == u3j_args_atoms && (c3n == u3ud(a) || c3n == u3ud(b)) )
      return u3_none;
  }

  u3n_arm_watch(site);
  u3n_arm_effect();
  u3t_off(noc_o);
  u3_noun result = worker->call(a, b);
  u3t_on(noc_o);
  return result;
}

static c3_t
_cj_shared_ancestor(const u3j_fink* fin, c3_w i, u3_noun context)
{
  for ( ; i < fin->len_w; ++i ) {
    const u3j_fist* step = &fin->fis_u[i];
    if ( c3n == u3du(context) || step->bat != u3h(context) ) return 0;
    context = _cj_step(step->pax, context);
    if ( context == u3_none ) return 0;
  }
  return context == fin->sat;
}

// Match [battery sample context] before it has any cells. A parent at
// axis 7 makes the sample irrelevant to this registration. Only identical
// batteries and a shared static ancestor qualify.
static c3_t
_cj_gate_parts(u3p(u3j_fink) ref, u3_noun battery, u3_weak parent, u3_noun context)
{
  const u3j_fink* fin = u3to(u3j_fink, ref);
  if ( !fin->len_w || fin->fis_u[0].pax != 7 || fin->fis_u[0].bat != battery ) return 0;
  c3_w i = 1;
  if ( parent != u3_none ) {
    if ( fin->len_w < 2 || fin->fis_u[1].pax != 7 || fin->fis_u[1].bat != parent )
      return 0;
    ++i;
  }
  return _cj_shared_ancestor(fin, i, context);
}

const u3j_harm*
u3j_site_gate_driver(const u3j_site* site, u3_noun gate)
{
  if ( site->loc == u3_none || site->jet_o != c3y || !site->fin_p ||
       !site->ham_u || site->ham_u->liv != c3y || site->ham_u->ice != c3y ||
       !_cj_gate_parts(site->fin_p, u3h(gate), u3_none, u3t(u3t(gate))) ) return NULL;
  return site->ham_u;
}

static c3_t
_cj_prefix_fine(const u3j_prefix_call* call, u3_weak parent, u3_noun context)
{
  const u3n_prog* prefix = call->prefix;
  const u3_noun* heads = prefix->lit_u.non;
  if ( prefix->reg_u.len_w ) {
    const u3j_rite* rite = prefix->reg_u.rit_u;
    if ( rite->clu != heads[2] || !_cj_gate_parts(rite->fin_p, heads[1], parent, context) )
      return 0;
  }
  return _cj_gate_parts(call->site->fin_p, heads[1], parent, context);
}

// An axis-7 registration accepts the same gate after replacing its sample.
c3_t
u3j_site_soft_prefix(u3_noun context, const u3j_prefix_call* gate)
{
  const u3j_site* site = gate->site;
  const u3n_prog* pre = gate->prefix;
  if ( site->jet_o != c3n || site->loc == u3_none || !site->fin_p ||
       (pre->reg_u.len_w && !pre->reg_u.rit_u->fin_p) ||
       !_cj_prefix_fine(gate, u3_none, context) ) return 0;
  if ( pre->reg_u.len_w ) u3n_arm_watch(pre->reg_u.rit_u);
  u3n_arm_watch(site);
  return 1;
}

/* Verify a literal constructor and its active, sample-independent driver. */
u3_weak
u3j_site_driver(u3_noun context, const u3j_site* make, const u3n_prog* pre,
                const u3j_site* call, u3_funk worker)
{
  if ( make->loc == u3_none || make->jet_o != c3n || make->bat != u3h(context) ||
       !make->fin_p || call->loc == u3_none || call->jet_o != c3y || !call->fin_p ||
       !call->ham_u || call->ham_u->liv != c3y || call->ham_u->ice != c3y ||
       call->ham_u->fun_f != worker || (pre->reg_u.len_w && !pre->reg_u.rit_u->fin_p) ||
       !_cj_shared_ancestor(u3to(u3j_fink, make->fin_p), 0, context) ) return u3_none;
  u3j_prefix_call gate = { .prefix = pre, .site = call };
  return _cj_prefix_fine(&gate, u3_none, context) ? pre->lit_u.non[1] : u3_none;
}

u3_weak
u3j_site_sample(u3_noun context, const u3j_prefix_call* gate,
                const u3j_prefix_call* door, u3_weak b)
{
  const u3j_worker* worker = _cj_site_worker(gate->site);
  if ( !worker ) return u3_none;
  u3_weak parent = u3_none;
  if ( door ) {
    if ( !_cj_prefix_fine(door, u3_none, context) ) return u3_none;
    parent = door->prefix->lit_u.non[1];
  }
  if ( !_cj_prefix_fine(gate, parent, context) ) return u3_none;

  u3_noun a = gate->sample;
  if ( b != u3_none &&
       (worker->args == u3j_args_context || worker->args == u3j_args_sample) ) return u3_none;
  if ( worker->args == u3j_args_context ) {
    b = a;
    a = door ? door->sample : u3r_at(u3x_sam, context);
    if ( a == u3_none ) return u3_none;
  }
  else if ( worker->args != u3j_args_sample ) {
    if ( b == u3_none && c3n == u3r_cell(a, &a, &b) ) return u3_none;
    if ( worker->args == u3j_args_atoms && (c3n == u3ud(a) || c3n == u3ud(b)) )
      return u3_none;
  }
  if ( b != u3_none ) u3k(b);
  if ( door ) {
    if ( door->prefix->reg_u.len_w ) u3n_arm_watch(door->prefix->reg_u.rit_u);
    u3n_arm_watch(door->site);
  }
  if ( gate->prefix->reg_u.len_w ) u3n_arm_watch(gate->prefix->reg_u.rit_u);
  u3n_arm_watch(gate->site);
  u3n_arm_effect();
  u3t_off(noc_o);
  u3_noun product = worker->call(u3k(a), b);
  u3t_on(noc_o);
  u3z(a);
  if ( b != u3_none ) u3z(b);
  return product;
}

#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
#include "jets/d/tree_find.h"
#include "jets_object.inc"
#endif

/* u3j_site_kick(): kick a core with a u3j_site cache.
 */
u3_weak
u3j_site_kick(u3_noun cor, u3j_site* sit_u)
{
  u3_weak pro;
  u3t_on(glu_o);
  pro = _cj_site_kick(cor, sit_u);
  u3t_off(glu_o);
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
  // The locked battery already carries its lookup mug. The reader verifies
  // the entire battery and its lexical dependencies before executing it.
  if ( pro == u3_none && sit_u->axe == 2 && sit_u->bat != u3_none &&
       c3y == u3du(sit_u->bat) &&
       ((u3a_noun*)u3a_to_ptr(sit_u->bat))->mug_w == _cj_object_mug ) {
    pro = _cj_object_read(cor);
    if ( pro != u3_none ) u3z(cor);
  }
#endif
  return pro;
}

/* u3j_cook(): Execute hook from core, call site cached by arbitrary c string
*/
u3_noun
u3j_cook(const c3_c* key_c,
         u3_noun     cor,
         const c3_c* tam_c)
{
  u3_noun pro, key, tam, inn;
  u3j_hank* han_u;

  u3t_on(glu_o);
  key = u3i_string(key_c);
  tam = u3i_string(tam_c);
  han_u = _cj_hank_find(key, tam);
  if ( c3n == _cj_hank_fine(han_u, cor, &inn) ) {
    _cj_hank_lose(han_u);
    inn = _cj_hank_fill(han_u, tam, cor);
  }
  pro = _cj_site_kick(u3k(inn), &(han_u->sit_u));
  if ( u3_none == pro ) {
    pro = _cj_burn(han_u->sit_u.pog_p, inn);
  }
  u3z(cor);

  u3z(key);
  u3z(tam);
  u3t_off(glu_o);
  return pro;
}

typedef struct {
  u3_noun bat, root;
  c3_w depth;
  struct { u3_noun bat, axe; } step[4];
  c3_l core_l, arm_l;
  u3p(u3n_prog) pog_p;
} _cj_gate;

typedef struct { _cj_gate gate[64]; } _cj_gates;

/* Specialize the registry search along a single chain of parent axes.
** Each step checks the battery. The final core is compared in full.
** All retained noun handles belong to ancestors of the calling road.
** See https://bibliography.selflanguage.org/pics.html for guarded dispatch.
*/
static u3_weak
_cj_gate_path(_cj_gate* gate, u3_noun cor, c3_w depth)
{
  if ( c3n == u3du(cor) ) return u3_none;
  if ( depth && c3y == u3a_is_ancestor(u3R, cor) ) {
    gate->root = cor;
    gate->depth = depth;
    return _cj_parent(cor);
  }
  u3_noun bat = u3h(cor);
  if ( depth == c3_array_len(gate->step) || c3n == u3a_is_ancestor(u3R, bat) )
    return u3_none;
  u3_weak bar = _cj_find_cold(bat);
  if ( bar == u3_none ) {
    if ( !depth ) {
      u3_noun bas = _cj_bash(bat);
      if ( (u3C.wag_h & u3o_hashless) || u3_none == u3h_git(u3H->rod_u.jed.hot_p, bas) )
        gate->root = u3_none;  // no payload can select a jet
      u3z(bas);
    }
    return u3_none;
  }

  u3_noun reg = u3t(bar), paths = u3t(reg);
  u3_weak loc = u3_none;
  if ( !depth && c3y == u3a_is_ancestor(u3R, cor) ) {
    gate->root = cor;
    loc = _cj_reg_find(reg, cor);
  }
  else if ( u3h(reg) == 0 && c3y == u3du(paths) && u3t(paths) == 0 ) {
    u3_noun rule = u3h(paths), axe = u3h(rule);
    if ( c3y == u3a_is_cat(axe) && axe > 1 ) {
      u3_weak par = u3r_at(axe, cor);
      if ( par != u3_none ) {
        gate->step[depth].bat = bat;
        gate->step[depth].axe = axe;
        u3_weak pel = _cj_gate_path(gate, par, depth + 1);
        if ( pel != u3_none ) {
          loc = u3qdb_git(u3t(rule), pel);
          if ( loc != u3_none ) u3k(loc);
          u3z(pel);
        }
      }
    }
  }
  u3z(bar);
  return loc;
}

static c3_t
_cj_gate_matches(const _cj_gate* gate, u3_noun cor)
{
  if ( gate->root == u3_none ) return 1;
  for ( c3_w i = 0; i < gate->depth; i++ ) {
    if ( cor == u3_none || c3n == u3du(cor) || u3h(cor) != gate->step[i].bat )
      return 0;
    cor = u3r_at(gate->step[i].axe, cor);
  }
  return cor == gate->root;
}

static size_t
_cj_gate_index(const _cj_gates* slots, u3_noun bat)
{
  return ((bat >> 3) ^ (bat >> 11)) % c3_array_len(slots->gate);
}

// Look up a kick before its sample is edited. An unregistered battery
// accepts every sample. A native gate's first parent must be its context.
const u3n_prog*
u3j_gate_cached(u3_noun cor, const u3j_harm** driver)
{
  u3a_child_road* kid = (u3a_child_road*)u3R;
  _cj_reg_check(kid);
  *driver = NULL;
  if ( !kid->gates_valid || !kid->gates_p ) return NULL;
  const _cj_gates* slots = u3to(_cj_gates, kid->gates_p);
  u3_noun bat = u3h(cor);
  const _cj_gate* gate = &slots->gate[_cj_gate_index(slots, bat)];
  if ( gate->bat != bat ) return NULL;
  if ( gate->root == u3_none && gate->pog_p ) return u3to(u3n_prog, gate->pog_p);
  if ( gate->core_l && gate->depth && gate->step[0].axe == 7 &&
       _cj_gate_matches(gate, cor) ) {
    const u3j_harm* arm = &u3D.ray_u[gate->core_l].arm_u[gate->arm_l];
    if ( arm->liv == c3y && arm->ice == c3y ) *driver = arm;
  }
  return NULL;
}

static u3_weak
_cj_gate_try(u3_noun cor)
{
  if ( c3n == u3du(cor) || c3n == u3du(u3h(cor)) ||
       c3n == u3a_is_ancestor(u3R, u3h(cor)) ) return u3_none;

  u3a_child_road* kid = (u3a_child_road*)u3R;
  c3_d gen = _cj_reg_check(kid);
  _cj_gates* slots = kid->gates_p ? u3to(_cj_gates, kid->gates_p) : NULL;
  u3_noun bat = u3h(cor);
  size_t index = _cj_gate_index(slots, bat);
  _cj_gate* gate = kid->gates_valid ? &slots->gate[index] : NULL;
  if ( !gate || gate->bat != bat || !_cj_gate_matches(gate, cor) ) {
    _cj_gate next = {.bat = bat};
    u3_weak loc = _cj_gate_path(&next, cor, 0);
    if ( loc != u3_none ) {
      u3_weak act = _cj_find_warm(loc);
      u3z(loc);
      if ( act != u3_none ) {
        u3_noun jax, hap, bal, jit;
        u3x_qual(act, &jax, &hap, &bal, &jit);
        u3_weak arm = u3qdb_git(hap, 2);
        if ( arm != u3_none ) {
          next.core_l = jax;
          next.arm_l = arm;
        }
        u3z(act);
      }
    }
    else if ( next.root != u3_none ) return u3_none;
    if ( !next.core_l ) next.pog_p = u3n_find(0, bat);
    if ( !slots ) {
      if ( u3a_open(u3R) < 2 * c3_wiseof(_cj_gates) ) return u3_none;
      slots = u3a_walloc(c3_wiseof(_cj_gates));
      kid->gates_p = u3of(_cj_gates, slots);
    }
    gate = &slots->gate[index];
    u3m_hold();
    if ( gen != atomic_load_explicit(&_cj_registry_d, memory_order_relaxed) ) {
      u3m_hold_done();
      return u3_none;
    }
    if ( !kid->gates_valid ) {
      memset(slots, 0, sizeof(*slots));
      kid->gates_valid = 1;
    }
    *gate = next;
    u3m_hold_done();
  }
  if ( gate->pog_p ) return u3n_burn(gate->pog_p, cor);
  u3j_core* cop_u = &u3D.ray_u[gate->core_l];
  u3_weak pro = _cj_kick_z(cor, cop_u, &cop_u->arm_u[gate->arm_l], 2);
  return pro == u3_none ? _cj_sink(cor, 2) : pro;
}

/* u3j_kink(): kick either by jet or by nock.
*/
u3_noun
u3j_kink(u3_noun cor, u3_noun axe)
{
  if ( axe == 2 && u3R->par_p &&
       !(u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) ) {
    u3_weak gate = _cj_gate_try(cor);
    if ( gate != u3_none ) return gate;
  }
  u3_weak pro = u3j_kick(cor, axe);

  if ( u3_none != pro ) {
    return pro;
  }
  else {
    return _cj_sink(cor, axe);
  }
}

enum { gate_full, gate_slot, gate_literal, gate_program, gate_borrow_program,
       gate_native, gate_context, gate_fixed_head, gate_fixed_tail };

static c3_t
_cj_is_constructor(c3_y mode)
{
  return mode == gate_context || mode == gate_fixed_head || mode == gate_fixed_tail;
}

typedef struct {
  c3_w nodes;
  c3_t may_unify;
} _cj_sample_check;

/* Axis 6 is the root of the sample in [battery [sample context]]. */
static c3_w
_cj_sample_axis(u3_noun axis)
{
  if ( axis < 6 || c3n == u3a_is_cat(axis) ) return 0;
  c3_w depth = u3x_dep(axis) - 2;
  c3_w root = (c3_w)1 << depth;
  return (axis >> depth) == 6 ? root | (axis & (root - 1)) : 0;
}

// A source position with a literal clue contributes only to a failure trace.
static u3_noun
_cj_unspot(u3_noun fol, c3_w* budget)
{
  u3_noun op, arg, hint, next, tag, clue;
  while ( *budget && c3y == u3r_cell(fol, &op, &arg) && op == 11 &&
          c3y == u3r_cell(arg, &hint, &next) &&
          c3y == u3r_cell(hint, &tag, &clue) && tag == c3__spot &&
          c3y == u3du(clue) && u3h(clue) == 1 ) {
    --*budget;
    fol = next;
  }
  return fol;
}

static inline c3_t
_cj_gain_fits(u3_noun a, c3_w count)
{
  return c3y == u3a_is_cat(a) ||
         ((u3a_noun*)u3a_to_ptr(a))->use_w < u3a_direct_max - count;
}

// The battery and lexical context are shared by every call at this site.
static u3_weak
_cj_fixed(u3_noun fol, u3_noun gate)
{
  u3_noun op, arg;
  if ( c3n == u3r_cell(fol, &op, &arg) ) return u3_none;
  if ( op == 1 ) return arg;
  if ( op != 0 || c3n == u3a_is_cat(arg) || arg < 2 || arg == 3 ||
       _cj_sample_axis(arg) ) return u3_none;
  return u3r_at(arg, gate);
}

// Record the path from the root to the one sample field. Its fixed siblings
// run in reverse order so a slam can construct the product from the field up.
// https://doi.org/10.1017/S0956796897002864
static c3_t
_cj_context_prep(u3j_site* site, u3_noun fol)
{
  u3_noun siblings[16], left, right, gate = site->bat;
  c3_w depth = 0, path = 1, budget = 32;
  fol = _cj_unspot(fol, &budget);
  while ( c3y == u3r_cell(fol, &left, &right) && c3y == u3du(left) ) {
    if ( depth == 16 ) return 0;
    left = _cj_unspot(left, &budget);
    right = _cj_unspot(right, &budget);
    u3_weak fixed = _cj_fixed(left, gate);
    if ( fixed != u3_none ) {
      siblings[depth++] = fixed;
      path = 2 * path + 1;
      fol = right;
    }
    else if ( u3_none != (fixed = _cj_fixed(right, gate)) ) {
      siblings[depth++] = fixed;
      path *= 2;
      fol = left;
    }
    else return 0;
  }
  if ( !depth || c3n == u3du(fol) || u3h(fol) != 0 ) return 0;
  c3_w axis = _cj_sample_axis(u3t(fol));
  if ( !axis ) return 0;

  // The unregistered site has room for the selector and one fixed noun.
  if ( depth == 1 && site->loc == u3_none ) {
    if ( !_cj_gain_fits(siblings[0], 1) ) return 0;
    site->sample_y = (path & 1) ? gate_fixed_head : gate_fixed_tail;
    site->sample_field = axis;
    site->sample_context = u3k(siblings[0]);
    return 1;
  }

  if ( u3R->cel.hav_w < depth + 2 ) return 0;
  u3_noun fixed = u3_nul;
  for ( c3_w i = 0; i < depth; ++i ) {
    if ( !_cj_gain_fits(siblings[i], 1) ) {
      u3z(fixed);
      return 0;
    }
    fixed = u3nc(u3k(siblings[i]), fixed);
  }
  site->sample_y = gate_context;
  site->sample_context = u3nt(axis, path, fixed);
  return 1;
}

static u3_weak
_cj_fill(u3_noun context, u3_noun sam)
{
  u3_noun axis, path, fixed;
  u3x_trel(context, &axis, &path, &fixed);
  c3_w depth = u3x_dep(path);
  // The ordinary program owns the trace if a slot or allocation can fail.
  if ( u3R->cel.hav_w < depth || (u3C.wag_h & u3o_debug_ram) ) return u3_none;
  u3_weak pro = axis == 1 ? sam : u3r_at(axis, sam);
  if ( pro == u3_none || !_cj_gain_fits(pro, depth + 1) ) return u3_none;
  for ( u3_noun at = fixed; at; at = u3t(at) ) {
    if ( !_cj_gain_fits(u3h(at), depth + 1) ) return u3_none;
  }
  if ( axis != 1 ) u3k(pro);
  for ( ; fixed; fixed = u3t(fixed), path >>= 1 ) {
    u3_noun sibling = u3k(u3h(fixed));
    pro = (path & 1) ? u3nc(sibling, pro) : u3nc(pro, sibling);
  }
  if ( axis != 1 ) u3z(sam);
  return pro;
}

/* Rebase a bounded, pure expression whose every slot reads the sample.
 * Constants retain their values. Operators keep their evaluation order. */
static u3_weak
_cj_sample_formula(u3_noun fol, _cj_sample_check* check)
{
  u3_noun op, arg, left, right;
  if ( !check->nodes || c3n == u3r_cell(fol, &op, &arg) ) return u3_none;
  --check->nodes;

  if ( op == 0 ) {
    c3_w axis = _cj_sample_axis(arg);
    return axis ? u3nc(0, axis) : u3_none;
  }
  if ( op == 1 ) return u3k(fol);
  if ( op == 3 || op == 4 ) {
    u3_weak sub = _cj_sample_formula(arg, check);
    return sub == u3_none ? sub : u3nc(op, sub);
  }
  if ( c3y == u3du(op) ) {
    left = op;
    right = arg;
  }
  else if ( (op != 5 && op != 6) || c3n == u3r_cell(arg, &left, &right) ) {
    return u3_none;
  }
  if ( op == 6 && c3n == u3du(right) ) return u3_none;

  u3_weak a = _cj_sample_formula(left, check);
  if ( a == u3_none ) return a;
  if ( op == 6 ) {
    u3_weak yes = _cj_sample_formula(u3h(right), check);
    if ( yes != u3_none ) {
      u3_weak no = _cj_sample_formula(u3t(right), check);
      if ( no != u3_none ) return u3nq(6, a, yes, no);
      u3z(yes);
    }
    u3z(a);
    return u3_none;
  }
  u3_weak b = _cj_sample_formula(right, check);
  if ( b == u3_none ) {
    u3z(a);
    return b;
  }
  // Cell equality can rewrite interior pointers through unification.
  if ( op == 5 && !(u3h(left) == 1 && c3y == u3ud(u3t(left)))
               && !(u3h(right) == 1 && c3y == u3ud(u3t(right))) ) {
    check->may_unify = 1;
  }
  return op == 5 ? u3nt(5, a, b) : u3nc(a, b);
}

static void
_cj_sample_prep(u3j_site* site)
{
  site->sample_y = gate_full;
  if ( site->loc != u3_none && site->jet_o == c3y ) {
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG)
    if ( u3R->par_p && site->ham_u->liv == c3y && site->ham_u->ice == c3y &&
         site->ham_u->fun_f && !(u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) ) {
      site->sample_core = u3nt(u3k(u3h(site->bat)), 0, u3k(u3t(u3t(site->bat))));
      site->sample_y = gate_native;
    }
#endif
    return;
  }

  u3_noun fol = u3h(site->bat), op, arg;
  if ( c3n == u3r_cell(fol, &op, &arg) ) return;
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG)
  if ( (op == 11 || c3y == u3du(op)) &&
       !(u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) &&
       _cj_context_prep(site, fol) ) return;
#endif
  if ( op == 1 ) site->sample_y = gate_literal;
  else if ( op == 0 ) {
    c3_w axis = _cj_sample_axis(arg);
    if ( axis ) {
      site->sample_y = gate_slot;
      site->sample_axis = axis;
    }
  }
  else {
    _cj_sample_check check = { .nodes = 32 };
    u3_weak body = _cj_sample_formula(fol, &check);
    if ( body != u3_none ) {
      site->sample_p = _cj_prog(u3_none, body);
      site->sample_y = gate_program;
      if ( !check.may_unify ) site->sample_y = gate_borrow_program;
      u3z(body);
    }
  }
}

const u3j_harm*
u3j_gate_driver(const u3j_site* site)
{
  return site->sample_y == gate_native ? site->ham_u : NULL;
}

c3_t
u3j_gate_returns_pair(const u3j_site* site)
{
#if defined(U3_CPU_DEBUG) || defined(U3_MEMORY_DEBUG)
  return 0;
#else
  if ( u3C.wag_h & (u3o_debug_cpu | u3o_debug_ram | u3o_trace) ) return 0;
  if ( site->sample_y == gate_slot ) return site->sample_axis == 1;
  if ( site->sample_y != gate_borrow_program ) return 0;

  // With a cell as the sample, [[0 12] 0 13] returns that cell.
  u3_noun left, right, head, tail;
  return c3y == u3r_cell(u3h(site->bat), &left, &right) &&
         c3y == u3r_p(left, 0, &head) && head == 12 &&
         c3y == u3r_p(right, 0, &tail) && tail == 13;
#endif
}

c3_o
u3j_gate_read_only(const u3j_site* site)
{
  if ( u3C.wag_h & (u3o_trace | u3o_debug_cpu) ) return c3n;
  switch ( site->sample_y ) {
    case gate_context:
    case gate_fixed_head:
    case gate_fixed_tail: return __(site->pog_p != 0);
    case gate_slot:
    case gate_literal:
    case gate_borrow_program: return c3y;
    default: return c3n;
  }
}

/* u3j_gate_prep(): prepare a locally cached gate to call repeatedly.
 *                  core is TRANSFERRED.
 */
static void
_cj_gate_prep(u3j_site* sit_u, u3_noun cor, c3_t borrow)
{
  u3_noun loc;
  u3t_on(glu_o);
  if ( c3n == u3du(cor) || c3n == u3du(u3t(cor)) ) {
    u3m_bail(c3__exit);
    return;
  }
  sit_u->bas   = u3_none;
  sit_u->axe   = 2;
  sit_u->bat   = cor; // a lie, this isn't really the battery!
  sit_u->loc   = loc = _cj_spot(cor, &(sit_u->bas));
  sit_u->pog_p = 0;
  if ( u3_none != loc ) {
    sit_u->pog_p = _cj_prog(loc, u3h(cor));
    u3_noun pax = _cj_loc_axe(loc),
            pay = u3qc_cap(pax),
            pam = u3qc_mas(pax);
    if ( 3 != pay || 2 == pam || (3 != pam && 3 != u3qc_cap(pam)) ) {
      u3l_log("u3j_gate_prep(): parent axis includes sample");
      u3m_p("axis", pax);
      u3_weak act = _cj_find_warm(loc);
      u3_assert( u3_none != act );
      sit_u->jet_o = c3n;
      sit_u->lab = u3k(u3h(u3t(u3t(act))));
      u3z(act);
    }
    else {
      sit_u->jet_o = _cj_nail(loc, 2,
        &(sit_u->lab), &(sit_u->cop_u), &(sit_u->ham_u));
    }
    u3z(pam); u3z(pax);
  }
  _cj_sample_prep(sit_u);
  // A constructor can punt on an empty cell pool and still succeed. Resolve
  // its program before a caller borrows list links, since lookup can unify.
  if ( loc == u3_none &&
       (sit_u->sample_y == gate_full || (borrow && _cj_is_constructor(sit_u->sample_y))) ) {
    sit_u->pog_p = _cj_prog(loc, u3h(cor));
  }
  u3t_off(glu_o);
}

void
u3j_gate_prep(u3j_site* site, u3_noun cor)
{
  _cj_gate_prep(site, cor, 1);
}

void
u3j_gate_prep_owned(u3j_site* site, u3_noun cor)
{
  _cj_gate_prep(site, cor, 0);
}

static c3_t
_cj_gate_native_ready(const u3j_site* site)
{
  const u3j_harm* arm = site->ham_u;
  return arm->liv == c3y && arm->ice == c3y && arm->fun_f &&
         !(u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) &&
         c3y == u3a_is_mutable(u3R, site->sample_core);
}

// A prepared jet borrows its core. Reuse the two cells while both remain
// private. A jet can retain either cell, including inside its product.
// https://doi.org/10.1145/3453483.3454032
static u3_noun
_cj_gate_native(u3j_site* site, u3_noun sam)
{
  u3_noun cor = site->sample_core;
  u3a_cell* root = u3a_to_ptr(cor);
  u3a_cell* pay = u3a_to_ptr(root->tel);
  pay->hed = sam;
  root->mug_w = pay->mug_w = 0;

  u3n_arm_effect();
  u3_weak pro = site->ham_u->fun_f(cor);
  if ( pro == u3_none ) pro = u3n_burn(site->pog_p, u3k(cor));

  if ( c3y == u3a_is_mutable(u3R, cor) && c3y == u3a_is_mutable(u3R, root->tel) ) {
    // Unification may replace a field with an equal noun during the call.
    pay = u3a_to_ptr(root->tel);
    sam = pay->hed;
    pay->hed = 0;
    root->mug_w = pay->mug_w = 0;
    u3z(sam);
  }
  else {
    site->sample_y = gate_full;
    u3z(cor);
  }
  return pro;
}

/* A prepared native gate already has a checked parent. Its two-argument
** worker can consume the fields before the caller constructs the sample.
** https://doi.org/10.1017/S0956796809007175
*/
u3_noun
u3j_gate_pair(u3j_site* site, u3_noun a, u3_noun b)
{
  if ( site->sample_y == gate_native && _cj_gate_native_ready(site) ) {
    const u3j_worker* worker = site->ham_u->worker;
    if ( worker && worker->wrap == site->ham_u->fun_f &&
         (worker->args == u3j_args_pair ||
          (worker->args == u3j_args_atoms && c3y == u3ud(a) && c3y == u3ud(b))) ) {
      u3n_arm_effect();
      u3_weak product = worker->call(a, b);
      if ( product != u3_none ) {
        u3z(a); u3z(b);
        return product;
      }
      // A punt resumes the compiled arm with the complete gate.
      return u3n_burn(site->pog_p, u3nt(u3k(u3h(site->bat)), u3nc(a, b),
                                        u3k(u3t(u3t(site->bat)))));
    }
  }
  return u3j_gate_slam(site, u3nc(a, b));
}

/* u3j_gate_slam(): slam a site prepared by u3j_gate_prep() with sample.
 *                  sam is TRANSFERRED.
 */
u3_noun
u3j_gate_slam(u3j_site* sit_u, u3_noun sam)
{
  u3_weak pro;
  u3_noun cor;

  u3t_on(glu_o);
  if ( sit_u->sample_y && !(u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ) {
    switch ( sit_u->sample_y ) {
      case gate_fixed_head:
      case gate_fixed_tail: {
        c3_w axis = sit_u->sample_field;
        u3_noun fixed = sit_u->sample_context;
        pro = axis == 1 ? sam : u3r_at(axis, sam);
        if ( pro == u3_none || !u3R->cel.hav_w || (u3C.wag_h & u3o_debug_ram) ||
             !_cj_gain_fits(pro, 2) || !_cj_gain_fits(fixed, 2) ) goto full;
        if ( axis != 1 ) u3k(pro);
        fixed = u3k(fixed);
        pro = sit_u->sample_y == gate_fixed_head ? u3nc(fixed, pro) : u3nc(pro, fixed);
        if ( axis != 1 ) u3z(sam);
        u3t_off(glu_o);
        return pro;
      }
      case gate_context:
        pro = _cj_fill(sit_u->sample_context, sam);
        if ( pro == u3_none ) goto full;
        u3t_off(glu_o);
        return pro;
      case gate_native:
        // A caller on a daughter road borrows the prepared site.
        if ( !_cj_gate_native_ready(sit_u) ) goto full;
        u3t_off(glu_o);
        return _cj_gate_native(sit_u, sam);
      case gate_program:
      case gate_borrow_program:
        pro = _cj_burn(sit_u->sample_p, sam);
        u3t_off(glu_o);
        return pro;
      case gate_literal:
        pro = u3t(u3h(sit_u->bat));
        break;
      default:
        pro = sit_u->sample_axis == 1 ? sam : u3r_at(sit_u->sample_axis, sam);
        break;
    }
    if ( pro != u3_none ) {
      if ( pro != sam ) {
        pro = u3k(pro);
        u3z(sam);
      }
#ifdef U3_CPU_DEBUG
      u3R->pro.nox_d++;
#endif
      u3t_off(glu_o);
      return pro;
    }
  }
full:
  pro = u3_none;
  cor = u3nt(u3k(u3h(sit_u->bat)),
             sam,
             u3k(u3t(u3t(sit_u->bat))));
  if ( u3_none != sit_u->loc ) {
    pro = _cj_site_kick_hot(sit_u->loc, cor, sit_u, c3n);
  }
  if ( u3_none == pro ) {
    // The caller can borrow this site on a daughter road. Keep a program
    // resolved on that road local to this slam.
    u3p(u3n_prog) pog_p = sit_u->pog_p;
    if ( !pog_p ) pog_p = _cj_prog(sit_u->loc, u3h(cor));
    pro = _cj_burn(pog_p, cor);
  }
  u3t_off(glu_o);
  return pro;
}

/* u3j_gate_lose(): clean up site prepared by u3j_gate_prep().
 */
void
u3j_gate_lose(u3j_site* sit_u)
{
  if ( sit_u->sample_y == gate_native ) u3z(sit_u->sample_core);
  if ( _cj_is_constructor(sit_u->sample_y) ) u3z(sit_u->sample_context);
  u3z(sit_u->bat);
  u3z(sit_u->bas);
  if ( u3_none != sit_u->loc ) {
    u3z(sit_u->loc);
    u3z(sit_u->lab);
  }
}

/* _cj_minx(): produce location of core from fsck'd clue. RETAIN.
 */
static u3_weak
_cj_minx(u3_noun cey, u3_noun cor)
{
  u3_noun nam, axe, huc;
  u3x_trel(cey, &nam, &axe, &huc);

  if ( 0 == axe ) {
    return u3nt(u3nt(c3y, c3y, u3k(u3t(cor))), u3k(nam), u3k(huc));
  }
  else {
    u3_weak par, pel;
    u3_noun pat;

    par = u3r_at(axe, cor);
    if ( u3_none == par || c3n == u3du(par) ) {
      u3l_log("fund: %s is bogus", u3r_string(nam));
      return u3_none;
    }
    pel = _cj_spot(par, NULL);
    if ( u3_none == pel ) {
      u3l_log("fund: in %s, parent %x not found at %"PRIc3_w,
                      u3r_string(nam),
                      u3r_mug(u3h(par)),
                      axe);
      return u3_none;
    }
    pat = ( ( 3 == axe ) && (c3y == u3h(u3h(pel))) )
        ? u3nt(c3y, c3n, pel)
        : u3nt(c3n, u3k(axe), pel);
    return u3nt(pat, u3k(nam), u3k(huc));
  }
}

static void
_cj_print_tas(u3_noun tas)
{
  c3_w  met_w = u3r_met(3, tas);
  c3_c* str_c = alloca(met_w + 1);
  u3r_bytes(0, met_w, (c3_y*)str_c, tas);
  str_c[met_w] = 0;
  u3l_log("/%s", str_c);
}

/* _cj_mine(): declare a core and produce location. RETAIN.
*/
static u3_weak
_cj_mine(u3_noun cey, u3_noun cor, u3_noun bas)
{
  u3_weak loc = _cj_minx(cey, cor);
  if ( u3_none != loc ) {
    loc = u3m_sole_home(loc);
    c3_l par_l, jax_l;
    u3_noun pel = _cj_loc_pel(loc),
            axe = _cj_loc_axe(loc),
            bat = u3h(cor),
            nam = u3h(u3t(loc)),
            bar = _cj_find_cold(bat),
            reg, hap, bal, act;
    if ( u3_none == bar ) {
      reg = u3_none;
    }
    else {
      reg = u3k(u3t(bar));
      u3z(bar);
    }
    reg = _cj_gust(reg, u3k(axe), u3k(pel), u3k(loc));
    if ( 0 == axe ) {
      par_l = 0;
      bal   = u3nc(u3k(nam), u3_nul);
    }
    else {
      u3_weak pac = _cj_find_warm(pel);
      u3_assert(u3_none != pac);
      par_l = u3h(pac);
      bal   = u3nc(u3k(nam), u3k(u3h(u3t(u3t(pac)))));
      u3z(pac);
    }
    jax_l = _cj_hot_mean(par_l, nam);
#if 0
    u3m_p("new jet", bal);
    u3l_log("  bat %x, jax %"PRIc3_w, u3r_mug(bat), jax_l);
#endif

    if ( !(u3C.wag_h & u3o_hashless) ) {
      if ( jax_l ) {
        c3_y dig_y[32];
        c3_w i_w;
        u3_noun i = bal;
        u3l_log("hot jet: ");
        while ( i != u3_nul ) {
          _cj_print_tas(u3h(i));
          i = u3t(i);
        }
        u3l_log("\r\n  axe %"PRIc3_w", jax %"PRIc3_w",\r\n  bash ", axe, jax_l);
        u3r_bytes(0, 32, dig_y, bas);
        for ( i_w = 32; i_w > 0; ) {
          u3l_log("%02x", dig_y[--i_w]);
        }
        u3l_log("");
      }
    }

    hap   = _cj_warm_hump(jax_l, u3t(u3t(loc)));
    u3_noun bat_sole = u3m_sole_home(u3k(bat));
    act   = u3nq(jax_l, hap, bal, _cj_jit(jax_l, bat_sole));
    _cj_reg_change();
    u3h_put(u3R->jed.cod_p, bat_sole, u3m_sole_home(u3nc(u3k(bas), reg)));
    u3h_put(u3R->jed.war_p, loc, u3m_sole_home(act)); // see note in _cj_spot
    u3z(pel); u3z(axe); u3z(bat_sole);
  }

  return loc;
#if 0
  {
    u3_noun bas = _cj_bash(bat),
            hot = u3h_get(u3D.hot_p, bas);
    c3_o  hav_o = c3n;

    if ( u3_none != hot ) {
      u3_noun her = u3h(hot),
              hol = _cj_reg_find(her, cor);
      if ( hol != u3_none ) {
        hav_o = c3y;
        u3z(hol);
      }
      u3z(hot);
    }

    if ( c3n == hav_o ) {
      u3m_p("unregistered battery", bal);
      u3l_log("hash: %"PRIxc3_w, bas);
    }
    u3z(bas);
  }
#endif
}

static void
_cj_audit(u3_noun loc, u3_noun cey, u3_noun cor)
{
  u3_noun pat, nam, huc, cax, can, cuc, pax;

  u3x_trel(loc, &pat, &nam, &huc);
  u3x_trel(cey, &can, &cax, &cuc);

  pax = _cj_loc_axe(loc);

  if ( (c3n == u3r_sing(nam, can)) ||
       (c3n == u3r_sing(pax, cax)) ||
       (c3n == u3r_sing(huc, cuc)) ) {
    u3_noun mix = _cj_minx(cey, cor);
    u3m_p("bad audit", loc);
    u3m_p("hint says", mix);
    u3z(mix);
  }

  u3z(pax);
}

/* _cj_mile(): register core for jets, returning location.
*/
static u3_weak
_cj_mile(u3_noun clu, u3_noun cor)
{
  u3_weak loc = u3_none;
  if ( c3n == u3du(cor) ) {
    u3z(clu);
    u3z(cor);
  }
  else {
    u3_weak cey = _cj_je_fsck(clu);
    if ( u3_none != cey ) {
      u3_weak bas = u3_none;
      loc = _cj_spot(cor, &bas);
      if ( u3_none == loc ) {
        loc = _cj_mine(cey, cor, bas);
      }
      else {
        _cj_audit(loc, cey, cor);
      }
      u3z(cey);
      if ( u3_none != bas ) {
        u3z(bas);
      }
    }
    u3z(cor);
  }
  return loc;
}

/* u3j_mine(): register core for jets.
*/
void
u3j_mine(u3_noun clu, u3_noun cor)
{
  u3_weak loc;
  u3t_on(glu_o);
  loc = _cj_mile(clu, cor);
  u3z(loc);
  u3t_off(glu_o);
}

// Both arguments stay owned by the caller while the registration changes.
static inline void
_cj_rite_mine(u3j_rite* rit_u, u3_noun clu, u3_noun cor)
{
  u3n_arm_watch(rit_u);
  c3_t non_t;

  non_t = (u3_none == rit_u->clu);

  if ( non_t ||
       c3n == u3r_sing(rit_u->clu, clu) ||
       c3n == _cj_fine(cor, rit_u->fin_p) ) {
    u3n_arm_change(rit_u);
    u3_weak loc = _cj_mile(u3k(clu), u3k(cor));
    if ( u3_none != loc ) {
      u3p(u3j_fink) fon_p = rit_u->fin_p;
      u3_noun   old   = rit_u->clu;
      c3_o      own_o = rit_u->own_o;
      rit_u->own_o    = c3y;
      rit_u->clu      = u3k(clu);
      rit_u->fin_p    = _cj_cast(cor, loc);
      u3z(loc);

      if ( !non_t && (c3y == own_o) ) {
         u3z(old);
        _cj_fink_free(fon_p);
      }
    }
  }
}

void
u3j_rite_mine_keep(u3j_rite* rit_u, u3_noun clu, u3_noun cor)
{
  u3t_on(glu_o);
  _cj_rite_mine(rit_u, clu, cor);
  u3t_off(glu_o);
}

/* u3j_rite_mine(): mine cor with clue, using u3j_rite for caching
*/
void
u3j_rite_mine(u3j_rite* rit_u, u3_noun clu, u3_noun cor)
{
  u3t_on(glu_o);
  _cj_rite_mine(rit_u, clu, cor);
  u3z(clu);
  u3z(cor);
  u3t_off(glu_o);
}

/* _cj_take_hank_cb(): u3h_take_with cb for taking hanks
*/
static c3_w
_cj_take_hank_cb(c3_w nah_w)
{
  u3j_hank* nah_u = _cj_to_hank(nah_w);
  u3j_hank* han_u = u3a_walloc(c3_wiseof(u3j_hank));

  if ( u3_none == nah_u->hax ) {
    han_u->hax = u3_none;
    // han_u->sit_u left uninitialized, will be ignored
  }
  else {
    han_u->hax = u3a_take(nah_u->hax);
    u3j_site_take(&(han_u->sit_u), &(nah_u->sit_u));
  }

  return _cj_of_hank(han_u);
}

/* u3j_take(): copy junior jet state.
*/
u3a_jets
u3j_take(u3a_jets jed_u)
{
  jed_u.war_p = u3h_take(jed_u.war_p);
  jed_u.cod_p = u3h_take(jed_u.cod_p);
  jed_u.han_p = u3h_take_with(jed_u.han_p, _cj_take_hank_cb);
  jed_u.bas_p = u3h_take(jed_u.bas_p);
  return jed_u;
}

/* _cj_merge_hank_cb(): u3h_uni_with cb for integrating taken hanks
**  NB "transfers" or frees hanks in jed_u.han_p
*/
static void
_cj_merge_hank_cb(u3_noun kev, void* wit)
{
  u3p(u3h_root) han_p = *(u3p(u3h_root)*)wit;
  u3j_hank* nah_u;
  u3_noun key;
  c3_w nah_w;
  u3x_cell(kev, &key, &nah_w);

  nah_u = _cj_to_hank(nah_w);

  if ( u3_none == nah_u->hax ) {
    u3a_wfree(nah_u);
  }
  else {
    u3j_hank* han_u;
    u3_weak     got = u3h_git(u3R->jed.han_p, key);

    if ( u3_none == got )  {
      han_u = nah_u;
    }
    else {
      han_u = _cj_to_hank(got);

      if ( u3_none != han_u->hax ) {
        u3z(han_u->hax);
      }
      han_u->hax = nah_u->hax;

      u3j_site_merge(&(han_u->sit_u), &(nah_u->sit_u));
      u3a_wfree(nah_u);
    }
    u3_noun key_sole = u3m_sole_home(u3k(key));
    u3h_put(han_p, key_sole, _cj_of_hank(han_u));
    u3z(key_sole);
  }
}

/* u3j_reap(): promote jet state.
*/
void
u3j_reap(u3a_jets jed_u)
{
  _cj_reg_change();
  u3h_uni(u3R->jed.war_p, jed_u.war_p);
  u3h_free(jed_u.war_p);

  u3h_uni(u3R->jed.cod_p, jed_u.cod_p);
  u3h_free(jed_u.cod_p);

  u3h_walk_with(jed_u.han_p, _cj_merge_hank_cb, &u3R->jed.han_p);
  u3h_free(jed_u.han_p);

  u3h_uni(u3R->jed.bas_p, jed_u.bas_p);
  u3h_free(jed_u.bas_p);
}

/* _cj_ream(): ream list of battery [bash registry] pairs. RETAIN.
 */
static void
_cj_ream(u3_noun all)
{
  c3_l par_l, jax_l;
  u3_noun i, j, k, rul, loc, bal, act, lop, kev, rut, hap,
          pat, reg, pol, rem, rec, bat, pel, nam, huc;
  u3_weak pac;

  for ( i = all, lop = u3_nul; i != u3_nul; i = u3t(i) ) {
    kev = u3h(i);
    bat = u3h(kev);
    reg = u3t(u3t(kev));
    rut = u3h(reg);

    // register roots
    rul   = u3qdb_tap(rut);
    for ( j = rul; j != u3_nul; j = u3t(j) ) {
      loc   = u3t(u3h(j));
      u3x_trel(loc, &pat, &nam, &huc);
      bal   = u3nc(u3k(nam), u3_nul);
      jax_l = _cj_hot_mean(0, nam);
      hap   = _cj_warm_hump(jax_l, huc);
      act   = u3nq(jax_l, hap, bal, _cj_jit(jax_l, bat));
#if 0
      u3m_p("old jet", bal);
      u3l_log("  bat %"PRIxc3_w", jax %"PRIc3_w, u3r_mug(bat), jax_l);
#endif
      u3_noun loc_sole = u3m_sole_home(u3k(loc));
      u3h_put(u3R->jed.war_p, loc_sole, u3m_sole_home(act));
      u3z(loc_sole);
    }
    u3z(rul);

    // put ancestors in lop (list [battery=^ parent=location this=location])
    for ( j = u3t(reg); j != u3_nul; j = u3t(j) ) {
      pol = lop;
      lop = u3qdb_tap(u3t(u3h(j)));
      for ( k = lop; u3_nul != k; k = u3t(k) ) {
        pol = u3nc(u3nc(u3k(bat), u3k(u3h(k))), pol);
      }
      u3z(lop);
      lop = pol;
    }
  }

  // ordering is random so we need to push onto rem when parent
  // isn't yet present in the warm state
  while ( u3_nul != lop ) {
    rem = u3_nul;
    for ( i = lop; u3_nul != i; i = u3t(i) ) {
      rec = u3h(i);
      u3x_trel(rec, &bat, &pel, &loc);
      pac = _cj_find_warm(pel);
      if ( u3_none == pac ) {
        rem = u3nc(u3k(rec), rem);
      }
      else {
        u3x_trel(loc, &pat, &nam, &huc);
        par_l = u3h(pac);
        jax_l = _cj_hot_mean(par_l, nam);
        bal   = u3nc(u3k(nam), u3k(u3h(u3t(u3t(pac)))));
        hap   = _cj_warm_hump(jax_l, huc),
        u3z(pac);
        act   = u3nq(jax_l, hap, bal, _cj_jit(jax_l, bat));
#if 0
        u3m_p("old jet", bal);
        u3l_log("  bat %"PRIxc3_w", jax %"PRIc3_w, u3r_mug(bat), jax_l);
#endif
        u3_noun loc_sole = u3m_sole_home(u3k(loc));
        u3h_put(u3R->jed.war_p, loc_sole, u3m_sole_home(act));
        u3z(loc_sole);
      }
    }
    //  no progress: these parents are gone, so no core can match
    //
    if ( u3qb_lent(rem) == u3qb_lent(lop) ) {
      u3l_log("jets: ream: dropping %" PRIc3_w " registrations without parents",
              (c3_w)u3qb_lent(rem));
      u3z(rem);
      rem = u3_nul;
    }

    u3z(lop);
    lop = rem;
  }
}

/* _cj_warm_tap(): tap war_p to rel
*/
static void
_cj_warm_tap(u3_noun kev, void* wit)
{
  u3_noun* rel = wit;
  *rel = u3nc(u3k(kev), *rel);
}

/* _cj_ream_hank(): clear hot state out of hook sites.
*/
static void
_cj_ream_hank(u3_noun kev)
{
  u3j_site_ream(&(_cj_to_hank(u3t(kev))->sit_u));
}

/* u3j_ream(): rebuild warm state
*/
void
u3j_ream(void)
{
  _cj_reg_change();
  u3_noun rel = u3_nul;
  u3_assert(u3R == &(u3H->rod_u));
  u3h_free(u3R->jed.war_p);
  u3R->jed.war_p = u3h_new();
  u3h_walk_with(u3R->jed.cod_p, _cj_warm_tap, &rel);
  _cj_ream(rel);
  u3z(rel);

  u3h_walk(u3R->jed.han_p, _cj_ream_hank);
}

/* _cj_prune_mark(): u3h_walk callback, marking a key-value pair.
*/
static void
_cj_prune_mark(u3_noun kev, void* ptr_v)
{
  u3a_mark_noun(kev);
}

/* _cj_prune_find(): u3h_walk callback, collecting unmarked batteries.
*/
static void
_cj_prune_find(u3_noun kev, void* ptr_v)
{
  u3p(u3h_root) dea_p = *(u3p(u3h_root)*)ptr_v;
  u3_noun       bat   = u3h(kev);

  if ( !u3a_marked(bat) ) {
    u3h_put(dea_p, bat, 0);
  }
}

/* _cj_prune_regs(): index the locations registration [reg] of [bat]
**                   provides in [loc_p] (location -> battery), and if
**                   [ned] is given, push the parent locations it needs.
**
**   (decoded as in _cj_ream())
*/
static void
_cj_prune_regs(u3_noun bat, u3_noun reg, u3p(u3h_root) loc_p, u3_noun* ned)
{
  u3_noun j, k, rul, lop;

  //  roots: [? location]
  //
  rul = u3qdb_tap(u3h(reg));
  for ( j = rul; u3_nul != j; j = u3t(j) ) {
    u3h_put(loc_p, u3t(u3h(j)), u3k(bat));
  }
  u3z(rul);

  //  ancestors: [parent=location this=location]
  //
  for ( j = u3t(reg); u3_nul != j; j = u3t(j) ) {
    lop = u3qdb_tap(u3t(u3h(j)));
    for ( k = lop; u3_nul != k; k = u3t(k) ) {
      u3h_put(loc_p, u3t(u3h(k)), u3k(bat));
      if ( ned ) {
        *ned = u3nc(u3k(u3h(u3h(k))), *ned);
      }
    }
    u3z(lop);
  }
}

typedef struct {
  u3p(u3h_root) dea_p;  //  unreachable batteries
  u3p(u3h_root) kep_p;  //  locations provided by kept registrations
  u3p(u3h_root) dar_p;  //  locations provided by dropped registrations
  u3_noun       ned;    //  parent locations kept registrations need
} _cj_prune_ctx;

/* _cj_prune_index(): u3h_walk callback over the cold state.
*/
static void
_cj_prune_index(u3_noun kev, void* ptr_v)
{
  _cj_prune_ctx* ctx_u = ptr_v;
  u3_noun        bat   = u3h(kev);
  u3_noun        reg   = u3t(u3t(kev));

  if ( u3_none != u3h_git(ctx_u->dea_p, bat) ) {
    _cj_prune_regs(bat, reg, ctx_u->dar_p, 0);
  }
  else {
    _cj_prune_regs(bat, reg, ctx_u->kep_p, &ctx_u->ned);
  }
}

/* _cj_prune_drop(): u3h_walk callback, deleting an unreachable battery.
*/
static void
_cj_prune_drop(u3_noun kev, void* ptr_v)
{
  c3_w* num_w = ptr_v;

  u3h_del(u3R->jed.cod_p, u3h(kev));
  u3h_del(u3R->jed.bas_p, u3h(kev));
  (*num_w)++;
}

/* u3j_prune(): drop cold-state registrations of batteries that nothing
**              live refers to, producing how many were dropped.
**
**   live: reachable from the arvo state, the wish cache, or the memo
**   caches; the jet tables don't count. liveness is judged by pointer,
**   so these must already be canonical (as after melt), or an equal
**   live battery would not save the table's copy. a registration that
**   provides the parent location of a kept one is kept too (a battery
**   can be reachable without its parent core, as a constant in other
**   code). the bytecode and hank caches must be clear (their call sites
**   refer to batteries). a dropped battery that is created again is
**   registered again by its hint. the caller must rebuild the warm
**   state (u3j_ream()).
*/
c3_w
u3j_prune(c3_w* tot_w, c3_w* dea_w)
{
  _cj_reg_change();
  _cj_prune_ctx ctx_u;
  c3_w          num_w = 0;

  u3_assert( &(u3H->rod_u) == u3R );
  u3_assert( u3_nul == u3R->bug.tax );  // %mean traps include batteries

  if ( tot_w ) *tot_w = 0;
  if ( dea_w ) *dea_w = 0;

  //  NB: -g marks by reference counting, without a mark bitmap
  //
  if ( u3C.wag_h & u3o_debug_ram ) {
    u3l_log("jets: prune: skipped (gc debug mode)");
    return 0;
  }

  ctx_u.dea_p = u3h_new();
  ctx_u.kep_p = u3h_new();
  ctx_u.dar_p = u3h_new();
  ctx_u.ned   = u3_nul;

  u3a_mark_init();
  u3a_mark_noun(u3A->roc);
  u3a_mark_noun(u3A->yot);
  u3h_walk_with(u3R->cax.har_p, _cj_prune_mark, 0);
  u3h_walk_with(u3R->cax.per_p, _cj_prune_mark, 0);
  u3h_walk_with(u3R->cax.for_p, _cj_prune_mark, 0);
  u3h_walk_with(u3R->jed.cod_p, _cj_prune_find, &ctx_u.dea_p);
  u3a_mark_done();

  if ( tot_w ) *tot_w = u3h_wyt(u3R->jed.cod_p);
  if ( dea_w ) *dea_w = u3h_wyt(ctx_u.dea_p);

  //  keep the registrations that kept ones need as parents
  //
  u3h_walk_with(u3R->jed.cod_p, _cj_prune_index, &ctx_u);

  while ( u3_nul != ctx_u.ned ) {
    u3_noun pel = u3k(u3h(ctx_u.ned));
    u3_noun nex = u3k(u3t(ctx_u.ned));
    u3_weak bat;

    u3z(ctx_u.ned);
    ctx_u.ned = nex;

    if (  (u3_none == u3h_git(ctx_u.kep_p, pel))
       && (u3_none != (bat = u3h_git(ctx_u.dar_p, pel)))
       && (u3_none != u3h_git(ctx_u.dea_p, bat)) )
    {
      u3_weak val = u3h_get(u3R->jed.cod_p, bat);  //  [bas reg]

      u3_assert( u3_none != val );
      u3h_del(ctx_u.dea_p, bat);
      _cj_prune_regs(bat, u3t(val), ctx_u.kep_p, &ctx_u.ned);
      u3z(val);
    }

    u3z(pel);
  }

  u3h_walk_with(ctx_u.dea_p, _cj_prune_drop, &num_w);

  u3h_free(ctx_u.dea_p);
  u3h_free(ctx_u.kep_p);
  u3h_free(ctx_u.dar_p);

  return num_w;
}

/* u3j_stay(): extract cold state
*/
u3_noun
u3j_stay(void)
{
  u3_noun rel = u3_nul;
  u3_assert(u3R == &(u3H->rod_u));
  u3h_walk_with(u3R->jed.cod_p, _cj_warm_tap, &rel);
  return rel;
}

/* u3j_load(): inject cold state
*/
void
u3j_load(u3_noun rel)
{
  _cj_reg_change();
  u3_noun ler = rel;
  u3_noun lor;

  while ( u3_nul != ler ) {
    u3x_cell(ler, &lor, &ler);
    u3_noun key = u3m_sole_home(u3k(u3h(lor)));
    u3h_put(u3R->jed.cod_p, key, u3m_sole_home(u3k(u3t(lor))));
    u3z(key);
  }

  u3z(rel);
}

/* _cj_fink_mark(): mark a u3j_fink for gc.
*/
static c3_w
_cj_fink_mark(u3j_fink* fin_u)
{
  c3_w i_w, tot_w = u3a_mark_noun(fin_u->sat);
  for ( i_w = 0; i_w < fin_u->len_w; ++i_w ) {
    u3j_fist* fis_u = &(fin_u->fis_u[i_w]);
    tot_w += u3a_mark_noun(fis_u->bat);
    tot_w += u3a_mark_noun(fis_u->pax);
  }
  tot_w += u3a_mark_ptr(fin_u);
  return tot_w;
}

/* u3j_site_lose(): lose references of u3j_site (but do not free).
 */
void
u3j_site_lose(u3j_site* sit_u)
{
  u3z(sit_u->axe);
  if ( u3_none != sit_u->bat ) {
    u3z(sit_u->bat);
  }
  if ( u3_none != sit_u->bas ) {
    u3z(sit_u->bas);
  }
  if ( u3_none != sit_u->loc ) {
    u3z(sit_u->loc);
    u3z(sit_u->lab);
    if ( c3y == sit_u->fon_o ) {
      _cj_fink_free(sit_u->fin_p);
    }
  }
}

/* u3j_rite_lose(): lose references of u3j_rite (but do not free).
 */
void
u3j_rite_lose(u3j_rite* rit_u)
{
  if ( (c3y == rit_u->own_o) && u3_none != rit_u->clu ) {
    u3z(rit_u->clu);
    _cj_fink_free(rit_u->fin_p);
  }
}

/* u3j_rite_mark(): mark u3j_rite for gc.
*/
c3_w
u3j_rite_mark(u3j_rite* rit_u)
{
  c3_w tot_w = 0;
  if ( (c3y == rit_u->own_o) && u3_none != rit_u->clu ) {
    tot_w += u3a_mark_noun(rit_u->clu);
    tot_w += _cj_fink_mark(u3to(u3j_fink, rit_u->fin_p));
  }
  return tot_w;
}

/* u3j_site_mark(): mark u3j_site for gc.
*/
c3_w
u3j_site_mark(u3j_site* sit_u)
{
  c3_w tot_w = u3a_mark_noun(sit_u->axe);
  if ( u3_none != sit_u->bat ) {
    tot_w += u3a_mark_noun(sit_u->bat);
  }
  if ( u3_none != sit_u->bas ) {
    tot_w += u3a_mark_noun(sit_u->bas);
  }
  if ( u3_none != sit_u->loc ) {
    tot_w += u3a_mark_noun(sit_u->loc);
    tot_w += u3a_mark_noun(sit_u->lab);
    if ( c3y == sit_u->fon_o ) {
      tot_w += _cj_fink_mark(u3to(u3j_fink, sit_u->fin_p));
    }
  }
  return tot_w;
}

/* _cj_mark_hank(): mark hank cache for gc.
*/
static void
_cj_mark_hank(u3_noun kev, void* dat)
{
  c3_w* tot_w = (c3_w*) dat;
  u3j_hank* han_u = _cj_to_hank(u3t(kev));
  *tot_w += u3a_mark_ptr(han_u);
  if ( u3_none != han_u->hax ) {
    *tot_w += u3a_mark_noun(han_u->hax);
    *tot_w += u3j_site_mark(&(han_u->sit_u));
  }
}

/* u3j_mark(): mark jet state for gc.
*/
u3m_quac*
u3j_mark()
{
  u3m_quac** qua_u = c3_malloc(sizeof(*qua_u) * 7);

  qua_u[0] = c3_calloc(sizeof(*qua_u[0]));
  qua_u[0]->nam_c = strdup("warm jet state");
  {
    u3h_mass mas_u = {0};
    u3h_mark(u3R->jed.war_p, &mas_u);

    u3m_quac** mua_u = c3_malloc(sizeof(*mua_u) * 5);

    mua_u[0] = c3_calloc(sizeof(*mua_u[0]));
    mua_u[0]->nam_c = strdup("keys");
    mua_u[0]->siz_w = mas_u.key_w * sizeof(c3_w);

    mua_u[1] = c3_calloc(sizeof(*mua_u[1]));
    mua_u[1]->nam_c = strdup("vals");
    mua_u[1]->siz_w = mas_u.val_w * sizeof(c3_w);

    mua_u[2] = c3_calloc(sizeof(*mua_u[2]));
    mua_u[2]->nam_c = strdup("pairs");
    mua_u[2]->siz_w = mas_u.kev_w * sizeof(c3_w);

    mua_u[3] = c3_calloc(sizeof(*mua_u[3]));
    mua_u[3]->nam_c = strdup("nodes");
    mua_u[3]->siz_w = mas_u.nod_w * sizeof(c3_w);

    mua_u[4] = NULL;

    qua_u[0]->qua_u = mua_u;
    qua_u[0]->siz_w = (mas_u.key_w + mas_u.val_w + mas_u.kev_w + mas_u.nod_w) * sizeof(c3_w);
  }

  qua_u[1] = c3_calloc(sizeof(*qua_u[1]));
  qua_u[1]->nam_c = strdup("cold jet state");
  {
    u3h_mass mas_u = {0};
    u3h_mark(u3R->jed.cod_p, &mas_u);

    u3m_quac** mua_u = c3_malloc(sizeof(*mua_u) * 5);

    mua_u[0] = c3_calloc(sizeof(*mua_u[0]));
    mua_u[0]->nam_c = strdup("keys");
    mua_u[0]->siz_w = mas_u.key_w * sizeof(c3_w);

    mua_u[1] = c3_calloc(sizeof(*mua_u[1]));
    mua_u[1]->nam_c = strdup("vals");
    mua_u[1]->siz_w = mas_u.val_w * sizeof(c3_w);

    mua_u[2] = c3_calloc(sizeof(*mua_u[2]));
    mua_u[2]->nam_c = strdup("pairs");
    mua_u[2]->siz_w = mas_u.kev_w * sizeof(c3_w);

    mua_u[3] = c3_calloc(sizeof(*mua_u[3]));
    mua_u[3]->nam_c = strdup("nodes");
    mua_u[3]->siz_w = mas_u.nod_w * sizeof(c3_w);

    mua_u[4] = NULL;

    qua_u[1]->qua_u = mua_u;
    qua_u[1]->siz_w = (mas_u.key_w + mas_u.val_w + mas_u.kev_w + mas_u.nod_w) * sizeof(c3_w);
  }

  qua_u[2] = c3_calloc(sizeof(*qua_u[2]));
  qua_u[2]->nam_c = strdup("hank cache");
  qua_u[2]->siz_w = u3h_mark_tot(u3R->jed.han_p) * sizeof(c3_w);

  qua_u[3] = c3_calloc(sizeof(*qua_u[3]));
  qua_u[3]->nam_c = strdup("battery hash cache");
  qua_u[3]->siz_w = u3h_mark_tot(u3R->jed.bas_p) * sizeof(c3_w);

  qua_u[4] = c3_calloc(sizeof(*qua_u[4]));
  qua_u[4]->nam_c = strdup("call site cache");
  u3h_walk_with(u3R->jed.han_p, _cj_mark_hank, &qua_u[4]->siz_w);
  if ( u3R->par_p ) {
    u3_post gates_p = ((u3a_child_road*)u3R)->gates_p;
    if ( gates_p ) qua_u[4]->siz_w += u3a_mark_ptr(u3to(c3_w, gates_p));
  }
  qua_u[4]->siz_w *= sizeof(c3_w);

  c3_w sum_w = 0;
  for ( c3_w i_w = 0; i_w < 5; i_w++ ) {
    sum_w += qua_u[i_w]->siz_w;
  }

  u3m_quac* tot_u = c3_calloc(sizeof(*tot_u));
  tot_u->nam_c = strdup("total jet stuff");

  if ( u3R == &(u3H->rod_u) ) {
    qua_u[5] = c3_calloc(sizeof(*qua_u[5]));
    qua_u[5]->nam_c = strdup("hot jet state");
    qua_u[5]->siz_w = u3h_mark_tot(u3R->jed.hot_p) * sizeof(c3_w);

    sum_w += qua_u[5]->siz_w;

    qua_u[6] = NULL;

    tot_u->siz_w = sum_w;
    tot_u->qua_u = qua_u;

    return tot_u;
  } else {
    qua_u[5] = NULL;

    tot_u->siz_w = sum_w;
    tot_u->qua_u = qua_u;

    return tot_u;
  }
}

/* u3j_free_hank(): free an entry from the hank cache.
*/
void
u3j_free_hank(u3_noun kev)
{
  u3j_hank* han_u = _cj_to_hank(u3t(kev));
  if ( u3_none != han_u->hax ) {
    u3z(han_u->hax);
    u3j_site_lose(&(han_u->sit_u));
  }
  u3a_wfree(han_u);
}

/* u3j_free(): free jet state.
*/
void
u3j_free(void)
{
  _cj_reg_change();
  u3h_walk(u3R->jed.han_p, u3j_free_hank);
  u3h_free(u3R->jed.war_p);
  u3h_free(u3R->jed.cod_p);
  u3h_free(u3R->jed.han_p);
  u3h_free(u3R->jed.bas_p);
  if ( u3R == &(u3H->rod_u) ) {
    u3h_free(u3R->jed.hot_p);
  }
}

/* u3j_reclaim(): clear ad-hoc persistent caches to reclaim memory.
*/
void
u3j_reclaim(void)
{
  _cj_reg_change();
  //  re-establish the warm jet state
  //
  //    XX might this reduce fragmentation?
  //
  // if ( &(u3H->rod_u) == u3R ) {
  //   u3j_ream();
  // }
  //  clear the jet hank cache
  //
  u3h_walk(u3R->jed.han_p, u3j_free_hank);
  u3h_free(u3R->jed.han_p);
  u3R->jed.han_p = u3h_new();
}

/* u3j_rewrite_compact(): rewrite jet state for compaction.
 *
 * NB: u3R->jed.han_p *must* be cleared (currently via u3j_reclaim above)
 * since it contains hanks which are not nouns but have loom pointers.
 * Alternately, rewrite the entries with u3h_walk, using u3j_mark as a
 * template for how to walk.  There's an untested attempt at this in git
 * history at e8a307a.
*/
void
u3j_rewrite_compact(void)
{
  u3h_relocate(&(u3R->jed.war_p));
  u3h_relocate(&(u3R->jed.cod_p));
  u3h_relocate(&(u3R->jed.han_p));
  u3h_relocate(&(u3R->jed.bas_p));

  if ( u3R == &(u3H->rod_u) ) {
    u3h_relocate(&(u3R->jed.hot_p));
  }
}
