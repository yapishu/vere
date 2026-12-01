/// @file
/// Evaluate recognized folds over noun trees and lists.

#include "nock.h"

#include "noun.h"
#include "jets/w.h"

#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG)

// Recognize a tagged tree fold with a direct or curried binary merge.
// All fields are borrowed. The opaque arm can contain arbitrary Nock.
typedef struct {
  u3_noun leaf, branch, merge, base, outer, inner;
} _n_fold_plan;

static c3_t
_n_fold_slot(u3_noun fol, c3_w axis)
{
  u3_noun slot;
  return c3y == u3r_p(fol, 0, &slot) && slot == axis;
}

static c3_t
_n_fold_tag(u3_noun fol, u3_noun* tag)
{
  u3_noun left, right;
  return c3y == u3r_pq(fol, 5, &left, &right) &&
         c3y == u3r_p(left, 1, tag) && c3y == u3a_is_cat(*tag) &&
         _n_fold_slot(right, 12);
}

// [9 axis 10 [6 value] 0 subject]
static c3_t
_n_fold_call(u3_noun fol, u3_noun* axis, u3_noun* value, c3_w subject)
{
  u3_noun edit, patch, slot;
  return c3y == u3r_pq(fol, 9, axis, &edit) &&
         c3y == u3r_pq(edit, 10, &patch, &slot) && _n_fold_slot(slot, subject) &&
         c3y == u3r_p(patch, 6, value);
}

// Only literal source positions can be skipped on a proven path.
static u3_noun
_n_scan_body(u3_noun fol)
{
  u3_noun hint, clue, body;
  for ( c3_w i = 0; i < 8 && c3y == u3r_pq(fol, 11, &hint, &body) &&
        c3y == u3r_p(hint, c3__spot, &clue) && c3y == u3r_p(clue, 1, NULL); ++i ) {
    fol = body;
  }
  return fol;
}

// Bind a constructor, call the left parser with this nail, and edit the
// right parser with the same nail for the ordered-choice worker.
c3_s
u3n_choice_axis(u3_noun fol, const u3j_site* sites)
{
  u3_noun make, body, context, get, factory, lib, base, suffix;
  if ( c3n == u3r_pq(fol, 8, &make, &body) ||
       c3n == u3r_pq(make, 7, &context, &get) ||
       c3n == u3r_pq(_n_scan_body(get), 9, &factory, &lib) || sites[2].axe != factory ||
       c3n == u3r_p(context, 0, &base) || base < 7 || base > UINT16_MAX ||
       c3n == u3r_p(lib, 0, &suffix) || !suffix || suffix > UINT16_MAX ) return 0;

  u3_noun arm, args, left, right, pop, bind, pick, call, sample, patch, gate;
  if ( sites[0].axe != 2 || sites[1].axe != 2 ||
       !_n_fold_call(body, &arm, &args, 2) || arm != 2 ||
       c3n == u3r_cell(args, &left, &right) ||
       c3n == u3r_pq(left, 7, &pop, &bind) || !_n_fold_slot(pop, 3) ||
       c3n == u3r_pq(bind, 8, &pick, &call) || !_n_fold_slot(pick, 14) ||
       !_n_fold_call(call, &arm, &sample, 2) || arm != 2 || !_n_fold_slot(sample, 14) ||
       c3n == u3r_pq(right, 7, &pop, &call) || !_n_fold_slot(pop, 3) ||
       c3n == u3r_pq(call, 10, &patch, &gate) || !_n_fold_slot(gate, 30) ||
       c3n == u3r_p(patch, 6, &sample) || !_n_fold_slot(sample, 6) ) return 0;

  // Substituting a nail changes axis 6. The constructor must be under 7.
  u3_noun root = base;
  while ( root > 7 ) root >>= 1;
  c3_w depth = u3x_dep(suffix);
  if ( root != 7 || base > (UINT16_MAX >> depth) ) return 0;
  return (base << depth) | (suffix ^ ((c3_w)1 << depth));
}

static c3_t
_n_fold_recur(u3_noun kick, c3_w child)
{
  u3_noun axis, value;
  return _n_fold_call(kick, &axis, &value, 1) && axis == 2 && _n_fold_slot(value, child);
}

static c3_t
_n_fold_child(u3_noun fol, c3_w child)
{
  u3_noun pop, kick;
  return c3y == u3r_pq(fol, 7, &pop, &kick) && _n_fold_slot(pop, 3) &&
         _n_fold_recur(kick, child);
}

static c3_t
_n_fold_read(u3_noun fol, _n_fold_plan* plan)
{
  u3_noun test, yes, no, excluded, hint, test2, body, first, right, make, left;
  u3_noun init, arg, axis, slot;
  if ( c3n == u3r_pqr(fol, 6, &test, &yes, &no) || !_n_fold_tag(test, &excluded) ) return 0;
  if ( _n_fold_slot(yes, 13) ) {
    plan->leaf = excluded;
    if ( c3n == u3r_pqr(no, 6, &test, &body, &no) || !_n_fold_tag(test, &plan->branch) ||
         (!_n_fold_slot(no, 0) && c3n == u3r_p(no, 1, NULL)) ) return 0;
  }
  else if ( c3n == u3r_pqr(no, 6, &test, &yes, &no) || !_n_fold_tag(test, &plan->leaf) ||
            !_n_fold_slot(yes, 13) || c3n == u3r_pq(no, 11, &hint, &body) ||
            c3n == u3r_p(hint, c3_s4('t','o','s','s'), &test2) || !_n_fold_tag(test2, &plan->branch) ||
            excluded == plan->leaf || excluded == plan->branch ) return 0;
  if ( plan->leaf == plan->branch ) return 0;
  if ( c3y == u3r_pq(body, 7, &arg, &plan->merge) ) {
    return c3y == u3r_cell(arg, &left, &right) &&
           _n_fold_recur(left, 26) && _n_fold_recur(right, 27);
  }
  plan->merge = u3_none;
  if ( c3n == u3r_pq(body, 8, &first, &right) ||
       !_n_fold_call(right, &axis, &arg, 2) || axis != 2 || !_n_fold_child(arg, 27) ||
       c3n == u3r_pq(first, 8, &make, &left) ||
       !_n_fold_call(left, &plan->inner, &arg, 2) || !_n_fold_child(arg, 26) ||
       c3n == u3r_pq(make, 9, &plan->outer, &init) ||
       c3n == u3r_p(init, 0, &slot) || slot < 7 || slot > 65535 ) return 0;
  // Only axes in the battery compile to kick sites. The remaining five
  // calls are numbered backwards from the end of the curried merge.
  if ( plan->outer < 2 || plan->outer > 65535 || plan->inner < 2 || plan->inner > 65535 ||
       u3qc_cap(plan->inner) != 2 || u3qc_cap(plan->outer) != 2 ) return 0;
  // Every descent changes only axis 6. The factory is under axis 7.
  plan->base = slot;
  while ( slot > 7 ) slot >>= 1;
  return slot == 7;
}

