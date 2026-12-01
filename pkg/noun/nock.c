/// @file

#include "nock.h"

#include "allocate.h"
#include "hashtable.h"
#include "imprison.h"
#include "jets.h"
#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"
#include "manage.h"
#include "options.h"
#include "retrieve.h"
#include "trace.h"
#include "vortex.h"
#include "xtract.h"
#include "zave.h"
#include "events.h"

//  measurement: home-road programs looked up this interval
//
#define NAME    _cn_used
#define KEY_TY  u3_post
#define HASH_FN vt_hash_integer
#define CMPR_FN vt_cmpr_integer
#include "verstable.h"

static struct {
  c3_t     ini_t;
  _cn_used use_u;
} _cn_meas_u;


// define to have each opcode printed as it executes,
// along with some other debugging info
#        undef VERBOSE_BYTECODE

#if 0
// Retained for debugging purposes.
static u3_noun _n_nock_on(u3_noun bus, u3_noun fol);

/* _n_hint(): process hint.
*/
static u3_noun
_n_hint(u3_noun zep,
        u3_noun hod,
        u3_noun bus,
        u3_noun nex)
{
  switch ( zep ) {
    default: {
      // u3m_p("weird zep", zep);
      u3a_lose(zep);
      u3a_lose(hod);

      return _n_nock_on(bus, nex);
    }

    case c3__hunk:
    case c3__lose:
    case c3__mean:
    case c3__spot: {
      u3_noun tac = u3nc(zep, hod);
      u3_noun pro;

      u3t_push(tac);
#if 0
      {
        static int low_i;

        if ( !low_i ) {
          low_i = 1;
          if ( 0 == (u3R->pro.nox_d % 65536ULL) ) {
            if ( c3__spot == zep ) {
              u3l_log("spot %d/%d : %d/%d",
                      u3h(u3h(u3t(hod))),
                      u3t(u3h(u3t(hod))),
                      u3h(u3t(u3t(hod))),
                      u3t(u3t(u3t(hod))));
            }
          }
          low_i = 0;
        }
      }
#endif
      pro = _n_nock_on(bus, nex);
      u3t_drop();

      return pro;
    }

    case c3__live: {
      if ( c3y == u3ud(hod) ) {
        u3t_off(noc_o);
        u3t_heck(hod);
        u3t_on(noc_o);
      } else {
        u3z(hod);
      }
      return _n_nock_on(bus, nex);
    }

    case c3__slog: {
      if ( !(u3C.wag_h & u3o_quiet) ) {
        u3t_off(noc_o);
        u3t_slog(hod);
        u3t_on(noc_o);
      }
      return _n_nock_on(bus, nex);
    }

    case c3__germ: {
      u3_noun pro = _n_nock_on(bus, nex);

      if ( c3y == u3r_sing(pro, hod) ) {
        u3z(pro); return hod;
      } else {
        u3z(hod); return pro;
      }
    }

    case c3__fast: {
      u3_noun pro = _n_nock_on(bus, nex);

      u3t_off(noc_o);
      u3j_mine(hod, u3k(pro));
      u3t_on(noc_o);

      return pro;
    }

    case c3__memo: {
      u3z(hod);
#if 0
      return _n_nock_on(bus, nex);
#else
      {
        u3_noun pro = u3z_find_2(144 + c3__nock, bus, nex);

        if ( pro != u3_none ) {
          u3z(bus); u3z(nex);
          return pro;
        }
        pro = _n_nock_on(u3k(bus), u3k(nex));

        if ( &(u3H->rod_u) != u3R ) {
          u3z_save_2(144 + c3__nock, bus, nex, pro);
        }

        u3z(bus); u3z(nex);

        return pro;
      }
#endif
    }

    case c3__sole: {
      u3z(hod);
      {
        u3_noun pro = _n_nock_on(bus, nex);

        // return u3z_uniq(pro);
        return pro;
      }
    }
  }
}

/* _n_nock_on(): produce .*(bus fol).  Do not virtualize.
*/
static u3_noun
_n_nock_on(u3_noun bus, u3_noun fol)
{
  u3_noun hib, gal;

  while ( 1 ) {
    hib = u3h(fol);
    gal = u3t(fol);

#ifdef U3_CPU_DEBUG
    u3R->pro.nox_d += 1;
#endif

    if ( c3y == u3du(hib) ) {
      u3_noun poz, riv;

      poz = _n_nock_on(u3k(bus), u3k(hib));
      riv = _n_nock_on(bus, u3k(gal));

      u3a_lose(fol);
      return u3i_cell(poz, riv);
    }
    else switch ( hib ) {
      default: return u3m_bail(c3__exit);

      case 0: {
        if ( c3n == u3ud(gal) ) {
          return u3m_bail(c3__exit);
        }
        else {
          u3_noun pro = u3k(u3at(gal, bus));

          u3a_lose(bus); u3a_lose(fol);
          return pro;
        }
      }
      u3_assert(!"not reached");

      case 1: {
        u3_noun pro = u3k(gal);

        u3a_lose(bus); u3a_lose(fol);
        return pro;
      }
      u3_assert(!"not reached");

      case 2: {
        u3_noun nex = _n_nock_on(u3k(bus), u3k(u3t(gal)));
        u3_noun seb = _n_nock_on(bus, u3k(u3h(gal)));

        u3a_lose(fol);
        bus = seb;
        fol = nex;
        continue;
      }
      u3_assert(!"not reached");

      case 3: {
        u3_noun gof, pro;

        gof = _n_nock_on(bus, u3k(gal));
        pro = u3du(gof);

        u3a_lose(gof); u3a_lose(fol);
        return pro;
      }
      u3_assert(!"not reached");

      case 4: {
        u3_noun gof, pro;

        gof = _n_nock_on(bus, u3k(gal));
        pro = u3i_vint(gof);

        u3a_lose(fol);
        return pro;
      }
      u3_assert(!"not reached");

      case 5: {
        u3_noun wim = _n_nock_on(bus, u3k(gal));
        u3_noun pro = u3r_sing(u3h(wim), u3t(wim));

        u3a_lose(wim); u3a_lose(fol);
        return pro;
      }
      u3_assert(!"not reached");

      case 6: {
        u3_noun b_gal, c_gal, d_gal;

        u3x_trel(gal, &b_gal, &c_gal, &d_gal);
        {
          u3_noun tys = _n_nock_on(u3k(bus), u3k(b_gal));
          u3_noun nex;

          if ( 0 == tys ) {
            nex = u3k(c_gal);
          } else if ( 1 == tys ) {
            nex = u3k(d_gal);
          } else return u3m_bail(c3__exit);

          u3a_lose(fol);
          fol = nex;
          continue;
        }
      }
      u3_assert(!"not reached");

      case 7: {
        u3_noun b_gal, c_gal;

        u3x_cell(gal, &b_gal, &c_gal);
        {
          u3_noun bod = _n_nock_on(bus, u3k(b_gal));
          u3_noun nex = u3k(c_gal);

          u3a_lose(fol);
          bus = bod;
          fol = nex;
          continue;
        }
      }
      u3_assert(!"not reached");

      case 8: {
        u3_noun b_gal, c_gal;

        u3x_cell(gal, &b_gal, &c_gal);
        {
          u3_noun heb = _n_nock_on(u3k(bus), u3k(b_gal));
          u3_noun bod = u3nc(heb, bus);
          u3_noun nex = u3k(c_gal);

          u3a_lose(fol);
          bus = bod;
          fol = nex;
          continue;
        }
      }
      u3_assert(!"not reached");

      case 9: {
        u3_noun b_gal, c_gal;

        u3x_cell(gal, &b_gal, &c_gal);
        {
          u3_noun seb = _n_nock_on(bus, u3k(c_gal));
          u3_noun pro;

          u3t_off(noc_o);
          pro = u3j_kick(seb, b_gal);
          u3t_on(noc_o);

          if ( u3_none != pro ) {
            u3a_lose(fol);
            return pro;
          }
          else {
            if ( c3n == u3ud(b_gal) ) {
              return u3m_bail(c3__exit);
            }
            else {
              u3_noun nex = u3k(u3at(b_gal, seb));

              u3a_lose(fol);
              bus = seb;
              fol = nex;
              continue;
            }
          }
        }
      }
      u3_assert(!"not reached");

      case 10: {
        u3_noun p_gal, q_gal;

        u3x_cell(gal, &p_gal, &q_gal);
        {
          u3_noun zep, hod, nex;

          if ( c3y == u3du(p_gal) ) {
            u3_noun b_gal = u3h(p_gal);
            u3_noun c_gal = u3t(p_gal);
            u3_noun d_gal = q_gal;

            zep = u3k(b_gal);
            hod = _n_nock_on(u3k(bus), u3k(c_gal));
            nex = u3k(d_gal);
          }
          else {
            u3_noun b_gal = p_gal;
            u3_noun c_gal = q_gal;

            zep = u3k(b_gal);
            hod = u3_nul;
            nex = u3k(c_gal);
          }

          u3a_lose(fol);
          return _n_hint(zep, hod, bus, nex);
        }
      }

      case 11: {
        u3_noun ref = _n_nock_on(u3k(bus), u3k(u3h(gal)));
        u3_noun gof = _n_nock_on(bus, u3k(u3t(gal)));
        u3_noun val;

        u3t_off(noc_o);
        val = u3m_soft_esc(u3k(ref), u3k(gof));
        u3t_on(noc_o);

        if ( !_(u3du(val)) ) {
          u3m_bail(u3nt(1, gof, 0));
        }
        if ( !_(u3du(u3t(val))) ) {
          //
          //  replace with proper error stack push
          //
          u3t_push(u3nt(c3__hunk, ref, gof));
          return u3m_bail(c3__exit);
        }
        else {
          u3_noun pro;

          u3z(ref);
          u3z(gof);
          u3z(fol);
          pro = u3k(u3t(u3t(val)));
          u3z(val);

          return pro;
        }
      }
      u3_assert(!"not reached");
    }
  }
}
#endif

// Several opcodes "overflow" (from byte to short index) to their successor, so
// order can matter here.
// Note that we use an X macro (https://en.wikipedia.org/wiki/X_Macro) to unify
// the opcode's enum name, string representation, and computed goto into a
// single structure.
#define OPCODES                                                                \
  /* non-nock bytecodes */                                                     \
  X(HALT, "halt", &&do_halt),  /*  0: terminator, end of bytcode program */    \
  X(BAIL, "bail", &&do_bail),  /*  1: deterministic crash */                   \
  /* stack manipulation */                                                     \
  X(COPY, "copy", &&do_copy),  /*  2 */                                        \
  X(SWAP, "swap", &&do_swap),  /*  3 */                                        \
  X(TOSS, "toss", &&do_toss),  /*  4 */                                        \
  /* auto-cons */                                                              \
  X(AUTO, "auto", &&do_auto),  /*  5: kept */                                  \
  X(AULT, "ault", &&do_ault),  /*  6: lost */                                  \
  /* general purposes */                                                       \
  X(SNOC, "snoc", &&do_snoc),  /*  7: keep */                                  \
  X(SNOL, "snol", &&do_snol),  /*  8: lose */                                  \
  /* nock 0: head */                                                           \
  X(HEAD, "head", &&do_head),  /*  9: keep */                                  \
  X(HELD, "held", &&do_held),  /* 10: lose */                                  \
  /* nock 0: tail */                                                           \
  X(TAIL, "tail", &&do_tail),  /* 11: keep */                                  \
  X(TALL, "tall", &&do_tall),  /* 12: lose */                                  \
  /* nock 0: fragment (keep) */                                                \
  X(FABK, "fabk", &&do_fabk),  /* 13: c3_y */                                  \
  X(FASK, "fask", &&do_fask),  /* 14: c3_s */                                  \
  X(FIBK, "fibk", &&do_fibk),  /* 15: c3_y */                                  \
  X(FISK, "fisk", &&do_fisk),  /* 16: c3_s */                                  \
  /* nock 0: fragment (lose) */                                                \
  X(FABL, "fabl", &&do_fabl),  /* 17: c3_y */                                  \
  X(FASL, "fasl", &&do_fasl),  /* 18: c3_s */                                  \
  X(FIBL, "fibl", &&do_fibl),  /* 19: c3_y */                                  \
  X(FISL, "fisl", &&do_fisl),  /* 20: c3_s */                                  \
  /* nock 1: literal (keep) */                                                 \
  X(LIT0, "lit0", &&do_lit0),  /* 21: a literal 0 */                           \
  X(LIT1, "lit1", &&do_lit1),  /* 22: a literal 1 */                           \
  X(LITB, "litb", &&do_litb),  /* 23: c3_y */                                  \
  X(LITS, "lits", &&do_lits),  /* 24: c3_s */                                  \
  X(LIBK, "libk", &&do_libk),  /* 25: c3_y */                                  \
  X(LISK, "lisk", &&do_lisk),  /* 26: c3_s */                                  \
  /* nock 1: literal (lose) */                                                 \
  X(LIL0, "lil0", &&do_lil0),  /* 27: a literal 0 */                           \
  X(LIL1, "lil1", &&do_lil1),  /* 28: a literal 1 */                           \
  X(LILB, "lilb", &&do_lilb),  /* 29: c3_y */                                  \
  X(LILS, "lils", &&do_lils),  /* 30: c3_s */                                  \
  X(LIBL, "libl", &&do_libl),  /* 31: c3_y */                                  \
  X(LISL, "lisl", &&do_lisl),  /* 32: c3_s */                                  \
  /* nock 2: nock */                                                           \
  X(NOLK, "nolk", &&do_nolk),  /* 33, lost */                                  \
  X(NOCT, "noct", &&do_noct),  /* 34, tail */                                  \
  X(NOCK, "nock", &&do_nock),  /* 35, kept */                                  \
  /* nock 3 & 4 */                                                             \
  X(DEEP, "deep", &&do_deep),  /* 36 */                                        \
  X(BUMP, "bump", &&do_bump),  /* 37 */                                        \
  /* nock 5: equality */                                                       \
  X(SAM0, "sam0", &&do_sam0),  /* 38: test that it is equal to 0 */            \
  X(SAM1, "sam1", &&do_sam1),  /* 39: test that it is equal to 1 */            \
  X(SAMB, "samb", &&do_samb),  /* 40: test equality for vars size c3_b */      \
  X(SAMS, "sams", &&do_sams),  /* 41: test equality for vars size c3_s */      \
  X(SANB, "sanb", &&do_sanb),  /* 42: test equality for vars size c3_b */      \
  X(SANS, "sans", &&do_sans),  /* 43: test equality for vars size c3_s */      \
  X(SAME, "same", &&do_same),  /* 44 */                                        \
  X(SALM, "salm", &&do_salm),  /* 45 */                                        \
  X(SAMC, "samc", &&do_samc),  /* 46 */                                        \
  /* related to nock 6: unconditional skips */                                 \
  X(SBIP, "sbip", &&do_sbip),  /* 47: c3_b */                                  \
  X(SIPS, "sips", &&do_sips),  /* 48: c3_s */                                  \
  X(SWIP, "swip", &&do_swip),  /* 49: c3_h */                                  \
  /* related to nock 6: conditional skips */                                   \
  X(SBIN, "sbin", &&do_sbin),  /* 50: c3_b */                                  \
  X(SINS, "sins", &&do_sins),  /* 51: c3_s */                                  \
  X(SWIN, "swin", &&do_swin),  /* 52: c3_h */                                  \
  /* nock 9 */                                                                 \
  X(KICB, "kicb", &&do_kicb),  /* 53: c3_b */                                  \
  X(KICS, "kics", &&do_kics),  /* 54: c3_s */                                  \
  X(TICB, "ticb", &&do_ticb),  /* 55: c3_b */                                  \
  X(TICS, "tics", &&do_tics),  /* 56: c3_s */                                  \
  /* nock 12: scry (only defined in arvo, not in base nock spec) */            \
  X(WILS, "wils", &&do_wils),  /* 57 */                                        \
  X(WISH, "wish", &&do_wish),  /* 58 */                                        \
  /* nock 11: hint processing */                                               \
  X(BUSH, "bush", &&do_bush),  /* 59: c3_b */                                  \
  X(SUSH, "sush", &&do_sush),  /* 60: c3_s */                                  \
  X(DROP, "drop", &&do_drop),  /* 61 */                                        \
  X(HECK, "heck", &&do_heck),  /* 62 */                                        \
  X(SLOG, "slog", &&do_slog),  /* 63 */                                        \
  /* nock 11: fast (keep) */                                                   \
  X(BAST, "bast", &&do_bast),  /* 64: c3_b */                                  \
  X(SAST, "sast", &&do_sast),  /* 65: c3_s */                                  \
  /* nock 11: fast (lost) */                                                   \
  X(BALT, "balt", &&do_balt),  /* 66: c3_b */                                  \
  X(SALT, "salt", &&do_salt),  /* 67: c3_s */                                  \
  /* nock 11: memo (keep) */                                                   \
  X(SKIB, "skib", &&do_skib),  /* 68: c3_b */                                  \
  X(SKIS, "skis", &&do_skis),  /* 69: c3_s */                                  \
  /* nock 11: memo (lose) */                                                   \
  X(SLIB, "slib", &&do_slib),  /* 70: c3_b */                                  \
  X(SLIS, "slis", &&do_slis),  /* 71: c3_s */                                  \
  X(SAVE, "save", &&do_save),  /* 72 */                                        \
  /* nock 11: before formula */                                                \
  X(HILB, "hilb", &&do_hilb),  /* 73: atomic,    byte  */                      \
  X(HILS, "hils", &&do_hils),  /* 74: atomic,    short */                      \
  X(HINB, "hinb", &&do_hinb),  /* 75: arbitrary, byte  */                      \
  X(HINS, "hins", &&do_hins),  /* 76: arbitrary, short */                      \
  /* nock 11: after formula */                                                 \
  X(HILK, "hilk", &&do_hilk),  /* 77: atomic,    keep */                       \
  X(HILL, "hill", &&do_hill),  /* 78: atomic,    lose */                       \
  X(HINK, "hink", &&do_hink),  /* 79: arbitrary, keep */                       \
  X(HINL, "hinl", &&do_hinl),  /* 80: arbitrary, lose */                       \
  /* nock 10 */                                                                \
  X(MUTH, "muth", &&do_muth),  /* 81 */                                        \
  X(KUTH, "kuth", &&do_kuth),  /* 82 */                                        \
  X(MUTT, "mutt", &&do_mutt),  /* 83 */                                        \
  X(KUTT, "kutt", &&do_kutt),  /* 84 */                                        \
  X(MUSM, "musm", &&do_musm),  /* 85 */                                        \
  X(KUSM, "kusm", &&do_kusm),  /* 86 */                                        \
  X(MUTB, "mutb", &&do_mutb),  /* 87: c3_b */                                  \
  X(MUTS, "muts", &&do_muts),  /* 88: c3_s */                                  \
  X(MITB, "mitb", &&do_mitb),  /* 89: c3_b */                                  \
  X(MITS, "mits", &&do_mits),  /* 90: c3_s */                                  \
  X(KUTB, "kutb", &&do_kutb),  /* 91: c3_b */                                  \
  X(KUTS, "kuts", &&do_kuts),  /* 92: c3_s */                                  \
  X(KITB, "kitb", &&do_kitb),  /* 93: c3_b */                                  \
  X(KITS, "kits", &&do_kits),  /* 94: c3_s */                                  \
  X(PFRD, "pfrd", &&do_pfrd),  /* 95: project two related fields */             \
  X(PFHD, "pfhd", &&do_pfrd),  /* 96: project and test for a cell */           \
  X(PREF, "pref", &&do_pref),  /* 97: prepend literals to the subject */         \
  X(CELL, "cell", &&do_cell),  /* require a cell at the top of the stack */     \
  X(EDPB, "edpb", &&do_edpb),  /* two edits, byte literal index */              \
  X(EDPS, "edps", &&do_edps),  /* short literal index */                        \
  X(BNDE, "bnde", &&do_bnde),  /* compare a binding with a field of [value bus] */ \
  X(CASE, "case", &&do_case),  /* literal tag dispatch */                       \
  X(APAR, "apar", &&do_apar),  /* pair sample fields for a kick */ \
  X(ASAM, "asam", &&do_asam),  /* edit the sample for a kick */ \
  X(AKSM, "aksm", &&do_aksm),  /* edit the sample for a kick, retaining the subject */ \
  X(SMPB, "smpb", &&do_smpb),  /* sample pair, byte literal index */             \
  X(SMPS, "smps", &&do_smps),  /* short literal index */                        \
  X(LAST,   NULL,      NULL),

// Opcodes. Define X to select the enum name from OPCODES.
#define X(opcode, name, indirect_jump) opcode
enum { OPCODES };
#undef X

/* _n_arg(): return the size (in bytes) of an opcode's argument
 */
static inline c3_y
_n_arg(c3_y cod_y)
{
  switch ( cod_y ) {
    case CASE: case PFRD: case PFHD: return 4;
    case SMPB: case EDPB: case FABK: case FABL: case FIBL: case FIBK:
    case LILB: case LITB: case LIBL: case LIBK:
    case SAMB: case SANB: case SBIP: case SBIN:
    case SLIB: case SKIB: case KICB: case TICB:
    case BUSH: case BAST: case BALT:
    case MUTB: case KUTB: case MITB: case KITB:
    case HILB: case HINB:
      return sizeof(c3_y);

    case SMPS: case EDPS: case FASK: case FASL: case FISL: case FISK:
    case LILS: case LITS: case LISL: case LISK:
    case SAMS: case SANS: case SIPS: case SINS:
    case SLIS: case SKIS: case KICS: case TICS:
    case SUSH: case SAST: case SALT:
    case BNDE: case MUTS: case KUTS: case MITS: case KITS:
    case HILS: case HINS:
      return sizeof(c3_s);

    case SWIP: case SWIN:
      return sizeof(c3_h);

    default:
      u3_assert( cod_y < LAST );
      return 0;
  }
}


