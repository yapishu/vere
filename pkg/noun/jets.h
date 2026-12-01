/// @file

#ifndef U3_JETS_H
#define U3_JETS_H

/* List sharing uses the prepared sample entry for each callback. */

#include "allocate.h"
#include "c3/c3.h"
#include "types.h"

  /** Noun semantics.
  **/
#if 0
+=  location    $:  pattern=(each static dynamic)
                    name=term
                    hooks=(map term axis)
                ==
+=  static      (each payload=* parent=location)
+=  dynamic     [where=axis parent=location]
::
+=  registry    [roots=(map * location) parents=(list parent)]
+=  parent      (pair axis (map location location))
::
+=  activation  $:  hot-index=@ud
                    drivers=(map axis @ud)
                    label=path
                    jit=* :: FIXME: should probably be (map battery *)
                          :: since there can be multiple batteries per location
                ==
+=  hot-info    $:  reg=registry
                    hot-index=@ud
                    drivers=(map axis @ud)
                    label=path
                ==
+=  bash        @  :: battery hash (sha-256 based)
::
+=  hot         (map bash hot-info)
+=  cold        (map battery=^ (pair bash registry))
+=  warm        (map location activation)
#endif

  /** Data structures.
  ***
  *** All of these are transient structures allocated with malloc.
  **/
    typedef enum {
      u3j_args_pair, u3j_args_atoms, u3j_args_sample, u3j_args_context
    } u3j_args;

    typedef struct _u3j_worker {
      u3_noun (*wrap)(u3_noun);
      u3_noun (*call)(u3_noun, u3_noun);
      u3j_args args;
    } u3j_worker;

    /* u3j_harm: jet arm.
    */
      typedef struct _u3j_harm {
        c3_c*             fcs_c;               //  `.axe` or name
        u3_noun           (*fun_f)(u3_noun);   //  compute or 0 / semitransfer
        // c3_o           (*val_f)(u3_noun);   //  validate or 0 / retain
        c3_o              ice;                 //  perfect (don't test)
        c3_o              tot;                 //  total (never punts)
        c3_o              liv;                 //  live (enabled)
        c3_l              axe_l;               //  computed/discovered axis
        struct _u3j_core* cop_u;               //  containing core
        const u3j_worker* worker;              //  total worker on borrowed arguments
      } u3j_harm;

    /* u3j_hood: hook description.
     */
      typedef struct _u3j_hood {
        c3_c*             nam_c;               //  hook name
        c3_l              axe_l;               //  hook axis (XX: direct)
        c3_o              kic_o;               //  hook is kick (vs. fragment)
        c3_l              sax_l;               //  hook subject axis (XX: direct)
      } u3j_hood;

    /* u3j_core: driver definition.
    */
      typedef struct _u3j_core {
        c3_c*             cos_c;        //  control string
        c3_l              axe_l;        //  axis to parent
        struct _u3j_harm* arm_u;        //  blank-terminated static list
        struct _u3j_core* dev_u;        //  blank-terminated static list
        c3_c**            bas_u;        //  blank-terminated static list
        struct _u3j_hood* huc_u;        //  blank-terminated static list
        struct _u3j_core* par_u;        //  dynamic parent pointer
        c3_l              jax_l;        //  index in global dashboard
      } u3j_core;

    /* u3j_dash, u3_Dash, u3D: jet dashboard singleton
    */
      typedef struct _u3j_dash {
        u3j_core*     dev_u;            //  null-terminated static list
        c3_l          len_l;            //  dynamic array length
        c3_l          all_l;            //  allocated length
        u3j_core*     ray_u;            //  dynamic array by axis
      } u3j_dash;

    /* u3j_fist: a single step in a fine check.
    */
      typedef struct {
        u3_noun bat;                  //  battery
        u3_noun pax;                  //  parent axis
      } u3j_fist;

    /* u3j_fink: (fine check) enough data to verify a located core.
    */
      typedef struct {
        c3_w    len_w;                //  number of fists
        u3_noun sat;                  //  static noun at end of check
        u3j_fist fis_u[];             //  fists
      } u3j_fink;

    /* u3j_rite: site of a %fast, used to skip re-mining.
    */
      typedef struct {
        c3_o          own_o;          //  rite owns fink?
        u3_weak       clu;            //  cached product of clue formula
        u3p(u3j_fink) fin_p;          //  fine check
      } u3j_rite;

    /* u3j_site: site of a kick (nock 9), used to cache call target.
    */
      struct _u3n_prog;
      typedef struct {
        u3p(struct _u3n_prog) pog_p;  //  program for formula
        u3_noun       axe;            //  axis
        u3_weak       bat;            //  battery (for verification)
        u3_weak       bas;            //  hash of battery (for hot find)
        u3_weak       loc;            //  location (for reaming)
        c3_o          jet_o;          //  have jet driver?
        c3_o          fon_o;          //  site owns fink?
        c3_y          sample_y;       //  entry selected by gate preparation
        union {
          u3_weak     lab;            //  label for a located site
          c3_w        sample_field;   //  selector for an unregistered constructor
        };
        u3j_core*     cop_u;          //  jet core
        u3j_harm*     ham_u;          //  jet arm
        union {
          u3p(u3j_fink) fin_p;        //  ordinary call site
          c3_w          sample_axis;  //  prepared slot on the sample
          u3p(struct _u3n_prog) sample_p; //  prepared program on the sample
          u3_noun        sample_context; // constructor recipe or sole fixed sibling
          u3_noun        sample_core;  //  private core for a prepared jet
        };
      } u3j_site;

      /* A literal prefix constructs a gate whose caller supplies its sample. */
      typedef struct {
        const struct _u3n_prog* prefix;
        const u3j_site*         site;
        u3_noun                 sample;
      } u3j_prefix_call;

      /* u3j_hank: cached hook information.
       */
      typedef struct {
        u3_weak  hax;                     //  axis of hooked inner core
        u3j_site sit_u;                   //  call-site data
      } u3j_hank;

  /** Globals.
  **/
    /* u3_Dash: jet dashboard.
    */
      extern u3j_dash u3j_Dash;
