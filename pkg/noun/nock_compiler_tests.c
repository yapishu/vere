/// Differential tests for the Nock compiler. The oracle evaluates the
// terminating subset used by the generator directly on nouns.

#include "jets/w.h"
#include "noun.h"

static c3_h seed = 0xa2c87f19;
static c3_h cases, exits;

static c3_w
_rand(void)
{
  seed ^= seed << 13;
  seed ^= seed >> 17;
  return seed ^= seed << 5;
}

static u3_noun
_slot(u3_atom axis)
{
  return u3nc(0, axis);
}

static u3_noun
_lit(u3_noun val)
{
  return u3nc(1, val);
}

static u3_noun
_tag(c3_w i)
{
  switch ( i % 8 ) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 255;
    case 3: return 256;
    case 4: return 65535;
    case 5: return 65536 + i;
    case 6: return u3i_chub(0xabc00000000ULL + i);
    default: return u3nc(i, u3i_string("tag"));
  }
}

static u3_noun
_tree(c3_w depth)
{
  if ( !depth || !(_rand() % 3) ) return _tag(_rand() % 32);
  u3_noun left = _tree(depth - 1);
  return u3nc(left, _tree(depth - 1));
}

// Replace at an axis by rebuilding the path from borrowed children.
static u3_weak
_ref_edit(u3_noun old, u3_atom axis, c3_w depth, u3_noun value)
{
  if ( !depth ) return u3k(value);
  if ( c3n == u3du(old) ) return u3_none;
  c3_t tail = u3r_bit(depth - 1, axis);
  u3_weak sub = _ref_edit(tail ? u3t(old) : u3h(old), axis, depth - 1, value);
  if ( sub == u3_none ) return sub;
  return tail ? u3nc(u3k(u3h(old)), sub) : u3nc(sub, u3k(u3t(old)));
}

// Return an owned noun or u3_none for an ordinary Nock crash.
static u3_weak
_eval(u3_noun bus, u3_noun fol)
{
  u3_noun op = u3h(fol), arg = u3t(fol), a, b;
  if ( c3y == u3du(op) ) {
    if ( (a = _eval(bus, op)) == u3_none ) return a;
    b = _eval(bus, arg);
    if ( b != u3_none ) return u3nc(a, b);
    u3z(a);
    return b;
  }
  switch ( op ) {
    case 0: {
      if ( !arg ) return u3_none;
      c3_w bits = u3r_met(0, arg) - 1;
      while ( bits ) {
        if ( c3n == u3du(bus) ) return u3_none;
        --bits;
        bus = u3r_bit(bits, arg) ? u3t(bus) : u3h(bus);
      }
      return u3k(bus);
    }
    case 1:
      return u3k(arg);
    case 2: {
      if ( (a = _eval(bus, u3h(arg))) == u3_none ) return a;
      b = _eval(bus, u3t(arg));
      u3_weak result = (b == u3_none) ? u3_none : _eval(a, b);
      if ( b != u3_none ) u3z(b);
      u3z(a);
      return result;
    }
    case 3:
    case 4:
      if ( (a = _eval(bus, arg)) == u3_none ) return a;
      if ( op == 4 && c3y == u3ud(a) ) return u3i_vint(a);
      b = op == 3 ? u3du(a) : u3_none;
      u3z(a);
      return b;
    case 5:
      if ( (a = _eval(bus, u3h(arg))) == u3_none ) return a;
      b = _eval(bus, u3t(arg));
      if ( b != u3_none ) {
        u3_noun same = u3r_sing(a, b);
        u3z(b);
        b = same;
      }
      u3z(a);
      return b;
    case 6:
      if ( (a = _eval(bus, u3h(arg))) == u3_none ) return a;
      if ( a <= 1 ) return _eval(bus, a ? u3t(u3t(arg)) : u3h(u3t(arg)));
      u3z(a);
      return u3_none;
    case 7:
    case 8:
      if ( (a = _eval(bus, u3h(arg))) == u3_none ) return a;
      if ( op == 8 ) a = u3nc(a, u3k(bus));
      b = _eval(a, u3t(arg));
      u3z(a);
      return b;
    case 9: {
      if ( (a = _eval(bus, u3t(arg))) == u3_none ) return a;
      u3_weak arm = u3h(arg) ? u3r_at(u3h(arg), a) : u3_none;
      b = (arm != u3_none && c3y == u3du(arm)) ? _eval(a, arm) : u3_none;
      u3z(a);
      return b;
    }
    case 10: {
      u3_noun spec = u3h(arg), axis = u3h(spec);
      if ( (a = _eval(bus, u3t(arg))) == u3_none ) return a;
      b = _eval(bus, u3t(spec));
      u3_weak out = u3_none;
      if ( b != u3_none ) {
        if ( axis ) out = _ref_edit(a, axis, u3r_met(0, axis) - 1, b);
        u3z(b);
      }
      u3z(a);
      return out;
    }
    case 11: // All generated hints are %memo with a literal clue.
      return _eval(bus, u3t(arg));
    default: abort();
  }
}

static u3_noun
_memo(u3_noun fol)
{
  return u3nt(11, u3nc(c3__memo, _lit(0)), fol);
}

// A persistent memo around the same scry must observe each virtual namespace.
static void
_memo_scry(void)
{
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun clue = i ? u3nt(c3__clay, c3__ford, 0) : u3nc(1, 2);
    u3_noun body = u3nt(12, _slot(1), _slot(2));
    body = u3nq(6, u3nc(3, _slot(1)), body, _lit(0));
    u3_noun hint = u3nt(11, u3nc(c3__memo, _lit(clue)), body);

    for ( u3_noun val = 71; val <= 72; val++ ) {
      u3_noun gate = u3nt(_lit(u3nt(0, 0, val)), 0, 0);
      u3_noun got = u3m_soft_run(gate, u3n_nock_on, u3nc(4, 5), u3k(hint));
      u3_assert(c3y == u3du(got) && 0 == u3h(got) && val == u3t(got));
      u3z(got);
    }
    u3z(hint);
  }
}

static u3_noun
_chain(c3_w count, c3_t guard, c3_w axis)
{
  u3_noun rest = _lit(999);
  while ( count ) {
    --count;
    u3_noun val = _lit(_tag(count));
    u3_noun test = count & 1 ? u3nt(5, val, _slot(axis)) : u3nt(5, _slot(axis), val);
    if ( guard ) test = u3nq(6, u3nc(3, _slot(2)), test, _lit(1));
    rest = u3nq(6, test, u3nc(_lit(count), _slot(1)), rest);
  }
  return rest;
}

static u3_noun
_formula(c3_w depth)
{
  if ( !depth ) return (_rand() & 1) ? _slot(_rand() % 9) : _lit(_tree(1));
  unsigned op = _rand() % 12;
  if ( op == 0 ) return _chain(3 + _rand() % 7, depth & 1, 4);
  u3_noun a = _formula(depth - 1);
  switch ( op ) {
    case 1: return _memo(a);
    case 2: return u3nc(3, a);
    case 3: return u3nc(4, a);
    case 4: return u3nc(a, _formula(depth - 1));
    case 5: return u3nt(5, a, _formula(depth - 1));
    case 6: return u3nt(7, a, _formula(depth - 1));
    case 7: return u3nt(8, a, _formula(depth - 1));
    case 8: return u3nq(6, a, _slot(1), _slot(0));
    default: {
      u3_noun test = u3nc(3, _slot(1 + _rand() % 8));
      return u3nq(6, test, a, _formula(depth - 1));
    }
  }
}

static u3_noun
_burn_twice(u3_noun pair)
{
  u3p(u3n_prog) prog = u3n_find(0, u3t(pair));
  u3_noun cold = u3n_burn(prog, u3k(u3h(pair)));
  u3_noun warm = u3n_burn(prog, u3k(u3h(pair)));
  u3_assert(c3y == u3r_sing(cold, warm));
  // The nested road grows in the opposite direction. Re-enter through find
  // so jet and memo sites belong to the active road.
  u3m_hate(0);
  prog = u3n_find(0, u3t(pair));
  u3_noun nested = u3m_love(u3n_burn(prog, u3k(u3h(pair))));
  u3_assert(c3y == u3r_sing(cold, nested));
  u3z(cold);
  u3z(warm);
  return nested;
}

static c3_t
_matches(u3_weak expected, u3_noun result)
{
  if ( expected == u3_none ) return u3h(result) == c3__exit;
  return u3h(result) == 0 && c3y == u3r_sing(expected, u3t(result));
}

static void
_check(u3_noun bus, u3_noun fol)
{
  u3_weak ref = _eval(bus, fol);
  u3_noun pair = u3nc(bus, fol);
  u3_noun gon = u3m_soft(0, _burn_twice, u3k(pair));
  ++cases;
  if ( u3_none == ref ) ++exits;
  if ( !_matches(ref, gon) ) {
    fprintf(stderr, "nock-compiler-test case %u seed %08x\n", cases, seed);
    u3m_p("input", pair);
    u3m_p("actual", gon);
    if ( ref != u3_none ) u3m_p("expected", ref);
    abort();
  }
  if ( ref != u3_none ) u3z(ref);
  u3z(pair);
  u3z(gon);
}

// A shared subtree at each level reaches every axis with modest allocation.
static u3_noun
_full(c3_w depth)
{
  u3_noun tree = 42;
  while ( depth-- ) tree = u3nc(u3k(tree), tree);
  return tree;
}

// Distinct leaves make swapped head/tail traversals visible to the oracle.
static u3_noun
_numbered(c3_w depth, c3_w axis)
{
  if ( !depth ) return axis;
  return u3nc(_numbered(depth - 1, axis * 2), _numbered(depth - 1, axis * 2 + 1));
}

static u3_noun
_bind_test(u3_noun value, u3_atom axis, u3_noun yes, u3_noun no)
{
  return u3nt(8, value, u3nq(6, u3nt(5, _slot(2), _slot(axis)), yes, no));
}

static void
_bind_equal_cases(void)
{
  u3_noun bus = _numbered(4, 1);
  c3_w axes[] = {2, 3, 4, 5, 6, 7, 15, 65535, 65536};
  for ( size_t i = 0; i < c3_array_len(axes); ++i ) {
    for ( c3_w side = 0; side < 2; ++side ) {
      u3_noun edit = u3nt(10, u3nc(2, _slot(2)), _slot(3));
      u3_noun yes = side ? edit : _slot(1);
      u3_noun no = side ? _slot(1) : edit;
      u3_noun fol = _bind_test(_slot(2), axes[i], yes, no);
      _check(u3k(bus), u3k(fol));
      _check(u3k(bus), u3nc(fol, _slot(1)));
    }
  }
  // The comparison bails when its field is missing. Only the chosen arm runs.
  _check(42, _bind_test(_slot(1), 6, _slot(2), _slot(3)));
  _check(u3nc(42, 7), _bind_test(_lit(42), 6, _slot(2), _slot(0)));
  _check(u3nc(42, 7), _bind_test(_lit(41), 6, _slot(0), _slot(3)));
  // A two-byte branch offset skips the entire arm when the values differ.
  u3_noun wide = _lit(0);
  for ( c3_w i = 0; i < 300; ++i ) wide = u3nc(_lit(i), wide);
  u3_noun fol = _bind_test(_lit(42), 3, wide, _slot(1));
  _check(42, u3k(fol));
  _check(bus, fol);

  // The bound computation observes the active scry namespace on every call.
  u3_noun scry = u3nt(12, _slot(1), _slot(2));
  fol = _bind_test(scry, 6, _lit(99), _slot(2));
  for ( u3_noun val = 71; val <= 72; ++val ) {
    u3_noun gate = u3nt(_lit(u3nt(0, 0, val)), 0, 0);
    u3_noun got = u3m_soft_run(gate, u3n_nock_on, u3nc(71, 5), u3k(fol));
    u3_assert(0 == u3h(got) && (val == 71 ? 99 : 72) == u3t(got));
    u3z(got);
  }
  u3z(fol);
}

// The gate returns its sample. Exercise both ownership modes, a failing slot,
// a failing arm, and a literal table large enough for short indices.
static void
_sample_pair_cases(void)
{
  const c3_w axes[] = {1, 3, 6, 7, 13, 15, 65535};
  u3_noun chain = _lit(0);
  for ( c3_w i = 0; i < 300; i++ ) {
    u3_noun a = _slot(axes[i % c3_array_len(axes)]);
    u3_noun b = i & 1 ? _slot(6) : _lit(u3nc(i, 42));
    u3_noun sample = i & 2 ? u3nc(a, b) : u3nc(b, a);
    u3_noun target = u3nt(9, 2, _slot(2));
    u3_noun call = u3nt(9, 2, u3nt(10, u3nc(6, sample), target));
    u3_noun maker = u3nc(_lit(_slot(i % 11 ? 6 : 0)), u3nc(_lit(17), _slot(1)));
    u3_noun bus = u3nc(u3nc(maker, 0), u3nc(18, u3nc(19, 20)));
    _check(u3k(bus), u3k(call));
    _check(bus, u3nc(u3k(call), _slot(1)));
    chain = u3nc(call, chain);
  }
  u3_noun maker = u3nc(_lit(_slot(6)), u3nc(_lit(17), _slot(1)));
  _check(u3nc(u3nc(maker, 0), _full(16)), chain);
}

static void
_edit_pair_cases(void)
{
  const c3_w axes[][2] = {{1, 2}, {2, 1}, {6, 6}, {6, 12}, {12, 6},
                          {28, 59}, {65535, 14}, {29, 65536}};
  u3_noun tree = _numbered(6, 1);
  for ( size_t i = 0; i < c3_array_len(axes); ++i ) {
    for ( c3_w mode = 0; mode < 4; ++mode ) {
      u3_noun a = mode & 1 ? _lit(u3nc(41, 42)) : _slot(7);
      u3_noun b = mode & 2 ? _lit(99) : _slot(6);
      u3_noun inner = u3nt(10, u3nc(axes[i][0], a), _slot(3));
      u3_noun outer = u3nt(10, u3nc(axes[i][1], b), inner);
      _check(u3k(tree), u3k(outer));
      _check(u3k(tree), u3nc(outer, _slot(1)));
    }
  }
  // Exercise byte and short literal indices in the same compiled program.
  u3_noun list = _lit(0);
  for ( c3_w i = 0; i < 260; ++i ) {
    u3_noun inner = u3nt(10, u3nc(2, _lit(i)), _slot(1));
    list = u3nc(u3nt(10, u3nc(3, _slot(2)), inner), list);
  }
  _check(tree, list);
}

/* A different leaf value at every axis distinguishes the two directions.
** Exercise both the consuming slot and a retained subject in autocons.
*/
static void
_check_short_axes(void)
{
  u3_noun tree = _numbered(15, 1);
  unsigned invalid = 0;
  for ( c3_w axis = 1; axis <= 65535; ++axis ) {
    c3_w bit = 1;
    while ( bit <= (axis >> 1) ) bit <<= 1;
    u3_noun expected = tree;
    for ( c3_w step = bit >> 1; step; step >>= 1 ) {
      expected = (axis & step) ? u3t(expected) : u3h(expected);
    }
    u3_noun formula = _slot(axis);
    u3_noun result = u3n_nock_on(u3k(tree), formula);
    u3_assert(result == expected);
    u3z(result);
    // An autocons keeps the subject while evaluating its first formula.
    result = u3n_nock_on(u3k(tree), u3nc(_slot(axis), _lit(9)));
    u3_assert(u3h(result) == expected && u3t(result) == 9);
    u3z(result);
    // A truncated tree fails at each successive hop on specialized axes.
    c3_w prefix = axis >> 4;
    if ( !(prefix & (prefix + 1)) ) {
      for ( c3_w depth = 0, step = bit; step > 1; ++depth, step >>= 1 ) {
        _check(_full(depth), _slot(axis));
        ++invalid;
      }
    }
    if ( (axis & 1023) == 1023 ) u3n_reclaim();
  }
  u3z(tree);
  fprintf(stderr, "short-axis check: 65535 axes, 131070 products, %u expected exits\n", invalid);
}

static c3_w logged[8], logs;

static void
_log(u3_noun msg)
{
  u3_assert(logs < 8);
  logged[logs++] = msg;
  u3z(msg);
}

// The clue runs on every call. A repeated expensive arm hits the original
// whole-formula key and skips its effect. The cheap arm returns its slot.
//
static void
_memo_decision(void)
{
  u3m_hate(0);
  u3_noun clue = u3nt(11, u3nc(c3__slog, _lit(51)), _lit(0));
  u3_noun hard = u3nt(11, u3nc(c3__slog, _lit(52)), _slot(3));
  u3_noun test = u3nt(5, _lit(0), _slot(2));
  u3_noun body = u3nq(6, test, _slot(3), hard);
  u3_noun fol = u3nt(11, u3nc(c3__memo, clue), u3k(body));
  u3_noun bus = u3nc(1, 42);
  logs = 0;
  u3C.slog_f = _log;
  u3_assert(17 == u3n_nock_on(u3nc(0, 17), u3k(fol)));
  u3_assert(42 == u3n_nock_on(u3k(bus), u3k(fol)));
  u3_assert(42 == u3n_nock_on(u3k(bus), fol));
  u3_assert(logs == 4 && logged[0] == 51 && logged[1] == 51 &&
            logged[2] == 52 && logged[3] == 51);
  u3_noun key = u3z_key_2(144 + c3__nock, bus, body);
  u3_assert(42 == u3z_find(u3z_memo_toss, key));
  u3z(key); u3z(bus); u3z(body);

  // An effectful decision stays inside the memo and runs once on a miss.
  test = u3nt(11, u3nc(c3__slog, _lit(53)), _slot(2));
  fol = _memo(u3nq(6, test, _lit(11), _lit(12)));
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_assert(12 == u3n_nock_on(u3nc(1, 0), u3k(fol)));
  }
  u3_assert(logs == 5 && logged[4] == 53);
  u3z(fol);
  u3C.slog_f = 0;
  logs = 0;
  u3z(u3m_love(0));

  // Reach each arm of three nested memo decisions with the cheap branch
  // on either side. The innermost increment goes through the memo site.
  for ( c3_h sides = 0; sides < 8; sides++ ) {
    u3_noun tree = u3nc(4, _slot(15));
    for ( c3_h i = 3; i-- > 0; ) {
      u3_noun test = _slot((4U << i) - 2);
      u3_noun leaf = _lit(10 + i);
      tree = (sides & (1U << i)) ? u3nq(6, test, leaf, tree)
                                 : u3nq(6, test, tree, leaf);
    }
    fol = _memo(tree);
    for ( c3_h bits = 0; bits < 8; bits++ ) {
      _check(u3nq(bits & 1, (bits >> 1) & 1, bits >> 2, 41), u3k(fol));
    }
    u3z(fol);
  }
}

static void
_effects(void)
{
  u3_noun fol = _slot(0);
  for ( c3_w i = 5; i > 0; --i ) {
    u3_noun test = u3nt(5, _slot(2), _lit(i));
    u3_noun report = u3nt(11, u3nc(c3__slog, _lit(i)), _slot(3));
    fol = u3nq(6, test, report, fol);
  }
  // The winning arm runs on each evaluation. The failing default is lazy.
  u3C.slog_f = _log;
  u3_noun gon = u3m_soft(0, _burn_twice, u3nc(u3nc(4, 123), u3k(fol)));
  u3_assert(u3h(gon) == 0 && u3t(gon) == 123 && logs == 3);
  for ( c3_w i = 0; i < logs; ++i ) {
    u3_assert(logged[i] == 4);
  }
  u3z(gon);
  gon = u3m_soft(0, _burn_twice, u3nc(u3nc(6, 123), fol));
  u3_assert(u3h(gon) == c3__exit && logs == 3);
  u3z(gon);
  u3C.slog_f = 0;

  fol = _lit(0);
  for ( c3_w i = 6; i > 0; --i ) {
    u3_noun test = u3nt(5, _slot(2), _lit(i));
    u3_noun arm = u3nt(11, u3nc(c3__spot, _lit(i)), _slot(0));
    fol = u3nq(6, test, arm, fol);
  }
  gon = u3m_soft_run(0, u3n_nock_on, u3nc(3, 0), fol);
  u3_noun expected = u3nc(2, u3nc(u3nc(c3__spot, 3), 0));
  if ( c3n == u3r_sing(expected, gon) ) {
    u3m_p("expected trace", expected);
    u3m_p("actual trace", gon);
    abort();
  }
  u3z(expected);
  u3z(gon);
  // A Nock hint spelling the internal tag has ordinary user-hint semantics.
  _check(123, u3nt(11, c3_s4('j','m','p','s'), _slot(1)));
}