// Instructions own their operands until assembly. Positions in this buffer
// survive growth and name forward jumps until their targets are emitted.
// Wirth, Compiler Construction, pp. 63–65 (forward branches).
// https://people.inf.ethz.ch/wirth/CompilerConstruction/CompilerConstruction2.pdf#page=18
typedef struct {
  u3_noun* data;
  size_t   len, capacity;
} _n_ops;

static inline size_t
_n_emit(_n_ops* ops, u3_noun op)
{
  if ( ops->len == ops->capacity ) {
    size_t max = c3_min(u3a_direct_max, UINT32_MAX - 1);
    max = c3_min(max, SIZE_MAX / sizeof(u3_noun) - 1);
    if ( ops->capacity == max ) u3m_bail(c3__meme);
    size_t next = ops->capacity ? c3_min(max, 2ULL * ops->capacity) : 16;
    ops->data = u3a_realloc(ops->data, ops->capacity * sizeof(u3_noun),
                                      next * sizeof(u3_noun));
    ops->capacity = next;
  }
  ops->data[ops->len] = op;
  return ops->len++;
}

static void
_n_free_ops(_n_ops ops)
{
  u3a_lose_many(ops.len, ops.data);
  u3a_free(ops.data);
}

// The assembler converts these instruction counts to byte displacements.
static inline void
_n_resolve(_n_ops* ops, size_t at)
{
  ops->data[at] = u3nc(ops->data[at], ops->len - at - 1);
}

/* _n_melt(): measure the instructions from the end. end_w[i] includes HALT
 * and the final i instructions. A skip across k instructions immediately
 * after instruction i is end_w[i] - end_w[i-k] in both assembler passes.
 */
static c3_w*
_n_melt(_n_ops ops, c3_w* byc_w, c3_w* cal_w,
        c3_w* reg_w, c3_w* lit_w, c3_w* mem_w, c3_w* tab_w)
{
  c3_w* end_w = u3a_malloc((1 + ops.len) * sizeof(*end_w));
  c3_w i_w = 0, a_w;
  c3_y cod_y, siz_y;
  u3_noun op;
  end_w[0] = *byc_w;

  while ( i_w < ops.len ) {
    op = ops.data[ops.len - i_w - 1];
    if ( c3n == u3du(op) ) {
      switch ( op ) {
        default:
          siz_y = 1;
          break;

        case BAST: case BALT:
          a_w = (*reg_w)++;
          if ( a_w <= 0xFF ) {
            siz_y = 2;
          }
          else if ( a_w <= 0xFFFF ) {
            siz_y = 3;
          }
          else {
            fprintf(stderr, "_n_melt(): over 2^16 registration sites.\r\n");
            u3_assert(0);
          }
          break;
      }
    }
    else {
      cod_y = u3h(op);

      switch ( cod_y ) {
        default:
          siz_y = 1 + _n_arg(cod_y);
          break;

        case CASE:
          ++*tab_w;
          siz_y = 5;
          break;

        case SBIP: case SBIN: {
          c3_w tot_l = *byc_w - end_w[i_w - u3t(op)];
          siz_y = tot_l <= 0xFF ? 2 : tot_l <= 0xFFFF ? 3 : 5;
          break;
        }

        case SKIB: case SLIB: {
          a_w = (*mem_w)++;
          if ( a_w <= 0xFF ) {
            siz_y = 2;
          }
          else if ( a_w <= 0xFFFF ) {
            siz_y = 3;
          }
          else {
            fprintf(stderr, "_n_melt(): over 2^16 memos.\r\n");
            u3_assert(0);
          }
          break;
        }

        case SIPS: case SINS: case SWIP: case SWIN:
        case SAST: case SALT: case KICS:
        case FISK: case FISL: case SUSH: case SANS:
        case LISL: case LISK: case SKIS: case SLIS:
        case HILS: case HINS:
          u3_assert(0); //overflows
          break;

        case TICS:
          u3_assert(0 == *cal_w);
          ++*cal_w;
          siz_y = 3;
          break;
        case KICB: case TICB:
          a_w = (*cal_w)++;
          if ( a_w <= 0xFF ) {
            siz_y = 2;
          }
          else if ( a_w <= 0xFFFF ) {
            siz_y = 3;
          }
          else {
            fprintf(stderr, "_n_melt(): over 2^16 call sites.\r\n");
            u3_assert(0);
          }
          break;

        case SMPB: case EDPB: case BUSH: case FIBK: case FIBL:
        case SANB: case LIBL: case LIBK:
        case KITB: case MITB:
        case HILB: case HINB:
          a_w = (*lit_w)++;
          if ( a_w <= 0xFF ) {
            siz_y = 2;
          }
          else if ( a_w <= 0xFFFF ) {
            siz_y = 3;
          }
          else {
            fprintf(stderr, "_n_melt(): over 2^16 literals.\r\n");
            u3_assert(0);
          }
          break;
      }
    }

    *byc_w += siz_y;
    end_w[++i_w] = *byc_w;
  }

  return end_w;
}

/* _n_prog_dat(): return pointer to program's data segment
 */
static void*
_n_prog_dat(u3n_prog* pog_u)
{
  return ((void*) pog_u) + sizeof(u3n_prog);
}

/* _n_prog_new(): allocate and set up pointers for u3n_prog
 */
static u3n_prog*
_n_prog_new(c3_w byc_w, c3_w cal_w,
            c3_w reg_w, c3_w lit_w, c3_w mem_w)
{
  c3_w cab_w = (sizeof(u3j_site) * cal_w),
       reb_w = (sizeof(u3j_rite) * reg_w),
       lib_w = (sizeof(u3_noun) * lit_w),
       meb_w = (sizeof(u3n_memo) * mem_w),
       pad_w = (8 - byc_w % 8) % 8,
       pod_w = lit_w % 2,
       ped_w = mem_w % 2,
       dat_w = byc_w + cab_w + reb_w + lib_w + meb_w + pad_w +
               (pod_w * sizeof(u3_noun)) + (ped_w * sizeof(u3n_memo));

  u3n_prog* pog_u     = u3a_malloc(sizeof(u3n_prog) + dat_w);
  pog_u->byc_u.own_o = c3y;
  pog_u->byc_u.entry_s = 0;
  pog_u->byc_u.len_w = byc_w;
  pog_u->byc_u.ops_y = (c3_y*) _n_prog_dat(pog_u);

  pog_u->lit_u.len_w = lit_w;
  pog_u->lit_u.non   = (u3_noun*) (pog_u->byc_u.ops_y + pog_u->byc_u.len_w + pad_w);

  pog_u->mem_u.len_w = mem_w;
  pog_u->mem_u.sot_u = (u3n_memo*) (pog_u->lit_u.non + pog_u->lit_u.len_w + pod_w);

  pog_u->cal_u.len_w = cal_w;
  pog_u->cal_u.sit_u = (u3j_site*) (pog_u->mem_u.sot_u + pog_u->mem_u.len_w + ped_w);

  pog_u->reg_u.len_w = reg_w;
  pog_u->reg_u.rit_u = (u3j_rite*) (pog_u->cal_u.sit_u + pog_u->cal_u.len_w);

  return pog_u;
}

/* _n_prog_old(): as _n_prog_new(),
 *                but leech off senior program's data segment
 */
static u3n_prog*
_n_prog_old(u3n_prog* sep_u)
{
  c3_w cab_w = sizeof(u3j_site) * sep_u->cal_u.len_w,
       reb_w = sizeof(u3j_rite) * sep_u->reg_u.len_w,
       lib_w = sizeof(u3_noun) * sep_u->lit_u.len_w,
       meb_w = sizeof(u3n_memo) * sep_u->mem_u.len_w,
       pod_w = sep_u->lit_u.len_w % 2,
       ped_w = sep_u->mem_u.len_w % 2,
       dat_w = cab_w + reb_w + lib_w + meb_w +
               (pod_w * sizeof(u3_noun)) + (ped_w * sizeof(u3n_memo));

  u3n_prog* pog_u     = u3a_malloc(sizeof(u3n_prog) + dat_w);
  pog_u->byc_u.own_o = c3n;
  pog_u->byc_u.entry_s = sep_u->byc_u.entry_s;
  pog_u->byc_u.len_w = sep_u->byc_u.len_w;
  pog_u->byc_u.ops_y = sep_u->byc_u.ops_y;

  pog_u->lit_u.len_w = sep_u->lit_u.len_w;
  pog_u->lit_u.non   = (u3_noun*) _n_prog_dat(pog_u);

  pog_u->mem_u.len_w = sep_u->mem_u.len_w;
  pog_u->mem_u.sot_u = (u3n_memo*) (pog_u->lit_u.non + pog_u->lit_u.len_w + pod_w);

  pog_u->cal_u.len_w = sep_u->cal_u.len_w;
  pog_u->cal_u.sit_u = (u3j_site*) (pog_u->mem_u.sot_u + pog_u->mem_u.len_w + ped_w);

  pog_u->reg_u.len_w = sep_u->reg_u.len_w;
  pog_u->reg_u.rit_u = (u3j_rite*) (pog_u->cal_u.sit_u + pog_u->cal_u.len_w);

  memcpy(pog_u->lit_u.non, sep_u->lit_u.non, dat_w);
  return pog_u;
}

/* _n_prog_asm_inx(): write an index to the bytestream with overflow
 */
static void
_n_prog_asm_inx(c3_y* buf_y, c3_w* i_w, c3_s inx_s, c3_y cod)
{
  if ( inx_s <= 0xFF ) {
    buf_y[(*i_w)--] = (c3_y) (inx_s);
    buf_y[*i_w]     = (c3_y) cod;
  }
  else {
    buf_y[(*i_w)--] = (c3_y) (inx_s >> 8);
    buf_y[(*i_w)--] = (c3_y) (inx_s);
    // the short-index versions of these opcodes must immediately
    // follow the byte-index versions because of this convention
    buf_y[(*i_w)]   = cod + 1;
  }
}

#include "nock_index.inc"

/* _n_prog_asm(): assemble emitted instructions into u3n_prog
 */
static void
_n_prog_asm(_n_ops ops, u3n_prog* pog_u, const c3_w* end_w)
{
  c3_y*   buf_y  = pog_u->byc_u.ops_y;
  c3_s    lit_s  = 0,
          cal_s  = 0,
          mem_s  = 0,
          reg_s  = 0;
  c3_w    i_w    = pog_u->byc_u.len_w - 1;
  c3_w    pos_w  = 0, tab_w = 0;

  buf_y[i_w] = HALT;

  while ( i_w-- > 0 ) {
    u3_noun op = ops.data[ops.len - pos_w - 1];
    if ( c3y == u3ud(op) ) {
      switch ( op ) {
        default:
          buf_y[i_w] = (c3_y) op;
          break;

        // Assembly runs backwards. Only sample edits immediately followed
        // by a kick need the worker check. The instruction widths agree.
        case MUSM: case KUSM: {
          c3_y kick = buf_y[i_w + 1];
          buf_y[i_w] = (kick >= KICB && kick <= TICS)
                     ? ((op == MUSM) ? ASAM : AKSM) : op;
          break;
        }
        case AULT:
          buf_y[i_w] = (buf_y[i_w + 1] == ASAM) ? APAR : AULT;
          break;

        /* registration site index args */
        case BAST: case BALT: {
          _n_prog_asm_inx(buf_y, &i_w, reg_s, op);
          u3j_rite* rit_u = &(pog_u->reg_u.rit_u[reg_s++]);
          rit_u->own_o = c3n;
          rit_u->clu   = u3_none;
          rit_u->fin_p = 0;
          break;
        }
      }
    }
    else {
      u3_noun cod = u3h(op);
      switch ( cod ) {
        default:
          u3_assert(0);
          return;

        /* memo index args */
        case SKIB: case SLIB: {
          u3n_memo* mem_u;
          c3_h sip_l = end_w[pos_w] - end_w[pos_w - u3h(u3t(u3t(op)))];
          _n_prog_asm_inx(buf_y, &i_w, mem_s, cod);
          mem_u        = &(pog_u->mem_u.sot_u[mem_s++]);
          mem_u->sip_l = sip_l;
          // [op_y, cid, mem_w, nef]
          mem_u->key   = u3k(u3t(u3t(u3t(op))));
          mem_u->cid   = u3h(u3t(op));
          break;
        }

        /* skips */
        case SBIP: case SBIN: {
          c3_h sip_l = end_w[pos_w] - end_w[pos_w - u3t(op)];
          if ( sip_l <= 0xFF ) {
            buf_y[i_w--] = (c3_y) sip_l;
            buf_y[i_w]   = (c3_y) cod;
          }
          else if ( sip_l <= 0xFFFF ) {
            buf_y[i_w--] = (c3_y) (sip_l >> 8);
            buf_y[i_w--] = (c3_y) sip_l;
            buf_y[i_w]   = (c3_y) cod + 1;
          }
          else {
            buf_y[i_w--] = (c3_y) (sip_l >> 24);
            buf_y[i_w--] = (c3_y) (sip_l >> 16);
            buf_y[i_w--] = (c3_y) (sip_l >> 8);
            buf_y[i_w--] = (c3_y) sip_l;
            buf_y[i_w]   = (c3_y) cod + 2;
          }
          break;
        }

        /* 8-bit direct args */
        case FABK: case FABL:
        case LITB: case LILB:
        case MUTB: case KUTB:
        case SAMB:
          buf_y[i_w--] = (c3_y) u3t(op);
          buf_y[i_w]   = (c3_y) cod;
          break;

        /* 16-bit direct args */
        case FASK: case FASL:
        case LILS: case LITS:
        case BNDE: case MUTS: case KUTS:
        case SAMS: case SIPS: case SINS: {
          c3_s off_s   = u3t(op);
          buf_y[i_w--] = (c3_y) (off_s >> 8);
          buf_y[i_w--] = (c3_y) off_s;
          buf_y[i_w]   = (c3_y) cod;
          break;
        }

        // Tables grow down from the end of the literal pool. Ordinary
        // instructions retain all 65536 of their addressable literal slots.
        case CASE: {
          u3_noun table = _n_case_table(pog_u->byc_u.len_w, end_w, pos_w, u3t(op));
          pog_u->lit_u.non[pog_u->lit_u.len_w - 1 - tab_w] = table;
          buf_y[i_w--] = (c3_y)(tab_w >> 24);
          buf_y[i_w--] = (c3_y)(tab_w >> 16);
          buf_y[i_w--] = (c3_y)(tab_w >> 8);
          buf_y[i_w--] = (c3_y)tab_w++;
          buf_y[i_w] = CASE;
          break;
        }

        /* 31-bit direct args */
        case PFRD:
        case SWIP: case SWIN: {
          c3_w off_l   = u3t(op);
          buf_y[i_w--] = (c3_y) (off_l >> 24);
          buf_y[i_w--] = (c3_y) (off_l >> 16);
          buf_y[i_w--] = (c3_y) (off_l >> 8);
          buf_y[i_w--] = (c3_y) off_l;
          buf_y[i_w]   = (c3_y) cod;
          // DEEP proves that the selected noun owns a head. The yes arm can
          // read it immediately. Keep the original test as a branch target.
          if ( cod == PFRD && ((off_l >> 16) & 7) == 1 &&
               ((off_l >> 19) & 7) == 2 && buf_y[i_w + 5] == DEEP &&
               buf_y[i_w + 6] == SBIN ) {
            buf_y[i_w] = PFHD;
          }
          break;
        }

        /* literal index args */
        case SMPB: case EDPB:
        case FIBK: case FIBL:
        case LIBK: case LIBL:
        case BUSH: case SANB:
        case KITB: case MITB:
        case HILB: case HINB:
          _n_prog_asm_inx(buf_y, &i_w, lit_s, cod);
          pog_u->lit_u.non[lit_s++] = u3k(u3t(op));
          break;

        /* call site index args */
        case TICS:
        case TICB: case KICB: {
          if ( cod == TICS ) {
            u3_assert(!cal_s);
            buf_y[i_w--] = 0;
            buf_y[i_w--] = 0;
            buf_y[i_w] = TICS;
          }
          else {
            _n_prog_asm_inx(buf_y, &i_w, cal_s, cod);
          }
          u3j_site* sit_u = &(pog_u->cal_u.sit_u[cal_s++]);
          sit_u->axe   = u3k(u3t(op));
          sit_u->pog_p = 0;
          sit_u->bat   = u3_none;
          sit_u->bas   = u3_none;
          sit_u->loc   = u3_none;
          sit_u->lab   = u3_none;
          sit_u->jet_o = c3n;
          sit_u->fon_o = c3n;
          sit_u->cop_u = NULL;
          sit_u->ham_u = NULL;
          sit_u->fin_p = 0;
          break;
        }
      }
    }
    ++pos_w;
  }
  _n_free_ops(ops);
  // this assert will fail if we overflow a c3_w worth of instructions
  u3_assert(pos_w == ops.len);
  u3_assert(end_w[pos_w] == pog_u->byc_u.len_w);
}

#include "nock_jumps.inc"

#include "nock_projection.inc"

#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG)
#define NOCK_FOLD
#endif

#if defined(NOCK_FOLD) && !defined(VERBOSE_BYTECODE)
#include "nock_reject.inc"
#endif

// Derive the entry guard from the program after assembly or checkpoint restore.
static void
_n_prog_entry(u3n_prog* pog_u, u3_noun fol)
{
  STATIC_ASSERT(offsetof(u3n_prog, byc_u.len_w) == 4, "bytecode header layout");
  pog_u->byc_u.entry_s = 0;
#ifdef NOCK_FOLD
  if ( pog_u->byc_u.len_w >= 2 && pog_u->byc_u.ops_y[0] == SBIP &&
       pog_u->byc_u.ops_y[1] == 0 ) pog_u->byc_u.entry_s = 1;
#ifndef VERBOSE_BYTECODE
  else if ( pog_u->cal_u.len_w == 8 )
    pog_u->byc_u.entry_s = u3n_flat_entry(fol, pog_u);
  else if ( pog_u->cal_u.len_w == 6 ) {
    const u3j_site* sites = pog_u->cal_u.sit_u;
    pog_u->byc_u.entry_s = u3n_is_block_map(fol, sites) ? 2 : u3n_span_library(fol, sites);
  }
  else if ( pog_u->cal_u.len_w == 3 ) {
    const u3j_site* sites = pog_u->cal_u.sit_u;
    pog_u->byc_u.entry_s = u3n_is_repeat(fol, sites) ? 3 : u3n_choice_axis(fol, sites);
  }
  else if ( pog_u->cal_u.len_w == 5 ) pog_u->byc_u.entry_s = u3n_window_limit(fol);
#endif
#endif
}

/* _n_prog_from_ops(): new program from _n_comp() product
 */
static u3n_prog*
_n_prog_from_ops(_n_ops ops, u3_noun fol)
{
  c3_w* end_w;
  u3n_prog* pog_u;
  c3_w byc_w = 1, // HALT
       cal_w = 0,
       reg_w = 0,
       lit_w = 0,
       mem_w = 0,
       tab_w = 0;

  ops = _n_thread(ops);
  ops = _n_proj_compile(ops);
#ifdef NOCK_FOLD
  // A jump across zero bytes marks entry while remaining executable by a
  // reader of the ordinary bytecode. All jump offsets are assembled below.
  if ( u3n_is_fold(fol) ) {
    size_t len = _n_emit(&ops, 0);
    memmove(ops.data + 1, ops.data, len * sizeof(*ops.data));
    ops.data[0] = u3nc(SBIP, 0);
  }
#endif
  end_w = _n_melt(ops, &byc_w, &cal_w, &reg_w, &lit_w, &mem_w, &tab_w);
  u3_weak plan = u3_none;
#if defined(NOCK_FOLD) && !defined(VERBOSE_BYTECODE)
  if ( cal_w > 8 && lit_w < UINT16_MAX - 1 ) plan = _n_reject_plan(fol);
#endif
  c3_w extra = (plan != u3_none);
  pog_u = _n_prog_new(byc_w, cal_w, reg_w, lit_w + tab_w + extra, mem_w);
  _n_prog_asm(ops, pog_u, end_w);
  if ( extra ) {
    // Ordinary literals grow up and case tables grow down.
    pog_u->lit_u.non[lit_w] = plan;
    pog_u->byc_u.entry_s = lit_w + 2;
  }
  else _n_prog_entry(pog_u, fol);
  u3a_free(end_w);
  return pog_u;
}

#if 0
/* _n_print_stack(): print out the cap stack up to a designated "empty"
 *                   used only for debugging
 */
static void _n_print_stack(u3p(u3_noun) empty) {
  c3_w cur_p = u3R->cap_p;
  fprintf(stderr, "[");
  int first = 1;
  while ( cur_p != empty ) {
    if ( first ) {
      first = 0;
    }
    else {
      fprintf(stderr, " ");
    }
    if ( c3y == u3a_is_north(u3R) ) {
      fprintf(stderr, "%u", *(u3to(u3_noun, cur_p)));
      cur_p++;
    }
    else {
      fprintf(stderr, "%u", *(u3to(u3_noun, cur_p-1)));
      cur_p--;
    }
  }
  fprintf(stderr, "]\r\n");
}
#endif

// Define X to select the opcode string representation from OPCODES.
# define X(opcode, name, indirect_jump) name
static c3_c* opcode_names[] = { OPCODES };
# undef X

static void _n_comp(_n_ops*, u3_noun, c3_o, c3_o);

static c3_t _n_formulaic(u3_noun fol);

