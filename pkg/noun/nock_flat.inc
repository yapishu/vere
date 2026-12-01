/// Recognize a tree-to-list fold. Concatenation copies its left list, so
/// recursive joins can copy each leaf once for every ancestor. Collect
/// the pieces in order and build the list once, as in Hughes's functional
/// representation of lists: https://doi.org/10.1016/0020-0190(86)90059-1

enum {
  _fl_slot, _fl_literal, _fl_pair, _fl_cell, _fl_eq, _fl_if,
  _fl_gate, _fl_edit, _fl_pop, _fl_hint, _fl_loop
};
enum {
  _fl_leaf = -1, _fl_wrap = -2, _fl_node = -3, _fl_self = -4,
  _fl_bytes = -5, _fl_join = -6, _fl_bytes_lib = -7,
  _fl_join_lib = -8, _fl_inner_lib = -9
};

typedef struct {
  u3_noun vars[9];
  u3_noun loop;
} _n_flat_plan;

// Nonnegative operands are exact nouns. Negative operands bind the same
// noun at every occurrence. Gate arguments are under the pushed gate.
#define TAG(v) _fl_eq, _fl_literal, v, _fl_slot, 12
#define RECUR(axis, field, core) _fl_edit, axis, field, core
#define JOIN(lib) _fl_gate, _fl_join, lib, _fl_pair
#define SLOT(n) _fl_slot, n

// The forest subject is [helper outer-core]. Axis 59 selects the
// children, 118 and 119 their head and tail, and 235 the closing tape.
// An empty forest returns the closing tape. Between children, emit the
// separator at 116 (244 under the pushed join gate).
static const int16_t _n_flat_forest[] = {
  _fl_if, _fl_eq, _fl_literal, 0, SLOT(59), SLOT(235),
    JOIN(_fl_inner_lib), _fl_pop, RECUR(_fl_self, 6, 3), SLOT(118),
    _fl_pop, _fl_if, _fl_eq, _fl_literal, 0, SLOT(119),
      RECUR(2, 59, 1), SLOT(119),
      JOIN(_fl_inner_lib), SLOT(244), _fl_pop, RECUR(2, 59, 1), SLOT(119)
};

// Atoms expand into bytes. Leaves return their tape. A wrapper adds one
// tape to the opening delimiter and re-enters the same arm. A node joins
// its opening delimiter and the rendering of its forest.
static const int16_t _n_flat_tree[] = {
  _fl_if, _fl_if, _fl_cell, SLOT(6), _fl_literal, 1, _fl_literal, 0,
    _fl_gate, _fl_bytes, _fl_bytes_lib, SLOT(14),
    _fl_if, TAG(_fl_leaf), SLOT(13),
      _fl_if, TAG(_fl_wrap),
        RECUR(_fl_self, 6, 1), _fl_pair, _fl_literal, _fl_node,
        _fl_pair, _fl_pair, SLOT(52), _fl_pair,
        JOIN(_fl_join_lib), SLOT(234), SLOT(470), SLOT(215), SLOT(27),
        _fl_hint, TAG(_fl_node), JOIN(_fl_join_lib), SLOT(234), _fl_pop, _fl_loop
};
#undef TAG
#undef RECUR
#undef JOIN
#undef SLOT

static c3_t
_n_flat_operand(u3_noun val, int16_t spec, _n_flat_plan* plan)
{
  if ( c3n == u3a_is_cat(val) ) return 0;
  if ( spec >= 0 ) return val == (u3_noun)spec;
  u3_noun* field = &plan->vars[-1 - spec];
  if ( *field == u3_none ) *field = val;
  return val == *field;
}