static void
_trace_frames(void)
{
  u3m_hate(0);
  u3_noun saved = 0, frame = 0;
  for ( c3_w pass = 0; pass < 3; pass++ ) {
    u3_noun expected = 0;
    for ( c3_w i = 0; i < 24; i++ ) {
      u3t_push_hint(c3__spot, u3nc(pass, i));
      expected = u3nc(u3nc(c3__spot, u3nc(pass, i)), expected);
      u3_assert(u3r_mug(u3R->bug.tax) == u3r_mug(expected));
    }
    if ( pass == 0 ) saved = u3k(u3R->bug.tax);
    if ( pass == 1 ) frame = u3k(u3h(u3R->bug.tax));
    for ( c3_w i = 0; i < 24; i++ ) u3t_drop();
    u3_assert(u3R->bug.tax == 0);
    u3z(expected);
  }
  for ( c3_w i = 24; i--; ) {
    u3_noun top = u3h(saved);
    u3_assert(u3h(top) == c3__spot && u3h(u3t(top)) == 0 && u3t(u3t(top)) == i);
    u3_noun next = u3k(u3t(saved));
    u3z(saved);
    saved = next;
  }
  u3_assert(u3h(frame) == c3__spot && u3h(u3t(frame)) == 1 && u3t(u3t(frame)) == 23);
  u3z(frame);
  u3m_grab();
  u3a_reclaim();
  u3z(u3m_love(0));

  for ( c3_w axis = 0; axis <= 1; axis++ ) {
    u3_noun inner = u3nt(11, u3nc(c3__mean, _slot(axis)), _slot(0));
    u3_noun fol = u3nt(11, u3nc(c3__spot, _lit(u3nc(2, 3))), inner);
    u3_noun got = u3m_soft_run(0, u3n_nock_on, u3nc(4, 5), fol);
    u3_noun trace = u3nc(u3nt(c3__spot, 2, 3), 0);
    if ( axis ) trace = u3nc(u3nt(c3__mean, 4, 5), trace);
    u3_noun want = u3nc(2, trace);
    u3_assert(c3y == u3r_sing(got, want));
    u3z(want); u3z(got);
  }
}

static void
_indexed(void)
{
  // Duplicate tags, hash collisions, non-direct subjects, failed guards,
  // wide skips and literal-pool indexes. Each arm has a distinct product.
  u3_noun fol = _lit(54321);
  for ( c3_w i = 120; i-- > 0; ) {
    u3_noun test = u3nt(5, _slot(4), _lit(0x120000 + 97 * (i % 101)));
    test = u3nq(6, u3nc(3, _slot(2)), test, _lit(1));
    u3_noun arm = u3nc(_lit(i + 80000), u3nc(_lit(i + 90000), _slot(3)));
    fol = u3nq(6, test, arm, fol);
  }
  fol = u3nc(_memo(fol), _slot(2));
  for ( c3_w i = 0; i < 110; ++i ) {
    _check(u3nc(u3nc(0x120000 + 97*i, i), 0), u3k(fol));
  }
  _check(u3nc(u3nc(u3nc(2, 3), 4), 5), u3k(fol));
  _check(u3nc(u3nc(u3i_string("indirect atom"), 0), 0), u3k(fol));
  _check(u3nc(0, 5), u3k(fol));
  _check(0, fol);
}

// Each pattern is either a literal on the subject fragment or a literal on
// its head guarded by cellhood. Reverse operands to cover both Nock shapes.
static u3_noun
_mixed_test(c3_w base, c3_w axis, c3_t cell, c3_t reverse, u3_noun key)
{
  u3_noun lhs = _slot(axis), rhs = _lit(key);
  u3_noun eq = reverse ? u3nt(5, rhs, lhs) : u3nt(5, lhs, rhs);
  return cell ? u3nq(6, u3nc(3, _slot(base)), eq, _lit(1)) : eq;
}

static u3_noun
_at_axis(c3_w axis, u3_noun val)
{
  while ( axis > 1 ) {
    val = (axis & 1) ? u3nc(axis, val) : u3nc(val, axis);
    axis >>= 1;
  }
  return val;
}

// Retained subjects, consuming slots, overlapping reads, and a failing read
// on either arm. The reference evaluator walks each axis independently.
// Retarget nested tables through folded branches and memo skips. The outer
// selector covers small paths and paths compiled as ordinary slot reads.
static void
_indexed_paths(void)
{
  const c3_w axes[] = {2, 3, 65535, 65536};
  for ( c3_w i = 0; i < sizeof(axes) / sizeof(*axes); i++ ) {
    c3_w axis = axes[i];
    u3_noun outer = _slot(0);
    for ( c3_w x = 4; x-- > 0; ) {
      u3_noun inner = _lit(91);
      for ( c3_w y = 4; y-- > 0; ) {
        u3_noun test = u3nt(5, _slot(axis), _lit(y));
        inner = u3nq(6, test, _lit(4*x + y), inner);
      }
      u3_noun test = _mixed_test(axis >> 1, axis, 1, x & 1, x);
      outer = u3nq(6, test, _memo(inner), outer);
    }
    for ( c3_w tag = 0; tag <= 4; tag++ ) {
      _check(_at_axis(axis, tag), u3k(outer));
    }
    _check(0, outer);
  }
}

static void
_projection_cases(void)
{
  const c3_h axes[] = {4, 6, 14, 126, 255, 256, 1023, 16382};
  u3_noun values[] = {0, 1, 42, 256, 65535, 65536, u3i_chub(1ULL << 56),
                      u3i_string("an indirect atom on either loom"), u3nc(42, 42)};
  for ( size_t i = 0; i < sizeof(axes)/sizeof(*axes); ++i ) {
    c3_h base = axes[i];
    u3_noun subject = _at_axis(base, _numbered(2, 1));
    for ( c3_h first = 0; first < 3; ++first ) {
      c3_h axis = first ? 2 * base + first - 1 : base;
      c3_h arms[] = {base, 2 * base, 2 * base + 1, 4 * base + 2, 3, 0};
      for ( size_t j = 0; j < sizeof(arms)/sizeof(*arms); ++j ) {
        c3_h field = arms[j];
        u3_noun arm = _slot(field);
        u3_noun pair = u3nc(_slot(axis), u3k(arm));
        _check(u3k(subject), u3k(pair));
        _check(u3k(subject), u3nc(pair, _slot(1)));
        for ( size_t k = 0; k <= sizeof(values)/sizeof(*values); ++k ) {
          u3_noun test = k ? u3nt(5, _slot(axis), _lit(u3k(values[k - 1])))
                           : u3nc(3, _slot(axis));
          u3_noun nested = u3nq(6, u3nc(3, _slot(base)), u3k(arm), _slot(2));
          u3_noun fol = u3nq(6, test, nested, u3nc(u3k(arm), _slot(1)));
          _check(u3k(subject), u3k(fol));
          _check(_at_axis(axis, k ? u3k(values[k - 1]) : 0), u3k(fol));
          _check(0, fol);
        }
        u3z(arm);
      }
    }
    u3z(subject);
  }
  // Reconstructing a cell from its children also checks that it is a cell.
  const c3_w parents[] = {1, 3, 255, 256, 65535, 65536, 0x3fffffff};
  for ( size_t i = 0; i < c3_array_len(parents); ++i ) {
    c3_w parent = parents[i];
    u3_noun pair = u3nc(_slot(2 * parent), _slot(2 * parent + 1));
    _check(_at_axis(parent, u3nc(17, 23)), u3k(pair));
    _check(_at_axis(parent, 17), u3k(pair));
    _check(_at_axis(parent, 17), u3nc(pair, _slot(1)));
  }
  // Both edges into a wide conditional are reachable. One arm starts
  // with a retained slot and the other with a consuming slot.
  for ( unsigned depth = 8; depth <= 14; depth += 6 ) {
    u3_noun padding = _lit(1024);
    for ( unsigned i = 0; i < depth; ++i ) padding = u3nc(u3k(padding), padding);
    u3_noun test = u3nt(5, _slot(14), _lit(0));
    u3_noun fol = u3nq(6, test, u3nc(_slot(15), padding), _slot(7));
    _check(_at_axis(14, 0), u3k(fol));
    _check(_at_axis(14, 1), fol);
  }
  // The trailing literal pool puts the equality operand above index 255.
  u3_noun padding = _lit(1000000);
  for ( unsigned i = 0; i < 9; ++i ) padding = u3nc(u3k(padding), padding);
  u3_noun test = u3nt(5, _slot(14), _lit(u3k(values[7])));
  u3_noun fol = u3nc(u3nq(6, test, _slot(15), _slot(7)), padding);
  _check(_at_axis(14, u3i_string("an indirect atom on either loom")), u3k(fol));
  _check(_at_axis(14, u3nc(42, 42)), fol);
  for ( size_t i = 0; i < sizeof(values)/sizeof(*values); ++i ) u3z(values[i]);
}

static void
_mixed(void)
{
  const c3_w axes[] = {1, 3, 14, 126, 510};
  for ( unsigned layout = 0; layout < 6; ++layout ) {
    for ( unsigned a = 0; a < sizeof(axes)/sizeof(*axes); ++a ) {
      c3_w axis = axes[a];
      u3_noun fol = (layout & 1) ? _slot(0) : _lit(777);
      for ( unsigned i = 24; i-- > 0; ) {
        c3_t cell = (layout / 2 == 0) ? (i < 12)
                  : (layout / 2 == 1) ? (i >= 12) : (i & 1);
        c3_w key = 90000 + ((i / (layout / 2 == 2 ? 2 : 1)) % 9);
        u3_noun eq = _mixed_test(axis, cell ? 2*axis : axis, cell, i & 2, key);
        fol = u3nq(6, eq, u3nc(_lit(i), _slot(1)), fol);
      }
      if ( layout & 1 ) fol = u3nc(_memo(fol), _slot(1));
      for ( unsigned i = 0; i <= 10; ++i ) {
        _check(_at_axis(axis, 90000 + i), u3k(fol));
        _check(_at_axis(axis, u3nc(90000 + i, _tag(i))), u3k(fol));
      }
      _check(_at_axis(axis, u3nc(u3nc(90000, 0), 7)), u3k(fol));
      _check(_at_axis(axis, u3i_chub(0xabc00000000ULL)), u3k(fol));
      _check(0, fol);
    }
  }

  // A different guard, a deeper projection and a literal cell form barriers.
  // Each can change the selected arm or the point at which slot evaluation bails.
  for ( unsigned kind = 0; kind < 4; ++kind ) {
    u3_noun barrier = kind == 0 ? _mixed_test(3, 4, 1, 0, 22)
                    : kind == 1 ? _mixed_test(2, 8, 1, 1, 22)
                    : kind == 2 ? _mixed_test(2, 2, 0, 0, u3nc(22, 10))
                                : _mixed_test(2, 2, 0, 1, u3i_chub(1ULL << 34));
    u3_noun fol = u3nq(6, _mixed_test(2, 4, 1, 0, 22), _lit(5), _slot(0));
    fol = u3nq(6, barrier, _lit(4), fol);
    fol = u3nq(6, _mixed_test(2, 4, 1, 1, 11), _lit(3), fol);
    fol = u3nq(6, _mixed_test(2, 2, 0, 0, 11), _lit(2), fol);
    fol = u3nq(6, _mixed_test(2, 2, 0, 0, 33), _lit(1), fol);
    _check(u3nc(11, 0), u3k(fol));
    _check(u3nc(7, u3nc(2, 3)), u3k(fol));
    _check(u3nc(u3nc(22, 10), 0), u3k(fol));
    _check(u3nc(u3nc(u3nc(22, 9), 8), u3nc(2, 3)), u3k(fol));
    _check(u3nc(u3i_chub(1ULL << 34), 0), fol);
  }

  // At each table/axis boundary, use identical atom and cell-head keys.
  // The largest key occupies all 32 hash-key bits in the cell partition.
  const c3_w lengths[] = {3, 4, 127, 128, 129};
  for ( unsigned j = 0; j < sizeof(lengths)/sizeof(*lengths); ++j ) {
    for ( unsigned a = 0; a < 2; ++a ) {
      c3_w axis = 65535 + a;
      u3_noun fol = _lit(999);
      for ( unsigned i = lengths[j]; i-- > 0; ) {
        c3_t cell = i & 1;
        c3_w key = 0x7fffffff - i / 2;
        u3_noun test = _mixed_test(axis, cell ? 2*axis : axis, cell, i & 2, key);
        fol = u3nq(6, test, _lit(i), fol);
      }
      for ( unsigned i = 0; i < lengths[j] + 2; ++i ) {
        u3_noun key = 0x7fffffff - i / 2;
        if ( i & 1 ) key = u3nc(key, i);
        _check(_at_axis(axis, key), u3k(fol));
      }
      u3z(fol);
    }
  }

  // A large arm makes the shape split use a four-byte byte displacement
  // while the instruction count still fits the table builder.
  u3_noun wide = _lit(90000);
  for ( unsigned i = 0; i < 14; ++i ) wide = u3nc(u3k(wide), wide);
  u3_noun chain = u3nq(6, _mixed_test(2, 4, 1, 1, 4), wide, _lit(0));
  chain = u3nq(6, _mixed_test(2, 4, 1, 0, 3), _lit(33), chain);
  chain = u3nq(6, _mixed_test(2, 2, 0, 1, 2), _lit(22), chain);
  _check(u3nc(2, 0), u3k(chain));
  _check(u3nc(u3nc(3, 0), 0), u3k(chain));
  _check(u3nc(u3nc(4, 0), 0), chain);

  // A mixed switch in a program whose existing literals fill the pool.
  u3_noun big = _lit(1000000), small = _lit(42);
  for ( unsigned i = 0; i < 16; ++i ) big = u3nc(u3k(big), big);
  for ( unsigned i = 0; i < 12; ++i ) {
    c3_t cell = i & 1;
    small = u3nq(6, _mixed_test(3, cell ? 6 : 3, cell, 0, i), _lit(i + 1), small);
  }
  _check(u3nc(1, u3nc(7, 8)), u3nq(6, _slot(2), big, small));
}

static void
_mixed_effects(void)
{
  u3_noun fol = _slot(0);
  for ( unsigned i = 6; i-- > 0; ) {
    c3_t cell = i & 1;
    u3_noun eq = _mixed_test(2, cell ? 4 : 2, cell, 0, (i / 2) % 2);
    u3_noun arm = u3nt(11, u3nc(c3__slog, _lit(40+i)), _slot(3));
    fol = u3nq(6, eq, arm, fol);
  }
  logs = 0;
  u3C.slog_f = _log;
  u3_noun gon = u3m_soft(0, _burn_twice, u3nc(u3nc(u3nc(0, 3), 55), u3k(fol)));
  u3_assert(u3h(gon) == 0 && u3t(gon) == 55 && logs == 3);
  for ( unsigned i = 0; i < 3; ++i ) {
    u3_assert(logged[i] == 41);
  }
  u3z(gon);
  gon = u3m_soft(0, _burn_twice, u3nc(u3nc(7, 55), fol));
  u3_assert(u3h(gon) == c3__exit && logs == 3);
  u3z(gon);
  u3C.slog_f = 0;

  fol = _lit(123);
  for ( unsigned i = 8; i-- > 0; ) {
    c3_t cell = i & 1;
    u3_noun test = _mixed_test(2, cell ? 4 : 2, cell, 0, i / 2);
    u3_noun arm = u3nt(11, u3nc(c3__spot, _lit(i)), _slot(0));
    fol = u3nq(6, test, arm, fol);
  }
  gon = u3m_soft_run(0, u3n_nock_on, u3nc(u3nc(3, 0), 9), fol);
  u3_noun expected = u3nc(2, u3nc(u3nc(c3__spot, 7), 0));
  u3_assert(c3y == u3r_sing(gon, expected));
  u3z(gon);
  u3z(expected);
  _check(42, u3nt(11, c3_s4('m','x','d','s'), _slot(1)));
}

static void
_full_literal_pool(void)
{
  // The large branch consumes every literal index. The small branch still
  // dispatches when the compiler has no spare slot for its hash table.
  u3_noun big = _lit(1000000);
  for ( c3_w i = 0; i < 16; ++i ) big = u3nc(u3k(big), big);
  u3_noun arms = _lit(99);
  for ( c3_w i = 4; i > 0; --i ) {
    arms = u3nq(6, u3nt(5, _slot(3), _lit(i)), _lit(i + 10), arms);
  }
  _check(u3nc(1, 3), u3nq(6, _slot(2), big, arms));
}

static void
_project_pair(void)
{
  for ( c3_w axis = 2; axis <= 1024; ++axis ) {
    u3_noun body = u3nc(_slot(2), _slot(axis));
    u3_noun fol = u3nt(8, _slot(3), body);
    if ( axis & 1 ) fol = u3nc(fol, _slot(1));
    _check(_numbered(5, 1), fol);
  }
}

static u3_noun (*const _list_jets[])(u3_noun, u3_noun) = {
  u3qb_turn, u3qb_skim, u3qb_skip, u3qb_murn
};

static u3_noun
_list_call(u3_noun args)
{
  u3_noun kind, list, gate;
  u3x_trel(args, &kind, &list, &gate);
  return _list_jets[kind](list, gate);
}

/* Each input element is [loobean payload]. Its bit in the mask determines
 * whether the jet keeps it, drops it, or replaces it. */
static void
_list_masks(void)
{
  for ( unsigned kind = 0; kind < 4; kind++ ) {
    u3_noun fol = _slot(12);
    if ( kind == 0 ) fol = u3nq(6, fol, _slot(6), _lit(42));
    if ( kind == 3 ) fol = u3nq(6, fol, u3nc(_lit(0), _slot(6)), _lit(0));
    u3_noun gate = u3nt(fol, 0, 37);
    u3_assert(_list_jets[kind](0, 99) == 0);
    for ( unsigned mask = 0; mask < 256; mask++ ) {
      u3_noun list = 0, want = 0, suffix = 0;
      unsigned copied = 0;
      for ( unsigned i = 8; i-- > 0; ) {
        unsigned bit = (mask >> i) & 1;
        u3_noun item = u3nc(bit, u3i_chub(0xffffffffULL + i));
        list = u3nc(item, list);
        if ( kind == 2 ? bit : !bit ) {
          want = u3nc(u3k(item), want);
          if ( u3t(list) == suffix ) suffix = list;
          else copied++;
        }
        else if ( kind == 0 ) {
          want = u3nc(42, want);
          copied++;
        }
      }
      u3_noun out = _list_jets[kind](list, gate), tail = out;
      for ( unsigned i = 0; i < copied; i++ ) tail = u3t(tail);
      u3_assert(tail == suffix);
      u3z(list);
      u3_assert(c3y == u3r_sing(out, want));
      u3z(out);
      u3z(want);
    }
    u3z(gate);
  }
}

static void
_list_failure(unsigned kind, u3_noun list, u3_noun fol, unsigned log_count)
{
  logs = 0;
  u3C.slog_f = _log;
  u3_noun got = u3m_soft(0, _list_call, u3nt(kind, list, u3nt(fol, 0, 37)));
  u3C.slog_f = 0;
  u3_assert(u3h(got) == c3__exit && logs == log_count);
  for ( unsigned i = 0; i < logs; ++i ) {
    u3_assert(logged[i] == i + 1);
  }
  u3z(got);
}

static void
_test_list_weld(void)
{
  for ( c3_w len = 8192; len <= 8193; len++ ) {
    u3_noun list = 0, item = u3nc(23, 45), tail = u3nc(56, 78);
    for ( c3_w i = 0; i < len; i++ ) list = u3nc(u3k(item), list);
    u3_noun product = u3qb_weld(list, tail), node = product;
    u3z(list);
    u3_assert(u3a_use(item) == len + 1 && u3a_use(tail) == 2);
    for ( c3_w i = 0; i < len; i++, node = u3t(node) ) {
      u3_assert(u3h(node) == item);
    }
    u3_assert(node == tail);
    u3z(product);
    u3_assert(u3a_use(item) == 1 && u3a_use(tail) == 1);
    u3z(tail);
    u3z(item);
  }
}