c3_t
u3n_is_fold(u3_noun fol)
{
  _n_fold_plan plan;
  return _n_fold_read(fol, &plan);
}

// A speculative subject may lack a parent. Check each step before following
// it. A changing sample also requires a first parent independent of axis 6.
static c3_t
_n_fold_fine(u3p(u3j_fink) pos, u3_noun core, c3_t variant)
{
  if ( !pos ) return 0;
  const u3j_fink* fine = u3to(u3j_fink, pos);
  if ( variant && (!fine->len_w || fine->fis_u[0].pax != 7) ) return 0;
  for ( c3_w i = 0; i < fine->len_w; i++ ) {
    if ( c3n == u3du(core) || c3n == u3r_sing(u3h(core), fine->fis_u[i].bat) ) return 0;
    core = u3r_at(fine->fis_u[i].pax, core);
    if ( core == u3_none ) return 0;
  }
  return c3y == u3r_sing(core, fine->sat);
}

static c3_t
_n_fold_soft(const u3j_site* site, u3_noun core, c3_t variant)
{
  if ( !site->pog_p || c3n == u3du(core) || site->bat == u3_none ||
       c3n == u3r_sing(site->bat, u3h(core)) ) return 0;
  if ( site->loc == u3_none ) return c3y == u3j_site_unregistered(site);
  return site->jet_o == c3n && _n_fold_fine(site->fin_p, core, variant);
}

// Evaluate just a literal gate constructor and check that its optional
// registration is the no-op already established at that exact program site.
static u3_weak
_n_fold_factory(const u3j_site* site, u3_noun core)
{
  if ( !_n_fold_soft(site, core, 0) ) return u3_none;
  u3_noun fol = u3r_at(site->axe, core), make, tail, hint, clue = u3_none;
  if ( fol == u3_none ) return u3_none;
  if ( c3y == u3r_pq(fol, 7, &make, &tail) ) {
    u3_noun body, literal;
    if ( c3n == u3r_pq(tail, 11, &hint, &body) || !_n_fold_slot(body, 1) ||
         c3n == u3r_p(hint, c3__fast, &literal) || c3n == u3r_p(literal, 1, &clue) ) return u3_none;
    fol = make;
  }
  u3_noun sample, pair, lit, slot, bat, val;
  if ( c3n == u3r_pq(fol, 8, &sample, &pair) ||
       c3n == u3r_cell(pair, &lit, &slot) || !_n_fold_slot(slot, 1) ||
       c3n == u3r_p(lit, 1, &bat) ) return u3_none;
  if ( c3n == u3r_p(sample, 1, &val) ) {
    if ( !_n_fold_slot(sample, 6) || (val = u3r_at(6, core)) == u3_none ) return u3_none;
  }
  u3_noun gate = u3nt(u3k(bat), u3k(val), u3k(core));
  if ( clue != u3_none ) {
    const u3n_prog* arm = u3to(u3n_prog, site->pog_p);
    if ( arm->reg_u.len_w != 1 || arm->reg_u.rit_u->clu == u3_none ||
         c3n == u3r_sing(arm->reg_u.rit_u->clu, clue) ||
         !_n_fold_fine(arm->reg_u.rit_u->fin_p, gate, 0) ) {
      u3z(gate);
      return u3_none;
    }
  }
  return gate;
}

// Scratch borrows from a single live input for the duration of a scan.
// Incrementing the generation makes all references from older scans inert.
enum { FOLD_BITS = 13, FOLD_SLOTS = 1 << FOLD_BITS };
typedef struct {
  u3_noun kids;
  uint16_t generation, choices;
} _n_fold_entry;

static _n_fold_entry _n_fold_seen[FOLD_SLOTS];
static uint16_t _n_fold_generation;

static void
_n_fold_reset(void)
{
  if ( !++_n_fold_generation ) {
    memset(_n_fold_seen, 0, sizeof(_n_fold_seen));
    ++_n_fold_generation;
  }
}

// A rejected merge can recur at every node. These integer identities only
// throttle probes. Reuse of a loom address can postpone a fresh probe.
static struct {
  u3_noun battery, context;
  unsigned remaining;
} _n_fold_retry;

typedef struct {
  const _n_fold_plan* plan;
  u3_noun witness;
  c3_w count;
} _n_fold_scan;

// Bit t is the product for binary truth table t. Its four bits give the
// products for (0,0), (0,1), (1,0), (1,1). Combine all 16 tables in parallel.
static uint16_t
_n_fold_choices(uint16_t l, uint16_t r)
{
  return (~l & ~r & 0xaaaa) | (~l & r & 0xcccc) |
         ( l & ~r & 0xf0f0) | ( l & r & 0xff00);
}