#     define u3D u3j_Dash

    /**  Functions.
    **/
      /* u3j_boot(): initialize jet system.
      */
        c3_w
        u3j_boot(c3_o nuu_o);

      /* u3j_clear(): clear jet table to re-register.
      */
        void
        u3j_clear(void);

      /* u3j_cook():
      **
      **   Execute hook from core, call site cached by arbitrary c string
      */
        u3_noun
        u3j_cook(const c3_c* key_c,
                 u3_noun     cor,
                 const c3_c* tam_c);

      /* u3j_hook():
      **
      **   Execute hook from core.
      */
        u3_noun
        u3j_hook(u3_noun     cor,
                 const c3_c* tam_c);

      /* u3j_soft():
      **
      **   Execute hook from core, without jet.
      */
        u3_noun
        u3j_soft(u3_noun     cor,
                 const c3_c* tam_c);

      /* u3j_kick(): try to kick by jet.  If no kick, produce u3_none.
      **
      ** `axe` is RETAINED by the caller; `cor` is RETAINED iff there
      ** is no kick, TRANSFERRED if one.
      */
        u3_weak
        u3j_kick(u3_noun cor, u3_noun axe);

      /* u3j_kink(): kick either by jet or by nock.
      */
        u3_noun
        u3j_kink(u3_noun cor,
                   u3_noun axe);

      /* u3j_mine(): register core for jets.
      */
        void
        u3j_mine(u3_noun clu,
                   u3_noun cor);

      /* u3j_prune(): drop cold-state registrations of unreachable
      **              batteries, producing how many were dropped. if
      **              non-null, [tot_w] gets how many were registered
      **              and [dea_w] how many were unreachable (the rest
      **              of those were kept as parents of kept ones).
      */
        c3_w
        u3j_prune(c3_w* tot_w, c3_w* dea_w);

      /* u3j_ream(): refresh after restoring from checkpoint.
      */
        void
        u3j_ream(void);

      /* u3j_stay(): extract cold state
      */
        u3_noun
        u3j_stay(void);

      /* u3j_load(): inject cold state
      */
        void
        u3j_load(u3_noun rel);

      /* u3j_reap(): promote jet state.
      */
        void
        u3j_reap(u3a_jets jed_u);

      /* u3j_take(): copy junior jet state.
      */
        u3a_jets
        u3j_take(u3a_jets jed_u);

      /* Register a core with both clue and core retained by the caller. */
        void
        u3j_rite_mine_keep(u3j_rite* rit_u, u3_noun clu, u3_noun cor);

      /* u3j_rite_mine(): mine cor with clu, using u3j_rite for caching
      */
        void
        u3j_rite_mine(u3j_rite* rit_u, u3_noun clu, u3_noun cor);

      /* u3j_rite_take(): copy junior rite references from src_u to dst_u.
      */
        void
        u3j_rite_take(u3j_rite* dst_u, u3j_rite* src_u);

      /* u3j_site_take(): copy junior site references.
      */
        void
        u3j_site_take(u3j_site* dst_u, u3j_site* src_u);

      /* u3j_site_merge(): copy site references from src_u to dst_u,
      **                   losing old references
      */
        void
        u3j_site_merge(u3j_site* dst_u, u3j_site* src_u);

      /* u3j_rite_reap(): merge junior rite [src_u] into [dst_u],
      **                  reading junior memory, writing only what changed.
      */
        void
        u3j_rite_reap(u3j_rite* dst_u, u3j_rite* src_u);

      /* u3j_site_reap(): merge junior site [src_u] into [dst_u],
      **                  reading junior memory, writing only what changed.
      */
        void
        u3j_site_reap(u3j_site* dst_u, u3j_site* src_u);

      /* u3j_site_ream(): refresh u3j_site after restoring from checkpoint
      */
        void
        u3j_site_ream(u3j_site* sit_u);

      c3_t u3j_battery_unregistered(u3_noun bat);

      c3_o
      u3j_site_unregistered(const u3j_site* site);

      c3_o
      u3j_site_disjoint(const u3j_site* site);

      /* u3j_site_cue_return(): try a registered, trusted cue at a hot site.
      ** Returns the senior source atom on success, retaining cor on a miss.
      */
        u3_weak
        u3j_site_cue_return(u3_noun cor, u3j_site* site, u3_cue_plan** plan);

      /* u3j_site_args(): call a hot worker with the new sample or its two fields.
      ** All arguments are borrowed. A miss returns u3_none.
      */
        u3_weak
        u3j_site_args(u3j_site* site, u3_noun gate, u3_noun a, u3_weak b);

      /* Check the registration and interpreted kick of a literal gate. RETAIN. */
        c3_t
        u3j_site_soft_prefix(u3_noun context, const u3j_prefix_call* gate);

      /* Call a worker with one or two unboxed literal gates. When tail is
      ** present, gate->sample and tail are the two sample fields. RETAIN.
      */
        u3_weak
        u3j_site_sample(u3_noun context, const u3j_prefix_call* gate,
                        const u3j_prefix_call* door, u3_weak tail);

      /* Battery of a gate built by a verified constructor, or u3_none. */
        u3_weak
        u3j_site_driver(u3_noun context, const u3j_site* make, const struct _u3n_prog* prefix,
                        const u3j_site* call, u3_funk worker);

      /* u3j_site_kick(): kick a core with a u3j_site cache.
       */
        u3_weak
        u3j_site_kick(u3_noun cor, u3j_site* sit_u);

      /* Does this gate currently select the given driver at axis 2? */
        c3_o
        u3j_gate_is(u3_noun cor, u3_noun (*fun_f)(u3_noun));

      /* Native driver independent of the sample in this registry generation. */
        const u3j_harm*
        u3j_gate_fixed_driver(u3_noun gate);
        c3_d
        u3j_registry_generation(void);

      /* Read a warm call with a complete [battery sample context] gate.
       * The child-road cache only returns targets independent of its sample.
       */
        const u3j_harm*
        u3j_site_gate_driver(const u3j_site* site, u3_noun gate);
        const struct _u3n_prog*
        u3j_gate_cached(u3_noun gate, const u3j_harm** driver);

      /* u3j_gate_prep(): prepare a locally cached gate to call repeatedly.
       */
        void
        u3j_gate_prep(u3j_site* sit_u, u3_noun cor);

      /* Prepare a gate for a caller retaining its live cursors across slams.
       * The full program for a constructor can be resolved on a punt. */
        void
        u3j_gate_prep_owned(u3j_site* site, u3_noun cor);

      /* Driver selected for a freshly prepared, trusted native gate. */
        const u3j_harm*
        u3j_gate_driver(const u3j_site* site);

      /* Does the prepared gate return its sample when given a cell? */
        c3_t
        u3j_gate_returns_pair(const u3j_site* site);

      /* Can this prepared gate run while borrowing interior noun pointers? */
        c3_o
        u3j_gate_read_only(const u3j_site* site);

      /* u3j_gate_pair(): slam a prepared gate with [a b]. Both are transferred. */
        u3_noun
        u3j_gate_pair(u3j_site* site, u3_noun a, u3_noun b);

      /* u3j_gate_slam(): slam a site prepared by u3j_gate_prep() with sample.
       */
        u3_noun
        u3j_gate_slam(u3j_site* sit_u, u3_noun sam);

      /* u3j_gate_lose(): clean up site prepared by u3j_gate_prep().
       */
        void
        u3j_gate_lose(u3j_site* sit_u);

      /* u3j_rite_mark(): mark u3j_rite for gc.
      */
        c3_w
        u3j_rite_mark(u3j_rite* rit_u);

      /* u3j_rite_lose(): lose references of u3j_rite (but do not free).
      */
        void
        u3j_rite_lose(u3j_rite* rit_u);

      /* u3j_site_lose(): lose references of u3j_site (but do not free).
      */
        void
        u3j_site_lose(u3j_site* sit_u);

      /* u3j_site_mark(): mark u3j_site for gc.
      */
        c3_w
        u3j_site_mark(u3j_site* sit_u);

      /* u3j_mark(): mark jet state for gc.
      */
        u3m_quac*
        u3j_mark();

      /* u3j_free(): free jet state.
      */
        void
        u3j_free(void);

      /* u3j_free_hank(): free an entry from the hank cache.
      */
        void
        u3j_free_hank(u3_noun kev);

      /* u3j_reclaim(): clear ad-hoc persistent caches to reclaim memory.
      */
        void
        u3j_reclaim(void);

      /* u3j_rewrite_compact(): rewrite jet state for compaction.
      */
        void
        u3j_rewrite_compact(void);

#endif /* ifndef U3_JETS_H */
