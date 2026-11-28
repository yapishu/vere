static inline c3_h
_n_bucket(c3_h key, c3_h mask)
{
  key ^= key >> 16;
  key *= 0x85ebca6bU;
  return (key ^ (key >> 13)) & mask;
}

// Jump destinations are measured in instructions from the end of CASE.
static u3_atom
_n_case_table(c3_w len_w, const c3_w* end_w, c3_w pos_w, u3_noun spec)
{
  u3_noun targets = u3t(spec), rows = u3t(targets);
  c3_h count = u3qb_lent(rows), cap = 8;
  while ( cap < 2 * count ) cap *= 2;
  c3_h words[4 + 2 * 256] = {u3h(spec), cap - 1, len_w - end_w[pos_w - u3h(targets)]};
  for ( ; rows; rows = u3t(rows) ) {
    u3_noun row = u3h(rows);
    c3_h key = u3h(row), slot = _n_bucket(key, cap - 1);
    while ( words[4 + 2*slot] && words[3 + 2*slot] != key ) {
      slot = (slot + 1) & (cap - 1);
    }
    if ( !words[4 + 2*slot] ) {
      words[3 + 2*slot] = key;
      words[4 + 2*slot] = len_w - end_w[pos_w - u3t(row)];
    }
  }
  words[3 + 2*cap] = 1;
  return u3i_halfs(4 + 2*cap, words);
}

static inline c3_w
_n_case_target(const c3_h* words, u3_noun key)
{
  if ( key <= 0x7fffffff ) {
    c3_h mask = words[1], slot = _n_bucket(key, mask);
    while ( words[4 + 2*slot] ) {
      if ( words[3 + 2*slot] == key ) {
        return words[4 + 2*slot];
      }
      slot = (slot + 1) & mask;
    }
  }
  return words[2];
}