static void
_turn_edited_core(void)
{
  u3_noun wrapper = u3nt(9, 2, u3nt(10, u3nc(30, _slot(6)), _slot(7)));
  u3_noun list = u3nq(1, 2, 3, u3nc(2, 0));
  // An arm can return the edited field, retain a subtree, or retain the
  // entire edited core. Check the earlier results after all the calls.
  for ( c3_w read = 30; read; read >>= 1 ) {
    u3_noun arm = u3nt(11, u3nc(c3__slog, _slot(30)), _slot(read));
    u3_noun core = u3nq(arm, 11, 22, u3nc(33, 44));
    u3_noun gate = u3nt(u3k(wrapper), 0, u3k(core));
    logs = 0;
    u3C.slog_f = _log;
    u3_noun result = u3qb_turn(list, gate);
    u3C.slog_f = 0;
    u3_noun out = result;
    unsigned i = 0;
    for ( u3_noun at = list; at; at = u3t(at) ) {
      u3_noun row = u3h(at);
      u3_noun expected = u3nq(u3k(arm), 11, 22, u3nc(row, 44));
      u3_assert(c3y == u3r_sing(u3h(out), u3x_at(read, expected)));
      u3_assert(i < logs && logged[i++] == row);
      u3z(expected);
      out = u3t(out);
    }
    u3_assert(!out && i == logs && u3x_at(30, core) == 33);
    u3z(result); u3z(gate); u3z(core);
  }
  // An improper tail fails after the two preceding effects.
  u3_noun arm = u3nt(11, u3nc(c3__slog, _slot(30)), _slot(1));
  u3_noun core = u3nq(arm, 11, 22, u3nc(33, 44));
  logs = 0;
  u3C.slog_f = _log;
  u3_noun got = u3m_soft(0, _list_call, u3nt(0, u3nt(1, 2, 9), u3nt(wrapper, 0, core)));
  u3C.slog_f = 0;
  u3_assert(u3h(got) == c3__exit && logs == 2 && logged[0] == 1 && logged[1] == 2);
  logs = 0;
  u3z(got); u3z(list);

  // Replacing the parent can change which jet implements the same battery.
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93734), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  u3_noun one = u3nc(_lit(93735), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(one));
  core = u3nt(_lit(73), u3nc(20, 3), u3k(one));
  u3j_mine(u3nt(c3__add, _slot(7), 0), u3k(core));
  wrapper = u3nt(9, 2, u3nt(10, u3nc(7, _slot(6)), _slot(7)));
  u3_noun gate = u3nt(wrapper, 0, core);
  list = u3nq(u3k(one), u3nc(_lit(93736), 0), one, 0);
  got = u3qb_turn(list, gate);
  u3_noun expected = u3nq(23, 73, 23, 0);
  u3_assert(c3y == u3r_sing(got, expected));
  u3z(expected); u3z(got); u3z(list); u3z(gate);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}

static void
_list_guards(void)
{
  // A pair with a hint still runs the gate once per row, in order.
  u3_noun improper = 9;
  for ( c3_w i = 8; i; --i ) improper = u3nc(i, improper);
  u3_noun hint = u3nt(11, u3nc(c3__slog, _slot(6)), _lit(0));
  _list_failure(0, improper, u3nc(_lit(0), hint), 8);

  for ( unsigned kind = 0; kind < 4; kind++ ) {
    u3_noun val = (kind == 3) ? u3nc(0, 7) : 0;
    _list_failure(kind, u3nt(1, 2, 9), _lit(u3k(val)), 0);
    _list_failure(kind, u3nt(1, 2, 9), u3nt(11, u3nc(c3__slog, _slot(6)), _lit(val)), 2);
  }
  _list_failure(1, u3nc(0, 0), _lit(2), 0);
  _list_failure(2, u3nc(0, 0), _lit(u3nc(0, 0)), 0);
  _list_failure(3, u3nc(0, 0), _lit(2), 0);
  _list_failure(0, u3nc(0, 0), _slot(12), 0);

  u3j_site site;
  u3_noun equal = u3nt(5, _slot(12), _slot(13));
  u3j_gate_prep(&site, u3nt(u3nq(6, equal, _slot(6), _lit(42)), 0, 37));
  u3_assert(c3n == u3j_gate_read_only(&site));
  u3_noun item = u3nc(u3nc(5, 6), u3nc(5, 6));
  u3_noun list = u3nc(u3k(item), 0);
  u3_noun out = u3qb_turn(list, site.bat);
  u3z(list);
  u3_assert(u3t(out) == 0 && c3y == u3r_sing(u3h(out), item));
  u3z(item);
  u3z(out);
  u3j_gate_lose(&site);

  u3j_gate_prep(&site, u3nt(u3nt(5, _slot(6), _lit(u3i_chub(0xffffffffULL))), 0, 37));
  u3_assert(c3y == u3j_gate_read_only(&site));
  u3j_gate_lose(&site);
}

/* Compare a prepared gate with the oracle on [battery [sample context]].
 * Reuse the prepared site for two calls to exercise sample ownership. */
static u3_noun
_prepared_twice(u3_noun input)
{
  u3_noun gate, sample, specialized;
  u3x_trel(input, &gate, &sample, &specialized);
  u3j_site site;
  u3j_gate_prep(&site, u3k(gate));
  u3_assert(!!site.sample_y == specialized);
  u3_noun a = u3j_gate_slam(&site, u3k(sample));
  u3_noun b = u3j_gate_slam(&site, u3k(sample));
  u3_assert(c3y == u3r_sing(a, b));
  u3z(a);
  u3j_gate_lose(&site);
  return b;
}

static void
_check_prepared(u3_noun formula, u3_noun sample, c3_w specialized)
{
  u3_noun subject = u3nt(u3k(formula), u3k(sample), 37);
  u3_weak expected = _eval(subject, formula);
  u3_noun input = u3nt(u3nt(formula, 0, 37), sample, specialized);
  u3_noun result = u3m_soft(0, _prepared_twice, input);
  u3_assert(_matches(expected, result));
  if ( expected != u3_none ) u3z(expected);
  u3z(result);
  u3z(subject);
}

static u3_noun
_sample_expression(c3_w depth, c3_h key)
{
  if ( !depth ) {
    const c3_w slots[] = {6, 12, 13, 24, 27};
    return key & 1 ? _slot(slots[(key >> 1) % 5]) : _lit(key % 19);
  }
  c3_h left = key * 1664525U + 1013904223U;
  c3_h right = (left ^ (left >> 16)) * 2246822519U;
  u3_noun a = _sample_expression(depth - 1, left);
  switch ( key % 5 ) {
    case 0: return u3nc(3, a);
    case 1: return u3nc(4, a);
    case 2: return u3nt(5, a, _sample_expression(depth - 1, right));
    case 3: return u3nc(a, _sample_expression(depth - 1, right));
    default: return u3nq(6, u3nc(3, _slot(6)), a, _sample_expression(depth - 1, right));
  }
}

/* Evaluate each gate on the full core, then apply the list operation to
 * those products. No prepared site or optimized list jet enters the oracle. */
static u3_weak
_list_reference(unsigned kind, u3_noun list, u3_noun formula)
{
  if ( list == 0 ) return 0;
  u3_noun item = u3h(list), core = u3nt(u3k(formula), u3k(item), 37);
  u3_weak val = _eval(core, formula);
  u3z(core);
  if ( val == u3_none ) return u3_none;
  if ( kind == 1 || kind == 2 ) {
    if ( val > 1 ) { u3z(val); return u3_none; }
    val = (val == (kind == 1 ? c3y : c3n)) ? u3k(item) : u3_none;
  }
  else if ( kind == 3 ) {
    u3_noun unit = val;
    if ( unit && c3n == u3du(unit) ) { u3z(unit); return u3_none; }
    val = unit ? u3k(u3t(unit)) : u3_none;
    u3z(unit);
  }
  u3_weak tail = _list_reference(kind, u3t(list), formula);
  if ( val == u3_none ) return tail;
  if ( tail == u3_none ) { u3z(val); return tail; }
  return u3nc(val, tail);
}

// Repeated fields can share their input paths. A reconstructed sample must
// still demand both children, including when only the last row is an atom.
static void
_turn_layouts(void)
{
  const c3_w axes[] = {2, 3, 6, 7, 12, 13, 14, 24, 25, 26, 27};
  for ( c3_w bad = 0; bad < 2; ++bad ) {
    u3_noun rows = bad ? u3nc(42, 0) : u3_nul;
    for ( c3_w i = 0; i < 10; ++i ) rows = u3nc(_numbered(2, i+1), rows);
    for ( c3_w i = 0; i < c3_array_len(axes); ++i ) {
      u3_noun left = u3nc(_slot(24), _slot(25));
      u3_noun fol = u3nc(u3nc(left, _slot(13)), u3nc(_slot(axes[i]), _lit(_tag(i))));
      u3_weak want = _list_reference(0, rows, fol);
      u3_noun gate = u3nt(fol, 0, 37);
      u3_noun got = u3m_soft(0, _list_call, u3nt(0, u3k(rows), gate));
      u3_assert(_matches(want, got));
      if ( want != u3_none ) u3z(want);
      u3z(got);
    }
    u3_noun eta = u3nc(_slot(12), _slot(13));
    u3_noun got = u3m_soft(0, _list_call, u3nt(0, u3k(rows), u3nt(eta, 0, 37)));
    u3_assert(_matches(bad ? u3_none : rows, got));
    u3z(got); u3z(rows);
  }
}

static void
_list_expressions(void)
{
  u3_noun list = u3nq(u3nc(0, 1), u3nc(1, 0), 0,
                      u3nc(u3i_chub(0xffffffffULL), 0));
  for ( unsigned i = 0; i < 256; i++ ) {
    u3_noun fol = _sample_expression(3, i);
    for ( unsigned kind = 0; kind < 4; kind++ ) {
      u3_weak want = _list_reference(kind, list, fol);
      u3_noun args = u3nt(kind, u3k(list), u3nt(u3k(fol), 0, 37));
      u3_noun got = u3m_soft(0, _list_call, args);
      u3_assert(_matches(want, got));
      if ( want != u3_none ) u3z(want);
      u3z(got);
    }
    u3z(fol);
  }
  u3z(list);
}

// Return two products from one prepared site, retaining the first over reuse.
static u3_noun
_construct_pair(u3_noun gate, u3_noun samples)
{
  u3j_site site;
  u3j_gate_prep(&site, u3k(gate));
  u3_noun a = u3j_gate_slam(&site, u3k(u3h(samples)));
  u3_noun b = u3j_gate_slam(&site, u3k(u3t(samples)));
  u3j_gate_lose(&site);
  return u3nc(a, b);
}

static void
_constructor_cases(void)
{
  u3_noun field = u3nt(11, u3nc(c3__spot, _lit(71)), _slot(13));
  u3_noun body = u3nc(u3nc(_slot(14), field), _lit(42));
  u3_noun arm = u3nt(11, u3nc(c3__spot, _lit(72)), body);
  for ( c3_w i = 0; i < 4; ++i ) {
    u3_noun env = u3nc(_numbered(2, i), 0);
    u3_noun sam = i & 1 ? 19 : u3nc(0, u3k(u3h(env)));
    u3_noun want;
    if ( i & 1 ) {
      u3_noun core = u3nt(u3k(arm), u3k(sam), u3k(env));
      want = u3m_soft_run(0, u3n_nock_on, core, u3k(arm));
      u3_assert(u3h(want) == 2 && u3t(want));
    }
    else {
      u3_noun sibling = u3h(env);
      u3_noun a = u3nc(u3nc(u3k(sibling), 17), 42);
      u3_noun b = u3nc(u3nc(u3k(sibling), u3k(u3t(sam))), 42);
      want = u3nt(0, a, b);
    }
    u3_noun gate = u3nt(u3k(arm), 0, env);
    u3_noun samples = u3nc(u3nc(0, 17), sam);
    u3_noun got = u3m_soft_run(0, _construct_pair, gate, samples);
    u3_assert(c3y == u3r_sing(want, got));
    u3z(want); u3z(got);
  }
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG)
  // A fallback compiled on a daughter road must not escape into the site.
  u3m_hate(0);
  u3j_site owned, borrowed;
  u3_noun pair = u3nt(u3nc(_slot(7), _slot(13)), 0, 37);
  u3j_gate_prep(&borrowed, u3k(pair));
  u3j_gate_prep_owned(&owned, pair);
  u3_assert(c3y == u3j_gate_read_only(&borrowed) && borrowed.pog_p);
  u3_assert(c3n == u3j_gate_read_only(&owned) && !owned.pog_p);
  u3m_hate(0);
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_debug_ram;
  u3_noun result = u3j_gate_slam(&owned, u3nc(11, 12));
  u3C.wag_h = flags;
  result = u3m_love(result);
  u3_assert(!owned.pog_p && u3h(result) == 37 && u3t(result) == 12);
  u3z(result);
  u3j_gate_lose(&owned); u3j_gate_lose(&borrowed);
  u3z(u3m_love(0));
#endif
  u3z(arm);
}

static void
_prepared_cases(void)
{
  u3_noun tree = _numbered(5, 1);
  for ( c3_w axis = 1; axis < 128; ++axis ) {
    c3_w root = 1;
    while ( root <= axis / 2 ) root <<= 1;
    u3_noun slot = _slot(6 * root + axis - root);
    _check_prepared(u3k(slot), u3k(tree), 1);
    _check_prepared(u3nc(slot, _slot(6)), u3k(tree), 1);
  }
  for ( c3_h i = 0; i < 256; ++i ) {
    u3_noun expression = _sample_expression(3, i);
    _check_prepared(u3k(expression), u3k(tree), 1);
    _check_prepared(expression, i, 1);
  }
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG)
  // The field and its fixed sibling can occur in either order.
  _check_prepared(u3nc(_slot(7), _slot(13)), u3k(tree), 1);
  _check_prepared(u3nc(_slot(12), _lit(u3k(tree))), u3k(tree), 1);
#endif
  _check_prepared(_slot(0), u3k(tree), 0);
  _check_prepared(_slot(1), u3k(tree), 0);
  _check_prepared(_slot(3), u3k(tree), 0);
  _check_prepared(_slot(7), u3k(tree), 0);
  _check_prepared(_lit(u3k(tree)), u3k(tree), 1);
  _check_prepared(u3nc(4, _slot(6)), u3k(tree), 1);
  _check_prepared(u3nc(4, _slot(6)), u3i_chub(0xffffffffULL), 1);
  _check_prepared(u3nq(6, _slot(6), _lit(7), _lit(8)), 19, 1);
  u3_noun cond = u3nq(6, u3nc(3, _slot(6)), _slot(12), _slot(6));
  _check_prepared(u3k(cond), u3k(tree), 1);
  _check_prepared(cond, 41, 1);
  _check_prepared(u3nt(5, _slot(12), _slot(13)), u3nc(u3k(tree), u3k(tree)), 1);
  _check_prepared(u3nt(7, _slot(6), _slot(1)), u3k(tree), 0);
  _check_prepared(u3nt(5, _slot(6), _slot(7)), 37, 0);
  _check_prepared(u3nq(6, _slot(6), _lit(3), _slot(7)), 1, 0);

  u3_noun wide = _slot(6);
  for ( unsigned i = 0; i < 5; ++i ) wide = u3nc(u3k(wide), wide);
  _check_prepared(wide, 9, 0);

  // A 43-bit slot is direct on a 64-bit loom and indirect on a 32-bit loom.
  // Its suffix selects the final leaf after forty rightward steps.
  u3_noun deep = 79;
  for ( unsigned i = 0; i < 40; ++i ) deep = u3nc(0, deep);
  _check_prepared(_slot(u3i_chub((7ULL << 40) - 1)), deep, sizeof(u3_noun) == 8);

  logs = 0;
  u3C.slog_f = _log;
  _check_prepared(u3nt(11, u3nc(c3__slog, _lit(71)), _slot(6)), 19, 0);
  u3C.slog_f = 0;
  u3_assert(logs == 2 && logged[0] == 71 && logged[1] == 71);
  u3z(tree);
}

// A projection consumes a newly allocated sample and returns an owned child.
// Both references to that child in the sample must disappear when it does.
static void
_prepared_ownership(void)
{
  u3j_site site;
  u3j_gate_prep(&site, u3nt(_slot(12), 0, 37));
  u3_assert(site.pog_p == 0);
  u3_noun child = u3nc(9, 8);
  u3_noun result = u3j_gate_slam(&site, u3nc(u3k(child), u3k(child)));
  u3_assert(result == child && u3a_use(child) == 2);
  u3z(result);
  u3_assert(u3a_use(child) == 1);
  u3z(child);
  u3j_gate_lose(&site);
}

static unsigned _native_calls;

static u3_noun
_native_field(u3_noun cor)
{
  ++_native_calls;
  u3r_mug(cor);
  u3_noun axis = u3h(u3x_at(6, cor));
  return axis ? u3k(u3x_at(axis, cor)) : u3_none;
}

static void
_native_dispatch(u3_noun parent)
{
  // The battery returns a constant. Registering it as +add makes the
  // selected path visible even when both evaluations succeed.
  u3_noun bat = _lit(92871), empty = u3nt(0, 0, 0);
  u3_noun gate = u3nt(u3k(bat), u3nc(20, 22), u3k(parent));
  u3_noun saved = u3h_get(u3R->jed.cod_p, u3h(parent));
  u3_assert(saved != u3_none);
  u3m_hate(0);
  u3_assert(92871 == u3n_kick_on(u3k(gate)));
  u3_assert(92871 == u3n_kick_on(u3k(gate)));
  u3n_reclaim();
  u3_assert(92871 == u3n_kick_on(u3k(gate)));
  // A sample edit at a cold site may switch back to ordinary dispatch.
  // The same compiled caller must still see a subsequent registration.
  u3_noun pair = u3nc(u3nc(4, _slot(6)), u3nc(4, _slot(7)));
  u3_noun call = u3nt(9, 2, u3nt(10, u3nc(6, pair), _slot(2)));
  u3p(u3n_prog) program = u3n_find(0, call);
  for ( c3_w i = 0; i < 3; ++i ) {
    u3_assert(92871 == u3n_burn(program, u3nt(u3k(gate), 19, 21)));
  }
  u3j_mine(u3nt(u3i_string("add"), _slot(7), 0), u3k(gate));
  u3_assert(42 == u3n_burn(program, u3nt(u3k(gate), 19, 21)));
  u3z(call);

  // Each caller builds a fresh intermediate core with the same parent.
  for ( c3_w i = 0; i < 4; i++ ) {
    u3_noun copy = u3nc(u3k(u3h(parent)), u3k(u3t(parent)));
    u3_assert(42 + i == u3n_kick_on(u3nt(u3k(bat), u3nc(20 + i, 22), copy)));
  }
  u3_noun wrong = u3nc(u3k(u3h(parent)), _lit(0));
  u3_assert(92871 == u3n_kick_on(u3nt(u3k(bat), u3nc(20, 22), wrong)));

  // Load a static rule alongside +add's dynamic rule. It takes
  // precedence for this payload only.
  u3_noun other = u3nc(_lit(92872), u3k(u3t(gate)));
  u3j_mine(u3nt(u3i_string("literal"), _lit(0), 0), u3k(other));
  u3_noun sta = u3h_git(u3R->jed.cod_p, u3h(other));
  u3_noun dyn = u3h_git(u3R->jed.cod_p, bat);
  u3_assert(sta != u3_none && dyn != u3_none);
  u3_noun rules = u3nt(u3k(u3h(dyn)), u3k(u3h(u3t(sta))), u3k(u3t(u3t(dyn))));
  u3j_load(u3nc(u3nc(u3k(bat), rules), 0));
  u3z(other);
  u3_assert(92871 == u3n_kick_on(u3k(gate)));
  u3_assert(43 == u3n_slam_on(u3k(gate), u3nc(21, 22)));
  u3j_load(u3nc(u3nc(u3k(u3h(parent)), u3k(empty)), 0));
  u3_assert(92871 == u3n_slam_on(u3k(gate), u3nc(21, 22)));
  u3j_load(u3nc(u3nc(u3k(u3h(parent)), u3k(saved)), 0));
  u3_assert(43 == u3n_slam_on(u3k(gate), u3nc(21, 22)));
  u3m_grab();
  u3z(u3m_love(0));
  u3z(saved); u3z(gate); u3z(empty); u3z(bat);
}

// Give a prepared comparison gate a real jet registration on the test road.
static u3_noun
_sort_sample(u3_noun arg)
{
  u3_noun name = u3h(arg);
  u3_noun root = u3nc(_lit(83011), 0);
  u3_noun one = u3nc(_lit(83012), u3k(root));
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(one));
  u3_noun parent = one;
  if ( name == c3_s3('g','o','r') || name == c3_s3('m','o','r') ) {
    parent = u3nc(_lit(83013), one);
    u3j_mine(u3nt(u3i_string("two"), _slot(3), 0), u3k(parent));
  }
  u3_noun gate = u3nt(_lit(u3k(name)), 0, parent);
  u3j_mine(u3nt(u3k(name), _slot(7), 0), u3k(gate));
  u3_noun pro = u3qb_sort(u3t(arg), gate);
  u3z(gate);
  return pro;
}

