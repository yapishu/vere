/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

  // get p.u.q.vex from an $edge, assumes that the unit is non-empty
  //  RETAIN [vex]
  //
  static inline u3_noun
  _puq(u3_noun vex)
  {
    u3_weak pro = u3r_at(14, vex);
    if ( u3_none == pro ) return u3m_bail(c3__fail);
    return pro;
  }

  // get q.u.q.vex from an $edge, assumes that the unit is non-empty
  //  RETAIN [vex]
  //
  static inline u3_noun
  _quq(u3_noun vex)
  {
    u3_weak pro = u3r_at(15, vex);
    if ( u3_none == pro ) return u3m_bail(c3__fail);
    return pro;
  }

  #define   _p    u3h
  #define   _q    u3t

  static u3_noun
  _slip(u3_noun weq,
        u3_noun naz)
  {
    u3_noun p_naz, q_naz;

    u3x_cell(naz, &p_naz, &q_naz);
    if ( 10 == weq ) {
      return u3nc(u3i_vint(u3k(p_naz)), 1);
    } else {
      return u3nc(u3k(p_naz), u3i_vint(u3k(q_naz)));
    }
  }

  static u3_noun
  _fail(u3_noun tub)
  {
    u3_noun p_tub, q_tub;

    u3x_cell(tub, &p_tub, &q_tub);
    return u3nc(u3k(p_tub), u3_nul);
  }

  static u3_noun
  _last(u3_noun zyc,
        u3_noun naz)
  {
    u3_noun p_zyc, q_zyc, p_naz, q_naz;

    u3x_cell(zyc, &p_zyc, &q_zyc);
    u3x_cell(naz, &p_naz, &q_naz);

    if ( !_(u3a_is_cat(p_zyc)) || !_(u3a_is_cat(q_zyc)) ||
         !_(u3a_is_cat(p_naz)) || !_(u3a_is_cat(q_naz)) )
    {
      return u3m_bail(c3__fail);
    } else {
      if ( p_zyc == p_naz ) {
        return (q_zyc > q_naz) ? u3k(zyc) : u3k(naz);
      }
      else {
        return (p_zyc > p_naz) ? u3k(zyc) : u3k(naz);
      }
    }
  }

  static u3_noun
  _last_k(u3_noun zyc, u3_noun naz)
  {
    u3_noun pro = _last(zyc, naz);
    u3z(zyc); u3z(naz);
    return pro;
  }

  static u3_noun
  _next(u3_noun tub)
  {
    u3_noun p_tub, q_tub;
    u3_noun zac;

    u3x_cell(tub, &p_tub, &q_tub);
    if ( c3n == u3du(q_tub) ) {
      return _fail(tub);
    }
    else {
      u3_noun iq_tub = u3h(q_tub);
      u3_noun tq_tub = u3t(q_tub);

      zac = _slip(iq_tub, p_tub);

      return u3nc(zac,
                  u3nq(u3_nul,
                       u3k(iq_tub),
                       u3k(zac),
                       u3k(tq_tub)));
    }
  }

/* bend
*/
  static u3_noun
  _cqe_bend_fun(u3_noun raq,
                u3_noun vex,
                u3_noun sab)
  {
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);
    if ( c3n == u3du(q_vex) ) {
      return u3k(vex);
    } else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun quq_vex;
      u3_noun yit, yur;
      u3_noun p_yit, q_yit;
      u3_noun ret;

      quq_vex = u3t(uq_vex);

      yit = u3n_slam_on(u3k(sab), u3k(quq_vex));

      u3x_cell(yit, &p_yit, &q_yit);
      yur = _last(_p(vex), p_yit);

      if ( c3n == u3du(q_yit) ) {
        ret = u3nc(yur, u3k(q_vex));
      }
      else {
        u3_noun uq_yit = u3t(q_yit);
        u3_noun puq_yit;
        u3_noun vux;

        puq_yit = u3h(uq_yit);

        vux = u3n_slam_on(u3k(raq),
                          u3nc(u3k(_puq(vex)),
                          u3k(puq_yit)));
        if ( u3_nul == vux ) {
          ret = u3nc(yur, u3k(_q(vex)));
        }
        else {
          ret = u3nq(yur,
                     u3_nul,
                     u3k(u3t(vux)),
                     u3k(_quq(yit)));
          u3z(vux);
        }
      }
      u3z(yit);
      return ret;
    }
  }

  u3_noun
 u3we_bend_fun(u3_noun cor)
  {
    u3_noun van, raq, vex, sab;

    if ( (c3n == u3r_mean(cor, {u3x_sam_2, &vex},
                               {u3x_sam_3, &sab},
                               {u3x_con, &van})) ||
         (u3_none == (raq = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_bend_fun(raq, vex, sab);
    }
  }

/* cold
*/
  static u3_noun
  _cqe_cold_fun(u3_noun cus,
                u3_noun sef,
                u3_noun tub)
  {
    u3_noun vex = u3n_slam_on(u3k(sef), u3k(tub));
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);

    if ( c3n == u3du(q_vex) ) {
      return vex;
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun quq_vex;
      u3_noun ret;

      u3x_cell(uq_vex, 0, &quq_vex);
      ret = u3nq(u3k(p_vex),
                 u3_nul,
                 u3k(cus),
                 u3k(quq_vex));

      u3z(vex);
      return ret;
    }
  }

  u3_noun
 u3we_cold_fun(u3_noun cor)
  {
    u3_noun van, cus, sef, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (c3n == u3r_mean(van, {u3x_sam_2, &cus}, {u3x_sam_3, &sef})) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_cold_fun(cus, sef, tub);
    }
  }