// Evaluate the DAG in postorder. A frame saves the two children and the
// left product. Forgetting a table entry can only cost another traversal.
// Each cache hit allows eight more branch visits, up to the work limit.
// https://doi.org/10.1016/j.tcs.2006.07.024
static int
_n_fold_walk(_n_fold_scan* scan, u3_noun node)
{
  enum { depth_limit = 1024, work_limit = 1 << 20 };
  typedef struct {
    u3_noun kids;
    int32_t left;
    uint16_t slot;
  } frame;
  static frame path[depth_limit];
  c3_w depth = 0, used = 0, budget = FOLD_SLOTS / 2;
  uint16_t value;
  u3a_road* road = u3R;
  while ( road->par_p && c3y == u3a_is_ancestor(road, node) ) {
    road = u3to(u3a_road, road->par_p);
  }

  for (;;) {
    u3_noun tag, data, left, right;
    if ( c3n == u3r_cell(node, &tag, &data) ) return -1;
    if ( tag == scan->plan->leaf ) {
      if ( data && scan->witness && scan->witness != data ) return -1;
      if ( data ) scan->witness = data;
      value = data ? UINT16_MAX : 0;
    }
    else {
      if ( tag != scan->plan->branch || c3n == u3r_cell(data, &left, &right) ) return -1;
      c3_w slot = FOLD_SLOTS;
      // Multiple paths can meet at the tagged cell or its child pair.
      // References from a younger road do not count on an older pair.
      if ( c3y == u3a_is_senior(road, node) || c3y == u3a_is_senior(road, data) ||
           u3a_use(node) > 1 || u3a_use(data) > 1 ) {
        c3_w home = ((c3_d)data * 11400714819323198485ULL) >> (64 - FOLD_BITS);
        slot = home;
        while ( _n_fold_seen[slot].generation == _n_fold_generation ) {
          if ( _n_fold_seen[slot].kids == data ) {
            if ( budget < work_limit ) budget += 8;
            value = _n_fold_seen[slot].choices;
            goto complete;
          }
          slot = (slot + 1) & (FOLD_SLOTS - 1);
        }
        if ( used == FOLD_SLOTS / 2 ) {
          _n_fold_reset();
          used = 0;
          slot = home;
        }
        ++used;
        _n_fold_seen[slot].generation = _n_fold_generation;
        _n_fold_seen[slot].kids = data;
      }
      if ( ++scan->count > budget || depth == depth_limit ) return -1;
      path[depth++] = (frame){data, -1, slot};
      node = left;
      continue;
    }
  complete:
    while ( depth ) {
      frame* top = &path[depth - 1];
      if ( top->left < 0 ) {
        top->left = value;
        node = u3t(top->kids);
        break;
      }
      value = _n_fold_choices(top->left, value);
      if ( top->slot != FOLD_SLOTS ) {
        _n_fold_entry* entry = &_n_fold_seen[top->slot];
        // A child can fill the table and reuse this slot.
        if ( entry->generation == _n_fold_generation && entry->kids == top->kids ) {
          entry->choices = value;
        }
      }
      --depth;
    }
    if ( !depth ) return value;
  }
}

// Evaluate a bounded, effect-free path in an interpreted merge. Unequal
// indirect references can denote equal nouns, so that comparison defers.
static u3_weak
_n_fold_value(u3_noun fol, u3_noun core, unsigned* budget)
{
  u3_noun op, arg, lhs, rhs;
  if ( !*budget || c3n == u3r_cell(fol, &op, &arg) ) return u3_none;
  --*budget;
  switch ( op ) {
    case 0: return c3y == u3a_is_cat(arg) && arg ? u3r_at(arg, core) : u3_none;
    case 1: return arg;
    case 5: {
      if ( c3n == u3r_cell(arg, &lhs, &rhs) ) return u3_none;
      u3_weak a = _n_fold_value(lhs, core, budget);
      u3_weak b = _n_fold_value(rhs, core, budget);
      if ( a == u3_none || b == u3_none ) return u3_none;
      if ( a == b ) return 0;
      return c3y == u3a_is_cat(a) || c3y == u3a_is_cat(b) ? 1 : u3_none;
    }
    case 6: {
      u3_noun test;
      if ( c3n == u3r_trel(arg, &test, &lhs, &rhs) ) return u3_none;
      u3_weak b = _n_fold_value(test, core, budget);
      return b <= 1 ? _n_fold_value(b ? rhs : lhs, core, budget) : u3_none;
    }
    default: return u3_none;
  }
}

static u3_weak
_n_fold_merge(const u3j_site* site, u3_noun core)
{
  if ( site->loc != u3_none && site->jet_o == c3y && site->ham_u &&
       site->ham_u->fun_f == u3wdi_uni && site->ham_u->liv == c3y &&
       site->ham_u->ice == c3y && _n_fold_fine(site->fin_p, core, 0) ) {
    u3_weak a = u3r_at(30, core), b = u3r_at(6, core);
    if ( a == u3_none || b == u3_none ) return u3_none;
    return (!a || a == b) ? b : (!b ? a : u3_none);
  }
  unsigned budget = 32;
  return _n_fold_soft(site, core, 0) ? _n_fold_value(u3h(core), core, &budget) : u3_none;
}

static int
_n_fold_prove(const u3j_site* sites, u3_noun seed, u3_noun witness)
{
  u3_weak outer = _n_fold_factory(sites + 4, seed);
  if ( outer == u3_none ) return -1;
  c3_t ok = 1;
  unsigned table = 0;
  for ( unsigned i = 0; ok && i < 2; i++ ) {
    u3_noun a = i ? witness : 0;
    u3_noun context = u3nt(u3k(u3h(outer)), u3k(a), u3k(u3t(u3t(outer))));
    u3_weak inner = _n_fold_factory(sites + 2, context);
    u3z(context);
    if ( inner == u3_none ) { ok = 0; break; }
    for ( unsigned j = 0; ok && j < 2; j++ ) {
      u3_noun b = j ? witness : 0;
      u3_noun gate = u3nt(u3k(u3h(inner)), u3k(b), u3k(u3t(u3t(inner))));
      u3_weak result = _n_fold_merge(sites, gate);
      if ( result == witness ) table |= 1U << (2 * i + j);
      else if ( result != 0 ) ok = 0;
      u3z(gate);
    }
    u3z(inner);
  }
  u3z(outer);
  return ok ? (int)table : -1;
}

static int
_n_fold_direct(u3_noun merge, u3_noun witness)
{
  unsigned table = 0;
  for ( unsigned i = 0; i < 4; i++ ) {
    u3_noun pair = u3nc(i & 2 ? u3k(witness) : 0, i & 1 ? u3k(witness) : 0);
    unsigned budget = 32;
    u3_weak result = _n_fold_value(merge, pair, &budget);
    c3_t valid = result == 0 || result == witness;
    if ( result == witness ) table |= 1U << i;
    u3z(pair);
    if ( !valid ) return -1;
  }
  return (int)table;
}

