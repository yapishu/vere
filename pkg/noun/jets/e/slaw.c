/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

#include <ctype.h>

static inline u3_noun
_parse_ud(u3_noun a)
{
  u3_weak pro;

  if ( u3_none == (pro = u3s_sift_ud(u3x_atom(a))) ) {
    return u3_nul;
  }

  return u3nc(u3_nul, pro);
}

static
u3_noun get_syllable(c3_c** cur_ptr, c3_c* one, c3_c* two, c3_c* three) {
  if (islower((*cur_ptr)[0]) && islower((*cur_ptr)[1]) &&
      islower((*cur_ptr)[2])) {
    *one = (*cur_ptr)[0];
    *two = (*cur_ptr)[1];
    *three = (*cur_ptr)[2];
    (*cur_ptr) += 3;
    return c3y;
  } else {
    return c3n;
  }
}

static u3_noun
combine(u3_noun p, u3_noun q)
{
  if ( (c3y == u3a_is_atom(p)) || (c3y == u3a_is_atom(q)) ) {
    u3z(p), u3z(q);
    return 0;
  }

  u3_noun lef = u3qa_mul(256, u3t(q));
  u3_noun ret = u3nc(0, u3qa_add(u3t(p), lef));
  u3z(lef);
  u3z(p); u3z(q);

  return ret;
}

#define ENSURE_NOT_END()  do {                  \
    if (*cur == 0) {                            \
      u3a_free(c);                              \
      return u3_none;                           \
    }                                           \
  } while (0)

#define CONSUME(x)  do {                        \
    if (*cur != x) {                            \
      u3a_free(c);                              \
      return u3_none;                           \
    }                                           \
    cur++;                                      \
  } while (0)