/* cook
*/
  static u3_noun
  _cqe_cook_fun(u3_noun poq,
                u3_noun sef,
                u3_noun tub)
  {
    u3_noun vex = u3n_slam_on(u3k(sef), u3k(tub));
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);

    if ( c3n == u3du(q_vex) ) {
      return vex;
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun puq_vex, quq_vex;
      u3_noun wag;
      u3_noun ret;

      u3x_cell(uq_vex, &puq_vex, &quq_vex);

      u3k(quq_vex);
      u3k(p_vex);
      wag = u3n_slam_on(u3k(poq), u3k(puq_vex));

      ret = u3nq(p_vex,
                 u3_nul,
                 wag,
                 quq_vex);

      u3z(vex);
      return ret;
    }
  }

  u3_noun
 u3we_cook_fun(u3_noun cor)
  {
    u3_noun van, poq, sef, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (c3n == u3r_mean(van, {u3x_sam_2, &poq}, {u3x_sam_3, &sef})) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_cook_fun(poq, sef, tub);
    }
  }

/* comp
*/
  static u3_noun
  _cqe_comp_fun(u3_noun raq,
                u3_noun vex,
                u3_noun sab)
  {
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);
    if ( c3n == u3du(q_vex) ) {
      return u3k(vex);
    } else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun puq_vex, quq_vex;
      u3_noun yit, yur;
      u3_noun p_yit, q_yit;
      u3_noun ret;

      u3x_cell(uq_vex, &puq_vex, &quq_vex);
      yit = u3n_slam_on(u3k(sab), u3k(quq_vex));

      u3x_cell(yit, &p_yit, &q_yit);
      yur = _last(_p(vex), p_yit);

      if ( c3n == u3du(q_yit) ) {
        ret = u3nc(yur, u3k(q_yit));
      }
      else {
        u3_noun uq_yit = u3t(q_yit);
        u3_noun puq_yit, quq_yit;

        u3x_cell(uq_yit, &puq_yit, &quq_yit);

        u3k(quq_yit);
        ret = u3nq(yur,
                   u3_nul,
                   u3n_slam_on(u3k(raq),
                               u3nc(u3k(_puq(vex)),
                                    u3k(puq_yit))),
                   quq_yit);
      }
      u3z(yit);
      return ret;
    }
  }

  u3_noun
 u3we_comp_fun(u3_noun cor)
  {
    u3_noun van, raq, vex, sab;

    if ( (c3n == u3r_mean(cor, {u3x_sam_2, &vex},
                               {u3x_sam_3, &sab},
                               {u3x_con, &van})) ||
         (u3_none == (raq = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_comp_fun(raq, vex, sab);
    }
  }

/* easy
*/
  static u3_noun
  _cqe_easy_fun(u3_noun huf,
                u3_noun tub)
  {
    u3_noun p_tub, q_tub;

    u3x_cell(tub, &p_tub, &q_tub);
    return u3nq(u3k(p_tub),
                u3_nul,
                u3k(huf),
                u3k(tub));
  }

  u3_noun
  u3we_easy_fun(u3_noun cor)
  {
    u3_noun van, huf, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (u3_none == (huf = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_easy_fun(huf, tub);
    }
  }

/* glue
*/
  static u3_noun
  _cqe_glue_fun(u3_noun bus,
                u3_noun vex,
                u3_noun sab)
  {
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);
    if ( c3n == u3du(q_vex) ) {
      return u3k(vex);
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun puq_vex, quq_vex;
      u3_noun yit, yur;
      u3_noun p_yit, q_yit;
      u3_noun ret;

      u3x_cell(uq_vex, &puq_vex, &quq_vex);
      yit = u3n_slam_on(u3k(bus), u3k(quq_vex));

      u3x_cell(yit, &p_yit, &q_yit);
      yur = _last(_p(vex), p_yit);

      if ( c3n == u3du(q_yit) ) {
        ret = u3nc(yur, u3_nul);
      }
      else {
        u3_noun uq_yit = u3t(q_yit);
        u3_noun puq_yit, quq_yit;
        u3_noun wam, p_wam, q_wam, goy;

        u3x_cell(uq_yit, &puq_yit, &quq_yit);
        wam = u3n_slam_on(u3k(sab), u3k(quq_yit));

        u3x_cell(wam, &p_wam, &q_wam);
        goy = _last(yur, p_wam);
        u3z(yur);

        if ( c3n == u3du(q_wam) ) {
          ret = u3nc(goy, u3_nul);
        } else {
          u3_noun uq_wam = u3t(q_wam);
          u3_noun puq_wam, quq_wam;

          u3x_cell(uq_wam, &puq_wam, &quq_wam);
          ret = u3nq(goy,
                     u3_nul,
                     u3nc(u3k(_puq(vex)),
                          u3k(puq_wam)),
                     u3k(quq_wam));
        }
        u3z(wam);
      }
      u3z(yit);
      return ret;
    }
  }

  u3_noun
 u3we_glue_fun(u3_noun cor)
  {
    u3_noun van, bus, vex, sab;

    if ( (c3n == u3r_mean(cor, {u3x_sam_2, &vex},
                                {u3x_sam_3, &sab},
                                {u3x_con, &van})) ||
         (u3_none == (bus = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_glue_fun(bus, vex, sab);
    }
  }

/* here
*/
  static u3_noun
  _cqe_here_fun(u3_noun hez,
                u3_noun sef,
                u3_noun tub)
  {
    u3_noun vex = u3n_slam_on(u3k(sef), u3k(tub));
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);

    if ( c3n == u3du(q_vex) ) {
      return vex;
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun p_tub, q_tub;
      u3_noun puq_vex, quq_vex, pquq_vex;
      u3_noun gud, wag;
      u3_noun ret;

      u3x_cell(tub, &p_tub, &q_tub);
      u3x_cell(uq_vex, &puq_vex, &quq_vex);
      u3x_cell(quq_vex, &pquq_vex, 0);
      gud = u3nc(
                  u3nc(u3k(p_tub),
                               u3k(pquq_vex)),
                  u3k(puq_vex));
      
      u3k(p_vex);
      u3k(quq_vex);
      wag = u3n_slam_on(u3k(hez), gud);
      ret = u3nq(p_vex,
                 u3_nul,
                 wag,
                 quq_vex);

      u3z(vex);
      return ret;
    }
  }

  u3_noun
 u3we_here_fun(u3_noun cor)
  {
    u3_noun van, hez, sef, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (c3n == u3r_mean(van, {u3x_sam_2, &hez}, {u3x_sam_3, &sef})) )
    {
      return u3m_bail(c3__fail);
    }
    else {
      return _cqe_here_fun(hez, sef, tub);
    }
  }

/* just
*/
  u3_noun
  u3qe_just_fun(u3_noun daf,
                u3_noun tub)
  {
    u3_noun p_tub, q_tub;

    u3x_cell(tub, &p_tub, &q_tub);

    if ( c3n == u3du(q_tub) ) {
      return _fail(tub);
    }
    else {
      u3_noun iq_tub = u3h(q_tub);

      if ( c3y == u3r_sing(daf, iq_tub) ) {
        return _next(tub);
      }
      else return _fail(tub);
    }
  }
  u3_noun
 u3we_just_fun(u3_noun cor)
  {
    u3_noun van, daf, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (u3_none == (daf = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return u3qe_just_fun(daf, tub);
    }
  }

/* mask
*/
  u3_noun
  u3qe_mask_fun(u3_noun bud,
                u3_noun tub)
  {
    u3_noun p_tub, q_tub;

    u3x_cell(tub, &p_tub, &q_tub);

    if ( c3n == u3du(q_tub) ) {
      return _fail(tub);
    }
    else {
      u3_noun iq_tub = u3h(q_tub);

      while ( c3y == u3du(bud) ) {
        if ( c3y == u3r_sing(u3h(bud), iq_tub) ) {
          return _next(tub);
        }
        bud = u3t(bud);
      }
      return _fail(tub);
    }
  }
  u3_noun
 u3we_mask_fun(u3_noun cor)
  {
    u3_noun van, bud, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (u3_none == (bud = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return u3qe_mask_fun(bud, tub);
    }
  }
/* pfix
*/
  u3_noun
  u3qe_pfix(u3_noun vex,
            u3_noun sab)
  {
    u3_noun q_vex;

    q_vex = u3t(vex);
    if ( c3n == u3du(q_vex) ) {
      return u3k(vex);
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun quq_vex;
      u3_noun yit, p_yit, q_yit;
      u3_noun ret;

      quq_vex = u3t(uq_vex);

      yit = u3n_slam_on(u3k(sab), u3k(quq_vex));

      u3x_cell(yit, &p_yit, &q_yit);
      ret = u3nc(_last(_p(vex), p_yit),
                 u3k(q_yit));

      u3z(yit);
      return ret;
    }
  }
  u3_noun
  u3we_pfix(u3_noun cor)
  {
    u3_noun vex, sab;

    vex = u3h(u3h(u3t(cor)));
    sab = u3t(u3h(u3t(cor)));
    return u3qe_pfix(vex, sab);
  }

/* plug
*/
  u3_noun
  u3qe_plug(u3_noun vex,
            u3_noun sab)
  {
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);
    if ( c3n == u3du(q_vex) ) {
      return u3k(vex);
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun puq_vex, quq_vex;
      u3_noun yit, yur;
      u3_noun p_yit, q_yit;
      u3_noun ret;

      u3x_cell(uq_vex, &puq_vex, &quq_vex);
      yit = u3n_slam_on(u3k(sab), u3k(quq_vex));

      u3x_cell(yit, &p_yit, &q_yit);
      yur = _last(_p(vex), p_yit);

      if ( c3n == u3du(q_yit) ) {
        ret = u3nc(yur, u3k(q_yit));
      }
      else {
        u3_noun uq_yit = u3t(q_yit);
        u3_noun puq_yit, quq_yit;

        u3x_cell(uq_yit, &puq_yit, &quq_yit);
        ret = u3nq(yur,
                   u3_nul,
                   u3nc(u3k(_puq(vex)),
                        u3k(puq_yit)),
                   u3k(quq_yit));
      }
      u3z(yit);
      return ret;
    }
  }
  u3_noun
  u3we_plug(u3_noun cor)
  {
    u3_noun vex, sab;

    vex = u3h(u3h(u3t(cor)));
    sab = u3t(u3h(u3t(cor)));
    return u3qe_plug(vex, sab);
  }

/* pose
*/
  u3_noun
  u3qe_pose(u3_noun vex,
            u3_noun sab)
  {
    u3_noun q_vex;

    q_vex = u3t(vex);
    if ( c3y == u3du(q_vex) ) {
      return u3k(vex);
    } else {
      u3_noun roq = u3n_kick_on(u3k(sab));
      u3_noun p_roq, q_roq;
      u3_noun ret;

      u3x_cell(roq, &p_roq, &q_roq);
      ret = u3nc(_last(_p(vex), p_roq),
                 u3k(q_roq));

      u3z(roq);
      return ret;
    }
  }
  u3_noun
  u3we_pose(u3_noun cor)
  {
    u3_noun vex, sab;

    vex = u3h(u3h(u3t(cor)));
    sab = u3t(u3h(u3t(cor)));
    return u3qe_pose(vex, sab);
  }

/* sfix
*/
  u3_noun
  u3qe_sfix(u3_noun vex,
            u3_noun sab)
  {
    u3_noun q_vex;

    q_vex = u3t(vex);
    if ( c3n == u3du(q_vex) ) {
      return u3k(vex);
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun quq_vex;
      u3_noun yit, p_yit, q_yit, yur;
      u3_noun ret;

      quq_vex = u3t(uq_vex);

      yit = u3n_slam_on(u3k(sab), u3k(quq_vex));

      u3x_cell(yit, &p_yit, &q_yit);
      yur = _last(_p(vex), p_yit);

      if ( c3n == u3du(q_yit) ) {
        ret = u3nc(yur, u3_nul);
      }
      else {
        u3_noun uq_yit = u3t(q_yit);
        u3_noun puq_yit, quq_yit;

        u3x_cell(uq_yit, &puq_yit, &quq_yit);

        ret = u3nq(yur,
                   u3_nul,
                   u3k(_puq(vex)),
                   u3k(quq_yit));
      }
      u3z(yit);
      return ret;
    }
  }
  u3_noun
  u3we_sfix(u3_noun cor)
  {
    u3_noun vex, sab;

    vex = u3h(u3h(u3t(cor)));
    sab = u3t(u3h(u3t(cor)));
    return u3qe_sfix(vex, sab);
  }

/* shim
*/
  u3_noun
  u3qe_shim_fun(u3_noun zep,
                u3_noun tub)
  {
    u3_noun p_tub, q_tub;

    u3x_cell(tub, &p_tub, &q_tub);

    if ( c3n == u3du(q_tub) ) {
      return _fail(tub);
    }
    else {
      u3_noun p_zep, q_zep;
      u3_noun iq_tub = u3h(q_tub);

      u3x_cell(zep, &p_zep, &q_zep);
      if ( _(u3a_is_cat(p_zep)) &&
           _(u3a_is_cat(q_zep)) &&
           _(u3a_is_cat(iq_tub)) )
      {
        if ( (iq_tub >= p_zep) && (iq_tub <= q_zep) ) {
          return _next(tub);
        }
        else return _fail(tub);
      }
      else {
        return u3m_bail(c3__fail);
      }
    }
  }
  u3_noun
 u3we_shim_fun(u3_noun cor)
  {
    u3_noun van, zep, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (u3_none == (zep = u3r_at(u3x_sam, van))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return u3qe_shim_fun(zep, tub);
    }
  }

/* stag
*/
  static u3_noun
  _cqe_stag_fun(u3_noun gob,
                u3_noun sef,
                u3_noun tub)
  {
    u3_noun vex = u3n_slam_on(u3k(sef), u3k(tub));
    u3_noun p_vex, q_vex;

    u3x_cell(vex, &p_vex, &q_vex);

    if ( c3n == u3du(q_vex) ) {
      return vex;
    }
    else {
      u3_noun uq_vex = u3t(q_vex);
      u3_noun puq_vex, quq_vex;
      u3_noun wag;
      u3_noun ret;

      u3x_cell(uq_vex, &puq_vex, &quq_vex);
      wag = u3nc(u3k(gob), u3k(puq_vex));
      ret = u3nq(u3k(p_vex),
                 u3_nul,
                 wag,
                 u3k(quq_vex));

      u3z(vex);
      return ret;
    }
  }

  u3_noun
 u3we_stag_fun(u3_noun cor)
  {
    u3_noun van, gob, sef, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (c3n == u3r_mean(van, {u3x_sam_2, &gob}, {u3x_sam_3, &sef})) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_stag_fun(gob, sef, tub);
    }
  }

/* stew
*/
  static u3_noun
  _stew_wor(u3_noun ort,
            u3_noun wan)
  {
    if ( !_(u3a_is_cat(ort)) ) {
      return u3m_bail(c3__fail);
    }
    else {
      if ( c3n == u3du(wan) ) {
        if ( !_(u3a_is_cat(wan)) ) {
          return u3m_bail(c3__fail);
        }
        else return (ort < wan) ? c3y : c3n;
      }
      else {
        u3_noun h_wan = u3h(wan);

        if ( !_(u3a_is_cat(h_wan)) ) {
          return u3m_bail(c3__fail);
        }
        else return (ort < h_wan) ? c3y : c3n;
      }
    }
  }

  static u3_noun
  _cqe_stew_fun(u3_noun hel,
                u3_noun tub)
  {
    u3_noun p_tub, q_tub;

    u3x_cell(tub, &p_tub, &q_tub);
    if ( c3n == u3du(q_tub) ) {
      return _fail(tub);
    }
    else {
      u3_noun iq_tub = u3h(q_tub);

      if ( !_(u3a_is_cat(iq_tub)) ) {
        return u3m_bail(c3__fail);
      }
      else while ( 1 ) {
        if ( c3n == u3du(hel) ) {
          return _fail(tub);
        }
        else {
          u3_noun n_hel, l_hel, r_hel;
          u3_noun pn_hel, qn_hel;
          c3_o    bit_o;

          u3x_trel(hel, &n_hel, &l_hel, &r_hel);
          u3x_cell(n_hel, &pn_hel, &qn_hel);

          if ( (c3n == u3du(pn_hel)) ) {
            bit_o = __((iq_tub == pn_hel));
          }
          else {
            u3_noun hpn_hel = u3h(pn_hel);
            u3_noun tpn_hel = u3t(pn_hel);

            if ( !_(u3a_is_cat(hpn_hel)) ||
                 !_(u3a_is_cat(tpn_hel)) ) {
              return _fail(tub);
            }
            else bit_o = __((iq_tub >= hpn_hel) && (iq_tub <= tpn_hel));
          }

          if ( c3y == bit_o ) {
            return u3n_slam_on(u3k(qn_hel), u3k(tub));
          } else {
            if ( c3y == _stew_wor(iq_tub, pn_hel) ) {
              hel = l_hel;
            }
            else hel = r_hel;
          }
        }
      }
    }
  }
 u3_noun
 u3we_stew_fun(u3_noun cor)
  {
    u3_noun con, hel, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &con})) ||
         (u3_none == (hel = u3r_at(2, con))) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_stew_fun(hel, tub);
    }
  }

