/// @file

#include "noun.h"
#include "jets/w.h"

/* _setup(): prepare for tests.
*/
static void
_setup(void)
{
  u3m_boot_lite(1 << 24);
}

static inline c3_i
_ud_etch(c3_d num_d, const c3_c* num_c)
{
  u3_atom  num = u3i_chub(num_d);
  c3_c*  out_c;
  size_t len_i = u3s_etch_ud_c(num, &out_c);
  c3_i   ret_i = 1;

  if ( 0 != strcmp(num_c, out_c) ) {
    fprintf(stderr, "etch_ud: %" PRIu64 " fail; expected %s, got '%s'\r\n",
                    num_d, num_c, out_c);
    ret_i = 0;
  }
  else {
    u3_noun out = u3s_etch_ud(num);
    u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

    if ( c3n == u3r_sing(tou, out) ) {
      fprintf(stderr, "etch_ud: %" PRIu64 " mismatch; expected %s\r\n", num_d, num_c);
      u3m_p("out", out);
      ret_i = 0;
    }

    u3z(out);
    u3z(tou);
  }

  c3_free(out_c);
  u3z(num);

  return ret_i;
}

static c3_i
_test_scot_p(void)
{
  const struct {
    c3_d        lo_d, hi_d;
    const c3_c* txt_c;
  } cases[] = {
    { 0, 0, "~zod" },
    { 255, 0, "~fes" },
    { 256, 0, "~marzod" },
    { 0x10000, 0, "~dapnep-ronmyl" },
    { 0xffffffffaaaabbbbULL, 0, "~fipfes-fipfes-motwyn-solpen" },
    { 0, 1, "~doznec--dozzod-dozzod-dozzod-dozzod" },
  };
  c3_i ret_i = 1;
  for ( c3_w i_w = 0; i_w < c3_array_len(cases); i_w++ ) {
    c3_d    num_d[2] = {cases[i_w].lo_d, cases[i_w].hi_d};
    u3_atom who = u3i_chubs(2, num_d);
    u3_atom txt = u3qe_scot(c3__p, who);
    ret_i &= (u3_none != txt && c3y == u3r_sing_c(cases[i_w].txt_c, txt));
    if ( u3_none != txt ) u3z(txt);
    u3z(who);
  }
  return ret_i;
}

static c3_i
_test_date(void)
{
  const struct {
    c3_d sec_d, frac_d;
    const c3_c* txt_c;
  } cases[] = {
    { 0, 0, "~292277024401-.01.01" },
    { 0, 1, "~292277024401-.01.01..00.00.00..0000.0000.0000.0001" },
    { 0x7ffffffe570c167fULL, 0, "~1-.12.31..23.59.59" },
    { 0x7ffffffe570c1680ULL, 0, "~1.01.01" },
    { 0x8000000c4b41577fULL, 0, "~1900.02.28..23.59.59" },
    { 0x8000000d07591980ULL, 0xbeef000000000000ULL, "~2000.02.29..00.00.00..beef" },
    { UINT64_MAX, UINT64_MAX, "~292277024853.11.08..07.00.15..ffff.ffff.ffff.ffff" },
  };
  c3_i ret_i = 1;
  for ( c3_w i_w = 0; i_w < c3_array_len(cases); i_w++ ) {
    c3_d    dat_d[2] = {cases[i_w].frac_d, cases[i_w].sec_d};
    u3_atom wen = u3i_chubs(2, dat_d);
    u3_noun cor = u3nt(0, u3nc(c3__da, wen), 0);
    u3_weak txt = u3we_scot_135(cor), tap = u3we_scow_135(cor);
    u3_noun exp = u3i_tape(cases[i_w].txt_c);
    ret_i &= (u3_none != txt && c3y == u3r_sing_c(cases[i_w].txt_c, txt));
    ret_i &= (u3_none != tap && c3y == u3r_sing(exp, tap));
    u3_noun par = u3nt(0, u3nc(c3__da, u3i_string(cases[i_w].txt_c)), 0);
    u3_weak dat = u3we_slaw_135(par);
    ret_i &= (u3_none != dat && c3y == u3du(dat) && 0 == u3h(dat)
              && c3y == u3r_sing(u3t(dat), wen));
    if ( u3_none != dat ) u3z(dat);
    u3z(par);
    if ( u3_none != txt ) u3z(txt);
    if ( u3_none != tap ) u3z(tap);
    u3z(exp); u3z(cor);
  }
  // +year normalizes day and clock offsets, with either month spelling.
  const c3_c* dates[] = {
    "~2000.2.30", "~2000.02.29..24.00.00", "~2000.3.1..0.0.0..0000",
  };
  u3_noun march = u3nc(0, u3i_chubs(2, (c3_d[]){0, 0x8000000d075a6b00ULL}));
  for ( c3_w i = 0; i < c3_array_len(dates); i++ ) {
    u3_noun par = u3nt(0, u3nc(c3__da, u3i_string(dates[i])), 0);
    u3_weak dat = u3we_slaw_135(par);
    ret_i &= (u3_none != dat && c3y == u3r_sing(march, dat));
    if ( u3_none != dat ) u3z(dat);
    u3z(par);
  }
  u3z(march);
  // Match the entire atom, including bytes after an interior zero.
  const c3_y suffix[] = "~2000.02.29\0x";
  u3_noun par = u3nt(0, u3nc(c3__da, u3i_bytes(sizeof(suffix) - 1, suffix)), 0);
  ret_i &= (u3_none == u3we_slaw_135(par));
  u3z(par);
  u3_noun cor = u3nt(0, u3nc(c3__da, u3qc_bex(128)), 0);
  ret_i &= (u3_none == u3we_scot_135(cor) && u3_none == u3we_scow_135(cor));
  u3z(cor);
  return ret_i;
}

static c3_i
_test_slaw_radix(void)
{
  c3_i ret_i = 1;
  const c3_m auras[] = { c3__ux, c3__uv };
  for ( c3_w j = 0; j < c3_array_len(auras); j++ ) {
    for ( c3_w bits = 0; bits <= 3 * u3a_word_bits; bits++ ) {
      u3_atom num = u3ka_dec(u3qc_bex(bits));
      u3_noun cor = u3nt(0, u3nc(auras[j], u3qe_scot(auras[j], num)), 0);
      u3_weak got = u3we_slaw_135(cor);
      u3_noun exp = u3nc(0, num);
      ret_i &= (u3_none != got && c3y == u3r_sing(got, exp));
      if ( u3_none != got ) u3z(got);
      u3z(exp); u3z(cor);
    }
  }
  const c3_c* punt[] = { "0x", "0x0001", "0x1.a", "0xaa.aAaa", "0x1.00g0" };
  for ( c3_w i = 0; i < c3_array_len(punt); i++ ) {
    u3_noun cor = u3nt(0, u3nc(c3__ux, u3i_string(punt[i])), 0);
    ret_i &= (u3_none == u3we_slaw_135(cor));
    u3z(cor);
  }
  return ret_i;
}

static c3_i
_test_scot_t(void)
{
  const struct {
    c3_h        txt_h;
    const c3_c* out_c;
  } cases[] = {
    { 0, "~~" },
    { c3_s4('a',' ','~','.'), "~~a.~~~." },
    { c3_s3('A','-',10), "~~~41.-~a." },
    { 0xa9c3, "~~~e9." },
    { 0x80a0ed, "~~~d800." },
    { 0xbfbfbff7, "~~~1fffff." },
    { 0x6100, 0 },
    { 0x8080e0, 0 },
    { 0x9ff0, 0 },
    { 9, 0 },
  };
  c3_i ret_i = 1;
  for ( c3_w i_w = 0; i_w < c3_array_len(cases); i_w++ ) {
    u3_atom txt = u3i_half(cases[i_w].txt_h);
    u3_weak pro = u3qe_scot('t', txt);
    if ( u3_none == pro ) {
      ret_i &= (0 == cases[i_w].out_c);
    }
    else {
      ret_i &= (cases[i_w].out_c && c3y == u3r_sing_c(cases[i_w].out_c, pro));
      u3z(pro);
    }
    u3z(txt);
  }
  u3m_hate(0);
  const c3_c* paths[] = { "first path", "second.path", "first path" };
  const c3_c* cords[] = { "~~first.path", "~~second~.path", "~~first.path" };
  for ( c3_w i_w = 0; i_w < c3_array_len(paths); i_w++ ) {
    u3_atom txt = u3i_string(paths[i_w]);
    u3_weak pro = u3qe_scot('t', txt);
    ret_i &= (u3_none != pro && c3y == u3r_sing_c(cords[i_w], pro));
    if ( u3_none != pro ) u3z(pro);
    u3z(txt);
  }
  u3z(u3m_love(0));
  return ret_i;
}

static c3_i
_test_slaw_t(void)
{
  const struct { const c3_c* path_c; const c3_c* text_c; } cases[] = {
    { "~~", "" },
    { "~~a_b-12.~~~.", "a_b-12 ~." },
    { "~~~00.a~0.b", "ab" },
    { "~~~0000e9.~D800.~1fffff.", "\xc3\xa9\xed\xa0\x80\xf7\xbf\xbf\xbf" },
    { "~~~a.", "\n" },
    { "~", 0 },
    { "~~a~", 0 },
    { "~~~f", 0 },
    { "~~~200000.", 0 },
    { "~~~4\\/1.", 0 },
  };
  for ( c3_w i_w = 0; i_w < c3_array_len(cases); i_w++ ) {
    u3_noun cor = u3nt(0, u3nc('t', u3i_string(cases[i_w].path_c)), 0);
    u3_weak pro = u3we_slaw(cor);
    u3_weak exp = cases[i_w].text_c
                ? u3nc(0, u3i_string(cases[i_w].text_c)) : u3_none;
    c3_i ok_i = (pro == exp) || (u3_none != pro && u3_none != exp
                              && c3y == u3r_sing(pro, exp));
    if ( u3_none != exp ) u3z(exp);
    if ( u3_none != pro ) u3z(pro);
    u3z(cor);
    if ( !ok_i ) return 0;
  }
  u3_noun cor = u3nt(0, u3nc('t', u3i_string("plain-text")), 0);
  u3_weak pro = u3we_slaw(cor);
  u3z(cor);
  if ( u3_none != pro ) u3z(pro);
  return u3_nul == pro;
}

static c3_i
_test_etch_ud(void)
{
  c3_i ret_i = 1;

  ret_i &= _ud_etch(0, "0");
  ret_i &= _ud_etch(1, "1");
  ret_i &= _ud_etch(12, "12");
  ret_i &= _ud_etch(123, "123");
  ret_i &= _ud_etch(1234, "1.234");
  ret_i &= _ud_etch(12345, "12.345");
  ret_i &= _ud_etch(123456, "123.456");
  ret_i &= _ud_etch(1234567, "1.234.567");
  ret_i &= _ud_etch(12345678, "12.345.678");
  ret_i &= _ud_etch(123456789, "123.456.789");
  ret_i &= _ud_etch(100000000, "100.000.000");
  ret_i &= _ud_etch(101101101, "101.101.101");
  ret_i &= _ud_etch(201201201, "201.201.201");
  ret_i &= _ud_etch(302201100, "302.201.100");

  ret_i &= _ud_etch(8589934592ULL, "8.589.934.592");
  ret_i &= _ud_etch(2305843009213693952ULL, "2.305.843.009.213.693.952");
  ret_i &= _ud_etch(18446744073709551615ULL, "18.446.744.073.709.551.615");

  {
    c3_c* num_c = "340.282.366.920.938.463.463.374.607.431.768.211.456";
    u3_atom num = u3qc_bex(128);
    c3_c*  out_c;
    size_t len_i = u3s_etch_ud_c(num, &out_c);

    if ( 0 != strncmp(num_c, out_c, len_i) ) {
      fprintf(stderr, "etch_ud: (bex 128) fail; expected %s, got '%s'\r\n",
                      num_c, out_c);
      ret_i = 0;
    }
    else {
      u3_noun out = u3s_etch_ud(num);
      u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

      if ( c3n == u3r_sing(tou, out) ) {
        fprintf(stderr, "etch_ud: (bex 128) mismatch; expected %s\r\n", num_c);
        u3m_p("out", out);
        ret_i = 0;
      }

      u3z(out);
      u3z(tou);
    }

    c3_free(out_c);
    u3z(num);
  }

  return ret_i;
}

static inline c3_i
_ux_etch(c3_d num_d, const c3_c* num_c)
{
  u3_atom  num = u3i_chub(num_d);
  c3_c*  out_c;
  size_t len_i = u3s_etch_ux_c(num, &out_c);
  c3_i   ret_i = 1;

  if ( 0 != strcmp(num_c, out_c) ) {
    fprintf(stderr, "etch_ux: 0x%" PRIx64 " fail; expected %s, got '%s'\r\n",
                    num_d, num_c, out_c);
    ret_i = 0;
  }
  else {
    u3_noun out = u3s_etch_ux(num);
    u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

    if ( c3n == u3r_sing(tou, out) ) {
      fprintf(stderr, "etch_ux: 0x%" PRIx64 " mismatch; expected %s\r\n", num_d, num_c);
      u3m_p("out", out);
      ret_i = 0;
    }

    u3z(out);
    u3z(tou);
  }

  c3_free(out_c);
  u3z(num);

  return ret_i;
}

static c3_i
_test_etch_ux(void)
{
  c3_i ret_i = 1;

  ret_i &= _ux_etch(0x0, "0x0");
  ret_i &= _ux_etch(0x1, "0x1");
  ret_i &= _ux_etch(0x12, "0x12");
  ret_i &= _ux_etch(0x123, "0x123");
  ret_i &= _ux_etch(0x1234, "0x1234");
  ret_i &= _ux_etch(0x12345, "0x1.2345");
  ret_i &= _ux_etch(0x123456, "0x12.3456");
  ret_i &= _ux_etch(0x1234567, "0x123.4567");
  ret_i &= _ux_etch(0x12345678, "0x1234.5678");
  ret_i &= _ux_etch(0x123456789, "0x1.2345.6789");
  ret_i &= _ux_etch(0x100000000, "0x1.0000.0000");
  ret_i &= _ux_etch(0x101101101, "0x1.0110.1101");
  ret_i &= _ux_etch(0x201201201, "0x2.0120.1201");
  ret_i &= _ux_etch(0x302201100, "0x3.0220.1100");

  ret_i &= _ux_etch(0x123456789abcdefULL, "0x123.4567.89ab.cdef");
  ret_i &= _ux_etch(0x8589934592ULL, "0x85.8993.4592");
  ret_i &= _ux_etch(0x5843009213693952ULL, "0x5843.0092.1369.3952");
  ret_i &= _ux_etch(0x6744073709551615ULL, "0x6744.0737.0955.1615");

  {
    c3_c* num_c = "0x1.0000.0000.0000.0000.0000.0000.0000.0000";
    u3_atom num = u3qc_bex(128);
    c3_c*  out_c;
    size_t len_i = u3s_etch_ux_c(num, &out_c);

    if ( 0 != strncmp(num_c, out_c, len_i) ) {
      fprintf(stderr, "etch_ux: (bex 128) fail; expected %s, got '%s'\r\n",
                      num_c, out_c);
      ret_i = 0;
    }
    else {
      u3_noun out = u3s_etch_ux(num);
      u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

      if ( c3n == u3r_sing(tou, out) ) {
        fprintf(stderr, "etch_ux: (bex 128) mismatch; expected %s\r\n", num_c);
        u3m_p("out", out);
        ret_i = 0;
      }

      u3z(out);
      u3z(tou);
    }

    c3_free(out_c);
    u3z(num);
  }

  return ret_i;
}

static inline c3_i
_uv_etch(c3_d num_d, const c3_c* num_c)
{
  u3_atom  num = u3i_chub(num_d);
  c3_c*  out_c;
  size_t len_i = u3s_etch_uv_c(num, &out_c);
  c3_i   ret_i = 1;

  if ( 0 != strcmp(num_c, out_c) ) {
    fprintf(stderr, "etch_uv: 0x%" PRIx64 " fail; expected %s, got '%s'\r\n",
                    num_d, num_c, out_c);
    ret_i = 0;
  }
  else {
    u3_noun out = u3s_etch_uv(num);
    u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

    if ( c3n == u3r_sing(tou, out) ) {
      fprintf(stderr, "etch_uv: 0x%" PRIx64 " mismatch; expected %s\r\n", num_d, num_c);
      u3m_p("out", out);
      ret_i = 0;
    }

    u3z(out);
    u3z(tou);
  }

  c3_free(out_c);
  u3z(num);

  return ret_i;
}

static c3_i
_test_etch_uv(void)
{
  c3_i ret_i = 1;

  ret_i &= _uv_etch(0x0, "0v0");
  ret_i &= _uv_etch(0x1, "0v1");
  ret_i &= _uv_etch(0x10, "0vg");
  ret_i &= _uv_etch(0x12, "0vi");
  ret_i &= _uv_etch(0x123, "0v93");
  ret_i &= _uv_etch(0x1234, "0v4hk");
  ret_i &= _uv_etch(0x12345, "0v28q5");
  ret_i &= _uv_etch(0x123456, "0v14d2m");
  ret_i &= _uv_etch(0x1234567, "0vi6hb7");
  ret_i &= _uv_etch(0x12345678, "0v9.38ljo");
  ret_i &= _uv_etch(0x123456789, "0v4h.kaps9");
  ret_i &= _uv_etch(0x100000000, "0v40.00000");
  ret_i &= _uv_etch(0x101101101, "0v40.h0481");
  ret_i &= _uv_etch(0x201201201, "0v80.i04g1");
  ret_i &= _uv_etch(0x302201100, "0vc1.20480");

  ret_i &= _uv_etch(0x123456789abcdefULL, "0v28.q5cu4.qnjff");
  ret_i &= _uv_etch(0x8589934592ULL, "0vgm4.p6hci");
  ret_i &= _uv_etch(0x5843009213693952ULL, "0v5gg.o0i89.mieai");
  ret_i &= _uv_etch(0x6744073709551615ULL, "0v6eh.076s4.la5gl");

  {
    c3_c* num_c = "0v8.00000.00000.00000.00000.00000";
    u3_atom num = u3qc_bex(128);
    c3_c*  out_c;
    size_t len_i = u3s_etch_uv_c(num, &out_c);

    if ( 0 != strncmp(num_c, out_c, len_i) ) {
      fprintf(stderr, "etch_uv: (bex 128) fail; expected %s, got '%s'\r\n",
                      num_c, out_c);
      ret_i = 0;
    }
    else {
      u3_noun out = u3s_etch_uv(num);
      u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

      if ( c3n == u3r_sing(tou, out) ) {
      //   fprintf(stderr, "etch_uv: (bex 128) mismatch; expected %s\r\n", num_c);
        u3m_p("out", out);
        ret_i = 0;
      }

      u3z(out);
      u3z(tou);
    }

    c3_free(out_c);
    u3z(num);
  }

  return ret_i;
}

static inline c3_i
_uw_etch(c3_d num_d, const c3_c* num_c)
{
  u3_atom  num = u3i_chub(num_d);
  c3_c*  out_c;
  size_t len_i = u3s_etch_uw_c(num, &out_c);
  c3_i   ret_i = 1;

  if ( 0 != strcmp(num_c, out_c) ) {
    fprintf(stderr, "etch_uw: 0x%" PRIx64 " fail; expected %s, got '%s'\r\n",
                    num_d, num_c, out_c);
    ret_i = 0;
  }
  else {
    u3_noun out = u3s_etch_uw(num);
    u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

    if ( c3n == u3r_sing(tou, out) ) {
      fprintf(stderr, "etch_uw: 0x%" PRIx64 " mismatch; expected %s\r\n", num_d, num_c);
      u3m_p("out", out);
      ret_i = 0;
    }

    u3z(out);
    u3z(tou);
  }

  c3_free(out_c);
  u3z(num);

  return ret_i;
}

static c3_i
_test_etch_uw(void)
{
  c3_i ret_i = 1;

  ret_i &= _uw_etch(0x0, "0w0");
  ret_i &= _uw_etch(0x1, "0w1");
  ret_i &= _uw_etch(0x10, "0wg");
  ret_i &= _uw_etch(0x12, "0wi");
  ret_i &= _uw_etch(0x123, "0w4z");
  ret_i &= _uw_etch(0x1234, "0w18Q");
  ret_i &= _uw_etch(0x12345, "0wid5");
  ret_i &= _uw_etch(0x123456, "0w4zhm");
  ret_i &= _uw_etch(0x1234567, "0w18QlD");
  ret_i &= _uw_etch(0x12345678, "0wid5pU");
  ret_i &= _uw_etch(0x123456789, "0w4.zhmu9");
  ret_i &= _uw_etch(0x100000000, "0w4.00000");
  ret_i &= _uw_etch(0x101101101, "0w4.14141");
  ret_i &= _uw_etch(0x201201201, "0w8.18181");
  ret_i &= _uw_etch(0x302201100, "0wc.28140");

  ret_i &= _uw_etch(0x123456789abcdefULL, "0w4zhmu.9GYTL");
  ret_i &= _uw_etch(0x8589934592ULL, "0w8m.9AQmi");
  ret_i &= _uw_etch(0x5843009213693952ULL, "0w5.x3098.jqjBi");
  ret_i &= _uw_etch(0x6744073709551615ULL, "0w6.t41Ps.9lhol");

  {
    c3_c* num_c = "0w40.00000.00000.00000.00000";
    u3_atom num = u3qc_bex(128);
    c3_c*  out_c;
    size_t len_i = u3s_etch_uw_c(num, &out_c);

    if ( 0 != strncmp(num_c, out_c, len_i) ) {
      fprintf(stderr, "etch_uw: (bex 128) fail; expected %s, got '%s'\r\n",
                      num_c, out_c);
      ret_i = 0;
    }
    else {
      u3_noun out = u3s_etch_uw(num);
      u3_noun tou = u3i_bytes(len_i, (c3_y*)out_c);

      if ( c3n == u3r_sing(tou, out) ) {
        fprintf(stderr, "etch_uw: (bex 128) mismatch; expected %s\r\n", num_c);
        u3m_p("out", out);
        ret_i = 0;
      }

      u3z(out);
      u3z(tou);
    }

    c3_free(out_c);
    u3z(num);
  }

  return ret_i;
}

