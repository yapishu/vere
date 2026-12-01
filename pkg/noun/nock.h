/// @file

#ifndef U3_NOCK_H
#define U3_NOCK_H

#include <stdio.h>

#include "c3/c3.h"
#include "jets.h"
#include "types.h"
#include "zave.h"

  /** Data structures.
  ***
  **/

  /* u3n_memo: %memo hint space
   */
  typedef struct {
    c3_h    sip_l;
    u3_noun key;
    u3z_cid cid;
  } u3n_memo;

  /* u3n_prog: program compiled from nock
   */
  typedef struct _u3n_prog {
    struct {
      c3_o      own_o;                // program owns ops_y?
      c3_s      entry_s;              // entry specialization, interpreted by call-site count
      c3_h      len_w;                // length of bytecode (bytes)
      c3_y*     ops_y;                // actual array of bytes
    } byc_u;                          // bytecode
    struct {
      c3_h      len_w;                // number of literals
      u3_noun*  non;                  // array of literals
    } lit_u;                          // literals
    struct {
      c3_h      len_w;                // number of memo slots
      u3n_memo* sot_u;                // array of memo slots
    } mem_u;                          // memo slot data
    struct {
      c3_h      len_w;                // number of calls sites
      u3j_site* sit_u;                // array of sites
    } cal_u;                          // call site data
    struct {
      c3_h      len_w;                // number of registration sites
      u3j_rite* rit_u;                // array of sites
    } reg_u;                          // registration site data
  } u3n_prog;

  /**  Functions.
  **/
    /* u3n_meas(): the home road's programs: count, bytes, those whose
    **             formula only their key holds, and those looked up since
    **             the last call (measurement).
    */
      void
      u3n_meas(c3_d* num_d, c3_d* byt_d, c3_d* ded_d, c3_d* use_d);

    /* u3n_nock_on(): produce .*(bus fol).
    */
      u3_noun
      u3n_nock_on(u3_noun bus, u3_noun fol);

    /* u3n_nock_return(): run a protected call with a parent to receive its
    ** final product. A terminal cue may leave its constructors in [plan].
    */
      u3_noun
      u3n_nock_return(u3_noun bus, u3_noun fol, u3_cue_plan** plan);

    /* u3n_find(): return prog for given formula,
     *             split by key (u3_nul for none). RETAIN.
     */
      u3p(u3n_prog)
      u3n_find(u3_noun key, u3_noun fol);

    /* Two-state fold recognition and evaluation. Both borrow their inputs. */
      c3_t u3n_is_fold(u3_noun fol);
      u3_weak u3n_fold_try(u3_noun cor, const u3n_prog* arm);

    /* Recognize a block map and try its program on the corresponding core. */
      c3_t u3n_is_block_map(u3_noun fol, const u3j_site* sites);
      u3_weak u3n_blocks_try(u3_noun cor, const u3n_prog* prog);

    /* Bytes outside [first, end) keep their value. A verified shift
     * also gives the result inside the interval.
     */
      typedef struct { c3_i first, end, shift; } u3n_byte_range;
      typedef enum { u3n_range_none, u3n_range_outside, u3n_range_shift } u3n_range_kind;
      c3_t u3n_byte_singletons(const u3j_site* site, u3a_byte_set* set);
      c3_t u3n_byte_set_valid(const u3j_site* site, const u3a_byte_set* set);
      u3n_range_kind u3n_gate_range(const u3j_site* site, u3n_byte_range* range);

      static inline c3_i
      u3n_map_byte(u3n_byte_range range, c3_i byte)
      {
        return range.first <= byte && byte < range.end ? byte + range.shift : byte;
      }
      u3_weak u3n_literal_driver(u3_noun context, const u3j_site* make,
                                 const u3j_site* call, u3_funk worker);

    /* Concatenate the pieces of a resolved tree-to-list fold. */
      c3_s u3n_flat_entry(u3_noun fol, const u3n_prog* prog);
      u3_weak u3n_flat_try(u3_noun cor, const u3n_prog* prog);

    /* Consume a bounded span with its resolved character rule. */
      c3_s u3n_span_library(u3_noun fol, const u3j_site* sites);
      u3_weak u3n_span_try(u3_noun cor, const u3n_prog* prog, c3_t recursive);

    /* Construct the list of a resolved decrement-and-cons loop. */
      c3_t u3n_is_repeat(u3_noun fol, const u3j_site* sites);
      u3_weak u3n_repeat_try(u3_noun cor, const u3n_prog* prog);

    /* Ordered parser choices store their constructor axis in three-site programs. */
      c3_s u3n_choice_axis(u3_noun fol, const u3j_site* sites);
      const u3n_prog* u3n_choice_program(u3_noun battery);
      c3_t u3n_choice_after_miss(u3_noun rule, const u3n_prog* outer);
      u3_weak u3n_choice_try(u3_noun cor, const u3n_prog* prog);

    /* Scan a resolved five-site byte window loop. Retains its core. */
      c3_s u3n_window_limit(u3_noun fol);
      u3_weak u3n_window_try(u3_noun cor, const u3n_prog* arm);

    /* Field axis of a resolved numeric comparison, or zero. */
      c3_w u3n_sort_field(const u3j_site* cmp, c3_t* descending, c3_t* inclusive);

    /* Filter by a resolved prefix comparison. Both inputs are retained. */
      u3_weak u3n_skim_prefix(const u3j_site* filter, u3_noun list);

    /* Pack a verified power-of-two digit fold after the first reduction. */
      u3_weak u3n_fold_digits(const u3j_site* reducer, u3_noun prefix, u3_noun digits);

    /* u3n_burn(): execute u3n_prog with bus as subject.
     */
      u3_noun
      u3n_burn(u3p(u3n_prog) pog_p, u3_noun bus);

    /* u3n_slam_on(): produce (gat sam).
    */
      u3_noun
      u3n_slam_on(u3_noun gat, u3_noun sam);

    /* u3n_kick_on(): fire `gat` without changing the sample.
    */
      u3_noun
      u3n_kick_on(u3_noun gat);

    /* u3n_nock_in(): produce .*(bus fol), as ++toon, in namespace.
    */
      u3_noun
      u3n_nock_in(u3_noun fly, u3_noun bus, u3_noun fol);

    /* u3n_nock_it(): produce .*(bus fol), as ++toon, in namespace.
    */
      u3_noun
      u3n_nock_it(u3_noun sea, u3_noun bus, u3_noun fol);

    /* u3n_nock_et(): produce .*(bus fol), as ++toon, in namespace.
    */
      u3_noun
      u3n_nock_et(u3_noun gul, u3_noun bus, u3_noun fol);

    /* u3n_slam_in(): produce (gat sam), as ++toon, in namespace.
    */
      u3_noun
      u3n_slam_in(u3_noun fly, u3_noun gat, u3_noun sam);

    /* u3n_slam_it(): produce (gat sam), as ++toon, in namespace.
    */
      u3_noun
      u3n_slam_it(u3_noun sea, u3_noun gat, u3_noun sam);

    /* u3n_slam_et(): produce (gat sam), as ++toon, in namespace.
    */
      u3_noun
      u3n_slam_it(u3_noun gul, u3_noun gat, u3_noun sam);

    /* u3n_nock_an(): as slam_in(), but with empty fly.
    */
      u3_noun
      u3n_nock_an(u3_noun bus, u3_noun fol);

    /* Interpreted arm memo. Watch the sites read by a candidate, and
    ** invalidate reuse when one changes. Native calls disqualify the
    ** current evaluation. Road and registry changes discard all watches.
    */
      void u3n_arm_watch(const void* site);
      void u3n_arm_change(const void* site);
      void u3n_arm_effect(void);
      void u3n_arm_reset(void);

    /* u3n_reap(): promote junior bytecode state [har_p], in place.
    **             call after u3m_fall(), before the junior heap is dropped.
     */
      void
      u3n_reap(u3p(u3h_root) har_p);

    /* u3n_mark(): mark bytecode cache.
     */
      u3m_quac*
      u3n_mark();

    /* u3n_reclaim(): clear ad-hoc persistent caches to reclaim memory.
    */
      void
      u3n_reclaim(void);

    /* u3n_rewrite_compact(): rewrite bytecode cache for compaction.
     */
      void
      u3n_rewrite_compact(void);

    /* u3n_free(): free bytecode cache.
     */
      void
      u3n_free(void);

    /* u3n_ream(): refresh after restoring from checkpoint.
    */
      void
      u3n_ream(void);

#endif /* ifndef U3_NOCK_H */