// Bound the work of re-evaluating a transient memo. Comparing with a direct
// literal is constant time even when the other operand is a large noun.
//
static c3_t
_n_memo_small(u3_noun fol, c3_w* fuel)
{
  u3_noun op, arg, a, b, c, lit;
  if ( !*fuel || c3n == u3r_cell(fol, &op, &arg) ) return 0;
  --*fuel;

  if ( c3y == u3du(op) ) {
    return _n_memo_small(op, fuel) && _n_memo_small(arg, fuel);
  }
  switch ( op ) {
    case 0: return arg && arg <= 65535;
    case 1: return 1;
    case 3: return _n_memo_small(arg, fuel);
    case 5:
      return c3y == u3r_cell(arg, &a, &b) &&
             ((c3y == u3r_p(a, 1, &lit) && _(u3a_is_cat(lit))) ||
              (c3y == u3r_p(b, 1, &lit) && _(u3a_is_cat(lit)))) &&
             _n_memo_small(a, fuel) && _n_memo_small(b, fuel);
    case 6:
      return c3y == u3r_trel(arg, &a, &b, &c) &&
             _n_memo_small(a, fuel) && _n_memo_small(b, fuel) &&
             _n_memo_small(c, fuel);
    default: return 0;
  }
}

// Move a transient lookup past a cheap decision with a cheap arm. The other
// arm looks up the original formula on the original subject. The hint's clue
// has already run. Persistent and Ford memos always emit their lookup/save.
// https://www.cs.cmu.edu/~blelloch/papers/ABH03.pdf
//
static void
_n_comp_memo(_n_ops* ops, u3_noun key, u3z_cid cid, c3_o los_o, c3_o tel_o)
{
  struct { u3_noun test, arm; c3_t first; size_t miss, done; } path[3];
  u3_noun fol = key;
  c3_w depth = 0;
  c3_t direct = 0;

  while ( u3z_memo_toss == cid ) {
    u3_noun test, yes, no, lit;
    c3_w fuel = 22, gate = 8;
    if ( _n_memo_small(fol, &fuel) ) { direct = 1; break; }
    if ( c3n == u3r_pqr(fol, 6, &test, &yes, &no) ||
         !_n_memo_small(test, &gate) ||
         (c3y == u3r_safe(test, &lit) && u3_none != lit) ) break;

    fuel = 22;
    c3_t first = _n_memo_small(yes, &fuel);
    if ( !first ) {
      fuel = 22;
      if ( !_n_memo_small(no, &fuel) ) break;
    }
    // Leave long chains intact for the compiler's tag dispatch.
    if ( depth == c3_array_len(path) ) { fol = key; depth = 0; break; }
    path[depth].test = test;
    path[depth].arm = first ? yes : no;
    path[depth++].first = first;
    fol = first ? no : yes;
  }
  if ( depth && !_n_formulaic(fol) ) { fol = key; depth = 0; direct = 0; }
  for ( c3_w i = 0; i < depth; i++ ) {
    _n_comp(ops, path[i].test, c3n, c3n);
    path[i].miss = _n_emit(ops, SBIN);
    if ( path[i].first ) {
      _n_comp(ops, path[i].arm, los_o, tel_o);
      path[i].done = _n_emit(ops, SBIP);
      _n_resolve(ops, path[i].miss);
    }
  }
  if ( direct ) {
    _n_comp(ops, fol, los_o, tel_o);
  }
  else {
    size_t memo = _n_emit(ops, los_o == c3y ? SLIB : SKIB);
    _n_comp(ops, fol, c3y, c3n);
    _n_emit(ops, SAVE);
    ops->data[memo] = u3nq(ops->data[memo], cid, ops->len - memo - 1, u3k(key));
  }
  while ( depth-- ) {
    if ( !path[depth].first ) {
      path[depth].done = _n_emit(ops, SBIP);
      _n_resolve(ops, path[depth].miss);
      _n_comp(ops, path[depth].arm, los_o, tel_o);
    }
    _n_resolve(ops, path[depth].done);
  }
}

/* _n_bint(): hint-processing helper for _n_comp.
 *            hif: hint-formula (first part of 11). RETAIN.
 *            nef: next-formula (second part of 11). RETAIN.
 */
static void
_n_bint(_n_ops* ops, u3_noun hif, u3_noun nef, c3_o los_o, c3_o tel_o)
{
  if ( c3n == u3du(hif) ) {
    //  compile whitelisted atomic hints to dispatch protocol;
    //  compute and drop all others;
    //
    switch ( hif ) {
      default: {
        _n_comp(ops, nef, los_o, tel_o);
        break;
      }
      case c3__cash:
      case c3__xray:
      case c3__meme:
      case c3__nara:
      case c3__hela:
      case c3__loop:
      case c3__drop:
      case c3__bout: {
        _n_emit(ops, u3nc(HILB, u3nc(u3k(hif), u3k(nef))));
        size_t skip = _n_emit(ops, SBIN);
        _n_comp(ops, nef, los_o, c3n);
        _n_emit(ops, los_o == c3y ? HILL : HILK);
        _n_emit(ops, u3nc(SBIP, 1));
        _n_resolve(ops, skip);
        _n_emit(ops, los_o == c3y ? TOSS : SWAP);
      } break;
    }
  }
  else {
    u3_noun zep, hod;
    u3x_cell(hif, &zep, &hod);

    switch ( zep ) {
      default: {
        //  compile whitelisted dynamic hints to dispatch protocol;
        //  compute and drop all others;
        //
        switch ( zep ) {
          default: {
            _n_comp(ops, hod, c3n, c3n);
            _n_emit(ops, TOSS);
            _n_comp(ops, nef, los_o, tel_o);
          } break;
          case c3__xray:
          case c3__meme:
          case c3__nara:
          case c3__hela:
          case c3__spin:
          case c3__loop:
          case c3__jinx:
          case c3__bout: {
            _n_comp(ops, hod, c3n, c3n);
            _n_emit(ops, u3nc(HINB, u3nc(u3k(zep), u3k(nef))));
            size_t skip = _n_emit(ops, SBIN);
            _n_comp(ops, nef, los_o, c3n);
            _n_emit(ops, los_o == c3y ? HINL : HINK);
            _n_emit(ops, u3nc(SBIP, 1));
            _n_resolve(ops, skip);
            _n_emit(ops, los_o == c3y ? TOSS : SWAP);
          } break;
        }
      } break;

      case c3__hunk:
      case c3__lose:
      case c3__mean:
      case c3__spot:
        if ( c3y == u3r_p(hod, 1, NULL) ) {
          _n_emit(ops, u3nc(BUSH, u3k(hif)));
        }
        else {
          _n_comp(ops, hod, c3n, c3n);
          _n_emit(ops, u3nc(BUSH, zep));
        }
        _n_comp(ops, nef, los_o, c3n);
        _n_emit(ops, DROP);
        break;

      case c3__live:
        _n_comp(ops, hod, c3n, c3n);
        _n_emit(ops, HECK);
        _n_comp(ops, nef, los_o, tel_o);
        break;

      case c3__slog:
        _n_comp(ops, hod, c3n, c3n);
        _n_emit(ops, SLOG);
        _n_comp(ops, nef, los_o, tel_o);
        break;

      // germ and sole are unused...

      case c3__fast:
        _n_comp(ops, hod, c3n, c3n);
        _n_emit(ops, SWAP);
        _n_comp(ops, nef, los_o, c3n);
        // overflows to SALT / SAST
        _n_emit(ops, (c3y == los_o) ? BALT : BAST);
        break;

      case c3__memo: {
        _n_comp(ops, hod, c3n, c3n);
        _n_emit(ops, TOSS);

        u3z_cid cid = u3z_memo_toss;
        {
          u3_weak con = u3r_skip(hod);
          if ( (u3_none != con) && (c3y == u3du(con)) ) {
            if (  (c3y == u3du(u3t(con)))
               && (c3__clay == u3h(con))
               && (c3__ford == u3h(u3t(con))) )
            {
              cid = u3z_memo_ford;
            }
            else {
              cid = u3z_memo_keep;
            }
          }
        }
        _n_comp_memo(ops, nef, cid, los_o, tel_o);
        break;
      }
    }
  }
}

static c3_t
_n_formulaic(u3_noun fol)
{
  u3_noun op, ar, a, b, c;
  if ( c3n == u3r_cell(fol, &op, &ar) ) {
    return 0;
  }
  if ( c3y == u3du(op) ) {
    return _n_formulaic(op) && _n_formulaic(ar);
  }
  else switch ( op ) {
    case 0:
      return ( c3y == u3ud(ar) );
    case 1:
      return 1;
    case 3:
    case 4:
      return _n_formulaic(ar);
    case 2:
    case 5:
    case 7:
    case 8:
    case 12:
      return (c3y == u3r_cell(ar, &a, &b))
        && _n_formulaic(a) && _n_formulaic(b);
    case 6: {
      u3_noun lit;

      if ( c3n == u3r_trel(ar, &a, &b, &c) || !_n_formulaic(a) ) {
        return 0;
      }

      if ( c3n == u3r_safe(a, &lit) || u3_none == lit ) {
        return _n_formulaic(b) || _n_formulaic(c);
      }

      switch (lit) {
        case 0:  return _n_formulaic(b);
        case 1:  return _n_formulaic(c);
        default: return 0;
      }
    }
    case 9:
      return (c3y == u3r_cell(ar, &a, &b))
        && (c3y == u3ud(a))
        && _n_formulaic(b);
    case 10:
      if ( c3n == u3r_cell(ar, &a, &b) ) {
        return 0;
      }
      if ( c3n == u3du(a) ) {
        return 0;
      }
      if ( c3n == u3ud(u3h(a)) ) {
        return 0;
      }
      return _n_formulaic(u3t(a)) && _n_formulaic(b);
    case 11:
      if ( c3n == u3r_cell(ar, &a, &b) ) {
        return 0;
      }
      if ( !_n_formulaic(b) ) {
        return 0;
      }
      if ( c3y == u3ud(a) ) {
        return 1;
      }
      else {
        return ( c3y == u3ud(u3h(a)) ) && _n_formulaic(u3t(a));
      }
    default:
      return 0;
  }
}

#include "nock_cases.inc"

// Compile the two operands in order. When the enclosing operation consumes
// its subject, an identity left operand already owns the left stack slot.
// The right operand leaves that owner below its product, even across calls.
static void
_n_comp_operands(_n_ops* ops, u3_noun left, u3_noun right, c3_o lose)
{
  u3_noun axis;
  if ( lose == c3y && c3y == u3r_p(left, 0, &axis) && axis == 1 ) {
    lose = c3n;
  }
  else {
    _n_comp(ops, left, c3n, c3n);
    _n_emit(ops, SWAP);
  }
  _n_comp(ops, right, lose, c3n);
}

#include "nock_bind.inc"

static void
_n_comp_slot(_n_ops* ops, u3_noun arg, c3_o los_o)
{
  if ( c3n == u3ud(arg) ) {
    u3m_bail(c3__exit);
    return;
  }
  switch ( arg ) {
    case 0:
      _n_emit(ops, BAIL);
      break;
    case 1:
      if ( c3y == los_o ) return;
      _n_emit(ops, COPY);
      break;
    case 2:
      _n_emit(ops, (c3y == los_o) ? HELD : HEAD);
      break;
    case 3:
      _n_emit(ops, (c3y == los_o) ? TALL : TAIL);
      break;
    default: {
      c3_y op_y = (c3y == los_o)
                ? (arg <= 0xFF ? FABL : arg <= 0xFFFF ? FASL : FIBL)  // overflows to FISL
                : (arg <= 0xFF ? FABK : arg <= 0xFFFF ? FASK : FIBK); // overflows to FISK
      _n_emit(ops, u3nc(op_y, u3k(arg)));
      break;
    }
  }
}

enum {
  _n_edit_keep = 1u << 16,
  _n_edit_first_quote = 1u << 17,
  _n_edit_last_quote = 1u << 18
};

static c3_t
_n_edit_operand(u3_noun form, u3_noun* arg, c3_w* flags, c3_w quote)
{
  u3_noun op;
  if ( c3n == u3r_cell(form, &op, arg) ) return 0;
  if ( 1 == op ) {
    *flags |= quote;
    return 1;
  }
  return 0 == op && *arg && *arg <= 65535;
}

// Both replacements read the original subject. Slots and quotes let the VM
// resolve those reads and release the subject before modifying the target.
// Reinking et al. discuss how last use enables reuse under reference counting.
// https://doi.org/10.1145/3453483.3454032
static u3_weak
_n_edit_pair(u3_noun inner, u3_noun outer_axis, u3_noun rhs, c3_o lose)
{
  u3_noun spec, edit, target, axis, first_rhs, base, first, last;
  if ( !outer_axis || outer_axis > 65535 || c3n == u3r_p(inner, 10, &spec) ||
       c3n == u3r_cell(spec, &edit, &target) ||
       c3n == u3r_cell(edit, &axis, &first_rhs) || !axis || axis > 65535 ||
       c3n == u3r_p(target, 0, &base) || !base || base > 65535 ) {
    return u3_none;
  }
  c3_w flags = base | (lose == c3n ? _n_edit_keep : 0);
  if ( !_n_edit_operand(first_rhs, &first, &flags, _n_edit_first_quote) ||
       !_n_edit_operand(rhs, &last, &flags, _n_edit_last_quote) ) {
    return u3_none;
  }
  return u3nq(flags, u3nc(axis, outer_axis), u3k(first), u3k(last));
}

// A split subject enters each arm as two owned stack values, [value bus].
static void
_n_comp_arms(_n_ops* ops, u3_noun yes, u3_noun no,
             c3_o los_o, c3_o tel_o, c3_t split)
{
  c3_t yes_t = _n_formulaic(yes), no_t = _n_formulaic(no);
  if ( !yes_t && !no_t ) u3m_bail(c3__exit);

  size_t miss = _n_emit(ops, SBIN);
  if ( split ) _n_emit(ops, SNOL);
  if ( yes_t ) _n_comp(ops, yes, los_o, tel_o);
  else _n_emit(ops, BAIL);
  size_t done = _n_emit(ops, SBIP);
  _n_resolve(ops, miss);
  if ( split ) _n_emit(ops, SNOL);
  if ( no_t ) _n_comp(ops, no, los_o, tel_o);
  else _n_emit(ops, BAIL);
  _n_resolve(ops, done);
}

/* _n_comp(): emit instructions in execution order. RETAIN fol.
 *            los_o consumes the subject. tel_o marks tail position.
 */
static void
_n_comp(_n_ops* ops, u3_noun fol, c3_o los_o, c3_o tel_o)
{
  c3_y op_y;
  u3_noun cod, arg, hed, tel;
  u3x_cell(fol, &cod, &arg);
  if ( c3y == u3du(cod) ) {
    u3_noun left, right;
    if ( c3y == u3r_p(cod, 0, &left) && _(u3a_is_cat(left)) &&
         left >= 2 && !(left & 1) && c3y == u3r_p(arg, 0, &right) &&
         right == left + 1 ) {
      // Both slots descend from the same cell. An atom at their parent bails.
      _n_comp_slot(ops, left >> 1, los_o);
      _n_emit(ops, CELL);
      return;
    }
    _n_comp_operands(ops, cod, arg, los_o);
    _n_emit(ops, (c3y == los_o ) ? AULT : AUTO);
  }
  else switch ( cod ) {
    case 0:
      _n_comp_slot(ops, arg, los_o);
      break;

    case 1:
      switch ( arg ) {
        case 0:
          _n_emit(ops, (c3y == los_o) ? LIL0 : LIT0);
          break;
        case 1:
          _n_emit(ops, (c3y == los_o) ? LIL1 : LIT1);
          break;
        default:
          op_y = (c3y == los_o)
               ? (arg <= 0xFF ? LILB : arg <= 0xFFFF ? LILS : LIBL)  // overflows to LISL
               : (arg <= 0xFF ? LITB : arg <= 0xFFFF ? LITS : LIBK); // overflows to LISK
          _n_emit(ops, u3nc(op_y, u3k(arg)));
          break;
      }
      break;

    case 2:
      u3x_cell(arg, &hed, &tel);
      _n_comp_operands(ops, hed, tel, los_o);
      /* things in tail position replace (so, lose) top of stack,
       * so NOCT "loses" and there is no non-losing version */
      op_y   = (c3y == tel_o)  ? NOCT
             : ((c3y == los_o) ? NOLK : NOCK);
      _n_emit(ops, op_y);
      break;

    case 3:
      _n_comp(ops, arg, los_o, c3n);
      _n_emit(ops, DEEP);
      break;

    case 4:
      _n_comp(ops, arg, los_o, c3n);
      _n_emit(ops, BUMP);
      break;

    case 5: {
      u3x_cell(arg, &hed, &tel);

      if ( c3n == u3du(hed) ) {
        u3m_bail(c3__exit);
        return;
      }
      else {
        c3_t hec_t, tec_t;
        hec_t = (1 == u3h(hed));
        if ( c3n == u3du(tel) ) {
          u3m_bail(c3__exit);
          break;
        }
        else {
          tec_t = (1 == u3h(tel));
        }
        if ( hec_t && tec_t ) {
          if ( c3y == u3r_sing(u3t(hed), u3t(tel)) ) {
            _n_emit(ops, (c3y == los_o) ? LIL0 : LIT0);
          }
          else {
            _n_emit(ops, (c3y == los_o) ? LIL1 : LIT1);
          }
        }
        else if ( !hec_t && !tec_t ) {
          _n_comp_operands(ops, hed, tel, los_o);
          _n_emit(ops, (c3y == los_o) ? SALM : SAME);
        }
        else {
          _n_comp(ops, (hec_t ? tel : hed), los_o, c3n);
          u3_noun lit = u3t(hec_t ? hed : tel);
          switch ( lit ) {
            case 0:
              _n_emit(ops, SAM0);
              break;
            case 1:
              _n_emit(ops, SAM1);
              break;
            default:
              // overflows to SANS
              op_y = lit <= 0xFF ? SAMB : lit <= 0xFFFF ? SAMS : SANB;
              _n_emit(ops, u3nc(op_y, u3k(lit)));
          }
        }
      }
      break;
    }

    case 6: {
      if ( _n_comp_cases(ops, fol, los_o, tel_o) ) break;
      u3_noun mid, lit;
      u3x_trel(arg, &hed, &mid, &tel);
      if ( c3y == u3r_safe(hed, &lit) && u3_none != lit ) {
        switch ( lit ) {
          case 0:
            _n_comp(ops, mid, los_o, tel_o);
            break;

          case 1:
            _n_comp(ops, tel, los_o, tel_o);
            break;

          default:
            _n_emit(ops, BAIL);
            break;
        }
      }
      else {
        _n_comp(ops, hed, c3n, c3n);
        _n_comp_arms(ops, mid, tel, los_o, tel_o, 0);
      }
      break;
    }

    case 7:
      u3x_cell(arg, &hed, &tel);
      _n_comp(ops, hed, los_o, c3n);
      _n_comp(ops, tel, c3y, tel_o);
      break;

    case 8:
      u3x_cell(arg, &hed, &tel);
      if ( c3y == los_o ) {
        u3_noun test, yes, no, left, right, head, axis;
        if ( c3y == u3r_pqr(tel, 6, &test, &yes, &no) &&
             c3y == u3r_pq(test, 5, &left, &right) &&
             c3y == u3r_p(left, 0, &head) && head == 2 &&
             c3y == u3r_p(right, 0, &axis) && axis >= 2 && axis <= 65535 ) {
          // Delay making [value bus] until the selected arm needs the cell.
          // Partial escape analysis: https://doi.org/10.1145/2544137.2544157
          _n_comp(ops, hed, c3n, c3n);
          _n_emit(ops, u3nc(BNDE, axis));
          _n_comp_arms(ops, yes, no, c3y, tel_o, 1);
          break;
        }
      }
      {
        c3_t first = 1;
        c3_w budget = 32;
        u3_weak body = _n_bind_body(tel, hed, &first, &budget);
        if ( body != u3_none ) {
          _n_comp(ops, body, los_o, tel_o);
          u3z(body);
          break;
        }
      }
      _n_comp(ops, hed, c3n, c3n);
      _n_emit(ops, (c3y == los_o) ? SNOL : SNOC);
      _n_comp(ops, tel, c3y, tel_o);
      break;

    case 9:
      u3x_cell(arg, &hed, &tel);
      if ( (1 == hed) || (3 == u3qc_cap(u3x_atom(hed))) ) {
        u3_noun mac = u3nq(7, u3k(tel), 2, u3nt(u3nc(0, 1), 0, u3k(hed)));
        _n_comp(ops, mac, los_o, tel_o);
        u3z(mac);
      }
      else {
        _n_comp(ops, tel, (c3y == tel_o ? c3y : los_o), c3n);
        op_y = (c3y == tel_o) ? TICB : KICB; // overflows to TICS/KICS
        _n_emit(ops, u3nc(op_y, u3k(hed)));
      }
      break;

    case 10: {
      u3_noun axe, nef;
      u3x_cell(arg, &hed, &tel);
      u3x_cell(hed, &axe, &nef);
      u3_weak plan = _n_edit_pair(tel, axe, nef, los_o);
      if ( u3_none != plan ) {
        _n_emit(ops, u3nc(EDPB, plan));
        return;
      }
      // Keep both operands for the worker. Sibling slots already select the pair.
      u3_noun l, r, a, b;
      c3_w flags = los_o == c3n ? _n_edit_keep : 0;
      if ( axe == u3x_sam && c3y == u3du(tel) && u3h(tel) == 9 &&
           c3y == u3r_cell(nef, &l, &r) &&
           _n_edit_operand(l, &a, &flags, _n_edit_first_quote) &&
           _n_edit_operand(r, &b, &flags, _n_edit_last_quote) &&
           (flags & (_n_edit_first_quote | _n_edit_last_quote) ||
            (a & 1) || b != a + 1) ) {
        _n_comp(ops, tel, c3n, c3n);
        _n_emit(ops, SWAP);
        _n_emit(ops, u3nc(SMPB, u3nt(flags, u3k(a), u3k(b))));
      }
      else _n_comp_operands(ops, tel, nef, los_o);

      switch ( axe ) {
        case 2:
          _n_emit(ops, (c3y == los_o) ? MUTH : KUTH);
          break;

        case 3:
          _n_emit(ops, (c3y == los_o) ? MUTT : KUTT);
          break;

        case u3x_sam:
          _n_emit(ops, (c3y == los_o) ? MUSM : KUSM);
          break;

        default:
          op_y = (c3y == los_o)
               ? (axe <= 0xFF) ? MUTB : (axe <= 0xFFFF) ? MUTS : MITB  // overflows to MITS
               : (axe <= 0xFF) ? KUTB : (axe <= 0xFFFF) ? KUTS : KITB; // overflows to KITS
          _n_emit(ops, u3nc(op_y, u3k(axe)));
          break;
      }
      break;
    }

    case 11:
      u3x_cell(arg, &hed, &tel);
      _n_bint(ops, hed, tel, los_o, tel_o);
      break;

    case 12:
      u3x_cell(arg, &hed, &tel);
      _n_comp_operands(ops, hed, tel, los_o);
      _n_emit(ops, (c3y == los_o) ? WILS : WISH);
      break;

    default:
      u3m_bail(c3__exit);
      return;
  }
}