static inline c3_i
_ud_good(c3_w num_w, const c3_c* num_c)
{
  u3_weak out;
  if ( num_w != (out = u3s_sift_ud_bytes(strlen(num_c), (c3_y*)num_c)) ) {
    if ( u3_none == out ) {
      fprintf(stderr, "sift_ud: %s fail; expected %"PRIc3_w"\r\n", num_c, num_w);
    }
    else {
      fprintf(stderr, "sift_ud: %s wrong; expected %"PRIc3_w": actual %"PRIc3_w"\r\n", num_c, num_w, out);
    }
    return 0;
  }

  return 1;
}

static inline c3_i
_ud_fail(const c3_c* num_c)
{
  u3_weak out;
  if ( u3_none != (out = u3s_sift_ud_bytes(strlen(num_c), (c3_y*)num_c)) ) {
    u3m_p("out", out);
    fprintf(stderr, "sift_ud: %s expected fail\r\n", num_c);
    return 0;
  }

  return 1;
}

static c3_i
_test_sift_ud(void)
{
  c3_i ret_i = 1;

  ret_i &= _ud_good(0, "0");
  ret_i &= _ud_good(1, "1");
  ret_i &= _ud_good(12, "12");
  ret_i &= _ud_good(123, "123");
  ret_i &= _ud_good(1234, "1.234");
  ret_i &= _ud_good(12345, "12.345");
  ret_i &= _ud_good(123456, "123.456");
  ret_i &= _ud_good(1234567, "1.234.567");
  ret_i &= _ud_good(12345678, "12.345.678");
  ret_i &= _ud_good(123456789, "123.456.789");
  ret_i &= _ud_good(100000000, "100.000.000");
  ret_i &= _ud_good(101101101, "101.101.101");
  ret_i &= _ud_good(201201201, "201.201.201");
  ret_i &= _ud_good(302201100, "302.201.100");

  ret_i &= _ud_fail("01");
  ret_i &= _ud_fail("02");
  ret_i &= _ud_fail("003");
  ret_i &= _ud_fail("1234");
  ret_i &= _ud_fail("1234.5");
  ret_i &= _ud_fail("1234.567.8");
  ret_i &= _ud_fail("1234.56..78.");
  ret_i &= _ud_fail("123.45a");
  ret_i &= _ud_fail(".123.456");

  {
    c3_c* num_c = "4.294.967.296";
    u3_weak out = u3s_sift_ud_bytes(strlen(num_c), (c3_y*)num_c);
    u3_atom pro = u3qc_bex(32);

    if ( u3_none == out ) {
      fprintf(stderr, "sift_ud: (bex 32) fail\r\n");
      ret_i = 0;
    }

    if ( c3n == u3r_sing(pro, out) ) {
      u3m_p("out", out);
      fprintf(stderr, "sift_ud: (bex 32) wrong\r\n");
      ret_i = 0;
    }

    u3z(out); u3z(pro);
  }


  {
    c3_c* num_c = "340.282.366.920.938.463.463.374.607.431.768.211.456";
    u3_weak out = u3s_sift_ud_bytes(strlen(num_c), (c3_y*)num_c);
    u3_atom pro = u3qc_bex(128);

    if ( u3_none == out ) {
      fprintf(stderr, "sift_ud: (bex 128) fail\r\n");
      ret_i = 0;
    }

    if ( c3n == u3r_sing(pro, out) ) {
      u3m_p("out", out);
      fprintf(stderr, "sift_ud: (bex 128) wrong\r\n");
      ret_i = 0;
    }

    u3z(out); u3z(pro);
  }

  return ret_i;
}

static c3_i
_test_en_base16(void)
{
  c3_i ret_i = 1;

  {
    u3_atom dat = 0xaa;
    u3_atom pro = u3qe_en_base16(u3r_met(3, dat), dat);

    if ( c3n == u3r_sing_c("aa", pro) ) {
      fprintf(stderr, "en_base16: fail (a)\r\n");
      ret_i = 0;
    }

    u3z(pro);
  }

  {
    u3_atom dat = 0x1234;
    u3_atom pro = u3qe_en_base16(u3r_met(3, dat), dat);

    if ( c3n == u3r_sing_c("1234", pro) ) {
      fprintf(stderr, "en_base16: fail (b)\r\n");
      ret_i = 0;
    }

    u3z(pro);
  }

  {
    u3_atom dat = 0xf012;
    u3_atom pro = u3qe_en_base16(u3r_met(3, dat), dat);

    if ( c3n == u3r_sing_c("f012", pro) ) {
      fprintf(stderr, "en_base16: fail (c)\r\n");
      ret_i = 0;
    }

    u3z(pro);
  }

  {
    u3_atom dat = 0x10b;
    u3_atom pro = u3qe_en_base16(u3r_met(3, dat), dat);

    if ( c3n == u3r_sing_c("010b", pro) ) {
      fprintf(stderr, "en_base16: fail (d)\r\n");
      ret_i = 0;
    }

    u3z(pro);
  }

  {
    u3_atom pro = u3qe_en_base16(3, 0x1234);

    if ( c3n == u3r_sing_c("001234", pro) ) {
      fprintf(stderr, "en_base16: fail (e)\r\n");
      ret_i = 0;
    }

    u3z(pro);
  }

  {
    u3_atom pro = u3qe_en_base16(1, 0x1234);

    if ( c3n == u3r_sing_c("34", pro) ) {
      fprintf(stderr, "en_base16: fail (f)\r\n");
      ret_i = 0;
    }

    u3z(pro);
  }

  return ret_i;
}


static c3_i
_test_de_base16(void)
{
  c3_i ret_i = 1;

  {
    u3_noun inp = u3i_string("aa");
    u3_noun pro = u3qe_de_base16(inp);
    u3_atom len, dat;

    if ( c3n == u3r_pq(pro, u3_nul, &len, &dat) ) {
      fprintf(stderr, "de_base16: fail cell (a)\r\n");
      ret_i = 0;
    }

    if ( 1 != len ) {
      fprintf(stderr, "de_base16: fail len (a)\r\n");
      ret_i = 0;
    }

    if ( 0xaa != dat ) {
      fprintf(stderr, "de_base16: fail dat (a)\r\n");
      ret_i = 0;
    }

    u3z(inp); u3z(pro);
  }

  {
    u3_noun inp = u3i_string("1234");
    u3_noun pro = u3qe_de_base16(inp);
    u3_atom len, dat;

    if ( c3n == u3r_pq(pro, u3_nul, &len, &dat) ) {
      fprintf(stderr, "de_base16: fail cell (b)\r\n");
      ret_i = 0;
    }

    if ( 2 != len ) {
      fprintf(stderr, "de_base16: fail len (b)\r\n");
      ret_i = 0;
    }

    if ( 0x1234 != dat ) {
      fprintf(stderr, "de_base16: fail dat (b)\r\n");
      ret_i = 0;
    }

    u3z(inp); u3z(pro);
  }

  {
    u3_noun inp = u3i_string("f012");
    u3_noun pro = u3qe_de_base16(inp);
    u3_atom len, dat;

    if ( c3n == u3r_pq(pro, u3_nul, &len, &dat) ) {
      fprintf(stderr, "de_base16: fail cell (c)\r\n");
      ret_i = 0;
    }

    if ( 2 != len ) {
      fprintf(stderr, "de_base16: fail len (c)\r\n");
      ret_i = 0;
    }

    if ( 0xf012 != dat ) {
      fprintf(stderr, "de_base16: fail dat (c)\r\n");
      ret_i = 0;
    }

    u3z(inp); u3z(pro);
  }

  {
    u3_noun inp = u3i_string("010b");
    u3_noun pro = u3qe_de_base16(inp);
    u3_atom len, dat;

    if ( c3n == u3r_pq(pro, u3_nul, &len, &dat) ) {
      fprintf(stderr, "de_base16: fail cell (d)\r\n");
      ret_i = 0;
    }

    if ( 2 != len ) {
      fprintf(stderr, "de_base16: fail len (d)\r\n");
      ret_i = 0;
    }

    if ( 0x10b != dat ) {
      fprintf(stderr, "de_base16: fail dat (d)\r\n");
      ret_i = 0;
    }

    u3z(inp); u3z(pro);
  }

  {
    u3_noun inp = u3i_string("10b");
    u3_noun pro = u3qe_de_base16(inp);
    u3_atom len, dat;

    if ( c3n == u3r_pq(pro, u3_nul, &len, &dat) ) {
      fprintf(stderr, "de_base16: fail cell (e)\r\n");
      ret_i = 0;
    }

    if ( 2 != len ) {
      fprintf(stderr, "de_base16: fail len (e)\r\n");
      ret_i = 0;
    }

    if ( 0x10b != dat ) {
      fprintf(stderr, "de_base16: fail dat (e)\r\n");
      ret_i = 0;
    }

    u3z(inp); u3z(pro);
  }

  {
    u3_noun inp = u3i_string("001234");
    u3_noun pro = u3qe_de_base16(inp);
    u3_atom len, dat;

    if ( c3n == u3r_pq(pro, u3_nul, &len, &dat) ) {
      fprintf(stderr, "de_base16: fail cell (f)\r\n");
      ret_i = 0;
    }

    if ( 3 != len ) {
      fprintf(stderr, "de_base16: fail len (f)\r\n");
      ret_i = 0;
    }

    if ( 0x1234 != dat ) {
      fprintf(stderr, "de_base16: fail dat (f)\r\n");
      ret_i = 0;
    }

    u3z(inp); u3z(pro);
  }

  return ret_i;
}

static c3_i
_test_base16(void)
{
  c3_i ret_i = 1;

  ret_i &= _test_en_base16();
  ret_i &= _test_de_base16();

  return ret_i;
}

static c3_w
_fein_ob_w(c3_w inp_w)
{
  u3_atom inp = u3i_word(inp_w);
  u3_atom act = u3qe_fein_ob(inp);
  c3_w  act_w = u3r_word(0, act);
  u3z(inp); u3z(act);
  return act_w;
}

static c3_i
_expect_fein_ob_w(c3_w inp_w, c3_w exp_w)
{
  c3_w act_w = _fein_ob_w(inp_w);

  if ( act_w != exp_w ) {
    fprintf(stderr, "fein: inp=0x%08"PRIxc3_w" exp=0x%08"PRIxc3_w" act=0x%08"PRIxc3_w"\n",
                    inp_w, exp_w, act_w);
    return 0;
  }

  return 1;
}

static c3_i
_test_fein_ob(void)
{
  c3_i ret_i = 1;

  ret_i &= _expect_fein_ob_w(0, 0);
  ret_i &= _expect_fein_ob_w(0xffff, 0xffff);
  ret_i &= _expect_fein_ob_w(0x1b08f, 0x76b920e5);
  ret_i &= _expect_fein_ob_w(0x10000, 0x423e60bf);
  ret_i &= _expect_fein_ob_w(0x10001, 0xd4400acb);
  ret_i &= _expect_fein_ob_w(0x10002, 0xf429043);
  ret_i &= _expect_fein_ob_w(0x10000000, 0xa04bc7fa);
  ret_i &= _expect_fein_ob_w(0x1234abcd, 0x686f6c25);
  ret_i &= _expect_fein_ob_w(0xabcd1234, 0x4a220c8);
  ret_i &= _expect_fein_ob_w(0xdeadbeef, 0x909bc4a9);
  ret_i &= _expect_fein_ob_w(0xfffff, 0x6746b96b);
  ret_i &= _expect_fein_ob_w(0xffffffff, 0xbba4dcce);

  return ret_i;
}

static c3_w
_fynd_ob_w(c3_w inp_w)
{
  u3_atom inp = u3i_word(inp_w);
  u3_atom act = u3qe_fynd_ob(inp);
  c3_w  act_w = u3r_word(0, act);
  u3z(inp); u3z(act);
  return act_w;
}

static c3_i
_expect_fynd_ob_w(c3_w exp_w, c3_w inp_w)
{
  c3_w act_w = _fynd_ob_w(inp_w);

  if ( act_w != exp_w ) {
    fprintf(stderr, "fynd: inp=0x%08"PRIxc3_w" exp=0x%08"PRIxc3_w" act=0x%08"PRIxc3_w"\n",
                    inp_w, exp_w, act_w);
    return 0;
  }

  return 1;
}

static c3_i
_test_fynd_ob(void)
{
  c3_i ret_i = 1;

  ret_i &= _expect_fynd_ob_w(0, 0);
  ret_i &= _expect_fynd_ob_w(0xffff, 0xffff);
  ret_i &= _expect_fynd_ob_w(0x10000, 0x423e60bf);
  ret_i &= _expect_fynd_ob_w(0x10001, 0xd4400acb);
  ret_i &= _expect_fynd_ob_w(0x10002, 0xf429043);
  ret_i &= _expect_fynd_ob_w(0x10000000, 0xa04bc7fa);
  ret_i &= _expect_fynd_ob_w(0x1234abcd, 0x686f6c25);
  ret_i &= _expect_fynd_ob_w(0xabcd1234, 0x4a220c8);
  ret_i &= _expect_fynd_ob_w(0xdeadbeef, 0x909bc4a9);
  ret_i &= _expect_fynd_ob_w(0xfffff, 0x6746b96b);
  ret_i &= _expect_fynd_ob_w(0xffffffff, 0xbba4dcce);

  return ret_i;
}

static c3_i
_exhaust_roundtrip_fein_fynd_ob(void)
{
  c3_i ret_i = 1;
  c3_w fyn_w, i_w;

  {
    u3_atom fen, fyn;

    for ( i_w = 0x10000; i_w < 0x80000000; i_w++ ) {
      fen   = u3qe_fein_ob(i_w);
      fyn   = u3qe_fynd_ob(fen);
      fyn_w = u3r_word(0, fyn);

      if ( i_w != fyn_w ) {
        fprintf(stderr, "fein/fynd: inp=0x%08"PRIxc3_w" fein=0x%08"PRIxc3_w" fynd=0x%08"PRIxc3_w"\n",
                        i_w, u3r_word(0, fen), fyn_w);
        ret_i = 0;
      }
      u3z(fen); u3z(fyn);

      if ( !(i_w % 0x1000000) ) {
        fprintf(stderr, "fein/fynd: 0x%"PRIxc3_w" done\n", i_w);
      }
    }
  }

  {
    c3_w fen_w;

    do {
      fen_w = _fein_ob_w(i_w);
      fyn_w = _fynd_ob_w(fen_w);
      if ( i_w != fyn_w ) {
        fprintf(stderr, "fein/fynd: inp=0x%08"PRIxc3_w" fein=0x%08"PRIxc3_w" fynd=0x%08"PRIxc3_w"\n",
                        i_w, fen_w, fyn_w);
        ret_i = 0;
      }

      if ( !(i_w % 0x1000000) ) {
        fprintf(stderr, "fein/fynd: 0x%"PRIxc3_w" done\n", i_w);
      }
    }
    while ( ++i_w );
  }

  return ret_i;
}

static c3_i
_test_ob(void)
{
  c3_i ret_i = 1;
  ret_i &= _test_fein_ob();
  ret_i &= _test_fynd_ob();
  //  disabled, takes almost ~m15
  //
  // ret_i &= _exhaust_roundtrip_fein_fynd_ob();
  return ret_i;
}

//  The suffix contributes all bits below its leading 1. Check the join
//  on both sides of a word and where two direct axes produce a wide atom.
static void
_test_peg(void)
{
  const c3_y depths[] = {0, 1, 2, 30, 31, 32, 33, 62, 63, 64, 65, 127, 128};
  for ( c3_w i_w = 0; i_w < sizeof(depths); i_w++ ) {
    u3_atom a = u3qc_bex(depths[i_w]);
    if ( depths[i_w] ) a = u3i_vint(a);
    for ( c3_w j_w = 0; j_w < sizeof(depths); j_w++ ) {
      c3_w dep_w = depths[j_w];
      u3_atom b = u3qc_bex(dep_w);
      if ( dep_w && (i_w & 1) ) b = u3i_vint(b);
      u3_atom pro = u3qc_peg(a, b);
      c3_w len_w = dep_w + u3r_met(0, a);
      u3_assert(u3r_met(0, pro) == len_w);
      for ( c3_w bit_w = 0; bit_w < len_w; bit_w++ ) {
        c3_w want_w = (bit_w < dep_w) ? u3r_bit(bit_w, b)
                                      : u3r_bit(bit_w - dep_w, a);
        u3_assert(want_w == u3r_bit(bit_w, pro));
      }
      u3z(pro); u3z(b);
    }
    u3z(a);
  }
}

static c3_i
_test_mas(void)
{
  c3_i  ret_i = 1;
  u3_atom res;

  if ( 0x4000 != (res = u3qc_mas(0x8000)) ) {
    fprintf(stderr, "test mas fail: (mas 0x8000) != 0x4000: 0x'%"PRIxc3_w"'\r\n", res);
    ret_i = 0;
  }

  if ( 0x20000000 != (res = u3qc_mas(0x40000000)) ) {
    fprintf(stderr, "test mas fail: (mas 0x4000.0000) != 0x2000.0000: 0x%"PRIxc3_w"\r\n", res);
    ret_i = 0;
  }

  {
    u3_atom sam, pro;

    sam = u3qc_bex(36);
    pro = u3qc_bex(35);
    res = u3qc_mas(sam);

    if ( c3n == u3r_sing(pro, res) ) {
      c3_c* out_c;
      u3s_etch_ux_c(res, &out_c);
      fprintf(stderr, "test mas fail: (mas (bex 36)) != (bex 35): %s\r\n", out_c);
      c3_free(out_c);
      ret_i = 0;
    }

    u3z(res); u3z(sam); u3z(pro);

    sam = u3qc_bex(64);
    pro = u3qc_bex(63);
    res = u3qc_mas(sam);

    if ( c3n == u3r_sing(pro, res) ) {
      c3_c* out_c;
      u3s_etch_ux_c(res, &out_c);
      fprintf(stderr, "test mas fail: (mas (bex 64)) != (bex 63): %s\r\n", out_c);
      c3_free(out_c);
      ret_i = 0;
    }

    u3z(res); u3z(sam); u3z(pro);

    sam = u3qc_bex(65);
    pro = u3qc_bex(64);
    res = u3qc_mas(sam);

    if ( c3n == u3r_sing(pro, res) ) {
      c3_c* out_c;
      u3s_etch_ux_c(res, &out_c);
      fprintf(stderr, "test mas fail: (mas (bex 65)) != (bex 64): %s\r\n", out_c);
      c3_free(out_c);
      ret_i = 0;
    }

    u3z(res); u3z(sam); u3z(pro);
  }

  return ret_i;
}

/* _test_json_de_array(): a parse error inside an array returns ~, and the
** happy path still parses. The fix guards the error-path free of the
** array frame's borrowed tail pointer (#1142); this is a smoke test of
** the error path (the loom corruption it guards against is
** layout-dependent and only reliably bails on a large, populated loom).
*/
static c3_i
_test_json_de_array(void)
{
  c3_i ret_i = 1;

  {
    u3_noun inp = u3i_string("[1,2");
    u3_noun pro = u3qe_json_de(inp);

    if ( u3_nul != pro ) {
      fprintf(stderr, "json_de: unterminated array should be ~\r\n");
      ret_i = 0;
    }
    u3z(inp); u3z(pro);
  }

  {
    u3_noun inp = u3i_string("[1,2]");
    u3_noun pro = u3qe_json_de(inp);

    if ( (c3n == u3du(pro)) || (u3_nul != u3h(pro)) ) {
      fprintf(stderr, "json_de: happy path should parse to [~ json]\r\n");
      ret_i = 0;
    }
    u3z(inp); u3z(pro);
  }

  return ret_i;
}

// Exercise each short atom length and every escape position across the
// overlapping blocks at the end of a string.
static void
_test_json_en_string(void)
{
  c3_y bytes[40], expected[sizeof(bytes) + 3];
  for ( size_t len = 0; len <= sizeof(bytes); ++len ) {
    for ( size_t pos = 0; pos <= len; ++pos ) {
      size_t out = 0;
      expected[out++] = '"';
      for ( size_t i = 0; i < len; ++i ) {
        bytes[i] = (i == pos) ? '"' : (c3_y)(0x80 + i);
        if ( i == pos ) expected[out++] = '\\';
        expected[out++] = bytes[i];
      }
      expected[out++] = '"';
      u3_atom got = u3ke_json_en(u3nc(c3__s, u3i_bytes(len, bytes)));
      u3_atom want = u3i_bytes(out, expected);
      u3_assert(c3y == u3r_sing(got, want));
      u3z(got);
      u3z(want);
    }
  }
}

static c3_i
_test_json_de_string(void)
{
  const c3_w lengths[] = {7, 8, 1023, 1024, 1025};
  const c3_c suffix[] = "\\\"\\n\xc3\xa9\"";
  const c3_c decoded[] = "\"\n\xc3\xa9";
  c3_y text[1040], value[1040];
  c3_i ret_i = 1;

  for ( c3_w i = 0; i < c3_array_len(lengths); i++ ) {
    c3_w len = lengths[i];
    text[0] = '"';
    memset(text + 1, 'a', len);
    memcpy(text + 1 + len, suffix, sizeof(suffix) - 1);
    memset(value, 'a', len);
    memcpy(value + len, decoded, sizeof(decoded) - 1);

    u3_noun got = u3ke_json_de(u3i_bytes(len + sizeof(suffix), text));
    u3_noun want = u3nt(u3_nul, c3__s,
                        u3i_bytes(len + sizeof(decoded) - 1, value));
    ret_i &= c3y == u3r_sing(want, got);
    u3z(want); u3z(got);
  }
  return ret_i;
}

static c3_i
_test_json_de_object(void)
{
  // The first two keys share a mug. The last two share only a heap rank.
  const c3_c* keys[] = {"field-41314", "field-104476",
                        "field-116410", "field-149074"};
  u3_noun map = u3_nul;
  for ( c3_w i = 0; i < c3_array_len(keys); i++ ) {
    map = u3kdb_put(map, u3i_string(keys[i]), u3nc(c3__n, '1' + i));
  }
  u3_noun want = u3nc(u3_nul, u3nc(c3__o, map));
  u3_noun got = u3ke_json_de(u3i_string(
    "{\"field-149074\":4,\"field-104476\":[{\"x\":1}],"
    "\"field-41314\":1,\"field-116410\":3,\"field-104476\":2}"));
  c3_i ret_i = c3y == u3r_sing(want, got);
  u3z(want); u3z(got);
  return ret_i;
}