#define TRY_GET_SYLLABLE(prefix)                                        \
  c3_c prefix##_one, prefix##_two, prefix##_three;                      \
  if (c3n == get_syllable(&cur, & prefix##_one, & prefix##_two, & prefix##_three)) { \
    u3a_free(c);                                                        \
    return u3_none;                                                     \
  }

u3_noun
_parse_p(u3_noun cor, u3_noun txt) {
  c3_c* c = u3a_string(txt);

  c3_c* cur = c;
  CONSUME('~');

  // We at least have a sig prefix. We're now going to parse tuples of three
  // lowercase letters. Our naming pattern for the pieces we read is [a b c d
  // ...] as we read them.
  TRY_GET_SYLLABLE(a);

  // There was only one syllable. If it's a valid suffix syllable, then
  // it's a galaxy. We don't even have to run this through the scrambler or
  // check for validity since its already a (unit @).
  if (*cur == 0) {
    u3a_free(c);
    return u3_po_find_suffix(a_one, a_two, a_three);
  }

  TRY_GET_SYLLABLE(b);

  // There were only two syllables. If they are a valid prefix and suffix, then
  // it's a star.
  if (*cur == 0) {
    u3_noun a_part = u3_po_find_prefix(a_one, a_two, a_three);
    u3_noun b_part = u3_po_find_suffix(b_one, b_two, b_three);
    u3_atom combined = combine(b_part, a_part);
    u3a_free(c);
    return combined;
  }

  // There must now be a - or it is invalid
  CONSUME('-');

  TRY_GET_SYLLABLE(c);

  ENSURE_NOT_END();

  TRY_GET_SYLLABLE(d);

  if (*cur == 0) {
    u3_noun a_part = u3_po_find_prefix(a_one, a_two, a_three);
    u3_noun b_part = u3_po_find_suffix(b_one, b_two, b_three);
    u3_noun c_part = u3_po_find_prefix(c_one, c_two, c_three);
    u3_noun d_part = u3_po_find_suffix(d_one, d_two, d_three);

    u3_noun m = combine(d_part, combine(c_part, combine(b_part, a_part)));
    u3a_free(c);

    if ( 0 == m ) {
      return 0;
    }

    u3_atom raw = u3k(u3t(m));
    u3z(m);

    u3_noun ob = u3j_cook("u3we_slaw_ob_p", u3k(cor), "ob");
    u3_noun hok = u3j_cook("u3we_slaw_fynd_p", ob, "fynd");
    return u3nc(0, u3n_slam_on(hok, raw));
  }

  // There must now be a - or it is invalid.
  CONSUME('-');

  // The next possible case is a "short" moon. (~ab-cd-ef)
  TRY_GET_SYLLABLE(e);

  ENSURE_NOT_END();

  TRY_GET_SYLLABLE(f);

  if (*cur == 0) {
    u3_noun a_part = u3_po_find_prefix(a_one, a_two, a_three);
    u3_noun b_part = u3_po_find_suffix(b_one, b_two, b_three);
    u3_noun c_part = u3_po_find_prefix(c_one, c_two, c_three);
    u3_noun d_part = u3_po_find_suffix(d_one, d_two, d_three);
    u3_noun e_part = u3_po_find_prefix(e_one, e_two, e_three);
    u3_noun f_part = u3_po_find_suffix(f_one, f_two, f_three);

    u3_noun m = combine(f_part, combine(e_part, combine(d_part,
                combine(c_part, combine(b_part, a_part)))));
    u3a_free(c);

    if ( 0 == m ) {
      return 0;
    }

    u3_atom raw = u3k(u3t(m));
    u3z(m);
    u3_noun ob = u3j_cook("u3we_slaw_ob_p", u3k(cor), "ob");
    u3_noun hok = u3j_cook("u3we_slaw_fynd_p", ob, "fynd");
    return u3nc(0, u3n_slam_on(hok, raw));
  }

  // There must now be a - or it is invalid.
  CONSUME('-');

  // The next possible case is a "long" moon. (~ab-cd-ef-gh)
  TRY_GET_SYLLABLE(g);

  ENSURE_NOT_END();

  TRY_GET_SYLLABLE(h);

  if (*cur == 0) {
    u3_noun a_part = u3_po_find_prefix(a_one, a_two, a_three);
    u3_noun b_part = u3_po_find_suffix(b_one, b_two, b_three);
    u3_noun c_part = u3_po_find_prefix(c_one, c_two, c_three);
    u3_noun d_part = u3_po_find_suffix(d_one, d_two, d_three);
    u3_noun e_part = u3_po_find_prefix(e_one, e_two, e_three);
    u3_noun f_part = u3_po_find_suffix(f_one, f_two, f_three);
    u3_noun g_part = u3_po_find_prefix(g_one, g_two, g_three);
    u3_noun h_part = u3_po_find_suffix(h_one, h_two, h_three);

    u3_noun m = combine(h_part, combine(g_part, combine(f_part,
                combine(e_part, combine(d_part, combine(c_part,
                combine(b_part, a_part)))))));
    u3a_free(c);

    if ( 0 == m ) {
      return 0;
    }

    u3_atom raw = u3k(u3t(m));
    u3z(m);
    u3_noun ob = u3j_cook("u3we_slaw_ob_p", u3k(cor), "ob");
    u3_noun hok = u3j_cook("u3we_slaw_fynd_p", ob, "fynd");
    return u3nc(0, u3n_slam_on(hok, raw));
  }

  // At this point, the only thing it could be is a long comet, of the form
  // ~ab-cd-ef-gh--ij-kl-mn-op

  CONSUME('-');
  CONSUME('-');

  TRY_GET_SYLLABLE(i);
  ENSURE_NOT_END();
  TRY_GET_SYLLABLE(j);
  CONSUME('-');
  TRY_GET_SYLLABLE(k);
  ENSURE_NOT_END();
  TRY_GET_SYLLABLE(l);
  CONSUME('-');
  TRY_GET_SYLLABLE(m);
  ENSURE_NOT_END();
  TRY_GET_SYLLABLE(n);
  CONSUME('-');
  TRY_GET_SYLLABLE(o);
  ENSURE_NOT_END();
  TRY_GET_SYLLABLE(p);

  if (*cur != 0) {
    // We've parsed all of a comet shape, and there's still more in the
    // string. Bail back to the interpreter.
    u3a_free(c);
    return u3_none;
  }

  // We have a long comet. Time to jam it all together. We rely on combine()
  // for the error checking and we don't have to scramble comet names.
  u3_noun a_part = u3_po_find_prefix(a_one, a_two, a_three);
  u3_noun b_part = u3_po_find_suffix(b_one, b_two, b_three);
  u3_noun c_part = u3_po_find_prefix(c_one, c_two, c_three);
  u3_noun d_part = u3_po_find_suffix(d_one, d_two, d_three);
  u3_noun e_part = u3_po_find_prefix(e_one, e_two, e_three);
  u3_noun f_part = u3_po_find_suffix(f_one, f_two, f_three);
  u3_noun g_part = u3_po_find_prefix(g_one, g_two, g_three);
  u3_noun h_part = u3_po_find_suffix(h_one, h_two, h_three);
  u3_noun i_part = u3_po_find_prefix(i_one, i_two, i_three);
  u3_noun j_part = u3_po_find_suffix(j_one, j_two, j_three);
  u3_noun k_part = u3_po_find_prefix(k_one, k_two, k_three);
  u3_noun l_part = u3_po_find_suffix(l_one, l_two, l_three);
  u3_noun m_part = u3_po_find_prefix(m_one, m_two, m_three);
  u3_noun n_part = u3_po_find_suffix(n_one, n_two, n_three);
  u3_noun o_part = u3_po_find_prefix(o_one, o_two, o_three);
  u3_noun p_part = u3_po_find_suffix(p_one, p_two, p_three);

  u3a_free(c);

  return combine(p_part, combine(o_part, combine(n_part, combine(m_part,
         combine(l_part, combine(k_part, combine(j_part, combine(i_part,
         combine(h_part, combine(g_part, combine(f_part, combine(e_part,
         combine(d_part, combine(c_part, combine(b_part, a_part)))))))))))))));
}

#define PARSE_NONZERO_NUMBER(numname)               \
  u3_noun numname = 0;                                 \
  do {                                              \
    if (cur[0] > '9' || cur[0] < '1') {             \
      u3a_free(c);                                  \
      return u3_none;                               \
    }                                               \
    numname = cur[0] - '0';                         \
    cur++;                                          \
    while (isdigit(cur[0])) {                       \
      numname = u3ka_mul(numname, 10);              \
      numname = u3ka_add(numname, cur[0] - '0');    \
      cur++;                                        \
    }                                               \
  } while (0)

#define PARSE_INCLUDING_ZERO_NUMBER(numname)        \
  c3_w numname = 0;                                 \
  do {                                              \
    if (cur[0] > '9' || cur[0] < '0') {             \
      u3a_free(c);                                  \
      return u3_none;                               \
    }                                               \
    numname = cur[0] - '0';                         \
    cur++;                                          \
    while (isdigit(cur[0])) {                       \
      numname = u3ka_mul(numname, 10);              \
      numname = u3ka_add(numname, cur[0] - '0');    \
      cur++;                                        \
    }                                               \
  } while (0)

#define PARSE_HEX_DIGIT(out)                        \
  do {                                              \
    if (cur[0] >= '0' && cur[0] <= '9') {           \
      out = cur[0] - '0';                           \
    } else if (cur[0] >= 'a' && cur[0] <= 'f') {    \
      out = 10 + cur[0] - 'a';                      \
    } else {                                        \
      u3a_free(c);                                  \
      u3z(list);                                    \
      u3z(year);                                    \
      u3z(day);                                     \
      u3z(hour);                                    \
      u3z(minute);                                  \
      u3z(second);                                  \
      return u3_none;                               \
    }                                               \
    cur++;                                          \
  } while(0)


u3_noun
_parse_da(u3_noun cor, u3_noun txt) {
  c3_c* c = u3a_string(txt);

  c3_c* cur = c;
  CONSUME('~');

  // Parse out an arbitrary year number. Starts with a nonzero digit followed
  // by a series of any digits.
  PARSE_NONZERO_NUMBER(year);
  //  Beyond that point we hold refcounted references to more and more nouns,
  //  so we can't use helper macros
  //
  // Parse the optional negative sign for BC dates.
  u3_noun bc = c3y;
  if (cur[0] == '-') {
    bc = c3n;
    cur++;
  }

  // CONSUME('.');
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    return u3_none;
  }
  cur++;

  // Parse out a two digit month (mot:ag). Either a single digit 1-9 or 1[012].
  c3_y month;
  if (cur[0] == '1') {
    if (cur[1] <= '2' && cur[1] >= '0') {
      // This is a two number month.
      month = 10 + cur[1] - '0';
      cur += 2;
    } else {
      // This is January.
      month = 1;
      cur++;
    }
  } else if (cur[0] <= '9' && cur[0] >= '2') {
    month = cur[0] - '0';
    cur++;
  } else {
    u3a_free(c);
    u3z(year);
    return u3_none;
  }

  // CONSUME('.');
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    return u3_none;
  }
  cur++;

  // Parse out a two digit day (dip:ag). This number can be really big, so we
  // can track number of days since September 1993.
  // PARSE_NONZERO_NUMBER(day);
  u3_noun day = 0;
  if (cur[0] > '9' || cur[0] < '1') {
    u3a_free(c);
    u3z(year);
    return u3_none;
  }
  day = cur[0] - '0';
  cur++;
  while (isdigit(cur[0])) {
    day = u3ka_mul(day, 10);
    day = u3ka_add(day, cur[0] - '0');
    cur++;
  }

  if (cur[0] == 0) {
    u3a_free(c);
    u3_noun hok = u3j_cook("u3we_slaw_parse_da", u3k(cor), "year");
    u3_noun res = u3n_slam_on(hok,
                              u3nt(u3nc(bc, year), month,
                                   u3nc(day, u3nq(0, 0, 0, 0))));
    return u3nc(0, res);
  }

  // CONSUME('.');
  // CONSUME('.');
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    u3z(day);
    return u3_none;
  }
  cur++;
  if (*cur != '.') {
    u3a_free(c);
    u3z(day);
    u3z(year);
    return u3_none;
  }
  cur++;

  // PARSE_INCLUDING_ZERO_NUMBER(hour);
  u3_noun hour = 0;
  if (cur[0] > '9' || cur[0] < '0') {
    u3z(year);
    u3z(day);
    u3a_free(c);
    return u3_none;
  }
  hour = cur[0] - '0';
  cur++;
  while (isdigit(cur[0])) {
    hour = u3ka_mul(hour, 10);
    hour = u3ka_add(hour, cur[0] - '0');
    cur++;
  }

  // CONSUME('.');
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    u3z(day);
    u3z(hour);
    return u3_none;
  }
  cur++;

  // PARSE_INCLUDING_ZERO_NUMBER(minute);
  u3_noun minute = 0;
  if (cur[0] > '9' || cur[0] < '0') {
    u3z(year);
    u3z(day);
    u3z(hour);
    u3a_free(c);
    return u3_none;
  }
  minute = cur[0] - '0';
  cur++;
  while (isdigit(cur[0])) {
    minute = u3ka_mul(minute, 10);
    minute = u3ka_add(minute, cur[0] - '0');
    cur++;
  }

  // CONSUME('.');
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    u3z(day);
    u3z(hour);
    u3z(minute);
    return u3_none;
  }
  cur++;

  // PARSE_INCLUDING_ZERO_NUMBER(second);
  u3_noun second = 0;
  if (cur[0] > '9' || cur[0] < '0') {
    u3z(year);
    u3z(day);
    u3z(hour);
    u3z(minute);
    u3a_free(c);
    return u3_none;
  }
  second = cur[0] - '0';
  cur++;
  while (isdigit(cur[0])) {
    second = u3ka_mul(second, 10);
    second = u3ka_add(second, cur[0] - '0');
    cur++;
  }

  if (cur[0] == 0) {
    u3a_free(c);
    u3_noun hok = u3j_cook("u3we_slaw_parse_da", u3k(cor), "year");
    u3_noun res = u3n_slam_on(hok,
                              u3nt(u3nc(bc, year), month,
                                   u3nc(day, u3nq(hour, minute, second, 0))));
    return u3nc(0, res);
  }

  // CONSUME('.');
  // CONSUME('.');
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    u3z(day);
    u3z(hour);
    u3z(minute);
    u3z(second);
    return u3_none;
  }
  cur++;
  if (*cur != '.') {
    u3a_free(c);
    u3z(year);
    u3z(day);
    u3z(hour);
    u3z(minute);
    u3z(second);
    return u3_none;
  }
  cur++;

  // Now we have to parse a list of hexidecimal numbers 0-f of length 4 only
  // (zero padded otherwise) separated by dots.
  u3_noun list = 0;
  while (1) {
    // Parse 4 hex digits
    c3_y one, two, three, four;
    PARSE_HEX_DIGIT(one);
    PARSE_HEX_DIGIT(two);
    PARSE_HEX_DIGIT(three);
    PARSE_HEX_DIGIT(four);

    c3_w current = (one << 12) + (two << 8) + (three << 4) + four;
    list = u3nc(u3i_words(1, &current), list);

    if (cur[0] == 0) {
      u3a_free(c);

      u3_noun flopped = u3kb_flop(list);

      u3_noun hok = u3j_cook("u3we_slaw_parse_da", u3k(cor), "year");
      u3_noun res = u3n_slam_on(hok,
                                u3nt(u3nc(bc, year), month,
                                     u3nc(day,
                                          u3nq(hour, minute, second, flopped))));
      return u3nc(0, res);
    }

    // CONSUME('.');
    if (*cur != '.') {
      u3a_free(c);
      u3z(year);
      u3z(day);
      u3z(hour);
      u3z(minute);
      u3z(second);
      u3z(list);
      return u3_none;
    }
    cur++;
  }
}

