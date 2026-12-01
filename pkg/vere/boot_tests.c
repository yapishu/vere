/// @file

#include "ivory.h"
#include "jets/q.h"
#include "noun.h"
#include "ur/ur.h"
#include "vere.h"

/* _setup(): prepare for tests.
*/
static void
_setup(void)
{
  c3_d          len_d = u3_Ivory_pill_len;
  c3_y*         byt_y = u3_Ivory_pill;
  u3_cue_xeno*  sil_u;
  u3_weak       pil;

  u3C.wag_h |= u3o_hashless;
  u3m_boot_lite(1 << 27);
  sil_u = u3s_cue_xeno_init_with(ur_fib27, ur_fib28);
  if ( u3_none == (pil = u3s_cue_xeno_with(sil_u, len_d, byt_y)) ) {
    printf("*** fail _setup 1\n");
    exit(1);
  }
  u3s_cue_xeno_done(sil_u);
  if ( c3n == u3v_boot_lite(pil) ) {
    printf("*** fail _setup 2\n");
    exit(1);
  }
}

/* _test_lily(): test small noun parsing.
*/
static void
_test_lily()
{
  c3_l lit_l;

  //  1: value too large should fail
  {
    c3_w big_w[] = {(c3_w)0, (c3_w)0, (c3_w)1};
    u3_noun big = u3i_words(3, big_w);
    u3_noun cod = u3dc("scot", c3__uv, big);

    if ( c3y == u3v_lily(c3__uv, cod, &lit_l) ) {
      printf("*** fail _test_lily-1\n");
      exit(1);
    }
  }

  //  2a: maximum direct atom value should succeed
  {
    u3_noun cod = u3dc("scot", c3__ud, u3a_direct_max);
    if ( (c3n == u3v_lily(c3__ud, cod, &lit_l)) ||
         (u3a_direct_max != lit_l) ) {
      printf("*** fail _test_lily-2a\n");
      exit(1);
    }
  }

  //  2b: value with indirect flag set should fail: "strange lily"
  {
    u3_noun cod = u3dc("scot", c3__ux, u3i_word(u3a_indirect_flag));
    if ( c3y == u3v_lily(c3__ux, cod, &lit_l) ) {
      printf("*** fail _test_lily-2b\n");
      exit(1);
    }
  }

  //  3: small values should work
  {
    u3_noun cod = u3dc("scot", c3__ud, 42);
    if ( (c3n == u3v_lily(c3__ud, cod, &lit_l)) ||
         (42 != lit_l) ) {
      printf("*** fail _test_lily-3\n");
      exit(1);
    }
  }

  //  4: zero should work
  {
    u3_noun cod = u3dc("scot", c3__ud, 0);
    if ( (c3n == u3v_lily(c3__ud, cod, &lit_l)) ||
         (0 != lit_l) ) {
      printf("*** fail _test_lily-4\n");
      exit(1);
    }
  }
}

#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
static u3_noun
_flat_retag(u3_noun noun)
{
  if ( c3y == u3du(noun) ) return u3nc(_flat_retag(u3h(noun)), _flat_retag(u3t(noun)));
  return noun == c3__rose ? c3_s4('f','o','r','k') : u3k(noun);
}

// A late guard miss releases every prefix cell. On success the final
// tape supplies the tail of the output directly.
static void
_test_flat_batches(u3_noun cor, const u3n_prog* prog, u3_noun tag)
{
  u3_noun item = u3nc(17, 19), leaf = u3nc(c3__leaf, u3nc(u3k(item), 0));
  u3_noun kids = 0, tail = u3i_tape("end");
  for ( c3_w i = 0; i < 1025; ++i ) kids = u3nc(u3k(leaf), kids);
  u3z(leaf);
  u3_noun node = u3nt(tag, u3nt(0, 0, u3k(tail)), u3k(kids));
  u3_noun sub = u3i_edit(u3k(cor), 6, node);
  u3_noun out = u3n_flat_try(sub, prog);
  u3_assert(out != u3_none);
  u3_noun it = out;
  for ( c3_w i = 0; i < 1025; ++i ) {
    u3_assert(u3h(it) == item);
    it = u3t(it);
  }
  u3_assert(it == tail);
  u3z(out); u3z(sub); u3z(tail);

  node = u3nt(tag, u3nt(0, 0, 42), kids);
  sub = u3i_edit(u3k(cor), 6, node);
  c3_w refs = u3a_use(item);
  u3_assert(u3_none == u3n_flat_try(sub, prog));
  u3_assert(refs == u3a_use(item));
  u3z(sub); u3z(item);
}

