// Fuse bounded repetition of a deterministic single-character parser.
// See https://doi.org/10.1145/3314221.3314625 for specialization of parser combinators.
static c3_t
_span_equal(u3_noun fol, c3_w literal, c3_w field)
{
  u3_noun left, right, atom;
  return c3y == u3r_pq(fol, 5, &left, &right) && c3y == u3r_p(left, 1, &atom) &&
         atom == literal && _n_fold_slot(right, field);
}

static c3_t
_span_slam(u3_noun fol, u3_noun* get, u3_noun* sample)
{
  u3_noun call, arm;
  return c3y == u3r_pq(fol, 8, get, &call) && _n_fold_call(call, &arm, sample, 2) && arm == 2;
}

// A successful parse produces [hair [~ value nail]].
static c3_t
_span_edge(u3_noun fol, c3_w hair, u3_noun* value, u3_noun* nail)
{
  u3_noun pos, unit, zero;
  return c3y == u3r_qual(fol, &pos, &unit, value, nail) && _n_fold_slot(pos, hair) &&
         c3y == u3r_p(unit, 1, &zero) && zero == 0;
}

static c3_t
_span_empty(u3_noun fol, c3_w hair, c3_w nail)
{
  u3_noun value, rest, zero;
  return _span_edge(fol, hair, &value, &rest) && _n_fold_slot(rest, nail) &&
         c3y == u3r_p(value, 1, &zero) && zero == 0;
}

// Each bound stays at zero or decreases by one. The constructor reads an
// unchanged library. Its binding prepends a cell to the subject.
static c3_t
_span_bound(u3_noun fol, c3_w field, const u3j_site* make, c3_w* library)
{
  u3_noun test, base, step, zero, get, arg, arm, from;
  u3_noun slot;
  if ( c3n == u3r_pqr(fol, 6, &test, &base, &step) || !_span_equal(test, 0, field) ||
       c3n == u3r_p(base, 1, &zero) || zero || !_span_slam(step, &get, &arg) ||
       !_n_fold_slot(arg, u3x_peg(3, field)) || c3n == u3r_pq(get, 9, &arm, &from) ||
       arm != make->axe || arm < 2 || arm > UINT16_MAX || u3qc_cap(arm) != 2 ||
       c3n == u3r_p(from, 0, &slot) || !slot || slot > UINT16_MAX ) return 0;
  *library = _n_scan_relative(slot, 3);
  return _n_scan_relative(*library, 31) != 0;
}

c3_s
u3n_span_library(u3_noun fol, const u3j_site* s)
{
  u3_noun test, base, step, parse, get, arg, after, miss, rec, next, unwind;
  u3_noun call, axis, edit, patch, pair, lo, hi, subject, cons, rest, head, tail;
  if ( s[0].axe != 2 || s[1].axe != 2 || s[3].axe != 2 || s[5].axe != 2 ||
       c3n == u3r_pqr(fol, 6, &test, &base, &step) || !_span_equal(test, 0, 121) ||
       !_span_empty(base, 12, 6) || c3n == u3r_pq(step, 8, &parse, &after) ||
       !_span_slam(parse, &get, &arg) || !_n_fold_slot(get, 61) || !_n_fold_slot(arg, 14) ||
       c3n == u3r_pqr(after, 6, &test, &miss, &rec) || !_span_equal(test, 0, 5) ||
       c3n == u3r_pqr(miss, 6, &test, &base, &step) || !_span_equal(test, 0, 248) ||
       !_span_empty(base, 4, 14) || !_n_fold_slot(step, 2) ) return 0;

  // The recursive call edits just the bounds and the rest of the input.
  c3_w lower, upper;
  if ( c3n == u3r_pq(rec, 8, &next, &unwind) || c3n == u3r_pq(next, 9, &axis, &call) || axis != 2 ||
       c3n == u3r_pq(call, 10, &patch, &edit) || c3n == u3r_p(patch, 60, &pair) ||
       c3n == u3r_cell(pair, &lo, &hi) || !_span_bound(lo, 248, s + 4, &lower) ||
       !_span_bound(hi, 249, s + 2, &upper) || lower != upper ||
       c3n == u3r_pq(edit, 10, &patch, &subject) || !_n_fold_slot(subject, 3) ||
       c3n == u3r_p(patch, 6, &arg) || !_n_fold_slot(arg, 23) ||
       c3n == u3r_pqr(unwind, 6, &test, &miss, &step) || !_span_equal(test, 0, 5) ||
       !_n_fold_slot(miss, 2) || !_span_edge(step, 4, &cons, &rest) || !_n_fold_slot(rest, 23) ||
       c3n == u3r_cell(cons, &head, &tail) || !_n_fold_slot(head, 54) || !_n_fold_slot(tail, 22) ) return 0;
  return lower;
}

static c3_t
_span_hair(u3_noun fol)
{
  u3_noun test, yes, no, line, col, arg, one;
  return c3y == u3r_pqr(fol, 6, &test, &yes, &no) && _span_equal(test, 10, 12) &&
         c3y == u3r_cell(yes, &line, &col) && c3y == u3r_p(line, 4, &arg) &&
         _n_fold_slot(arg, 26) && c3y == u3r_p(col, 1, &one) && one == 1 &&
         c3y == u3r_cell(no, &line, &col) && _n_fold_slot(line, 26) &&
         c3y == u3r_p(col, 4, &arg) && _n_fold_slot(arg, 27);
}