#undef ENSURE_NOT_END
#undef CONSUME
#undef TRY_GET_SYLLABLE
#undef PARSE_NONZERO_NUMBER
#undef PARSE_HEX_DIGIT

/* _text_point(): read one +urx:ab character. Leave wide hex atoms and
** Hoon's numeric line continuations to the kernel parser.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L5377-L5388
*/
static c3_h
_text_point(u3_atom txt, c3_w len_w, c3_w* pos_w)
{
  c3_y byt_y = u3r_byte((*pos_w)++, txt);
  if ( ('a' <= byt_y && byt_y <= 'z') || ('0' <= byt_y && byt_y <= '9')
       || '-' == byt_y || '_' == byt_y ) {
    return byt_y;
  }
  if ( '.' == byt_y ) return ' ';
  if ( '~' != byt_y || *pos_w == len_w ) return UINT32_MAX;

  byt_y = u3r_byte((*pos_w)++, txt);
  if ( '~' == byt_y || '.' == byt_y ) return byt_y;

  c3_h val_h = 0;
  while ( *pos_w < len_w ) {
    c3_y dig_y;
    if ( '0' <= byt_y && byt_y <= '9' )      dig_y = byt_y - '0';
    else if ( 'a' <= byt_y && byt_y <= 'f' ) dig_y = byt_y - 'a' + 10;
    else if ( 'A' <= byt_y && byt_y <= 'F' ) dig_y = byt_y - 'A' + 10;
    else return UINT32_MAX;
    if ( val_h > (0x1fffff >> 4) ) return UINT32_MAX;
    val_h = (val_h << 4) | dig_y;
    byt_y = u3r_byte((*pos_w)++, txt);
    if ( '.' == byt_y ) return val_h;
  }
  return UINT32_MAX;
}