/* _stir_pair(): stack frame recording intermediate parse results
*/
  typedef struct {
    u3_noun har;  //  hair, p_vex
    u3_noun res;  //  parse-result, puq_vex
  } _stir_pair;

  typedef struct {
    u3_noun lo, hi;
    c3_t masked;
    c3_d bits[4];
  } _stir_chars;

  static c3_t
  _stir_chars_init(_stir_chars* set, const u3j_harm* arm, u3_noun gate)
  {
    if ( !arm || (arm->fun_f != u3we_just_fun && arm->fun_f != u3we_shim_fun &&
                  arm->fun_f != u3we_mask_fun) ) return 0;
    u3_weak spec = u3r_at(u3x_con_sam, gate);
    if ( spec == u3_none ) return 0;
    set->masked = arm->fun_f == u3we_mask_fun;
    if ( set->masked ) {
      set->lo = 0; set->hi = 255;
      memset(set->bits, 0, sizeof(set->bits));
      for ( c3_w i = 0; c3y == u3du(spec); ++i, spec = u3t(spec) ) {
        u3_noun ch = u3h(spec);
        if ( i == 256 || ch > 255 ) return 0;
        set->bits[ch >> 6] |= UINT64_C(1) << (ch & 63);
      }
      return 1;
    }
    if ( arm->fun_f == u3we_just_fun ) set->lo = set->hi = spec;
    else if ( c3n == u3r_cell(spec, &set->lo, &set->hi) ) return 0;
    return c3y == u3a_is_cat(set->lo) && c3y == u3a_is_cat(set->hi);
  }

  static c3_t
  _stir_accept(const _stir_chars* set, u3_noun ch)
  {
    return ch >= set->lo && ch <= set->hi &&
           (!set->masked || (set->bits[ch >> 6] & (UINT64_C(1) << (ch & 63))));
  }