/* _n_push(): push a noun onto the stack. RETAIN
 *            mov: -1 north, 1 south
 *            off: 0 north, -1 south
 */
static inline void
_n_push(c3_ys mov, c3_ys off, u3_noun a)
{
  u3R->cap_p += mov;

  //  XX switch to u3a_push()
  //
#ifndef U3_GUARD_PAGE
  if ( 0 == off ) {
    if( !(u3R->cap_p > u3R->hat_p) ) {
      u3m_bail(c3__meme);
    }
  }
  else {
    if( !(u3R->cap_p < u3R->hat_p) ) {
      u3m_bail(c3__meme);
    }
  }
#endif

  u3_noun* p = u3to(u3_noun, u3R->cap_p + off);
  *p = a;
}

/* _n_peek(): pointer to noun at top of stack
 *            off: 0 north, -1 south
 */
static inline u3_noun*
_n_peek(c3_ys off)
{
  return u3to(u3_noun, u3R->cap_p + off);
}

/* _n_peet(): address of the next-to-top of stack
 *            mov: -1 north, 1 south
 *            off: 0 north, -1 south
 */
static inline u3_noun*
_n_peet(c3_ys mov, c3_ys off)
{
  return u3to(u3_noun, (u3R->cap_p - mov) + off);
}

/* _n_pop(): pop a noun from the cap stack
 *           mov: -1 north, 1 south
 */
static inline void
_n_pop(c3_ys mov)
{
  u3R->cap_p -= mov;
}

/* _n_pep(): pop and return noun from the cap stack
 *           mov: -1 north, 1 south
 *           off: 0 north, -1 south
 */
static inline u3_noun
_n_pep(c3_ys mov, c3_ys off)
{
  u3_noun r = *(_n_peek(off));
  _n_pop(mov);
  return r;
}

/* _n_toss(): pep and lose
 */
static inline void
_n_toss(c3_ys mov, c3_ys off)
{
  u3z(_n_pep(mov, off));
}

/* _n_resh(): read a c3_s from the bytecode stream
 */
static inline c3_s
_n_resh(c3_y* buf, c3_w* ip_w)
{
  c3_y les = buf[(*ip_w)++];
  c3_y mos = buf[(*ip_w)++];
  return les | (mos << 8);
}

/* _n_rewo(): read a c3_w from the bytecode stream.
 */
static inline c3_w
_n_rewo(c3_y* buf, c3_w* ip_w)
{
  c3_y one = buf[(*ip_w)++],
       two = buf[(*ip_w)++],
       tre = buf[(*ip_w)++],
       qua = buf[(*ip_w)++];
  return one | (two << 8) | (tre << 16) | (qua << 24);
}

/* _n_swap(): swap two items on the top of the stack, return pointer to top
 */
static inline u3_noun*
_n_swap(c3_ys mov, c3_ys off)
{
  u3_noun* top = _n_peek(off);
  u3_noun*  up = _n_peet(mov, off);
  u3_noun  tmp = *up;
  *up  = *top;
  *top = tmp;
  return top;
}

#ifdef VERBOSE_BYTECODE
/* _n_print_byc(): print bytecode. used for debugging.
 */
static void
_n_print_byc(c3_y* pog, c3_w her_w)
{
  c3_w ip_w = 0;
  if ( her_w == 0 ) {
    fprintf(stderr, "begin: {");
  }
  else {
    fprintf(stderr, "resume: {");
  }
  int first = 1;
  while ( pog[ip_w] ) {
    if ( first ) {
      first = 0;
    }
    else if (ip_w == her_w) {
      fprintf(stderr, " [*]");
    }
    else {
      fprintf(stderr, " ");
    }
    switch ( _n_arg(pog[ip_w]) ) {
      case 0:
        fprintf(stderr, "%s", opcode_names[pog[ip_w++]]);
        break;

      case 1:
        fprintf(stderr, "[%s ", opcode_names[pog[ip_w++]]);
        fprintf(stderr, "%u]", pog[ip_w++]);
        break;

      case 2:
        fprintf(stderr, "[%s ", opcode_names[pog[ip_w++]]);
        fprintf(stderr, "%u]", _n_resh(pog, &ip_w));
        break;

      case 4:
        fprintf(stderr, "[%s", opcode_names[pog[ip_w++]]);
        fprintf(stderr, "%u]", _n_rewo(pog, &ip_w));
        break;
      default:
        u3_assert(0);
        break;
    }
  }
  fprintf(stderr, " halt}\r\n");
}
#endif

#include "nock_tail.inc"

/* Compile a right spine of literals ending in [0 1]. A bind puts its
 * head onto the subject on descent. A cell puts its head onto the result
 * on return. The two ends of the array record that construction order.
 */
static u3n_prog*
_n_prefix_prog(u3_noun fol)
{
  u3_noun make, hint, body, tag, axis, cert;
  u3_weak clue = u3_none;
  if ( c3y == u3r_pq(fol, 7, &make, &body) ) {
    if ( c3n == u3r_pq(body, 11, &hint, &tag) ||
         c3n == u3r_p(tag, 0, &axis) || axis != 1 ||
         c3n == u3r_p(hint, c3__fast, &cert) ||
         c3n == u3r_p(cert, 1, &clue) ) return NULL;
    fol = make;
  }

  u3_noun heads[16], op, arg, value;
  c3_w lo = 0, hi = c3_array_len(heads);
  for (;;) {
    if ( c3n == u3r_cell(fol, &op, &arg) ) return NULL;
    if ( op == 0 && arg == 1 ) break;
    if ( lo == hi ) return NULL;

    if ( op == 8 ) {
      u3_noun bind;
      if ( c3n == u3r_cell(arg, &bind, &fol) ||
           c3n == u3r_p(bind, 1, &value) ) return NULL;
      heads[lo++] = value;
    }
    else {
      if ( c3n == u3r_p(op, 1, &value) ) return NULL;
      heads[--hi] = value;
      fol = arg;
    }
  }

  c3_w len = lo + (c3_array_len(heads) - hi);
  if ( !len ) return NULL;
  c3_w reg = (clue != u3_none);
  u3n_prog* prog = _n_prog_new(2, 0, reg, len + reg, 0);
  prog->byc_u.ops_y[0] = PREF;
  prog->byc_u.ops_y[1] = HALT;
  for ( c3_w i = 0; i < lo; ++i ) prog->lit_u.non[i] = u3k(heads[i]);
  for ( ; lo < len; ++lo ) prog->lit_u.non[lo] = u3k(heads[hi++]);
  if ( reg ) {
    prog->lit_u.non[len] = u3k(clue);
    prog->reg_u.rit_u[0] = (u3j_rite){ .own_o = c3n, .clu = u3_none };
  }
  return prog;
}

/* _n_bite(): compile a nock formula to bytecode. RETAIN.
 */
static inline u3n_prog*
_n_bite(u3_noun fol) {
  u3n_prog* prefix = _n_prefix_prog(fol);
  if ( prefix ) return prefix;

  _n_ops ops = {0};
  _n_comp(&ops, fol, c3y, c3y);
  // The wide encoding of site zero is an ordinary tail kick in saved
  // programs. All other sites retain their normal dispatch instruction.
  u3_noun last = ops.len ? ops.data[ops.len - 1] : 0, axis;
  _n_tail_plan plan;
  if ( c3y == u3r_p(last, TICB, &axis) && axis == 2 && _n_tail_read(fol, &plan) ) {
    ops.data[ops.len - 1] = u3nc(TICS, 2);
    u3z(last);
  }
  return _n_prog_from_ops(ops, fol);
}

static inline c3_w
_cn_of_prog(u3n_prog *pog_u)
{
  u3_post pog_p = u3of(u3n_prog, pog_u);
  return pog_p >> u3a_vits;
}

static inline u3n_prog*
_cn_to_prog(c3_w pog_w)
{
  u3_post pog_p = pog_w << u3a_vits;
  return u3to(u3n_prog, pog_p);
}

/* _cn_meas_use(): note a lookup of home-road program [pog_u].
*/
static void
_cn_meas_use(u3n_prog* pog_u)
{
  if ( u3e_measuring() ) {
    if ( !_cn_meas_u.ini_t ) {
      _cn_used_init(&_cn_meas_u.use_u);
      _cn_meas_u.ini_t = 1;
    }
    (void)_cn_used_insert(&_cn_meas_u.use_u, u3of(u3n_prog, pog_u));
  }
}

typedef struct {
  u3_noun pre, fol, key;
  c3_h    mug_h;
} _n_prog_key;

// Materialize the pair only for structural equality or insertion.
static u3_noun
_n_prog_key_noun(_n_prog_key* key_u)
{
  if ( u3_none == key_u->key ) {
    key_u->key = u3nc(u3k(key_u->pre), u3k(key_u->fol));
    ((u3a_cell*)u3a_to_ptr(key_u->key))->mug_w = key_u->mug_h;
  }
  return key_u->key;
}

static c3_o
_n_prog_key_match(u3_noun ent, void* ptr_v)
{
  _n_prog_key* key_u = ptr_v;
  if ( u3_none != key_u->key ) return u3r_sing(key_u->key, ent);
  if ( c3n == u3du(ent) ) return c3n;
  if ( key_u->pre == u3h(ent) && key_u->fol == u3t(ent) ) return c3y;

  // A different stored mug rules out equality. A tie needs the whole key.
  c3_w mug_w = ((u3a_cell*)u3a_to_ptr(ent))->mug_w;
  if ( mug_w && !(mug_w >> 31) && mug_w != key_u->mug_h ) return c3n;
  return u3r_sing(_n_prog_key_noun(key_u), ent);
}

// A speculative walk only inspects programs already active on this road.
const u3n_prog*
u3n_choice_program(u3_noun battery)
{
  if ( c3n == u3du(battery) || u3h(battery) != 8 ||
       !((u3a_cell*)u3a_to_ptr(battery))->mug_w ) return NULL;
  _n_prog_key key = {0, battery, u3_none, u3r_mug_cell(0, battery)};
  u3_weak ref = u3h_git_with(u3R->byc.har_p, key.mug_h, _n_prog_key_match, &key);
  if ( key.key != u3_none ) u3z(key.key);
  if ( ref == u3_none ) return NULL;
  const u3n_prog* prog = _cn_to_prog(ref);
  return prog->cal_u.len_w == 3 && prog->byc_u.entry_s >= 7 &&
         u3j_battery_unregistered(battery) ? prog : NULL;
}

/* _n_find(): return prog for given formula with prefix (u3_nul for none).
 *            RETAIN.
 */
static u3n_prog*
_n_find(u3_noun pre, u3_noun fol)
{
  _n_prog_key key_u = { pre, fol, u3_none, u3r_mug_cell(pre, fol) };
  u3_weak pog = u3h_git_with(u3R->byc.har_p, key_u.mug_h, _n_prog_key_match, &key_u);
  if ( u3_none != pog ) {
    if ( u3_none != key_u.key ) u3z(key_u.key);
    if ( &u3H->rod_u == u3R ) {
      _cn_meas_use(_cn_to_prog(pog));
    }
    return _cn_to_prog(pog);
  }

  u3_noun key = _n_prog_key_noun(&key_u);

  //  a senior road's key is already canonical, and ours is dropped when
  //  the program merges back at road exit, so canonicalize only a new key
  //
  if ( u3R != &u3H->rod_u ) {
    u3a_road* rod_u = u3R;
    while ( rod_u->par_p ) {
      rod_u = u3to(u3a_road, rod_u->par_p);
      pog   = u3h_git(rod_u->byc.har_p, key);
      if ( u3_none != pog ) {
        c3_w i_w;
        u3n_prog* old;

        if ( !rod_u->par_p ) {
          _cn_meas_use(_cn_to_prog(pog));
        }

        old = _n_prog_old(_cn_to_prog(pog));
        for ( i_w = 0; i_w < old->reg_u.len_w; ++i_w ) {
          u3j_rite* rit_u = &(old->reg_u.rit_u[i_w]);
          rit_u->own_o = c3n;
        }
        for ( i_w = 0; i_w < old->cal_u.len_w; ++i_w ) {
          u3j_site* sit_u = &(old->cal_u.sit_u[i_w]);
          sit_u->bat   = u3_none;
          sit_u->pog_p = 0;
          sit_u->fon_o = c3n;
        }
        u3h_put(u3R->byc.har_p, key, _cn_of_prog(old));
        u3z(key);
        return old;
      }
    }
  }

  key = u3m_sole_try(key);

  {
    u3n_prog* gop = _n_bite(u3t(key));
    u3e_Meter.bcc_d++;
    if ( &u3H->rod_u == u3R ) {
      u3e_Meter.bca_d++;
    }
    u3h_put(u3R->byc.har_p, key, _cn_of_prog(gop));
    u3z(key);
    return gop;
  }
}

/* u3n_find(): return prog for given formula,
 *             split by key (u3_nul for no key). RETAIN.
 */
u3p(u3n_prog)
u3n_find(u3_noun key, u3_noun fol)
{
  u3p(u3n_prog) pog_p;
  u3t_on(noc_o);
  pog_p = u3of(u3n_prog, _n_find(key, fol));
  u3t_off(noc_o);
  return pog_p;
}

/* _cn_prog_free(): free memory retained by program pog_u
*/
static void
_cn_prog_free(u3n_prog* pog_u)
{
  u3n_arm_reset();
  c3_w dex_w;
  for (dex_w = 0; dex_w < pog_u->lit_u.len_w; ++dex_w) {
    u3z(pog_u->lit_u.non[dex_w]);
  }
  for (dex_w = 0; dex_w < pog_u->mem_u.len_w; ++dex_w) {
    u3z(pog_u->mem_u.sot_u[dex_w].key);
  }
  for (dex_w = 0; dex_w < pog_u->cal_u.len_w; ++dex_w) {
    u3j_site_lose(&(pog_u->cal_u.sit_u[dex_w]));
  }
  for (dex_w = 0; dex_w < pog_u->reg_u.len_w; ++dex_w) {
    u3j_rite_lose(&(pog_u->reg_u.rit_u[dex_w]));
  }
  u3a_free(pog_u);
}

/* _cn_intlen(): find the number of characters num_w would take to print.
**        num_w: an int we want to later serialize to a string
*/
c3_w
_cn_intlen(c3_w num_w)
{
  c3_w len_w=0;
  while(num_w){
    num_w/=10;
    len_w++;
  }
  return len_w;
}

/* _cn_is_indexed(): return true if bop_w is an opcodes that uses pog_u->lit_u.non
**            bop_w: opcode
*/
c3_b
_cn_is_indexed(c3_w bop_w)
{
  switch (bop_w) {
    case FIBK: case FISK:
    case FIBL: case FISL:
    case LIBK: case LISK:
    case LIBL: case LISL:
    case BUSH: case SUSH:
    case SANB: case SANS:
    case KITB: case KITS:
    case MITB: case MITS:
    case HILB: case HILS:
    case HINB: case HINS:
    return 1;
  default:
    return 0;
  }
}

/* _cn_pog_to_num(): read a bytecode from the steam and advance the index
**     par_w:  c3_w: can be 0, 2, 4
**     pog_y: c3_y*: a bytecode stream
**      ip_w:  c3_w: an index into pog
*/
#define _cn_pog_to_num(par_w, pog_y, ip_w) (\
  par_w == 4 ? _n_rewo(pog_y, &ip_w):       \
  par_w == 2 ? _n_resh(pog_y, &ip_w):       \
  pog_y[ip_w++])

/* _cn_etch_bytecode(): render a nock program as string of bytecodes
**                 fol: a nock formula to compile and render
**             returns: a u3i_string noun of the rendered bytecode
*/
u3_noun
_cn_etch_bytecode(u3_noun fol) {
  u3n_prog* pog_u = _n_bite(fol);
  c3_y* pog_y = pog_u->byc_u.ops_y;
  c3_w len_w = pog_u->byc_u.len_w;
  c3_w ip_w=0, num_w=0, bop_w=0, dex_w=0;
  c3_w len_c = 2; // closing "}", null terminator
  // set par_w (parameter flag) to an invalid value,
  // so we can break imeadately if needed
  c3_w par_w = 5;
  // lets count the chars in this string
  while ( ip_w < len_w ) {
    par_w = _n_arg(pog_y[ip_w]);
    bop_w = pog_y[ip_w++];         // move ip_w for reading a opcode name
    dex_w = _cn_is_indexed(bop_w); // is this an indexed bytecode argument
    len_c += 5;                    // a leading space, and opcode name
    if (par_w > 0) {               // if pair: "[bytecode arg]" else "bytecode"
      len_c += 3;                  // "[", space between opcode & arg, "]"
      if ( dex_w ) len_c += 2;     // 'i:'
      len_c += _cn_intlen(         // length of the bytecode argument
        _cn_pog_to_num(par_w, pog_y, ip_w)
      );
    }
  }
  // reset so we can loop again
  ip_w=0, num_w=0, bop_w=0, dex_w=0, par_w=5;
  // init our string, and give it a trailing null
  c3_c str_c[len_c];
  str_c[0] = 0;
  // lets print this string
  while ( ip_w < len_w ) {
    par_w = _n_arg(pog_y[ip_w]);
    bop_w = pog_y[ip_w++];                        // move ip_w for reading a opcode name
    dex_w = _cn_is_indexed(bop_w);                // is this an indexed bytecode argument
    strcat(str_c, " ");                           // leading space
    if (par_w > 0) strcat(str_c, "[");            // add "[" if the opcode pairs
    strncat(str_c, opcode_names[bop_w], 4);       // add the opcode name
    if (par_w > 0) {                              // finish the pair
      strcat(str_c, " ");                         // add the space between byt and arg
      if ( dex_w ) strcat(str_c, "i:");           // indexed args are labeled as "index of arg"
      num_w = _cn_pog_to_num(par_w, pog_y, ip_w); // the bytecode argument
      if (num_w == 0) {                           //
        strcat(str_c, "0");                       // handle a literal zero
      }                                           //
      else {                                      //
        c3_w x = 0;                               //
        for (x = _cn_intlen(num_w); x > 0; x--) { //
          strcat(str_c, "_");                     // prefill the buffer
        }                                         //
        c3_w f = strlen(str_c)-1;                 // get the index of the last prefill
        while (num_w > 0) {                       // stringify number in LSB order
          str_c[f--] = (num_w%10)+'0';            // .. stringify the tail of num into tail of buf
          num_w /= 10;                            // .. turncate num by one digit
        }                                         //
      }                                           //
      strcat(str_c, "]");                         // add the closing brace
    }
  }
  // replace the first leading space and append the last char to the string
  str_c[0] = '{';
  strcat(str_c, "}");
  _cn_prog_free(pog_u);
  return u3i_string(str_c);
}


/* _n_hilt_fore(): literal (atomic) dynamic hint, before formula evaluation.
**            hin: [hint-atom, formula]. TRANSFER
**            bus: subject. RETAIN
**            out: token for _n_hilt_hind(); convention:
**                 [hint-atom] or [hint-atom data], ~ if unused.
**
**                 any hints herein must be whitelisted in _n_burn().
*/
static c3_o
_n_hilt_fore(u3_noun hin, u3_noun bus, u3_noun* out)
{
  u3_noun tag, fol;
  u3x_cell(hin, &tag, &fol);

  switch ( tag ) {
    case c3__cash: {
      u3_atom har = u3i_word(u3h_count(u3R->cax.har_p));
      u3h_discount(u3R->cax.har_p);
      u3_atom per = u3i_word(u3h_count(u3R->cax.per_p));
      u3h_discount(u3R->cax.per_p);
      *out = u3i_cell(tag, u3i_cell(har, per));
    } break;

    case c3__drop: {
      u3m_Ford_fresh_road_depth_h = c3_max(u3m_road_depth(), u3m_Ford_fresh_road_depth_h);
      u3h_free(u3R->cax.for_p);
      u3R->cax.for_p = u3h_new_cache(u3C.per_w);
      *out = u3_nul;
    } break;

    case c3__loop: {
      u3_noun key = u3nc(u3k(bus), u3k(fol));
      if ( u3_none != u3h_git(u3R->lop_p, key) ) {
        u3m_bail(c3__fail);
      }
      u3h_put(u3R->lop_p, key, u3_nul);
      *out = u3nc(tag, key);
    } break;

    case c3__bout: {
      u3_atom now = u3i_chub(u3t_trace_time());
      *out = u3i_cell(tag, now);
    } break;

    case c3__nara : {
      u3t_slog_nara(0);
      *out = u3_nul;
    } break;

    case c3__hela : {
      u3t_slog_hela(0);
      *out = u3_nul;
    } break;

    case c3__xray : {
      u3t_slog(u3nc(0, _cn_etch_bytecode(fol)));
      *out = u3_nul;
    } break;

    case c3__meme : {
      u3t_slog(u3nc(0, u3t_etch_meme(0)));
      *out = u3_nul;
    } break;

    default: {
      *out = u3_nul;
    } break;
  }

  u3z(hin);
  return c3y;
}