/* _text_bytes(): measure or write the concatenation of +tuft atoms.
** A zero atom occupies zero bytes in +rap.
*/
static c3_w
_text_bytes(u3_atom txt, c3_w len_w, c3_w* out_w)
{
  c3_w off_w = 0;
  for ( c3_w i_w = 2; i_w < len_w; ) {
    c3_h val_h = _text_point(txt, len_w, &i_w);
    if ( UINT32_MAX == val_h ) return c3_w_max;
    if ( 0 == val_h ) continue;
    c3_w wid_w = val_h < 0x80 ? 1 : val_h < 0x800 ? 2 : val_h < 0x10000 ? 3 : 4;
    if ( out_w ) {
      static const c3_y lead_y[] = { 0, 0xc0, 0xe0, 0xf0 };
      for ( c3_w j_w = wid_w; j_w > 0; j_w-- ) {
        c3_y byt_y = (1 == j_w) ? lead_y[wid_w - 1] | val_h
                                : 0x80 | (val_h & 0x3f);
        c3_w at_w = off_w + (j_w - 1);
        out_w[at_w / sizeof(c3_w)] |= (c3_w)byt_y << (8 * (at_w % sizeof(c3_w)));
        val_h >>= 6;
      }
    }
    off_w += wid_w;
  }
  return off_w;
}