static c3_i
_cut_check(c3_g a_g, u3_atom b, u3_atom c, u3_atom d,
           u3_atom exp, const c3_c* cas_c)
{
  u3_atom pro = u3qc_cut(a_g, b, c, d);
  c3_i  ret_i = 1;

  if ( c3n == u3r_sing(exp, pro) ) {
    fprintf(stderr, "test cut fail: %s\r\n", cas_c);
    u3m_p("expected", exp);
    u3m_p("got", pro);
    ret_i = 0;
  }

  u3z(b); u3z(c); u3z(exp); u3z(pro);
  return ret_i;
}

static c3_i
_test_hike(void)
{
  u3_noun edits = u3nl(u3nt(1, 1, 9), u3nt(4, 1, 11), u3nt(5, 1, 12),
                       u3nt(4, 1, 13), u3nt(3, 0, 3), u3nt(7, 1, 14));
  u3_noun merged = u3nc(u3nt(1, 11, 12), u3nc(0, 3));
  u3_noun root = u3nt(10, u3nc(1, merged), u3nc(0, 6));
  u3_noun want = u3nt(10, u3nt(7, 1, 14), root);
  u3_noun got = u3qf_hike(6, edits);
  c3_i ret_i = c3y == u3r_sing(want, got);
  u3z(edits); u3z(want); u3z(got);

  u3_atom left = u3qc_bex(71);
  u3_atom right = u3qa_inc(left);
  edits = u3nl(u3nt(right, 1, 36), u3nt(left, 1, 35));
  want = u3nt(10, u3nc(u3qc_bex(70), u3nt(1, 35, 36)), u3nc(0, 6));
  got = u3qf_hike(6, edits);
  ret_i &= c3y == u3r_sing(want, got);
  u3z(edits); u3z(want); u3z(got);
  return ret_i;
}

static c3_i
_test_noun_order(void)
{
  u3_noun a = u3i_string("abcdefghijkl");
  u3_noun b = u3i_string("abcdefghijkl");
  u3_noun x = u3nc(u3k(a), 256);
  u3_noun y = u3nc(u3k(b), 1);
  u3_noun z = u3nc(u3k(b), 256);

  c3_i ret_i = (c3y == u3qc_aor(0, 256)) && (c3n == u3qc_aor(256, 0))
            && (c3y == u3qc_aor(a, b)) && (c3y == u3qc_dor(a, b))
            && (c3y == u3qc_aor(x, z)) && (c3y == u3qc_dor(x, z))
            && (c3y == u3qc_aor(x, y)) && (c3n == u3qc_dor(x, y))
            && (c3n == u3qc_aor(y, x)) && (c3y == u3qc_dor(y, x))
            && (c3y == u3qc_dor(a, x)) && (c3n == u3qc_aor(x, a));

  u3z(x); u3z(y); u3z(z); u3z(a); u3z(b);
  return ret_i;
}

static void
_test_can(void)
{
  u3_atom dat = u3qc_bex(100);
  u3_noun lis = u3nc(u3nc(13, dat), u3_nul);
  u3_atom all = u3qc_can(3, lis);
  u3_assert(all == dat);
  u3z(lis);

  lis = u3nc(u3nc(100, u3k(all)), u3_nul);
  u3_assert(0 == u3qc_can(0, lis));
  u3z(lis);
  u3_assert(1 == u3r_bit(100, all));
  u3z(all);

  lis = u3nq(u3nc(1, 0x1234), u3nc(0, 42), u3nc(7, 0x56), u3_nul);
  lis = u3nc(u3nc(5, 0xab), lis);
  c3_y    byt_y[] = {0xab, 0, 0, 0, 0, 0x34, 0x56};
  u3_atom     pro = u3qc_can(3, lis);
  u3_atom     exp = u3i_bytes(sizeof(byt_y), byt_y);
  u3_assert(c3y == u3r_sing(pro, exp));
  u3z(lis); u3z(pro); u3z(exp);
}

static c3_i
_test_cut(void)
{
  c3_i    ret_i = 1;
  u3_atom d     = u3qc_bex(100);   //  101 bits

  ret_i &= _cut_check(0, 0, 0, d, 0, "zero width");
  ret_i &= _cut_check(0, 100, 1, d, 1, "top bit");
  ret_i &= _cut_check(0, 101, 1, d, 0, "past the end");
  ret_i &= _cut_check(0, 0, 101, d, u3k(d), "whole atom");
  ret_i &= _cut_check(0, 64, 1000, d, u3qc_bex(36), "clamped width");

  //  an offset or width wider than a word used to bail %fail;
  //  hoon's +cut gives 0 or the rest of the atom
  //
  ret_i &= _cut_check(0, 0, u3qc_bex(40), d, u3k(d), "huge width");
  ret_i &= _cut_check(0, 64, u3qc_bex(40), d, u3qc_bex(36),
                      "huge width at offset");
  ret_i &= _cut_check(0, u3qc_bex(40), 1, d, 0, "huge offset");
  ret_i &= _cut_check(0, u3qc_bex(40), u3qc_bex(40), d, 0,
                      "huge offset and width");

  //  .b + .c used to wrap around a word and skip the clamp
  //
  ret_i &= _cut_check(0, 64, u3i_word((c3_w)0 - 16), d, u3qc_bex(36),
                      "width that wraps");

  u3z(d);
  return ret_i;
}

static c3_i
_test_rub(void)
{
  c3_i ret_i = 1;

  //  40 leading zeros claim a 2^39-bit value: the jet used to bail
  //  %fail, which +mole can't catch.  hoon gives [(add 80 (bex 39)) 0]
  //
  {
    u3_atom b   = u3qc_bex(40);
    u3_atom e   = u3qc_bex(39);
    u3_noun pro = u3qe_rub(0, b);
    u3_noun exp = u3nc(u3qa_add(80, e), 0);

    if ( c3n == u3r_sing(exp, pro) ) {
      fprintf(stderr, "test rub fail: (rub 0 (bex 40))\r\n");
      u3m_p("got", pro);
      ret_i = 0;
    }

    u3z(b); u3z(e); u3z(pro); u3z(exp);
  }

  //  a well-formed +mat still decodes
  //
  {
    u3_noun mat = u3qe_mat(c3__ames);
    u3_noun pro = u3qe_rub(0, u3t(mat));
    u3_noun exp = u3nc(u3k(u3h(mat)), c3__ames);

    if ( c3n == u3r_sing(exp, pro) ) {
      fprintf(stderr, "test rub fail: (rub 0 q:(mat %%ames))\r\n");
      u3m_p("got", pro);
      ret_i = 0;
    }

    u3z(mat); u3z(pro); u3z(exp);
  }

  return ret_i;
}

/* _lug_check(): run +lug on [e a] with f32 options, compare to [exp].
**   p=24, v=-149, w=253, so emx is --104 and lfn is [--104 0xff.ffff].
**   @s atoms: --n is 2n, -n is 2n-1.
*/
static c3_i
_lug_check(c3_m t_m, c3_w e_w, c3_w a_w, u3_noun exp, const c3_c* cas_c)
{
  u3_noun a   = u3nc(e_w, a_w);
  u3_noun b   = u3nt(u3nt(24, 297, 253), c3__z, c3__d);
  u3_noun pro = u3qef_lug(a, b, t_m, c3y);
  c3_i  ret_i = 1;

  if ( c3n == u3r_sing(exp, pro) ) {
    fprintf(stderr, "test lug fail: %s\r\n", cas_c);
    u3m_p("expected", exp);
    u3m_p("got", pro);
    ret_i = 0;
  }

  u3z(a); u3z(b); u3z(exp); u3z(pro);
  return ret_i;
}

static c3_i
_test_lug(void)
{
  c3_i ret_i = 1;

  //  2 * MAX (exponent --105) overflows: toward zero saturates,
  //  every other direction gives infinity (urbit/urbit#7426)
  //
  ret_i &= _lug_check(c3__fl, 210, 0xffffff,
                      u3nq(c3__f, c3y, 208, 0xffffff), "%fl overflow");
  ret_i &= _lug_check(c3__sm, 210, 0xffffff,
                      u3nq(c3__f, c3y, 208, 0xffffff), "%sm overflow");
  ret_i &= _lug_check(c3__ce, 210, 0xffffff, u3nc(c3__i, c3y), "%ce overflow");
  ret_i &= _lug_check(c3__lg, 210, 0xffffff, u3nc(c3__i, c3y), "%lg overflow");
  ret_i &= _lug_check(c3__ne, 210, 0xffffff, u3nc(c3__i, c3y), "%ne overflow");

  //  MAX itself is in range in every direction
  //
  ret_i &= _lug_check(c3__fl, 208, 0xffffff,
                      u3nq(c3__f, c3y, 208, 0xffffff), "%fl max");
  ret_i &= _lug_check(c3__ce, 208, 0xffffff,
                      u3nq(c3__f, c3y, 208, 0xffffff), "%ce max");

  return ret_i;
}

// Individual puts independently specify the entire canonical tree and the
// winning map value for every key, including distinct keys with equal mugs.
static void
_test_bulk_trees(void)
{
  const unsigned sizes[] = {0, 1, 2, 31, 32, 33, 63, 64, 65, 255, 1024};
  for ( size_t i = 0; i < sizeof(sizes) / sizeof(*sizes); i++ ) {
    u3_noun keys = u3_nul, pairs = u3_nul, set = u3_nul, map = u3_nul;
    for ( unsigned j = sizes[i]; j > 0; --j ) {
      u3_noun key;
      switch ( j % 7 ) {
        case 0: key = u3i_chub(UINT64_C(0xc001d00d0000b33f)); break;
        case 1: key = u3i_chub(UINT64_C(0xc001d00d00012a3e)); break;
        case 2: key = u3nc(j % 11, j % 5); break;
        case 3: case 4: key = 0; break;
        default: key = j; break;
      }
      keys = u3nc(u3k(key), keys);
      pairs = u3nc(u3nc(key, j), pairs);
    }
    for ( u3_noun rest = pairs; rest; rest = u3t(rest) ) {
      u3_noun pair = u3h(rest), key = u3h(pair);
      u3_noun next_set = u3qdi_put(set, key);
      u3_noun next_map = u3qdb_put(map, key, u3t(pair));
      u3z(set); u3z(map);
      set = next_set; map = next_map;
    }
    u3_noun built_set = u3qdi_gas(u3_nul, keys);
    u3_noun built_map = u3qdb_gas(u3_nul, pairs);
    u3_assert(c3y == u3qdi_apt(built_set));
    u3_assert(c3y == u3qdb_apt(built_map));
    u3_assert(c3y == u3r_sing(set, built_set));
    u3_assert(c3y == u3r_sing(map, built_map));
    // Retain a key absent from the batch and replace the value at key zero.
    u3_noun seed_set = u3qdi_put(0, 8192);
    u3_noun seed_map = u3kdb_put(u3qdb_put(0, 8192, 5), 0, 7);
    u3_noun want_set = u3qdi_put(set, 8192);
    u3_noun want_map = u3k(seed_map);
    for ( u3_noun rest = pairs; rest; rest = u3t(rest) ) {
      u3_noun pair = u3h(rest);
      u3_noun next = u3qdb_put(want_map, u3h(pair), u3t(pair));
      u3z(want_map);
      want_map = next;
    }
    u3_noun updated = u3qdb_gas(seed_map, pairs);
    u3_assert(c3y == u3r_sing(want_map, updated));
    u3_assert(7 == u3qdb_git(seed_map, 0));
    u3z(updated);
    updated = u3qdi_gas(seed_set, keys);
    u3_assert(c3y == u3r_sing(want_set, updated));
    u3z(updated); u3z(want_set); u3z(want_map); u3z(seed_set); u3z(seed_map);
    u3_noun edited = u3qdb_put(map, map ? u3h(u3h(map)) : 0, 99);
    u3_noun merged = u3qdb_uni(map, edited);
    u3_assert(merged == edited);
    u3z(merged); u3z(edited);
    u3_noun projected = u3qdb_key(map);
    u3_assert(c3y == u3r_sing(projected, set));
    u3z(projected);
    u3z(built_set); u3z(built_map);
    u3z(set); u3z(map); u3z(keys); u3z(pairs);
  }
  // Set put can find the root without inspecting its malformed branches.
  u3_noun malformed = u3nc(42, 99);
  u3_noun batch = u3qb_reap(100, 42);
  u3_noun found = u3qdi_gas(malformed, batch);
  u3_assert(found == malformed);
  u3z(found); u3z(batch); u3z(malformed);

  // The ordered cursor can reject an out-of-order node after producing a
  // prefix. Replay the original puts on the supplied tree in that case.
  u3_noun unordered = u3nt(42, u3nt(7, 0, 0), u3nt(7, 0, 0));
  u3_noun updates = 0, sequential = u3k(unordered);
  for ( c3_w i = 128; i; --i ) {
    updates = u3nc(i, updates);
  }
  for ( u3_noun rest = updates; rest; rest = u3t(rest) ) {
    sequential = u3kdi_put(sequential, u3k(u3h(rest)));
  }
  found = u3qdi_gas(unordered, updates);
  u3_assert(c3y == u3r_sing(sequential, found));
  u3z(found); u3z(sequential); u3z(updates); u3z(unordered);

  // Equal heap priorities for different mugs. gor places 136618 first,
  // while the mor tie is decided by dor in favor of 114115.
  u3_noun x = 114115, y = 136618;
  u3_assert(u3r_mug(x) > u3r_mug(y));
  u3_assert(u3r_mug_word(u3r_mug(x)) == u3r_mug_word(u3r_mug(y)));
  u3_noun tie_keys = u3nc(y, u3nc(x, 0));
  u3_noun tie_set = u3qdi_gas(0, tie_keys);
  u3_noun tie_want = u3nt(x, u3nt(y, 0, 0), 0);
  u3_assert(c3y == u3r_sing(tie_set, tie_want));
  u3_assert(c3y == u3qdi_apt(tie_set));
  u3z(tie_keys); u3z(tie_set); u3z(tie_want);

  // Kernel 140 accepts equal keys. The current set validator rejects them.
  u3_noun a = 0, b = 0;
  for ( c3_w i = 0; i < 96; ++i ) {
    a = u3nc(i, a);
    b = u3nc(i, b);
  }
  u3_noun duplicates = u3nt(a, u3nt(b, 0, 0), 0);
  u3_noun core = u3nq(0, 0, 0, u3nc(duplicates, 0));
  u3_assert(c3n == u3qdi_apt(duplicates));
  u3_assert(c3y == u3wdi_apt_140(core));
  u3z(core);

  // A heap-order violation decides the result before the child's shape.
  u3_noun bad = u3nt(y, u3nc(x, 123), 456);
  u3_assert(c3n == u3qdi_apt(bad));
  u3z(bad);

  // A noncanonical map can place the same key on either side.
  u3_noun list = u3nc(4, u3nc(7, 0));
  u3_noun expected = u3qdi_gas(0, list);
  u3_noun tree = u3nt(u3nc(7, 0), u3nt(u3nc(7, 1), 0, 0),
                                    u3nt(u3nc(4, 2), 0, 0));
  u3_noun actual = u3qdb_key(tree);
  u3_assert(c3n == u3qdb_apt(tree));
  u3_assert(c3y == u3r_sing(expected, actual));
  u3z(list); u3z(expected); u3z(tree); u3z(actual);

  // Distinct keys with a long common prefix can tie in both tree orders.
  a = u3i_chub(UINT64_C(0xc001d00d0000b33f));
  b = u3i_chub(UINT64_C(0xc001d00d00012a3e));
  for ( c3_w i = 0; i < 96; ++i ) {
    a = u3nc(i, a);
    b = u3nc(i, b);
  }
  u3_assert(u3r_mug(a) == u3r_mug(b));
  tree = u3kdb_put(u3kdb_put(0, u3k(a), 8), u3k(b), 9);
  expected = u3kdi_put(u3kdi_put(0, a), b);
  actual = u3qdb_key(tree);
  u3_assert(c3y == u3r_sing(expected, actual));
  u3z(tree); u3z(expected); u3z(actual);
}

// Shared input subtrees appear at both positions in the output. On a
// child road the key is senior; on its own road each list head owns it.
static void
_test_tree_tap(void)
{
  u3_assert(u3_nul == u3qdi_tap(u3_nul));
  u3_noun key = u3nc(42, 7);
  u3_noun tree = u3nt(u3k(key), 0, 0);
  for ( c3_w i = 1; i <= 10; ++i ) tree = u3nt(i, u3k(tree), tree);
  u3m_hate(0);
  u3_noun senior = u3m_love(u3qdi_tap(tree));
  u3_noun list = u3kdi_tap(tree);
  u3_noun at = list, other = senior;
  for ( c3_w i = 1; i < 2048; ++i ) {
    u3_noun want = (i & 1) ? key : __builtin_ctz(i);
    u3_assert(u3h(at) == want && u3h(other) == want);
    at = u3t(at);
    other = u3t(other);
  }
  u3_assert(!at && !other);
  u3z(senior); u3z(list);
  u3_assert(u3a_use(key) == 1);
  u3z(key);

  // A sand cell can hold a counted key from the same road.
  c3_w san_w = u3C.san_w;
  u3C.san_w = 1;
  u3m_hate(0);
  key = u3qc_bex(u3a_sand_big * 64);
  tree = u3nt(key, 0, 0);
  u3_assert(u3a_in_sand(u3R, tree) && !u3a_in_sand(u3R, key));
  list = u3qdi_tap(tree);
  u3_assert(u3h(list) == key && !u3t(list) && u3a_use(key) == 2);
  u3z(list); u3z(tree);
  u3z(u3m_love(0));
  u3C.san_w = san_w;

  // Reverse in-order includes every node of an uneven tree, without
  // requiring a native stack frame per level.
  tree = u3_nul;
  for ( c3_w i = 1; i <= 8192; ++i ) tree = u3nt(i, tree, u3nt(i + 8192, 0, 0));
  list = u3kdi_tap(tree);
  at = list;
  for ( c3_w i = 8192; i; --i ) {
    u3_assert(u3h(at) == i + 8192 && u3h(u3t(at)) == i);
    at = u3t(u3t(at));
  }
  u3_assert(!at);
  u3z(list);

  u3_noun bad = u3nt(7, u3nt(8, 0, u3nc(9, 10)), u3nt(11, 0, 0));
  u3_noun err = u3m_soft(0, u3qdi_tap, bad);
  u3_assert(c3__exit == u3h(err));
  u3z(err);
}

static void
_test_tree_find(void)
{
  u3_noun a = u3i_chub(UINT64_C(0xc001d00d0000b33f));
  u3_noun b = u3i_chub(UINT64_C(0xc001d00d00012a3e));
  u3_assert(u3r_mug(a) == u3r_mug(b));
  u3_noun map = u3kdb_put(u3kdb_put(0, u3k(a), 0), u3k(b), u3k(b));
  u3_assert(0 == u3qdb_git(map, a));
  u3_assert(u3_none == u3qdb_git(map, 0));
  u3_assert(c3y == u3qdb_has(map, b));

  // Deletion distinguishes the keys even though both treap ranks collide.
  u3_noun rest = u3qdb_del(map, a);
  u3_noun want = u3qdb_put(0, b, b);
  u3_assert(c3y == u3r_sing(rest, want));
  u3z(rest); u3z(want);

  // The result owns its value after both the map and the key are released.
  u3_noun got = u3kdb_get(map, b);
  u3_assert(u3r_chub(0, got) == UINT64_C(0xc001d00d00012a3e));
  u3z(got);

  // An equal root returns before its branches are inspected.
  u3_noun set = u3nc(a, 17);
  u3_noun key = u3i_chub(UINT64_C(0xc001d00d0000b33f));
  u3_assert(c3y == u3qdi_has(set, key));
  u3z(set); u3z(key);
}

static void
_test_put_rotation(void)
{
  // An equal-key put still rotates an out-of-order ancestor.
  u3_noun top = 1, key = 2;
  if ( c3y == u3qc_mor(top, key) ) {
    top = 2;
    key = 1;
  }
  c3_o left_o = u3qc_gor(key, top);
  for ( c3_t map_t = 0; map_t < 2; map_t++ ) {
    u3_noun node = map_t ? u3nc(top, 10) : top;
    u3_noun item = map_t ? u3nc(key, 20) : key;
    u3_noun child = u3nt(u3k(item), 0, 0);
    u3_noun tree = (c3y == left_o) ? u3nt(u3k(node), child, 0)
                                   : u3nt(u3k(node), 0, child);
    u3_noun leaf = u3nt(node, 0, 0);
    u3_noun want = (c3y == left_o) ? u3nt(item, 0, leaf)
                                   : u3nt(item, leaf, 0);
    u3_noun got = map_t ? u3qdb_put(tree, key, 20) : u3qdi_put(tree, key);
    u3_assert(c3y == u3r_sing(got, want));
    u3z(got); u3z(want); u3z(tree);
  }
}

static void
_test_bif_del(void)
{
  u3_noun map = 0, set = 0;
  for ( c3_w i = 0; i < 64; i++ ) {
    map = u3kdb_put(map, i, i + 1);
    set = u3kdi_put(set, i);
  }

  for ( c3_w key = 0; key <= 64; key++ ) {
    u3_noun maps[2] = {0}, sets[2] = {0};
    for ( c3_w i = 0; i < 64; i++ ) {
      if ( i != key ) {
        c3_o side = u3qc_gor(i, key);
        maps[side] = u3kdb_put(maps[side], i, i + 1);
        sets[side] = u3kdi_put(sets[side], i);
      }
    }
    u3_noun m = u3qdb_bif(map, key);
    u3_noun t = u3qdi_bif(set, key);
    u3_assert(c3y == u3r_sing(u3h(m), maps[0]));
    u3_assert(c3y == u3r_sing(u3t(m), maps[1]));
    u3_assert(c3y == u3r_sing(u3h(t), sets[0]));
    u3_assert(c3y == u3r_sing(u3t(t), sets[1]));
    u3z(m); u3z(t);

    m = u3qdb_del(map, key); t = u3qdi_del(set, key);
    u3_noun want_m = u3qdb_uni(maps[0], maps[1]);
    u3_noun want_t = u3qdi_uni(sets[0], sets[1]);
    u3_assert(c3y == u3r_sing(m, want_m) && c3y == u3r_sing(t, want_t));
    if ( key == 64 ) u3_assert(m == map && t == set);
    u3z(m); u3z(t); u3z(want_m); u3z(want_t);
    u3z(maps[0]); u3z(maps[1]); u3z(sets[0]); u3z(sets[1]);
  }
  u3z(map); u3z(set);
}