u3_weak
u3n_fold_try(u3_noun core, const u3n_prog* arm)
{
  _n_fold_plan plan;
  u3_noun bat, tree, context, tag, kids, head, tail;
  if ( (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram)) ||
       c3n == u3r_trel(core, &bat, &tree, &context) ||
       c3n == u3r_cell(tree, &tag, &kids) || c3n == u3r_cell(kids, &head, &tail) ||
       c3n == u3du(head) || c3n == u3du(tail) || (u3h(head) != tag && u3h(tail) != tag) ) return u3_none;
  if ( _n_fold_retry.remaining && _n_fold_retry.battery == bat && _n_fold_retry.context == context ) {
    --_n_fold_retry.remaining;
    return u3_none;
  }
  if ( !_n_fold_read(bat, &plan) || tag != plan.branch ) return u3_none;

  _n_fold_reset();
  _n_fold_scan scan = { .plan = &plan };
  int choices = _n_fold_walk(&scan, tree);
  if ( choices < 0 || scan.count < 3 ) return u3_none;
  const u3j_site* sites = arm->cal_u.sit_u;
  const u3j_site *left, *right;
  if ( plan.merge != u3_none ) {
    if ( arm->cal_u.len_w != 2 ) return u3_none;
    right = sites;
    left = sites + 1;
  }
  else {
    if ( arm->cal_u.len_w < 5 || sites[0].axe != 2 ||
         sites[2].axe != plan.inner || sites[4].axe != plan.outer ) return u3_none;
    right = sites + 1;
    left = sites + 3;
  }
  if ( left->axe != 2 || right->axe != 2 ||
       left->pog_p != u3of(u3n_prog, arm) || right->pog_p != left->pog_p ) return u3_none;
  // Fine checks can unify equal subnouns. Pin both borrowed values across
  // those checks independently of their positions in the tree and battery.
  u3_noun witness = u3k(scan.witness ? scan.witness : 1);
  if ( plan.merge != u3_none ) u3k(plan.merge);
  int table = -1;
  if ( _n_fold_soft(left, core, 1) && _n_fold_soft(right, core, 1) ) {
    if ( plan.merge != u3_none ) table = _n_fold_direct(plan.merge, witness);
    else {
      u3_weak seed = u3r_at(plan.base, core);
      if ( seed != u3_none ) table = _n_fold_prove(sites, seed, witness);
    }
  }
  if ( plan.merge != u3_none ) u3z(plan.merge);
  if ( table < 0 ) {
    _n_fold_retry.battery = bat;
    _n_fold_retry.context = context;
    _n_fold_retry.remaining = 64;
    u3z(witness);
    return u3_none;
  }
  if ( choices & (1U << table) ) return witness;
  u3z(witness);
  return 0;
}

#endif

#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)

// A Hoon gate call pushes its constructor, replaces the sample, then kicks
// arm 2. The constructor must read its library from the gate's context.
static c3_t
_n_gate_operands(u3_noun get, u3_noun call, u3_noun* context, u3_noun* arm,
                 u3_noun* left, u3_noun* right)
{
  u3_noun frag, axis, sample;
  if ( c3n == u3r_pq(get, 9, arm, &frag) || *arm < 2 || *arm > 65535 || u3qc_cap(*arm) != 2 ||
       c3n == u3r_p(frag, 0, context) || c3n == u3ud(*context) || !*context ||
       !_n_fold_call(call, &axis, &sample, 2) || axis != 2 ||
       c3n == u3r_cell(sample, left, right) ) return 0;
  // A library path starts with 111 (axis 7). Its two direction bits can
  // straddle a limb boundary, regardless of the length of the path.
  c3_w len = u3r_met(5, *context);
  c3_d top = u3r_half(len - 1, *context);
  if ( len > 1 ) top = (top << 32) | u3r_half(len - 2, *context);
  return top >= 7 && (top >> (c3_bits_chub(top) - 3)) == 7;
}

static c3_t
_n_radix_call(u3_noun fol, u3_noun* context, u3_noun* arm, u3_noun* left, u3_noun* right)
{
  u3_noun get, call;
  return c3y == u3r_pq(fol, 8, &get, &call) &&
         _n_gate_operands(get, call, context, arm, left, right);
}

static c3_t
_n_fold_driver(const u3j_site* make, u3_noun context, const u3j_site* call,
                u3_noun (*fun)(u3_noun))
{
  if ( call->axe != 2 || call->loc == u3_none || call->jet_o != c3y ||
       !call->ham_u || call->ham_u->liv != c3y || call->ham_u->ice != c3y ||
       call->ham_u->fun_f != fun ) return 0;
  u3_weak gate = _n_fold_factory(make, context);
  if ( gate == u3_none ) return 0;
  c3_t ok = _n_fold_fine(call->fin_p, gate, 1);
  u3z(gate);
  return ok;
}

static c3_t
_n_scan_slot(u3_noun fol, u3_noun* axis)
{
  return c3y == u3r_p(_n_scan_body(fol), 0, axis) && c3y == u3a_is_cat(*axis) && *axis;
}

// Select from the predicate subject under the gate pushed by Nock 8.
static c3_t
_n_scan_arg(u3_noun fol, u3_noun* axis)
{
  u3_noun pop, body;
  if ( c3y == u3r_pq(fol, 7, &pop, &body) && _n_fold_slot(pop, 3) ) return _n_scan_slot(body, axis);
  if ( !_n_scan_slot(fol, axis) || *axis < 3 || u3qc_cap(*axis) != 3 ) return 0;
  *axis = u3qc_mas(*axis);
  return 1;
}

// Strip the path to a known ancestor, keeping the field axis below it.
static u3_noun
_n_scan_relative(u3_noun axis, c3_w parent)
{
  if ( axis < parent ) return 0;
  c3_w depth = u3x_dep(axis) - u3x_dep(parent);
  u3_noun root = (u3_noun)1 << depth;
  return (axis >> depth) == parent ? root | (axis & (root - 1)) : 0;
}

#include "nock_flat.inc"

