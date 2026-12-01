// A tagged matcher can reject a tuple as soon as its first literal differs.
// Compile that necessary condition from the Nock arms. Other alternatives,
// including their diagnostics and effects, retain their ordinary evaluation.
// https://moscova.inria.fr/~maranget/papers/ml05e-maranget.pdf

// A quoted source position only contributes to the trace of a failed call.
static u3_noun
_n_reject_body(u3_noun f)
{
  u3_noun hint, clue, next;
  while ( c3y == u3r_pq(f, 11, &hint, &next) &&
          c3y == u3r_p(hint, c3__spot, &clue) && c3y == u3r_p(clue, 1, NULL) )
    f = next;
  return f;
}

static c3_t
_n_reject_slot(u3_noun f, u3_noun axis)
{
  u3_noun a;
  return c3y == u3r_p(_n_reject_body(f), 0, &a) && a == axis;
}

static c3_t
_n_reject_quote(u3_noun f, u3_noun val)
{
  u3_noun a;
  return c3y == u3r_p(_n_reject_body(f), 1, &a) && a == val;
}

static c3_t
_n_reject_eq0(u3_noun f, u3_noun axis)
{
  u3_noun a, b;
  return c3y == u3r_pq(_n_reject_body(f), 5, &a, &b) &&
         _n_reject_quote(a, 0) && _n_reject_slot(b, axis);
}

static c3_t
_n_reject_cell(u3_noun f, u3_noun axis)
{
  u3_noun a;
  return c3y == u3r_p(_n_reject_body(f), 3, &a) && _n_reject_slot(a, axis);
}

static c3_t
_n_reject_if(u3_noun f, u3_noun* test, u3_noun* yes, u3_noun* no)
{
  return c3y == u3r_pqr(_n_reject_body(f), 6, test, yes, no);
}

// Given [result subject], return zero when result is zero.
static c3_t
_n_reject_result(u3_noun f)
{
  u3_noun test, yes;
  return _n_reject_if(f, &test, &yes, NULL) && _n_reject_eq0(test, 2) &&
         _n_reject_quote(yes, 0);
}

static c3_t
_n_reject_edit(u3_noun f, u3_noun dst, u3_noun src, u3_noun* base)
{
  u3_noun edit, value;
  return c3y == u3r_pq(_n_reject_body(f), 10, &edit, base) &&
         c3y == u3r_p(edit, dst, &value) && _n_reject_slot(value, src);
}

// The tuple helper has subject [helper matcher]. For two or more fields
// and a cell value it matches their heads. A zero there returns zero.
static u3_weak
_n_reject_tuple(u3_noun f, c3_w pat, c3_w val)
{
  u3_noun bind, result, quote, call, core, loop, test, right, a, b, c;
  if ( c3n == u3r_pq(_n_reject_body(f), 8, &bind, &result) || !_n_reject_result(result) ||
       c3n == u3r_pq(_n_reject_body(bind), 8, &quote, &call) ||
       c3n == u3r_p(_n_reject_body(quote), 1, &loop) ||
       c3n == u3r_pq(_n_reject_body(call), 9, &a, &core) || a != 2 || !_n_reject_slot(core, 1) )
    return u3_none;

  c3_w fields = 2 * pat + 1;
  c3_w list = u3x_peg(3, fields), value = u3x_peg(3, val);
  if ( !_n_reject_if(loop, &test, NULL, &right) || !_n_reject_eq0(test, list) ||
       !_n_reject_if(right, &test, NULL, &right) || !_n_reject_if(test, &a, &b, &c) ||
       !_n_reject_cell(a, list) || !_n_reject_eq0(b, 2 * list + 1) || !_n_reject_quote(c, 1) ||
       !_n_reject_if(right, &test, NULL, &right) || !_n_reject_if(test, &a, &b, &c) ||
       !_n_reject_cell(a, value) || !_n_reject_quote(b, 1) || !_n_reject_quote(c, 0) ||
       c3n == u3r_pq(_n_reject_body(right), 8, &call, &result) || !_n_reject_result(result) ||
       c3n == u3r_pq(_n_reject_body(call), 9, &a, &core) || a != 2 ||
       !_n_reject_edit(core, pat, 2 * list, &core) ||
       !_n_reject_edit(core, val, 2 * value, &core) || !_n_reject_slot(core, 3) )
    return u3_none;
  return loop;
}

