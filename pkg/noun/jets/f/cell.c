/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"


  static inline u3_noun
  _cell(u3_noun hed, u3_noun tal, u3_weak sample)
  {
    if ( c3__void == hed || c3__void == tal ) return c3__void;
    return sample == u3_none ? u3nt(c3__cell, u3k(hed), u3k(tal))
                             : u3nc(c3__cell, u3k(sample));
  }

  u3_noun
  u3qf_cell(u3_noun hed, u3_noun tal)
  {
    return _cell(hed, tal, u3_none);
  }

  u3_noun
  u3wf_cell(u3_noun cor)
  {
    u3_noun sample;
    if ( c3n == u3r_mean(cor, {u3x_sam, &sample}) || c3n == u3du(sample) ) {
      return u3m_bail(c3__fail);
    }
    return _cell(u3h(sample), u3t(sample), sample);
  }