u3_weak
u3n_flat_try(u3_noun cor, const u3n_prog* prog)
{
  if ( !u3R->par_p || (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram | u3o_verbose)) )
    return u3_none;
  u3_weak tree = u3r_at(6, cor);
  if ( tree == u3_none || c3n == u3du(tree) ) return u3_none;
  if ( u3h(tree) == prog->lit_u.non[5] ) return u3k(u3t(tree));
  _n_flat_list list;
  u3_noun out = 0;
  list.end = &out;
  list.count = 0;
  list.remaining = c3_min(65536, u3a_open(u3R) / 8);
  list.allowed = _n_flat_allowed(cor, prog);
  if ( !(list.allowed & _fl_nodes) ||
       !_n_flat_collect(&list, prog->lit_u.non, u3r_at(6, cor), 0) ) {
    u3z(out);
    return u3_none;
  }

  u3_noun tail = 0;
  if ( list.count && c3y == u3du(list.parts[list.count - 1]) ) {
    tail = u3k(list.parts[--list.count]);
  }
  _n_flat_flush(&list);
  *list.end = tail;
  return out;
}

typedef struct {
  u3_noun count, item, tail, library;
} _n_repeat;

// At zero return the tail. Otherwise cons an item onto the recursive call
// with one field decremented. Only that field changes between iterations.
static c3_t
_n_repeat_read(u3_noun fol, const u3j_site* sites, _n_repeat* plan)
{
  u3_noun test, base, step, left, right, head, call, axis, edit, patch, core;
  u3_noun count, value, make, kick, arm, lib, sample;
  if ( sites[0].axe != 2 || sites[1].axe != 2 ||
       c3n == u3r_pqr(fol, 6, &test, &base, &step) ||
       c3n == u3r_pq(test, 5, &left, &right) || c3n == u3r_p(left, 1, &value) || value ||
       !_n_scan_slot(right, &plan->count) || !_n_scan_relative(plan->count, 6) ||
       !_n_scan_slot(base, &plan->tail) || c3n == u3r_cell(step, &head, &call) ||
       !_n_scan_slot(head, &plan->item) || c3n == u3r_pq(call, 9, &axis, &edit) || axis != 2 ||
       c3n == u3r_pq(edit, 10, &patch, &core) || !_n_fold_slot(core, 1) ||
       c3n == u3r_cell(patch, &count, &value) || count != plan->count ) return 0;

  // The decrement gate comes from the unchanged context. Its operand under
  // the pushed gate is the very field replaced by Nock 10.
  if ( c3n == u3r_pq(value, 8, &make, &kick) || c3n == u3r_pq(make, 9, &arm, &lib) ||
       c3n == u3a_is_cat(arm) || arm < 2 || u3qc_cap(arm) != 2 || arm != sites[2].axe ||
       !_n_scan_slot(lib, &plan->library) || !_n_scan_relative(plan->library, 7) ||
       !_n_fold_call(kick, &axis, &sample, 2) || axis != 2 ||
       !_n_scan_arg(sample, &axis) || axis != count ) return 0;

  return !_n_scan_relative(plan->item, count) && !_n_scan_relative(count, plan->item) &&
         !_n_scan_relative(plan->tail, count) && !_n_scan_relative(count, plan->tail);
}

c3_t
u3n_is_repeat(u3_noun fol, const u3j_site* sites)
{
  _n_repeat plan;
  return _n_repeat_read(fol, sites, &plan);
}

u3_weak
u3n_repeat_try(u3_noun cor, const u3n_prog* prog)
{
  const u3j_site* sites = prog->cal_u.sit_u;
  if ( !u3R->par_p || (u3C.wag_h & (u3o_debug_ram | u3o_debug_cpu | u3o_trace | u3o_verbose)) ||
       c3n == u3du(cor) || sites->bat != u3h(cor) || sites->loc != u3_none ||
       !sites->pog_p || u3to(u3n_prog, sites->pog_p) != prog ) return u3_none;
  _n_repeat plan;
  if ( !_n_repeat_read(u3h(cor), sites, &plan) ) return u3_none;
  u3_weak count = u3r_at(plan.count, cor);
  if ( count < 2 || count > 65536 || count > u3a_open(u3R) / 8 ||
       c3n == u3j_site_unregistered(sites) ) return u3_none;
  u3_weak lib = u3r_at(plan.library, cor);
  if ( lib == u3_none || c3n == u3du(lib) ||
       u3n_literal_driver(lib, sites + 2, sites + 1, u3wa_dec) == u3_none ) return u3_none;

  // Registration lookup can unify children of the battery.
  u3_weak item = u3r_at(plan.item, cor), tail = u3r_at(plan.tail, cor);
  if ( item == u3_none || tail == u3_none ) return u3_none;
  u3_noun result = u3k(tail);
  for ( ; count >= 2; count -= 2 ) result = u3nt(u3k(item), u3k(item), result);
  return count ? u3nc(u3k(item), result) : result;
}

// In (f a (g (h a b) c)), each constructor reads the same library.
// The pushed gate shifts the caller's sample axes to 28, 58 and 59.
static c3_t
_n_blocks_call(u3_noun fol, const u3j_site* make, u3_noun* left, u3_noun* right)
{
  u3_noun get, kick, arm, ctx, axis, args;
  return c3y == u3r_pq(fol, 8, &get, &kick) && c3y == u3r_pq(get, 9, &arm, &ctx) &&
         c3y == u3a_is_cat(arm) && arm >= 2 && u3qc_cap(arm) == 2 && arm == make->axe &&
         _n_fold_slot(ctx, 7) && _n_fold_call(kick, &axis, &args, 2) && axis == 2 &&
         c3y == u3r_cell(args, left, right);
}

c3_t
u3n_is_block_map(u3_noun fol, const u3j_site* sites)
{
  u3_noun bite, map, unpack, gate, pop, atom;
  return sites[0].axe == 2 && sites[1].axe == 2 && sites[2].axe == 2 &&
         _n_blocks_call(fol, sites + 5, &bite, &map) && _n_fold_slot(bite, 28) &&
         c3y == u3r_pq(map, 7, &pop, &map) && _n_fold_slot(pop, 3) &&
         _n_blocks_call(map, sites + 4, &unpack, &gate) && _n_fold_slot(gate, 59) &&
         c3y == u3r_pq(unpack, 7, &pop, &unpack) && _n_fold_slot(pop, 3) &&
         _n_blocks_call(unpack, sites + 3, &bite, &atom) &&
         _n_fold_slot(bite, 28) && _n_fold_slot(atom, 58);
}

#include "nock_window.inc"
#include "nock_span.inc"