static void
_known_sort(void)
{
  const char* names[] = {"lth", "lte", "gth", "gte"};
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  for ( c3_w k = 0; k < c3_array_len(names); k++ ) {
    u3_noun name = u3i_string(names[k]);
    for ( c3_w wide = 0; wide < 2; wide++ ) {
      u3_atom hi = wide ? u3qc_bex(130) : 19;
      u3_noun list = u3nq(18, u3k(hi), 18, 0);
      u3_noun want = k < 2 ? u3nq(18, 18, hi, 0) : u3nq(hi, 18, 18, 0);
      u3_noun res = u3m_soft(0, _sort_sample, u3nc(u3k(name), list));
      u3_assert(0 == u3h(res) && c3y == u3r_sing(want, u3t(res)));
      u3z(res); u3z(want);
    }
    // A singleton never calls the comparator. A pair containing a cell does.
    u3_noun single = u3nc(u3nc(2, 3), 0);
    u3_noun res = u3m_soft(0, _sort_sample, u3nc(u3k(name), u3k(single)));
    u3_assert(0 == u3h(res) && c3y == u3r_sing(single, u3t(res)));
    u3z(res);
    res = u3m_soft(0, _sort_sample, u3nc(u3k(name), u3nc(9, single)));
    u3_assert(c3__fail == u3h(res));
    u3z(res);
    res = u3m_soft(0, _sort_sample, u3nc(name, u3nc(9, 7)));
    u3_assert(c3__exit == u3h(res));
    u3z(res);
  }
  // The first pair has the same mug. The second has the same +mor key
  // but opposite orders by mug and by value.
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun a = i ? 114115 : u3i_chub(UINT64_C(0xc001d00d0000b33f));
    u3_noun b = i ? 136618 : u3i_chub(UINT64_C(0xc001d00d00012a3e));
    c3_h am = u3r_mug(a), bm = u3r_mug(b);
    u3_assert(i ? am > bm : am == bm);
    u3_assert(u3r_mug_word(am) == u3r_mug_word(bm));
    for ( c3_w j = 0; j < 2; j++ ) {
      u3_noun list = u3nt(u3k(b), u3k(a), 0);
      u3_noun want = (i && !j) ? u3k(list) : u3nt(u3k(a), u3k(b), 0);
      u3_noun arg = u3nc(u3i_string(j ? "mor" : "gor"), list);
      u3_noun res = u3m_soft(0, _sort_sample, arg);
      u3_assert(0 == u3h(res) && c3y == u3r_sing(want, u3t(res)));
      u3z(want); u3z(res);
    }
    u3z(a); u3z(b);
  }
  u3C.wag_h = flags;
}

static void
_prepared_native(void)
{
  u3m_hate(1 << 16);
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3_noun root = u3nc(_lit(83001), 0);
  u3_noun one = u3nc(_lit(83002), u3k(root));
  u3_noun gate = u3nt(_slot(6), 77, u3k(one));
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), one);
  u3j_mine(u3nt(u3i_string("add"), _slot(7), 0), u3k(gate));
  _native_dispatch(u3r_at(7, gate));

  const c3_w axes[] = {1, 3, 6};
  for ( unsigned i = 0; i < c3_array_len(axes); i++ ) {
    u3j_site site;
    u3j_gate_prep(&site, u3k(gate));
    u3_assert(site.loc != u3_none && site.jet_o == c3y);
    u3_assert(42 == u3j_gate_pair(&site, 20, 22));
    u3j_harm jet = *site.ham_u;
    jet.fun_f = _native_field;
    site.ham_u = &jet;
    _native_calls = 0;
    // A punt executes the battery once. A daughter road may use the
    // same site. A retained core or payload must outlive later calls.
    u3_noun first = u3j_gate_slam(&site, u3nc(0, 42));
    u3m_hate(0);
    u3_noun nested = u3m_love(u3j_gate_slam(&site, u3nc(0, 43)));
    jet.liv = c3n;
    u3_noun disabled = u3j_gate_slam(&site, u3nc(1, 99));
    u3_assert(u3h(disabled) == 1 && u3t(disabled) == 99);
    u3z(disabled);
    jet.liv = c3y;
    u3_noun sam = u3nc(axes[i], 44);
    u3_noun whole = u3nt(u3k(u3h(gate)), u3k(sam), u3k(u3r_at(7, gate)));
    u3_noun field = u3j_gate_slam(&site, sam);
    u3_noun last = u3j_gate_slam(&site, u3nc(0, 45));
    u3j_gate_lose(&site);
    u3_assert(_native_calls == 4 && u3t(first) == 42 && u3t(nested) == 43 &&
              u3t(last) == 45 && u3r_at(6, gate) == 77);
    u3_noun want = u3r_at(axes[i], whole);
    u3_assert(u3r_mug(want) == u3r_mug(field) && c3y == u3r_sing(want, field));
    u3z(first); u3z(nested); u3z(whole); u3z(field); u3z(last);
  }
  u3z(gate);
  u3C.wag_h = flags;
  u3z(u3m_love(0));
}

#if defined(U3_CPU_DEBUG)
static void
_prepared_profile(void)
{
  u3j_site site;
  u3j_gate_prep(&site, u3nt(_slot(6), 0, 37));
  // Count gate construction with the interpreted program already resolved.
  site.pog_p = u3n_find(0, u3h(site.bat));
  const c3_w flags[] = {0, u3o_trace, u3o_debug_cpu, 0};
  c3_w saved = u3C.wag_h;
  for ( unsigned i = 0; i < 4; ++i ) {
    u3C.wag_h = saved | flags[i];
    u3_assert(u3j_gate_read_only(&site) == __(flags[i] == 0));
    c3_d before = u3R->pro.cel_d;
    u3_assert(42 == u3j_gate_slam(&site, 42));
    u3_assert(u3R->pro.cel_d - before == (flags[i] ? 2 : 0));
  }
  u3C.wag_h = saved;
  u3j_gate_lose(&site);
}
#endif

static u3_noun
_borrow_formula(c3_w op, c3_w base, c3_w left, c3_w right)
{
  if ( !op ) return u3nt(5, _slot(base), _slot(left));
  u3_noun fields = _slot(left);
  if ( right ) fields = u3nc(fields, _slot(right));
  return op == 1 ? u3nt(7, _slot(base), fields)
                 : u3nt(10, u3nc(op, fields), _slot(base));
}

static void
_borrow_cases(void)
{
  const c3_w kinds[] = {0, 1, 2, 3, 6};
  u3_noun tree = _numbered(4, 1);
  for ( unsigned k = 0; k < 5; ++k ) {
    for ( unsigned base = 1; base <= 8; ++base ) {
      for ( unsigned left = 1; left <= 8; ++left ) {
        unsigned right = (base + left) % 5;
        u3_noun f = _borrow_formula(kinds[k], base, left, right);
        _check(u3k(tree), u3k(f));
        _check(u3nc(3, u3nc(4, 5)), u3k(f));
        _check(u3k(tree), u3nc(f, _slot(1)));
      }
    }
  }
  u3z(tree);
  for ( c3_w axis = 65535; axis <= 65536; ++axis ) {
    _check(_at_axis(axis, u3nc(3, 4)), _borrow_formula(1, axis, 2, 3));
    _check(_at_axis(axis, 7), _borrow_formula(0, axis, axis, 0));
  }
  // An equality can unify equal children before a later mismatch.
  u3_noun a = u3nc(u3nc(9, 8), 7), b = u3nc(u3nc(9, 8), 6);
  _check(u3nc(a, b), _borrow_formula(0, 2, 3, 0));
  _check(u3nc(u3nc(1, 2), u3i_chub(1ULL << 40)), _borrow_formula(0, 1, 2, 0));
  _check(42, u3nt(11, c3_s4('b','r','o','w'), _slot(1)));
  u3_noun big = _lit(80000);
  for ( unsigned i = 0; i < 16; ++i ) big = u3nc(u3k(big), big);
  _check(u3nc(1, 7), u3nq(6, _slot(2), big, _borrow_formula(0, 2, 3, 0)));
}

// Both subject and its aliased child belong to this road. The VM consumes
// the only reference to the parent. Every child reference escaping into
// a product must be released when that product is freed.
static void
_borrow_ownership(void)
{
  const c3_w kinds[] = {0, 1, 2, 3, 6};
  for ( unsigned i = 0; i < 5; ++i ) {
    u3_noun leaf = u3nc(12, u3i_chub(1ULL << 40));
    u3_noun left = u3nt(u3k(leaf), u3k(leaf), u3k(leaf));
    u3_noun right = u3nt(u3k(leaf), u3k(leaf), u3k(leaf));
    u3_noun bus = u3nc(left, right);
    u3_noun fol = _borrow_formula(kinds[i], 2, 2, 3);
    u3p(u3n_prog) prog = u3n_find(0, fol);
    u3_noun product = u3n_burn(prog, bus);
    u3_assert(i == 0 ? product == c3y : c3y == u3du(product));
    u3z(product);
    u3_assert(u3a_use(leaf) == 1);
    u3z(leaf);
    u3z(fol);
  }
}

// Warm the old mug and preserve external references independently. The
// replacement alternates between a literal and the complete original core.
static void
_reuse_cases(void)
{
  const c3_w axes[] = {2, 3, 6};
  for ( unsigned k = 0; k < 3; ++k ) {
    for ( unsigned mode = 0; mode < 8; ++mode ) {
      u3_noun bus = u3nt(11, 22, 33), other = u3nt(11, 22, 33);
      u3_noun root = (mode & 1) ? u3k(bus) : u3_none;
      u3_noun payload = (mode & 2) ? u3k(u3t(bus)) : u3_none;
      u3_noun rhs = (mode & 4) ? _slot(1) : _lit(987);
      u3_noun fol = u3nt(10, u3nc(axes[k], rhs), _slot(1));
      u3_noun expected = _eval(other, fol);
      u3p(u3n_prog) program = u3n_find(0, fol);
      u3r_mug(bus);
      u3r_mug(u3t(bus));
      u3_noun result = u3n_burn(program, bus);
      u3_assert(u3r_mug(expected) == u3r_mug(result));
      u3_assert(c3y == u3r_sing(result, expected));
      if ( root != u3_none ) {
        u3_assert(c3y == u3r_sing(root, other));
        u3z(root);
      }
      if ( payload != u3_none ) {
        u3_assert(c3y == u3r_sing(payload, u3t(other)));
        u3z(payload);
      }
      u3z(other); u3z(expected); u3z(result); u3z(fol);
    }
  }
}

static void
_owner_cases(void)
{
  for ( unsigned axis = 1; axis <= 16; ++axis ) {
    u3_noun subject = _numbered(3, 1);
    u3_noun right = u3nt(7, _slot(axis), _slot(1));
    u3_noun reads[] = {
      u3nc(_slot(1), u3k(right)),
      u3nt(5, _slot(1), u3k(right)),
      u3nt(2, _slot(1), _lit(u3k(right))),
      u3nt(10, u3nc(6, _memo(right)), _slot(1)),
    };
    for ( unsigned j = 0; j < 4; ++j ) {
      _check(u3k(subject), u3k(reads[j]));
      _check(u3k(subject), u3nc(reads[j], _slot(1)));
    }
    u3z(subject);
  }
  u3_noun axes[] = {0, 1, 7, 31, 32768, 65536, u3i_chub((1ULL << 40) + 37)};
  for ( unsigned i = 0; i < sizeof(axes)/sizeof(*axes); ++i ) {
    _check(_full(45), u3nt(10, u3nc(axes[i], _lit(987)), _slot(1)));
  }
  // The scry gate returns both its arguments inside a successful unit.
  u3_noun gate = u3nt(u3nc(_lit(0), u3nc(_lit(0), _slot(6))), 0, 0);
  u3_noun scr = u3nt(12, _slot(1), _slot(2));
  u3_noun got = u3m_soft_run(gate, u3n_nock_on, u3nc(4, 5), scr);
  u3_noun expected = u3nt(0, u3nc(4, 5), 4);
  u3_assert(c3y == u3r_sing(got, expected));
  u3z(got); u3z(expected);

  logs = 0;
  u3C.slog_f = _log;
  u3_noun val = u3nt(11, u3nc(c3__slog, _lit(71)), _lit(7));
  got = u3m_soft_run(0, u3n_nock_on, u3nt(4, 5, 6),
                      u3nt(10, u3nc(6, val), _slot(1)));
  u3C.slog_f = 0;
  expected = u3nc(0, u3nt(4, 7, 6));
  u3_assert(logs == 1 && logged[0] == 71 && c3y == u3r_sing(got, expected));
  u3z(got); u3z(expected);
}

// Check a lexical subject inside a result, a kept operand, and a tail call.
static void
_bind_cases(void)
{
  for ( c3_w i = 0; i < 256; ++i ) {
    u3_noun subject = _tree(4);
    u3_noun value = (i & 1) ? _slot(1 + i % 7) : _lit(_tree(3));
    u3_noun read = _slot(2 + 2 * (i % 2));
    u3_noun field = _slot(6 + i % 2);
    u3_noun body;
    switch ( i % 8 ) {
      case 0: body = u3nc(read, field); break;
      case 1: body = u3nt(10, u3nc(2, field), read); break;
      case 2: body = u3nt(7, read, u3nc(_slot(1), field)); break;
      case 3: body = u3nc(u3nc(3, read), u3nc(4, field)); break;
      case 4: body = u3nc(field, read); break;
      case 5: body = u3nc(read, u3nc(_slot(2), field)); break;
      case 6: body = u3nc(read, u3nc(_slot(1), field)); break;
      default: body = u3nc(read, _memo(field)); break;
    }
    u3_noun fol = u3nt(8, value, body);
    if ( i & 2 ) fol = u3nc(fol, _slot(1));
    _check(subject, fol);
  }

  u3_noun deep = _slot(3);
  for ( c3_w i = 0; i < 40; ++i ) deep = u3nc(3, deep);
  _check(12, u3nt(8, _lit(42), u3nc(_slot(2), deep)));
  _check(12, u3nt(8, _lit(42), u3nc(_slot(2), _slot(u3i_chub(1ULL << 36)))));
  _check(12, u3nt(8, _slot(2), _lit(42)));

  // Discarding the boolean still unifies equal children of the two roots.
  u3m_hate(0);
  u3_noun a = u3nt(23, 7, 9), b = u3nt(23, 7, 9);
  u3_assert(u3t(a) != u3t(b));
  u3_noun eq = u3nt(5, _slot(7), _slot(2));
  u3_noun norm = u3nt(8, _slot(2), u3nt(8, eq, _slot(6)));
  u3_noun normalized = u3n_nock_on(u3nc(u3k(a), u3k(b)), norm);
  u3_assert(u3t(a) == u3t(b) && c3y == u3r_sing(normalized, a));
  u3z(normalized); u3z(a); u3z(b);
  u3z(u3m_love(0));

  c3_w fields[] = { 7, 14, 770 };
  for ( c3_w i = 0; i < c3_array_len(fields); i++ ) {
    u3_noun compare = u3nt(5, _slot(fields[i]), _slot(2));
    u3_noun f = u3nt(8, _lit(42), u3nt(8, compare, _slot(6)));
    _check(_numbered(10, 1), u3k(f));
    _check(_numbered(10, 1), u3nc(u3k(f), _slot(1)));
    _check(42, f);
  }

  // A gate receives its new sample. The binding's slog precedes the slog
  // in the arm, including when selecting the replacement later bails.
  u3_noun arm = u3nt(11, u3nc(c3__slog, _lit(82)), _slot(6));
  u3_noun gate = u3nt(arm, 0, 5);
  u3_noun bound = u3nt(11, u3nc(c3__slog, _lit(81)), _lit(gate));
  u3_noun call = u3nt(9, 2, u3nt(10, u3nc(6, _slot(6)), _slot(2)));
  u3_noun fol = u3nt(8, bound, call);
  logs = 0;
  u3C.slog_f = _log;
  u3_noun got = u3m_soft_run(0, u3n_nock_on, u3nc(42, 99), u3k(fol));
  u3_assert(u3h(got) == 0 && u3t(got) == 42);
  u3_assert(logs == 2 && logged[0] == 81 && logged[1] == 82);
  u3z(got);
  got = u3m_soft(0, _burn_twice, u3nc(0, fol));
  u3_assert(u3h(got) == c3__exit && logs == 3 && logged[2] == 81);
  u3z(got);
  u3C.slog_f = 0;
}

static u3_noun
_factory_formula(c3_w index, u3_noun clue)
{
  u3_noun battery = _lit(0x10000 + index);
  u3_noun build = (index & 1) ? u3nt(8, _lit(battery), _slot(1))
                              : u3nc(_lit(battery), _slot(1));
  u3_noun core = u3nt(8, _lit(index), build);
  return u3nt(7, core, u3nt(11, u3nc(c3__fast, _lit(clue)), _slot(1)));
}

static c3_o
_registered_gate(u3_noun gate)
{
  u3j_site site;
  u3j_gate_prep(&site, u3k(gate));
  c3_o found = __(site.loc != u3_none);
  u3j_gate_lose(&site);
  return found;
}

static void
_late_registration(void)
{
  u3m_hate(0);
  u3_noun gate = u3nt(_lit(4723), 0, 0);
  u3_assert(c3n == _registered_gate(gate));

  u3m_hate(0);
  u3j_site site = {.axe = 2, .bat = u3_none, .bas = u3_none, .loc = u3_none};
  u3_assert(u3_none == u3j_site_kick(gate, &site));
  u3_assert(site.pog_p && site.bat == u3h(gate));
  u3_assert(u3_none == u3j_site_kick(gate, &site));
  u3_assert(site.loc == u3_none);

  // The same compiled call site must observe the new registration.
  u3j_mine(u3nt(u3i_string("late"), _lit(0), 0), u3k(gate));
  u3_noun other = u3nt(u3k(u3h(gate)), 42, 0);
  u3_assert(u3_none == u3j_site_kick(other, &site));
  u3_assert(site.loc == u3_none);
  u3z(other);
  u3_assert(u3_none == u3j_site_kick(gate, &site));
  u3_assert(site.loc != u3_none);
  u3j_site_lose(&site);
  u3z(u3m_love(0));
  u3z(gate);
  u3z(u3m_love(0));
}

static void
_parent_registration(void)
{
  u3m_hate(0);
  u3_noun par = u3nc(_lit(4721), 0);
  u3_noun gat = u3nt(_lit(4722), 0, u3k(par));
  u3j_mine(u3nt(u3i_string("outer"), _lit(0), 0), u3k(par));
  u3j_mine(u3nt(u3i_string("inner"), _slot(7), 0), u3k(gat));
  u3_noun bat = u3h(par);
  u3_weak bar = u3h_get(u3R->jed.cod_p, bat);
  u3_assert(bar != u3_none);

  u3_noun empty = u3nt(0, 0, 0);
  u3a_road* outer = u3R;
  u3m_hate(1 << 16);
  u3_assert(c3y == _registered_gate(gat));

  // Profiling can run on an ancestor while the evaluating road is suspended.
  u3a_road* inner = u3R;
  u3R = outer;
  u3j_load(u3nc(u3nc(u3k(bat), u3k(empty)), 0));
  u3R = inner;
  u3_assert(c3n == _registered_gate(gat));
  u3R = outer;
  u3j_load(u3nc(u3nc(u3k(bat), u3k(bar)), 0));
  u3R = inner;
  u3_assert(c3y == _registered_gate(gat));

  // A local registry for this battery shadows the ancestor registration.
  u3j_load(u3nc(u3nc(u3k(bat), u3k(empty)), 0));
  u3_assert(c3n == _registered_gate(gat));
  u3j_load(u3nc(u3nc(u3k(bat), u3k(bar)), 0));
  u3_assert(c3y == _registered_gate(gat));

  // The same change reaches this road when a child returns.
  u3m_hate(0);
  u3j_load(u3nc(u3nc(u3k(bat), u3k(empty)), 0));
  u3z(u3m_love(0));
  u3_assert(c3n == _registered_gate(gat));
  u3z(u3m_love(0));

  u3z(empty); u3z(bar); u3z(gat); u3z(par);
  u3z(u3m_love(0));
}

static void
_inherited_registration(void)
{
  u3m_hate(0);
  u3_noun clue = u3nt(u3i_string("shape"), _lit(0), 0);
  u3_noun formula = _factory_formula(37, u3k(clue));
  u3n_prog* program = u3to(u3n_prog, u3n_find(0, formula));
  u3_assert(program->reg_u.len_w == 1);
  u3j_rite* rite = program->reg_u.rit_u;
  u3_assert(rite->clu == u3_none);

  // The inner road registers the core. Its parent has no local program.
  u3m_hate(0);
  u3m_hate(0);
  u3_noun core = u3n_nock_on(0, u3k(formula));
  core = u3m_love(core);
  core = u3m_love(core);
  u3_assert(rite->own_o == c3y && rite->fin_p);
  u3_assert(c3y == u3r_sing(rite->clu, clue));

  u3p(u3j_fink) fink = rite->fin_p;
  u3m_hate(0);
  u3z(u3n_nock_on(0, u3k(formula)));
  u3z(u3m_love(0));
  u3_assert(rite->fin_p == fink);

  // A borrowed call site also acquires a finder on its first resolved kick.
  u3_noun kick = u3nt(9, 2, _slot(1));
  program = u3to(u3n_prog, u3n_find(0, kick));
  u3_assert(program->cal_u.len_w == 1 && program->cal_u.sit_u->loc == u3_none);
  u3m_hate(0);
  u3_assert((0x10000 + 37) == u3n_nock_on(u3k(core), u3k(kick)));
  u3z(u3m_love(0));
  u3_assert(program->cal_u.sit_u->fon_o == c3y && program->cal_u.sit_u->fin_p);
  u3z(kick);
  u3z(core);
  u3z(formula);
  u3z(clue);
  u3z(u3m_love(0));
}