static void
_test_tree_union(void)
{
  u3_noun a = 0, b = 0, want = 0;
  for ( c3_w i = 0; i < 2048; ++i ) {
    u3_noun key = i;
    switch ( i ) {
      case 0: key = u3i_chub(UINT64_C(0xc001d00d0000b33f)); break;
      case 1: key = u3i_chub(UINT64_C(0xc001d00d00012a3e)); break;
      case 2: key = 114115; break;
      case 3: key = 136618; break;
    }
    if ( !(i & 1) || !(i % 5) ) a = u3kdb_put(a, u3k(key), 11);
    if ( (i & 1) || !(i % 5) ) b = u3kdb_put(b, u3k(key), 22);
    want = u3kdb_put(want, key, ((i & 1) || !(i % 5)) ? 22 : 11);
  }
  u3_noun got = u3qdb_uni(a, b);
  u3_assert(c3y == u3r_sing(got, want));
  u3z(got);

  // Independently allocated equal keys may exceed the streaming tie budget.
  u3_noun ka = 0, kb = 0;
  for ( c3_w i = 0; i < 96; ++i ) {
    ka = u3nc(i, ka);
    kb = u3nc(i, kb);
  }
  a = u3kdb_put(a, ka, 33);
  b = u3kdb_put(b, u3k(kb), 44);
  want = u3kdb_put(want, kb, 44);
  u3_noun keys = u3qdb_key(want);
  got = u3kdi_uni(u3qdb_key(a), u3qdb_key(b));
  u3_assert(c3y == u3r_sing(got, keys));
  u3z(got); u3z(keys);

  got = u3kdb_uni(a, b);
  u3_assert(c3y == u3r_sing(got, want));
  u3z(got); u3z(want);

  // Equal roots descend even when the input does not have canonical set order.
  a = 0; b = u3nt(1, 0, 0);
  for ( c3_w i = 0; i < 192; ++i ) {
    a = u3nt(7, a, 0);
    b = u3nt(7, b, 0);
  }
  got = u3qdi_uni(a, b);
  u3_assert(c3y == u3r_sing(got, b));
  u3z(got); u3z(a); u3z(b);
}

static void
_test_tree_difference(void)
{
  for ( c3_t map_t = 0; map_t < 2; map_t++ ) {
    u3_noun lo = map_t ? u3nc(1, 11) : 1;
    u3_noun hi = map_t ? u3nc(4, 44) : 4;
    // gor orders 1, 2, 4. Joining across the absent key promotes 4 by mor.
    u3_noun tree = u3nt(u3k(lo), 0, u3nt(u3k(hi), 0, 0));
    u3_noun mask = u3nt(map_t ? u3nc(2, 22) : 2, 0, 0);
    u3_noun want = u3nt(hi, u3nt(lo, 0, 0), 0);
    u3_noun got = map_t ? u3qdb_dif(tree, mask) : u3qdi_dif(tree, mask);
    u3_assert(c3y == u3r_sing(got, want));
    u3z(got); u3z(want); u3z(mask); u3z(tree);
  }
}

static void
_test_tree_intersection(void)
{
  u3_noun maps[2] = {0}, sets[2] = {0};
  u3_noun common = 0, values[2] = {0};
  for ( c3_w i = 0; i < 1024; ++i ) {
    for ( c3_w side = 0; side < 2; ++side ) {
      if ( (i & 1) == side || !(i % 3) ) {
        maps[side] = u3kdb_put(maps[side], i, i + side);
        sets[side] = u3kdi_put(sets[side], i);
      }
      if ( !(i % 3) ) values[side] = u3kdb_put(values[side], i, i + side);
    }
    if ( !(i % 3) ) common = u3kdi_put(common, i);
  }
  for ( c3_w side = 0; side < 2; ++side ) {
    u3_noun map = u3qdb_int(maps[1 - side], maps[side]);
    u3_noun set = u3qdi_int(sets[1 - side], sets[side]);
    u3_assert(c3y == u3r_sing(map, values[side]));
    u3_assert(c3y == u3r_sing(set, common));
    u3z(map); u3z(set);
  }
  u3_noun leaf = u3kdb_put(0, 27, 42);
  u3_noun from_tree = u3qdb_int(leaf, maps[0]);
  u3_noun from_leaf = u3qdb_int(maps[0], leaf);
  u3_assert(27 == u3t(u3h(from_tree)));
  u3_assert(c3y == u3r_sing(from_leaf, leaf));
  u3z(from_tree); u3z(from_leaf); u3z(leaf); u3z(common);
  for ( c3_w side = 0; side < 2; ++side ) {
    u3z(maps[side]); u3z(sets[side]); u3z(values[side]);
  }
}

static void
_test_arm_axes(void)
{
  u3_noun gen = u3nc(c3__dtls, 0);
  u3_noun hit = u3nt(u3nc('x', u3k(gen)), 0, 0);
  u3_noun miss = u3nt(u3nc('z', u3k(gen)), 0, 0);
  u3_atom axe = 1;
  u3_noun dab = u3k(hit);

  //  Single-child and two-child steps span several axis chunks.
  //
  for ( c3_w i = 0; i < 100; ++i ) {
    c3_w key = i + 256;
    c3_t left_t = (c3y == u3qc_gor('x', key));
    u3_noun other = (i % 3) ? u3k(miss) : 0;
    u3_noun step = other ? (left_t ? 6 : 7) : 3;
    dab = u3nt(u3nc(key, u3k(gen)), left_t ? dab : other, left_t ? other : dab);
    u3_atom next = u3qc_peg(step, axe);
    u3z(axe); axe = next;
  }
  u3_post cap = u3R->cap_p;
  u3_noun want = u3nt(0, u3k(axe), u3k(gen));
  u3_noun got = u3qf_look('x', dab);
  u3_assert(c3y == u3r_sing(want, got) && cap == u3R->cap_p);
  u3z(want); u3z(got);

  for ( c3_t note_t = 0; note_t < 2; ++note_t ) {
    u3_noun empty = note_t ? u3nc(0, 0) : 0;
    u3_noun arm = note_t ? u3nc(0, u3k(dab)) : u3k(dab);
    u3_noun dom = u3nt(u3nc('a', arm), 0, 0);
    u3_noun absent = u3nt(u3nc('b', u3k(empty)), 0, 0);
    u3_atom path = u3k(axe);
    for ( c3_w i = 0; i < 83; ++i ) {
      u3_noun entry = u3nc(i, u3k(empty));
      dom = (i & 1) ? u3nt(entry, dom, u3k(absent))
                    : u3nt(entry, u3k(absent), dom);
      u3_atom next = u3qc_peg((i & 1) ? 6 : 7, path);
      u3z(path); path = next;
    }
    want = u3nt(0, path, u3k(gen));
    got = note_t ? u3qf_loot_136('x', dom) : u3qf_loot('x', dom);
    u3_assert(c3y == u3r_sing(want, got) && cap == u3R->cap_p);
    u3_assert(0 == (note_t ? u3qf_loot_136('q', dom) : u3qf_loot('q', dom)));
    u3_assert(cap == u3R->cap_p);
    u3z(got); u3z(want); u3z(dom); u3z(absent); u3z(empty);
  }

  //  A chapter's own match precedes matches in its children.
  //
  u3_noun root = u3nt(u3nc('a', u3k(hit)), u3nt(u3nc('b', u3k(hit)), 0, 0), 0);
  got = u3qf_loot('x', root);
  want = u3nt(0, 2, u3k(gen));
  u3_assert(c3y == u3r_sing(want, got));
  // The same tree has different arms under the two chapter layouts.
  u3_noun alt = u3nc(c3__dtls, 1);
  u3_noun both = u3nt(u3nc('x', u3k(gen)), u3nc('x', u3k(alt)), u3nc(0, 0));
  u3_noun dom = u3nt(u3nc('a', both), 0, 0);
  u3_noun empty = u3nt(u3nc('b', 0), 0, 0);
  u3_noun named = u3nt(u3nc('c', u3nt(u3nc(u3qc_bex(80), u3k(gen)), 0, 0)), 0, 0);
  c3_w san_w = u3C.san_w;
  u3C.san_w = 1;
  u3m_hate(0);
  u3a_child_road* outer = (u3a_child_road*)u3R;
  u3_noun local_root = u3nc(1, 2);
  u3_assert(u3a_in_sand(u3R, local_root));
  u3_assert(c3n == u3a_is_ancestor(u3R, local_root));
  u3_assert(c3y == u3a_is_ancestor(u3R, dom));
  for ( c3_w i = 0; i < 8; i++ ) {
    u3m_hate(0);
    u3_assert(c3y == u3a_is_ancestor(u3R, local_root));
    u3_noun query = u3qc_bex(80 + (i & 1));
    u3_noun local = u3nt(u3nc('a', u3nt(u3nc('x', u3nc(0, i)), 0, 0)), 0, 0);
    u3m_hate(0);
    c3_t note_t = (i >> 1) & 1;
    u3_noun res = note_t ? u3qf_loot_136('x', dom) : u3qf_loot('x', dom);
    if ( !i && outer->arm_slots_s > 1 ) {
      u3a_arm_entry* tab = u3to(u3a_arm_entry, outer->road.bas_p);
      c3_w j = 0;
      while ( j < outer->arm_slots_s && tab[j].dom != dom ) ++j;
      u3_assert(j < outer->arm_slots_s && tab[j].arm == gen);
    }
    u3_assert(u3h(u3t(res)) == (note_t ? 1 : 2));
    u3_assert(c3y == u3r_sing(u3t(u3t(res)), note_t ? alt : gen));
    u3_assert(0 == u3qf_loot('x', empty));
    u3z(res);
    // Siblings share home lookups. The middle road can reuse addresses for
    // both a different name on a home tree and a different tree of its own.
    res = u3qf_loot(query, named);
    u3_assert((0 != res) == !(i & 1));
    u3z(res);
    res = u3qf_loot('x', local);
    u3_assert(i == u3t(u3t(u3t(res))));
    u3z(res);
    u3z(u3m_love(0));
    u3z(local); u3z(query);
    u3z(u3m_love(0));
  }
  u3z(local_root);
  u3z(u3m_love(0));
  u3C.san_w = san_w;
  u3z(named);
  u3z(dom); u3z(empty); u3z(alt);
  u3z(want); u3z(got); u3z(root); u3z(axe); u3z(dab); u3z(hit); u3z(miss); u3z(gen);
}

static void
_check_fond_van(c3_y kel_y, u3_noun van, u3_noun wing, u3_weak want)
{
  u3_noun cor = u3nt(0, u3nc(c3__read, wing), van);
  u3_weak got = (135 == kel_y) ? u3wfu_fond_135(cor) : u3wfu_fond_137(cor);
  u3_weak hit = (135 == kel_y) ? u3wfu_find_135(cor) : u3wfu_find_137(cor);
  if ( want != u3_none && c3y == u3du(want) && c3y == u3h(want) ) {
    u3_assert(hit != u3_none && c3y == u3r_sing(hit, want));
    u3z(hit);
  }
  else u3_assert(hit == u3_none);
  if ( want == u3_none ) u3_assert(got == u3_none);
  else {
    u3_assert(got != u3_none && c3y == u3r_sing(got, want));
    u3z(got);
    u3z(want);
  }
  u3z(cor);
}

static void
_check_fond(u3_noun sut, u3_noun wing, u3_weak want)
{
  _check_fond_van(137, u3nt(0, sut, 0), wing, want);
}

static void
_check_peek(u3_noun sut, u3_noun way, u3_atom axe, u3_weak want)
{
  u3_noun cor = u3nt(0, u3nc(way, axe), u3nt(0, sut, 0));
  u3_weak got = u3wfu_peek(cor);
  if ( want == u3_none ) u3_assert(got == u3_none);
  else {
    u3_assert(got != u3_none && c3y == u3r_sing(want, got));
    u3z(got); u3z(want);
  }
  u3z(cor);
}

static void
_check_play(u3_noun sut, u3_noun gen, c3_o vet, u3_weak want)
{
  u3_noun van = u3nt(0, sut, u3nc(u3nt(0, 0, vet), 0));
  u3_noun cor = u3nt(0, gen, van);
  u3_weak got = u3wfu_play_135(cor);
  if ( want == u3_none ) u3_assert(got == u3_none);
  else {
    u3_assert(got != u3_none && c3y == u3r_sing(want, got));
    u3z(got); u3z(want);
  }
  u3z(cor);
}

static void
_test_chip(void)
{
  u3_noun ref = u3nt(c3__cell, c3__noun, c3__noun);
  u3_noun van = u3nt(0, u3k(ref), 0);
  u3_noun slot = u3nc(0, 1);
  u3_noun call = u3nt(c3__cncl, u3k(slot), u3nc(u3k(slot), 0));
  struct { u3_noun gen; u3_weak expected; } cases[] = {
    {u3nt(c3__dbug, 0, call), ref},
    {u3nc(c3__wing, u3nc('a', 0)), ref},
    {u3nt(c3__tsls, u3k(slot), u3k(slot)), ref},
    {u3nt(c3__dtts, u3k(slot), u3k(slot)), ref},
    {u3nt(c3__wtts, 0, 0), u3_none},
    {u3nc(c3__wtzp, u3k(slot)), u3_none},
    {u3nt(c3__cncl, u3k(slot), u3nc(u3k(slot), 1)), u3_none},
    {u3nc(c3__dbug, 0), u3_none},
  };
  for ( c3_w i = 0; i < sizeof(cases) / sizeof(*cases); ++i ) {
    for ( c3_w how = 0; how <= 2; ++how ) {
      u3_noun cor = u3nt(0, u3nc(how, u3k(cases[i].gen)), u3k(van));
      u3_weak pro = u3wfu_chip_135(cor);
      u3z(cor);
      u3_assert(pro == (how <= 1 ? cases[i].expected : u3_none));
      if ( pro != u3_none ) u3z(pro);
    }
    u3z(cases[i].gen);
  }
  u3z(slot); u3z(van); u3z(ref);
}

static void
_check_chip_literal(u3_noun van, u3_noun spec, u3_noun wing,
                    u3_weak gain, u3_weak lose)
{
  u3_noun gen = u3nt(c3__wtts, spec, wing);
  for ( c3_o how = c3y; how <= c3n; ++how ) {
    u3_weak want = how == c3y ? gain : lose;
    u3_noun cor = u3nt(0, u3nc(how, u3k(gen)), u3k(van));
    u3_weak pro = u3wfu_chip_135(cor);
    u3_assert(pro == want || (pro != u3_none && want != u3_none &&
                              c3y == u3r_sing(pro, want)));
    if ( pro != u3_none ) u3z(pro);
    if ( want != u3_none ) u3z(want);
    u3z(cor);
  }
  u3z(gen); u3z(van);
}

static void
_test_chip_literal(void)
{
  u3_noun nil = u3nt(c3__atom, 'n', u3nc(0, 0));
  u3_noun val = u3i_chub(1ULL << 45);
  u3_noun lit = u3nt(c3__leaf, c3__ud, u3k(val));
  u3_noun atom = u3nt(c3__atom, c3__ud, u3nc(0, val));
  u3_noun pair = u3nt(c3__cell, c3__noun, c3__noun);
  u3_noun fork = u3qf_forq(pair, atom);
  u3_noun sut = u3nt(c3__cell, u3k(pair), u3nt(c3__face, 'x', fork));
  u3_noun van = u3nt(0, sut, u3nc(u3nt(0, 0, c3y), 0));
  _check_chip_literal(u3k(van), u3nt(c3__dbug, 0, u3k(lit)), u3nc('x', 0),
                      u3nt(c3__cell, u3k(pair), u3nt(c3__face, 'x', u3k(atom))),
                      u3nt(c3__cell, u3k(pair), u3nt(c3__face, 'x', u3k(pair))));
  _check_chip_literal(u3k(van), lit, u3nc('y', 0), u3_none, u3_none);
  u3_noun hol = u3nt(c3__hold, c3__noun, u3nc(c3__rock, 'x'));
  van = u3i_edit(van, u3x_sam, u3k(hol));
  u3_noun spec = u3nc(c3__base, c3__null);
  _check_chip_literal(u3k(van), u3k(spec), 0, u3_none, u3_none);
  u3_noun key = u3qfu_rest_key(van, hol, u3t(hol));
  u3z(u3z_save(u3z_memo_toss, u3k(key), u3k(hol)));
  _check_chip_literal(u3k(van), u3k(spec), 0, u3_none, u3_none);
  u3z(u3z_save(u3z_memo_toss, key, u3qf_forq(nil, pair)));
  _check_chip_literal(u3k(van), u3k(spec), 0, u3k(nil), u3k(pair));
  van = u3i_edit(van, u3qfu_van_fan, u3qdi_put(0, u3t(hol)));
  _check_chip_literal(van, spec, 0, u3_none, u3_none);
  u3z(hol); u3z(pair); u3z(atom); u3z(nil);
}

static void
_check_factory(u3_noun spec, u3_weak want)
{
  u3_noun cor = u3nt(0, u3nc(c3__ktcl, spec), 0);
  u3_weak pro = u3wfp_open(cor);
  u3z(cor);
  if ( want == u3_none ) { u3_assert(pro == u3_none); return; }
  u3_assert(pro != u3_none && c3y == u3r_sing(pro, want));
  u3z(pro); u3z(want);
}

/* Check the two expressions inside the normalizing gate independently. */
static void
_check_mold(u3_noun spec, u3_noun sample, u3_noun body)
{
  u3_noun cast = u3nt(c3__ktls, u3nc(c3__bust, c3__noun), sample);
  u3_noun equal = u3nt(c3__dtts, u3nc(0, 14), u3nc(0, 2));
  _check_factory(spec, u3nt(c3__brcl, u3nc(c3__ktsg, cast),
                            u3nt(c3__tsls, body, u3nt(c3__tsls, equal, u3nc(0, 6)))));
}

static void
_test_structured_mold(void)
{
  u3_noun home = u3nc(c3__wing, u3nc(u3nc(c3y, 7), 0));
  u3_noun call = u3nq(c3__cncl, u3nt(c3__tsgr, u3k(home), 'g'), u3nc(0, 6), 0);
  u3_noun spec = u3nt(c3__bcts, 'f', u3nt(c3__dbug, 3, u3nc(c3__bcmc, 'g')));
  u3_noun note = u3nt(c3__made, 'x', 0);
  spec = u3nt(c3__dbug, 1, u3nt(c3__dbug, 2, u3nt(c3__name, 'x', spec)));
  u3_noun val = u3nt(c3__tsgl, u3nc(0, 6), 'g');
  val = u3nt(c3__ktts, 'f', u3nt(c3__dbug, 3, val));
  val = u3nt(c3__dbug, 2, u3nt(c3__dbug, 1, val));
  call = u3nt(c3__dbug, 3, u3nt(c3__dbug, 2, u3nt(c3__dbug, 1, call)));
  _check_mold(spec, val, u3nt(c3__ktts, 'f', u3nt(c3__note, u3k(note), call)));

  u3_noun leaf = u3nt(c3__leaf, c3__ud, 42);
  u3_noun items = u3nq(leaf, u3nc(c3__bccb, 'a'), u3nc(c3__bccb, 'b'), 0);
  val = u3nt(c3__rock, 'n', 0);
  u3_noun rock = u3nt(c3__rock, c3__ud, 42);
  call = u3nt(c3__wtgr, u3nt(c3__dtts, u3nc(0, 12), u3nt(c3__rock, 0, 42)), u3k(rock));
  u3_noun a = u3nt(c3__tsgr, u3k(home), 'a'), b = u3nt(c3__tsgr, home, 'b');
  b = u3nt(c3__note, u3k(note), b);
  a = u3nt(c3__note, u3k(note), u3nc(a, b));
  _check_mold(u3nt(c3__name, 'x', u3nc(c3__bccl, items)),
              u3nt(rock, u3k(val), val), u3nt(c3__note, note, u3nc(call, a)));

  _check_factory(u3nc(c3__bccl, u3nc(u3nc(c3__bccb, 0), 1)), u3_none);
  _check_factory(u3nc(c3__bccl, u3nt(u3nc(c3__bccb, 0), 42, 0)), u3_none);
}

static void
_test_base_molds(void)
{
  u3_noun nil = u3nt(c3__rock, 'n', 0);
  u3_noun check = u3nt(c3__dtts, u3nc(c3__bust, c3__noun), u3nc(0, 6));
  _check_mold(u3nc(c3__base, c3__null), u3k(nil), u3nt(c3__wtgr, check, u3k(nil)));
  _check_mold(u3nc(c3__base, c3__void), nil, u3nc(c3__zpzp, 0));
  _check_factory(u3nc(c3__base, 'x'), u3_none);
  _check_factory(u3nt(c3__base, c3__atom, u3nc(0, 0)), u3_none);
}

static void
_test_union_molds(void)
{
  u3_noun last = u3nc(c3__bccb, 'z');
  u3_noun samples = u3nt(u3nt(c3__leaf, c3__ud, 9), u3k(last), 0);
  u3_noun home = u3nc(c3__wing, u3nc(u3nc(c3y, 7), 0));
  u3_noun rock = u3nt(c3__rock, c3__ud, 9);
  u3_noun arm = u3nt(c3__wtgr, u3nt(c3__dtts, u3nc(0, 6), u3nt(c3__rock, 0, 9)), u3k(rock));
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun tag = i ? c3__bcwt : c3__bccn;
    u3_noun exam = i ? u3k(rock) : u3nt(c3__tsgl, u3nc(0, 2), u3k(rock));
    u3_noun test = u3nt(c3__fits, exam, u3nc(u3nc(c3y, i ? 6 : 12), 0));
    u3_noun body = u3nq(c3__wtcl, test, u3k(arm), u3nt(c3__tsgr, u3k(home), 'z'));
    _check_mold(u3nc(tag, u3k(samples)), u3nt(c3__rock, 'n', 0), body);
    _check_factory(u3nc(tag, 0), u3_none);
    _check_factory(u3nc(tag, u3nc(u3k(last), 42)), u3_none);
    _check_factory(u3nc(tag, u3nt(u3k(last), u3nc(c3__loop, 'x'), 0)), u3_none);
  }
  u3z(arm); u3z(rock); u3z(home); u3z(samples); u3z(last);
}