// Read the ordered tests on one slot. A bare atom cannot equal a tagged
// cell. For a tagged test only the first occurrence selects its body.
static u3_weak
_n_reject_plan(u3_noun f)
{
  u3_noun tags[32], bodies[32], pat = 0, val = 0, literal = u3_none;
  c3_w count = 0;
  u3_noun test, yes, next, a, b, c, axis, tag;
  for ( c3_w i = 0; i < 64 && count < c3_array_len(tags) && _n_reject_if(f, &test, &yes, &next); ++i ) {
    c3_t cell = _n_reject_if(test, &a, &b, &c);
    if ( cell ) {
      if ( !_n_reject_quote(c, 1) || c3n == u3r_p(_n_reject_body(a), 3, &a) ||
           c3n == u3r_p(_n_reject_body(a), 0, &axis) ) break;
      test = b;
    }
    if ( c3n == u3r_pq(_n_reject_body(test), 5, &a, &b) ||
         c3n == u3r_p(_n_reject_body(a), 1, &tag) || c3n == u3a_is_cat(tag) ||
         c3n == u3r_p(_n_reject_body(b), 0, &c) ) break;
    if ( !cell ) axis = c;
    if ( axis < 3 || axis > 4095 || (cell && c != 2 * axis) || (pat && pat != axis) ) break;
    pat = axis;
    f = next;
    if ( !cell ) continue;
    c3_w j = 0;
    while ( j < count && tags[j] != tag ) ++j;
    if ( j != count ) continue;
    tags[count] = tag;
    bodies[count++] = yes;
    if ( literal == u3_none && _n_reject_if(yes, &test, NULL, &c) && _n_reject_quote(c, 0) &&
         c3y == u3r_pq(_n_reject_body(test), 5, &a, &b) && _n_reject_slot(b, 4 * pat + 3) &&
         c3y == u3r_p(_n_reject_body(a), 0, &c) && c >= 3 && c <= 4095 ) {
      val = c;
      literal = tag;
    }
  }
  if ( literal == u3_none || u3x_cap(pat) != 3 || u3x_cap(val) != 3 ) return u3_none;
  // Replacing one input must preserve the other and the matcher battery.
  c3_w root = c3_max(pat, val), other = c3_min(pat, val);
  if ( (root >> (u3x_dep(root) - u3x_dep(other))) == other ) return u3_none;
  for ( c3_w i = 0; i < count; ++i ) {
    u3_weak loop = _n_reject_tuple(bodies[i], pat, val);
    if ( loop != u3_none )
      return u3nq(u3nc(pat, val), literal, tags[i], u3k(loop));
  }
  return u3_none;
}

static const u3n_prog*
_n_reject_soft(const u3n_prog* prog, u3_noun battery)
{
  for ( c3_w i = 0; i < prog->cal_u.len_w; ++i ) {
    const u3j_site* site = &prog->cal_u.sit_u[i];
    if ( site->axe == 2 && site->bat == battery && site->pog_p &&
         c3y == u3j_site_unregistered(site) ) return u3to(u3n_prog, site->pog_p);
  }
  return NULL;
}

static c3_t
_n_reject_miss(u3_noun cor, const u3n_prog* prog, u3_noun plan)
{
  if ( !u3R->par_p || (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram | u3o_verbose)) )
    return 0;
  u3_noun axes, literal, tuple, loop;
  u3x_qual(plan, &axes, &literal, &tuple, &loop);
  u3_weak pat = u3r_at(u3h(axes), cor), val = u3r_at(u3t(axes), cor);
  if ( pat == u3_none || val == u3_none || c3n == u3du(pat) ) return 0;
  c3_t nested = u3h(pat) == tuple;
  if ( nested ) {
    u3_noun fields = u3t(pat);
    if ( c3n == u3du(fields) || c3n == u3du(u3t(fields)) || c3n == u3du(val) ) return 0;
    pat = u3h(fields);
    val = u3h(val);
  }
  u3_noun arg;
  if ( c3n == u3r_p(pat, literal, &arg) || c3n == u3du(arg) || c3n == u3a_is_cat(val) ||
       c3n == u3a_is_cat(u3t(arg)) || val == u3t(arg) ) return 0;
  if ( !nested ) return 1;
  const u3n_prog* inner = _n_reject_soft(prog, loop);
  return inner && _n_reject_soft(inner, u3h(cor)) == prog;
}