// Distinct literals with the same mug also collide as program keys.
static void
_program_key_collisions(void)
{
  c3_d values[] = { UINT64_C(0xc001d00d0000b33f), UINT64_C(0xc001d00d00012a3e) };
  u3p(u3n_prog) programs[2][2];
  c3_h mug_h = 0;
  for ( c3_w i = 0; i < 2; i++ ) {
    for ( c3_w j = 0; j < 2; j++ ) {
      u3_noun pre = u3i_chub(values[i]);
      u3_noun fol = _lit(u3i_chub(values[j]));
      if ( !i && !j ) mug_h = u3r_mug_cell(pre, fol);
      u3_assert(mug_h == u3r_mug_cell(pre, fol));
      programs[i][j] = u3n_find(pre, fol);
      u3z(pre); u3z(fol);
    }
  }
  for ( c3_w i = 0; i < 2; i++ ) {
    for ( c3_w j = 0; j < 2; j++ ) {
      u3_noun pre = u3i_chub(values[i]);
      u3_noun fol = _lit(u3i_chub(values[j]));
      u3p(u3n_prog) prog = u3n_find(pre, fol);
      u3_assert(prog == programs[i][j] && prog != programs[1 - i][j]);
      u3_noun got = u3n_burn(prog, 0);
      u3_assert(c3y == u3r_sing(got, u3t(fol)));
      u3z(got); u3z(fol); u3z(pre);
    }
  }
}

static void
_prefix_cases(void)
{
  u3m_hate(0);
  // Each bit selects a bind or a cell. Distinct heads expose reordered
  // fields. The subject changes between calls to the same compiled arm.
  for ( c3_w mask = 0; mask < 32; ++mask ) {
    u3_noun fol = _slot(1);
    for ( c3_w i = 0; i < 5; ++i ) {
      u3_noun head = _lit(u3nc(i, 32 - i));
      fol = (mask & (1U << i)) ? u3nt(8, head, fol) : u3nc(head, fol);
    }
    u3n_prog* prog = u3to(u3n_prog, u3n_find(0, fol));
    u3_assert(prog->byc_u.len_w == 2 && prog->lit_u.len_w == 5);
    for ( c3_w i = 0; i < 3; ++i ) {
      u3_noun core = u3nc(u3k(fol), i);
      u3_noun expected = _eval(core, fol);
      u3_noun kick = u3nt(9, 2, _slot(1));
      u3_noun pair = u3n_nock_on(core, u3nc(kick, _lit(42)));
      u3_assert(c3y == u3r_sing(expected, u3h(pair)) && u3t(pair) == 42);
      u3z(expected);
      u3z(pair);
    }
    u3z(fol);
  }

  u3z(u3m_love(0));

  // The ordinary compiler handles longer spines, computed heads, and
  // tails that project a field or crash.
  u3_noun fol = _slot(1);
  for ( c3_w i = 0; i < 17; ++i ) fol = u3nc(_lit(i), fol);
  _check(u3nc(3, 5), fol);
  _check(u3nc(3, 5), u3nt(8, _slot(2), u3nc(_lit(9), _slot(1))));
  _check(u3nc(3, 5), u3nc(_lit(9), _slot(3)));
  _check(0, u3nc(_lit(9), _slot(3)));
}

static void
_factory_cases(void)
{
  // A single program crosses both byte-sized pools, including one valid
  // registration. Other clues exercise the jet dashboard's rejection path.
  u3m_hate(0);
  u3_noun clue = u3nt(u3i_string("shape"), _lit(0), 0);
  // A kick after registration observes the new core with either prefix.
  for ( c3_w two = 0; two < 2; ++two ) {
    u3_noun register_core = u3nt(11, u3nc(c3__fast, _lit(u3k(clue))), _slot(1));
    u3_noun make = u3nt(8, _lit(_slot(3)), register_core);
    u3_noun subject = u3nc(71, 72);
    u3_noun want = u3k(subject);
    if ( two ) {
      make = u3nt(8, _lit(u3nc(41, 42)), make);
      want = u3nc(u3nc(41, 42), want);
    }
    u3_noun call = u3nt(7, make, u3nt(9, 2, _slot(1)));
    u3n_prog* prog = u3to(u3n_prog, u3n_find(0, call));
    u3_noun got = u3n_nock_on(subject, call);
    u3_assert(c3y == u3r_sing(got, want));
    u3_assert(prog->reg_u.len_w == 1 && prog->reg_u.rit_u[0].clu != u3_none);
    u3z(got); u3z(want);
  }
  // The second literal arm closes over the first gate's supplied sample.
  u3_noun inner = u3nc(_lit(41), u3nc(_lit(99), _slot(1)));
  u3_noun lib = u3nt(u3nc(_lit(u3k(inner)), u3nc(_lit(0), _slot(1))), 37, 0);
  for ( c3_w pair = 0; pair < 2; ++pair ) {
    u3_noun sam = pair ? u3nc(_slot(6), _lit(43)) : _lit(63);
    u3_noun edit = u3nt(10, u3nc(6, u3nt(7, _slot(3), sam)), _slot(2));
    u3_noun fol = u3nt(8, u3nt(9, 2, _slot(1)), u3nt(9, 2, edit));
    u3p(u3n_prog) ref = u3n_find(0, fol);
    u3_noun want = _eval(lib, fol);
    u3z(u3n_burn(ref, u3k(lib)));
    u3j_site* site = u3to(u3n_prog, ref)->cal_u.sit_u;
    u3_assert(c3y == u3r_sing(site->bat, inner));
    u3j_site saved = *site;
    u3j_fink* fine = u3a_malloc(sizeof(*fine) + sizeof(u3j_fist));
    fine->len_w = 1;
    fine->sat = lib;
    fine->fis_u[0] = (u3j_fist){site->bat, 7};
    site->loc = 0;
    site->jet_o = c3n;
    site->fin_p = u3of(u3j_fink, fine);
    u3_noun got = u3n_burn(ref, u3k(lib));
    u3_assert(c3y == u3r_sing(got, want));
    *site = saved;
    u3a_free(fine);
    u3z(got); u3z(want); u3z(fol);
  }
  u3z(lib); u3z(inner);
  u3_noun formula = _factory_formula(260, u3k(clue));
  for ( c3_w i = 260; i-- > 0; ) {
    formula = u3nc(_factory_formula(i, u3nc(i, 0)), formula);
  }
  u3p(u3n_prog) ref = u3n_find(0, formula);
  u3n_prog* program = u3to(u3n_prog, ref);
  u3_assert(program->reg_u.len_w == 261 && program->lit_u.len_w > 256);
  u3p(u3j_fink) previous = 0;
  for ( c3_w pass = 0; pass < 4; ++pass ) {
    u3_noun subject = u3nc(77, pass >> 1);
    u3_noun expected = _eval(subject, formula);
    u3_noun result = u3n_burn(ref, subject);
    u3_assert(c3y == u3r_sing(expected, result));
    u3z(expected);
    u3z(result);
    c3_w registered = 0;
    for ( c3_w i = 0; i < program->reg_u.len_w; ++i ) {
      u3_weak cached = program->reg_u.rit_u[i].clu;
      if ( cached != u3_none ) {
        u3_assert(c3y == u3r_sing(cached, clue));
        u3p(u3j_fink) current = program->reg_u.rit_u[i].fin_p;
        if ( pass & 1 ) u3_assert(current == previous);
        previous = current;
        ++registered;
      }
    }
    u3_assert(registered == 1);
  }
  u3z(formula);
  u3z(clue);
  u3z(u3m_love(0));
}

// A tagged binary grammar with interpreted merges independent of the kernel.
static u3_noun
_fold_kick(c3_w axis, u3_noun value, c3_w base)
{
  return u3nt(9, axis, u3nt(10, u3nc(6, value), _slot(base)));
}

// An ordered choice only has its usual meaning under the active pose
// worker. An identically shaped call through another constructor runs Nock.
static void
_choice_cases(void)
{
  u3_noun lib = u3nt(_lit(u3nt(_lit(55), 0, 0)), 0, 0);
  u3_noun rule = u3nt(_lit(u3nc(u3nc(1, 1), 0)), 0, 0);
  // A literal source location describes the constructor. A computed
  // location must evaluate its clue, even when the constructor is known.
  const struct { c3_w sample, hint, entry; } cases[] = {
    {6, 0, 31}, {7, 0, 0}, {6, 1, 31}, {6, 2, 0}
  };
  for ( size_t i = 0; i < c3_array_len(cases); ++i ) {
    u3_noun get = u3nt(9, 2, _slot(7));
    if ( cases[i].hint ) {
      u3_noun clue = cases[i].hint == 1 ? _lit(0) : _slot(1);
      get = u3nt(11, u3nc(c3__spot, clue), get);
    }
    u3_noun make = u3nt(7, _slot(7), get);
    u3_noun left = u3nt(7, _slot(3), u3nt(8, _slot(14), _fold_kick(2, _slot(14), 2)));
    u3_noun right = u3nt(7, _slot(3), u3nt(10, u3nc(6, _slot(cases[i].sample)), _slot(30)));
    u3_noun bat = u3nt(8, make, _fold_kick(2, u3nc(left, right), 2));
    u3p(u3n_prog) ref = u3n_find(0, bat);
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
    u3_assert(u3to(u3n_prog, ref)->byc_u.entry_s == cases[i].entry);
#endif
    u3_noun nail = u3nc(u3nc(1, 1), u3nc(65, 0));
    u3_noun gate = u3nt(bat, nail, u3nt(u3k(rule), u3k(rule), u3k(lib)));
    for ( c3_w i = 0; i < 3; ++i ) u3_assert(55 == u3n_burn(ref, u3k(gate)));
    u3z(gate);
  }
  u3z(rule);
  u3z(lib);
}

#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
// On a match the right parser reads the remaining nail. On a miss its
// battery exits if the sequencer calls it.
static void
_sequence_cases(void)
{
  u3m_hate(0);
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  const c3_c* names[] = { "k135", "one", "two", "tri", "qua" };
  u3_noun layer = 0;
  for ( c3_w i = 0; i < c3_array_len(names); ++i ) {
    layer = u3nc(_lit(94000 + i), layer);
    u3j_mine(u3nt(u3i_string(names[i]), i ? _slot(3) : _lit(0), 0), u3k(layer));
  }
  u3_noun spec = u3nt(_lit(94005), 'a', layer);
  u3_noun leaf = _lit(94006);
  u3j_mine(u3nt(u3i_string("just"), _slot(7), 0), u3k(spec));
  u3j_mine(u3nt(u3i_string("fun"), _slot(7), 0), u3nt(u3k(leaf), 0, u3k(spec)));
  u3m_hate(0);
  u3_noun factory = u3nc(_lit(123), u3nc(_lit(0), _slot(1)));
  u3_noun lib = u3nt(factory, 0, 0);
  u3_noun parent = u3nt(0, 10, 0);
  u3_noun left = u3nt(11, 0, parent);
  u3j_harm just = { .fun_f = u3we_just_fun, .liv = c3y, .ice = c3y };
  u3j_harm join = { .liv = c3y, .ice = c3y };
  u3j_site sites[3] = {
    { .ham_u = &join, .jet_o = c3y, .axe = 2 },
    { .ham_u = &just, .jet_o = c3y, .axe = 2 },
    { .bat = factory, .pog_p = u3n_find(0, factory), .jet_o = c3n }
  };
  u3n_prog prog = { .byc_u.entry_s = 31, .cal_u = { 3, sites } };
  for ( c3_w i = 0; i < 3; ++i ) {
    u3j_fink* fin = u3a_malloc(sizeof(*fin) + sizeof(u3j_fist));
    fin->sat = (i == 1) ? parent : lib;
    fin->len_w = (i != 2);
    fin->fis_u[0] = (u3j_fist){ (i == 1) ? 11 : 123, 7 };
    sites[i].fin_p = u3of(u3j_fink, fin);
  }
  const u3_funk joins[] = { u3we_plug, u3we_pfix, u3we_sfix };
  for ( c3_w i = 0; i < c3_array_len(joins); ++i ) {
    join.fun_f = joins[i];
    for ( c3_w hit = 0; hit <= 1; ++hit ) {
      u3_noun body = hit ? u3nc(_slot(12), u3nc(_lit(0), u3nc(_lit(77), _slot(6))))
                         : _slot(0);
      u3_noun nail = u3nc(u3nc(3, 4), u3nt(hit ? 10 : 11, 'x', 0));
      u3_noun right = u3nt(body, 42, 0);
      u3_noun cor = u3nt(0, nail, u3nt(u3k(left), right, u3k(lib)));
      u3_noun want;
      if ( hit ) {
        u3_noun item = (i == 0) ? u3nc(10, 77) : (i == 1) ? 77 : 10;
        want = u3nq(u3nc(4, 1), 0, item, u3nc(u3nc(4, 1), u3nc('x', 0)));
      }
      else want = u3nc(u3nc(3, 4), 0);
      u3_noun got = u3n_choice_try(cor, &prog);
      u3_assert(got != u3_none && c3y == u3r_sing(got, want));
      u3z(got); u3z(want); u3z(cor);
    }
  }
  // A mapped character can reject immediately. On success its mapper
  // must run. The same battery under a different context runs Nock.
  just.fun_f = u3we_cook_fun;
  u3_noun nail = u3nc(u3nc(3, 4), u3nc('b', 0));
  u3z(u3j_kink(u3nt(u3k(leaf), u3k(nail), u3k(spec)), 2));
  for ( c3_w i = 0; i < 3; ++i ) {
    u3_noun inner = u3nt(u3k(leaf), 0, i == 2 ? 0 : u3k(spec));
    u3_noun context = u3nt(0, u3nc(0, inner), 0);
    u3to(u3j_fink, sites[1].fin_p)->sat = context;
    u3_noun sample = i == 1 ? u3nc(u3nc(3, 4), u3nc('a', 0)) : u3k(nail);
    u3_noun cor = u3nt(0, sample, u3nt(u3nt(11, 0, context), u3nt(_slot(0), 0, 0), u3k(lib)));
    u3_weak got = u3n_choice_try(cor, &prog);
    if ( i == 0 ) {
      u3_noun want = u3nc(u3nc(3, 4), 0);
      u3_assert(got != u3_none && c3y == u3r_sing(got, want));
      u3z(got); u3z(want);
    }
    else u3_assert(got == u3_none);
    u3z(cor);
  }
  u3z(nail);
  for ( c3_w i = 0; i < 3; ++i ) u3a_free(u3to(u3j_fink, sites[i].fin_p));
  u3z(left); u3z(lib);
  u3z(u3m_love(0));
  u3z(leaf); u3z(spec);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}
#endif

// On [battery value pattern context], match the tuple's first field.
// A failed literal can return zero. An effect at that point must still run.
static u3_noun
_match_tag(c3_w tag)
{
  return u3nq(6, u3nc(3, _slot(14)), u3nt(5, _lit(tag), _slot(28)), _lit(1));
}

static u3_noun
_match_zero(c3_w axis)
{
  return u3nt(5, _lit(0), _slot(axis));
}

static u3_noun
_match_result(void)
{
  return u3nq(6, _match_zero(2), _lit(0), _lit(42));
}

static void
_match_literals(void)
{
  for ( c3_w scry = 0; scry < 2; ++scry ) {
    u3_noun miss = scry ? u3nt(12, _lit(4), _lit(5)) : _lit(0);
    u3_noun leaf = u3nq(6, u3nt(5, _slot(6), _slot(59)), _lit(1), miss);
    // On [helper core], axis 61 holds the field list and 14 the value.
    u3_noun edits = u3nt(10, u3nc(14, _slot(122)),
                         u3nt(10, u3nc(6, _slot(28)), _slot(3)));
    u3_noun pair = u3nt(8, u3nt(9, 2, edits), _match_result());
    u3_noun atom = u3nq(6, u3nc(3, _slot(14)), _lit(1), _lit(0));
    u3_noun last = u3nq(6, u3nc(3, _slot(61)), _match_zero(123), _lit(1));
    u3_noun loop = u3nq(6, _match_zero(61), _lit(7),
                        u3nq(6, last, _lit(8), u3nq(6, atom, _lit(9), pair)));
    u3_noun tuple = u3nt(8, u3nt(8, _lit(loop), u3nt(9, 2, _slot(1))), _match_result());
    u3_noun rest = _lit(99);
    for ( c3_w tag = 100; tag < 110; ++tag ) {
      rest = u3nq(6, _match_tag(tag), _fold_kick(2, _lit(tag), 1), rest);
    }
    u3_noun fol = u3nq(6, _match_tag(17), leaf, u3nq(6, _match_tag(18), tuple, rest));
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
    u3n_prog* prog = u3to(u3n_prog, u3n_find(0, fol));
    u3_assert((prog->byc_u.entry_s >= 2) == !scry);
#endif
    for ( c3_w i = 0; i < 8; ++i ) {
      u3_noun pattern = u3nt(17, 0, 4), value = (i & 1) ? 4 : 5;
      u3_noun want = value == 4 ? 1 : scry ? 60 + i : 0;
      if ( i & 2 ) {
        pattern = u3nt(18, pattern, u3nc(0, 0));
        value = u3nc(value, 90);
        want = want ? 42 : 0;
      }
      u3_noun cor = u3nq(u3k(fol), value, pattern, 0);
      u3_noun handler = u3nt(_lit(u3nt(0, 0, 60 + i)), 0, 0);
      u3_noun kick = u3nt(9, 2, _slot(1));
      u3_noun twice = u3nc(u3k(kick), kick);
      u3_noun result = u3m_soft_run(handler, u3n_nock_on, cor, twice);
      u3_noun expected = u3nt(0, want, want);
      u3_assert(c3y == u3r_sing(result, expected));
      u3z(expected);
      u3z(result);
    }
    if ( !scry ) {
      // Register the tuple helper after the interpreted call sites are warm.
      // Its new mug product selects the nonzero continuation.
      u3m_hate(0);
      c3_w flags = u3C.wag_h;
      u3C.wag_h |= u3o_hashless;
      u3_noun root = u3nc(_lit(83100), 0);
      u3_noun pat = u3nt(18, u3nt(17, 0, 4), u3nc(0, 0));
      u3_noun one = u3nc(pat, u3k(root));
      u3_noun two = u3nc(u3nc(5, 90), u3k(one));
      u3_noun core = u3nc(u3k(fol), u3k(two));
      u3_noun helper = u3nc(u3k(loop), u3k(core));
      u3_noun kick = u3nt(9, 2, _slot(1));
      for ( c3_w i = 0; i < 3; ++i ) {
        u3_assert(0 == u3n_nock_on(u3k(core), u3k(kick)));
      }
      u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), root);
      u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), one);
      u3j_mine(u3nt(u3i_string("two"), _slot(3), 0), two);
      u3j_mine(u3nt(u3i_string("mug"), _slot(7), 0), helper);
      u3_assert(42 == u3n_nock_on(core, kick));
      u3C.wag_h = flags;
      u3z(u3m_love(0));
    }
    u3z(fol);
  }
}

static u3_noun
_fold_child(c3_w axis)
{
  return u3nt(7, _slot(3), _fold_kick(2, _slot(axis), 1));
}

static u3_noun
_fold_tag(c3_w tag)
{
  return u3nt(5, _lit(tag), _slot(12));
}

static u3_noun
_fold_battery(void)
{
  u3_noun outer = u3nt(9, 2, _slot(7));
  u3_noun inner = u3nt(8, outer, _fold_kick(2, _fold_child(26), 2));
  u3_noun body = u3nt(8, inner, _fold_kick(2, _fold_child(27), 2));
  return u3nq(6, _fold_tag(42), _slot(13),
              u3nq(6, _fold_tag(43), body, _slot(0)));
}

static u3_noun
_fold_maker(u3_noun bat, u3_noun sample)
{
  return u3nt(8, sample, u3nc(_lit(bat), _slot(1)));
}

static u3_noun
_radix_maker(u3_noun name)
{
  u3_noun clue = u3nt(name, _slot(7), 0);
  return u3nt(7, _fold_maker(_lit(name), _lit(u3nc(0, 0))),
              u3nt(11, u3nc(c3__fast, _lit(clue)), _slot(1)));
}