/* _n_hilt_hind(): literal (atomic) dynamic hint, after formula evaluation.
**            tok: token from _n_hilt_fore(). TRANSFER
**            pro: product of formula evaluation. RETAIN
*/
static void
_n_hilt_hind(u3_noun tok, u3_noun pro)
{
  u3_noun p_tok, q_tok, r_tok;
  if ( (c3y == u3r_cell(tok, &p_tok, &q_tok)) && (c3__loop == p_tok) ) {
    u3h_del(u3R->lop_p, q_tok);
  }
  else if ( (c3y == u3r_cell(tok, &p_tok, &q_tok)) && (c3__bout == p_tok) ) {
    u3_atom delta = u3ka_sub(u3i_chub(u3t_trace_time()), u3k(q_tok));
    c3_c str_c[64];
    u3a_print_time(str_c, "took", u3r_chub(0, delta));
    u3t_slog(u3nc(0, u3i_string(str_c)));
    u3z(delta);
  }
  else if ( (c3y == u3r_trel(tok, &p_tok, &q_tok, &r_tok)) &&
            (c3__cash == p_tok) ) {
    c3_c str_c[4096];

    u3_atom har = u3i_word(u3h_count(u3R->cax.har_p));
    u3h_discount(u3R->cax.har_p);
    u3_atom har_delta = u3ka_sub(har, u3k(q_tok));
    u3a_print_memory_str(str_c, "ephemeral cache",
                     u3r_word(0, har_delta));
    u3t_slog(u3nc(0, u3i_string(str_c)));

    u3_atom per = u3i_word(u3h_count(u3R->cax.per_p));
    u3h_discount(u3R->cax.per_p);
    u3_atom per_delta = u3ka_sub(per, u3k(r_tok));
    u3a_print_memory_str(str_c, "persistent cache",
                     u3r_word(0, per_delta));
    u3t_slog(u3nc(0, u3i_string(str_c)));

    u3z(har_delta);
    u3z(per_delta);
  }
  else {
    u3_assert( u3_nul == tok );
  }

  u3z(tok);
}

/* _n_hint_fore(): arbitrary dynamic hint, before formula evaluation
**            hin: [hint-atom, formula]. TRANSFER
**            bus: subject. RETAIN
**            clu: product of the hint-formula. TRANSFER
**                 also, token for _n_hilt_hind(); convention:
**                 [hint-atom] or [hint-atom data], ~ if unused.
**
**                 any hints herein must be whitelisted in _n_burn().
*/
static c3_o
_n_hint_fore(u3_cell hin, u3_noun bus, u3_noun* clu)
{
  u3_noun tag, fol;
  u3x_cell(hin, &tag, &fol);

  switch ( tag ) {
    case c3__jinx: {
      if ( c3n == u3ud(*clu) || u3_nul == *clu ) {
        u3z(*clu);
        *clu = u3_nul;
      }
      else {
        u3m_timer_set(*clu);
        *clu = c3__jinx;
      }
    } break;

    case c3__bout: {
      u3_atom now = u3i_chub(u3t_trace_time());
      *clu = u3nt(u3k(tag), *clu, now);
    } break;

    case c3__loop: {
      u3_noun key = u3nc(u3k(bus), u3k(fol));
      if ( u3_none != u3h_git(u3R->lop_p, key) ) {
        u3t_mean(*clu);
        u3m_bail(c3__fail);
      }
      u3h_put(u3R->lop_p, key, u3_nul);
      u3z(*clu);
      *clu = u3nc(tag, key);
    } break;
    case c3__spin: {
      u3t_sstack_push(*clu);
      *clu = c3__spin;
    } break;

    case c3__nara: {
      u3_noun pri, tan;
      if ( c3y == u3r_cell(*clu, &pri, &tan) ) {
        c3_h pri_l = c3y == u3a_is_cat(pri) ? pri : 0;
        u3t_slog_cap(pri_l, u3i_string("trace of"), u3k(tan));
        u3t_slog_nara(pri_l);
      }
      u3z(*clu);
      *clu = u3_nul;
    } break;

    case c3__hela: {
      u3_noun pri, tan;
      if ( c3y == u3r_cell(*clu, &pri, &tan) ) {
        c3_h pri_l = c3y == u3a_is_cat(pri) ? pri : 0;
        u3t_slog_cap(pri_l, u3i_string("trace of"), u3k(tan));
        u3t_slog_hela(pri_l);
      }
      u3z(*clu);
      *clu = u3_nul;
    } break;

    case c3__xray : {
      u3_noun pri, tan;
      if ( c3y == u3r_cell(*clu, &pri, &tan) ) {
        c3_h pri_l = c3y == u3a_is_cat(pri) ? pri : 0;
        u3t_slog_cap(pri_l, u3k(tan), _cn_etch_bytecode(fol));
      }
      u3z(*clu);
      *clu = u3_nul;
    } break;

    case c3__meme : {
      u3_noun pri, tan;
      if ( c3y == u3r_cell(*clu, &pri, &tan) ) {
        c3_h mod_l = c3y == u3a_is_cat(pri) ? pri : 0;
        // replace with better str fmt
        u3t_slog_cap(1, u3k(tan), u3t_etch_meme(mod_l));
      }
      u3z(*clu);
      *clu = u3_nul;
    } break;

    default: {
      u3z(*clu);
      *clu = u3_nul;
    } break;
  }

  u3z(hin);
  return c3y;
}

/* _n_hint_hind(): arbitrary dynamic hint, after formula evaluation.
**            tok: token from _n_hint_fore(). TRANSFER
**            pro: product of formula evaluation. RETAIN
*/
static void
_n_hint_hind(u3_noun tok, u3_noun pro)
{
  u3_noun p_tok, q_tok, r_tok;
  if ( c3__jinx == tok ) {
    u3m_timer_pop();
  }
  else if ( c3__spin == tok ) {
    u3t_sstack_pop();
  }
  else if ( (c3y == u3r_cell(tok, &p_tok, &q_tok)) && (c3__loop == p_tok) ) {
    u3h_del(u3R->lop_p, q_tok);
  }
  else if ( (c3y == u3r_trel(tok, &p_tok, &q_tok, &r_tok)) && (c3__bout == p_tok) ) {
    // get the microseconds elapsed
    u3_atom delta = u3ka_sub(u3i_chub(u3t_trace_time()), u3k(r_tok));

    // unpack q_tok to get the priority integer and the tank
    // p_q_tok is the priority, q_q_tok is the tank we will work with
    u3_noun p_q_tok, q_q_tok;
    c3_t cap_t = true;
    if ( c3n == u3r_cell(q_tok, &p_q_tok, &q_q_tok) ) {
      p_q_tok = u3_nul;
      q_q_tok = u3_blip;
      cap_t = false;
    }

    // format the timing report
    c3_c str_c[64];
    u3a_print_time(str_c, "took", u3r_chub(0, delta));

    // join the timing report with the original tank from q_q_tok like so:
    // "q_q_tok: report"
    // prepend the priority to form a cell of the same shape q_tok
    // send this to ut3_slog so that it can be logged out
    c3_h pri_h = c3y == u3a_is_cat(p_q_tok) ? p_q_tok : 0;
    if ( cap_t ) {
      u3t_slog_cap(pri_h, u3k(q_q_tok), u3i_string(str_c));
    }
    else {
      u3t_slog(u3nc(pri_h, u3i_string(str_c)));
    }
    u3z(delta);
  }
  else {
    u3_assert( u3_nul == tok );
  }

  u3z(tok);
}

// The road memo owns one [namespace core product] entry. The interpreter
// watches the dispatch and registration sites needed to reuse it.
enum { _arm_empty, _arm_recording, _arm_ready };
static struct {
  c3_y          state;
  c3_d          generation;
  c3_d          sites[128];
  u3a_road*     road;
  u3p(u3n_prog) program;
  u3_atom       axis;
  c3_h          flags;
  c3_w          resume;  // offset following the last kick, or 0 for a product
} _arm;

// An address collision invalidates both sites conservatively.
static inline c3_h
_n_arm_bit(const void* site)
{
  uintptr_t p = (uintptr_t)site;
  return ((p >> 3) ^ (p >> 16) ^ (p >> 24)) & (sizeof(_arm.sites) * 8 - 1);
}

void
u3n_arm_watch(const void* site)
{
  if ( _arm_recording == _arm.state ) {
    c3_h bit = _n_arm_bit(site);
    _arm.sites[bit >> 6] |= UINT64_C(1) << (bit & 63);
  }
}

void
u3n_arm_change(const void* site)
{
  if ( _arm_empty != _arm.state ) {
    c3_h bit = _n_arm_bit(site);
    if ( _arm.sites[bit >> 6] & (UINT64_C(1) << (bit & 63)) ) {
      _arm.state = _arm_empty;
    }
  }
}

void
u3n_arm_effect(void)
{
  if ( _arm_recording == _arm.state ) {
    _arm.state = _arm_empty;
  }
}

void
u3n_arm_reset(void)
{
  _arm.state = _arm_empty;
}

// Inspect a callee before recording its result. Only straight-line noun
// operations, ordinary kicks, and observed %fast sites qualify.
static void
_n_check_arm(const u3n_prog* prog, c3_t prefix)
{
  const c3_y* ops = prog->byc_u.ops_y;
  for ( c3_w i = 0; i < prog->byc_u.len_w; ) {
    c3_y op = ops[i++];
    // Call sites are numbered backwards during assembly.
    if ( prefix && ((op == KICB && !ops[i]) ||
                    (op == KICS && !ops[i] && !ops[i + 1])) ) return;
    switch ( op ) {
      case SMPB: case SMPS:
      case BNDE: case EDPB: case EDPS: case CELL: case PREF: case HALT: case COPY: case SWAP: case TOSS:
      case APAR: case ASAM: case AKSM:
      case AUTO: case AULT: case SNOC: case SNOL:
      case HEAD: case HELD: case TAIL: case TALL:
      case FABK: case FASK: case FIBK: case FISK:
      case FABL: case FASL: case FIBL: case FISL:
      case LIT0: case LIT1: case LITB: case LITS: case LIBK: case LISK:
      case LIL0: case LIL1: case LILB: case LILS: case LIBL: case LISL:
      case KICB: case KICS: case TICB: case TICS:
      case BAST: case SAST: case BALT: case SALT:
      case MUTH: case KUTH: case MUTT: case KUTT: case MUSM: case KUSM:
      case MUTB: case MUTS: case MITB: case MITS:
      case KUTB: case KUTS: case KITB: case KITS:
        break;
      default:
        u3n_arm_effect();
        return;
    }
    i += _n_arg(op);
  }
}

#if defined(NOCK_FOLD) && !defined(VERBOSE_BYTECODE)
#include "nock_blocks.inc"
#endif

/* _n_kick(): stop tracing noc and kick a u3j_site.
 */
static u3_weak
_n_kick(u3_noun cor, u3j_site* sit_u, u3_cue_plan** plan)
{
  u3_weak pro;
  u3t_off(noc_o);
  pro = plan ? u3j_site_cue_return(cor, sit_u, plan) : u3_none;
  if ( pro == u3_none ) pro = u3j_site_kick(cor, sit_u);
#ifdef NOCK_FOLD
#ifndef VERBOSE_BYTECODE
  if ( pro == u3_none && sit_u->pog_p ) {
    const u3n_prog* arm = u3to(u3n_prog, sit_u->pog_p);
    if ( arm->byc_u.entry_s > 3 && arm->cal_u.len_w == 8 ) {
      pro = u3n_flat_try(cor, arm);
      if ( pro != u3_none ) {
        u3n_arm_effect();
        u3z(cor);
      }
    }
  }
#endif
  if ( pro == u3_none && sit_u->axe == 2 ) {
    const u3n_prog* arm = u3to(u3n_prog, sit_u->pog_p);
    if ( arm->byc_u.entry_s == 1 ) {
      u3n_arm_effect();
      pro = u3n_fold_try(cor, arm);
      if ( pro != u3_none ) u3z(cor);
    }
#ifndef VERBOSE_BYTECODE
    else if ( arm->byc_u.entry_s >= 7 && arm->cal_u.len_w == 6 ) {
      pro = u3n_span_try(cor, arm, sit_u == arm->cal_u.sit_u);
      if ( pro != u3_none ) {
        u3n_arm_effect();
        u3z(cor);
      }
    }
    else if ( arm->byc_u.entry_s == 3 && arm->cal_u.len_w == 3 ) {
      pro = u3n_repeat_try(cor, arm);
      if ( pro != u3_none ) {
        u3n_arm_effect();
        u3z(cor);
      }
    }
    // Only try at entry. A guard miss interprets the entire loop.
    else if ( arm->byc_u.entry_s && sit_u != arm->cal_u.sit_u ) {
      if ( arm->cal_u.len_w > 8 ) {
        u3_noun plan = arm->lit_u.non[arm->byc_u.entry_s - 2];
        if ( _n_reject_miss(cor, arm, plan) ) pro = 0;
      }
      else if ( arm->byc_u.entry_s == 2 ) pro = u3n_blocks_try(cor, arm);
      else if ( arm->cal_u.len_w == 3 ) pro = u3n_choice_try(cor, arm);
      else pro = u3n_window_try(cor, arm);
      if ( pro != u3_none ) {
        u3n_arm_effect();
        u3z(cor);
      }
    }
#endif
  }
#endif
  if ( _arm.state == _arm_recording ) {
    if ( pro == u3_none ) _n_check_arm(u3to(u3n_prog, sit_u->pog_p), 0);
    else u3n_arm_effect();
  }
  u3t_on(noc_o);
  return pro;
}

/* A resolved site without a worker can use the ordinary instruction.
** Both instructions have the same stack effect at every site and road.
** See https://peps.python.org/pep-0659/ for specialization by instruction.
*/
static inline u3_weak
_n_args(u3n_prog* prog, c3_w start, c3_w* ip, u3_noun gate,
        u3_noun a, u3_weak b)
{
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
  c3_y* ops = prog->byc_u.ops_y;
  c3_w next = *ip;
  c3_y kick = ops[next++];
  c3_w index = (kick == KICB || kick == TICB) ? ops[next++] : _n_resh(ops, &next);
  u3j_site* site = &prog->cal_u.sit_u[index];

  if ( site->loc == u3_none || site->jet_o != c3y || !site->ham_u->worker ) {
    if ( site->loc != u3_none || site->bat != u3_none ) {
      switch ( ops[start] ) {
        case APAR: ops[start] = AULT; break;
        case ASAM: ops[start] = MUSM; break;
        case AKSM: ops[start] = KUSM; break;
      }
    }
    return u3_none;
  }
  u3_weak product = u3j_site_args(site, gate, a, b);
  if ( product != u3_none ) *ip = next;
  return product;
#else
  return u3_none;
#endif
}

/* _n_kale(): bail(exit) if not cell
 */
static inline u3_noun
_n_kale(u3_noun a)
{
  if ( c3n == u3du(a) ) {
    u3m_bail(c3__exit);
  }
  return a;
}

// The caller owns a mutable cell. Axis 6 descends through its payload,
// which can have other owners even when the root is unique.
static inline u3_noun
_n_edit_unique(u3_noun root, c3_w axis, u3_noun value)
{
  u3a_cell* cell = u3a_to_ptr(root);
  if ( axis == 6 ) {
    u3_noun payload = cell->tel;
    if ( c3n == u3a_is_mutable(u3R, payload) ) {
      u3_noun tail = u3t(payload);
      cell->tel = u3nc(value, u3k(tail));
      cell->mug_w = 0;
      u3z(payload);
      return root;
    }
    cell->mug_w = 0;
    cell = u3a_to_ptr(payload);
  }
  u3_noun* field = (axis == 3) ? &cell->tel : &cell->hed;
  u3_noun old = *field;
  cell->mug_w = 0;
  *field = value;
  u3z(old);
  return root;
}

typedef struct __attribute__((__packed__)) {
  u3n_prog* pog_u;
  c3_w     ip_w;
} burnframe;

#include "nock_slots.inc"

static inline u3_noun
_n_prefix(const u3n_prog* prog, u3_noun subject)
{
  const u3_noun* heads = prog->lit_u.non;
  c3_w len = prog->lit_u.len_w - prog->reg_u.len_w;

  for ( c3_w i = 1; i < len; i += 2 ) {
    subject = u3nt(u3k(heads[i]), u3k(heads[i - 1]), subject);
  }
  if ( len & 1 ) subject = u3nc(u3k(heads[len - 1]), subject);

  if ( prog->reg_u.len_w ) {
    u3t_off(noc_o);
    u3j_rite_mine_keep(prog->reg_u.rit_u, heads[len], subject);
    u3t_on(noc_o);
  }
  return subject;
}

// A pair of slot or literal operands. Read left to right while the subject owns both.
static inline c3_t
_n_sample_fields(u3_noun plan, u3_noun subject, u3_noun* a, u3_noun* b)
{
  u3_noun flags;
  u3x_trel(plan, &flags, a, b);
  if ( !(flags & _n_edit_first_quote) ) *a = u3r_at(*a, subject);
  if ( *a == u3_none ) return 0;
  if ( !(flags & _n_edit_last_quote) ) *b = u3r_at(*b, subject);
  return *b != u3_none;
}

#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
// Read the operand, edit of axis 6 and kick as one operation.
typedef struct {
  u3_noun value;
  c3_t keep, cell, quote;
  c3_y kick;
} _n_sample_arg;

static inline const u3j_site*
_n_sample_kick(u3n_prog* caller, c3_w* ip, _n_sample_arg* arg)
{
  c3_y* ops = caller->byc_u.ops_y;
  c3_w pos = *ip;
  if ( ops[pos++] != SWAP ) return NULL;
  c3_y field = ops[pos++];
  arg->quote = (field >= LIT0 && field <= LISL);
  switch ( field ) {
    case LIT0: case LIL0: arg->value = 0; break;
    case LIT1: case LIL1: arg->value = 1; break;
    case LITB: case LILB:
    case FABK: case FABL: arg->value = ops[pos++]; break;
    case LITS: case LILS:
    case FASK: case FASL: arg->value = _n_resh(ops, &pos); break;
    case LIBK: case LIBL: case SMPB: arg->value = caller->lit_u.non[ops[pos++]]; break;
    case LISK: case LISL: case SMPS: arg->value = caller->lit_u.non[_n_resh(ops, &pos)]; break;
    default: return NULL;
  }
  if ( field == SMPB || field == SMPS ) arg->keep = !!(u3h(arg->value) & _n_edit_keep);
  else if ( arg->quote ) arg->keep = field <= LISK;
  else arg->keep = (field == FABK || field == FASK);
  // Reconstructing sibling slots requires the common parent to be a cell.
  arg->cell = ops[pos] == CELL;
  if ( arg->cell ) pos++;
  c3_y edit = ops[pos++];
  if ( edit != (arg->keep ? KUSM : MUSM) && edit != (arg->keep ? AKSM : ASAM) ) return NULL;
  c3_w index;
  arg->kick = ops[pos++];
  switch ( arg->kick ) {
    case KICB: case TICB: index = ops[pos++]; break;
    case KICS: case TICS: index = _n_resh(ops, &pos); break;
    default: return NULL;
  }
  *ip = pos;
  return &caller->cal_u.sit_u[index];
}

// A quoted cell is a single sample. Only a compiled field-pair operand
// supplies two separate arguments to the worker.
static inline c3_t
_n_sample_read(const _n_sample_arg* arg, u3_noun subject, u3_noun* sample, u3_weak* tail)
{
  if ( !arg->quote && c3y == u3du(arg->value) ) {
    return tail && _n_sample_fields(arg->value, subject, sample, tail);
  }
  *sample = arg->quote ? arg->value : u3r_at(arg->value, subject);
  return *sample != u3_none && (!arg->cell || c3y == u3du(*sample));
}