// On one line, the furthest hair is the one with the greater column.
static c3_t
_parse_compare(u3_noun fol, u3_noun gate, const u3j_site* call)
{
  u3_noun test, yes, no, axis, arm, a, b;
  if ( c3n == u3r_pqr(fol, 6, &test, &yes, &no) ||
       !_n_fold_slot(yes, 12) || !_n_fold_slot(no, 13) ||
       !_n_radix_call(test, &axis, &arm, &a, &b) || arm != call[1].axe ||
       !_n_fold_slot(a, 57) || !_n_fold_slot(b, 59) ) return 0;
  u3_weak lib = u3r_at(axis, gate);
  return lib != u3_none && c3y == u3du(lib) &&
         u3n_literal_driver(lib, call + 1, call, u3wa_gth) != u3_none;
}

static c3_t
_parse_library_call(u3_noun fol, const u3j_site* make, c3_w context, u3_noun* sample)
{
  u3_noun get, arm, from;
  return _span_slam(fol, &get, sample) && c3y == u3r_pq(get, 9, &arm, &from) &&
         arm == make->axe && arm >= 2 && c3y == u3a_is_cat(arm) && u3qc_cap(arm) == 2 &&
         _n_fold_slot(from, context);
}

c3_t
u3n_choice_after_miss(u3_noun rule, const u3n_prog* outer)
{
  const u3j_site* s = outer->cal_u.sit_u;
  if ( !s->pog_p || s->loc != u3_none ) return 0;
  const u3n_prog* join = u3to(u3n_prog, s->pog_p);
  if ( join->cal_u.len_w != 5 ) return 0;
  u3_weak lib = u3r_at(outer->byc_u.entry_s, rule);
  if ( lib == u3_none || c3n == u3du(lib) ) return 0;
  u3_weak gate = _n_fold_factory(s + 2, lib);
  if ( gate == u3_none ) return 0;
  c3_t ok = 0;
  const u3j_site* c = join->cal_u.sit_u;
  u3_noun test, miss, run, out, pos, unit, sel, kick, arm, self, sample, lhs, rhs;
  // When the left parser rejects at its input, call the sampled right
  // parser and join its furthest position with the original position.
  // The other branch may do anything. It always runs in the interpreter.
  if ( !_n_fold_soft(s, gate, 1) || c3n == u3r_pqr(u3h(gate), 6, &test, &miss, NULL) ||
       !_span_equal(test, 0, 25) || c3n == u3r_pq(miss, 8, &run, &out) ||
       c3n == u3r_pq(run, 7, &sel, &kick) || !_n_fold_slot(sel, 13) ||
       c3n == u3r_pq(kick, 9, &arm, &self) || arm != 2 || !_n_fold_slot(self, 1) ||
       c[4].axe != 2 || c3n == u3r_cell(out, &pos, &unit) || !_n_fold_slot(unit, 5) ||
       !_parse_library_call(pos, c + 3, 15, &sample) || c3n == u3r_cell(sample, &lhs, &rhs) ||
       !_n_fold_slot(lhs, 120) || !_n_fold_slot(rhs, 12) ) goto done;
  lib = u3t(u3t(gate));
  u3_weak far = _n_fold_factory(c + 3, lib);
  if ( far != u3_none ) {
    u3_noun same, a, b;
    if ( _n_fold_soft(c + 2, far, 1) && c3y == u3r_pqr(u3h(far), 6, &test, &same, NULL) &&
         c3y == u3r_pq(test, 5, &a, &b) && _n_fold_slot(a, 24) && _n_fold_slot(b, 26) ) {
      const u3n_prog* cmp = u3to(u3n_prog, c[2].pog_p);
      if ( cmp->cal_u.len_w == 4 && _parse_compare(same, far, cmp->cal_u.sit_u + 2) ) ok = 1;
    }
    u3z(far);
  }
done:
  u3z(gate);
  return ok;
}


// A range test compares the sample with a byte literal. Addition also
// accepts the literal in the first argument.
static u3_noun
_n_byte_op(u3_noun fol, const u3j_site* sites, c3_i* value, c3_t* literal_first)
{
  u3_noun lib, arm, a, b, axis, lit;
  if ( sites[0].axe != 2 || !_n_window_call(fol, &lib, &arm, &a, &b) ||
       sites[1].axe != arm ) return 0;
  if ( !_n_scan_arg(a, &axis) || axis != 6 ) {
    if ( !literal_first || !_n_scan_arg(b, &axis) || axis != 6 ) return 0;
    *literal_first = 1;
    b = a;
  }
  if ( c3n == u3r_p(_n_scan_body(_n_window_pop(b)), 1, &lit) || lit > 255 ) return 0;
  *value = (c3_i)lit;
  return lib;
}

// Outside the two verified bounds the gate returns its sample. Inside,
// translating a byte also needs the arithmetic driver and its full range.
u3n_range_kind
u3n_gate_range(const u3j_site* site, u3n_byte_range* range)
{
  if ( site->loc != u3_none || !site->pog_p ) return u3n_range_none;
  const u3n_prog* prog = u3to(u3n_prog, site->pog_p);
  if ( prog->cal_u.len_w < 4 ) return u3n_range_none;
  const u3j_site* calls = prog->cal_u.sit_u;
  // Kick sites are numbered from the end of the program. The tests run
  // before either branch, so their four sites are last in the table.
  const u3j_site* tests = calls + (prog->cal_u.len_w - 4);
  u3_noun cond, map, same, above, rest, no, below, yes, no2;
  if ( c3n == u3r_pqr(_n_scan_body(u3h(site->bat)), 6, &cond, &map, &same) ||
       !_n_fold_slot(_n_scan_body(same), 6) ||
       c3n == u3r_pqr(_n_scan_body(cond), 6, &above, &rest, &no) ||
       c3n == u3r_p(no, 1, &no) || no != 1 ||
       c3n == u3r_pqr(rest, 6, &below, &yes, &no2) ||
       c3n == u3r_p(yes, 1, &yes) || yes != 0 ||
       c3n == u3r_p(no2, 1, &no2) || no2 != 1 ) return u3n_range_none;

  u3_noun axis = _n_byte_op(above, tests + 2, &range->first, NULL);
  if ( !axis || _n_byte_op(below, tests, &range->end, NULL) != axis ) return u3n_range_none;
  u3_weak lib = u3r_at(axis, site->bat);
  if ( lib == u3_none || c3n == u3du(lib) ) return u3n_range_none;
  if ( u3n_literal_driver(lib, tests + 3, tests + 2, u3wa_gth) != u3_none ) ++range->first;
  else if ( u3n_literal_driver(lib, tests + 3, tests + 2, u3wa_gte) == u3_none ) return u3n_range_none;
  if ( u3n_literal_driver(lib, tests + 1, tests, u3wa_lte) != u3_none ) ++range->end;
  else if ( u3n_literal_driver(lib, tests + 1, tests, u3wa_lth) == u3_none ) return u3n_range_none;
  c3_t reverse = 0;
  if ( prog->cal_u.len_w != 6 || _n_byte_op(map, calls, &range->shift, &reverse) != axis )
    return u3n_range_outside;
  if ( u3n_literal_driver(lib, calls + 1, calls, u3wa_add) == u3_none ) {
    if ( reverse || u3n_literal_driver(lib, calls + 1, calls, u3wa_sub) == u3_none ) return u3n_range_outside;
    range->shift = -range->shift;
  }
  if ( range->first >= range->end || range->first + range->shift < 0 ||
       range->end - 1 + range->shift > 255 ) return u3n_range_outside;
  return u3n_range_shift;
}