static u3_weak
_parse_t(u3_noun txt)
{
  if ( c3n == u3ud(txt) ) return u3_none;
  c3_s pre_s = u3r_short(0, txt);
  if ( c3_s2('~','~') != pre_s ) {
    //  +nuck:so dispatches an initial lowercase letter only to +sym.
    c3_y byt_y = pre_s & 0xff;
    return ('a' <= byt_y && byt_y <= 'z') ? u3_nul : u3_none;
  }
  c3_w len_w = u3r_met(3, txt);
  c3_w siz_w = _text_bytes(txt, len_w, 0);
  if ( c3_w_max == siz_w ) return u3_none;
  if ( 0 == siz_w ) return u3nc(0, 0);

  u3i_slab sab_u;
  u3i_slab_init(&sab_u, 3, siz_w);
  _text_bytes(txt, len_w, sab_u.buf_w);
  return u3nc(0, u3i_slab_moot(&sab_u));
}

u3_noun
_parse_tas(u3_noun txt) {
  // For any symbol which matches, txt will return itself as a
  // value. Therefore, this is mostly checking validity.
  c3_c* c = u3a_string(txt);

  // First character must represent a lowercase letter
  c3_c* cur = c;
  if (!islower(cur[0])) {
    u3a_free(c);
    return 0;
  }
  cur++;

  while (cur[0] != 0) {
    if (!(islower(cur[0]) || isdigit(cur[0]) || cur[0] == '-')) {
      u3a_free(c);
      return 0;
    }

    cur++;
  }

  u3a_free(c);
  return u3nc(0, u3k(txt));
}