#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
static void
_repeat_cases(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93417), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  u3_noun one = u3nc(_radix_maker(u3i_string("dec")), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(one));
  u3_noun item = u3nc(41, 42), tail = u3nc(43, 44);
  for ( c3_w field = 24; field <= 25; field++ ) {
    u3_noun make = u3nt(9, 2, _slot(7));
    u3_noun dec = u3nt(8, make, _fold_kick(2, _slot(56), 2));
    u3_noun loop = u3nt(9, 2, u3nt(10, u3nc(24, dec), _slot(1)));
    u3_noun test = u3nt(5, _lit(0), _slot(24));
    u3_noun bat = u3nq(6, test, _slot(13), u3nc(_slot(field), loop));
    u3_noun sample = u3nc(u3nc(7, u3k(item)), u3k(tail));
    u3_noun gate = u3nt(bat, sample, u3k(one));
    u3p(u3n_prog) ref = u3n_find(0, bat);
    u3n_prog* prog = u3to(u3n_prog, ref);
    u3_assert(prog->byc_u.entry_s == (field == 25 ? 3 : 0));
    u3_noun out = u3n_burn(ref, u3k(gate)), cur = out;
    for ( c3_w n = 7; n; --n ) {
      u3_assert(u3h(cur) == (field == 25 ? item : n));
      cur = u3t(cur);
    }
    u3_assert(cur == tail);
    if ( field == 25 ) {
      u3_weak fast = u3n_repeat_try(gate, prog);
      u3_assert(fast != u3_none && c3y == u3r_sing(fast, out));
      u3z(fast);
      // This constructor returns a soft gate which sets the count to zero.
      u3_noun other = u3nc(_fold_maker(_lit(0), _lit(0)), 0);
      u3_noun alt = u3nt(u3k(bat), u3k(sample), other);
      u3_noun once = u3n_burn(ref, alt);
      u3_assert(u3h(once) == item && u3t(once) == tail);
      u3z(once);
    }
    u3z(out); u3z(gate);
  }
  u3z(tail); u3z(item); u3z(one);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}
#endif

// One caller uses the same literal at a registered and an unregistered
// constructor. Its sibling, when present, still sees the original subject.
static void
_literal_samples(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93232), 0);
  u3_noun one = u3nc(_lit(93233), u3k(root));
  u3_noun mug = c3_s3('m', 'u', 'g');
  u3_noun two = u3nc(_radix_maker(mug), u3k(one));
  u3_noun other = u3nc(u3k(u3h(two)), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), one);
  u3j_mine(u3nt(u3i_string("two"), _slot(3), 0), u3k(two));
  u3_noun values[] = {0, 1, 42, 513, 65537, u3qc_bex(80), u3nc(21, 22)};
  for ( c3_w i = 0; i < c3_array_len(values); i++ ) {
    for ( c3_w keep = 0; keep < 2; keep++ ) {
      u3_noun fol = u3nt(8, u3nt(9, 2, _slot(1)),
                        _fold_kick(2, _lit(u3k(values[i])), 2));
      if ( keep ) fol = u3nc(fol, _slot(1));
      u3p(u3n_prog) prog = u3n_find(0, fol);
      for ( c3_w pass = 0; pass < 4; pass++ ) {
        if ( pass == 2 && i + 1 < c3_array_len(values) ) continue;
        u3_noun sub = pass == 2 ? other : two;
        u3_noun got = u3n_burn(prog, u3k(sub));
        u3_noun want = pass == 2 ? mug : u3r_mug(values[i]);
        u3_assert(keep ? u3h(got) == want && c3y == u3r_sing(u3t(got), sub)
                       : got == want);
        u3z(got);
      }
      u3z(fol);
    }
    u3z(values[i]);
  }
  u3z(other); u3z(two);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}

#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
static u3_noun
_block_call(c3_w axis, u3_noun a, u3_noun b)
{
  return u3nt(8, u3nt(9, axis, _slot(7)), _fold_kick(2, u3nc(a, b), 2));
}

static u3j_harm* rep_driver;

static u3_noun
_byte_arm(c3_w step, c3_t reverse)
{
  u3_noun lo = _block_call(4, _slot(14), _lit(39));
  u3_noun hi = _block_call(10, _slot(14), _lit(81));
  u3_noun test = u3nq(6, lo, u3nq(6, hi, _lit(0), _lit(1)), _lit(1));
  u3_noun op = reverse ? _block_call(11, _lit(step), _slot(14))
                       : _block_call(11, _slot(14), _lit(step));
  return u3nq(6, test, op, _slot(6));
}

static void
_byte_range(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93980), 0), sample = 0;
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  for ( c3_w i = 0; i < 4; i++ ) {
    c3_t inclusive = i & 1, subtract = i >> 1;
    u3_noun row = u3nt(_radix_maker(u3i_string(inclusive ? "gte" : "gth")),
                       _radix_maker(u3i_string(inclusive ? "lte" : "lth")),
                       _radix_maker(u3i_string(subtract ? "sub" : "add")));
    u3_noun lib = u3nc(row, u3k(root));
    u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(lib));
    u3_noun fol = _byte_arm(17, !subtract);
    u3_noun gate = u3nt(fol, 53, lib);
    u3_assert((subtract ? 36 : 70) == u3n_kick_on(u3k(gate)));
    u3j_site site;
    u3j_gate_prep(&site, u3k(gate));
    u3n_byte_range range;
    u3_assert(u3n_gate_range(&site, &range) == u3n_range_shift);
    u3_noun list = 0, expected = 0;
    for ( c3_i byte = 255; byte >= 0; --byte ) {
      c3_w want = range.first <= byte && byte < range.end ? byte + range.shift : byte;
      u3_assert(want == u3j_gate_slam(&site, byte));
      list = u3nc(byte, list);
      expected = u3nc(want, expected);
    }
    u3_noun out = u3qb_turn(list, gate);
    u3_noun tail = list, shared = out;
    for ( c3_i j = 0; j < range.end; j++ ) {
      tail = u3t(tail);
      shared = u3t(shared);
    }
    u3_assert(tail == shared);
    u3z(list);
    u3_assert(c3y == u3r_sing(out, expected));
    u3z(out); u3z(expected);

    // A wider atom after a translated byte still sees the original gate.
    list = u3nt(53, u3qc_bex(80), 0);
    out = u3qb_turn(list, gate);
    u3_assert(u3h(out) == (subtract ? 36 : 70) && u3h(u3t(out)) == u3h(u3t(list)));
    u3z(out); u3z(list);
    const u3n_prog* prog = u3to(u3n_prog, site.pog_p);
    for ( c3_w j = 0; j < 6; j += 2 ) {
      u3j_harm* driver = prog->cal_u.sit_u[j].ham_u;
      driver->liv = c3n;
      u3_assert(u3n_gate_range(&site, &range) == (j ? u3n_range_none : u3n_range_outside));
      driver->liv = c3y;
    }
    u3j_gate_lose(&site);

    // An observable callback must execute even when it returns the same byte.
    u3_noun hint = u3nt(11, u3nc(c3__slog, _lit(39)), u3k(fol));
    u3j_gate_prep(&site, u3nt(hint, 0, u3k(lib)));
    u3_assert(u3n_gate_range(&site, &range) == u3n_range_none);
    logs = 0; u3C.slog_f = _log;
    u3_assert(7 == u3j_gate_slam(&site, 7) && logs == 1);
    u3C.slog_f = 0;
    u3j_gate_lose(&site);

    // A gate with an observable true branch can share an entirely
    // out-of-range list. Any match executes that branch in row order.
    u3_noun test, same;
    u3_assert(c3y == u3r_pqr(fol, 6, &test, NULL, &same));
    u3_noun change = u3nt(11, u3nc(c3__slog, _slot(6)), _lit(177));
    u3_noun guarded = u3nt(u3nq(6, u3k(test), change, u3k(same)), 120, u3k(lib));
    u3_assert(120 == u3n_kick_on(u3k(guarded)));
    u3j_gate_prep(&site, u3k(guarded));
    u3_assert(u3n_gate_range(&site, &range) == u3n_range_outside);
    u3j_gate_lose(&site);
    list = u3nt(7, 120, 0);
    logs = 0; u3C.slog_f = _log;
    out = u3qb_turn(list, guarded);
    u3_assert(out == list && !logs);
    u3z(out); u3z(list);
    list = u3nq(7, 42, 55, 0);
    out = u3qb_turn(list, guarded);
    u3_assert(logs == 2 && logged[0] == 42 && logged[1] == 55);
    expected = u3nq(7, 177, 177, 0);
    u3_assert(c3y == u3r_sing(out, expected));
    u3C.slog_f = 0;
    u3z(expected); u3z(out); u3z(list); u3z(guarded);

    // The current byte is representable, but another byte in the same
    // interval would overflow or underflow. Reversed subtraction also
    // computes a different function of the sample.
    u3_noun other = u3nt(_byte_arm(subtract ? 60 : 180, 0), 70, u3k(lib));
    u3_assert((subtract ? 10 : 250) == u3n_kick_on(u3k(other)));
    u3j_gate_prep(&site, other);
    u3_assert(u3n_gate_range(&site, &range) != u3n_range_shift);
    u3j_gate_lose(&site);
    if ( subtract ) {
      other = u3nt(_byte_arm(90, 1), 70, u3k(lib));
      u3_assert(20 == u3n_kick_on(u3k(other)));
      u3j_gate_prep(&site, other);
      u3_assert(u3n_gate_range(&site, &range) != u3n_range_shift);
      u3j_gate_lose(&site);
    }
    // The same formula in a different library can call a different gate.
    u3_noun alt = u3i_edit(u3k(lib), 11, _fold_maker(_lit(177), _lit(0)));
    u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(alt));
    u3j_gate_prep(&site, u3nt(u3k(fol), 53, alt));
    u3_assert(u3n_gate_range(&site, &range) != u3n_range_shift);
    u3_assert(177 == u3j_gate_slam(&site, 53));
    u3j_gate_lose(&site);
    if ( !i ) sample = u3k(gate);
    u3z(gate);
  }
  u3z(root);
  sample = u3m_love(sample);
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun list = i ? u3nt(53, u3nc(1, 2), 0) : u3nt(53, 42, 7);
    u3_noun arg = u3nt(0, list, u3k(sample));
    u3_noun got = u3m_soft(0, _list_call, u3k(arg));
    u3C.wag_h |= u3o_verbose;
    u3_noun ref = u3m_soft(0, _list_call, arg);
    u3C.wag_h = flags | u3o_hashless;
    u3_assert(u3h(got) != 0 && c3y == u3r_sing(got, ref));
    u3z(got); u3z(ref);
  }
  u3z(sample);
  u3C.wag_h = flags;
}

static void
_byte_singletons(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93981), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  u3_noun lo = _block_call(4, _slot(14), _lit(39));
  u3_noun hi = _block_call(10, _slot(14), _lit(81));
  u3_noun cond = u3nq(6, lo, u3nq(6, hi, _lit(0), _lit(1)), _lit(1));
  u3_noun battery = u3nq(6, u3k(cond), u3nc(_slot(6), _lit(0)), _lit(42));
  u3_noun gates[2];
  for ( c3_w i = 0; i < 2; i++ ) {
    // The same battery calls different comparisons through the same axes.
    u3_noun row = u3nt(_radix_maker(u3i_string(i ? "gth" : "gte")),
                       _radix_maker(u3i_string(i ? "lth" : "lte")), 0);
    u3_noun lib = u3nc(row, u3k(root));
    u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(lib));
    u3_noun gate = u3nt(u3k(battery), 53, u3k(lib));
    u3_noun warm = u3n_kick_on(u3k(gate));
    u3_assert(u3h(warm) == 53 && u3t(warm) == 0);
    u3z(warm);
    u3j_site site;
    u3j_gate_prep(&site, u3k(gate));
    u3a_byte_set set = {0};
    u3_assert(u3n_byte_singletons(&site, &set));
    u3_noun list = u3nc(u3qc_bex(80), 0), want = u3nc(42, 0);
    for ( c3_i byte = 255; byte >= 0; --byte ) {
      c3_t hit = i ? byte > 39 && byte < 81 : byte >= 39 && byte <= 81;
      u3_assert(((set.bits[byte >> 6] >> (byte & 63)) & 1) == hit);
      list = u3nc(byte, list);
      want = u3nc(hit ? u3nc(byte, 0) : 42, want);
    }
    u3_noun got = u3qb_turn(list, gate);
    u3_assert(c3y == u3r_sing(got, want));
    u3z(got); u3z(want); u3z(list);
    const u3n_prog* prog = u3to(u3n_prog, site.pog_p);
    for ( c3_w j = 0; j < 4; j += 2 ) {
      u3j_harm* harm = prog->cal_u.sit_u[j].ham_u;
      harm->liv = c3n;
      u3_assert(!u3n_byte_set_valid(&site, &set));
      harm->liv = c3y;
    }
    u3j_gate_lose(&site);
    if ( !i ) {
      u3_noun lower = _block_call(4, _slot(14), _lit(10));
      u3_noun upper = _block_call(10, _slot(14), _lit(20));
      u3_noun test = u3nq(6, u3k(cond), _lit(0),
                          u3nq(6, lower, upper, _lit(1)));
      u3_noun other = u3nt(u3nq(6, test, u3nc(_slot(6), _lit(0)), _lit(42)),
                           53, u3k(lib));
      u3z(u3n_kick_on(u3k(other)));
      u3j_gate_prep(&site, other);
      u3_assert(u3n_byte_singletons(&site, &set));
      u3_assert((set.bits[0] >> 53 & 1) && !(set.bits[0] >> 18 & 1));
      u3_noun hit = u3j_gate_slam(&site, 18);
      u3_assert(u3h(hit) == 18 && !u3t(hit));
      u3z(hit);
      u3_assert(u3n_byte_singletons(&site, &set) && (set.bits[0] >> 18 & 1));
      u3j_gate_lose(&site);
    }
    gates[i] = gate;
    u3z(lib);
  }
  // Reusing an ancestor battery on a child road must recheck its library.
  u3m_hate(0);
  for ( c3_w pass = 0; pass < 3; pass++ ) {
    u3j_site site;
    u3j_gate_prep(&site, u3k(gates[pass & 1]));
    u3a_byte_set set = {0};
    c3_w tries = 0;
    while ( !u3n_byte_singletons(&site, &set) && tries < 64 ) {
      u3z(u3j_gate_slam(&site, 53));
      ++tries;
    }
    u3_assert(tries < 64 && ((set.bits[0] >> 39) & 1) == !(pass & 1));
    u3j_gate_lose(&site);
  }
  u3z(u3m_love(0));
  u3z(gates[0]); u3z(gates[1]);
  u3z(battery); u3z(cond); u3z(root);

  // Unproved rows still run their hint in order, including non-byte samples.
  u3_noun test = u3nt(5, _lit('a'), _slot(6));
  u3_noun log = u3nt(11, u3nc(c3__slog, _slot(6)), _slot(6));
  u3_noun gate = u3nt(u3nq(6, test, u3nc(_slot(6), _lit(0)), log), 0, 0);
  u3_noun list = u3nq('a', 99, 'a', u3nc(256, 0));
  logs = 0; u3C.slog_f = _log;
  u3_noun got = u3qb_turn(list, gate);
  u3C.slog_f = 0;
  u3_noun want = u3nq(u3nc('a', 0), 99, u3nc('a', 0), u3nc(256, 0));
  u3_assert(c3y == u3r_sing(got, want) && logs == 2 &&
            logged[0] == 99 && logged[1] == 256);
  u3z(want); u3z(got); u3z(list); u3z(gate);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}

static void
_block_log(u3_noun value)
{
  if ( rep_driver ) rep_driver->liv = c3n;
  _log(value);
}

static void
_block_map(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun clue = u3nt(u3i_string("rep"), _slot(7), 0);
  // The interpreted packer returns its full input list when the jet is disabled.
  u3_noun pack = u3nt(7, _fold_maker(_slot(13), _lit(0)),
                       u3nt(11, u3nc(c3__fast, _lit(clue)), _slot(1)));
  u3_noun row = u3nt(pack, _radix_maker(u3i_string("turn")), _radix_maker(u3i_string("rip")));
  u3_noun root = u3nc(_lit(93973), 0), one = u3nc(_lit(93974), u3k(root));
  u3_noun lib = u3nc(row, u3k(one));
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), one);
  u3j_mine(u3nt(u3i_string("two"), _slot(3), 0), u3k(lib));

  u3_noun rip = _block_call(11, _slot(28), _slot(58));
  u3_noun map = _block_call(10, u3nt(7, _slot(3), rip), _slot(59));
  u3_noun fol = _block_call(4, _slot(28), u3nt(7, _slot(3), map));
  const u3n_prog* prog = u3to(u3n_prog, u3n_find(0, fol));
  u3_noun gate = u3nt(_slot(6), 0, 0);
  u3_noun atom = u3i_string("an atom spanning several words");
  for ( c3_w b = 0; b <= u3a_word_bits_log; ++b ) {
    u3_noun core = u3nt(u3k(fol), u3nt(b, u3k(atom), u3k(gate)), u3k(lib));
    u3_noun out = u3n_kick_on(u3k(core));
    u3_assert(c3y == u3r_sing(atom, out)); u3z(out);
    out = u3n_blocks_try(core, prog);
    u3_assert(c3y == u3r_sing(atom, out)); u3z(out);
    u3z(core);
  }
  u3z(atom); u3z(gate);

  // Change the packer's driver during the callback. Every call occurs
  // exactly once and the packer receives the original, untruncated values.
  u3C.slog_f = _block_log;
  for ( c3_w i = 0; i < 2; ++i ) {
    u3_noun value = i ? u3nq(6, u3nt(5, _slot(6), _lit('a')), _lit(0), _lit(257)) : _lit(7);
    u3_noun log = u3nt(11, u3nc(c3__slog, _slot(6)), value);
    u3_noun core = u3nt(u3k(fol), u3nt(3, 0x626261, u3nt(log, 0, 0)), u3k(lib));
    logs = 0;
    u3_assert((i ? 0x010100 : 0x070707) == u3n_blocks_try(core, prog) && logs == 3);
    rep_driver = prog->cal_u.sit_u[0].ham_u;
    logs = 0;
    u3_noun result = u3n_blocks_try(core, prog);
    u3_noun want = i ? u3nq(0, 257, 257, 0) : u3nq(7, 7, 7, 0);
    u3_assert(logs == 3 && logged[0] == 'a' && logged[1] == 'b' && logged[2] == 'b');
    u3_assert(c3y == u3r_sing(result, want));
    rep_driver->liv = c3y;
    rep_driver = 0;
    u3z(result); u3z(want); u3z(core);
  }
  u3C.slog_f = 0;

  u3_noun alternate = u3i_edit(u3k(lib), 4, _fold_maker(_lit(881), _lit(0)));
  u3_noun core = u3nt(u3k(fol), u3nt(3, 42, u3nt(_slot(6), 0, 0)), alternate);
  u3_assert(u3_none == u3n_blocks_try(core, prog));
  u3_assert(881 == u3n_kick_on(core));
  // The name alone cannot select this optimization.
  core = u3nt(_lit(42), u3nt(3, 0, 0), lib);
  u3j_mine(u3nt(u3i_string("run"), _slot(7), 0), u3k(core));
  u3_assert(42 == u3n_kick_on(core));
  u3z(fol);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}
#endif

// The two library cores install genuine +gth and +cut at the synthetic
// program's call sites. Replacing the latter changes the Nock result.
static void
_window_search(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93971), 0);
  u3_noun one = u3nc(_radix_maker(u3i_string("gth")), u3k(root));
  u3_noun two = u3nc(_radix_maker(c3__cut), u3k(one));
  u3_noun observed = u3nt(11, u3nc(c3__slog, _lit(57)), _lit(42));
  u3_noun other = u3nc(_fold_maker(observed, _lit(0)), u3k(one));
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), one);
  u3j_mine(u3nt(u3i_string("two"), _slot(3), 0), u3k(two));

  u3_noun cmp = u3nt(8, u3nt(9, 2, _slot(15)),
                      _fold_kick(2, u3nc(_slot(28), _slot(58)), 2));
  u3_noun args = u3nt(_lit(3), u3nc(_slot(28), _slot(118)), _slot(239));
  u3_noun cut = u3nt(8, u3nt(9, 2, _slot(7)), _fold_kick(2, args, 2));
  u3_noun recur = u3nt(9, 2, u3nt(10, u3nc(12, u3nc(4, _slot(12))), _slot(1)));
  u3_noun body = u3nq(6, cmp, _lit(81),
                      u3nq(6, u3nt(5, _slot(110), cut), _lit(42), recur));
  const c3_y text[] = "xxxxxxxxxxxxxxxxb\0c";
  u3_atom hay = u3i_bytes(sizeof(text) - 1, text);
  struct { c3_w start, end, width, needle, result; c3_t native; } rows[] = {
    {0, 16, 3, 0x630062, 42, 1}, {0, 15, 3, 0x630062, 81, 1},
    {1, 16, 3, 0x630062, 42, 1}, {0, 16, 3, 0x630061, 81, 1},
    {0, 18, 2, 'c', 42, 0}, {0, 18, 0, 0, 42, 0},
    {8, 7, 1, 'x', 81, 0}, {0, 16, 1, 42, 42, 0}
  };
  logs = 0;
  u3C.slog_f = _log;
  for ( size_t i = 0; i < c3_array_len(rows); ++i ) {
    u3_noun sample = u3nq(rows[i].start, rows[i].end, rows[i].width,
                          u3nc(rows[i].needle, u3k(hay)));
    u3_noun lib = (i + 1 == c3_array_len(rows)) ? other : two;
    u3_noun core = u3nt(u3k(body), sample, u3k(lib));
    u3_assert(rows[i].result == u3n_kick_on(u3k(core)));
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
    const u3n_prog* prog = u3to(u3n_prog, u3n_find(0, body));
    u3_assert(prog->cal_u.len_w == 5);
    u3_assert((rows[i].native ? rows[i].result : u3_none) == u3n_window_try(core, prog));
    if ( !i ) {
      u3j_harm* cut = prog->cal_u.sit_u[1].ham_u;
      cut->liv = c3n;
      u3_assert(u3_none == u3n_window_try(core, prog));
      cut->liv = c3y;
    }
#endif
    u3z(core);
  }
  u3_assert(logs == 1 && logged[0] == 57);

  // The same resolved calls surround an effect on the recursive edge.
  // Each search visits offsets zero and one before matching at two.
  u3_noun trace = u3nt(11, u3nc(c3__slog, _lit(58)), u3k(u3r_at(127, body)));
  u3_noun effect = u3i_edit(u3k(body), 127, trace);
  u3_noun text2 = u3i_string("xxabcdefghijklmnop");
  u3_noun row = u3nq(0, 15, 3, u3nc(c3_s3('a', 'b', 'c'), text2));
  u3_noun core = u3nt(effect, row, u3k(two));
  for ( c3_w pass = 0; pass < 2; ++pass ) {
    u3_assert(42 == u3n_kick_on(u3k(core)));
  }
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
  const u3n_prog* prog = u3to(u3n_prog, u3n_find(0, u3h(core)));
  u3_assert(prog->cal_u.len_w == 5 && u3n_window_try(core, prog) == u3_none);