#include "nock_byte_set.inc"

// A comparator reads the same field from each row and supplies those two
// values to a numeric order. Its first comparison resolves both call sites.
c3_w
u3n_sort_field(const u3j_site* cmp, c3_t* descending, c3_t* inclusive)
{
  if ( cmp->loc != u3_none || !cmp->pog_p ||
       (u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram | u3o_verbose)) ) return 0;

  const u3n_prog* prog = u3to(u3n_prog, cmp->pog_p);
  if ( prog->cal_u.len_w != 2 ) return 0;
  const u3j_site* call = prog->cal_u.sit_u;
  if ( call->loc == u3_none || call->jet_o != c3y || !call->ham_u ) return 0;
  u3_funk fun = call->ham_u->fun_f;
  if ( fun != u3wa_lth && fun != u3wa_lte && fun != u3wa_gth && fun != u3wa_gte ) return 0;

  u3_noun get, kick, lib, arm, left, right, x, y;
  if ( c3n == u3r_pq(_n_scan_body(u3h(cmp->bat)), 8, &get, &kick) ||
       !_n_gate_operands(_n_scan_body(get), kick, &lib, &arm, &left, &right) ||
       call[1].axe != arm || !_n_scan_arg(left, &x) || !_n_scan_arg(right, &y) ) return 0;
  // The two rows are at axes 12 and 13 in the comparator gate.
  c3_w field = _n_scan_relative(x, 12);
  if ( !field || field != _n_scan_relative(y, 13) ) return 0;
  u3_weak library = u3r_at(lib, cmp->bat);
  if ( library == u3_none || !_n_fold_driver(call + 1, library, call, fun) ) return 0;
  *descending = fun == u3wa_gth || fun == u3wa_gte;
  *inclusive = fun == u3wa_lte || fun == u3wa_gte;
  return field;
}

// Compare a fixed noun with (scag count field) without building prefixes.
// The first ordinary slam resolves both the constructor and the native arm.
u3_weak
u3n_skim_prefix(const u3j_site* filter, u3_noun list)
{
  if ( filter->loc != u3_none || !filter->pog_p ||
       (u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram | u3o_verbose)) ) return u3_none;
  u3_noun gate = filter->bat, left, right, key, make, kick, arm, frag, lib;
  u3_noun sample, axis, x, y, count, field;
  if ( c3n == u3r_pq(_n_scan_body(u3h(gate)), 5, &left, &right) ) return u3_none;
  if ( !_n_scan_slot(left, &key) ) {
    if ( !_n_scan_slot(right, &key) ) return u3_none;
    right = left;
  }
  if ( !_n_scan_relative(key, 7) || c3n == u3r_pq(_n_scan_body(right), 8, &make, &kick) ||
       c3n == u3r_pq(_n_scan_body(make), 9, &arm, &frag) || !_n_scan_slot(frag, &lib) ||
       !_n_scan_relative(lib, 7) || !_n_fold_call(kick, &axis, &sample, 2) || axis != 2 ||
       c3n == u3r_cell(sample, &x, &y) || !_n_scan_arg(x, &count) || !_n_scan_relative(count, 7) ||
       !_n_scan_arg(y, &field) || !(field = _n_scan_relative(field, 6)) ) return u3_none;
  const u3n_prog* prog = u3to(u3n_prog, filter->pog_p);
  const u3j_site* sites = prog->cal_u.sit_u;
  u3_weak library = u3r_at(lib, gate);
  if ( prog->cal_u.len_w != 2 || sites[1].axe != arm || library == u3_none ||
       !_n_fold_driver(sites + 1, library, sites, u3wb_scag) ) return u3_none;
  u3_weak needle = u3r_at(key, gate), len = u3r_at(count, gate);
  if ( needle == u3_none || c3n == u3a_is_cat(len) ) return u3_none;

  u3_noun pro, *end = &pro;
  u3n_arm_effect();
  while ( c3y == u3du(list) ) {
    u3_noun row = u3h(list), pat = needle, path = u3r_at(field, row);
    if ( path == u3_none ) goto fail;
    c3_t match = 1;
    // Even after a mismatch, scag must see a valid spine up to len.
    for ( u3_noun i = 0; i < len && path; ++i ) {
      if ( c3n == u3du(path) ) goto fail;
      if ( match ) {
        if ( c3n == u3du(pat) ) match = 0;
        else {
          u3_noun a = u3h(pat), b = u3h(path);
          // Atom comparisons leave every borrowed list link intact.
          if ( c3n == u3ud(a) || c3n == u3ud(b) ) goto fail;
          match = c3y == u3r_sing(a, b);
          pat = u3t(pat);
        }
      }
      path = u3t(path);
    }
    if ( match && !pat ) {
      u3_noun *head, *tail;
      *end = u3i_defcons(&head, &tail);
      *head = u3k(row);
      end = tail;
    }
    list = u3t(list);
  }
  if ( !list ) {
    *end = u3_nul;
    return pro;
  }