static c3_t
_span_char(u3_noun gate, const u3j_site* call)
{
  if ( !call->pog_p || c3n == u3du(gate) || c3n == u3du(u3t(gate)) ||
       call->bat != u3h(gate) ) return 0;
  const u3n_prog* prog = u3to(u3n_prog, call->pog_p);
  if ( prog->cal_u.len_w != 4 ) return 0;
  const u3j_site* s = prog->cal_u.sit_u;
  u3_noun test, fail, step, get, arg, arm, from, bind, result, ch, hair, rest;
  if ( c3n == u3r_pqr(u3h(gate), 6, &test, &fail, &step) || !_span_equal(test, 0, 13) ||
       !_span_slam(fail, &get, &arg) || !_n_fold_slot(arg, 14) ||
       c3n == u3r_pq(get, 9, &arm, &from) || arm != s[3].axe || !_n_fold_slot(from, 7) ||
       c3n == u3r_pq(step, 8, &bind, &result) || !_span_slam(bind, &get, &arg) ||
       c3n == u3r_pq(get, 9, &arm, &from) || arm != s[1].axe || !_n_fold_slot(from, 7) ||
       c3n == u3r_cell(arg, &ch, &hair) || !_n_fold_slot(ch, 58) || !_n_fold_slot(hair, 28) ||
       !_span_edge(result, 2, &ch, &rest) || !_n_fold_slot(ch, 58) ||
       c3n == u3r_cell(rest, &hair, &ch) || !_n_fold_slot(hair, 2) || !_n_fold_slot(ch, 59) ||
       s[0].axe != 2 || s[2].axe != 2 ||
       (!_n_fold_soft(call, gate, 1) && c3n == u3j_site_disjoint(call)) ) return 0;

  u3_noun lib = u3t(u3t(gate));
  if ( c3n == u3du(lib) ) return 0;
  u3_weak motion = _n_fold_factory(s + 1, u3k(lib));
  u3z(lib);
  if ( motion == u3_none ) return 0;
  c3_t ok = _span_hair(u3h(motion)) && _n_fold_soft(s, motion, 1);
  u3z(motion);
  return ok;
}

// The parse succeeds at its upper bound. Short inputs execute the original
// end-of-input arm, including its failure position and any effects.
u3_weak
u3n_span_try(u3_noun cor, const u3n_prog* prog, c3_t recursive)
{
  // A short tape is interpreted one character at a time. Suppress further
  // probes for those characters. An interleaved call can only miss a probe.
  static _Thread_local struct { u3p(u3n_prog) program; c3_w left; } short_tape;
  if ( recursive && short_tape.left && short_tape.program == u3of(u3n_prog, prog) ) {
    --short_tape.left;
    return u3_none;
  }
  const u3j_site* s = prog->cal_u.sit_u;
  if ( !u3R->par_p || (u3C.wag_h & (u3o_debug_ram | u3o_debug_cpu | u3o_trace | u3o_verbose)) ||
       c3n == u3du(cor) || s->bat != u3h(cor) || s->loc != u3_none ||
       !s->pog_p || u3to(u3n_prog, s->pog_p) != prog ) return u3_none;

  u3_noun lo, hi, bounds = u3r_at(60, cor);
  if ( bounds == u3_none || c3n == u3r_cell(bounds, &lo, &hi) ||
       hi < 12 || hi > 65536 || c3n == u3a_is_cat(lo) || hi > u3a_open(u3R) / 16 ) return u3_none;
  // A guard miss can recur at every character. Probe at eight evenly
  // spaced counts per power of two, bounding the total lookahead.
  c3_w bit = u3x_dep(hi);
  if ( recursive && bit > 3 && (hi & (((c3_w)1 << (bit - 3)) - 1)) ) return u3_none;
  u3_weak lib = u3r_at(prog->byc_u.entry_s, cor);
  if ( c3n == u3j_site_unregistered(s) || lib == u3_none || c3n == u3du(lib) ||
       u3n_literal_driver(lib, s + 2, s + 1, u3wa_dec) == u3_none ||
       (lo && u3n_literal_driver(lib, s + 4, s + 3, u3wa_dec) == u3_none) ) return u3_none;
  u3_noun rule = u3r_at(61, cor);
  if ( rule == u3_none ) return u3_none;
  u3k(rule);
  c3_t accepts = _span_char(rule, s + 5);
  u3z(rule);
  if ( !accepts ) return u3_none;
  u3_noun nail = u3r_at(6, cor), hair, tape, line, col;
  if ( nail == u3_none || c3n == u3r_cell(nail, &hair, &tape) ||
       c3n == u3r_cell(hair, &line, &col) ||
       line > u3a_direct_max - hi || col > u3a_direct_max - hi ) return u3_none;

  u3_noun rest = tape;
  c3_w used = 0;
  for ( ; used < hi && c3y == u3du(rest); ++used ) {
    if ( u3h(rest) == 10 ) { ++line; col = 1; }
    else ++col;
    rest = u3t(rest);
  }

  if ( used < hi ) {
    short_tape.program = u3of(u3n_prog, prog);
    short_tape.left = used;
    return u3_none;
  }
  u3_noun value = 0;
  if ( !rest ) value = u3k(tape);
  else {
    u3_noun* tail = &value;
    for ( c3_w i = 0; i < used; ++i, tape = u3t(tape) ) {
      u3_noun* head;
      u3_noun* next;
      *tail = u3i_defcons(&head, &next);
      *head = u3k(u3h(tape));
      tail = next;
    }
    *tail = 0;
  }
  hair = u3nc(line, col);
  return u3nq(u3k(hair), 0, value, u3nc(hair, u3k(rest)));
}