static void
_test_open_factory(void)
{
  u3_noun wing = u3nc('a', 0), name = u3nc(c3__wing, u3k(wing));
  _check_factory(u3nc(c3__bcmc, u3k(name)), u3k(name));
  _check_factory(u3nc(c3__loop, 'x'), u3nc(c3__limb, 'x'));
  _check_factory(u3nt(c3__like, u3k(wing), 0), u3k(name));
  _check_factory(u3nt(c3__make, 'f', 0), u3nt(c3__cncl, 'f', 0));
  u3_noun rest = u3nt('b', 'c', 0);
  u3_noun seq = u3nt(c3__tsgl, u3k(name),
                      u3nt(c3__tsgl, u3nc(c3__wing, 'b'), u3nc(c3__wing, 'c')));
  _check_factory(u3nt(c3__like, u3k(wing), u3k(rest)), seq);
  _check_factory(u3nt(c3__make, 'f', rest),
                 u3nt(c3__cncl, 'f', u3nt(u3nc(c3__ktcl, 'b'), u3nc(c3__ktcl, 'c'), 0)));
  _check_factory(u3nt(c3__dbug, 1, u3nt(c3__dbug, 2, u3nc(c3__bcmc, u3k(name)))),
                 u3nt(c3__dbug, 2, u3nt(c3__dbug, 1, u3k(name))));
  _check_factory(u3nt(c3__like, u3k(wing), u3nc('b', 1)), u3_none);
  _check_factory(u3nt(c3__make, 'f', u3nc('b', 1)), u3_none);
  _check_factory(u3nt(c3__bcsg, u3nc(c3__loop, 'x'), 'y'), u3_none);
  u3z(wing); u3z(name);
}

static void
_test_open_calls(void)
{
  for ( c3_w n = 0; n <= 70; ++n ) {
    u3_noun args = u3_nul;
    for ( c3_w i = n; i; --i ) args = u3nc(i, args);
    u3_noun wing = u3nc('a', u3_nul);
    u3_noun cor = u3nt(0, u3nq(c3__cnsg, u3k(wing), 'g', args), 0);
    u3_weak call = u3wfp_open(cor);
    u3z(cor);
    u3_noun w, g, edits;
    u3_assert(call != u3_none && c3y == u3r_pqr(call, c3__cntr, &w, &g, &edits));
    u3_assert(c3y == u3r_sing(wing, w) && g == 'g');

    cor = u3nt(0, call, 0);
    u3_weak body = u3wfp_open(cor);
    u3_assert(body != u3_none);
    if ( !n ) {
      u3_noun want = u3nt(c3__tsgr, 'g', u3nc(c3__wing, u3k(wing)));
      u3_assert(c3y == u3r_sing(want, body));
      u3z(want);
    }
    else {
      u3_noun arm, changes, way = u3nt('a', u3nc(c3y, 2), u3_nul);
      u3_assert(c3y == u3r_pq(body, c3__tsls, &g, &arm) && g == 'g');
      u3_assert(c3y == u3r_pq(arm, c3__cnts, &w, &changes) && c3y == u3r_sing(w, way));
      u3z(way);
      for ( c3_w i = 0; i < n; ++i ) {
        u3_atom top = u3qc_lsh(0, i, 7), axe = u3qa_dec(top);
        u3z(top);
        if ( i + 1 != n ) {
          u3_atom head = u3qc_lsh(0, 1, axe);
          u3z(axe);
          axe = head;
        }
        u3_noun path = u3nt(u3nt(c3n, 0, 0), u3nc(c3y, axe), u3_nul);
        u3_noun edit = u3nc(u3k(path), i + 1);
        u3_noun change = u3nc(path, u3nt(c3__tsgr, u3nc(0, 3), i + 1));
        u3_assert(c3y == u3r_sing(u3h(edits), edit));
        u3_assert(c3y == u3r_sing(u3h(changes), change));
        u3z(edit); u3z(change);
        edits = u3t(edits); changes = u3t(changes);
      }
      u3_assert(!edits && !changes);
    }
    u3z(body); u3z(cor); u3z(wing);
  }

  u3_noun bad[] = {u3nq(c3__cnsg, 0, 0, u3nc(0, 1)),
                   u3nq(c3__cntr, 0, 0, u3nt(u3nc(0, 1), 2, 0)),
                   u3nq(c3__cntr, 1, 0, u3nc(u3nc(0, 1), 0))};
  for ( c3_w i = 0; i < 3; ++i ) {
    u3_noun cor = u3nt(0, bad[i], 0);
    u3_assert(u3_none == u3wfp_open(cor));
    u3z(cor);
  }
}

static void
_test_play(void)
{
  u3_noun typ = u3nt(c3__atom, c3__ud, 0);
  u3_noun wide = u3i_chub(1ULL << 40);
  u3_noun named = u3nt(c3__face, 'x', u3k(typ));
  u3_noun leaf = u3nt(c3__hand, u3k(typ), u3nc(0, 0));
  _check_play(u3k(typ), u3nc(c3__tune, 'x'), c3n, u3k(named));
  _check_play(c3__void, u3nc(c3__tune, 'x'), c3n, c3__void);
  _check_play(c3__noun, u3nt(c3__tsgr, u3k(leaf), u3nc(c3__tune, 'x')), c3y, u3k(named));
  _check_play(c3__noun, u3nt(c3__tsgl, u3nc(c3__tune, 'x'), u3k(leaf)), c3n, u3k(named));
  _check_play(c3__noun, u3nt(c3__ktts, 'y', u3nt(c3__ktts, 'x', u3k(leaf))),
              c3n, u3nt(c3__face, 'y', named));
  _check_play(c3__noun, u3nt(c3__ktts, u3nc(c3__base, c3__noun), leaf), c3n, u3_none);
  _check_play(c3__noun, u3nt(c3__tsgr, u3nc(c3__tune, 'x'), u3nc(0, 1)), c3n, u3_none);
  _check_play(c3__noun, u3nt(c3__rock, c3__ud, u3k(wide)), c3y,
              u3nq(c3__atom, c3__ud, 0, u3k(wide)));
  _check_play(c3__noun, u3nt(c3__sand, c3__ud, wide), c3n, u3k(typ));
  _check_play(c3__noun, u3nt(c3__sand, 'n', 0), c3y, u3nq(c3__atom, 'n', 0, 0));
  _check_play(c3__noun, u3nt(c3__sand, 'n', 1), c3y, u3_none);
  _check_play(c3__noun, u3nt(c3__sand, 'f', 0), c3y, u3_none);
  _check_play(c3__noun, u3nt(c3__rock, c3__ud, u3nc(1, 2)), c3y, u3_none);

  u3_noun bad = u3nt(c3__sand, 'f', 2);
  u3_noun hand = u3nt(c3__hand, u3k(typ), u3nc(1, 42));
  u3_noun cast = u3nt(c3__ktls, u3nt(c3__sggr, 'x', hand), u3k(bad));
  _check_play(c3__void, u3k(cast), c3y, u3k(typ));
  _check_play(c3__void, u3nc(c3__ktsg, cast), c3y, u3_none);
  _check_play(c3__noun, u3nt(c3__ktcb, 0, bad), c3n, u3_none);
  _check_play(c3__noun, u3nc(c3__zpcm, 0), c3n, u3_none);
  _check_play(c3__noun, u3nc(c3__bust, c3__noun), c3y, u3_none);
  _check_play(c3__noun, u3nc(c3__bust, c3__void), c3y, c3__void);
  _check_play(c3__noun, u3nc(c3__bust, c3__null), c3y, u3nq(c3__atom, 'n', 0, 0));
  _check_play(c3__noun, u3nt(c3__bust, c3__atom, c3__da), c3y, u3nt(c3__atom, c3__da, 0));
  _check_play(c3__noun, u3nt(c3__bust, c3__atom, 'f'), c3y, u3_none);

  u3_noun test = u3nt(c3__dtts, u3nc(0, 2), u3nc(0, 3));
  u3_noun one = u3nt(c3__hand, u3nc(c3__fork, u3nt(u3k(typ), 0, 0)), 0);
  u3_noun two = u3nc(c3__zpts, 0);
  _check_play(c3__noun, u3nt(c3__wtgr, u3k(test), u3k(one)), c3n, u3k(typ));
  _check_play(c3__noun, u3nt(c3__wtgl, u3k(test), u3k(one)), c3n, u3k(typ));
  _check_play(c3__noun, u3nq(c3__wtcl, u3k(test), u3k(one), u3k(two)), c3n,
              u3qf_forq(typ, c3__noun));
  _check_play(c3__void, u3nt(c3__wtgr, u3k(test), 0), c3n, c3__void);
  _check_play(c3__noun, u3nq(c3__wtcl, test, one, 0), c3n, u3_none);
  _check_play(c3__noun, u3nt(c3__wtgr, u3nt(c3__wtts, 0, 0), two), c3n, u3_none);

  u3_noun rec = u3nt(c3__cell, c3__noun, u3nt(c3__face, 'x', u3k(typ)));
  _check_play(u3k(rec), u3nt(c3__zpcm, u3nc(0, 3), 0), c3y, u3k(u3t(u3t(rec))));
  _check_play(u3k(rec), u3nc(0, 3), c3n, u3k(u3t(u3t(rec))));
  _check_play(u3k(rec), u3nc(c3__wing, u3nc('x', 0)), c3n, u3k(typ));
  _check_play(u3k(rec), u3nt(c3__cnts, u3nc('x', 0), 0), c3n, u3k(typ));
  _check_play(u3k(rec), u3nt(c3__cnts, 0, u3nc(u3nt(0, 0, 1), 0)), c3n, u3_none);
  _check_play(rec, u3nc(c3__limb, 'z'), c3n, u3_none);

  u3_noun gen = u3nc(0, 3);
  u3_noun arms = u3nt(u3nc('x', u3k(gen)), 0, 0);
  u3_noun dom = u3nt(u3nc(0, arms), 0, 0);
  u3_noun coil = u3nq(u3nt(0, c3__dry, c3__iron), c3__noun, 0, dom);
  u3_noun core = u3nt(c3__core, typ, coil);
  u3_noun read = u3nc(c3__limb, 'x');
  u3_noun gold = u3i_edit(u3k(coil), 11, c3__gold);
  u3_noun dry = u3nt(c3__hold, u3nt(c3__core, c3__noun, gold), u3k(gen));
  _check_play(u3k(core), u3k(read), c3n, u3k(dry));
  _check_play(u3k(core), u3k(read), c3y, u3_none);
  u3_noun wet = u3i_edit(u3k(core), 58, c3__wet);
  u3_noun held = u3nt(c3__hold, u3k(wet), gen);
  _check_play(u3k(wet), u3k(read), c3n, u3k(held));
  _check_play(u3qf_forq(core, wet), u3k(read), c3n, u3qf_forq(dry, held));
  _check_play(u3i_edit(wet, 30, u3nt(c3__cell, c3__noun, c3__noun)),
              u3k(read), c3n, u3_none);
  u3z(dry); u3z(held); u3z(core);

  // +fire returns a lone wet identity before refurbishing its payload.
  //
  arms = u3nt(u3nc('x', u3nc(0, 1)), 0, 0);
  dom = u3nt(u3nc(0, arms), 0, 0);
  coil = u3nq(u3nt(0, c3__wet, c3__lead), c3__noun, 0, dom);
  core = u3nt(c3__core, c3__void, coil);
  _check_play(u3k(core), read, c3n, core);
}

static void
_test_peek(void)
{
  u3_noun atom = u3nt(c3__atom, c3__ud, 0);
  u3_noun pair = u3nt(c3__cell, u3k(atom), c3__noun);
  u3_noun face = u3nt(c3__face, 'x', u3k(pair));
  u3_noun alts = u3qf_forq(face, pair);
  _check_peek(u3k(alts), c3__read, 1, u3k(alts));
  _check_peek(u3k(alts), c3__read, 2, u3k(atom));
  _check_peek(u3qf_forq(alts, atom), c3__rite, 3, c3__noun);
  u3_noun other = u3nt(c3__cell, c3__noun, u3k(atom));
  _check_peek(u3qf_forq(other, alts), c3__read, 2, u3qf_forq(c3__noun, atom));
  u3z(other);
  u3_noun hold = u3nt(c3__hold, c3__noun, u3nc(c3__tune, 'x'));
  _check_peek(u3qf_forq(hold, alts), c3__both, 2, u3_none);

  u3_noun coil = u3nq(u3nt(0, c3__dry, c3__lead), c3__noun, 0, 0);
  u3_noun core = u3nt(c3__core, u3k(pair), coil);
  _check_peek(u3k(core), c3__read, 2, c3__noun);
  _check_peek(u3k(core), c3__rite, 6, u3_none);
  _check_peek(core, c3__free, 6, u3k(atom));
  _check_peek(alts, c3__read, 0, u3_none);
  u3z(hold); u3z(face); u3z(pair); u3z(atom);
}

static void
_check_toss(u3_noun sut, u3_noun wing, u3_noun mur, u3_weak want)
{
  u3_noun foot = u3nt(c3__dry, 0, 1);
  u3_noun men = u3nc(u3nc(sut, u3k(foot)), 0);
  u3_noun cor = u3nt(0, u3nt(wing, mur, men), u3nt(0, c3__noun, 0));
  u3_weak got = u3wfu_toss_135(cor);
  u3_weak other = u3wfu_toss_137(cor);
  if ( got == u3_none ) u3_assert(other == u3_none);
  else {
    u3_assert(other != u3_none && c3y == u3r_sing(got, other));
    u3z(other);
  }
  if ( want == u3_none ) u3_assert(got == u3_none);
  else {
    u3_noun out = u3nt(u3k(u3h(want)), u3nc(u3k(u3t(want)), u3k(foot)), 0);
    u3_assert(got != u3_none && c3y == u3r_sing(got, out));
    u3z(out); u3z(want); u3z(got);
  }
  u3z(cor); u3z(foot);
}

static void
_test_toss(void)
{
  u3_noun anon = u3nt(c3n, 0, 0);
  u3_noun wing = u3nt(u3k(anon), u3nc(0, 3), 0);
  u3_noun atom = u3nt(c3__atom, c3__ud, 0);
  u3_noun note = u3nc(c3__noun, 0);
  u3_noun name = u3nt(c3__face, 'x', c3__noun);
  u3_noun hint = u3nt(c3__hint, u3k(note), name);
  u3_noun pair = u3nt(c3__cell, c3__noun, hint);

  //  A write of the same field retains the arm list.
  //
  u3_noun subj = u3nt(c3__cell, c3__noun, u3k(atom));
  u3_noun keep = u3nc(u3nc(subj, u3nt(c3__dry, 0, 1)), 0);
  u3_noun call = u3nt(0, u3nt(u3k(wing), u3k(atom), keep), u3nt(0, c3__noun, 0));
  u3_weak same = u3wfu_toss_135(call);
  u3_assert(same != u3_none && u3h(same) == 3 && u3t(same) == keep);
  u3z(same); u3z(call);

  _check_toss(u3nt(c3__cell, c3__void, u3k(atom)), u3k(wing), u3k(atom),
              u3nc(3, c3__void));

  //  A hint preserves the anonymous step for the named field below it.
  //
  name = u3nt(c3__face, 'x', u3k(atom));
  hint = u3nt(c3__hint, u3k(note), name);
  _check_toss(u3k(pair), u3k(wing), u3k(atom),
              u3nc(3, u3nt(c3__cell, c3__noun, hint)));
  _check_toss(pair, u3k(wing), c3__void, u3nc(3, c3__void));
  _check_toss(u3k(atom), u3k(wing), c3__noun, u3_none);
  u3_noun coil = u3nq(u3nt(0, c3__dry, c3__lead), c3__noun, 0, 0);
  _check_toss(u3nt(c3__core, c3__noun, coil), wing, u3k(atom), u3_none);
  _check_toss(c3__noun, u3nc(u3nc(0, 2), 0), u3k(atom),
              u3nc(2, u3nt(c3__cell, u3k(atom), c3__noun)));
  _check_toss(u3nc(c3__hold, 0), u3nc(u3k(anon), 0), u3k(atom), u3_none);
  _check_fond(u3k(atom), u3nc(u3nt(c3n, 3, 0), 0), u3nt(c3n, c3y, 2));
  _check_fond(c3__void, u3nc(anon, 0), u3_nul);
  //  Hoon checks axis agreement across arms and requires a nonempty list.
  //
  u3_noun leg = u3nc(c3__noun, u3nt(c3__dry, 0, 1));
  u3_noun men = u3nt(u3k(leg), leg, 0);
  u3_noun cor = u3nt(0, u3nt(0, u3k(atom), men), u3nt(0, c3__noun, 0));
  u3_assert(u3_none == u3wfu_toss_135(cor));
  cor = u3i_edit(cor, u3x_sam_7, u3_nul);
  u3_assert(u3_none == u3wfu_toss_137(cor));
  u3z(cor); u3z(note); u3z(atom);
}

// +find accepts the common axis if any alternative has a matching limb.
// A blocked core in another alternative still prevents the write.
//
static void
_test_toss_fork(void)
{
  u3_noun atom = u3nt(c3__atom, c3__ud, 0);
  u3_noun pair = u3nt(c3__cell, c3__noun, c3__noun);
  u3_noun typ = u3qf_forq(atom, pair);
  u3_noun wing = u3nt(u3nt(c3n, 0, 0), u3nc(0, 3), 0);
  u3_noun foot = u3nt(c3__dry, 0, 1);
  u3_noun men = u3nc(u3nc(typ, u3k(foot)), 0);
  u3_noun cor = u3nt(0, u3nt(wing, u3k(atom), men), u3nt(0, c3__noun, 0));
  u3_weak pro = u3wfu_toss_135(cor);
  u3_noun out = u3nt(3, u3nc(u3nt(c3__cell, c3__noun, u3k(atom)), foot), 0);
  u3_assert(pro != u3_none && c3y == u3r_sing(pro, out));
  u3z(pro); u3z(out);

  u3_noun coil = u3nq(u3nt(0, c3__dry, c3__lead), c3__noun, 0, 0);
  u3_noun core = u3nt(c3__core, c3__noun, coil);
  cor = u3i_edit(cor, u3qc_peg(u3x_sam_7, 4), u3qf_forq(core, pair));
  u3_assert(u3wfu_toss_135(cor) == u3_none);
  u3z(cor); u3z(core); u3z(pair); u3z(atom);
}

static void
_test_fond_record(void)
{
  // A mismatching face hides the same name in its payload. The first
  // visible x wins, including across atom and machine-word boundaries.
  //
  u3_noun hidden = u3nt(c3__face, 'y', u3nt(c3__face, 'x', c3__void));
  u3_noun hit = u3nt(c3__face, 'x', c3__noun);
  u3_noun later = u3nt(c3__face, 'x', c3__void);
  u3_noun rec = u3nt(c3__cell, u3k(hit), u3k(later));
  u3_atom axe = 2;
  for ( c3_w i = 0; i <= 130; i++ ) {
    u3_noun sut = u3nt(c3__cell, u3k(rec), u3k(later));
    u3_noun path = u3nt(0, u3nc(0, u3qa_add(axe, axe)), 0);
    _check_fond(sut, u3nc('x', 0), u3nq(0, path, 0, c3__noun));
    rec = u3nt(c3__cell, u3k(hidden), rec);
    axe = u3i_vint(u3ka_add(u3k(axe), axe));
  }
  _check_fond(rec, u3nc('z', 0), u3nt(1, 0, 0));
  _check_fond(u3nt(c3__cell, c3__void, hit), u3nc('x', 0), 0);
  u3z(axe); u3z(hidden); u3z(later);
}

