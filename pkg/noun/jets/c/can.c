/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"


  /* _can_bytes(): write each field at its declared byte width.
  */
  static u3_atom
  _can_bytes(u3_noun cab, c3_w tot_w)
  {
    u3i_slab sab_u;
    u3i_slab_bare(&sab_u, 3, tot_w);
    sab_u.buf_w[sab_u.len_w - 1] = 0;

    c3_y* out_y = sab_u.buf_y;
    for ( ; u3_nul != cab; cab = u3t(cab) ) {
      u3_noun i_cab = u3h(cab);
      c3_w    wid_w = u3h(i_cab);
      u3_atom   dat = u3t(i_cab);
      c3_w    len_w;
      c3_w*   buf_w = u3r_word_buffer(&dat, &len_w);
      size_t  cop_i = c3_min((size_t)wid_w, (size_t)len_w * sizeof(c3_w));

      STATIC_ASSERT(c3_endian == c3_endian_little, "");
      memcpy(out_y, buf_w, cop_i);
      memset(out_y + cop_i, 0, wid_w - cop_i);
      out_y += wid_w;
    }
    return u3i_slab_mint_bytes(&sab_u);
  }

  u3_noun
  u3qc_can(u3_atom a,
           u3_noun b)
  {
    if ( !_(u3a_is_cat(a)) || (a >= u3a_word_bits) ) {
      return u3m_bail(c3__fail);
    }
    else {
      c3_g       a_g = a;
      c3_w     tot_w = 0;
      u3i_slab sab_u;

      /* Measure and validate the slab required.
      */
      {
        u3_noun cab = b;

        while ( 1 ) {
          u3_noun i_cab, pi_cab, qi_cab;

          if ( 0 == cab ) {
            break;
          }
          if ( c3n == u3du(cab) ) return u3m_bail(c3__fail);
          i_cab = u3h(cab);
          if ( c3n == u3du(i_cab) ) return u3m_bail(c3__fail);
          pi_cab = u3h(i_cab);
          qi_cab = u3t(i_cab);
          if ( c3n == u3a_is_cat(pi_cab) ) return u3m_bail(c3__fail);
          if ( c3n == u3ud(qi_cab) )  return u3m_bail(c3__fail);
          if ( (tot_w + pi_cab) < tot_w ) return u3m_bail(c3__fail);

          tot_w += pi_cab;
          cab = u3t(cab);
        }

        if ( 0 == tot_w ) {
          return 0;
        }

        if ( u3_nul == u3t(b) ) {
          u3_atom   dat = u3t(u3h(b));
          c3_w    len_w;
          c3_w*   buf_w = u3r_word_buffer(&dat, &len_w);
          c3_q    off_q = (c3_q)(len_w - 1) << u3a_word_bits_log;
          c3_q    end_q = (c3_q)tot_w << a_g;

          //  A field ending in its atom's last word can keep the atom
          //  if it includes every set bit in that word.
          //
          if ( (end_q <= off_q + u3a_word_bits) &&
               (end_q >= off_q + c3_bits_word(buf_w[len_w - 1])) ) {
            return u3k(dat);
          }
        }
        if ( (3 == a_g) && (tot_w <= u3C.wor_i * sizeof(c3_w)) ) {
          return _can_bytes(b, tot_w);
        }
        u3i_slab_init(&sab_u, a_g, tot_w);
      }

      /* Chop the list atoms in.
      */
      {
        u3_noun cab = b;
        c3_w    pos_w = 0;

        while ( 0 != cab ) {
          u3_noun i_cab = u3h(cab);
          u3_atom pi_cab = u3h(i_cab);
          u3_atom qi_cab = u3t(i_cab);

          u3r_chop(a_g, 0, pi_cab, pos_w, sab_u.buf_w, qi_cab);
          pos_w += pi_cab;
          cab = u3t(cab);
        }
      }

      return u3i_slab_mint(&sab_u);
    }
  }
  u3_noun
  u3wc_can(u3_noun cor)
  {
    u3_noun a, b;

    a = u3h(u3h(u3t(cor)));
    b = u3t(u3h(u3t(cor)));

    if ( (c3n == u3ud(a)) )
    {
      return u3m_bail(c3__fail);
    } else {
      return u3qc_can(a, b);
    }
  }