static c3_t
_n_flat_match(u3_noun fol, const int16_t** spec, _n_flat_plan* plan)
{
  u3_noun a, b, c, axis, get, patch;
  for ( c3_w i = 0; i < 8 && c3y == u3r_pq(fol, 7, &a, &b) && _n_fold_slot(a, 1); ++i )
    fol = b;
  switch ( *(*spec)++ ) {
    case _fl_slot:
      return c3y == u3r_p(fol, 0, &a) && _n_flat_operand(a, *(*spec)++, plan);
    case _fl_literal:
      return c3y == u3r_p(fol, 1, &a) && _n_flat_operand(a, *(*spec)++, plan);
    case _fl_pair:
      if ( c3n == u3r_cell(fol, &a, &b) || c3n == u3du(a) ) return 0;
      break;
    case _fl_cell:
      return c3y == u3r_p(fol, 3, &a) && _n_flat_match(a, spec, plan);
    case _fl_eq:
      if ( c3n == u3r_pq(fol, 5, &a, &b) ) return 0;
      break;
    case _fl_if:
      if ( c3n == u3r_pqr(fol, 6, &c, &a, &b) || !_n_flat_match(c, spec, plan) ) return 0;
      break;
    case _fl_gate:
      return c3y == u3r_pq(fol, 8, &get, &b) && c3y == u3r_pq(get, 9, &axis, &a) &&
             axis >= 2 && _n_flat_operand(axis, *(*spec)++, plan) && u3qc_cap(axis) == 2 &&
             c3y == u3r_p(a, 0, &c) && _n_flat_operand(c, *(*spec)++, plan) &&
             _n_fold_call(b, &axis, &c, 2) && axis == 2 && _n_flat_match(c, spec, plan);
    case _fl_edit:
      return c3y == u3r_pq(fol, 9, &axis, &b) && axis >= 2 &&
             _n_flat_operand(axis, *(*spec)++, plan) && u3qc_cap(axis) == 2 &&
             c3y == u3r_pq(b, 10, &patch, &a) && c3y == u3r_cell(patch, &axis, &c) &&
             _n_flat_operand(axis, *(*spec)++, plan) && _n_fold_slot(a, *(*spec)++) &&
             _n_flat_match(c, spec, plan);
    case _fl_pop:
      return c3y == u3r_pq(fol, 7, &a, &b) && _n_fold_slot(a, 3) && _n_flat_match(b, spec, plan);
    case _fl_hint:
      if ( c3n == u3r_pq(fol, 11, &c, &b) || c3n == u3r_p(c, c3_s4('t','o','s','s'), &a) )
        return 0;
      break;
    case _fl_loop: {
      const int16_t* loop = _n_flat_forest;
      return c3y == u3r_pq(fol, 8, &a, &b) && c3y == u3r_p(a, 1, &plan->loop) &&
             c3y == u3r_pq(b, 9, &axis, &c) && axis == 2 && _n_fold_slot(c, 1) &&
             _n_flat_match(plan->loop, &loop, plan);
    }
    default: return 0;
  }
  return _n_flat_match(a, spec, plan) && _n_flat_match(b, spec, plan);
}

#define FIELD(name) plan->vars[-1 - _fl_##name]

// An eight-site program carries the two library axes in its entry word.
c3_s
u3n_flat_entry(u3_noun fol, const u3n_prog* prog)
{
  _n_flat_plan fields, *plan = &fields;
  const u3j_site* s = prog->cal_u.sit_u;
  const int16_t* spec = _n_flat_tree;
  for ( c3_w i = 0; i < c3_array_len(plan->vars); ++i ) plan->vars[i] = u3_none;
  if ( !_n_flat_match(fol, &spec, plan) || FIELD(leaf) == FIELD(wrap) ||
       FIELD(leaf) == FIELD(node) || FIELD(wrap) == FIELD(node) ) return 0;
  // Recursion changes only the sample. The helper pushes its battery
  // onto the outer core, shifting the join library under axis 3.
  if ( !_n_scan_relative(FIELD(bytes_lib), 7) || !_n_scan_relative(FIELD(join_lib), 7) ||
       FIELD(bytes_lib) > UINT8_MAX || FIELD(join_lib) > UINT8_MAX ||
       _n_scan_relative(FIELD(inner_lib), 3) != FIELD(join_lib) ||
       s[7].axe != FIELD(bytes) || s[6].axe != 2 || s[5].axe != FIELD(join) ||
       s[4].axe != 2 || s[3].axe != FIELD(self) || s[2].axe != FIELD(join) ||
       s[1].axe != 2 || s[0].axe != 2 ) return 0;
  // These literals hold the helper and all three tags. Checking their
  // positions lets calls read the plan without allocating a side table.
  const u3_noun* lit = prog->lit_u.non;
  if ( prog->lit_u.len_w < 6 || lit[0] != plan->loop || lit[3] != FIELD(node) ||
       lit[4] != FIELD(wrap) || lit[5] != FIELD(leaf) ) return 0;
  return (FIELD(bytes_lib) << 8) | FIELD(join_lib);
}
#undef FIELD

enum {
  _fl_atoms = 1, _fl_wraps = 2, _fl_nodes = 4,
  _fl_kids = 8, _fl_many = 16, _fl_last = 32
};

static c3_t
_n_flat_soft(const u3j_site* site, u3_noun bat, const u3n_prog* prog)
{
  return site->pog_p && u3to(u3n_prog, site->pog_p) == prog && site->bat == bat &&
         c3y == u3j_site_unregistered(site);
}

