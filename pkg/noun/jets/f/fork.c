/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"


  u3_noun
  u3qf_forq(u3_noun hoz,
            u3_noun bur)
  {
    if ( c3y == u3r_sing(hoz, bur) ) {
      return u3k(hoz);
    }
    else if ( c3__void == bur ) {
      return u3k(hoz);
    }
    else if ( c3__void == hoz ) {
      return u3k(bur);
    }
    else return u3kf_fork(u3nt(u3k(hoz), u3k(bur), u3_nul));
  }

  u3_noun
  u3kf_fork_set(u3_noun set)
  {
    if ( u3_nul == set ) {
      return c3__void;
    }
    else if ( (u3_nul == u3h(u3t(set))) && (u3_nul == u3t(u3t(set))) ) {
      u3_noun ret = u3k(u3h(set));

      u3z(set);
      return ret;
    }
    else {
      return u3nc(c3__fork, set);
    }
  }

  static c3_t
  _fork_nested(u3_noun typ)
  {
    return c3y == u3du(typ) && c3__fork == u3h(typ);
  }

  // A lone alternative is the result. A nested fork still normalizes its set.
  static u3_noun
  _fork_one(u3_noun typ)
  {
    return _fork_nested(typ) ? u3kf_fork_set(u3k(u3t(typ))) : u3k(typ);
  }

  static c3_t
  _fork_flat(u3_noun list)
  {
    while ( c3y == u3du(list) ) {
      u3_noun typ = u3h(list);
      if ( typ == c3__void || _fork_nested(typ) ) return 0;
      list = u3t(list);
    }
    return list == 0;
  }

  u3_noun
  u3qf_fork(u3_noun yed)
  {
    if ( yed ) {
      u3_noun a = u3h(yed), rest = u3t(yed);
      if ( !rest ) return _fork_one(a);
      if ( c3y == u3du(rest) && !u3t(rest) ) {
        u3_noun b = u3h(rest);
        if ( a == c3__void ) return _fork_one(b);
        if ( b == c3__void || a == b ) return _fork_one(a);
      }
      // Each bare alternative is a set key. Build their treap in one batch.
      else if ( _fork_flat(yed) ) {
        return u3kf_fork_set(u3qdi_gas(0, yed));
      }
    }

    u3_noun lez = u3_nul;

    while ( u3_nul != yed ) {
      u3_noun i_yed = u3h(yed);

      if ( c3__void != i_yed ) {
        if ( _fork_nested(i_yed) ) {
          lez = u3kdi_uni(lez, u3k(u3t(i_yed)));
        }
        else {
          lez = u3kdi_put(lez, u3k(i_yed));
        }
      }

      yed = u3t(yed);
    }

    return u3kf_fork_set(lez);
  }

  u3_noun
  u3wf_fork(u3_noun cor)
  {
    u3_noun yed;

    if ( c3n == u3r_mean(cor, {u3x_sam, &yed}) ) {
      return u3m_bail(c3__fail);
    } else {
      return u3qf_fork(yed);
    }
  }

  u3_noun
  u3kf_fork(u3_noun yed)
  {
    u3_noun ret = u3qf_fork(yed);

    u3z(yed);
    return ret;
  }