static void
_test_fond(void)
{
  u3_noun pair = u3nt(c3__cell, c3__noun, u3nt(c3__face, 'x', c3__noun));
  u3_noun axis = u3nc(0, 3);
  u3_noun path = u3nt(0, u3nc(0, 1), u3nc(u3k(axis), 0));

  // A numeric wing is its vein. Resolve its axes from right to left.
  u3_noun tree = u3nt(c3__cell, c3__void, u3nt(c3__cell, c3__noun, c3__void));
  u3_noun axes = u3nt(u3nc(0, 2), u3k(axis), 0);
  _check_fond(tree, u3k(axes), u3nq(0, axes, 0, c3__noun));
  _check_fond(u3k(pair), u3nt(u3nc(0, 0), u3k(axis), 0), u3_none);
  _check_fond(u3k(pair), 0, u3nq(0, 0, 0, u3k(pair)));

  // Resolve axis 3 first, then x at the root of that leg.
  _check_fond(u3k(pair), u3nt('x', u3k(axis), 0), u3nq(0, path, 0, c3__noun));
  _check_fond(pair, u3nc('y', 0), u3nt(1, 0, 0));
  // A later step can require the interpreter, including after reaching void.
  _check_fond(u3nt(c3__cell, c3__noun, u3nt(c3__hold, 0, 0)),
              u3nt('x', u3k(axis), 0), u3_none);
  _check_fond(c3__void, u3nt('x', 'y', 0), u3_none);
  u3z(axis);

  u3_noun deep = c3__noun;
  for ( c3_w i = 0; i < 32; ++i ) deep = u3nt(c3__cell, deep, c3__void);
  axis = u3nc(0, u3i_chub(1ULL << 32));
  u3_weak want = (c3y == u3a_is_cat(u3t(axis)))
               ? u3nq(0, u3nc(u3k(axis), 0), 0, c3__noun)
               : u3_none;
  _check_fond(deep, u3nc(axis, 0), want);

  // Branches must agree on the vein. Compatible legs form a union.
  u3_noun atom = u3nt(c3__atom, 0, 0);
  u3_noun fat = u3nt(c3__face, 'x', u3k(atom));
  u3_noun fac = u3nt(c3__face, 'x', c3__noun);
  path = u3nt(0, u3nc(0, 1), 0);
  _check_fond(u3qf_forq(fac, fat), u3nc('x', 0),
              u3nq(0, u3k(path), 0, u3qf_forq(c3__noun, atom)));
  pair = u3nt(c3__cell, c3__noun, u3k(fac));
  _check_fond(u3qf_forq(fac, pair), u3nc('x', 0), u3_none);
  u3z(pair);

  // Same-axis arms from different cores survive as separate alternatives.
  u3_noun gen = u3nc(c3__dtls, 0);
  u3_noun arms = u3nt(u3nc('x', u3k(gen)), 0, 0);
  u3_noun dom = u3nt(u3nt(0, 0, arms), 0, 0);
  u3_noun coil = u3nq(u3nt(0, c3__dry, c3__gold), c3__noun, 0, dom);
  u3_noun ca = u3nt(c3__core, c3__noun, u3k(coil));
  u3_noun cb = u3nt(c3__core, u3k(atom), coil);
  u3_noun cores = u3qf_forq(ca, cb);
  u3_noun foot = u3nc(c3__dry, gen);
  u3_noun set = u3kdi_put(0, u3nc(ca, u3k(foot)));
  set = u3kdi_put(set, u3nc(cb, foot));
  _check_fond(u3k(cores), u3nc('x', 0),
              u3nq(0, u3nc(u3nc(0, 1), 0), 1, u3nc(2, set)));
  _check_fond(cores, u3nt('y', 'x', 0), u3_none);

  // A completed recursive expansion can revisit its hold on one branch.
  // The other branch still supplies the match.
  u3_noun hol = u3nt(c3__hold, c3__noun, u3nc(c3__tune, 'x'));
  u3_noun van = u3nt(0, u3k(hol), u3nc(u3nt(0, 0, c3y), 0));
  u3_noun leg = u3nc(u3k(u3t(hol)), 0);
  _check_fond_van(137, u3k(van), u3nc('x', 0), u3_none);
  u3_noun key = u3qfu_rest_key(van, hol, leg);
  u3z(u3z_save(u3z_memo_toss, key, u3qf_forq(hol, fac)));
  _check_fond_van(137, u3k(van), u3nc('x', 0), u3nq(0, path, 0, c3__noun));
  _check_fond_van(137, u3i_edit(u3k(van), u3qfu_van_vet, c3n), u3nc('x', 0), u3_none);
  _check_fond_van(137, u3i_edit(van, u3qfu_van_fan, u3qdi_put(0, u3t(hol))),
                  u3nc('x', 0), u3_none);
  // Kelvin 135 resolves a raw arm map and looks up the hold by its leg.
  //
  arms = u3nt(u3nc('x', u3nc(c3__dtls, 0)), 0, 0);
  dom = u3nt(u3nc(0, arms), 0, 0);
  coil = u3nq(u3nt(0, c3__dry, c3__gold), c3__noun, 0, dom);
  ca = u3nt(c3__core, c3__noun, coil);
  foot = u3nc(c3__dry, u3nc(c3__dtls, 0));
  set = u3nt(u3nc(u3k(ca), foot), 0, 0);
  _check_fond_van(135, u3nt(0, ca, 0), u3nc('x', 0),
                  u3nq(0, u3nc(u3nc(0, 1), 0), 1, u3nc(2, set)));
  van = u3nt(0, u3k(hol), u3nc(u3nt(0, 0, c3y), 0));
  _check_fond_van(135, u3k(van), u3nc('x', 0), u3_none);
  key = u3qfu_rest_key(van, hol, u3t(hol));
  u3z(u3z_save(u3z_memo_toss, key, u3k(fac)));
  _check_fond_van(135, u3k(van), u3nc('x', 0),
                  u3nq(0, u3nt(0, u3nc(0, 1), 0), 0, c3__noun));
  _check_fond_van(135, u3i_edit(van, u3qfu_van_fan, u3qdi_put(0, u3t(hol))),
                  u3nc('x', 0), u3_none);
  u3z(leg); u3z(hol); u3z(fac); u3z(fat); u3z(atom);
}

static void
_check_nest(u3_noun arm, u3_noun sut, u3_noun ref,
            u3_noun sets, c3_o tel_o, c3_o want_o)
{
  u3_noun van = u3nt(u3k(arm), sut, u3nc(u3nt(0, 0, c3y), 0));
  u3_noun nest = u3nt(0, u3nc(tel_o, ref), van);
  u3_noun cor = u3nc(arm, u3nt(0, sets, nest));
  u3_noun pro = u3wfu_nest_dext1(cor);
  u3_assert(pro == want_o);
  u3z(pro); u3z(cor);
}

static void
_test_nest_tags(void)
{
  u3_noun a = u3nt(c3__cell, u3nt(c3__atom, 'u', u3nc(0, 1)), c3__noun);
  u3_noun b = u3nt(c3__cell, u3nt(c3__atom, 'u', u3nc(0, 2)), c3__noun);
  u3_noun c = u3nt(c3__cell, u3nt(c3__atom, 'u', u3nc(0, 3)), c3__noun);
  u3_noun fork = u3qf_forq(a, b);
  u3_noun arm = u3nc(1, c3y);

  // Both negative entries survive the loose search. A strict call on this
  // road sees the record verdict before it reaches its failure formula.
  _check_nest(u3k(arm), u3k(fork), u3k(c), u3nt(0, 0, 0), c3n, c3n);
  _check_nest(u3k(arm), u3k(a), u3k(c), u3nt(0, 0, 0), c3y, c3n);
  _check_nest(arm, u3k(u3h(u3t(a))), u3k(u3h(u3t(c))),
              u3nt(0, 0, 0), c3y, c3n);

  // An existing positive head verdict makes the record tails decisive.
  arm = u3nc(1, 77);
  u3_noun key = u3z_key_3(141 + c3__dext, u3h(u3t(a)), u3h(u3t(c)), arm);
  u3z(u3z_save(u3z_memo_toss, key, c3y));
  _check_nest(arm, fork, c, u3nt(0, 0, 0), c3n, c3y);
  u3z(a); u3z(b);
}

// The repo hook selects the held type's leg subject. The dext arm checks
// both child types and all three recursion sets after the edit.
static void
_test_nest_hold(c3_t left, c3_t seen, c3_t assumed)
{
  u3_noun atom = u3nt(c3__atom, 0, 0);
  u3_noun hold = u3nt(c3__hold, u3k(atom), 42);
  u3_noun sut = left ? hold : atom, ref = left ? atom : hold;
  u3_noun pair = u3nc(u3k(sut), u3k(ref));
  u3_noun seg = u3qdi_put(0, left && seen ? hold : 98);
  u3_noun reg = u3qdi_put(0, !left && seen ? hold : 99);
  u3_noun gil = u3qdi_put(0, assumed ? pair : 100);

  u3_noun sets = u3nt(left ? u3qdi_put(seg, hold) : u3k(seg),
                      left ? u3k(reg) : u3qdi_put(reg, hold),
                      u3qdi_put(gil, pair));
  u3_noun want = u3nt(sets, u3k(atom), u3k(atom));
  u3_noun fields = u3nt(u3nc(0, 6), u3nc(0, 126), u3nc(0, 61));
  u3_noun dext = u3nt(5, fields, u3nc(1, want));
  u3_noun battery = u3nq(0, 0, 0, u3nc(dext, 0));
  // A discharged hypothesis must return before the expansion.
  u3_noun repo = u3nt(0, 0, u3nc(u3nc(0, (seen || assumed) ? 0 : 26), 0));
  u3_noun van = u3nt(repo, u3k(sut), u3nc(u3nt(0, 0, c3y), 0));
  u3_noun nest = u3nt(0, u3nc(c3n, u3k(ref)), van);
  u3_noun cor = u3nc(u3nc(1, c3n), u3nt(battery, u3nt(seg, reg, gil), nest));
  u3_noun pro = u3wfu_nest_dext_135(cor);
  u3_assert(pro == ((left && seen) ? c3n : c3y));
  u3z(pro); u3z(cor); u3z(pair); u3z(hold); u3z(atom);
}

static void
_test_mull_push(void)
{
  u3_noun head = u3nc(c3__hand, 17);
  u3_noun tail = u3nc(c3__hand, 19);
  u3_noun atom = u3nt(c3__atom, 0, 0);
  // The head returns its goal and reference. The body returns its subject,
  // reference, goal, and expression so the test observes both edits.
  u3_noun cond = u3nt(5, u3nc(0, u3x_sam_7), u3nc(1, u3k(head)));
  u3_noun pre = u3nc(u3nc(0, u3x_sam_2), u3nc(0, u3x_sam_6));
  u3_noun post = u3nq(u3nc(0, u3x_con_sam), u3nc(0, u3x_sam_6),
                       u3nc(0, u3x_sam_2), u3nc(0, u3x_sam_7));
  u3_noun bat = u3nq(6, cond, pre, post);
  for ( c3_w i = 0; i < 3; i++ ) {
    u3_noun gen = (i == 0) ? u3nt(c3__tsls, u3k(head), u3k(tail))
                           : u3nt(c3__tsgr, u3nc(u3k(head), u3nc(0, i)), u3k(tail));
    u3_noun van = u3nt(0, c3__noun, u3nc(u3nt(0, 0, c3y), 0));
    u3_noun cor = u3nt(u3k(bat), u3nt(u3k(atom), u3k(atom), u3k(gen)), van);
    u3_noun want = (i == 2) ? u3nq(c3__noun, u3k(atom), u3k(atom), u3k(gen))
                            : u3nq(u3qf_cell(c3__noun, c3__noun), u3qf_cell(atom, atom),
                                   u3k(atom), u3k(tail));
    u3_noun pro = u3wfu_mull_135(cor);
    u3_assert(c3y == u3r_sing(pro, want));
    u3z(pro); u3z(want); u3z(cor); u3z(gen);
  }
  u3z(bat); u3z(atom); u3z(head); u3z(tail);
}

static void
_test_mull_cond(void)
{
  u3_noun bad = u3nc(c3__hand, 41);
  u3_noun val = u3nt(c3__rock, c3__ud, 17);
  u3_noun cmp = u3nt(5, u3nc(0, u3x_sam_7), u3nc(1, u3k(bad)));
  u3_noun bat = u3nq(6, cmp, u3nc(0, 0), u3nc(1, u3nc(c3__noun, c3__void)));
  // A boolean result still requires both operands to pass their local checks.
  for ( c3_w i = 0; i < 3; i++ ) {
    u3_noun test = u3nt(c3__dtts, u3k(i == 1 ? bad : val), u3k(i == 2 ? bad : val));
    u3_noun gen = u3nq(c3__wtcl, test, u3k(val), u3k(val));
    u3_noun van = u3nt(0, c3__noun, u3nc(u3nt(0, 0, c3y), 0));
    u3_noun cor = u3nt(u3k(bat), u3nt(c3__noun, c3__noun, gen), van);
    u3_noun pro = u3m_soft(0, u3wfu_mull_135, cor);
    if ( i ) u3_assert(u3h(pro) == c3__exit);
    else u3_assert(!u3h(pro) && u3h(u3t(pro)) == c3__noun && u3t(u3t(pro)) == c3__void);
    u3z(pro);
  }
  u3z(bat); u3z(val); u3z(bad);
}

static void
_test_mull_read(void)
{
  u3_noun atom = u3nt(c3__atom, c3__ud, 0);
  u3_noun sut = u3nt(c3__cell, c3__void, u3qf_cell(atom, c3__noun));
  u3_noun dox = u3nt(c3__cell, c3__noun, u3qf_cell(c3__noun, atom));
  u3_noun wing = u3nt(u3nc(c3y, 2), u3nc(c3y, 3), 0);
  u3_noun gen[] = {
    u3nt(c3__tsgr, u3nc(0, 3), u3nc(0, 2)),
    u3nt(c3__cnts, u3k(wing), 0),
    u3nt(c3__tsgr, u3nt(c3__tsgr, u3nc(0, 1), u3nc(0, 3)), u3nc(0, 2)),
    u3nt(c3__tsgr, u3nc(0, 2), u3nc(0, 1)),
    u3nt(c3__cnts, wing, 1)
  };
  // The original battery returns 7 on a void intermediate or an edit.
  for ( c3_w i = 0; i < sizeof(gen) / sizeof(*gen); i++ ) {
    u3_noun van = u3nt(0, u3k(sut), u3nc(u3nt(0, 0, c3y), 0));
    u3_noun cor = u3nt(u3nc(1, 7), u3nt(c3__noun, u3k(dox), gen[i]), van);
    u3_noun pro = u3wfu_mull_135(cor);
    if ( i < 3 ) u3_assert(c3y == u3r_p(pro, atom, 0) && u3t(pro) == c3__noun);
    else u3_assert(pro == 7);
    u3z(pro); u3z(cor);
  }
  // A gold core exposes its payload. A lead core delegates to the battery.
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun coil = u3nq(u3nt(0, c3__dry, i ? c3__lead : c3__gold),
                        c3__noun, 0, 0);
    u3_noun core = u3nt(c3__core, u3k(atom), coil);
    u3_noun van = u3nt(0, core, u3nc(u3nt(0, 0, c3y), 0));
    u3_noun sam = u3nt(c3__noun, c3__noun, u3nc(0, 3));
    u3_noun cor = u3nt(u3nc(1, 7), sam, van);
    u3_noun pro = u3wfu_mull_135(cor);
    if ( i ) u3_assert(pro == 7);
    else u3_assert(c3y == u3r_p(pro, atom, 0) && u3t(pro) == c3__noun);
    u3z(pro); u3z(cor);
  }
  u3z(sut); u3z(dox); u3z(atom);
}

static void
_test_nest(void)
{
  u3_noun atom = u3nt(c3__atom, 0, 0);
  u3_noun pair = u3nt(c3__cell, u3k(atom), c3__noun);
  u3_noun fork = u3qf_forq(pair, atom);
  _check_nest(u3nc(1, c3n), u3k(fork), u3k(pair), u3nt(0, 0, 0), c3n, c3y);
  _check_nest(u3nc(1, c3y), u3k(atom), fork, u3nt(0, 0, 0), c3n, c3n);

  // A residual check sees the child types, the cleared seg and reg,
  // and the enclosing gil after descending through the face.
  //
  u3_noun hold = u3nt(c3__hold, 7, 8);
  u3_noun want = u3nt(u3nt(0, 0, 97), u3k(hold), u3k(atom));
  u3_noun fields = u3nt(u3nc(0, 14), u3nc(0, 254), u3nc(0, 125));
  u3_noun arm = u3nt(5, fields, u3nc(1, want));
  _check_nest(arm, u3nt(c3__cell, c3__noun, u3nt(c3__face, 'x', hold)),
              u3nt(c3__cell, u3k(pair), u3k(atom)), u3nt(12, 13, 97), c3n, c3y);

  // A structural child still consumes a verdict already on this road.
  //
  arm = u3nc(0, 2);
  u3_noun key = u3z_key_3(141 + c3__dext, c3__noun, atom, arm);
  u3z(u3z_save(u3z_memo_toss, key, c3n));
  _check_nest(arm, u3nt(c3__face, 'x', c3__noun), u3k(atom),
              u3nt(0, 0, 0), c3n, c3n);

  // The strict gate runs its own continuation.
  //
  _check_nest(u3nc(1, c3n), c3__noun, u3k(pair), u3nt(0, 0, 0), c3y, c3n);

  // The negative branch receives [| child-core] when the head fails.
  // Slot 510 selects the subject type in that child.
  u3_noun no = u3nt(5, u3nc(0, 510), u3nc(1, u3k(atom)));
  arm = u3nt(8, u3nc(0, 0), u3nq(6, u3nc(0, 2), u3nc(1, c3y), no));
  _check_nest(arm, pair, u3nt(c3__cell, c3__noun, c3__noun),
              u3nt(0, 0, 0), c3y, c3y);
  u3z(atom);
  _test_nest_tags();
  for ( c3_w mode = 0; mode < 8; ++mode ) {
    _test_nest_hold(mode & 1, mode & 2, mode & 4);
  }
}

static void
_test_rest(void)
{
  // The +play gate returns its core, exposing its sample and compiler context.
  u3_noun bat = u3nc(u3nc(1, u3nc(0, 1)), u3nc(u3nc(1, 0), u3nc(0, 1)));
  for ( c3_w axe_w = u3qfu_van_play_135; axe_w > 2; axe_w >>= 1 ) {
    bat = (axe_w & 1) ? u3nc(0, bat) : u3nc(bat, 0);
  }
  u3_noun gen = u3nt(c3__tsls, u3nt(c3__rock, c3__ud, 82), u3nc(0, 2));
  u3_noun leg = u3nc(81, u3k(gen));
  u3_noun old = u3nc(91, 92);
  u3_noun fan = u3qdi_put(0, old);
  u3_noun van = u3nt(bat, 11, u3nc(u3nt(u3k(fan), 12, c3y), 13));
  u3_noun cor = u3nt(u3nc(1, 42), u3k(leg), u3k(van));
  u3_noun pro = u3wfu_rest_135(cor);
  u3_noun set = u3qdi_put(fan, leg);
  u3_noun dut = u3i_molt(u3k(van), {u3x_sam, 81}, {u3qfu_van_fan, set});
  u3_noun expected = u3nt(u3nc(0, 1), gen, dut);
  u3_assert(c3y == u3r_sing(pro, expected));
  u3z(expected); u3z(pro); u3z(cor);

  // Equal, separately allocated legs can share one check. Even a full
  // key-mug collision must distinguish both fields of an arbitrary key.
  u3_noun a = u3i_chub(UINT64_C(0xc001d00d0000b33f));
  u3_noun b = u3i_chub(UINT64_C(0xc001d00d00012a3e));
  u3_noun ha = u3nc(c3__hold, u3nc(0, a));
  u3_noun hb = u3nc(c3__hold, u3nc(0, b));
  u3_noun copy = u3nc(c3__hold, u3nc(0, u3k(a)));
  u3_noun ka = u3qfu_rest_key(van, ha, u3t(ha));
  u3_noun kb = u3qfu_rest_key(van, hb, u3t(hb));
  u3_assert(u3r_mug(ka) == u3r_mug(kb));
  u3z(u3z_save(u3z_memo_toss, ka, 41));
  u3_assert(u3_none == u3qfu_rest_find(van, hb, 135));
  u3z(u3z_save(u3z_memo_toss, kb, 42));
  u3z(u3z_save(u3z_memo_toss, u3qfu_rest_key(van, ha, u3t(hb)), 43));
  u3_assert(41 == u3qfu_rest_find(van, copy, 135));
  u3_assert(42 == u3qfu_rest_find(van, hb, 135));

  // Independently wrap the same and colliding leaves on alternating sides.
  // Deeper legs exercise the handoff to unifying equality.
  u3_noun x = u3k(u3t(ha)), y = u3k(u3t(copy)), z = u3k(u3t(hb));
  for ( c3_w i = 0; i < 6; ++i ) {
    x = (i & 1) ? u3nc(i, x) : u3nc(x, i);
    y = (i & 1) ? u3nc(i, y) : u3nc(y, i);
    z = (i & 1) ? u3nc(i, z) : u3nc(z, i);
    u3_noun src = u3nc(c3__hold, u3k(x));
    u3_noun yes = u3nc(c3__hold, u3k(y));
    u3_noun no  = u3nc(c3__hold, u3k(z));
    u3z(u3z_save(u3z_memo_toss, u3qfu_rest_key(van, src, x), 50 + i));
    u3_assert(50 + i == u3qfu_rest_find(van, yes, 135));
    u3_assert(u3_none == u3qfu_rest_find(van, no, 135));
    u3z(src); u3z(yes); u3z(no);
  }
  u3z(x); u3z(y); u3z(z);
  u3z(ha); u3z(hb); u3z(copy);

  // An active leg reaches the cycle arm on a cache miss.
  cor = u3nt(u3nc(1, 42), old, van);
  u3_assert(42 == u3wfu_rest_135(cor));
  u3z(cor); u3z(fan); u3z(leg);
}

/* The trap returns bix so the cycle case exposes the restored subject. */
static u3_noun
_fuse_core(u3_noun sut, u3_noun ref, u3_noun repo)
{
  u3_noun arm = u3nt(8, u3nc(1, 0),
                      u3nt(8, u3nc(1, u3nc(0, 6)), u3nt(9, 2, u3nc(0, 1))));
  u3_noun bat = u3nc(0, u3nc(0, u3nc(repo, 0)));
  return u3nt(arm, ref, u3nt(bat, sut, u3nc(u3nt(0, 0, c3y), 0)));
}

static void
_test_fuse(void)
{
  u3_noun a = u3nt(c3__atom, 'u', u3nc(0, 41));
  u3_noun b = u3nt(c3__atom, 'u', u3nc(0, 42));
  u3_noun hol = u3nt(c3__hold, c3__noun, 37);
  u3_noun pair = u3nc(u3k(hol), u3k(b));
  u3_noun want = u3qdi_put(0, pair);
  u3_noun cor = _fuse_core(u3k(hol), u3k(b), u3nc(0, 6));
  u3_noun pro = u3wfu_fuse_135(cor);
  u3_assert(c3y == u3r_sing(pro, want));
  u3z(pro); u3z(cor); u3z(want); u3z(pair);

  // Two independently allocated tags select the same union alternative.
  u3_noun lit = u3nt(c3__atom, 'u', u3nc(0, u3i_string("long-tag")));
  u3_noun typ = u3nt(c3__cell, lit, c3__noun);
  u3_noun set = u3nt(u3nt(c3__cell, u3k(a), c3__noun), u3nt(typ, 0, 0), 0);
  lit = u3nt(c3__atom, 'u', u3nc(0, u3i_string("long-tag")));
  want = u3nt(c3__cell, lit, u3k(b));
  cor = _fuse_core(u3nc(c3__fork, set), u3k(want), u3nc(0, 0));
  pro = u3wfu_fuse_135(cor);
  u3_assert(c3y == u3r_sing(pro, want));
  u3z(pro); u3z(cor); u3z(want);

  // A disjoint head still evaluates +repo for the held tail.
  cor = _fuse_core(u3nt(c3__cell, u3k(a), u3k(hol)), u3nt(c3__cell, u3k(b), u3k(b)),
                   u3nc(0, 0));
  pro = u3m_soft(0, u3wfu_fuse_135, cor);
  u3_assert(c3__exit == u3h(pro));
  u3z(pro);

  // The fork applies the same strict payload rule.
  set = u3nt(u3nt(c3__cell, a, hol), 0, 0);
  cor = _fuse_core(u3nc(c3__fork, set), u3nt(c3__cell, u3k(b), b),
                   u3nc(0, 0));
  pro = u3m_soft(0, u3wfu_fuse_135, cor);
  u3_assert(c3__exit == u3h(pro));
  u3z(pro);
}

