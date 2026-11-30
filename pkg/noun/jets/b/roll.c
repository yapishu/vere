/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

  static u3_noun
  _roll_step(u3j_site* site, u3_noun* list, u3_noun acc)
  {
    u3_noun cur = *list;
    acc = u3j_gate_pair(site, u3k(u3h(cur)), acc);
    *list = u3k(u3t(cur));
    u3z(cur);
    return acc;
  }

  u3_noun
  u3qb_roll(u3_noun a, u3_noun b)
  {
    u3_noun pro = u3k(u3x_at(u3x_sam_3, b));
    if ( u3_nul != a ) {
      u3j_site site;
      u3j_gate_prep(&site, u3k(b));
      u3k(a);
      // The first call resolves the reducer's actual arithmetic gates.
      pro = _roll_step(&site, &a, pro);
      if ( u3_nul != a ) {
        u3_weak packed = u3n_fold_digits(&site, pro, a);
        if ( packed != u3_none ) {
          u3z(pro); u3z(a);
          pro = packed;
        }
        else {
          while ( u3_nul != a ) pro = _roll_step(&site, &a, pro);
        }
      }
      u3j_gate_lose(&site);
    }
    return pro;
  }

  u3_noun
  u3wb_roll(u3_noun cor)
  {
    u3_noun a, b;

    a = u3h(u3h(u3t(cor)));
    b = u3t(u3h(u3t(cor)));
    return u3qb_roll(a, b);
  }

