// Evaluate boolean Nock on all byte inputs together. Unknown leaves keep
// the inputs that reach them in the interpreter. A conditional can only
// select a branch after its test has a known, effect-free result.
// See Sections 2–3 on bitwise character classification:
// https://www.cs.sfu.ca/~cameron/parabix-study-preprint.pdf
typedef struct { c3_d yes[4], no[4]; } _n_byte_truth;
typedef struct {
  const u3n_prog* prog;
  u3_noun core, sample;
  c3_w budget, sites;
  c3_t partial;
  u3a_byte_set* set;
} _n_byte_domain;

// The compiler emits a conditional's test, yes arm and no arm in that
// order. Each recognized comparison emits a constructor and a kick at
// the next two sites, numbered backwards. Losing the position prevents
// matching any later call. A cold site leaves just its own result unknown.
static u3_funk
_n_byte_worker(const u3n_prog* prog, u3_noun core, c3_w axis, c3_w arm, c3_w index)
{
  if ( !index || index >= prog->cal_u.len_w ) return NULL;
  const u3j_site* make = prog->cal_u.sit_u + index;
  const u3j_site* call = make - 1;
  if ( make->axe != arm || call->axe != 2 || !call->ham_u ) return NULL;
  u3_funk w = call->ham_u->fun_f;
  if ( w != u3wa_gte && w != u3wa_lte && w != u3wa_gth && w != u3wa_lth ) return NULL;
  u3_weak lib = u3r_at(axis, core);
  return lib != u3_none && c3y == u3du(lib) &&
         u3n_literal_driver(lib, make, call, w) != u3_none ? w : NULL;
}

static u3_funk
_n_byte_compare(_n_byte_domain* d, u3_noun axis, u3_noun arm)
{
  if ( d->sites < 2 ) return NULL;
  c3_w index = d->sites - 1;
  const u3j_site* sites = d->prog->cal_u.sit_u;
  if ( sites[index].axe != arm || sites[index - 1].axe != 2 ) {
    d->sites = 0;
    return NULL;
  }
  d->sites -= 2;
  if ( d->sample == 14 ) axis = _n_scan_relative(axis, 3);
  if ( !_n_scan_relative(axis, 7) || d->set->count == c3_array_len(d->set->calls) )
    return NULL;
  u3_funk w = _n_byte_worker(d->prog, d->core, axis, arm, index);
  if ( w ) {
    c3_w n = d->set->count++;
    d->set->calls[n].lib = axis;
    d->set->calls[n].arm = arm;
    d->set->calls[n].index = index;
    d->set->calls[n].worker = w;
  }
  return w;
}

static c3_d
_n_byte_lo(c3_i limit)
{
  if ( limit <= 0 ) return 0;
  if ( limit >= 64 ) return UINT64_MAX;
  return ((c3_d)1 << limit) - 1;
}

static _n_byte_truth
_n_byte_predicate(_n_byte_domain* d, u3_noun fol)
{
  _n_byte_truth t = {0};
  if ( !d->budget ) {
    d->sites = 0;
    return t;
  }
  --d->budget;
  u3_noun a, b, c, lit, axis, arm;
  if ( c3y == u3r_p(fol, 1, &lit) && lit <= 1 ) {
    memset(lit ? t.no : t.yes, 255, sizeof(t.yes));
  }
  else if ( c3y == u3r_pqr(fol, 6, &a, &b, &c) ) {
    // A constant condition compiles away the unused arm.
    if ( c3y == u3r_p(a, 1, &lit) ) {
      d->sites = 0;
      if ( lit <= 1 ) return _n_byte_predicate(d, lit ? c : b);
      return t;
    }
    t = _n_byte_predicate(d, a);
    _n_byte_truth left = _n_byte_predicate(d, b);
    _n_byte_truth right = _n_byte_predicate(d, c);
    for ( c3_w i = 0; i < 4; i++ ) {
      c3_d yes = t.yes[i], no = t.no[i];
      t.yes[i] = (yes & left.yes[i]) | (no & right.yes[i]);
      t.no[i] = (yes & left.no[i]) | (no & right.no[i]);
    }
  }
  else if ( c3y == u3r_pq(fol, 5, &a, &b) &&
            c3y == u3r_p(a, 1, &lit) && lit <= 255 && _n_fold_slot(b, d->sample) ) {
    memset(t.no, 255, sizeof(t.no));
    t.yes[lit >> 6] = (c3_d)1 << (lit & 63);
    t.no[lit >> 6] ^= t.yes[lit >> 6];
  }
  else if ( _n_window_call(fol, &axis, &arm, &a, &b) && _n_scan_arg(a, &c) &&
            c == d->sample && c3y == u3r_p(_n_window_pop(b), 1, &lit) && lit <= 255 ) {
    u3_funk w = _n_byte_compare(d, axis, arm);
    if ( !w ) {
      d->partial = 1;
      return t;
    }
    c3_i limit = (c3_i)lit + (w == u3wa_lte || w == u3wa_gth);
    for ( c3_w i = 0; i < 4; i++ ) {
      c3_d low = _n_byte_lo(limit - (c3_i)(64 * i));
      t.yes[i] = (w == u3wa_lte || w == u3wa_lth) ? low : ~low;
      t.no[i] = ~t.yes[i];
    }
  }
  else d->sites = 0;
  return t;
}