// Read a dot followed by one or two decimal digits.
static c3_i
_date_field(const c3_y** cur)
{
  const c3_y* p = *cur;
  if ( '.' != *p++ || *p < '0' || *p > '9' ) return -1;
  c3_i n = *p++ - '0';
  if ( *p >= '0' && *p <= '9' ) n = 10 * n + *p++ - '0';
  *cur = p;
  return n;
}

/* _sift_date(): read common Kelvin 135 dates into a 64.64 timestamp.
** +when permits either one or two month digits. +year adds day and clock
** offsets to the first of the month, including offsets past month end.
*/
static u3_weak
_sift_date(u3_atom txt)
{
  c3_y buf[64];
  c3_w len = u3r_met(3, txt);
  if ( len < 6 || len >= sizeof(buf) ) return u3_none;
  u3r_bytes(0, len, buf, txt);
  buf[len] = 0;

  const c3_y* p = buf;
  if ( '~' != *p++ || *p < '1' || *p > '9' ) return u3_none;
  c3_d year = 0;
  do {
    if ( p - buf > 12 ) return u3_none;
    year = year * 10 + *p++ - '0';
  } while ( *p >= '0' && *p <= '9' );

  const c3_d epoch = 292277024400ULL;
  if ( '-' == *p ) {
    if ( year > epoch + 1 ) return u3_none;
    year = epoch + 1 - year;
    p++;
  }
  else year += epoch;

  c3_i month = _date_field(&p);
  c3_i day = _date_field(&p);
  if ( month < 1 || month > 12 || day < 1 ) return u3_none;

  c3_h clock = 0;
  c3_d frac = 0;
  if ( '.' == *p ) {
    p++;
    c3_i hour = _date_field(&p);
    c3_i min = _date_field(&p);
    c3_i sec = _date_field(&p);
    if ( hour < 0 || min < 0 || sec < 0 ) return u3_none;
    clock = 3600 * hour + 60 * min + sec;
    if ( '.' == *p ) {
      p++;
      c3_w shift = 64;
      do {
        if ( '.' != *p++ || !shift ) return u3_none;
        c3_h group = 0;
        for ( c3_w i = 0; i < 4; i++ ) {
          c3_y c = *p++;
          if      ( c >= '0' && c <= '9' ) c -= '0';
          else if ( c >= 'a' && c <= 'f' ) c = c - 'a' + 10;
          else return u3_none;
          group = (group << 4) | c;
        }
        shift -= 16;
        frac |= (c3_d)group << shift;
      } while ( '.' == *p );
    }
  }
  if ( p != buf + len ) return u3_none;

  // March-based years put leap day last. The extra era covers January
  // and February of year zero. https://doi.org/10.1002/spe.3172
  year += 400 - (month <= 2);
  c3_h y = year % 400;
  c3_h m = month <= 2 ? month + 9 : month - 3;
  c3_d days = 146097 * (year / 400) + 365 * y + y / 4 - y / 100
            + (153 * m + 2) / 5 + day - 1 + 60 - 146097;
  if ( days > (UINT64_MAX - clock) / 86400 ) return u3_none;
  c3_d chubs[2] = { frac, days * 86400 + clock };
  return u3nc(u3_nul, u3i_chubs(2, chubs));
}