// A literal gate can return another literal gate. If both kicks select
// registered arms, pass the fields directly to the final worker.
// https://www.microsoft.com/en-us/research/wp-content/uploads/2016/07/cpr.pdf
static u3_weak
_n_prefix_sample(const u3n_prog* prefix, u3n_prog* caller, c3_w* ip,
                 u3_noun context, c3_ys mov, c3_ys off, c3_t* keep)
{
  if ( prefix->lit_u.len_w != 2 + prefix->reg_u.len_w ) return u3_none;
  c3_w pos = *ip;
  _n_sample_arg arg;
  u3j_prefix_call gate = { .prefix = prefix };
  gate.site = _n_sample_kick(caller, &pos, &arg);
  if ( !gate.site || gate.site->loc == u3_none ) return u3_none;

  u3j_prefix_call door;
  const u3j_prefix_call* parent = NULL;
  if ( gate.site->jet_o == c3n ) {
    // An arm in the battery depends only on the battery that locked its program.
    if ( !gate.site->pog_p ||
         gate.site->bat != prefix->lit_u.non[1] || gate.site->axe < 2 ||
         c3n == u3a_is_cat(gate.site->axe) || u3x_cap(gate.site->axe) != 2 ) return u3_none;
    const u3n_prog* inner = u3to(u3n_prog, gate.site->pog_p);
    if ( inner->byc_u.ops_y[0] != PREF || inner->lit_u.len_w != 2 + inner->reg_u.len_w )
      return u3_none;
    if ( !arg.keep || (arg.kick != KICB && arg.kick != KICS) ) {
      u3_noun sample;
      u3_weak tail = u3_none;
      // Both arms construct literal gates. Install the sample directly and run
      // the inner registration on its complete core.
      if ( (u3C.wag_h & (u3o_debug_cpu | u3o_debug_ram | u3o_trace | u3o_verbose)) ||
           !_n_sample_read(&arg, *_n_peet(mov, off), &sample, &tail) ||
           !u3j_site_soft_prefix(context, &gate) ) return u3_none;
      sample = tail == u3_none ? u3k(sample) : u3nc(u3k(sample), u3k(tail));
      u3_noun outer = u3nt(u3k(prefix->lit_u.non[1]), sample, u3k(context));
      *ip = pos;
      *keep = arg.keep;
      return _n_prefix(inner, outer);
    }
    door = gate;
    if ( !_n_sample_read(&arg, *_n_peet(mov, off), &door.sample, NULL) ) return u3_none;
    parent = &door;
    gate.prefix = inner;
    gate.site = _n_sample_kick(caller, &pos, &arg);
    if ( !gate.site || gate.site->loc == u3_none ) return u3_none;
  }
  if ( gate.site->jet_o != c3y || !gate.site->ham_u->worker ) return u3_none;
  u3_noun subject = *_n_peet(mov, off);
  u3_weak tail = u3_none;
  if ( !_n_sample_read(&arg, subject, &gate.sample, &tail) ) return u3_none;
  u3_weak product = u3j_site_sample(context, &gate, parent, tail);
  if ( product != u3_none ) {
    *ip = pos;
    *keep = arg.keep;
  }
  return product;
}
#endif

static inline u3_noun
_n_proj_small(c3_h axis, u3_noun noun)
{
  if ( axis == 1 ) return noun;
  if ( axis >= 4 ) noun = _n_step(noun, (axis >> 1) & 1);
  return _n_step(noun, axis & 1);
}

// The offset following [copy copy kick] identifies the bound call.
static inline c3_t
_n_binding_call(const u3n_prog* prog, c3_w next)
{
  const c3_y* ops = prog->byc_u.ops_y;
  return (next == 4 || next == 5) && next + 1 < prog->byc_u.len_w &&
         prog->cal_u.len_w >= 4 && ops[0] == COPY && ops[1] == COPY &&
         ops[2] == (next == 4 ? KICB : KICS) &&
         ops[next] == SNOL && ops[next + 1] == TAIL;
}

enum { _arm_skip, _arm_product, _arm_prefix };

// Observe a builder up to its last ordinary call, or its first binding
// while that last site is cold. Each interpreted callee must pass _n_check_arm().
// https://www.cs.cmu.edu/~blelloch/papers/ABH03.pdf
static inline c3_y
_n_arm_candidate(const u3j_site* site, const u3n_prog* caller, c3_w next)
{
#if defined(U3_CPU_DEBUG) || defined(U3_MEMORY_DEBUG) || defined(VERBOSE_BYTECODE)
  return 0;
#else
  if ( site->axe == 2 || c3n == u3a_is_cat(site->axe) ) return 0;
  const u3n_prog* prog = u3to(u3n_prog, site->pog_p);
  const c3_y* ops = prog->byc_u.ops_y;
  c3_h len = prog->byc_u.len_w;
  if ( prog->cal_u.len_w < 3 || !u3R->par_p ||
       (u3C.wag_h & (u3o_debug_cpu | u3o_debug_ram | u3o_trace | u3o_verbose)) ) return _arm_skip;
  const u3j_site* last = prog->cal_u.sit_u;
  if ( len >= 6 && ops[0] == COPY && (last->pog_p || last->loc != u3_none) &&
       _n_binding_call(prog, ops[2] == KICS ? 5 : 4) ) return _arm_prefix;
  if ( prog->mem_u.len_w ) return _arm_skip;
  if ( prog->cal_u.len_w >= 8 && len >= 5 && ops[0] == FABK &&
       ops[2] == KICB && ops[len - 3] == TICB && !u3R->ski.gul ) return _arm_product;
  return _n_binding_call(caller, next) ? _arm_product : _arm_skip;
#endif
}

typedef struct {
  c3_d generation;
  u3_noun subject;
  c3_w next;
} _n_resume;

static u3_noun
_n_burn(u3n_prog* prog, u3_noun subject, c3_ys mov, c3_ys off, c3_t in_arm,
        u3_cue_plan** plan, _n_resume* resume);

// Ordinary memo keys are cells. A bare atom names this road's one slot.
static const c3_m _arm_key = c3_s4('a','r','m','r');

static void
_n_arm_save(u3_noun subject, u3_noun value, c3_w next)
{
  u3_noun entry = u3nt(u3k(u3R->ski.gul), u3k(subject), u3k(value));
  u3z_save(u3z_memo_toss, _arm_key, entry);
  u3z(entry);
  _arm.resume = next;
  _arm.state = _arm_ready;
}

// Nested calls return before this point. The stack contains only nouns.
static __attribute__((noinline)) void
_n_record_stack(const _n_resume* resume, u3_post empty, c3_ys mov, c3_ys off, c3_w next)
{
  if ( _arm.state != _arm_recording || _arm.generation != resume->generation ) return;

  u3_post cap = u3R->cap_p;
  u3_post depth = mov < 0 ? empty - cap : cap - empty;
  if ( depth > 8 ) {
    u3n_arm_effect();
    return;
  }
  u3_noun stack = u3_nul;
  for ( ; cap != empty; cap -= mov ) {
    stack = u3nc(u3k(*u3to(u3_noun, cap + off)), stack);
  }
  _n_arm_save(resume->subject, stack, next);
  u3z(stack);
}

/* _n_arm_result(): reuse or evaluate this gate builder. TRANSFER cor.
*/
static __attribute__((noinline)) u3_noun
_n_arm_result(u3_noun cor, u3j_site* sit_u, c3_ys mov, c3_ys off, c3_y mode)
{
  u3n_prog* prog = u3to(u3n_prog, sit_u->pog_p);
  if ( _arm.state == _arm_ready && _arm.road == u3R &&
       _arm.program == sit_u->pog_p && _arm.axis == sit_u->axe &&
       _arm.flags == u3C.wag_h && (_arm.resume != 0) == (mode == _arm_prefix) ) {
    u3_weak old = u3z_find(u3z_memo_toss, _arm_key);
    if ( old != u3_none ) {
      u3_noun scope, subject, product;
      u3x_trel(old, &scope, &subject, &product);
      if ( scope == u3R->ski.gul && c3y == u3r_sing(subject, cor) ) {
        u3_noun result = u3k(product);
        u3z(old);
        u3z(cor);
        if ( mode == _arm_prefix ) {
          _n_resume at = { .next = _arm.resume };
          return _n_burn(prog, result, mov, off, 1, NULL, &at);
        }
        return result;
      }
      u3z(old);
    }
  }
  // A nested evaluation can replace this observation after it is invalidated.
  c3_d generation = ++_arm.generation;
  memset(_arm.sites, 0, sizeof(_arm.sites));
  _arm.road = u3R;
  _arm.flags = u3C.wag_h;
  _arm.program = sit_u->pog_p;
  _arm.axis = sit_u->axe;
  _arm.state = _arm_recording;
  u3n_arm_watch(sit_u);
  c3_t prefix = mode == _arm_prefix;
  _n_check_arm(prog, prefix);
  _n_resume at = { .generation = generation, .subject = cor };
  u3_noun result = _n_burn(prog, u3k(cor), mov, off, 1, NULL, prefix ? &at : NULL);
  if ( _arm.state == _arm_recording && _arm.generation == generation ) {
    if ( prefix ) u3n_arm_effect();
    else _n_arm_save(cor, result, 0);
  }
  u3z(cor);
  return result;
}

/* _n_memo_key(): consume the subject and mug the lookup key from its fields.
** Keep construction out of the interpreter dispatch loop.
*/
static __attribute__((noinline)) u3_noun
_n_memo_key(const u3n_memo* mem_u, u3_noun sub)
{
  c3_m fun = (u3z_memo_ford == mem_u->cid) ? 136 + c3__ford : 144 + c3__nock;
  c3_h mug_h = u3r_mug_cell(sub, mem_u->key);
  u3_noun key = u3nt(fun, sub, u3k(mem_u->key));
  u3a_cell* root = u3a_to_ptr(key);
  u3a_cell* pair = u3a_to_ptr(root->tel);
  pair->mug_w = mug_h;
  root->mug_w = u3r_mug_both(u3r_mug_word(fun), mug_h);
  return key;
}

/* _n_burn(): pog: program
 *            bus: subject (TRANSFER)
 *            mov: -1 north, 1 south
 *            off: 0 north, -1 south
 */