// Change the join constructor under an already compiled renderer. Its
// replacement scries, so every invocation observes the current namespace.
static void
_test_flat_join(void)
{
  u3_noun source = u3v_wish("~(. re ~)");
  u3m_hate(0);
  u3_noun door = u3i_edit(u3k(source), 2, _flat_retag(u3h(source)));
  u3_noun kids = u3nt(u3i_string("A"), u3nc(c3__leaf, u3i_tape("B")), 0);
  u3_noun node = u3nt(c3_s4('f','o','r','k'), u3nt(u3i_tape(","), u3i_tape("("), u3i_tape(")")), kids);
  u3_noun cor = u3i_edit(u3k(door), 6, node);
  u3j_site site = { .axe = 5, .bat = u3_none, .bas = u3_none, .loc = u3_none };
  u3_assert(u3_none == u3j_site_kick(cor, &site));
  u3n_prog* prog = u3to(u3n_prog, site.pog_p);
  u3_assert(prog->cal_u.len_w == 8 && prog->byc_u.entry_s > 3);
  u3_noun want = u3i_tape("(A,B)");
  u3_noun out = u3n_burn(site.pog_p, u3k(cor));
  u3_assert(c3y == u3r_sing(out, want));
  u3z(out);
  out = u3n_flat_try(cor, prog);
  u3_assert(out != u3_none && c3y == u3r_sing(out, want));
  u3z(out); u3z(want);
  _test_flat_batches(cor, prog, c3_s4('f','o','r','k'));

  u3_noun path = u3qc_peg(prog->byc_u.entry_s & 255, prog->cal_u.sit_u[2].axe);
  u3_noun scry = u3nt(12, u3nc(1, 0), u3nc(1, 42));
  cor = u3i_edit(cor, path, u3nc(1, u3nt(scry, 0, 0)));
  u3z(path);
  u3_assert(u3_none == u3n_flat_try(cor, prog));
  for ( c3_w i = 70; i <= 71; ++i ) {
    want = u3nc(i, u3_nul);
    u3_noun sky = u3nt(u3nc(1, u3nt(0, 0, u3k(want))), 0, 0);
    out = u3m_soft_run(sky, u3n_nock_on, u3k(cor), u3nt(9, 5, u3nc(0, 1)));
    u3_assert(u3h(out) == 0 && c3y == u3r_sing(u3t(out), want));
    u3z(out); u3z(want);
  }
  u3j_site_lose(&site);
  u3z(cor); u3z(door);
  u3z(u3m_love(0)); u3z(source);
}
#endif

/* Equal cells with distinct children and different mug cache states
** acquire one representative. Swapping the children gives another.
*/
static void
_test_melt_cells(void)
{
  u3_noun a = u3nc(u3nc(u3i_string("melt test atom"), 7), 42);
  u3_noun b = u3nc(u3nc(u3i_string("melt test atom"), 7), 42);
  u3_noun c = u3nc(42, u3k(u3h(b)));
  u3_noun d;

  (void)u3r_mug(a);
  u3h_put(u3R->cax.per_p, c3__melt, u3nq(a, u3k(b), b, c));
  (void)u3_melt_all(0, 0);

  u3_weak val = u3h_git(u3R->cax.per_p, c3__melt);
  u3_assert(u3_none != val && c3y == u3r_qual(val, &a, &b, &c, &d));
  u3_assert(a == b && b == c && a != d);
  u3_assert(u3h(a) == u3t(d) && u3t(a) == 42 && u3h(d) == 42);
  u3h_del(u3R->cax.per_p, c3__melt);
}

#ifndef U3_MEMORY_DEBUG
/* A rock write can fail after evacuation. The rebuilt core still owns
** one shared copy of a multi-page atom with all its bytes intact.
*/
static void
_test_cram_write_failure(void)
{
  c3_y buf_y[3 * 16384 + 17];
  for ( size_t i = 0; i < sizeof(buf_y); i++ ) {
    buf_y[i] = 1 + i % 251;
  }
  u3_atom a = u3i_bytes(sizeof(buf_y), buf_y);
  u3_atom b = u3i_bytes(sizeof(buf_y), buf_y);
  u3_assert(a != b);
  u3A->roc = u3nt(a, b, u3A->roc);

  // An empty directory has no .urb parent for the rock.
  uv_fs_t req_u;
  u3_assert(0 == uv_fs_mkdtemp(NULL, &req_u, "cram-test-XXXXXX", NULL));
  c3_o ret_o = u3u_cram((c3_c*)req_u.path, u3A->eve_d);
  u3_assert(0 == c3_rmdir(req_u.path));
  uv_fs_req_cleanup(&req_u);

  u3_assert(c3n == ret_o);
  a = u3h(u3A->roc);
  b = u3h(u3t(u3A->roc));
  u3_atom exp = u3i_bytes(sizeof(buf_y), buf_y);
  u3_assert(a == b && c3y == u3r_sing(a, exp));
  u3z(exp);
}
#endif

/* main(): run all test cases.
*/
int
main(int argc, char* argv[])
{
  _setup();

  _test_lily();
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
  _test_flat_join();
#endif
  _test_melt_cells();
#ifndef U3_MEMORY_DEBUG
  _test_cram_write_failure();
#endif

  fprintf(stderr, "test boot: ok\n");
  return 0;
}
