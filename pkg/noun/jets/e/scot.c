/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

/* _etch_ship(): render +fein:ob as prefix/suffix pairs, MSB first.
*/
static u3_atom
_etch_ship(u3_atom ship)
{
  if ( ship < 256 ) {
    c3_y a_y, b_y, c_y;
    u3_po_to_suffix(ship, &a_y, &b_y, &c_y);
    return c3_s4('~', a_y, b_y, c_y);
  }

  u3_atom mor = u3qe_fein_ob(ship);
  c3_w    i_w = u3r_met(4, mor);
  //  Each group has six letters and a separator. The first starts with ~
  //  and every fourth boundary from the right has a second hyphen.
  c3_d  len_d = 7 * (c3_d)i_w + (i_w - 1) / 4;
  u3i_slab sab_u;
  u3i_slab_bare(&sab_u, 3, len_d);
  sab_u.buf_w[sab_u.len_w - 1] = 0;

  c3_y* out_y = sab_u.buf_y;
  *out_y++ = '~';
  while ( i_w ) {
    c3_s syl_s = u3r_short(--i_w, mor);
    u3_po_to_prefix(syl_s >> 8, out_y, out_y + 1, out_y + 2);
    u3_po_to_suffix(syl_s & 255, out_y + 3, out_y + 4, out_y + 5);
    out_y += 6;
    if ( i_w ) {
      *out_y++ = '-';
      if ( !(i_w & 3) ) {
        *out_y++ = '-';
      }
    }
  }
  u3z(mor);
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
  for ( c3_w j_w = 0; j_w < sab_u.len_w; j_w++ ) {
    c3_w wor_w = sab_u.buf_w[j_w];
    sab_u.buf_w[j_w] = (sizeof(c3_w) == 8) ? __builtin_bswap64(wor_w)
                                            : __builtin_bswap32(wor_w);
  }
#endif
  return u3i_slab_moot(&sab_u);
}

u3_atom
u3qe_scot(u3_atom a, u3_atom b)
{
  switch (a) {
    case c3__p:   return _etch_ship(b);
    case c3__tas: return u3k(b);
    case c3__ud:  return u3s_etch_ud(b);
    case c3__ux:  return u3s_etch_ux(b);
    case c3__uv:  return u3s_etch_uv(b);
    case c3__uw:  return u3s_etch_uw(b);
    default:      return u3_none;
  }
}

u3_noun
u3we_scot(u3_noun cor)
{
  u3_atom a, b;
  u3x_mean(cor, {u3x_sam_2, &a}, {u3x_sam_3, &b});
  return u3qe_scot(u3x_atom(a), u3x_atom(b));
}