static u3_noun
_n_burn(u3n_prog* pog_u, u3_noun bus, c3_ys mov, c3_ys off, c3_t in_arm,
        u3_cue_plan** plan, _n_resume* resume)
{

  // Opcode jump table. Define X to select the opcode computed goto from
  // OPCODES.
# define X(opcode, name, indirect_jump) indirect_jump
  static void* lab[] = { OPCODES };
# undef X

  u3j_site* sit_u;
  u3j_rite* rit_u;
  u3n_memo* mem_u;
  c3_y *pog = pog_u->byc_u.ops_y;
  c3_w sip_w, ip_w = 0;
  u3_noun* top;
  u3_noun x, o;
  u3p(void) empty;
  burnframe* fam;

  empty = u3R->cap_p;
  if ( resume && resume->next ) {
    // Restore the operands bottom first. The kick still dispatches normally.
    for ( u3_noun list = bus; list; list = u3t(list) ) {
      _n_push(mov, off, u3k(u3h(list)));
    }
    u3z(bus);
    ip_w = resume->next;
    resume = NULL;
    x = 0;
    goto kick_in;
  }
  _n_push(mov, off, bus);

#ifdef U3_CPU_DEBUG
  u3R->pro.nox_d += 1;
#endif
  // HALT returns directly to this C invocation when the product is the
  // only stack entry. A caller, hint or opcode still awaiting the value
  // must receive an ordinary noun.
#define FINAL_KICK() \
  ((plan && pog[ip_w] == HALT && (u3_post)(u3R->cap_p - mov) == empty) ? plan : NULL)
#ifdef VERBOSE_BYTECODE
  #define BURN() fprintf(stderr, "%s ", opcode_names[pog[ip_w]]); goto *lab[pog[ip_w++]]
#else
  #define BURN() goto *lab[pog[ip_w++]]
#endif
  BURN();
  {
    do_smpb:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto sample_pair;
    do_smps:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
    sample_pair: {
      top = _n_peek(off);
      u3_noun a, b;
      if ( !_n_sample_fields(x, *top, &a, &b) ) u3m_bail(c3__exit);
      u3_noun sample = u3nc(u3k(a), u3k(b));
      if ( u3h(x) & _n_edit_keep ) _n_push(mov, off, sample);
      else {
        u3_noun subject = *top;
        *top = sample;
        u3z(subject);
      }
      BURN();
    }

    do_edpb:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto edit_pair_in;
    do_edps:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
    edit_pair_in: {
      u3_noun flags, axes, first, last;
      u3x_qual(x, &flags, &axes, &first, &last);
      top = _n_peek(off);
      u3_noun subject = *top;
      u3_noun root = _n_path3(flags & 65535, subject);
      if ( !(flags & _n_edit_first_quote) ) first = _n_path3(first, subject);

      // The inner edit must have a valid target before the outer operand runs.
      u3_noun old = _n_path3(u3h(axes), root);
      if ( !(flags & _n_edit_last_quote) ) last = _n_path3(last, subject);
      u3k(last);
      if ( first != old ) u3k(first);

      c3_t keep = !!(flags & _n_edit_keep);
      if ( keep || root != subject ) u3k(root);
      if ( !keep && root != subject ) u3z(subject);

      if ( first != old ) root = u3i_edit(root, u3h(axes), first);
      u3_noun pro = u3i_edit(root, u3t(axes), last);
      if ( keep ) _n_push(mov, off, pro);
      else *top = pro;
      BURN();
    }

    do_cell:
      _n_kale(*_n_peek(off));
      BURN();

    do_pref:
      top = _n_peek(off);
      *top = _n_prefix(pog_u, *top);
      BURN();

    do_halt: // [product ...burnframes...]
      x = _n_pep(mov, off);
#ifdef VERBOSE_BYTECODE
      fprintf(stderr, "return\r\n");
#endif
      if ( empty == u3R->cap_p ) {
        return x;
      }
      else {
        fam   = u3to(burnframe, u3R->cap_p) + off;
        pog_u = fam->pog_u;
        pog   = pog_u->byc_u.ops_y;
        ip_w  = fam->ip_w;

        u3R->cap_p = u3of(burnframe, fam - (mov+off));
        _n_push(mov, off, x);
#ifdef VERBOSE_BYTECODE
        _n_print_byc(pog, ip_w);
#endif
        BURN();
      }

    do_bail:
      u3m_bail(c3__exit);
      return u3_none;

    do_copy:
      top = _n_peek(off);
      o = *top;
      goto borrowed_test;

    do_swap:
      _n_swap(mov, off);
      BURN();

    do_toss:
      _n_toss(mov, off);
      BURN();

    do_auto:                         // [tel bus hed]
      x    = _n_pep(mov, off);       // [bus hed]
      top  = _n_swap(mov, off);      // [hed bus]
      *top = u3nc(*top, x);          // [pro bus]
      BURN();

    do_apar: {
      x = _n_pep(mov, off);
      top = _n_peek(off);
      u3_noun gate = *_n_peet(mov, off);
      c3_w next = ip_w + 1;
      u3_weak result = _n_args(pog_u, ip_w - 1, &next, gate, *top, x);
      if ( result != u3_none ) {
        u3z(x);
        _n_toss(mov, off);
        *_n_peek(off) = result;
        u3z(gate);
        ip_w = next;
        BURN();
      }
      goto ault_boxed;
    }
    do_ault:                         // [tel hed]
      x    = _n_pep(mov, off);       // [hed]
      top  = _n_peek(off);
    ault_boxed:
      *top = u3nc(*top, x);          // [pro]
      BURN();

    do_bnde: {
      c3_w axis = _n_resh(pog, &ip_w);
      c3_w bit = 1U << (u3x_dep(axis) - 1);
      u3_noun value = *_n_peek(off);
      u3_noun root = (axis & bit) ? *_n_peet(mov, off) : value;
      u3_noun field = u3k(_n_path3(bit | (axis & (bit - 1)), root));
      o = u3r_sing(field, value);
      u3z(field);
      _n_push(mov, off, o);
      BURN();
    }

    do_snoc:
    do_snol: {
      c3_t keep = pog[ip_w - 1] == SNOC;
      // A branch can unpack [value bus] directly from the stack.
      if ( !keep ) {
        if ( pog[ip_w] == TAIL && pog[ip_w + 1] == SWAP && pog[ip_w + 2] == HELD ) {
          ip_w += 3;
          BURN();
        }
        if ( pog[ip_w] == HELD || pog[ip_w] == TALL ) {
          if ( pog[ip_w++] == HELD ) _n_swap(mov, off);
          _n_toss(mov, off);
          BURN();
        }
      }
      // A mold binds its normalized value, compares it with an input field
      // for unification, then returns the value. The field belongs to the
      // context, so neither temporary subject needs a cell.
      if ( pog[ip_w] == FABK || pog[ip_w] == FASK ) {
        c3_w cursor = ip_w + 1;
        c3_w axis = pog[ip_w] == FABK ? pog[cursor++] : _n_resh(pog, &cursor);
        if ( axis >= 3 && pog[cursor] == SWAP && pog[cursor + 1] == HEAD &&
             pog[cursor + 2] == SAME && pog[cursor + 3] == SNOL &&
             pog[cursor + 4] == FABL && pog[cursor + 5] == 6 ) {
          c3_w bit = 1U << (u3x_dep(axis) - 1);
          if ( axis & bit ) {
            ip_w = cursor + 6;
            x = _n_pep(mov, off);
            top = _n_peek(off);
            u3_noun context = *top;
            c3_w path = bit | (axis & (bit - 1));
            o = path < 8 ? _n_proj_small(path, context) : _n_path3(path, context);
            (void)u3r_sing(x, o);
            if ( keep ) _n_push(mov, off, x);
            else {
              *top = x;
              u3z(context);
            }
            BURN();
          }
        }
      }
      // [value context] followed by [literal subject] produces one trel.
      // The literal table and the result own both operands of a %fast
      // hint that immediately registers the constructed core.
      if ( pog[ip_w] == LIBK || pog[ip_w] == LISK ) {
        c3_w cursor = ip_w + 1;
        c3_w literal = pog[ip_w] == LIBK ? pog[cursor++] : _n_resh(pog, &cursor);
        if ( pog[cursor] == SWAP && pog[cursor + 1] == AULT ) {
          ip_w = cursor + 2;
          x = _n_pep(mov, off);
          top = _n_peek(off);
          u3_noun context = keep ? u3k(*top) : *top;
          u3_noun product = u3nt(u3k(pog_u->lit_u.non[literal]), x, context);

          if ( pog[ip_w] == LIBK || pog[ip_w] == LISK ) {
            cursor = ip_w + 1;
            c3_w clue = pog[ip_w] == LIBK ? pog[cursor++] : _n_resh(pog, &cursor);
            if ( pog[cursor] == SWAP &&
                 (pog[cursor + 1] == BALT || pog[cursor + 1] == SALT) ) {
              c3_y op = pog[cursor + 1];
              cursor += 2;
              c3_w site = op == BALT ? pog[cursor++] : _n_resh(pog, &cursor);
              u3t_off(noc_o);
              u3j_rite_mine_keep(&pog_u->reg_u.rit_u[site], pog_u->lit_u.non[clue], product);
              u3t_on(noc_o);
              ip_w = cursor;
            }
          }
          if ( keep ) _n_push(mov, off, product);
          else *top = product;
          BURN();
        }
      }
      // [x y] -> [[x y]] -> [x [x y]] -> [[x y] x] -> [fragment x].
      // Forward the children directly while the pair stays unobservable.
      if ( pog[ip_w] == HEAD && pog[ip_w + 1] == SWAP ) {
        c3_w cursor = ip_w + 3, axis = 0;
        switch ( pog[ip_w + 2] ) {
          case HELD: axis = 2; break;
          case TALL: axis = 3; break;
          case FABL: axis = pog[cursor++]; break;
          case FASL: axis = _n_resh(pog, &cursor); break;
        }
        if ( axis >= 2 ) {
          ip_w = cursor;
          x = _n_pep(mov, off);
          top = _n_peek(off);
          u3_noun tail = *top;
          c3_w bit = 1U << (u3x_dep(axis) - 1);
          u3_noun child = (axis & bit) ? tail : x;
          if ( !keep && axis == 3 ) {
            *top = x;
            _n_push(mov, off, tail);
          }
          else {
            o = u3k(_n_path3(bit | (axis & (bit - 1)), child));
            if ( keep ) _n_push(mov, off, x);
            else { *top = x; u3z(tail); }
            _n_push(mov, off, o);
          }
          BURN();
        }
      }
      x = _n_pep(mov, off);
      top = _n_peek(off);
      if ( keep ) _n_push(mov, off, u3nc(x, u3k(*top)));
      else *top = u3nc(x, *top);
      BURN();
    }

    do_head:
      top  = _n_peek(off);
      _n_push(mov, off, u3k(u3h(_n_kale(*top))));
      BURN();

    do_held:
      top  = _n_peek(off);
      o    = _n_kale(*top);
      *top = u3k(u3h(o));
      u3z(o);
      BURN();

    do_tail:
      top = _n_peek(off);
      _n_push(mov, off, u3k(u3t(_n_kale(*top))));
      BURN();

    do_tall:
      top  = _n_peek(off);
      o    = _n_kale(*top);
      *top = u3k(u3t(o));
      u3z(o);
      BURN();

    do_pfrd: {
      c3_y code = pog[ip_w - 1];
      c3_h plan = _n_rewo(pog, &ip_w), edge;
      top = _n_peek(off);
      u3_noun subject = *top;
      c3_h base = plan & 65535;
      u3_noun anchor = base < 8 ? _n_proj_small(base, subject) : _n_path3(base, subject);
      o = _n_proj_small((plan >> 16) & 7, anchor);
    projection_test:
      edge = (plan >> 19) & 63;
      if ( code == PFHD ) {
        c3_y skip = pog[ip_w + 2];
        ip_w += 3;
        if ( c3y == u3du(anchor) ) {
          o = u3h(anchor);
          goto projection_ready;
        }
        ip_w += skip;
        edge = plan >> 25;
        goto projection_edge;
      }
      c3_y test = pog[ip_w++];
      if ( test == SWAP ) {
        _n_push(mov, off, u3k(o));
        top = _n_swap(mov, off);
      }
      else {
        c3_t miss;
        switch ( test ) {
          case DEEP: miss = c3n == u3du(o); break;
          case SAM0: case SAM1: miss = o != (test == SAM1); break;
          case SAMB: miss = o != pog[ip_w++]; break;
          default: miss = o != _n_resh(pog, &ip_w); break; // SAMS
        }
        c3_y jump = pog[ip_w++];
        c3_h delta = jump == SBIN ? pog[ip_w++] :
                     jump == SINS ? _n_resh(pog, &ip_w) : _n_rewo(pog, &ip_w);
        if ( miss ) { ip_w += delta; edge = plan >> 25; }
      }
    projection_edge:
      if ( !edge ) { BURN(); }
      o = _n_proj_small(edge & 7, anchor);
    projection_ready:
      if ( !(edge >> 4) ) {
        // This successor is itself a planned read. Its test already has the
        // right operand. Its anchor is recoverable from this one whenever
        // its suffix fits in the incoming edge.
        code = pog[ip_w++];
        c3_h next = _n_rewo(pog, &ip_w);
        c3_h first = (next >> 16) & 7, suffix = edge & 7;
        if ( first == 1 ) anchor = o;
        else {
          unsigned shift = first < 4 ? 1 : 2;
          c3_h relative = suffix >> shift;
          if ( !relative ) goto projection_keep;
          anchor = _n_proj_small(relative, anchor);
        }
        plan = next;
        goto projection_test;
      }
      ip_w += edge >> 4;
      if ( edge & 8 ) goto projection_keep;
      *top = u3k(o);
      u3z(subject);
      BURN();

    projection_keep:
      goto borrowed_test;
    }
    do_fisk:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
      goto frag_in;

    do_fibk:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto frag_in;

    do_fask:
      x = _n_resh(pog, &ip_w);
      goto frag_in;

    do_fabk:
      x = pog[ip_w++];
    frag_in:
      top = _n_peek(off);
      o = (x && x <= 65535) ? _n_path3(x, *top) : u3x_at(x, *top);
    borrowed_test:
      // The subject on the stack owns the selected noun. The next test
      // consumes its temporary operand and produces a direct boolean.
      switch ( pog[ip_w] ) {
        case DEEP: ++ip_w; x = u3du(o); break;
        case SAM0: ++ip_w; x = __(o == 0); break;
        case SAM1: ++ip_w; x = __(o == 1); break;
        case SAMB: ++ip_w; x = __(o == pog[ip_w++]); break;
        case SAMS: ++ip_w; x = __(o == _n_resh(pog, &ip_w)); break;
        case SANB: ++ip_w; x = u3r_sing(o, pog_u->lit_u.non[pog[ip_w++]]); break;
        case SANS: ++ip_w; x = u3r_sing(o, pog_u->lit_u.non[_n_resh(pog, &ip_w)]); break;
        default:
          _n_push(mov, off, u3k(o));
          BURN();
      }
      // Branches consume the boolean immediately. At every other
      // continuation publish it at the ordinary stack position.
      if ( pog[ip_w] == SBIN ) {
        sip_w = pog[ip_w + 1];
        ip_w += 2;
        if ( c3n == x ) ip_w += sip_w;
        BURN();
      }
      _n_push(mov, off, x);
      BURN();

    do_fisl:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
      goto flag_in;

    do_fibl:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto flag_in;

    do_fasl:
      x = _n_resh(pog, &ip_w);
      goto flag_in;

    do_fabl:
      x = pog[ip_w++];
    flag_in:
      top  = _n_peek(off);
      o    = *top;
      *top = u3k((x && x <= 65535) ? _n_path3(x, o) : u3x_at(x, o));
      u3z(o);
      BURN();

    do_lit0:
      _n_push(mov, off, 0);
      BURN();

    do_lit1:
      _n_push(mov, off, 1);
      BURN();

    do_litb:
      _n_push(mov, off,  pog[ip_w++]);
      BURN();

    do_lits:
      _n_push(mov, off, _n_resh(pog, &ip_w));
      BURN();

    do_libk:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto lit_in;
    do_lisk:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
    lit_in:
      // Bind literals to the subject, then register that core. The literal
      // pool owns the clue throughout registration.
      // https://doi.org/10.1145/1059579.1059583
      if ( pog[ip_w] == SNOL && pog[ip_w + 1] == LIBK ) {
        c3_w end = ip_w + 3;
        c3_t two = (pog[end] == SNOL && pog[end + 1] == LIBK);
        if ( two ) end += 3;
        if ( pog[end] == SWAP && pog[end + 1] == BALT ) {
          top = _n_peek(off);
          if ( two ) {
            u3_noun next = pog_u->lit_u.non[pog[ip_w + 2]];
            *top = u3nt(u3k(next), u3k(x), *top);
          }
          else *top = u3nc(u3k(x), *top);
          u3t_off(noc_o);
          u3j_rite_mine_keep(&pog_u->reg_u.rit_u[pog[end + 2]],
                             pog_u->lit_u.non[pog[end - 1]], *top);
          u3t_on(noc_o);
          ip_w = end + 3;
          BURN();
        }
      }
      if ( pog[ip_w] == SWAP && pog[ip_w + 1] == AULT ) {
        ip_w += 2;
        top = _n_peek(off);
        *top = u3nc(u3k(x), *top);
      }
      else _n_push(mov, off, u3k(x));
      BURN();

    do_lil1:
      x = 1;
      goto lil_in;

    do_lilb:
      x = pog[ip_w++];
      goto lil_in;

    do_lils:
      x = _n_resh(pog, &ip_w);
      goto lil_in;

    do_libl:
      x = u3k(pog_u->lit_u.non[pog[ip_w++]]);
      goto lil_in;

    do_lisl:
      x = u3k(pog_u->lit_u.non[_n_resh(pog, &ip_w)]);
      goto lil_in;

    do_lil0:
      x = 0;
    lil_in:
      top = _n_peek(off);
      u3z(*top);
      *top = x;
      BURN();

    do_noct:                // [fol bus]
      o = _n_pep(mov, off); // [bus]
      goto nock_out;

    do_nolk:                // [fol bus]
      o = _n_pep(mov, off); // [bus]
      goto nock_in;

    do_nock:                // [fol old bus]
      o = _n_pep(mov, off); // [old bus]
      _n_swap(mov, off);    // [bus old]
    nock_in:
      x          = _n_pep(mov, off);
      fam        = u3to(burnframe, u3R->cap_p) + off + mov;
      u3R->cap_p = u3of(burnframe, fam - off);
      fam->ip_w  = ip_w;
      fam->pog_u = pog_u;
      _n_push(mov, off, x);
    nock_out:
      resume = NULL;
      pog_u = _n_find(u3_nul, o);
      pog   = pog_u->byc_u.ops_y;
      ip_w  = 0;
#ifdef U3_CPU_DEBUG
    u3R->pro.nox_d += 1;
#endif
#ifdef VERBOSE_BYTECODE
      fprintf(stderr, "\r\nnock jump: %u\r\n", o);
      _n_print_byc(pog, ip_w);
#endif
      u3z(o);
      BURN();

    do_deep:
      top  = _n_peek(off);
      o    = *top;
      *top = u3du(o);
      u3z(o);
      BURN();

    do_bump:
      top  = _n_peek(off);
      *top = u3i_vint(*top);
      BURN();

    do_sam0:
      top = _n_peek(off);
      if ( *top == 0 ) {
        *top = c3y;
      }
      else {
        u3z(*top);
        *top = c3n;
      }
      BURN();

    do_sam1:
      top = _n_peek(off);
      if ( *top == 1 ) {
        *top = c3y;
      }
      else {
        u3z(*top);
        *top = c3n;
      }
      BURN();

    do_samb:
      top = _n_peek(off);
      if ( *top == pog[ip_w++] ) {
        *top = c3y;
      }
      else {
        u3z(*top);
        *top = c3n;
      }
      BURN();

    do_sams:
      top = _n_peek(off);
      if ( *top == _n_resh(pog, &ip_w) ) {
        *top = c3y;
      }
      else {
        u3z(*top);
        *top = c3n;
      }
      BURN();

    do_sans:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
      goto samn_in;
    do_sanb:
      x = pog_u->lit_u.non[pog[ip_w++]];
    samn_in:
      top  = _n_peek(off);
      o    = *top;
      *top = u3r_sing(o, x);
      u3z(o);
      BURN();

    do_same:
      x = _n_pep(mov, off);
      _n_swap(mov, off);
      goto same_in;

    do_salm:
      x = _n_pep(mov, off);
      goto same_in;

    same_in:
      top  = _n_peek(off);
      o    = *top;
      *top = u3r_sing(x, o);
      u3z(o);
      u3z(x);
      BURN();

    do_samc:
      top  = _n_peek(off);
      o    = *top;
      *top = u3r_sing(u3h(o), u3t(o));
      u3z(o);
      BURN();

    do_sbip:
      sip_w = pog[ip_w++];
      ip_w += sip_w;
      BURN();

    do_sips:
      sip_w = _n_resh(pog, &ip_w);
      ip_w += sip_w;
      BURN();

    do_swip:
      sip_w = _n_rewo(pog, &ip_w);
      ip_w += sip_w;
      BURN();

    do_swin:
      sip_w = _n_rewo(pog, &ip_w);
      goto skin_in;

    do_sins:
      sip_w = _n_resh(pog, &ip_w);
      goto skin_in;

    do_sbin:
      sip_w = pog[ip_w++];
    skin_in:
      x     = _n_pep(mov, off);
      if ( c3n == x ) {
        ip_w += sip_w;
      }
      else if ( c3y != x ) {
        u3m_bail(c3__exit);
        return u3_none;
      }
      BURN();

    do_kics:
      x = _n_resh(pog, &ip_w);
      goto kick_in;

    do_kicb:
      x = pog[ip_w++];
    kick_in:
      if ( resume && !x ) {
        _n_record_stack(resume, empty, mov, off, ip_w);
        resume = NULL;
      }
      sit_u = &(pog_u->cal_u.sit_u[x]);
      top   = _n_peek(off);
      o     = *top;
      *top = _n_kick(o, sit_u, FINAL_KICK());
      if ( u3_none == *top ) {
#if !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
        // A complete prefix returns to this instruction's caller directly.
        const u3n_prog* target = u3to(u3n_prog, sit_u->pog_p);
        if ( target->byc_u.ops_y[0] == PREF ) {
#ifndef U3_MEMORY_DEBUG
          c3_t keep;
          u3_weak value = _n_prefix_sample(target, pog_u, &ip_w, o, mov, off, &keep);
          if ( value != u3_none ) {
            u3z(o);
            if ( !keep ) {
              _n_pop(mov);
              top = _n_peek(off);
              u3z(*top);
            }
            *top = value;
            BURN();
          }
#endif
          *top = _n_prefix(target, o);
          BURN();
        }
#endif
        // A prefix records only this invocation's noun operands. Nested
        // interpreted calls own their frames until they return here.
        if ( resume ) {
          if ( _arm.state == _arm_recording && _arm.generation == resume->generation ) {
            *top = _n_burn(u3to(u3n_prog, sit_u->pog_p), o, mov, off, 1, NULL, NULL);
            BURN();
          }
          resume = NULL;
        }
        c3_y mode;
        if ( !in_arm && (mode = _n_arm_candidate(sit_u, pog_u, ip_w)) ) {
          *top = _n_arm_result(o, sit_u, mov, off, mode);
          BURN();
        }
        _n_pop(mov);

        fam         = u3to(burnframe, u3R->cap_p) + off + mov;
        u3R->cap_p  = u3of(burnframe, fam - off);
        fam->ip_w   = ip_w;
        fam->pog_u  = pog_u;

        pog_u = u3to(u3n_prog, sit_u->pog_p);
        pog   = pog_u->byc_u.ops_y;
        ip_w  = 0;
#ifdef U3_CPU_DEBUG
    u3R->pro.nox_d += 1;
#endif
#ifdef VERBOSE_BYTECODE
        fprintf(stderr, "\r\nhead kick jump: %u, sp: %p\r\n", u3r_at(sit_u->axe, cor), top);
        _n_print_byc(pog, ip_w);
#endif
        _n_push(mov, off, o);
      }
#ifdef VERBOSE_BYTECODE
      else {
        fprintf(stderr, "head jet\r\n");
      }
#endif
      BURN();

    do_tics:
      x = _n_resh(pog, &ip_w);
      if ( !x ) {
        sit_u = &pog_u->cal_u.sit_u[0];
        top = _n_peek(off);
        o = *top;
        *top = _n_kick(o, sit_u, FINAL_KICK());
        if ( *top != u3_none ) { BURN(); }
        if ( u3to(u3n_prog, sit_u->pog_p) == pog_u ) {
          u3n_arm_effect();
          o = _n_tail_batch(o, sit_u);
        }
        goto tick_resume;
      }
      goto tick_in;

    do_ticb:
      x = pog[ip_w++];
    tick_in:
      sit_u = &(pog_u->cal_u.sit_u[x]);
      top   = _n_peek(off);
      o     = *top;
      *top = _n_kick(o, sit_u, FINAL_KICK());
      if ( u3_none == *top ) {
      tick_resume:
        resume = NULL;
        *top  = o;
        pog_u = u3to(u3n_prog, sit_u->pog_p);
        pog   = pog_u->byc_u.ops_y;
        ip_w  = 0;
#ifdef U3_CPU_DEBUG
    u3R->pro.nox_d += 1;
#endif
#ifdef VERBOSE_BYTECODE
        fprintf(stderr, "\r\ntail kick jump: %u, sp: %p\r\n", u3x_at(sit_u->axe, o);, top);
        _n_print_byc(pog, ip_w);
#endif
      }
#ifdef VERBOSE_BYTECODE
      else {
        fprintf(stderr, "tail jet\r\n");
      }
#endif
      BURN();

    do_wils:                   // [gof ref]
      o = _n_pep(mov,off);     // [ref]
      top = _n_peek(off);
      goto wish_in;

    do_wish:                   // [gof bus ref]
      o = _n_pep(mov,off);     // [bus ref]
      top = _n_swap(mov, off); // [ref bus]
    wish_in:
      u3t_off(noc_o);
      x   = u3m_soft_esc(u3k(*top), u3k(o));
      u3t_on(noc_o);

      if ( c3n == u3du(x) ) {
        u3m_bail(u3nc(1, o));
        return u3_none;
      }
      else if ( c3n == u3du(u3t(x)) ) {
        u3t_push(u3nt(c3__hunk, *top, o));
        u3m_bail(c3__exit);
        return u3_none;
      }
      else {
        u3z(o);
        u3z(*top);
        *top = u3k(u3t(u3t(x)));
        u3z(x);
        BURN();
      }

    do_sush:
      x = _n_resh(pog, &ip_w);
      goto cush_in;

    do_bush:
      x = pog[ip_w++];
    cush_in:
      x = pog_u->lit_u.non[x];
      if ( c3y == u3du(x) ) {
        // The literal table owns the original hint [tag 1 clue].
        o = u3k(u3t(u3t(x)));
        x = u3h(x);
      }
      else {
        o = _n_pep(mov, off);
      }
      u3t_push_hint(x, o);
      BURN();

    do_drop:
      u3t_drop();
      BURN();

    do_heck:
      x = _n_pep(mov, off);
      if ( c3y == u3ud(x) ) {
        u3t_off(noc_o);
        u3t_heck(x);
        u3t_on(noc_o);
      }
      else {
        u3z(x);
      }
      BURN();

    do_slog:
      x = _n_pep(mov, off);
      if ( !(u3C.wag_h & u3o_quiet) ) {
        u3t_off(noc_o);
        u3t_slog(x);
        u3t_on(noc_o);
      }
      else {
        u3z(x);
      }
      BURN();


    do_sast:
      x   = _n_resh(pog, &ip_w);
      goto fast_in;

    do_bast:
      x   = pog[ip_w++];
      goto fast_in;

    do_salt:
      x   = _n_resh(pog, &ip_w);
      goto falt_in;
    do_balt:
      x   = pog[ip_w++];
    falt_in:                   // [pro clu]
      o   = _n_pep(mov, off);  // [clu]
      top = _n_peek(off);
      goto fast_out;

    fast_in:                   // [pro bus clu]
      o   = _n_pep(mov, off);  // [bus clu]
      top = _n_swap(mov, off); // [clu bus]
    fast_out:
      rit_u = &(pog_u->reg_u.rit_u[x]);
      u3t_off(noc_o);
      u3j_rite_mine(rit_u, *top, u3k(o));
      u3t_on(noc_o);
      *top = o;
      BURN();

    do_skis:
      x     = _n_resh(pog, &ip_w);
      goto skim_in;

    do_skib:
      x     = pog[ip_w++];
    skim_in:
      mem_u = &(pog_u->mem_u.sot_u[x]);
      top   = _n_peek(off);
      x     = u3k(*top);
      goto skim_out;

    do_slis:
      x     = _n_resh(pog, &ip_w);
      goto slim_in;

    do_slib:
      x     = pog[ip_w++];
    slim_in:
      mem_u = &(pog_u->mem_u.sot_u[x]);
      x     = _n_pep(mov, off);
    skim_out:
      x = _n_memo_key(mem_u, x);
      o = u3z_find(mem_u->cid, x);
      if ( u3_none == o ) {
        _n_push(mov, off, mem_u->cid);
        _n_push(mov, off, x);
        _n_push(mov, off, u3k(u3h(u3t(x))));
      }
      else {
        ip_w += mem_u->sip_l;
        _n_push(mov, off, o);
        u3z(x);
      }
      BURN();

    do_save:
      x   = _n_pep(mov, off);  // product
      o   = _n_pep(mov, off);  // key used by the lookup
      top = _n_peek(off);      // cache id
      // Persistent memos can only be saved outside a scry context.
      if ( (u3z_memo_toss == *top) ? (&(u3H->rod_u) != u3R)
                                     : (0 == u3R->ski.gul) ) {
        x = u3z_save_sole(*top, o, x);
      }
      else {
        u3z(o);
      }
      *top = x;
      BURN();

    do_case: {
      c3_w index = pog_u->lit_u.len_w - 1 - _n_rewo(pog, &ip_w);
      u3_atom table = pog_u->lit_u.non[index];
      const c3_h* words = (const c3_h*)((u3a_atom*)u3a_to_ptr(table))->buf_w;
      c3_h axis = words[0] & 0xffff, child = words[0] >> 16;
      if ( axis ) {
        u3_noun subject = *_n_peek(off);
        x = axis < 8 ? _n_proj_small(axis, subject) : _n_path3(axis, subject);
        if ( child ) {
          if ( c3n == u3du(x) ) {
            ip_w = words[2];
            BURN();
          }
          x = child == 2 ? u3h(x) : u3t(x);
        }
        ip_w = _n_case_target(words, x);
      }
      else {
        x = _n_pep(mov, off);
        ip_w = _n_case_target(words, x);
        u3z(x);
      }
      BURN();
    }

    do_hilb:
      x = pog[ip_w++];
      goto hilt_fore_in;

    do_hils:
      x = _n_resh(pog, &ip_w);
    hilt_fore_in:
      x   = u3k(pog_u->lit_u.non[x]);
      top = _n_peek(off);   // bus
      x   = _n_hilt_fore(x, *top, &o);
      _n_push(mov, off, o);
      _n_swap(mov, off);    // bus
      _n_push(mov, off, x); // shortcircuit if c3n
      BURN();

    do_hinb:
      x = pog[ip_w++];
      goto hint_fore_in;

    do_hins:
      x = _n_resh(pog, &ip_w);
    hint_fore_in:               //  [clu bus]
      x   = u3k(pog_u->lit_u.non[x]);
      o   = _n_pep(mov, off);   //  [bus]
      top = _n_peek(off);
      x   = _n_hint_fore(x, *top, &o);
      _n_push(mov, off, o);     //  [tok bus]
      _n_swap(mov, off);        //  [bus tok]
      _n_push(mov, off, x);     //  [kip bus tok]
      BURN();

    do_hilk:                    //  [pro bus tok]
      x   = _n_pep(mov, off);   //  [bus tok]
      _n_swap(mov, off);        //  [tok bus]
      o   = _n_pep(mov, off);   //  [bus]
      _n_push(mov, off, x);     //  [pro bus]
      _n_hilt_hind(o, x);
      BURN();

    do_hill:                    //  [pro tok]
      top = _n_swap(mov, off);  //  [tok pro]
      o   = _n_pep(mov, off);   //  [pro]
      top = _n_peek(off);
      _n_hilt_hind(o, *top);
      BURN();

    do_hink:                    //  [pro bus tok]
      x   = _n_pep(mov, off);   //  [bus tok]
      _n_swap(mov, off);        //  [tok bus]
      o   = _n_pep(mov, off);   //  [bus]
      _n_push(mov, off, x);     //  [pro bus]
      _n_hint_hind(o, x);
      BURN();

    do_hinl:                    //  [pro tok]
      top = _n_swap(mov, off);  //  [tok pro]
      o   = _n_pep(mov, off);   //  [pro]
      top = _n_peek(off);
      _n_hint_hind(o, *top);
      BURN();

    do_kuth:
      x    = _n_pep(mov, off);
      top  = _n_swap(mov, off);
      goto muth_in;
    do_muth:
      x    = _n_pep(mov, off);
      top  = _n_peek(off);
    muth_in:
      o    = *top;
      if ( c3y == u3a_is_mutable(u3R, o) ) {
        *top = _n_edit_unique(o, 2, x);
        BURN();
      }
      *top = u3nc(x, u3k(u3t(o)));
      u3z(o);
      BURN();

    do_kutt:
      x    = _n_pep(mov, off);
      top  = _n_swap(mov, off);
      goto mutt_in;
    do_mutt:
      x    = _n_pep(mov, off);
      top  = _n_peek(off);
    mutt_in:
      o    = *top;
      if ( c3y == u3a_is_mutable(u3R, o) ) {
        *top = _n_edit_unique(o, 3, x);
        BURN();
      }
      *top = u3nc(u3k(u3h(o)), x);
      u3z(o);
      BURN();

    do_aksm:
      x = _n_pep(mov, off);
      top = _n_swap(mov, off);
      goto args_in;
    do_asam:
      x = _n_pep(mov, off);
      top = _n_peek(off);
    args_in: {
      o = *top;
      u3_weak result = _n_args(pog_u, ip_w - 1, &ip_w, o, x, u3_none);
      if ( result != u3_none ) {
        *top = result;
        u3z(x); u3z(o);
        BURN();
      }
      goto musm_boxed;
    }
    do_kusm:
      x    = _n_pep(mov, off);
      top  = _n_swap(mov, off);
      goto musm_in;
    do_musm:
      x    = _n_pep(mov, off);
      top  = _n_peek(off);
    musm_in:
      o    = *top;
    musm_boxed:
      if ( c3y == u3a_is_mutable(u3R, o) ) {
        *top = _n_edit_unique(o, 6, x);
        BURN();
      }
      *top = u3nt(u3k(u3h(o)), x, u3k(u3t(u3t(o))));
      u3z(o);
      BURN();

    do_kitb:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto kut_in;

    do_kits:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
      goto kut_in;

    do_kuts:
      x = _n_resh(pog, &ip_w);
      goto kut_in;

    do_kutb:
      x = pog[ip_w++];
    kut_in:
      o   = _n_pep(mov, off);
      top = _n_swap(mov, off);
      goto edit_in;

    do_mitb:
      x = pog_u->lit_u.non[pog[ip_w++]];
      goto mut_in;

    do_mits:
      x = pog_u->lit_u.non[_n_resh(pog, &ip_w)];
      goto mut_in;

    do_muts:
      x = _n_resh(pog, &ip_w);
      goto mut_in;

    do_mutb:
      x = pog[ip_w++];
    mut_in:
      o = _n_pep(mov, off);
      top = _n_peek(off);
    edit_in:
      *top = u3i_edit(*top, x, o);
      BURN();
  }
}