#endif
  u3_assert(logs == 5 && logged[1] == 58 && logged[4] == 58);
  u3C.slog_f = 0;
  u3z(core);
  u3z(hay); u3z(body); u3z(two); u3z(other);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}

static u3_noun
_sort_rows(u3_noun arg)
{
  return u3qb_sort(u3t(arg), u3h(arg));
}

static void
_sort_field_check(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93429), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  u3_noun kick = _fold_kick(2, u3nc(_slot(56), _slot(58)), 2);
  const char* orders[] = {"lth", "lte", "gth", "gte"};
  u3_noun sample = 0;
  const c3_w length = 137;
  for ( c3_w k = 0; k <= c3_array_len(orders); k++ ) {
    // Substituting a gate that always returns yes reverses the whole list.
    c3_t constant = k == c3_array_len(orders);
    u3_noun make = constant ? _fold_maker(_lit(c3y), _lit(0))
                            : _radix_maker(u3i_string(orders[k]));
    u3_noun lib = u3nc(make, u3k(root));
    u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(lib));
    // Clay puts a literal source position around the comparison and the
    // lookup of its numeric gate.
    const c3_w depth[] = {40, 62, 63, 0, 0};
    u3_noun path = u3ka_dec(u3qc_bex(3 + depth[k]));
    u3_noun get = u3nt(9, 2, _slot(path));
    for ( c3_w i = 0; i < depth[k]; i++ ) lib = u3nc(0, lib);
    if ( !(k & 1) ) get = u3nt(11, u3nc(c3__spot, _lit(32)), get);
    u3_noun body = u3nt(8, get, u3k(kick));
    if ( !(k & 1) ) body = u3nt(11, u3nc(c3__spot, _lit(31)), body);
    u3_noun gate = u3nt(body, 0, lib);
    if ( k == 0 ) sample = u3k(gate);
    for ( c3_w shape = 0; shape < 4; shape++ ) {
      const c3_w sparse[4] = {3, 259, 263, u3a_direct_max};
      u3_noun rows = 0;
      for ( c3_w i = length; i--; ) {
        c3_w idx = i % 4;
        u3_noun key = idx;
        if ( shape == 0 && idx >= 2 ) key = u3ka_add(u3qc_bex(70), idx);
        else if ( shape == 2 ) key = sparse[idx];
        else if ( shape == 3 ) key = 0;
        rows = u3nc(u3nc(key, i), rows);
      }
      u3_noun result = u3qb_sort(rows, gate), cur = result;
      c3_w groups = (constant || shape == 3) ? 1 : 4;
      for ( c3_w group = 0; group < groups; group++ ) {
        for ( c3_w n = 0; n < length; n++ ) {
          c3_w id = (constant || (k & 1)) ? length - 1 - n : n;
          if ( groups > 1 && id % 4 != (k >= 2 ? 3 - group : group) ) continue;
          u3_assert(u3t(u3h(cur)) == id);
          cur = u3t(cur);
        }
      }
      u3_assert(cur == 0);
      u3z(rows); u3z(result);
    }
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
    u3j_site site;
    c3_t descending, inclusive;
    u3j_gate_prep(&site, u3k(gate));
    c3_w axis = u3n_sort_field(&site, &descending, &inclusive);
    u3_assert(constant ? axis == 0
                       : axis == 2 && descending == (k >= 2) && inclusive == (k & 1));
    u3j_gate_lose(&site);
#endif
    u3z(gate);
  }
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
  u3_noun dynamic = u3nt(11, u3nc(c3__spot, _slot(6)), u3k(u3h(sample)));
  u3j_site site;
  c3_t descending, inclusive;
  u3j_gate_prep(&site, u3nc(dynamic, u3k(u3t(sample))));
  u3_assert(c3y == u3j_gate_slam(&site, u3nc(u3nc(1, 0), u3nc(2, 0))));
  u3_assert(!u3n_sort_field(&site, &descending, &inclusive));
  u3j_gate_lose(&site);

  // The same library under the left row can change at the next comparison.
  u3_noun lib = u3t(u3t(sample));
  for ( c3_w i = 0; i < 40; i++ ) lib = u3t(lib);
  u3_noun nested = u3k(lib);
  for ( c3_w i = 0; i < 64; i++ ) nested = u3nc(0, nested);
  u3_noun path = u3ka_dec(u3ka_mul(26, u3qc_bex(64)));
  u3_noun cmp_bat = u3nt(8, u3nt(9, 2, _slot(path)), u3k(kick));
  u3j_gate_prep(&site, u3nt(cmp_bat, 0, 0));
  u3_assert(c3y == u3j_gate_slam(&site, u3nc(u3nc(1, nested), u3nc(2, 0))));
  u3_assert(!u3n_sort_field(&site, &descending, &inclusive));
  u3j_gate_lose(&site);
#endif
  // A custom predicate logs its left argument. Both outcomes of the
  // first call resume at the second comparison with the original pivot.
  u3_noun hint = u3nc(c3__slog, _slot(12));
  u3_noun cmp = u3nt(u3nt(11, hint, u3nt(5, _slot(12), _lit(7))), 0, 0);
  u3C.slog_f = _log;
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun a = i ? 7 : 5, b = i ? 5 : 7;
    u3_noun list = u3nc(3, u3nq(a, b, 4, 0));
    logs = 0;
    u3_noun out = u3qb_sort(list, cmp);
    u3_noun want = u3nc(7, u3nq(3, 5, 4, 0));
    u3_assert(c3y == u3r_sing(out, want));
    u3_assert(logs == 4 && logged[0] == a && logged[1] == b &&
              logged[2] == 4 && logged[3] == 4);
    u3z(list); u3z(out); u3z(want);
  }
  u3C.slog_f = 0;
  u3z(cmp);
  u3z(root); u3z(kick);
  sample = u3m_love(sample);
  // A valid first pair is followed by a missing field or a cell key.
  for ( c3_w i = 0; i < 2; i++ ) {
    u3_noun bad = i ? u3nc(u3nc(1, 2), 3) : 4;
    u3_noun rows = u3nc(u3nc(1, 0), u3nq(u3nc(2, 0), bad, u3nc(3, 0), 0));
    if ( !i ) {
      u3_noun got = u3m_soft_run(0, u3qb_sort, u3k(rows), u3k(sample));
      u3C.wag_h |= u3o_verbose;
      u3_noun ref = u3m_soft_run(0, u3qb_sort, u3k(rows), u3k(sample));
      u3C.wag_h = flags | u3o_hashless;
      u3_assert(u3h(got) == 2 && u3h(u3h(u3t(got))) == c3__spot);
      u3_assert(c3y == u3r_sing(got, ref));
      u3z(got); u3z(ref);
    }
    u3_noun arg = u3nc(u3k(sample), rows);
    u3_noun got = u3m_soft(0, _sort_rows, u3k(arg));
    u3C.wag_h |= u3o_verbose;
    u3_noun ref = u3m_soft(0, _sort_rows, arg);
    u3C.wag_h = flags | u3o_hashless;
    u3_assert(u3h(got) == (i ? c3__fail : c3__exit) && c3y == u3r_sing(got, ref));
    u3z(got); u3z(ref);
  }
  u3z(sample);
  u3C.wag_h = flags;
}

static void
_radix_check(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93731), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  u3_noun mul = u3nt(8, u3nt(9, 5, _slot(15)),
                      _fold_kick(2, u3nc(_slot(30), _slot(29)), 2));
  u3_noun bat = u3nt(8, u3nt(9, 4, _slot(15)),
                      _fold_kick(2, u3nc(_slot(28), u3nt(7, _slot(3), mul)), 2));
  u3_noun digits = u3_nul;
  for ( c3_w i = 0; i < 70; ++i ) digits = u3nc(i % 32, digits);
  u3_noun prefix = u3qc_bex(71);
  for ( c3_w pass = 0; pass < 4; ++pass ) {
    // Check both conversions against a substituted arithmetic library.
    u3_noun radix = pass < 2 ? 32 : 1000;
    c3_t changed = pass & 1;
    u3_noun one = u3nc(u3nc(_radix_maker(c3__add),
                            _radix_maker(changed ? c3__add : c3__mul)), u3k(root));
    u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(one));
    u3_noun gate = u3nt(u3k(bat), u3nc(0, u3k(prefix)), u3nc(radix, one));
    u3_noun expected = u3k(prefix);
    for ( u3_noun t = digits; t; t = u3t(t) ) {
      expected = changed ? u3ka_add(expected, radix) : u3ka_mul(expected, radix);
      expected = u3ka_add(expected, u3h(t));
    }
    u3_noun result = u3qb_roll(digits, gate);
    u3_assert(c3y == u3r_sing(result, expected));
    u3j_site site;
    u3j_gate_prep(&site, u3k(gate));
    u3_weak packed = u3n_fold_digits(&site, prefix, digits);
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
    u3_assert(changed ? packed == u3_none : packed != u3_none && c3y == u3r_sing(packed, expected));
#endif
    if ( packed != u3_none ) u3z(packed);
    u3_noun bad = u3kb_weld(u3k(digits), u3nc(radix, 0));
    u3_assert(u3_none == u3n_fold_digits(&site, 0, bad));
    u3z(bad);
    u3_assert(u3_none == u3n_fold_digits(&site, 0, 17));
    u3j_gate_lose(&site);
    u3z(result); u3z(expected); u3z(gate);
  }
  u3z(prefix); u3z(digits); u3z(bat); u3z(root);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}

static void
_skim_prefix_check(void)
{
  c3_w flags = u3C.wag_h;
  u3C.wag_h |= u3o_hashless;
  u3m_hate(0);
  u3_noun root = u3nc(_lit(93732), 0);
  u3j_mine(u3nt(u3i_string("k135"), _lit(0), 0), u3k(root));
  u3_noun one = u3nc(_lit(93733), root);
  u3j_mine(u3nt(u3i_string("one"), _slot(3), 0), u3k(one));
  u3_noun key = u3nc(41, 0), long_key = u3nc(41, u3nc(42, 0));
  u3_noun rows = u3nq(u3k(key), u3k(long_key), u3nc(99, 0), 0);
  for ( c3_w pass = 0; pass < 4; ++pass ) {
    c3_t changed = pass == 3;
    u3_noun two = u3nc(_radix_maker(changed ? c3_s4('s','l','a','g') : c3_s4('s','c','a','g')), u3k(one));
    u3j_mine(u3nt(u3i_string("two"), _slot(3), 0), u3k(two));
    u3_noun args = u3nc(_slot(30), u3nt(7, _slot(3), _slot(6)));
    u3_noun call = u3nt(8, u3nt(9, 2, _slot(31)), _fold_kick(2, args, 2));
    u3_noun bat = (pass & 1) ? u3nt(5, call, _slot(30)) : u3nt(5, _slot(30), call);
    u3_noun len = pass == 1 ? 2 : pass == 2 ? 0 : 1;
    u3_noun gate = u3nt(bat, 0, u3nt(len, pass == 2 ? 0 : u3k(key), two));
    u3_noun expected = changed ? 0 : pass == 2 ? u3k(rows) :
                       pass == 1 ? u3nc(u3k(key), 0) : u3nt(u3k(key), u3k(long_key), 0);
    u3_noun result = u3qb_skim(rows, gate);
    u3_assert(c3y == u3r_sing(result, expected));
    u3j_site site;
    u3j_gate_prep(&site, u3k(gate));
    u3_weak rest = u3n_skim_prefix(&site, rows);
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
    u3_assert(changed ? rest == u3_none : rest != u3_none && c3y == u3r_sing(rest, expected));
#endif
    if ( rest != u3_none ) u3z(rest);
    if ( pass == 1 ) {
      // A differing head still has to visit a malformed tail inside the count.
      u3_noun bad = u3nt(u3k(key), u3nc(99, 17), 0);
      u3_assert(u3_none == u3n_skim_prefix(&site, bad));
      u3z(bad);
    }
    u3j_gate_lose(&site);
    u3z(gate); u3z(result); u3z(expected);
  }
  u3z(rows); u3z(long_key); u3z(key); u3z(one);
  u3z(u3m_love(0));
  u3C.wag_h = flags;
}

static u3_noun
_fold_context(u3_noun merge)
{
  u3_noun inner = _fold_maker(merge, _slot(6));
  return u3nc(_fold_maker(inner, _lit(0)), 0);
}

static u3_noun
_fold_input(c3_w depth, c3_w leaf, c3_w branch)
{
  u3_noun tree = u3nt(branch, u3nc(leaf, 0), u3nc(leaf, 73));
  while ( depth-- ) tree = u3nt(branch, u3k(tree), tree);
  return tree;
}

static u3_noun
_fold_bit(unsigned table, c3_w axis, unsigned shift)
{
  return u3nq(6, _slot(axis), _lit((table >> shift) & 1),
                               _lit((table >> (shift + 1)) & 1));
}

// Each leaf pair occurs twice. The distinct pairs fill the table twice.
static u3_noun
_fold_wide(c3_w i, u3_noun leaves[2], unsigned table, unsigned* bit)
{
  if ( i >= 8192 ) {
    unsigned side = __builtin_parity(i);
    unsigned child = (table >> (1 + side)) & 1;
    *bit = (table >> (3 * child)) & 1;
    u3_noun pair = u3nt(43, u3k(leaves[side]), u3k(leaves[1 - side]));
    return u3nt(43, u3k(pair), pair);
  }
  unsigned a, b;
  u3_noun head = _fold_wide(2 * i, leaves, table, &a);
  u3_noun tail = _fold_wide(2 * i + 1, leaves, table, &b);
  *bit = (table >> (2 * a + b)) & 1;
  return u3nt(43, head, tail);
}

static void
_fold_tables(u3_noun bat, u3_noun fire)
{
  // Compute the reference alongside construction of a Fibonacci DAG.
  for ( unsigned table = 0; table < 16; table++ ) {
    u3_noun prev = u3nc(42, 0), tree = u3nc(42, 1);
    unsigned a = 0, b = 1;
    for ( unsigned depth = 0; depth < 14; depth++ ) {
      u3_noun next = u3nt(43, prev, u3k(tree));
      prev = tree;
      tree = next;
      unsigned bit = (table >> (2 * a + b)) & 1;
      a = b;
      b = bit;
    }
    // The same completed subtree also occurs on both sides of a long spine.
    u3_noun spine = u3k(tree);
    unsigned product = b;
    for ( unsigned i = 0; i < 320; i++ ) {
      if ( i & 1 ) {
        spine = u3nt(43, u3k(prev), spine);
        product = (table >> (2 * a + product)) & 1;
      }
      else {
        spine = u3nt(43, spine, u3k(prev));
        product = (table >> (2 * product + a)) & 1;
      }
    }
    u3z(prev);
    u3_noun leaves[2] = {u3nc(42, 0), u3nc(42, 1)};
    unsigned wide_bit;
    u3_noun wide = _fold_wide(1, leaves, table, &wide_bit);
    u3z(leaves[0]); u3z(leaves[1]);
    for ( unsigned direct = 0; direct < 2; direct++ ) {
      c3_w lhs = direct ? 2 : 30, rhs = direct ? 3 : 6;
      u3_noun merge = u3nq(6, _slot(lhs), _fold_bit(table, rhs, 0), _fold_bit(table, rhs, 2));
      u3_noun gate;
      if ( direct ) {
        u3_noun kids = u3nc(_fold_kick(2, _slot(26), 1), _fold_kick(2, _slot(27), 1));
        u3_noun body = u3nt(7, kids, merge);
        u3_noun arm = u3nq(6, _fold_tag(42), _slot(13),
                            u3nq(6, _fold_tag(43), body, _slot(0)));
        gate = u3nt(arm, u3k(tree), 0);
      }
      else gate = u3nt(u3k(bat), u3k(tree), _fold_context(merge));
      u3_noun deep = u3i_edit(u3k(gate), 6, u3k(spine));
      u3_noun broad = u3i_edit(u3k(gate), 6, u3k(wide));
      u3_assert(u3n_nock_on(gate, u3k(fire)) == b);
      u3_assert(u3n_nock_on(deep, u3k(fire)) == product);
      u3_assert(u3n_nock_on(broad, u3k(fire)) == wide_bit);
    }
    u3z(wide); u3z(spine); u3z(tree);
  }
}

static c3_w _fold_logs;

static void
_fold_log(u3_noun message)
{
  u3_assert(message == 88);
  ++_fold_logs;
  u3z(message);
}

static c3_w _fold_jets;

static u3_noun
_fold_sample_jet(u3_noun core)
{
  ++_fold_jets;
  return 88;
}

// One recursive site resolves to a jet only for the empty leaf sample.
static void
_fold_sample_dispatch(u3_noun bat, u3_noun context, u3_noun fire)
{
  u3n_prog* prog = u3to(u3n_prog, u3n_find(0, bat));
  u3j_site* site = prog->cal_u.sit_u + 3;
  u3_assert(site->axe == 2 && site->loc == u3_none);
  u3j_site saved = *site;
  u3j_core driver = { .cos_c = "fold" };
  u3j_harm jet = { .fun_f = _fold_sample_jet, .liv = c3y, .ice = c3y };
  u3j_fink* fine = u3a_malloc(sizeof(*fine) + sizeof(u3j_fist));
  fine->len_w = 1;
  fine->sat = u3nc(42, 0);
  fine->fis_u[0] = (u3j_fist){bat, 6};
  site->loc = 0;
  site->fon_o = c3n;
  site->fin_p = u3of(u3j_fink, fine);
  site->jet_o = c3y;
  site->cop_u = &driver;
  site->ham_u = &jet;
  _fold_jets = 0;
  u3_noun gate = u3nt(u3k(bat), _fold_input(4, 42, 43), u3k(context));
  u3_assert(u3n_nock_on(gate, u3k(fire)) == 88 && _fold_jets == 16);
  *site = saved;
  u3z(fine->sat);
  u3a_free(fine);
}

static void
_fold_check(void)
{
  u3_noun bat = _fold_battery();
  u3_noun merge = u3nq(6, u3nt(5, _lit(0), _slot(30)), _slot(6), _slot(30));
  u3_noun context = _fold_context(merge);
  u3_noun tree = _fold_input(11, 42, 43);
  u3_noun fire = u3nt(9, 2, _slot(1));
  for ( unsigned i = 0; i < 4; i++ ) {
    u3_noun seed = i & 1 ? _fold_context(_lit(99)) : u3k(context);
    u3_noun core = u3nt(u3k(bat), u3k(tree), seed);
    u3_noun result = u3n_nock_on(core, u3k(fire));
    u3_assert(result == (i & 1 ? 99 : 73));
  }
  _fold_sample_dispatch(bat, context, fire);
  _fold_tables(bat, fire);
  u3_noun effect = u3nt(11, u3nc(c3__slog, _lit(88)), _lit(1));
  u3_noun small = _fold_input(4, 42, 43);
  u3C.slog_f = _fold_log;
  _fold_logs = 0;
  u3_noun result = u3n_nock_on(u3nt(u3k(bat), small, _fold_context(effect)), u3k(fire));
  u3C.slog_f = 0;
  u3_assert(result == 1 && _fold_logs == 31);
  // A constructor hint must run even if its returned gate is a pure selector.
  u3_noun factory = u3nt(11, u3nc(c3__slog, _lit(88)), u3k(u3h(context)));
  u3_noun gate = u3nt(u3k(bat), _fold_input(4, 42, 43), u3nc(factory, 0));
  u3C.slog_f = _fold_log;
  _fold_logs = 0;
  result = u3n_nock_on(gate, u3k(fire));
  u3C.slog_f = 0;
  u3_assert(result == 73 && _fold_logs == 31);
  if ( u3R == &u3H->rod_u ) {
    u3_noun bad = u3nt(43, u3k(tree), u3nc(41, 0));
    u3_noun failure = u3m_soft(0, _burn_twice,
                         u3nc(u3nt(u3k(bat), bad, u3k(context)), u3k(fire)));
    u3_assert(u3h(failure) == c3__exit);
    u3z(failure);
  }
  u3z(context);
  u3z(tree);
  u3z(fire);
  u3z(bat);
}

