// A run of arms compares one slot with successive literal tags. An optional
// shape check guards that comparison in every arm.
typedef struct {
  u3_noun guard, slot, tag, arm, rest;
} _n_case;

static c3_t
_n_read_case(u3_noun fol, _n_case* row)
{
  u3_noun test, left, right, axis;
  if ( c3n == u3r_pqr(fol, 6, &test, &row->arm, &row->rest) ) return 0;
  row->guard = u3_none;
  if ( c3y == u3r_pqr(test, 6, &row->guard, &left, &right) ) {
    u3_noun shape, val;
    if ( c3n == u3r_p(row->guard, 3, &shape)
      || c3n == u3r_p(shape, 0, &axis) || c3n == u3ud(axis)
      || c3n == u3r_p(right, 1, &val) || val != 1 ) return 0;
    test = left;
  }
  if ( c3n == u3r_pq(test, 5, &left, &right) ) return 0;
  if ( c3y == u3r_p(left, 1, &row->tag) ) row->slot = right;
  else if ( c3y == u3r_p(right, 1, &row->tag) ) row->slot = left;
  else return 0;
  return c3y == u3r_p(row->slot, 0, &axis) && c3y == u3ud(axis) && axis;
}

// A switch on a single subject path. See Maranget, section 4.
// https://moscova.inria.fr/~maranget/papers/ml05e-maranget.pdf
static c3_t
_n_comp_cases(_n_ops* ops, u3_noun fol, c3_o los_o, c3_o tel_o)
{
  _n_case first, row;
  if ( !_n_read_case(fol, &first) ) return 0;
  row = first;
  u3_noun end = fol;
  c3_w len = 0;
  c3_t direct = 1, more = 0;
  do {
    if ( !_n_formulaic(row.arm) ) { more = 0; break; }
    ++len;
    if ( row.tag > 0x7fffffff ) direct = 0;
    end = row.rest;
    more = _n_read_case(end, &row);
  } while ( more && c3y == u3r_sing(first.slot, row.slot)
         && (first.guard == row.guard ||
             (first.guard != u3_none && row.guard != u3_none &&
              c3y == u3r_sing(first.guard, row.guard))) );
  if ( len < 3 || !_n_formulaic(end) ) {
    return 0;
  }

  c3_t indexed = direct && len >= 4 && len <= 128;
  u3_atom axis = u3t(first.slot);
  c3_h selector = indexed && axis <= 65535 ? axis : 0;
  if ( selector && first.guard != u3_none ) {
    u3_atom guard = u3t(u3t(first.guard));
    if ( guard && guard == (axis >> 1) ) {
      // Test the parent once, then take its head (2) or tail (3).
      selector = guard | ((2 + (axis & 1)) << 16);
      first.guard = u3_none;
    }
  }
  size_t guard = 0;
  if ( first.guard != u3_none ) {
    _n_comp(ops, first.guard, c3n, c3n);
    guard = _n_emit(ops, SBIN);
  }
  if ( !selector ) _n_comp(ops, first.slot, c3n, c3n);
  size_t table = indexed ? _n_emit(ops, CASE) : 0;
  size_t exits = 0;
  u3_noun tags = u3_nul, *tail = &tags;
  for ( c3_w i = 0; i < len; i++ ) {
    _n_read_case(fol, &row);
    fol = row.rest;
    size_t miss = 0;
    if ( indexed ) {
      u3_noun *head, *next;
      *tail = u3i_defcons(&head, &next);
      *head = u3nc(row.tag, ops->len - table - 1);
      tail = next;
    }
    else {
      u3_noun test = u3nt(5, u3nc(0, 1), u3nc(1, u3k(row.tag)));
      _n_comp(ops, test, c3n, c3n);
      u3z(test);
      miss = _n_emit(ops, SBIN);
      _n_emit(ops, TOSS);
    }
    _n_comp(ops, row.arm, los_o, tel_o);
    // Each pending exit stores the preceding exit position plus one.
    exits = _n_emit(ops, exits) + 1;
    if ( !indexed ) _n_resolve(ops, miss);
  }
  if ( indexed ) {
    *tail = u3_nul;
    ops->data[table] = u3nq(CASE, selector, ops->len - table - 1, tags);
  }
  else _n_emit(ops, TOSS);
  if ( first.guard != u3_none ) _n_resolve(ops, guard);
  _n_comp(ops, end, los_o, tel_o);
  while ( exits ) {
    size_t at = exits - 1;
    exits = ops->data[at];
    ops->data[at] = u3nc(SBIP, ops->len - at - 1);
  }
  return 1;
}