#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
// Both sample edits must be defined, including the deferred right call.
static c3_t
_choice_parts(u3_noun gate, u3_noun* left, u3_noun* right)
{
  u3_noun tail;
  if ( c3n == u3r_cell(u3t(u3t(gate)), left, &tail) || c3n == u3du(tail) ) return 0;
  *right = u3h(tail);
  return c3y == u3du(*left) && c3y == u3du(u3t(*left)) &&
         c3y == u3du(*right) && c3y == u3du(u3t(*right));
}

static u3_funk
_choice_join(const u3j_site* site)
{
  if ( site->loc == u3_none || site->jet_o != c3y || !site->ham_u ) return NULL;
  u3_funk join = site->ham_u->fun_f;
  return (join == u3we_pose || join == u3we_plug ||
          join == u3we_pfix || join == u3we_sfix) ? join : NULL;
}

static c3_t
_choice_active(u3_noun gate, const u3n_prog* prog, u3_funk join)
{
  const u3j_site* sites = prog->cal_u.sit_u;
  u3_weak lib = u3r_at(prog->byc_u.entry_s, gate);
  return lib != u3_none && c3y == u3du(lib) &&
         u3n_literal_driver(lib, sites + 2, sites, join) != u3_none;
}

// Only a one-character success or a failure at the starting position can
// cross a choice. Other bytes, actions and effects run in parser order.
// https://doi.org/10.1145/3314221.3314625
typedef struct { c3_d hit[4], miss[4]; } _stir_choices;