// Tagging a type pair preserves the sample even after the gate is released.
static void
_test_type_pairs(void)
{
  u3_noun sample = u3nc(c3__noun, c3__noun);
  u3_noun cor = u3nt(0, sample, 0);
  u3_noun cell = u3wf_cell(cor);
  u3_noun face = u3wf_face(cor);
  u3z(cor);
  u3_assert(u3h(cell) == c3__cell && u3t(cell) == sample);
  u3_assert(u3h(face) == c3__face && u3t(face) == sample);
  u3z(cell); u3z(face);

  cor = u3nt(0, u3nc(c3__void, c3__noun), 0);
  u3_assert(u3wf_cell(cor) == c3__void);
  face = u3wf_face(cor);
  u3_assert(u3h(face) == c3__face && u3t(face) == u3x_at(u3x_sam, cor));
  u3z(face); u3z(cor);

  cor = u3nt(0, u3nc(c3__noun, c3__void), 0);
  u3_assert(u3wf_cell(cor) == c3__void && u3wf_face(cor) == c3__void);
  u3z(cor);
}

static void
_test_fork(void)
{
  // Even an equal pair of nested forks must collapse a singleton set.
  u3_noun one = u3nc(c3__fork, u3nt(c3__noun, 0, 0));
  u3_assert(c3__noun == u3kf_fork(u3nt(u3k(one), u3k(one), 0)));
  u3_assert(c3__noun == u3kf_fork(u3nt(c3__void, one, 0)));

  // The two different keys have the same mug and treap priority.
  u3_noun a = u3i_chub(UINT64_C(0xc001d00d0000b33f));
  u3_noun b = u3i_chub(UINT64_C(0xc001d00d00012a3e));
  u3_noun set = u3kdi_put(u3kdi_put(0, u3k(a)), u3k(b));
  u3_noun list = u3nq(u3k(b), a, b, 0);
  u3_noun want = u3nc(c3__fork, set);
  u3_noun pro = u3kf_fork(list);
  u3_assert(c3y == u3r_sing(pro, want));
  u3z(pro); u3z(want);
}

/* Removing a literal ignores its aura and preserves an open atom type. */
static void
_test_crop(void)
{
  u3_noun broad = u3nt(c3__atom, 'u', 0);
  u3_noun lit = u3nt(c3__atom, 's', u3nc(0, u3i_string("long-literal")));
  u3_noun one = u3nt(c3__atom, 'u', u3nc(0, 1));
  u3_noun sut = u3kf_fork(u3nq(lit, u3k(broad), u3k(one), 0));
  lit = u3nt(c3__atom, 'u', u3nc(0, u3i_string("long-literal")));
  u3_noun ref = u3kf_fork(u3nt(lit, u3nt(c3__atom, 'u', u3nc(0, 2)), 0));
  u3_noun want = u3kf_fork(u3nt(broad, one, 0));
  u3_noun arm = u3nc(1, 97);
  u3_noun van = u3nt(u3k(arm), sut, u3nc(u3nt(0, 0, c3y), 0));
  u3_noun cor = u3nt(u3k(arm), ref, van);
  u3_noun pro = u3wfu_crop_135(cor);
  u3_assert(c3y == u3r_sing(pro, want));
  u3z(pro); u3z(want);

  // A partial walk of a malformed reference leaves the gate in control.
  ref = u3nc(c3__fork, u3nt(u3nt(c3__atom, 'u', 0), 0, 42));
  van = u3i_edit(u3k(u3t(u3t(cor))), u3x_sam, u3nt(c3__atom, 'u', u3nc(0, 9)));
  u3z(cor);
  cor = u3nt(arm, ref, van);
  pro = u3wfu_crop_135(cor);
  u3_assert(97 == pro);
  u3z(cor);
}

static void
_check_redo(u3_noun sut, u3_noun ref, u3_noun want)
{
  u3_noun arm = u3nc(1, 97);
  u3_noun van = u3nt(u3k(arm), sut, u3nc(u3nt(0, 0, c3y), 0));
  u3_noun cor = u3nt(arm, ref, van);
  u3_noun pro = u3wfu_redo(cor);
  u3_assert(c3y == u3r_sing(want, pro));
  u3z(pro); u3z(cor); u3z(want);
}

static void
_save_redo_leg(u3_noun van, u3_noun sut, u3_noun typ, c3_y kel)
{
  u3_noun leg = u3t(sut);
  u3_noun arg = kel == 135 ? u3k(leg) : u3nc(u3k(leg), 0);
  u3_noun key = u3qfu_rest_key(van, sut, arg);
  u3z(u3z_save(u3z_memo_toss, key, u3k(typ)));
  u3z(arg);
}

static void
_test_redo_hold(c3_y kel, c3_t warm, c3_t loop, c3_t rename)
{
  u3_noun atom = u3nt(c3__atom, 'u', 0);
  u3_noun typ = u3nt(c3__cell, u3k(atom), c3__noun);
  u3_noun leg = u3nc(c3__noun, u3nt(c3__hand, u3k(typ), u3nc(1, 0)));
  u3_noun sut = u3nc(c3__hold, u3k(leg));
  u3_noun ref = rename ? u3nt(c3__cell, u3nt(c3__face, 'x', u3k(atom)), c3__noun)
                       : u3k(typ);
  u3_noun fan = loop ? u3nt(u3k(leg), 0, 0) : 0;
  u3_noun arm = u3nt(7, u3nc(1, 8*kel + 4*warm + 2*loop + rename), u3nc(1, 97));
  u3_noun van = u3nt(u3k(arm), u3k(sut), u3nc(u3nt(fan, 0, c3y), 0));
  if ( warm ) _save_redo_leg(van, sut, typ, kel);
  u3_noun cor = u3nt(arm, u3k(ref), van);
  u3_noun pro = kel == 135 ? u3wfu_redo_135(cor) : u3wfu_redo(cor);
  u3_noun want = !warm || loop ? 97 : (rename ? ref : sut);
  u3_assert(c3y == u3r_sing(pro, want));
  u3z(pro); u3z(cor); u3z(ref); u3z(sut); u3z(leg); u3z(typ); u3z(atom);
}

//  Both holds expand to cells with their respective holds in the tail.
//  Revisiting the ordered pair ends that descent. The renamed head still
//  changes the result of the enclosing hold.
//
static void
_test_redo_recursion(void)
{
  u3_noun sut = u3nt(c3__hold, c3__noun, 's');
  u3_noun ref = u3nt(c3__hold, c3__noun, 'r');
  u3_noun name = u3nt(c3__face, 'x', c3__noun);
  u3_noun a = u3nt(c3__cell, c3__noun, u3k(sut));
  u3_noun b = u3nt(c3__cell, u3k(name), u3k(ref));
  u3_noun arm = u3nc(1, 97);
  u3_noun van = u3nt(u3k(arm), u3k(sut), u3nc(u3nt(0, 0, c3y), 0));
  _save_redo_leg(van, sut, a, 137);
  _save_redo_leg(van, ref, b, 137);
  u3_noun cor = u3nt(arm, ref, van);
  u3_noun pro = u3wfu_redo(cor);
  u3_noun want = u3nt(c3__cell, name, sut);
  u3_assert(c3y == u3r_sing(pro, want));
  u3z(want); u3z(pro); u3z(cor); u3z(a); u3z(b);
}

// A recursive reference labels both fields. Independent runs of head types
// get their own products, and a disjoint tail leaves the decision to Hoon.
//
static void
_test_redo_list(void)
{
  u3_noun hold = u3nt(c3__hold, c3__noun, 'l');
  u3_noun nil = u3nt(c3__atom, 'u', u3nc(0, 0));
  u3_noun any = u3nt(c3__atom, 'u', 0);
  u3_noun cons = u3nt(c3__cell, u3nt(c3__face, 'i', u3k(any)),
                       u3nt(c3__face, 't', u3k(hold)));
  u3_noun exp = u3qf_forq(nil, cons);
  u3_noun arm = u3nc(1, 97);
  for ( c3_w bad = 0; bad <= 1; ++bad ) {
    u3_noun sut = bad ? u3nt(c3__atom, 'u', u3nc(0, 7)) : u3k(nil);
    u3_noun want = u3nt(c3__face, 't', u3k(sut));
    for ( c3_w j = 0; j < 160; ++j ) {
      u3_noun item = u3nt(c3__atom, 'u', u3nc(0, j / 16));
      sut = u3nt(c3__cell, u3k(item), sut);
      want = u3nt(c3__face, j == 159 ? 'l' : 't',
                  u3nt(c3__cell, u3nt(c3__face, 'i', item), want));
    }
    u3_noun van = u3nt(u3k(arm), sut, u3nc(u3nt(0, 0, c3y), 0));
    _save_redo_leg(van, hold, exp, 135);
    u3_noun cor = u3nt(u3k(arm), u3nt(c3__face, 'l', u3k(hold)), van);
    u3_noun pro = u3wfu_redo_135(cor);
    u3_assert(c3y == u3r_sing(pro, bad ? 97 : want));
    // Even an exact entry subject from an unrelated gate must punt.
    u3_noun fol = u3nt(11, u3nt(c3__mean, 1, 0), u3nt(9, 22, u3nc(0, 1)));
    u3_noun fields[] = {0, u3nt(0, 0, 0), 0, 4};
    for ( c3_w i = 4; i; --i ) fol = u3nt(8, u3nc(1, u3k(fields[i-1])), fol);
    u3_noun worker = u3nc(fol, u3k(u3t(cor)));
    for ( c3_w i = 0; i < 4; ++i ) worker = u3nc(fields[i], worker);
    u3_assert(u3_none == u3wfu_redo_dext_135(worker));
    u3z(worker);
    u3z(pro); u3z(cor); u3z(want);
  }
  u3z(arm); u3z(exp); u3z(cons); u3z(any); u3z(nil); u3z(hold);
}

static void
_test_redo(void)
{
  u3_noun atom = u3nt(c3__atom, 'u', 0);
  u3_noun x = u3nt(c3__face, 'x', u3k(atom));
  u3_noun yx = u3nt(c3__face, 'y', u3k(x));
  u3_noun xyx = u3nt(c3__face, 'x', u3k(yx));
  u3_noun ref = u3nt(c3__face, 'z',
                      u3nt(c3__hint, 0, u3nt(c3__face, 'x',
                        u3nt(c3__face, 'y', u3nt(c3__face, 'x', c3__noun)))));

  //  Both x and xyx overlap. The longest overlap leaves just z to add.
  //
  _check_redo(u3k(xyx), u3k(ref), u3nt(c3__face, 'z', u3k(xyx)));
  _check_redo(u3nt(c3__cell, u3k(x), c3__void),
              u3nt(c3__cell, u3nt(c3__face, 'y', c3__noun), u3k(ref)),
              u3nt(c3__cell, u3k(yx), c3__void));
  _check_redo(u3k(x), u3nt(c3__face, 'x', u3nt(c3__atom, 'u', 0)), u3k(x));

  // Exactly one alternative intersects the subject. Two matching names
  // need +dear's tool-stack set and go through the original gate.
  //
  u3_noun one = u3nt(c3__atom, 'u', u3nc(0, 1));
  u3_noun two = u3nt(c3__atom, 'u', u3nc(0, 2));
  u3_noun named = u3nt(c3__face, 'a', u3k(one));
  u3_noun other = u3nt(c3__face, 'b', two);
  _check_redo(u3k(one), u3qf_forq(named, other), u3k(named));
  _check_redo(u3k(atom), u3qf_forq(named, other), 97);

  // Only the inhabited tail supplies a name for the subject field.
  u3_noun live = u3nt(c3__cell, u3k(one),
                      u3nt(c3__face, 'x', u3nt(c3__hint, 0, u3k(atom))));
  u3_noun dead = u3nt(c3__cell, u3k(one),
                      u3nt(c3__face, 'y', u3nt(c3__hint, 0, c3__void)));
  _check_redo(u3nt(c3__cell, u3k(one), c3__noun), u3qf_forq(live, dead),
              u3nt(c3__cell, u3k(one), u3nt(c3__face, 'x', c3__noun)));
  u3z(live); u3z(dead);
  u3z(named); u3z(other); u3z(one);

  _test_redo_recursion();
  _test_redo_list();
  for ( c3_y kel = 135; kel <= 137; kel += 2 ) {
    _test_redo_hold(kel, 1, 0, 0);
    _test_redo_hold(kel, 1, 0, 1);
    _test_redo_hold(kel, 0, 0, 1);
    _test_redo_hold(kel, 1, 1, 1);
  }

  //  A residual tail runs the whole arm after releasing the completed head.
  //
  _check_redo(u3nt(c3__cell, u3k(x), u3nt(c3__hold, 7, 8)),
              u3nt(c3__cell, u3k(ref), u3k(x)), 97);
  u3_noun deep = u3k(x);
  for ( c3_w i_w = 0; i_w < 128; ++i_w ) deep = u3nt(c3__face, 'q', deep);
  _check_redo(deep, u3k(ref), 97);
  u3z(ref); u3z(xyx); u3z(yx); u3z(x); u3z(atom);
}

static void
_test_byte_text(void)
{
  const c3_y raw_y[] = {10, 'a', 0, 'b', 0, 10, 10, 'c', 13};
  u3_atom txt = u3i_bytes(sizeof(raw_y), raw_y);
  u3_noun lis = u3qe_leer(txt);
  u3_noun exp = u3nc(0, u3nq(0x620061, 0, 0x0d63, 0));
  u3_assert(c3y == u3r_sing(lis, exp));
  u3z(txt); u3z(lis); u3z(exp);

  const c3_y eol_y[] = {10, 'a', 0, 'b', 13, 10, 10};
  txt = u3i_bytes(sizeof(eol_y), eol_y);
  lis = u3qe_lune(txt);
  exp = u3nq(0, 0x0d620061, 0, 0);
  u3_assert(c3y == u3r_sing(lis, exp));
  u3z(txt); u3z(lis); u3z(exp);
  u3_assert(u3_nul == u3qe_lune(0));

  u3_noun err = u3m_soft(0, u3qe_lune, 'a');
  u3_assert(c3__exit == u3h(err));
  u3z(err);

  const c3_y dat_y[] = {0xff, 0x00, 0x01, 0x02, 0, 3, 0, 4, 5, 6, 7, 8};
  u3_atom big = u3i_bytes(sizeof(dat_y) - 3, dat_y + 3);
  lis = u3nc(0xff, u3nq(0, 0x0100, big, 0));
  txt = u3qc_rap(3, lis);
  exp = u3i_bytes(sizeof(dat_y), dat_y);
  u3_assert(c3y == u3r_sing(txt, exp));
  u3z(lis); u3z(txt); u3z(exp);

  // End a tape or switch to a wider atom on either side of a chunk boundary.
  c3_y buf_y[515];
  const c3_w lengths[] = {255, 256, 257, 511, 512, 513};
  for ( c3_w i = 0; i < c3_array_len(lengths); i++ ) {
    c3_w len_w = lengths[i];
    for ( c3_w j = 0; j < len_w; j++ ) buf_y[j] = 1 + (j % 251);
    buf_y[len_w] = 0;
    buf_y[len_w + 1] = 'y';
    for ( c3_w wide = 0; wide <= 1; wide++ ) {
      lis = u3i_byte_list(len_w, buf_y, u3nt(0, wide ? 0x7900 : 0, 0));
      txt = u3qc_rap(3, lis);
      exp = u3i_bytes(len_w + 2 * wide, buf_y);
      u3_assert(c3y == u3r_sing(txt, exp));
      u3z(lis); u3z(txt); u3z(exp);
    }
  }
}

static void
_test_byte_reverse(void)
{
  const c3_y bytes[] = {0, 1, 0x80, 2, 0xff, 0, 3, 0xfe, 4, 5, 0, 6, 7, 8, 9, 10, 11};
  for ( c3_w len_w = 0; len_w <= sizeof(bytes); len_w++ ) {
    u3_atom src = u3i_bytes(len_w, bytes);
    for ( c3_w wid_w = 0; wid_w <= sizeof(bytes) + 1; wid_w++ ) {
      c3_y expected[sizeof(bytes) + 1] = {0};
      for ( c3_w i_w = 0; i_w < c3_min(len_w, wid_w); i_w++ ) {
        expected[wid_w - 1 - i_w] = bytes[i_w];
      }
      u3_atom want = u3i_bytes(wid_w, expected);
      u3_atom got = u3qc_rev(3, wid_w, src);
      u3_assert(c3y == u3r_sing(want, got));
      u3z(got);
      if ( wid_w == u3r_met(3, src) ) {
        got = u3qc_swp(3, src);
        u3_assert(c3y == u3r_sing(want, got));
        u3z(got);
      }
      u3z(want);
    }
    u3z(src);
  }
}

static void
_test_byte_list(void)
{
  c3_y bytes[4097];
  for ( size_t i = 0; i < sizeof(bytes); i++ ) {
    bytes[i] = (c3_y)i;
  }

  // The nonempty tail stays shared across a cell-cache refill.
  u3m_hate(0);
  u3_noun tail = u3nc(42, 7);
  u3_noun list = u3i_byte_list(sizeof(bytes), bytes, u3k(tail));
  u3_noun next = list;
  for ( size_t i = 0; i < sizeof(bytes); i++ ) {
    u3_assert(bytes[i] == u3h(next));
    next = u3t(next);
  }
  u3_assert(tail == next);
  u3z(list);
  u3_assert(42 == u3h(tail));
  u3z(tail);
  u3z(u3m_love(0));
}

// Distinct indirect atoms share a mug, and each appears more than once.
static void
_test_loss_positions(void)
{
  c3_d x = UINT64_C(0xc001d00d0000b33f);
  c3_d y = UINT64_C(0xc001d00d00012a3e);
  u3_noun left  = u3nq(u3i_chub(x), u3i_chub(y), u3i_chub(x), 0);
  u3_noun right = u3nq(u3i_chub(y), u3i_chub(x), u3i_chub(y), 0);
  u3_assert(u3r_mug(u3h(left)) == u3r_mug(u3h(right)));
  u3_noun cor = u3nt(0, u3nc(left, right), 0);
  u3_noun got = u3we_loss(cor);
  u3_noun want = u3nt(u3i_chub(y), u3i_chub(x), 0);
  u3_assert(c3y == u3r_sing(got, want));
  u3z(want); u3z(got); u3z(cor);
}

static void
_test_og_raw(void)
{
  //  Seed 303 cancels the high byte of the first mixed digest. The
  //  one-bit final block is zero, so the result occupies 512 bits.
  //
  c3_d exp_d[] = {
    0xd365cb161e2f0924ULL, 0xed6b939d53331a82ULL,
    0x1b5a0417a48b047dULL, 0x61344a16510a0250ULL,
    0x8ced624366973ca3ULL, 0x78279e7f02b9025fULL,
    0xd3601fd289f760cfULL, 0x8db5428c219b521eULL
  };
  u3_atom exp = u3i_chubs(c3_array_len(exp_d), exp_d);
  u3_atom got = u3qeo_raw(303, 513);
  u3_assert(c3y == u3r_sing(exp, got));
  u3z(got); u3z(exp);

  u3_atom wide = u3qc_bex(256);
  u3_assert(0x2ec2e07a == u3qeo_raw(wide, 31));
  u3_assert(0 == u3qeo_raw(wide, 0));
  u3z(wide);
}

static u3_noun
_register_core(const char* name, u3_noun axis, u3_noun core)
{
  u3_noun parent = axis ? u3nc(0, axis) : u3nc(1, 0);
  u3j_mine(u3nt(u3i_string(name), parent, 0), u3k(core));
  return core;
}

// Build the sparse subject containing the constructor axes used by the decoder.
static u3_noun
_object_branch(u3_noun tree, c3_w axis, c3_w bit, u3_noun value)
{
  if ( !bit ) {
    u3z(tree);
    return value;
  }
  u3_noun head = 0, tail = 0;
  if ( c3y == u3du(tree) ) {
    head = u3k(u3h(tree));
    tail = u3k(u3t(tree));
  }
  u3z(tree);
  if ( axis & bit ) tail = _object_branch(tail, axis, bit >> 1, value);
  else head = _object_branch(head, axis, bit >> 1, value);
  return u3nc(head, tail);
}

static u3_noun
_object_arm(u3_noun battery, u3_noun name)
{
  u3_noun form = u3nt(8, u3nc(1, 0), u3nc(u3nc(1, battery), u3nc(0, 1)));
  if ( name ) {
    u3_noun clue = u3nt(name, u3nc(0, 7), 0);
    form = u3nt(7, form, u3nt(11, u3nc(c3__fast, u3nc(1, clue)), u3nc(0, 1)));
  }
  return form;
}

