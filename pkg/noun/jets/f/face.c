/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"


  static inline u3_noun
  _face(u3_noun sag, u3_noun tip, u3_weak sample)
  {
    if ( c3__void == tip ) return c3__void;
    return sample == u3_none ? u3nt(c3__face, u3k(sag), u3k(tip))
                             : u3nc(c3__face, u3k(sample));
  }

  u3_noun
  u3qf_face(u3_noun sag, u3_noun tip)
  {
    return _face(sag, tip, u3_none);
  }

  u3_noun
  u3wf_face(u3_noun cor)
  {
    u3_noun sample;
    if ( c3n == u3r_mean(cor, {u3x_sam, &sample}) || c3n == u3du(sample) ) {
      return u3m_bail(c3__fail);
    }
    return _face(u3h(sample), u3t(sample), sample);
  }