static _stir_choices
_stir_classify(u3_noun gate, const u3j_harm* arm, const u3n_prog* prog, c3_w* budget)
{
  _stir_choices out = {0};
  if ( !*budget ) return out;
  --*budget;
  if ( !prog && !arm ) prog = u3n_choice_program(u3h(gate));
  if ( arm ) {
    _stir_chars leaf;
    if ( _stir_chars_init(&leaf, arm, gate) ) {
      for ( c3_w i = 0; i < 4; ++i ) {
        c3_w start = 64 * i;
        if ( leaf.masked ) out.hit[i] = leaf.bits[i];
        else if ( leaf.lo <= leaf.hi && leaf.lo < start + 64 && leaf.hi >= start ) {
          c3_w lo = c3_max(start, leaf.lo) - start;
          c3_w hi = c3_min(start + 63, leaf.hi) - start;
          out.hit[i] = (UINT64_MAX << lo) & (UINT64_MAX >> (63 - hi));
        }
        out.miss[i] = ~out.hit[i];
      }
    }
    return out;
  }
  if ( !prog || prog->byc_u.entry_s < 7 || prog->cal_u.len_w != 3 ) return out;
  u3_noun left, right;
  const u3j_site* sites = prog->cal_u.sit_u;
  u3_funk join = _choice_join(sites);
  if ( join ) {
    if ( !_choice_active(gate, prog, join) ) return out;
  }
  else if ( !u3n_choice_after_miss(gate, prog) ) return out;
  // Looking up a program can unify the other child through shared structure.
  if ( !_choice_parts(gate, &left, &right) ) return out;
  u3k(left); u3k(right);
  arm = u3j_site_gate_driver(sites + 1, left);
  const u3n_prog* child = arm ? NULL : u3j_gate_cached(left, &arm);
  if ( !child && !arm && sites[1].pog_p && sites[1].bat == u3h(left) &&
       c3y == u3j_site_unregistered(sites + 1) ) child = u3to(u3n_prog, sites[1].pog_p);
  _stir_choices l = _stir_classify(left, arm, child, budget);
  if ( join && join != u3we_pose ) memcpy(out.miss, l.miss, sizeof(l.miss));
  else {
    child = u3j_gate_cached(right, &arm);
    if ( !join && !child && !arm ) {
      const u3j_site* run = u3to(u3n_prog, sites->pog_p)->cal_u.sit_u + 4;
      arm = u3j_site_gate_driver(run, right);
      if ( !arm && run->pog_p && run->bat == u3h(right) && c3y == u3j_site_unregistered(run) )
        child = u3to(u3n_prog, run->pog_p);
    }
    _stir_choices r = _stir_classify(right, arm, child, budget);
    for ( c3_w i = 0; i < 4; ++i ) {
      out.hit[i] = l.miss[i] & r.hit[i];
      out.miss[i] = l.miss[i] & r.miss[i];
      if ( join == u3we_pose ) out.hit[i] |= l.hit[i];
    }
  }
  u3z(right); u3z(left);
  return out;
}