static void
_test_object_read(void)
{
  // Canonical jams of the Kelvin 135 ot-raw inner gate and got:by inner gate.
  static const c3_y object_bytes[] = {
    0x61, 0xd7, 0x64, 0xa1, 0x13, 0xe6, 0x6b, 0xb2, 0xd0, 0x09, 0xe5, 0x6b,
    0xb2, 0xd0, 0x09, 0xc7, 0x17, 0x73, 0xec, 0x10, 0x84, 0x43, 0x10, 0x16,
    0x7e, 0x41, 0xb4, 0x60, 0x3e, 0x08, 0x36, 0x1a, 0x16, 0x04, 0x4b, 0xcc,
    0x86, 0x99, 0x98, 0xb8, 0xc3, 0xd0, 0x4c, 0x0e, 0x82, 0x05, 0xd9, 0x02,
    0x7e, 0x5b, 0x59, 0x98, 0xbb, 0x38, 0x08, 0x16, 0x24, 0x03, 0xed, 0x7f,
    0x26, 0xd8, 0xff, 0x1f, 0x24, 0x43, 0x06, 0xd1, 0x9a, 0x0c, 0xbf, 0x44,
    0x07, 0xc1, 0x82, 0x64, 0x20, 0x3c, 0x87, 0x11, 0x1f, 0x24, 0x43, 0x06,
    0xd1, 0x9a, 0x0c, 0xbf, 0xa1, 0x6e, 0x2c, 0x0e, 0xf8, 0x63, 0x65, 0x6c,
    0xec, 0x02, 0x7e, 0x18, 0xdd, 0x5b, 0x3b, 0xe0, 0xd1, 0x85, 0xcd, 0x13,
    0x78, 0x6b, 0x65, 0xf9, 0x86, 0x5a, 0x38, 0x38, 0xdd, 0xf0, 0x1b, 0xea,
    0xc6, 0xe2, 0xa1, 0xba, 0x1e, 0x87, 0x27, 0x72, 0x28, 0xf9, 0x87, 0x99,
    0x1a, 0x04, 0x4b, 0x78, 0x3e, 0x48, 0x86, 0x0c, 0xa2, 0x35, 0x19, 0x7e,
    0x43, 0xdd, 0x18, 0x04, 0x0b, 0x82, 0x05, 0xc9, 0xc0, 0x5e, 0xdf, 0x04,
    0xff, 0xff, 0x0f, 0x92, 0x81, 0xea, 0x35, 0x88, 0xd6, 0x64, 0x42, 0x7c,
    0x28, 0xf9, 0x83, 0x64, 0xc8, 0x20, 0x5a, 0x93, 0x09, 0x02, 0x7f, 0x28,
    0xf9, 0x87, 0x92, 0xbf, 0xc9, 0xc2, 0x6d, 0x08, 0xc7, 0x84, 0xf7, 0x1b,
    0x4a, 0xfe, 0x86, 0x92, 0x3f, 0x08, 0x16, 0x04, 0x0b, 0x92, 0x81, 0xf4,
    0xdd, 0x84, 0xfe, 0x41, 0x32, 0x64, 0x10, 0xad, 0xc9, 0x04, 0xd1, 0x3f,
    0x94, 0xfc, 0x41, 0x32, 0x64, 0x10, 0xad, 0xc9, 0xd1, 0x70, 0x28, 0xf9,
    0x53,
  };
  static const c3_y got_bytes[] = {
    0x41, 0xb0, 0x20, 0x19, 0x38, 0xef, 0x26, 0xec, 0x07, 0xc9, 0x90, 0x41,
    0xb4, 0xb0, 0xc3, 0x2f, 0xd1, 0x4d, 0x16, 0x24, 0x03, 0xc5, 0x6f, 0xe2,
    0x07, 0xc9, 0x90, 0x41, 0xb4, 0xb0, 0x13, 0xe2, 0x89, 0x1c, 0x06, 0x20,
  };
  u3_noun bat = u3s_cue_xeno(sizeof(object_bytes), object_bytes);
  u3_noun got = u3s_cue_xeno(sizeof(got_bytes), got_bytes);
  c3_h flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3_noun root = _register_core("k135", 0, u3nc(u3nc(1, 9330), 0));
  u3_noun one = _register_core("one", 3, u3nc(u3nc(1, 9331), root));
  u3_noun get = u3nc(1, u3nc(0, 57)), need = u3nc(0, 13);
  u3_noun by = _object_branch(0, 445, 128, _object_arm(got, 0));
  by = _object_branch(by, 508, 128, _object_arm(u3k(get), c3__get));
  u3_noun layer = _object_branch(u3nc(0, one), 6103, 2048, _object_arm(u3k(by), c3__by));
  layer = _register_core("two", 3, _object_branch(layer, 1502, 512, _object_arm(u3k(need), c3__need)));
  u3_noun door = _register_core("by", 7, u3nt(by, 0, u3k(layer)));
  u3_noun getter = _register_core("get", 7, u3nt(get, 0, door));
  u3z(_register_core("need", 7, u3nt(need, 0, u3k(layer))));

  u3_noun factory = _object_arm(u3k(bat), 0);
  u3_noun env = _object_branch(0, 2047, 512, layer);
  env = _object_branch(env, 3006, 1024, _object_arm(u3k(factory), 0));
  u3_noun id = u3nt(u3nc(0, 6), 0, 0);
  u3_noun fields = u3nt(u3nc(1, u3k(id)), u3nc(2, id), 0);
  u3_noun map = u3kdb_put(u3kdb_put(0, 1, 11), 2, 22);
  u3_noun core = u3nq(bat, map, factory, u3nc(fields, env));

  u3m_hate(0);
  u3_noun kick = u3nt(9, 2, u3nc(0, 1));
  u3_noun value = u3n_nock_on(u3k(core), u3k(kick));
  u3_assert(value != u3_none && u3h(value) == 11 && u3t(value) == 22);
  u3z(value);
  u3_noun another = u3i_edit(u3k(core), 6, u3kdb_put(u3k(map), 2, 33));
  value = u3n_nock_on(another, u3k(kick));
  u3_assert(value != u3_none && u3h(value) == 11 && u3t(value) == 33);
  u3z(value);

  // A disabled native get runs its own formula and returns [~ 57].
  u3j_site site;
  u3j_gate_prep(&site, u3k(getter));
  u3_assert(site.ham_u && site.ham_u->fun_f == u3wdb_get);
  site.ham_u->liv = c3n;
  value = u3n_nock_on(u3k(core), u3k(kick));
  site.ham_u->liv = c3y;
  u3_assert(u3h(value) == 57 && u3t(value) == 57);
  u3z(value);
  u3j_gate_lose(&site);

  // The continuation is executable code in the context. It can return a
  // different tail with an identical outer battery, map and field list.
  u3_noun fixed = u3nt(u3nc(1, 99), 0, 0);
  u3_noun replacement = u3nc(1, u3nt(u3nc(1, fixed), 0, 0));
  u3_noun altered = u3i_edit(u3k(core), 64446, replacement);
  value = u3n_nock_on(altered, kick);
  u3_assert(u3h(value) == 11 && u3t(value) == 99);
  u3z(value);
  u3z(u3m_love(0));
  u3z(core);
  u3z(getter);
  u3C.wag_h = flags;
}

// A registration at axis 6 can overlap a previously selected gate at axis 7.
static void
_test_worker_dispatch(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3_noun k135 = _register_core("k135", 0, u3nc(u3nc(1, 9200), 0));
  u3_noun one = _register_core("one", 3, u3nc(u3nc(1, 9201), k135));
  u3_noun two = _register_core("two", 3, u3nc(u3nc(1, 9202), u3k(one)));
  u3_noun add = _register_core("add", 7, u3nt(u3nc(1, 9203), 0, u3k(one)));
  u3_noun mug = _register_core("mug", 7, u3nt(u3nc(1, 9204), 0, two));
  u3_noun other = u3nt(u3k(u3h(mug)), u3k(one), 0);
  u3_noun edit = u3nt(10, u3nc(6, u3nc(0, 3)), u3nc(0, 2));
  u3_noun call = u3nt(9, 2, edit);

  u3m_hate(0);
  for ( c3_w i = 0; i < 8; ++i ) {
    u3_noun sam = u3nc(i, 3);
    u3_assert(i + 3 == u3n_nock_on(u3nc(u3k(add), u3k(sam)), u3k(call)));
    u3_assert(u3r_mug(sam) == u3n_nock_on(u3nc(u3k(mug), u3k(sam)), u3k(call)));
    u3z(sam);
  }
  u3z(_register_core("other", 6, u3k(other)));
  u3_assert(u3r_mug(one) == u3n_nock_on(u3nc(u3k(mug), u3k(one)), u3k(call)));
  u3_assert(9204 == u3n_nock_on(u3nc(u3k(other), u3k(one)), u3k(call)));
  u3z(u3m_love(0));
  u3z(call); u3z(other); u3z(mug); u3z(add); u3z(one);
  u3C.wag_h = flags;
}

static u3_noun
_mapped_rule(u3_noun parent, u3_noun map, u3_noun rule)
{
  u3_noun cook = _register_core("cook", 7, u3nt(u3nc(1, 9130), u3nc(map, rule), u3k(parent)));
  return _register_core("fun", 7, u3nt(u3nc(1, 9131), 0, cook));
}

static void
_test_stir_registration(u3_noun parent)
{
  u3_noun outer = _register_core("shim", 7, u3nt(u3nc(1, 9140), u3nc(65, 65), u3k(parent)));
  // The ordinary formula fails at its input position when no jet applies.
  u3_noun bat = u3nc(u3nc(0, 12), u3nc(1, 0));
  u3_noun rule = _register_core("fun", 7, u3nt(u3k(bat), 0, outer));
  const u3j_harm* arm = u3j_gate_fixed_driver(rule);
  u3_assert(arm && arm->fun_f == u3we_shim_fun);
  u3_noun next = _register_core("mapped-sample", 0, u3nc(u3nc(4, 2), u3nc(65, 0)));
  // The first map registers a competing parent at axis 6. The second
  // character now selects the ordinary formula through its sample.
  u3_noun alias = u3nt(bat, u3k(next), 0);
  u3_noun clue = u3nt(u3i_string("other"), u3nc(0, 6), 0);
  u3_noun mine = u3nt(11, u3nc(c3__fast, u3nc(1, clue)), u3nc(1, alias));
  u3_noun map = u3nt(u3nt(7, mine, u3nc(1, 88)), 0, 0);
  u3_noun args = u3nt(0, u3nt(u3nc(0, 6), 0, 0), _mapped_rule(parent, map, rule));
  u3_noun tub = u3nc(u3nc(4, 1), u3nc(65, u3k(u3t(next))));
  u3_noun out = u3m_soft(0, u3we_stir_fun, u3nt(0, tub, u3nt(0, args, 0)));
  u3_noun want = u3nq(u3k(u3h(next)), 0, u3nc(88, 0), next);
  u3_assert(u3h(out) == 0 && c3y == u3r_sing(u3t(out), want));
  u3z(want); u3z(out);
}

static void
_test_stir(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3_noun parent = _register_core("k135", 0, u3nc(u3nc(1, 9100), 0));
  const char* path[] = {"one", "two", "tri", "qua"};
  for ( c3_w i = 0; i < c3_array_len(path); ++i )
    parent = _register_core(path[i], 3, u3nc(u3nc(1, 9101 + i), parent));

  const char* names[] = {"just", "shim", "mask"};
  u3_noun (*drivers[])(u3_noun) = {u3we_just_fun, u3we_shim_fun, u3we_mask_fun};
  u3_noun specs[] = {10, u3nc(0, 255), u3nl(0, 10, 63, 64, 127, 128, 255)};
  for ( c3_w n = 0; n < 2 * c3_array_len(names); ++n ) {
    c3_w i = n % c3_array_len(names);
    c3_t mapped = n >= c3_array_len(names);
    u3_noun outer = _register_core(names[i], 7, u3nt(u3nc(1, 9110 + i), u3k(specs[i]), u3k(parent)));
    u3_noun rule = _register_core("fun", 7, u3nt(u3nc(1, 9120 + i), 0, outer));
    u3_assert(c3y == u3j_gate_is(rule, drivers[i]));
    if ( mapped ) {
      u3_noun map = u3nt(u3nc(u3nc(0, 6), u3nc(1, 0)), 0, 0);
      rule = _mapped_rule(parent, map, rule);
    }
    u3_noun tapes[] = {
      0, u3nc(10, 37), u3nl(10, 10, 63, 64, 127, 128, 255, 256),
      u3nl(10, 10, 0), u3nl(10, u3nc(5, 6)), u3nl(0)
    };
    for ( c3_w k = 0; k < c3_array_len(tapes); ++k ) {
      for ( c3_w j = 0; j < 4; ++j ) {
        // Identity, a nonempty initial accumulator, and a reducer
        // selecting the first character distinguish fold order and sharing.
        u3_noun fol = j == 3 ? u3nc(u3nc(0, 12), u3nc(0, 13))
                             : u3nc(0, j == 2 ? 12 : 6);
        u3_noun gate = u3nt(fol, 0, 0);
        u3_noun args = u3nt(j == 1 ? 88 : 0, gate, u3k(rule));
        u3_noun nail = u3nc(u3nc(3, k == 5 ? u3a_direct_max : 7), u3k(tapes[k]));
        u3_noun cor = u3nt(0, nail, u3nt(0, args, 0));
        u3_noun fast = u3m_soft(0, u3we_stir_fun, u3k(cor));
        if ( !mapped && i != 0 && k == 3 && (j == 0 || j == 3) ) {
          u3_noun edge = u3t(fast);
          u3_assert(u3h(fast) == 0 && u3h(u3h(edge)) == 5 && u3t(u3h(edge)) == 2);
          u3_assert(c3y == u3r_sing(tapes[k], u3x_at(14, edge)));
        }
        u3C.wag_h |= u3o_debug_ram;
        u3_noun slow = u3m_soft(0, u3we_stir_fun, cor);
        u3C.wag_h &= ~u3o_debug_ram;
        u3_assert(c3y == u3r_sing(fast, slow));
        if ( k < 4 ) u3_assert(u3h(fast) == 0);
        if ( k == 5 && i != 0 ) u3_assert(u3h(fast) == c3__fail);
        u3z(slow); u3z(fast);
      }
      u3z(tapes[k]);
    }
    u3z(rule);
  }
  for ( c3_w i = 0; i < c3_array_len(specs); ++i ) u3z(specs[i]);
  _test_stir_registration(parent);
  u3z(parent);
  u3C.wag_h = flags;
}

static c3_i
_test_jets(void)
{
  c3_i ret_i = 1;

  _test_arm_axes();
  _test_fond();
  _test_fond_record();
  _test_peek();
  _test_chip();
  _test_chip_literal();
  _test_open_calls();
  _test_open_factory();
  _test_structured_mold();
  _test_base_molds();
  _test_union_molds();
  _test_play();
  _test_toss();
  _test_toss_fork();
  _test_nest();
  _test_mull_push();
  _test_mull_cond();
  _test_mull_read();
  _test_rest();
  _test_fuse();
  _test_crop();
  _test_type_pairs();
  _test_fork();
  _test_redo();

  _test_bulk_trees();
  _test_byte_text();
  _test_byte_reverse();
  _test_stir();
  _test_object_read();
  _test_worker_dispatch();
  _test_byte_list();
  _test_tree_union();
  _test_tree_difference();
  _test_tree_intersection();
  _test_bif_del();
  _test_put_rotation();
  _test_tree_find();
  _test_tree_tap();
  _test_loss_positions();

  // Both alternating triples are longest. The earlier right endpoint wins.
  u3_noun left = u3nc(1, u3nq(2, 1, 2, 0));
  u3_noun right = u3nc(2, u3nq(1, 2, 1, 0));
  u3_noun common = u3qe_loss(left, right);
  u3_noun expected = u3nq(2, 1, 2, 0);
  u3_assert(c3y == u3r_sing(common, expected));
  u3z(left); u3z(right); u3z(common); u3z(expected);

  // Shifted alternating lists have two optimal answers across several
  // machine words. The right list without its last element ends earlier.
  left = right = expected = u3_nul;
  for ( c3_w i = 193; i > 0; --i ) {
    left = u3nc(i & 1, left);
    right = u3nc((i + 1) & 1, right);
    if ( i < 193 ) expected = u3nc((i + 1) & 1, expected);
  }
  common = u3qe_loss(left, right);
  u3_assert(c3y == u3r_sing(common, expected));
  u3z(left); u3z(right); u3z(common); u3z(expected);

  // Two optimal paths end in the same suffix. +loss retains "bab".
  left = u3i_byte_list(6, (const c3_y*)"bbbabb", u3_nul);
  right = u3i_byte_list(5, (const c3_y*)"acbab", u3_nul);
  expected = u3i_byte_list(3, (const c3_y*)"bab", u3_nul);
  for ( c3_w i = 0; i < 40; ++i ) {
    left = u3nc(u3nc(i, i), left);
    right = u3nc(u3nc(i, i), right);
    expected = u3nc(u3nc(i, i), expected);
  }
  common = u3qe_loss(left, right);
  u3_assert(c3y == u3r_sing(common, expected));
  u3z(common);
  common = u3qe_loss(left, u3t(left));
  u3_assert(c3y == u3r_sing(common, u3t(left)));
  u3z(left); u3z(right); u3z(common); u3z(expected);

  _test_json_en_string();

  // Escapes on either side of a word boundary, including zero and DEL.
  const c3_y bytes[] = {'a','b','c','d','e','f','g','"',0,'\\',10,127,'z'};
  u3_noun json = u3nc(c3__s, u3i_bytes(sizeof(bytes), bytes));
  u3_noun text = u3qe_json_en(json);
  u3_assert(c3y == u3r_sing_c("\"abcdefg\\\"\\u0000\\\\\\n\\u007fz\"", text));
  u3z(json); u3z(text);

  if ( !_test_json_de_array() ) {
    fprintf(stderr, "test jets: json_de_array: failed\r\n");
    ret_i = 0;
  }
  if ( !_test_json_de_object() ) {
    fprintf(stderr, "test jets: json_de_object: failed\r\n");
    ret_i = 0;
  }
  if ( !_test_json_de_string() ) {
    fprintf(stderr, "test jets: json_de_string: failed\r\n");
    ret_i = 0;
  }
  if ( !_test_hike() ) {
    fprintf(stderr, "test jets: hike: failed\r\n");
    ret_i = 0;
  }
  if ( !_test_noun_order() ) {
    fprintf(stderr, "test jets: noun order: failed\r\n");
    ret_i = 0;
  }
  if ( !_test_cut() ) {
    fprintf(stderr, "test jets: cut: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_rub() ) {
    fprintf(stderr, "test jets: rub: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_scot_p() ) {
    fprintf(stderr, "test jets: scot p: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_date() ) {
    fprintf(stderr, "test jets: date: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_slaw_radix() ) {
    fprintf(stderr, "test jets: slaw radix: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_scot_t() ) {
    fprintf(stderr, "test jets: scot t: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_slaw_t() ) {
    fprintf(stderr, "test jets: slaw t: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_etch_ud() ) {
    fprintf(stderr, "test jets: etch_ud: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_etch_ux() ) {
    fprintf(stderr, "test jets: etch_ux: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_etch_uv() ) {
    fprintf(stderr, "test jets: etch_uv: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_etch_uw() ) {
    fprintf(stderr, "test jets: etch_uw: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_sift_ud() ) {
    fprintf(stderr, "test jets: sift_ud: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_base16() ) {
    fprintf(stderr, "test jets: base16: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_ob() ) {
    fprintf(stderr, "test jets: ob: failed\r\n");
    ret_i = 0;
  }

  _test_peg();
  _test_og_raw();

  if ( !_test_mas() ) {
    fprintf(stderr, "test jets: mas: failed\r\n");
    ret_i = 0;
  }

  if ( !_test_lug() ) {
    fprintf(stderr, "test jets: lug: failed\r\n");
    ret_i = 0;
  }

  return ret_i;
}

static void
_test_list_tail(void)
{
  // Each new child sees the contents of its own ancestor list.
  for ( c3_w run = 0; run < 2; ++run ) {
    u3m_hate(0);
    u3_noun list = 42, copy = 42;
    for ( c3_w i = 8192; i; --i ) {
      list = u3nc(run + i, list);
      copy = u3nc(run + i, copy);
    }
    u3_assert(u3h(u3r_list_tail(64, list)) == 65 + run);
    u3m_hate(0);

    // Cross each doubling boundary, then revisit earlier positions.
    for ( c3_w i = 0; i < 8192; i += 17 ) {
      u3_assert(u3h(u3r_list_tail(i, list)) == run + i + 1);
    }
    u3_assert(u3_none == u3r_list_tail(u3a_direct_max, list));
    u3_assert(42 == u3qb_slag(8192, list));
    u3_assert(u3_nul == u3qb_slag(8193, list));
    for ( c3_w i = 8192; i; --i ) {
      u3_assert(u3h(u3r_list_tail(i - 1, list)) == run + i);
    }
    // Unification can redirect an ancestor's tail while a child borrows it.
    u3r_list_tail(4096, list);
    u3_assert(c3y == u3r_sing(list, copy));
    u3_assert(run + 4098 == u3qb_snag(4097, list));
    u3m_hate(0);
    u3_assert(run + 2049 == u3qb_snag(2048, list));
    u3_noun suffix = u3m_love(u3qb_slag(2048, list));
    suffix = u3m_love(suffix);
    u3z(list);
    u3z(copy);
    u3_assert(run + 2049 == u3h(suffix));
    u3z(suffix);
    u3z(u3m_love(0));
  }
}

static void
_test_list_prefix(void)
{
  u3_noun lis = u3nt(10, 20, u3_nul);
  u3_noun all = u3qb_scag(2, lis);
  u3_noun cat = u3qb_weld(lis, u3_nul);
  u3_assert(all == lis && cat == lis);
  u3z(lis);
  u3z(cat);
  u3_assert(20 == u3h(u3t(all)));
  u3z(all);

  // The unconsumed tail can be any noun.
  lis = u3nt(10, 20, 42);
  u3_noun pre = u3qb_scag(2, lis);
  u3z(lis);
  u3_assert(10 == u3h(pre) && 20 == u3h(u3t(pre)) && u3_nul == u3t(u3t(pre)));
  u3z(pre);

  lis = u3_nul;
  for ( c3_w i = 32; i; --i ) lis = u3nc(i, lis);
  pre = u3qb_scag(31, lis);
  u3z(lis);
  u3_noun t = pre;
  for ( c3_w i = 1; i <= 31; ++i ) {
    u3_assert(i == u3h(t));
    t = u3t(t);
  }
  u3_assert(u3_nul == t);
  u3z(pre);
}

/* main(): run all test cases.
*/
int
main(int argc, char* argv[])
{
  _setup();
  _test_can();
  _test_list_tail();
  _test_list_prefix();

  if ( !_test_jets() ) {
    fprintf(stderr, "test jets: failed\r\n");
    exit(1);
  }

  //  GC, failing on a leak
  //
  u3C.wag_h |= u3o_leak_crash;
  u3m_grab();

  fprintf(stderr, "test jets: ok\r\n");
  return 0;
}