static c3_w
_n_flat_allowed(u3_noun cor, const u3n_prog* prog)
{
  const u3j_site* s = prog->cal_u.sit_u;
  c3_w allowed = 0;
  c3_t wrap = _n_flat_soft(s + 3, u3h(cor), prog);
  c3_t loop = s[1].pog_p && s[1].bat == prog->lit_u.non[0] && c3y == u3j_site_unregistered(s + 1);
  const u3j_site* h = NULL;
  if ( loop ) {
    const u3n_prog* inner = u3to(u3n_prog, s[1].pog_p);
    if ( inner->cal_u.len_w == 7 ) {
      h = inner->cal_u.sit_u;
      if ( h[6].axe != s[2].axe || h[5].axe != s[3].axe || h[4].axe != 2 ||
           h[3].axe != s[2].axe || h[2].axe != 2 || h[1].axe != 2 || h[0].axe != 2 )
        return 0;
      if ( _n_flat_soft(h + 5, u3h(cor), prog) ) allowed |= _fl_kids;
      if ( _n_flat_soft(h + 2, s[1].bat, inner) ) allowed |= _fl_many;
      if ( _n_flat_soft(h + 4, s[1].bat, inner) ) allowed |= _fl_last;
    }
  }
  // An unregistered-site lookup may unify battery children. Fetch borrowed
  // libraries and pieces after those checks. The literal driver compares identity.
  u3_weak bytes = u3r_at(prog->byc_u.entry_s >> 8, cor), join = u3r_at(prog->byc_u.entry_s & 255, cor);
  if ( bytes != u3_none && c3y == u3du(bytes) &&
       u3n_literal_driver(bytes, s + 7, s + 6, u3we_trip) != u3_none ) allowed |= _fl_atoms;
  if ( join != u3_none && c3y == u3du(join) ) {
    if ( wrap && u3n_literal_driver(join, s + 5, s + 4, u3wb_weld) != u3_none ) allowed |= _fl_wraps;
    if ( h && u3n_literal_driver(join, s + 2, s, u3wb_weld) != u3_none ) allowed |= _fl_nodes;
    if ( (allowed & _fl_kids) && u3n_literal_driver(join, h + 6, h, u3wb_weld) == u3_none )
      allowed &= ~_fl_kids;
    if ( (allowed & _fl_many) && u3n_literal_driver(join, h + 3, h + 1, u3wb_weld) == u3_none )
      allowed &= ~_fl_many;
  }
  return allowed;
}

typedef struct {
  u3_noun parts[512];
  c3_w count, remaining, allowed;
} _n_flat_list;

// A nonzero atom expands into bytes. A cell contributes a proper list.
static c3_t
_n_flat_add(_n_flat_list* list, u3_noun part, c3_t atom)
{
  if ( !part ) return 1;
  if ( list->count == c3_array_len(list->parts) ) return 0;
  if ( atom ) {
    c3_w size = u3r_met(3, part);
    if ( list->remaining < size ) return 0;
    list->remaining -= size;
  }
  else for ( u3_noun it = part; it; it = u3t(it) ) {
    if ( !list->remaining || c3n == u3du(it) ) return 0;
    --list->remaining;
  }
  list->parts[list->count++] = part;
  return 1;
}

static c3_t
_n_flat_collect(_n_flat_list* list, const u3_noun* lit, u3_noun tree, c3_w depth)
{
  if ( depth == 64 || !list->remaining ) return 0;
  --list->remaining;
  if ( c3y == u3ud(tree) ) return (list->allowed & _fl_atoms) && _n_flat_add(list, tree, 1);
  u3_noun tag = u3h(tree), args = u3t(tree);
  if ( tag == lit[5] ) return _n_flat_add(list, args, 0);
  u3_noun kids, sep, open, extra = 0, close;
  if ( !(list->allowed & _fl_nodes) || c3n == u3r_cell(args, &args, &kids) ) return 0;
  if ( tag == lit[3] ) {
    if ( c3n == u3r_trel(args, &sep, &open, &close) ) return 0;
  }
  else if ( tag != lit[4] || !(list->allowed & _fl_wraps) ||
            c3n == u3r_qual(args, &sep, &open, &extra, &close) ) return 0;
  if ( !_n_flat_add(list, open, 0) || !_n_flat_add(list, extra, 0) ) return 0;
  while ( kids ) {
    if ( !(list->allowed & _fl_kids) || c3n == u3du(kids) ||
         !_n_flat_collect(list, lit, u3h(kids), depth + 1) ) return 0;
    kids = u3t(kids);
    if ( kids ) {
      if ( !(list->allowed & _fl_many) || !_n_flat_add(list, sep, 0) ) return 0;
    }
    else if ( !(list->allowed & _fl_last) ) return 0;
  }
  return _n_flat_add(list, close, 0);
}

u3_weak
u3n_flat_try(u3_noun cor, const u3n_prog* prog)
{
  if ( !u3R->par_p || (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram | u3o_verbose)) )
    return u3_none;
  u3_weak tree = u3r_at(6, cor);
  if ( tree == u3_none || c3n == u3du(tree) ) return u3_none;
  if ( u3h(tree) == prog->lit_u.non[5] ) return u3k(u3t(tree));
  _n_flat_list list;
  list.count = 0;
  list.remaining = c3_min(65536, u3a_open(u3R) / 8);
  list.allowed = _n_flat_allowed(cor, prog);
  if ( !(list.allowed & _fl_nodes) ||
       !_n_flat_collect(&list, prog->lit_u.non, u3r_at(6, cor), 0) ) return u3_none;

  u3_noun out = 0, *end = &out;
  for ( c3_w i = 0; i < list.count; ++i ) {
    u3_noun part = list.parts[i];
    if ( c3y == u3ud(part) ) {
      c3_w len = u3r_met(3, part);
      for ( c3_w j = 0; j < len; ++j ) {
        u3_noun *head, *tail;
        *end = u3i_defcons(&head, &tail);
        *head = u3r_byte(j, part);
        end = tail;
      }
    }
    else if ( i + 1 == list.count ) {
      *end = u3k(part);
      return out;
    }
    else end = u3i_list_prefix(end, part, 0);
  }
  *end = 0;
  return out;
}