// A sequence rejects at its input when its left rule does. An ordered
// choice requires both rules to reject there. Maps and tags only run on
// success. Verify every constructor and driver used by a prediction.
// https://doi.org/10.1145/3314221.3314625
static c3_t
_choice_reject(u3_noun gate, u3_weak ch, const u3j_harm* arm,
               const u3n_prog* prog, c3_w* budget)
{
  if ( !*budget ) return 0;
  --*budget;
  if ( arm ) {
    _stir_chars set;
    if ( _stir_chars_init(&set, arm, gate) ) return ch == u3_none || !_stir_accept(&set, ch);
    if ( arm->fun_f != u3we_cold_fun && arm->fun_f != u3we_cook_fun &&
         arm->fun_f != u3we_stag_fun && arm->fun_f != u3we_here_fun ) return 0;
    u3_weak inner = u3r_at(u3x_con_sam_3, gate);
    if ( inner == u3_none || c3n == u3du(inner) || c3n == u3du(u3t(inner)) ) return 0;
    prog = u3j_gate_cached(inner, &arm);
    return _choice_reject(inner, ch, arm, prog, budget);
  }

  if ( !prog || prog->byc_u.entry_s < 7 || prog->cal_u.len_w != 3 ) return 0;
  u3_noun left, right;
  if ( !_choice_parts(gate, &left, &right) ) return 0;
  const u3j_site* sites = prog->cal_u.sit_u;
  u3_funk join = _choice_join(sites);
  if ( !join ) return 0;
  arm = u3j_site_gate_driver(sites + 1, left);
  const u3n_prog* child = arm ? NULL : u3j_gate_cached(left, &arm);
  if ( !_choice_reject(left, ch, arm, child, budget) ) return 0;
  if ( join == u3we_pose ) {
    child = u3j_gate_cached(right, &arm);
    if ( !_choice_reject(right, ch, arm, child, budget) ) return 0;
  }
  return _choice_active(gate, prog, join);
}

// Each rejected single-character alternative leaves the same position.
// Walk the remaining choices on the original nail. The first unknown
// parser gets that nail and can report a further position or an effect.
// See ordered choice in https://www.inf.puc-rio.br/~roberto/docs/peg.pdf
u3_weak
u3n_choice_try(u3_noun cor, const u3n_prog* prog)
{
  if ( !u3R->par_p || (u3C.wag_h & (u3o_debug_cpu | u3o_debug_ram | u3o_trace | u3o_verbose)) ||
       c3n == u3du(cor) || c3n == u3du(u3t(cor)) ) return u3_none;
  u3_noun nail = u3h(u3t(cor)), hair, tape, line, col;
  if ( c3n == u3r_cell(nail, &hair, &tape) || c3n == u3r_cell(hair, &line, &col) ||
       c3n == u3a_is_cat(line) || c3n == u3a_is_cat(col) ) return u3_none;
  u3_weak ch = c3y == u3du(tape) ? u3h(tape) : u3_none;
  if ( ch != u3_none && (c3n == u3a_is_cat(ch) || (ch == 10 ? line : col) == u3a_direct_max) )
    return u3_none;

  u3_noun gate = cor;
  for ( c3_w depth = 0; depth < 32; ++depth ) {
    u3_noun left, right;
    if ( !_choice_parts(gate, &left, &right) ) break;
    const u3j_site* sites = prog->cal_u.sit_u;
    const u3j_harm* arm = u3j_site_gate_driver(sites + 1, left);
    const u3n_prog* child = arm ? NULL : u3j_gate_cached(left, &arm);
    _stir_chars set;
    c3_t accept;
    if ( _stir_chars_init(&set, arm, left) ) {
      accept = ch != u3_none && _stir_accept(&set, ch);
    }
    else {
      c3_w budget = 8;
      if ( !_choice_reject(left, ch, arm, child, &budget) ) break;
      accept = 0;
    }
    u3_funk join = _choice_join(sites);
    if ( !join || !_choice_active(gate, prog, join) ) break;

    if ( gate == cor ) u3n_arm_effect();
    if ( accept ) {
      u3_noun edge = _next(nail);
      if ( join == u3we_pose ) return edge;

      // These three sequencers replace the right gate's sample with the
      // remaining input. Its preliminary edit to the original nail is dead.
      u3_noun result = (join == u3we_plug) ? u3qe_plug(edge, right)
                     : (join == u3we_pfix) ? u3qe_pfix(edge, right)
                                           : u3qe_sfix(edge, right);
      u3z(edge);
      return result;
    }
    if ( join != u3we_pose ) return _fail(nail);
    gate = right;
    const u3j_harm* leaf;
    prog = u3j_gate_cached(gate, &leaf);
    if ( !prog || prog->byc_u.entry_s < 7 || prog->cal_u.len_w != 3 ) {
      if ( _stir_chars_init(&set, leaf, gate) )
        return ch != u3_none && _stir_accept(&set, ch) ? _next(nail) : _fail(nail);
      break;
    }
  }

  if ( gate == cor ) return u3_none;
  u3k(hair);
  u3_noun edge = u3n_slam_on(u3k(gate), u3k(nail)), pos, unit;
  u3x_cell(edge, &pos, &unit);
  u3_noun far = _last(hair, pos);
  u3z(hair);
  if ( far == pos ) {
    u3z(far);
    return edge;
  }
  u3_noun result = u3nc(far, u3k(unit));
  u3z(edge);
  return result;
}
#endif