#undef FINAL_KICK

/* _n_burn_out(): execute u3n_prog with bus as subject.
 */
static u3_noun
_n_burn_out(u3_noun bus, u3n_prog* pog_u, u3_cue_plan** plan)
{
  c3_ys mov, off;
  if ( c3y == u3a_is_north(u3R) ) {
    mov = -1;
    off = 0;
  }
  else {
    mov = 1;
    off = -1;
  }
  return _n_burn(pog_u, bus, mov, off, 0, plan, NULL);
}

/* u3n_burn(): execute u3n_prog with bus as subject.
 */
u3_noun
u3n_burn(u3p(u3n_prog) pog_p, u3_noun bus)
{
  u3_noun pro;
  u3t_on(noc_o);
#if defined(NOCK_FOLD) && !defined(VERBOSE_BYTECODE)
  const u3n_prog* arm = u3to(u3n_prog, pog_p);
  if ( arm->byc_u.entry_s >= 7 && arm->cal_u.len_w == 3 ) {
    pro = u3n_choice_try(bus, arm);
    if ( pro != u3_none ) {
      u3z(bus);
      u3t_off(noc_o);
      return pro;
    }
  }
#endif
  pro = _n_burn_out(bus, u3to(u3n_prog, pog_p), NULL);
  u3t_off(noc_o);
  return pro;
}

u3_noun
u3n_nock_return(u3_noun bus, u3_noun fol, u3_cue_plan** plan)
{
  u3t_on(noc_o);
  u3n_prog* pog_u = _n_find(u3_nul, fol);
  u3z(fol);
  u3_noun pro = _n_burn_out(bus, pog_u, plan);
  u3t_off(noc_o);
  return pro;
}

u3_noun
u3n_nock_on(u3_noun bus, u3_noun fol)
{
  return u3n_nock_return(bus, fol, NULL);
}

/* _cn_take_prog_dat(): take references from junior u3n_prog.
*/
static void
_cn_take_prog_dat(u3n_prog* dst_u, u3n_prog* src_u)
{
  c3_w i_w;

  for ( i_w = 0; i_w < src_u->lit_u.len_w; ++i_w ) {
    dst_u->lit_u.non[i_w] = u3a_take(src_u->lit_u.non[i_w]);
  }

  for ( i_w = 0; i_w < src_u->mem_u.len_w; ++i_w ) {
    u3n_memo* emo_u = &(src_u->mem_u.sot_u[i_w]);
    u3n_memo* ome_u = &(dst_u->mem_u.sot_u[i_w]);
    ome_u->sip_l    = emo_u->sip_l;
    ome_u->key      = u3a_take(emo_u->key);
    ome_u->cid      = emo_u->cid;
  }

  for ( i_w = 0; i_w < src_u->cal_u.len_w; ++i_w ) {
    u3j_site_take(&(dst_u->cal_u.sit_u[i_w]),
                  &(src_u->cal_u.sit_u[i_w]));
  }

  for ( i_w = 0; i_w < src_u->reg_u.len_w; ++i_w ) {
    u3j_rite_take(&(dst_u->reg_u.rit_u[i_w]),
                  &(src_u->reg_u.rit_u[i_w]));
  }
}

/*  _cn_take_prog_cb(): u3h_take_with cb for taking junior u3n_prog's.
*/
static u3p(u3n_prog)
_cn_take_prog_cb(c3_w pog_w)
{
  u3n_prog* pog_u = _cn_to_prog(pog_w);
  u3n_prog* gop_u;

  if ( c3y == pog_u->byc_u.own_o ) {
    c3_w pad_w = (8 - pog_u->byc_u.len_w % 8) % 8;
    gop_u = _n_prog_new(pog_u->byc_u.len_w,
                        pog_u->cal_u.len_w,
                        pog_u->reg_u.len_w,
                        pog_u->lit_u.len_w,
                        pog_u->mem_u.len_w);
    gop_u->byc_u.entry_s = pog_u->byc_u.entry_s;
    memcpy(gop_u->byc_u.ops_y, pog_u->byc_u.ops_y, pog_u->byc_u.len_w + pad_w);
  }
  else {
    gop_u = _n_prog_old(pog_u);
  }

  _cn_take_prog_dat(gop_u, pog_u);
  // _n_prog_take_dat(gop_u, pog_u, c3n);

  return _cn_of_prog(gop_u);
}

/* _cn_reap_prog_dat(): merge junior [src_u] into [dst_u], reading
**                      junior memory, writing only what changed.
**
**   a junior copy of a parent's program borrows its literals and
**   call-site nouns, so most fields are the same pointers; taking them
**   would gain references only to lose them again in the merge, and
**   storing an equal value still dirties a clean page.
*/
static void
_cn_reap_prog_dat(u3n_prog* dst_u, u3n_prog* src_u)
{
  c3_w i_w;

  for ( i_w = 0; i_w < src_u->lit_u.len_w; ++i_w ) {
    if ( dst_u->lit_u.non[i_w] != src_u->lit_u.non[i_w] ) {
      u3_noun lit = u3a_take(src_u->lit_u.non[i_w]);
      u3a_lose_later(dst_u->lit_u.non[i_w]);
      dst_u->lit_u.non[i_w] = lit;
    }
  }

  for ( i_w = 0; i_w < src_u->mem_u.len_w; ++i_w ) {
    u3n_memo* emo_u = &(dst_u->mem_u.sot_u[i_w]);
    u3n_memo* ome_u = &(src_u->mem_u.sot_u[i_w]);

    if ( emo_u->key != ome_u->key ) {
      u3_noun key = u3a_take(ome_u->key);
      u3a_lose_later(emo_u->key);
      emo_u->key = key;
    }

    if ( emo_u->sip_l != ome_u->sip_l ) emo_u->sip_l = ome_u->sip_l;
    if ( emo_u->cid   != ome_u->cid   ) emo_u->cid   = ome_u->cid;
  }

  for ( i_w = 0; i_w < src_u->cal_u.len_w; ++i_w ) {
    u3j_site_reap(&(dst_u->cal_u.sit_u[i_w]),
                  &(src_u->cal_u.sit_u[i_w]));
  }

  for ( i_w = 0; i_w < src_u->reg_u.len_w; ++i_w ) {
    u3j_rite_reap(&(dst_u->reg_u.rit_u[i_w]),
                  &(src_u->reg_u.rit_u[i_w]));
  }
}

/* _cn_prog_changed(): newly compiled programs move to the parent. In a
**                     borrowed program the literals and memo descriptors
**                     are fixed. Resolving a call site or registering a
**                     core installs a fink owned by this road. Battery
**                     and bytecode locks live on the road alone.
*/
static c3_t
_cn_prog_changed(const u3n_prog* pog_u)
{
  if ( c3y == pog_u->byc_u.own_o ) return 1;

  for ( c3_w i_w = 0; i_w < pog_u->cal_u.len_w; ++i_w ) {
    if ( c3y == pog_u->cal_u.sit_u[i_w].fon_o ) return 1;
  }
  for ( c3_w i_w = 0; i_w < pog_u->reg_u.len_w; ++i_w ) {
    if ( c3y == pog_u->reg_u.rit_u[i_w].own_o ) return 1;
  }
  return 0;
}

/*  _cn_reap_prog_cb(): u3h_walk_with cb for integrating junior u3n_prog's.
*/
static void
_cn_reap_prog_cb(u3_noun kev, void* wit)
{
  u3p(u3h_root) har_p = *(u3p(u3h_root)*)wit;
  u3_noun         key;
  c3_w          pog_w;
  u3_weak         got;
  u3_weak         yek = u3_none;
  u3x_cell(kev, &key, &pog_w);

  if ( !_cn_prog_changed(_cn_to_prog(pog_w)) ) return;

  //  a key can have left already, as a part of a key or a literal taken
  //  earlier in this walk (keys are deduplicated, see _n_find()): its mug
  //  slot holds the address of its copy, which is looked up in its place
  //
  //    a key that hasn't left is looked up as it is. parts of it can
  //    have left (its formula, say, with the product): the mug and
  //    equality allow for those (u3r_mug(), u3r_sing()).
  //
  if (  (c3y == u3a_is_junior(u3R, key))
     && (c3y == u3a_left(key)) )
  {
    yek = u3a_take(key);
    key = yek;
  }

  got = u3h_git(har_p, key);

  if ( u3_none != got ) {
    _cn_reap_prog_dat(_cn_to_prog(got), _cn_to_prog(pog_w));

    //  the copy is held by what took it first: this loses the count
    //  gained above, and frees nothing
    //
    if ( u3_none != yek ) {
      u3z(yek);
    }
  }
  else {
    u3p(u3n_prog) gop_p;

    if ( u3_none == yek ) {
      yek = u3a_take(key);
    }

    gop_p = _cn_take_prog_cb(pog_w);

    if ( har_p == u3H->rod_u.byc.har_p ) {
      u3e_Meter.bca_d++;
    }

    u3h_put(har_p, yek, gop_p);
    u3z(yek);
  }
}

/* _cn_meas_size(): bytes allocated for [pog_u], excluding padding.
*/
static c3_d
_cn_meas_size(u3n_prog* pog_u)
{
  return sizeof(u3n_prog)
       + pog_u->byc_u.len_w
       + (c3_d)sizeof(u3_noun)  * pog_u->lit_u.len_w
       + (c3_d)sizeof(u3n_memo) * pog_u->mem_u.len_w
       + (c3_d)sizeof(u3j_site) * pog_u->cal_u.len_w
       + (c3_d)sizeof(u3j_rite) * pog_u->reg_u.len_w;
}

typedef struct {
  c3_d num_d;
  c3_d byt_d;
  c3_d ded_d;
} _cn_meas_tab;

static void
_cn_meas_cb(u3_noun kev, void* ptr_v)
{
  _cn_meas_tab* tab_u = ptr_v;
  u3_noun       fol   = u3t(u3h(kev));

  tab_u->num_d++;
  tab_u->byt_d += _cn_meas_size(_cn_to_prog(u3t(kev)));

  //  the key's formula is held by nothing but the key
  //
  if ( (c3n == u3a_is_cat(fol)) && (1 == u3a_use(fol)) ) {
    tab_u->ded_d++;
  }
}

/* u3n_meas(): the home road's programs: count, bytes, those whose
**             formula only their key holds, and those looked up since
**             the last call.
*/
void
u3n_meas(c3_d* num_d, c3_d* byt_d, c3_d* ded_d, c3_d* use_d)
{
  _cn_meas_tab tab_u = {0};

  u3h_walk_with(u3H->rod_u.byc.har_p, _cn_meas_cb, &tab_u);

  *num_d = tab_u.num_d;
  *byt_d = tab_u.byt_d;
  *ded_d = tab_u.ded_d;
  *use_d = 0;

  if ( _cn_meas_u.ini_t ) {
    *use_d = _cn_used_size(&_cn_meas_u.use_u);
    _cn_used_clear(&_cn_meas_u.use_u);
  }
}

/* u3n_reap(): promote junior bytecode state [har_p], in place.
**
**   call after u3m_fall(), while the junior heap is still intact, with
**   the parent's [kid_p] still set (see u3m_love()): keys are compared
**   against the parent's, and unifying equality must not repoint a
**   parent noun into junior memory. the junior table is discarded with
**   the junior heap.
*/
void
u3n_reap(u3p(u3h_root) har_p)
{
  u3n_arm_reset();
  u3h_walk_with(har_p, _cn_reap_prog_cb, &u3R->byc.har_p);
}

/* _n_ream(): ream program call sites
*/
void
_n_ream(u3_noun kev)
{
  u3n_prog* pog_u = _cn_to_prog(u3t(kev));

  c3_w pad_w = (8 - pog_u->byc_u.len_w % 8) % 8;
  c3_w pod_w = pog_u->lit_u.len_w % 2;
  c3_w ped_w = pog_u->mem_u.len_w % 2;
  // fix up pointers for loom portability
  pog_u->byc_u.ops_y = (c3_y*) _n_prog_dat(pog_u);
  pog_u->lit_u.non   = (u3_noun*) (pog_u->byc_u.ops_y + pog_u->byc_u.len_w + pad_w);
  pog_u->mem_u.sot_u = (u3n_memo*) (pog_u->lit_u.non + pog_u->lit_u.len_w + pod_w);
  pog_u->cal_u.sit_u = (u3j_site*) (pog_u->mem_u.sot_u + pog_u->mem_u.len_w + ped_w);
  pog_u->reg_u.rit_u = (u3j_rite*) (pog_u->cal_u.sit_u + pog_u->cal_u.len_w);

  for ( c3_w i_w = 0; i_w < pog_u->cal_u.len_w; ++i_w ) {
    u3j_site_ream(&(pog_u->cal_u.sit_u[i_w]));
  }
  u3_noun fol = u3t(u3h(kev));
#if defined(NOCK_FOLD) && !defined(VERBOSE_BYTECODE)
  // A saved entry names its plan in the literal pool. Authenticate the
  // formula before enabling it on this road.
  c3_s entry = pog_u->byc_u.entry_s;
  if ( pog_u->cal_u.len_w > 8 && entry >= 2 && (c3_w)(entry - 2) < pog_u->lit_u.len_w ) {
    u3_weak plan = _n_reject_plan(fol);
    if ( plan != u3_none ) {
      c3_o same = u3r_sing(plan, pog_u->lit_u.non[entry - 2]);
      u3z(plan);
      if ( same == c3y ) return;
    }
  }
#endif
  _n_prog_entry(pog_u, fol);
}

/* u3n_ream(): refresh after restoring from checkpoint.
*/
void
u3n_ream()
{
  u3n_arm_reset();
  u3_assert(u3R == &(u3H->rod_u));
  u3h_walk(u3R->byc.har_p, _n_ream);
}

/* _n_prog_mark(): mark program for gc.
*/
static c3_w
_n_prog_mark(u3n_prog* pog_u)
{
  c3_w i_w, tot_w = u3a_mark_mptr(pog_u);

  for ( i_w = 0; i_w < pog_u->lit_u.len_w; ++i_w ) {
    tot_w += u3a_mark_noun(pog_u->lit_u.non[i_w]);
  }

  for ( i_w = 0; i_w < pog_u->mem_u.len_w; ++i_w ) {
    tot_w += u3a_mark_noun(pog_u->mem_u.sot_u[i_w].key);
  }

  for ( i_w = 0; i_w < pog_u->cal_u.len_w; ++i_w ) {
    tot_w += u3j_site_mark(&(pog_u->cal_u.sit_u[i_w]));
  }

  for ( i_w = 0; i_w < pog_u->reg_u.len_w; ++i_w ) {
    tot_w += u3j_rite_mark(&(pog_u->reg_u.rit_u[i_w]));
  }

  return tot_w;
}

/* _n_bam(): u3h_walk_with helper for u3n_mark
 */
static void
_n_bam(u3_noun kev, void* dat)
{
  u3n_prog* pog = _cn_to_prog(u3t(kev));
  c3_w*   bam_w = dat;
  *bam_w += _n_prog_mark(pog);
}

/* u3n_mark(): mark the bytecode cache for gc.
 */
u3m_quac*
u3n_mark()
{
  u3m_quac** qua_u = c3_malloc(sizeof(*qua_u) * 3);

  qua_u[0] = c3_calloc(sizeof(*qua_u[0]));
  qua_u[0]->nam_c = strdup("bytecode programs");

  u3p(u3h_root) har_p = u3R->byc.har_p;
  u3h_walk_with(har_p, _n_bam, &qua_u[0]->siz_w);
  qua_u[0]->siz_w = qua_u[0]->siz_w * sizeof(c3_w);

  qua_u[1] = c3_calloc(sizeof(*qua_u[1]));
  qua_u[1]->nam_c = strdup("bytecode cache");
  {
    u3h_mass mas_u = {0};
    u3h_mark(har_p, &mas_u);

    u3m_quac** mua_u = c3_malloc(sizeof(*mua_u) * 5);

    mua_u[0] = c3_calloc(sizeof(*mua_u[0]));
    mua_u[0]->nam_c = strdup("keys");
    mua_u[0]->siz_w = mas_u.key_w * sizeof(c3_w);

    mua_u[1] = c3_calloc(sizeof(*mua_u[1]));
    mua_u[1]->nam_c = strdup("vals");
    mua_u[1]->siz_w = mas_u.val_w * sizeof(c3_w);

    mua_u[2] = c3_calloc(sizeof(*mua_u[2]));
    mua_u[2]->nam_c = strdup("pairs");
    mua_u[2]->siz_w = mas_u.kev_w * sizeof(c3_w);

    mua_u[3] = c3_calloc(sizeof(*mua_u[3]));
    mua_u[3]->nam_c = strdup("nodes");
    mua_u[3]->siz_w = mas_u.nod_w * sizeof(c3_w);

    mua_u[4] = NULL;

    qua_u[1]->qua_u = mua_u;
    qua_u[1]->siz_w = (mas_u.key_w + mas_u.val_w + mas_u.kev_w + mas_u.nod_w) * sizeof(c3_w);
  }

  qua_u[2] = NULL;

  u3m_quac* tot_u = c3_malloc(sizeof(*tot_u));
  tot_u->nam_c = strdup("total nock stuff");
  tot_u->siz_w = qua_u[0]->siz_w + qua_u[1]->siz_w;
  tot_u->qua_u = qua_u;

  return tot_u;
}

/* u3n_reclaim(): clear ad-hoc persistent caches to reclaim memory.
*/
void
u3n_reclaim(void)
{
  //  clear the bytecode cache
  //
  //    We can't just u3h_free() -- the value is a post to a u3n_prog.
  //    Note that the hank cache *must* also be freed (in u3j_reclaim())
  //
  u3n_free();
  u3R->byc.har_p = u3h_new();
}

/* u3n_rewrite_compact(): rewrite the bytecode cache for compaction.
 *
 * NB: u3R->byc.har_p *must* be cleared (currently via u3n_reclaim above),
 * since it contains things that look like nouns but aren't.
 * Specifically, it contains "cells" where the tail is a
 * pointer to a u3a_malloc'ed block that contains loom pointers.
 *
 * You should be able to walk this with u3h_walk and rewrite the
 * pointers, but you need to be careful to handle that u3a_malloc
 * pointers can't be turned into a box by stepping back two words. You
 * must step back one word to get the padding, step then step back that
 * many more words (plus one?).
 */
void
u3n_rewrite_compact()
{
  u3h_relocate(&(u3R->byc.har_p));
}


/* _n_feb(): u3h_walk helper for u3n_free
 */
static void
_n_feb(u3_noun kev)
{
  _cn_prog_free(_cn_to_prog(u3t(kev)));
}

/* u3n_free(): free bytecode cache
 */
void
u3n_free()
{
  if ( u3R->par_p ) ((u3a_child_road*)u3R)->gates_valid = 0;
  u3p(u3h_root) har_p = u3R->byc.har_p;
  u3h_walk(har_p, _n_feb);
  u3h_free(har_p);
}

/* u3n_kick_on(): fire `gat` without changing the sample.
*/
u3_noun
u3n_kick_on(u3_noun gat)
{
  return u3j_kink(gat, 2);
}

c3_w exc_w;

/* u3n_slam_on(): produce (gat sam).
*/
u3_noun
u3n_slam_on(u3_noun gat, u3_noun sam)
{
  u3_noun cor = u3nc(u3k(u3h(gat)), u3nc(sam, u3k(u3t(u3t(gat)))));

#if 0
  if ( &u3H->rod_u == u3R ) {
    if ( exc_w == 1 ) {
      u3_assert(0);
    }
    exc_w++;
  }
#endif
  u3z(gat);
  return u3n_kick_on(cor);
}

/* u3n_nock_et(): produce .*(bus fol), as ++toon, in namespace.
*/
u3_noun
u3n_nock_et(u3_noun gul, u3_noun bus, u3_noun fol)
{
  return u3m_soft_run(gul, u3n_nock_on, bus, fol);
}

/* u3n_slam_et(): produce (gat sam), as ++toon, in namespace.
*/
u3_noun
u3n_slam_et(u3_noun gul, u3_noun gat, u3_noun sam)
{
  return u3m_soft_run(gul, u3n_slam_on, gat, sam);
}

/* u3n_nock_an(): as nock_et(), but with the scry handler that always blocks.
*/
u3_noun
u3n_nock_an(u3_noun bus, u3_noun fol)
{
  u3_noun gul = u3nt(u3nc(1, 0), u3nc(0, 0), 0);  //  |~(^ ~)
  return u3n_nock_et(gul, bus, fol);
}