/* _sift_radix(): pack the lowercase, dot-grouped digits of @ux and @uv.
** The least significant group comes last in text and first in the noun.
*/
static u3_weak
_sift_radix(u3_atom txt, c3_t hex)
{
  c3_w len = u3r_met(3, txt);
  c3_y width = hex ? 4 : 5;
  c3_s prefix = hex ? c3_s2('0','x') : c3_s2('0','v');
  if ( len < 3 || u3r_short(0, txt) != prefix ) return u3_none;
  if ( '0' == u3r_byte(2, txt) ) return len == 3 ? u3nc(0, 0) : u3_none;

  // Hex groups have four digits and base-32 groups five.
  c3_w body = len - 2;
  if ( 0 == body % (width + 1) ) return u3_none;
  c3_d digits = body - body / (width + 1);
  if ( digits > (UINT64_MAX - (u3a_word_bits - 1)) / width ) return u3_none;

  u3i_slab slab;
  u3i_slab_bare(&slab, 0, digits * width);
  c3_w out = 0, word = 0;
  c3_y shift = 0, group = 0;
  for ( c3_w i = len; i > 2; ) {
    c3_y c = u3r_byte(--i, txt);
    if ( group == width ) {
      if ( '.' != c ) goto punt;
      group = 0;
      continue;
    }
    c3_y digit;
    if      ( c >= '0' && c <= '9' ) digit = c - '0';
    else if ( c >= 'a' && c <= (hex ? 'f' : 'v') ) digit = c - 'a' + 10;
    else goto punt;

    word |= (c3_w)digit << shift;
    shift += width;
    if ( shift >= u3a_word_bits ) {
      slab.buf_w[out++] = word;
      shift -= u3a_word_bits;
      word = digit >> (width - shift);
    }
    group++;
  }
  if ( shift ) slab.buf_w[out] = word;
  return u3nc(0, u3i_slab_mint(&slab));

punt:
  u3i_slab_free(&slab);
  return u3_none;
}

static u3_noun
_slaw(u3_noun cor, c3_t kel135)
{
  u3_noun mod;
  u3_noun txt;

  mod = u3h(u3h(u3t(cor)));
  txt = u3t(u3h(u3t(cor)));

  switch (mod) {
    case c3__ux:
    case c3__uv:
      return (kel135 && c3y == u3ud(txt)) ? _sift_radix(txt, mod == c3__ux) : u3_none;

    case c3__da:
      if ( kel135 && c3y == u3ud(txt) ) {
        u3_weak dat = _sift_date(txt);
        if ( u3_none != dat ) return dat;
      }
      return _parse_da(cor, txt);

    case 'p':
      return _parse_p(cor, txt);

    case 't':
      return _parse_t(txt);

    case c3__ud:
      return _parse_ud(txt);

      // %ta is used once in link.hoon. don't bother.

    case c3__tas:
      return _parse_tas(txt);

    default:
      return u3_none;
  }
}

u3_noun
u3we_slaw(u3_noun cor)
{
  return _slaw(cor, 0);
}

u3_noun
u3we_slaw_135(u3_noun cor)
{
  return _slaw(cor, 1);
}