/* Scan a run of single-character parsers before folding their results.
** The last successful position is also the furthest. The intervening
** edges and positions never escape the repetition. For specialization
** of parser combinators, see https://doi.org/10.1145/3314221.3314625
*/
  static u3_weak
  _stir_run(const u3j_site* site, u3_noun tub, u3_noun rud, u3_noun raq)
  {
    _stir_chars set;
    u3_noun hair, tape, line, col;
    if ( !_stir_chars_init(&set, u3j_gate_driver(site), site->bat) ||
         c3n == u3r_cell(tub, &hair, &tape) || c3n == u3r_cell(hair, &line, &col) ||
         c3n == u3a_is_cat(line) || c3n == u3a_is_cat(col) ) return u3_none;

    size_t count = 0;
    u3_noun rest = tape;
    while ( c3y == u3du(rest) ) {
      u3_noun ch = u3h(rest);
      if ( c3n == u3a_is_cat(ch) ) return u3_none;
      if ( !_stir_accept(&set, ch) ) break;
      if ( 10 == ch ) { ++line; col = 1; } else ++col;
      if ( c3n == u3a_is_cat(line) || c3n == u3a_is_cat(col) ) return u3_none;
      ++count;
      rest = u3t(rest);
    }
    if ( !count ) return u3nq(u3k(hair), 0, u3k(rud), u3k(tub));

    // Preparing the reducer can unify interior pointers in the tape.
    // Keep both ends live and walk by the number of successful tokens.
    u3k(rest);
    u3k(tape);
    u3k(rud);
    u3j_site reducer;
    u3j_gate_prep(&reducer, u3k(raq));
    u3_noun result;
    if ( u3j_gate_returns_pair(&reducer) ) {
      if ( rud == rest ) {
        result = u3k(tape);
        u3z(rud);
      }
      else {
        u3_noun* tail = &result;
        for ( u3_noun t = tape; count--; t = u3t(t) ) {
          u3_noun* head;
          u3_noun* next;
          *tail = u3i_defcons(&head, &next);
          *head = u3h(t);
          tail = next;
        }
        *tail = rud;
      }
    }
    else {
      u3a_pile pile;
      u3a_pile_prep(&pile, sizeof(u3_noun), _Alignof(u3_noun));
      u3_noun* top;
      for ( u3_noun t = tape; count--; t = u3t(t) ) {
        top = u3a_push(&pile);
        *top = u3h(t);
      }
      result = rud;
      while ( c3n == u3a_pile_done(&pile) ) {
        result = u3j_gate_pair(&reducer, *top, result);
        top = u3a_pop(&pile);
      }
    }
    u3j_gate_lose(&reducer);
    u3z(tape);
    hair = u3nc(line, col);
    return u3nq(u3k(hair), 0, result, u3nc(hair, rest));
  }

/* Consume the prefix accepted by a mapped character parser. The mapping
** gate runs in input order. Only the last hair in this prefix contributes
** to the furthest position. Leave the next parse to the ordinary loop.
** https://arxiv.org/abs/2304.05276
*/
  static void
  _stir_mapped(const u3j_site* site, u3_noun* input, u3a_pile* pile)
  {
    const u3j_harm* arm = u3j_gate_driver(site);
    if ( !arm || arm->fun_f != u3we_cook_fun ) return;
    u3_noun map, inner, hair, tape, line, col;
    u3_weak pair = u3r_at(u3x_con_sam, site->bat);
    if ( pair == u3_none || c3n == u3r_cell(pair, &map, &inner) ||
         c3n == u3r_cell(*input, &hair, &tape) || c3n == u3r_cell(hair, &line, &col) ||
         c3n == u3a_is_cat(line) || c3n == u3a_is_cat(col) || c3n == u3du(tape) ) return;

    u3k(inner); u3k(map); u3k(tape);
    c3_d generation = u3j_registry_generation();
    _stir_chars set;
    if ( _stir_chars_init(&set, u3j_gate_fixed_driver(inner), inner) ) {
      _stir_pair* last = NULL;
      while ( c3y == u3du(tape) && generation == u3j_registry_generation() ) {
        u3_noun ch = u3h(tape);
        if ( !_stir_accept(&set, ch) ) break;
        if ( 10 == ch ) {
          if ( line == u3a_direct_max ) break;
          ++line; col = 1;
        }
        else {
          if ( col == u3a_direct_max ) break;
          ++col;
        }
        // The mapper can unify list links or register another parser.
        u3_noun next = u3k(u3t(tape));
        u3_noun value = u3n_slam_on(u3k(map), ch);
        last = u3a_push(pile);
        last->har = u3_none;
        last->res = value;
        u3z(tape); tape = next;
      }
      if ( last ) {
        hair = u3nc(line, col);
        last->har = u3k(hair);
        u3z(*input); *input = u3nc(hair, u3k(tape));
      }
    }
    u3z(tape); u3z(map); u3z(inner);
  }