c3_t
u3n_byte_singletons(const u3j_site* site, u3a_byte_set* set)
{
  if ( site->loc != u3_none || !site->pog_p ||
       (u3C.wag_h & (u3o_debug_ram | u3o_verbose | u3o_debug_cpu | u3o_trace)) )
    return 0;
  const u3n_prog* prog = u3to(u3n_prog, site->pog_p);
  if ( prog->cal_u.len_w > 64 ) return 0;
  u3_noun battery = u3h(site->bat);
  u3a_child_road* child = u3R->par_p ? (u3a_child_road*)u3R : NULL;
  // A partial alphabet stays correct as sites warm. Revisit it periodically
  // so an early input need not exercise every comparison.
  if ( child && child->byte_map.battery == battery &&
       (!child->byte_map.retry || --child->byte_map.retry) ) {
    *set = child->byte_map.set;
    if ( !(set->bits[0] | set->bits[1] | set->bits[2] | set->bits[3]) ) return 0;
    if ( u3n_byte_set_valid(site, set) ) return 1;
  }
  u3_noun fol = battery, arg, body, val, rest, test, emit;
  u3_noun sample = 6;
  if ( c3y == u3r_pq(fol, 8, &arg, &body) ) {
    // A literal gate builder binds a helper without evaluating its battery.
    if ( c3n == u3r_pq(arg, 8, &val, &rest) || c3n == u3r_p(val, 1, NULL) ||
         c3n == u3r_cell(rest, &val, &rest) || c3n == u3r_p(val, 1, NULL) ||
         !_n_fold_slot(rest, 1) ) return 0;
    fol = body;
    sample = 14;
  }
  if ( c3n == u3r_pqr(fol, 6, &test, &emit, NULL) ||
       c3n == u3r_cell(emit, &val, &rest) || !_n_fold_slot(val, sample) ||
       c3n == u3r_p(rest, 1, &val) || val ) return 0;
  // The first few maps warm the comparison sites. A short request can
  // finish before constructing an alphabet pays for itself.
  if ( child && child->byte_map.battery != battery &&
       c3y == u3a_is_ancestor(u3R, battery) ) {
    child->byte_map.battery = battery;
    child->byte_map.set = (u3a_byte_set){0};
    child->byte_map.retry = 8;
    return 0;
  }
  _n_byte_domain domain = {
    .prog = prog, .core = site->bat, .sample = sample, .budget = 96,
    .sites = prog->cal_u.len_w, .set = set
  };
  set->count = 0;
  _n_byte_truth t = _n_byte_predicate(&domain, test);
  memcpy(set->bits, t.yes, sizeof(t.yes));
  if ( child && c3y == u3a_is_ancestor(u3R, battery) ) {
    child->byte_map.battery = battery;
    child->byte_map.set = *set;
    child->byte_map.retry = domain.partial ? 32 : 0;
  }
  return !!(t.yes[0] | t.yes[1] | t.yes[2] | t.yes[3]);
}

c3_t
u3n_byte_set_valid(const u3j_site* site, const u3a_byte_set* set)
{
  if ( site->loc != u3_none || !site->pog_p ||
       (u3C.wag_h & (u3o_debug_ram | u3o_verbose | u3o_debug_cpu | u3o_trace)) )
    return 0;
  const u3n_prog* prog = u3to(u3n_prog, site->pog_p);
  for ( c3_w j = 0; j < set->count; ++j ) {
    if ( _n_byte_worker(prog, site->bat, set->calls[j].lib, set->calls[j].arm,
                        set->calls[j].index) !=
         set->calls[j].worker ) return 0;
  }
  return 1;
}
