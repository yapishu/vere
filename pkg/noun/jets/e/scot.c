/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

static u3_atom
_moot_cord(u3i_slab* sab_u)
{
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
  for ( c3_w j_w = 0; j_w < sab_u->len_w; j_w++ ) {
    c3_w wor_w = sab_u->buf_w[j_w];
    sab_u->buf_w[j_w] = (sizeof(c3_w) == 8) ? __builtin_bswap64(wor_w)
                                            : __builtin_bswap32(wor_w);
  }
#endif
  return u3i_slab_moot(sab_u);
}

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
  return _moot_cord(&sab_u);
}

/* _text_point(): +teff and +taft accept shortest encodings through 21 bits,
** including surrogates. Only line feed is permitted below space.
*/
static c3_w
_text_point(u3_atom txt, c3_w pos_w, c3_w len_w, c3_h* out_h)
{
  c3_y led_y = u3r_byte(pos_w, txt);
  if ( led_y < 0x80 ) {
    *out_h = led_y;
    return (led_y >= 32 || led_y == 10);
  }
  if ( led_y < 0xc2 || led_y >= 0xf8 ) {
    return 0;
  }

  c3_w wid_w = led_y < 0xe0 ? 2 : led_y < 0xf0 ? 3 : 4;
  if ( wid_w > len_w - pos_w ) {
    return 0;
  }
  c3_h val_h = led_y & (0x7f >> wid_w);
  for ( c3_w j_w = 1; j_w < wid_w; j_w++ ) {
    c3_y byt_y = u3r_byte(pos_w + j_w, txt);
    if ( (byt_y & 0xc0) != 0x80 ) {
      return 0;
    }
    val_h = (val_h << 6) | (byt_y & 0x3f);
  }
  if ( (wid_w == 3 && val_h < 0x800) || (wid_w == 4 && val_h < 0x10000) ) {
    return 0;
  }
  *out_h = val_h;
  return wid_w;
}

/* _text_bytes(): measure or write the +wood spelling after the two tildes.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L4465-L4495
*/
static c3_d
_text_bytes(u3_atom txt, c3_w len_w, c3_y* out_y)
{
  c3_d off_d = 2;
  for ( c3_w i_w = 0; i_w < len_w; ) {
    c3_h val_h;
    c3_w wid_w = _text_point(txt, i_w, len_w, &val_h);
    if ( !wid_w ) {
      return 0;
    }
    i_w += wid_w;

    c3_y buf_y[8];
    c3_w siz_w = 1;
    if ( (val_h >= 'a' && val_h <= 'z') ||
         (val_h >= '0' && val_h <= '9') || val_h == '-' ) {
      buf_y[0] = val_h;
    }
    else if ( val_h == ' ' ) {
      buf_y[0] = '.';
    }
    else if ( val_h == '.' || val_h == '~' ) {
      buf_y[0] = '~';
      buf_y[1] = val_h;
      siz_w = 2;
    }
    else {
      c3_w hex_w = u3r_met(2, val_h);
      buf_y[0] = '~';
      buf_y[hex_w + 1] = '.';
      siz_w = hex_w + 2;
      while ( hex_w ) {
        buf_y[hex_w--] = "0123456789abcdef"[val_h & 15];
        val_h >>= 4;
      }
    }
    if ( out_y ) {
      memcpy(out_y + off_d, buf_y, siz_w);
    }
    off_d += siz_w;
  }
  return off_d;
}

static u3_weak
_etch_text(u3_atom txt)
{
  c3_w len_w = u3r_met(3, txt);
  c3_d siz_d = _text_bytes(txt, len_w, 0);
  if ( !siz_d ) {
    return u3_none;
  }
  u3i_slab sab_u;
  u3i_slab_bare(&sab_u, 3, siz_d);
  sab_u.buf_w[sab_u.len_w - 1] = 0;
  sab_u.buf_y[0] = sab_u.buf_y[1] = '~';
  _text_bytes(txt, len_w, sab_u.buf_y);
  return _moot_cord(&sab_u);
}

/* +rent memoizes the spelling. Keep heap atoms in the current road's
** temporary memo table so repeated path segments share their cord.
*/
static u3_weak
_scot_text(u3_atom txt)
{
  if ( !u3R->par_p || c3y == u3a_is_cat(txt) ) {
    return _etch_text(txt);
  }
  u3_noun key = u3z_key_2(c3_s4('s','c','o','t'), 't', txt);
  u3_weak pro = u3z_find(u3z_memo_toss, key);
  if ( u3_none == pro ) {
    pro = _etch_text(txt);
    if ( u3_none != pro ) {
      return u3z_save(u3z_memo_toss, key, pro);
    }
  }
  u3z(key);
  return pro;
}

u3_atom
u3qe_scot(u3_atom a, u3_atom b)
{
  switch (a) {
    case c3__p:   return _etch_ship(b);
    case 't':     return _scot_text(b);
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