fail:
  *end = u3_nul;
  u3z(pro);
  return u3_none;
}

// Collect as many digits as fit in an unsigned long before growing the
// GMP accumulator. The ordinary short case stays in a single machine word.
// https://gmplib.org/manual/Radix-to-Binary
static u3_weak
_n_radix_group(u3_atom radix, u3_atom prefix, u3_noun digits)
{
  // GMP's unsigned integer interface takes unsigned long.
  if ( (unsigned long)radix != radix ) return u3_none;
  unsigned long limit = ULONG_MAX / (unsigned long)radix;
  unsigned long value = prefix;
  c3_t wide = c3n == u3a_is_cat(prefix) || value != prefix;
  mpz_t acc;
  if ( wide ) {
    if ( u3r_met(3, prefix) > (c3_w_max - u3a_word_bits) / 8 ) return u3_none;
    u3r_mp(acc, prefix);
  }
  while ( c3y == u3du(digits) ) {
    unsigned long scale = 1, chunk = 0;
    do {
      u3_noun digit = u3h(digits);
      if ( digit >= radix ) goto fail;
      chunk = chunk * radix + digit;
      scale *= radix;
      digits = u3t(digits);
    } while ( scale <= limit && c3y == u3du(digits) );

    if ( !wide ) {
      if ( value <= (ULONG_MAX - chunk) / scale ) {
        value = value * scale + chunk;
        continue;
      }
      mpz_init_set_ui(acc, value);
      wide = 1;
    }
    mpz_mul_ui(acc, acc, scale);
    mpz_add_ui(acc, acc, chunk);
    if ( mpz_sizeinbase(acc, 2) > c3_w_max - u3a_word_bits ) goto fail;
  }
  if ( !digits ) {
    u3n_arm_effect();
    return wide ? u3i_mp(acc) : u3i_chub(value);
  }
fail:
  if ( wide ) mpz_clear(acc);
  return u3_none;
}

// Check the complete Horner fold and both resolved arithmetic arms.
// Power-of-two bases concatenate a fixed number of bits per digit.
// https://gmplib.org/manual/Radix-to-Binary
u3_weak
u3n_fold_digits(const u3j_site* reducer, u3_noun prefix, u3_noun digits)
{
  if ( reducer->loc != u3_none || !reducer->pog_p || c3n == u3ud(prefix) ||
       (u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram | u3o_verbose)) ) return u3_none;
  const u3n_prog* prog = u3to(u3n_prog, reducer->pog_p);
  if ( prog->cal_u.len_w != 4 ) return u3_none;
  const u3j_site* sites = prog->cal_u.sit_u;
  u3_noun gate = reducer->bat, ac, aa, mc, ma, left, right, pop, mul, value;
  if ( !_n_radix_call(u3h(gate), &ac, &aa, &left, &right) || !_n_fold_slot(left, 28) ||
       c3n == u3r_pq(right, 7, &pop, &mul) || !_n_fold_slot(pop, 3) ||
       !_n_radix_call(mul, &mc, &ma, &value, &right) || !_n_fold_slot(right, 29) ||
       sites[3].axe != aa || sites[2].axe != ma ) return u3_none;

  u3_noun radix, axis;
  if ( c3y == u3r_p(value, 0, &axis) && c3y == u3a_is_cat(axis) && axis >= 15 &&
       (axis >> (u3x_dep(axis) - 3)) == 15 ) {
    // Remove the leading tail step over the freshly pushed multiply gate.
    radix = u3r_at(axis ^ ((c3_w)1 << u3x_dep(axis)), gate);
  }
  else if ( c3n == u3r_pq(value, 7, &pop, &value) || !_n_fold_slot(pop, 3) ||
            c3n == u3r_p(value, 1, &radix) ) return u3_none;
  if ( c3n == u3a_is_cat(radix) || radix < 2 ) return u3_none;

  u3_weak add = u3r_at(ac, gate), multiply = u3r_at(mc, gate);
  if ( add == u3_none || multiply == u3_none ) return u3_none;
  u3k(multiply);
  c3_t ok = _n_fold_driver(sites + 3, add, sites, u3wa_add) &&
            _n_fold_driver(sites + 2, multiply, sites + 1, u3wa_mul);
  u3z(multiply);
  if ( !ok ) return u3_none;

  if ( radix & (radix - 1) ) return _n_radix_group(radix, prefix, digits);

  if ( !prefix ) {
    while ( c3y == u3du(digits) && !u3h(digits) ) digits = u3t(digits);
  }
  c3_w width = u3x_dep(radix), bits = 0;
  u3_noun cur = digits;
  for ( ; c3y == u3du(cur); cur = u3t(cur) ) {
    if ( u3h(cur) >= radix || bits > c3_w_max - width ) return u3_none;
    bits += width;
  }
  if ( cur || u3r_met(3, prefix) > c3_w_max / 8 ) return u3_none;
  c3_w high = u3r_met(0, prefix);
  if ( bits > c3_w_max - high || bits + high > c3_w_max - u3a_word_bits ) return u3_none;
  u3n_arm_effect();
  if ( !bits ) return u3k(prefix);
  u3i_slab slab;
  u3i_slab_init(&slab, 0, bits + high);
  if ( high ) u3r_chop(0, 0, high, bits, slab.buf_w, prefix);
  for ( cur = digits; bits; cur = u3t(cur) ) {
    c3_w digit = u3h(cur);
    bits -= width;
    c3_w shift = bits & (u3a_word_bits - 1);
    c3_w word = bits >> u3a_word_bits_log;
    slab.buf_w[word] |= digit << shift;
    if ( shift + width > u3a_word_bits ) {
      slab.buf_w[word + 1] |= digit >> (u3a_word_bits - shift);
    }
  }
  return u3i_slab_mint(&slab);
}

#else

c3_w
u3n_sort_field(const u3j_site* cmp, c3_t* descending, c3_t* inclusive)
{
  return 0;
}

u3_weak
u3n_skim_prefix(const u3j_site* filter, u3_noun list)
{
  return u3_none;
}

u3_weak
u3n_fold_digits(const u3j_site* reducer, u3_noun prefix, u3_noun digits)
{
  return u3_none;
}

#endif