static c3_w _arm_punts;

static u3_weak
_arm_punt(u3_noun core)
{
  ++_arm_punts;
  return u3_none;
}

// Each pushed value calls an interpreted leaf. The last call supplies the
// product, so changing the leaf can change both the value and its effects.
static void
_arm_result_cases(void)
{
  u3m_hate(0);
  u3_noun arm = u3nt(9, 2, _slot(2047));
  for ( c3_w i = 8; i-- > 0; ) {
    arm = u3nt(8, u3nt(9, 2, _slot((8u << i) - 1)), arm);
  }
  u3_noun caller = u3nc(u3nt(9, 4, _slot(1)), _lit(0));
  u3p(u3n_prog) ref = u3n_find(0, caller);
  u3_noun battery = u3nc(arm, 0);
  u3_noun leaf = u3nc(_slot(3), _slot(3));
  for ( c3_w value = 41; value < 43; ++value ) {
    u3_weak previous = u3_none;
    for ( c3_w pass = 0; pass < 4; ++pass ) {
      u3_noun core = u3nt(u3k(battery), 0, u3nc(u3k(leaf), value));
      u3_noun product = u3n_burn(ref, core);
      u3_assert(u3t(product) == 0 && u3h(u3h(product)) == value &&
                u3t(u3h(product)) == value);
      // Keep the earlier cell alive to distinguish reuse from reallocation.
      if ( previous != u3_none ) {
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
        if ( pass == 3 ) u3_assert(previous == u3h(product));
#endif
        u3z(previous);
      }
      previous = u3k(u3h(product));
      u3z(product);
    }
    u3z(previous);
  }
  // Relocking any inner call site invalidates the recorded execution.
  u3j_site* outer = u3to(u3n_prog, ref)->cal_u.sit_u;
  u3n_prog* builder = u3to(u3n_prog, outer->pog_p);
  u3j_site* site = &builder->cal_u.sit_u[0];
  u3j_site_ream(site);

  // A native punt still executes, even when fallback yields the same noun.
  u3j_site saved = *site;
  u3j_harm jet = { .fun_f = _arm_punt, .liv = c3y, .ice = c3y };
  u3j_core driver = { .cos_c = "arm-punt" };
  u3j_fink* fine = u3a_malloc(sizeof(*fine));
  fine->len_w = 0;
  fine->sat = u3nc(u3k(leaf), 42);
  site->loc = 0;
  site->fin_p = u3of(u3j_fink, fine);
  site->jet_o = c3y;
  site->cop_u = &driver;
  site->ham_u = &jet;
  _arm_punts = 0;
  for ( c3_w pass = 0; pass < 3; ++pass ) {
    u3_noun product = u3n_burn(ref, u3nt(u3k(battery), 0, u3k(fine->sat)));
    u3_assert(u3h(u3h(product)) == 42 && _arm_punts == pass + 1);
    u3z(product);
  }
  *site = saved;
  u3z(fine->sat);
  u3a_free(fine);

  u3_noun logging = u3nt(11, u3nc(c3__slog, _lit(88)), leaf);
  u3_noun core = u3nt(battery, 0, u3nc(logging, 43));
  _fold_logs = 0;
  u3C.slog_f = _fold_log;
  for ( c3_w pass = 0; pass < 3; ++pass ) {
    u3_noun product = u3n_burn(ref, u3k(core));
    u3_assert(u3h(u3h(product)) == 43 && u3t(u3h(product)) == 43);
    u3_assert(_fold_logs == 9 * (pass + 1));
    u3z(product);
  }
  u3C.slog_f = 0;
  u3z(core);
  u3z(caller);
  u3z(u3m_love(0));
}

static c3_w _binding_logs;

static void
_binding_log(u3_noun message)
{
  u3_assert(message == 88);
  _binding_logs++;
  u3z(message);
}

// The first binding calls a leaf three times. Later calls use the original
// core and the caller returns the bound value as its last field.
static u3_noun
_binding_repeat(u3_noun battery, u3_noun expected)
{
  u3_assert(u3_nul != u3R->ski.gul);
  u3_noun early = u3h(expected), late = u3t(expected);
  u3_noun next = u3nt(9, 22, _slot(3)), last = u3nt(9, 47, _slot(3));
  u3_noun body = u3nc(u3k(next), u3nc(next, u3nc(last, _slot(2))));
  u3_noun first = u3nt(8, u3nt(9, 10, _slot(1)), body);
  u3_noun outer = u3nc(u3nt(7, _slot(1), first), _lit(0));
  u3_noun tree = u3nc(outer, battery);
  u3_noun caller = u3nc(u3nt(9, 4, _slot(1)), _lit(0));
  u3p(u3n_prog) ref = u3n_find(0, caller);
  u3_weak previous = u3_none;
  _binding_logs = 0;
  for ( c3_w i = 0; i < 8; ++i ) {
    u3_noun sample = i < 4 ? 51 : 52;
    u3_noun product = u3n_burn(ref, u3nc(u3k(tree), sample));
    u3_noun arm = u3h(product), fields = u3h(arm), value = u3t(u3t(u3t(fields)));
    u3_noun mid = u3h(fields), other = u3h(u3t(fields));
    u3_assert(u3t(product) == 0 && u3t(arm) == 0 &&
              u3h(mid) == sample && u3t(mid) == sample && c3y == u3r_sing(mid, other));
    u3_noun want = early ? early : sample;
    u3_assert(u3h(value) == want && u3h(u3t(value)) == want && u3t(u3t(value)) == want);
    u3_assert(u3h(u3t(u3t(fields))) == (late ? late : 42));
    u3_assert(_binding_logs == (early ? 3 : 1) * (i + 1));
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
    // The middle call constructs this pair after the first binding.
    if ( !early && !late && (i == 3 || i == 7) ) u3_assert(mid == previous);
#endif
    if ( previous != u3_none ) u3z(previous);
    previous = u3k(mid);
    u3z(product);
  }
  u3z(previous);
  u3z(caller);
  u3z(tree);
  return 0;
}

static void
_binding_check(void)
{
  u3_noun kick = u3nt(9, 46, _slot(1));
  u3_noun binding = u3nc(u3k(kick), u3nc(u3k(kick), kick));
  u3C.slog_f = _binding_log;
  for ( c3_w i = 0; i < 5; ++i ) {
    u3_noun early = (i == 1 || i == 2) ? 70 + i : 0;
    u3_noun late = (i > 2) ? 70 + i : 0;
    u3_noun leaf = early ? u3nt(12, _lit(4), _lit(5)) : _slot(3);
    u3_noun last = late ? u3nt(12, _lit(4), _lit(5)) : _lit(42);
    // The final hint must run even when the middle pair is reused.
    if ( !early && !late ) last = u3nt(11, u3nc(c3__slog, _lit(88)), last);
    u3_noun arms = u3nq(u3k(binding), u3nc(_slot(3), _slot(3)), leaf, last);
    u3_noun handler = u3nt(11, u3nc(c3__slog, _lit(88)), _lit(u3nt(0, 0, early + late)));
    u3_noun result = u3m_soft_run(u3nt(handler, 0, 0), _binding_repeat, arms, u3nc(early, late));
    u3_assert(c3y == u3du(result) && !u3h(result) && !u3t(result));
    u3z(result);
  }
  u3C.slog_f = 0;
  u3z(binding);
}

static u3_noun
_sample_mug(u3_noun sample, u3_noun unused)
{
  return u3r_mug(sample);
}

// Changing the sample preserves an axis-7 parent. A registration below
// the sample must still be resolved on the constructed core.
static void
_call_args(void)
{
  u3_noun bat = _slot(6), context = u3nt(31, 42, 51);
  u3_noun gate = u3nt(u3k(bat), 0, u3k(context));
  u3j_fink* fine = u3a_malloc(sizeof(*fine) + sizeof(u3j_fist));
  fine->len_w = 1;
  fine->sat = context;
  fine->fis_u[0] = (u3j_fist){bat, 7};

  u3j_worker worker = { u3wb_weld, u3qb_weld, u3j_args_pair };
  u3j_harm arm = { .fun_f = u3wb_weld, .ice = c3y, .liv = c3y, .worker = &worker };
  u3j_site site = { .axe = 2, .loc = 0, .jet_o = c3y, .ham_u = &arm,
                    .fin_p = u3of(u3j_fink, fine) };
  u3_noun xs = u3nc(42, 0), sample = u3nc(u3k(xs), 0);
  u3_noun actual = u3j_site_args(&site, gate, xs, 0);
  u3_assert(xs == actual);
  u3z(actual);
  actual = u3j_site_args(&site, gate, sample, u3_none);
  u3_assert(xs == actual);
  u3z(actual);
  u3_assert(u3_none == u3j_site_args(&site, gate, 17, u3_none));

  fine->fis_u[0].pax = 6;
  u3_assert(u3_none == u3j_site_args(&site, gate, xs, 0));
  fine->fis_u[0].pax = 7;
  arm.ice = c3n;
  u3_assert(u3_none == u3j_site_args(&site, gate, xs, 0));
  arm.ice = c3y;
  arm.liv = c3n;
  u3_assert(u3_none == u3j_site_args(&site, gate, xs, 0));
  arm.liv = c3y;
  arm.fun_f = u3we_pose;
  u3_assert(u3_none == u3j_site_args(&site, gate, xs, 0));
  arm.fun_f = u3wb_weld;
  u3_assert(u3_none == u3j_site_args(&site, 0, xs, 0));
  u3_noun other = u3nt(u3k(bat), 0, 99);
  u3_assert(u3_none == u3j_site_args(&site, other, xs, 0));

  worker = (u3j_worker){ u3we_just_fun, u3qe_just_fun, u3j_args_context };
  arm.fun_f = u3we_just_fun;
  u3_noun nail = u3nc(u3nc(1, 8), u3nc(42, 0));
  u3_noun full = u3nt(u3k(bat), u3k(nail), u3k(context));
  u3_noun expected = u3we_just_fun(full);
  actual = u3j_site_args(&site, gate, nail, u3_none);
  u3_assert(c3y == u3r_sing(expected, actual));
  u3_noun heads[] = { 0, bat, 42 };
  u3n_prog prefix = { .lit_u = { 2, heads } };
  u3j_prefix_call call = { &prefix, &site, nail };
  u3_noun direct = u3j_site_sample(context, &call, NULL, u3_none);
  u3_assert(c3y == u3r_sing(expected, direct));
  u3z(direct);
  u3_assert(u3_none == u3j_site_args(&site, gate, xs, 0));
  u3z(expected); u3z(actual); u3z(full); u3z(nail);

  worker = (u3j_worker){ u3wa_add, u3qa_add, u3j_args_atoms };
  arm.fun_f = u3wa_add;
  u3_assert(42 == u3j_site_args(&site, gate, 20, 22));
  u3_assert(u3_none == u3j_site_args(&site, gate, xs, 22));
  worker = (u3j_worker){ u3wc_mug, _sample_mug, u3j_args_sample };
  arm.fun_f = u3wc_mug;
  u3j_fink* registration = u3a_malloc(sizeof(*registration) + 2 * sizeof(u3j_fist));
  registration->len_w = 2;
  registration->fis_u[0] = (u3j_fist){bat, 7};
  registration->fis_u[1] = (u3j_fist){u3h(context), 3};
  registration->sat = u3t(context);
  u3j_rite rite = { .clu = 42, .fin_p = u3of(u3j_fink, registration) };
  call.sample = xs;
  prefix.reg_u.rit_u = &rite;
  u3_noun mug = u3r_mug(xs);
  u3_assert(mug == u3j_site_sample(context, &call, NULL, u3_none));
  prefix.reg_u.len_w = 1;
  prefix.lit_u.len_w = 3;
  u3_assert(mug == u3j_site_sample(context, &call, NULL, u3_none));
  // The same registration permits a literal interpreted arm to return a gate.
  u3_assert(!u3j_site_soft_prefix(context, &call));
  site.jet_o = c3n;
  u3_assert(u3j_site_soft_prefix(context, &call));
  registration->fis_u[0].pax = 6;
  u3_assert(!u3j_site_soft_prefix(context, &call));
  registration->fis_u[0].pax = 7;
  heads[2] = 43;
  u3_assert(!u3j_site_soft_prefix(context, &call));
  site.jet_o = c3y;
  u3_assert(u3_none == u3j_site_sample(context, &call, NULL, u3_none));
  heads[2] = 42;
  registration->fis_u[1].pax = 2;
  u3_assert(u3_none == u3j_site_sample(context, &call, NULL, u3_none));
  registration->fis_u[1].pax = 3;
  fine->fis_u[0].pax = 6;
  u3_assert(u3_none == u3j_site_sample(context, &call, NULL, u3_none));
  fine->fis_u[0].pax = 7;

  // The caller owns the sample while its two fields go to the worker.
  worker = (u3j_worker){ u3wb_weld, u3qb_weld, u3j_args_pair };
  arm.fun_f = u3wb_weld;
  call.sample = sample;
  actual = u3j_site_sample(context, &call, NULL, u3_none);
  u3_assert(actual == xs);
  u3z(actual);
  call.sample = 42;
  u3_assert(u3_none == u3j_site_sample(context, &call, NULL, u3_none));

  worker = (u3j_worker){ u3wc_peg, u3qc_peg, u3j_args_atoms };
  arm.fun_f = u3wc_peg;
  call.sample = u3nc(6, 3);
  u3_assert(13 == u3j_site_sample(context, &call, NULL, u3_none));
  u3j_prefix_call split = { &prefix, &site, 6 };
  u3_assert(13 == u3j_site_sample(context, &split, NULL, 3));
  split.sample = xs;
  u3_assert(u3_none == u3j_site_sample(context, &split, NULL, 1));
  u3z(call.sample);
  call.sample = u3nc(u3k(xs), 1);
  // The boxed +peg wrapper accepts a cell prefix for the identity axis.
  u3_assert(u3_none == u3j_site_sample(context, &call, NULL, u3_none));
  u3z(call.sample);

  // The inner gate registers under the door. Its worker reads the new
  // door sample, independently of either prefix's default sample.
  u3j_fink* inner = u3a_malloc(sizeof(*inner) + 2 * sizeof(u3j_fist));
  inner->len_w = 2;
  inner->sat = context;
  inner->fis_u[0] = (u3j_fist){19, 7};
  inner->fis_u[1] = (u3j_fist){bat, 7};
  u3j_site member = site;
  member.fin_p = u3of(u3j_fink, inner);
  u3j_rite mine = { .clu = 29, .fin_p = member.fin_p };
  u3_noun fields[] = { 0, 19, 29 };
  u3n_prog builder = { .lit_u = { 3, fields }, .reg_u = { 1, &mine } };
  u3j_prefix_call has = { &builder, &member, 42 };
  worker = (u3j_worker){ u3wdi_has, u3qdi_has, u3j_args_context };
  arm.fun_f = u3wdi_has;
  call.sample = u3nt(42, 0, 0);
  u3_assert(c3y == u3j_site_sample(context, &has, &call, u3_none));
  has.sample = 43;
  u3_assert(c3n == u3j_site_sample(context, &has, &call, u3_none));
  inner->fis_u[1].pax = 6;
  u3_assert(u3_none == u3j_site_sample(context, &has, &call, u3_none));
  inner->fis_u[1].pax = 7;
  inner->sat = 0;
  u3_assert(u3_none == u3j_site_sample(context, &has, &call, u3_none));
  inner->sat = context;
  fields[2] = 0;
  u3_assert(u3_none == u3j_site_sample(context, &has, &call, u3_none));
  fields[2] = 29;
  fine->fis_u[0].pax = 6;
  u3_assert(u3_none == u3j_site_sample(context, &has, &call, u3_none));
  fine->fis_u[0].pax = 7;
  heads[2] = 0;
  u3_assert(u3_none == u3j_site_sample(context, &has, &call, u3_none));
  heads[2] = 42;
  arm.liv = c3n;
  u3_assert(u3_none == u3j_site_sample(context, &has, &call, u3_none));
  arm.liv = c3y;
  u3z(call.sample);
  u3a_free(inner);
  u3a_free(registration);
  u3z(other); u3z(xs); u3z(sample); u3z(gate); u3z(context); u3z(bat);
  u3a_free(fine);
}

int
main(void)
{
  u3m_boot_lite(1 << 27);
  _choice_cases();
  _match_literals();
#if !defined(U3_CPU_DEBUG) && !defined(U3_MEMORY_DEBUG) && !defined(VERBOSE_BYTECODE)
  _sequence_cases();
#endif
  _call_args();
  _parent_registration();
  _late_registration();
  _arm_result_cases();
  _binding_check();
  _list_masks();
  _test_list_weld();
  u3m_hate(0);
  _list_masks();
  _test_list_weld();
  u3z(u3m_love(0));
  _list_guards();
  _turn_edited_core();
  _list_expressions();
  _turn_layouts();
  _fold_check();
  u3m_hate(0);
  _fold_check();
  u3z(u3m_love(0));
  _effects();
  _trace_frames();
  _prepared_cases();
  _constructor_cases();
  _prepared_native();
  _known_sort();
  _radix_check();
  _literal_samples();
#if !defined(U3_MEMORY_DEBUG) && !defined(U3_CPU_DEBUG) && !defined(VERBOSE_BYTECODE)
  _repeat_cases();
  _block_map();
  _byte_range();
  _byte_singletons();
#endif
  _window_search();
  _sort_field_check();
  _skim_prefix_check();
#if defined(U3_CPU_DEBUG)
  _prepared_profile();
#endif
  _prepared_ownership();
  u3m_hate(0);
  _prepared_ownership();
  u3z(u3m_love(0));
  _indexed();
  _indexed_paths();
  _mixed();
  _mixed_effects();
  _memo_decision();
  _memo_scry();
  _full_literal_pool();
  _project_pair();
  _borrow_cases();
  _owner_cases();
  _borrow_ownership();
  _reuse_cases();
  u3m_hate(0);
  _borrow_ownership();
  _reuse_cases();
  u3z(u3m_love(0));
  for ( c3_w keep = 0; keep < 2; ++keep ) {
    for ( c3_w guard = 0; guard < 2; ++guard ) {
      u3_noun f = _chain(40, guard, 4);
      if ( keep ) f = u3nc(_memo(f), _slot(1));
      for ( c3_w i = 0; i < 42; ++i ) {
        _check(u3nc(u3nc(_tag(i), i), 123), u3k(f));
      }
      _check(55, u3k(f));
      _check(u3nc(55, 2), f);
    }
  }
  // Three-byte literals make the byte displacement exceed 65535 while
  // the instruction count stays inside the threading pass.
  u3_noun wide = _lit(1024);
  for ( c3_w d = 0; d < 14; ++d ) wide = u3nc(u3k(wide), wide);
  for ( c3_w i = 0; i < 2; ++i ) {
    u3_noun test = u3nq(6, u3nc(3, _slot(1)), _slot(2), _lit(1));
    _check(u3nc(i, 3), u3nq(6, test, u3k(wide), _slot(3)));
  }
  u3z(wide);
  u3_noun numbered = _numbered(16, 1);
  for ( c3_w i = 0; i <= 256; ++i ) {
    _check(u3k(numbered), u3nc(_slot(i), _lit(0)));
  }
  for ( c3_w i = 0; i < 1000; ++i ) {
    c3_w axis = _rand() & 65535;
    _check(u3k(numbered), u3nc(_slot(axis), _slot(axis)));
  }
  u3z(numbered);
  u3_noun deep = _full(70);
  c3_h words[] = {0x87654321, 0x12345678, 1};
  u3_noun long_axis = u3i_halfs(3, words);
  u3_assert(u3r_met(0, long_axis) == 65);
  _check(deep, _slot(long_axis));
  for ( c3_w i = 0; i < 5000; ++i ) {
    u3_noun fol = _formula(1 + _rand() % 5);
    _check(_tree(4), fol);
  }
  _bind_cases();
  _prefix_cases();
  _program_key_collisions();
  _factory_cases();
  _inherited_registration();
  _projection_cases();
  _bind_equal_cases();
  _edit_pair_cases();
  _sample_pair_cases();
  _check_short_axes();
  u3C.wag_h |= u3o_debug_ram;
  u3m_grab();
  fprintf(stderr, "nock-compiler-test: %u cases, %u products, %u exits\n",
          cases, cases - exits, exits);
  return 0;
}