#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
  static void
  _stir_prefix(const _stir_chars* set, c3_d generation, u3_noun* input, u3a_pile* pile)
  {
    u3_noun hair, tape, line, col;
    if ( c3n == u3r_cell(*input, &hair, &tape) || c3n == u3r_cell(hair, &line, &col) ||
         c3n == u3a_is_cat(line) || c3n == u3a_is_cat(col) ) return;
    _stir_pair* last = NULL;
    while ( c3y == u3du(tape) && generation == u3j_registry_generation() ) {
      u3_noun ch = u3h(tape);
      if ( !_stir_accept(set, ch) ) break;
      if ( ch == 10 ) {
        if ( line == u3a_direct_max ) break;
        ++line; col = 1;
      }
      else {
        if ( col == u3a_direct_max ) break;
        ++col;
      }
      last = u3a_push(pile);
      last->har = u3_none;
      last->res = ch;
      tape = u3t(tape);
    }
    if ( last ) {
      last->har = u3nc(line, col);
      u3_noun next = u3nc(u3k(last->har), u3k(tape));
      u3z(*input); *input = next;
    }
  }
#endif

/* stir
*/
  static u3_noun
  _cqe_stir_fun(u3_noun rud,
                u3_noun raq,
                u3_noun fel,
                u3_noun tub)
  {
    //  pil_u: stack control structure
    //  par_u: frame pointer
    //  wag:   initial accumulator (deconstructed)
    //
    u3a_pile    pil_u;
    _stir_pair* par_u;
    u3_noun     p_wag, puq_wag, quq_wag;

    u3a_pile_prep(&pil_u, sizeof(*par_u), __alignof__(*par_u));

    //  push incremental, successful [fel] parse results onto road stack
    //
    {
      u3_noun    vex, p_vex, q_vex, puq_vex, quq_vex;
      u3j_site fel_u;
      u3j_gate_prep(&fel_u, u3k(fel));
      u3_weak run = _stir_run(&fel_u, tub, rud, raq);
      if ( run != u3_none ) {
        u3j_gate_lose(&fel_u);
        return run;
      }

#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
      const u3n_prog* choices = NULL;
      if ( fel_u.loc == u3_none && fel_u.pog_p && u3R->par_p &&
           !(u3C.wag_h & (u3o_debug_cpu | u3o_debug_ram | u3o_trace | u3o_verbose)) ) {
        const u3n_prog* prog = u3to(u3n_prog, fel_u.pog_p);
        if ( prog->byc_u.entry_s >= 7 && prog->cal_u.len_w == 3 ) choices = prog;
      }
      _stir_chars chars = {.masked = 1, .hi = 255};
      c3_d generation = 0;
      c3_t ready = 0;
#endif
      u3k(tub);
      _stir_mapped(&fel_u, &tub, &pil_u);
      vex = u3j_gate_slam(&fel_u, u3k(tub));
      u3x_cell(vex, &p_vex, &q_vex);

      while ( u3_nul != q_vex ) {
        u3x_trel(q_vex, 0, &puq_vex, &quq_vex);

        par_u = u3a_push(&pil_u);
        par_u->har = u3k(p_vex);
        par_u->res = u3k(puq_vex);

        u3z(tub);
        tub = u3k(quq_vex);

        u3z(vex);
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
        if ( choices ) {
          c3_w budget = 48;
          generation = u3j_registry_generation();
          _stir_choices grams = _stir_classify(fel_u.bat, NULL, choices, &budget);
          memcpy(chars.bits, grams.hit, sizeof(chars.bits));
          // The position proof compares columns on the same line.
          chars.bits[0] &= ~(UINT64_C(1) << 10);
          ready = (chars.bits[0] | chars.bits[1] | chars.bits[2] | chars.bits[3]) != 0;
          choices = NULL;
        }
        if ( ready ) _stir_prefix(&chars, generation, &tub, &pil_u);
#endif
        vex = u3j_gate_slam(&fel_u, u3k(tub));
        u3x_cell(vex, &p_vex, &q_vex);
      }

      p_wag   = u3k(p_vex);
      puq_wag = u3k(rud);
      quq_wag = tub;

      u3z(vex);
      u3j_gate_lose(&fel_u);
    }

    //  unwind the stack, folding parse results into [wag] by way of [raq]
    //
    if ( c3n == u3a_pile_done(&pil_u) ) {
      u3j_site raq_u;
      u3j_gate_prep(&raq_u, u3k(raq));
      c3_t pair = u3j_gate_returns_pair(&raq_u);

      par_u = u3a_peek(&pil_u);
      while ( c3n == u3a_pile_done(&pil_u) ) {
        if ( par_u->har != u3_none ) p_wag = _last_k(par_u->har, p_wag);
        puq_wag = u3nc(par_u->res, puq_wag);
        if ( !pair ) puq_wag = u3j_gate_slam(&raq_u, puq_wag);
        par_u   = u3a_pop(&pil_u);
      }

      u3j_gate_lose(&raq_u);
    }

    return u3nq(p_wag, u3_nul, puq_wag, quq_wag);
  }

  u3_noun
  u3we_stir_fun(u3_noun cor)
  {
    u3_noun van, rud, raq, fel, tub;

    if ( (c3n == u3r_mean(cor, {u3x_sam, &tub}, {u3x_con, &van})) ||
         (c3n == u3r_mean(van, {u3x_sam_2, &rud},
                               {u3x_sam_6, &raq},
                               {u3x_sam_7, &fel})) )
    {
      return u3m_bail(c3__fail);
    } else {
      return _cqe_stir_fun(rud, raq, fel, tub);
    }
  }

  #undef _p
  #undef _q
  
