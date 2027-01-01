// Offline model of +earlier. Compare temporary lists, never change the set.
// Only sort a tap of a fork operand of the current +nest:dext call.
#include "jets/q.h"

static unsigned taps, moved;
static int order, canonical;

static int earlier(u3_noun a, u3_noun b) {
  if (c3y == u3r_sing(a, b))
    return 0;
  if (c3n == u3du(a) || c3n == u3du(b))
    return u3qc_dor(a, b) == c3y ? -1 : 1;
  if (u3h(a) == u3h(b) && c3y == u3du(u3t(a)) && c3y == u3du(u3t(b))) {
    if (u3h(a) == c3__dbug)
      return earlier(u3t(u3t(a)), u3t(u3t(b)));
    if (u3h(a) == c3__spot && u3h(u3t(a)) == 1 && u3h(u3t(b)) == 1)
      return 0;
  }
  int cmp = earlier(u3h(a), u3h(b));
  return cmp ? cmp : earlier(u3t(a), u3t(b));
}

static int compare_members(const void *left, const void *right) {
  u3_noun a = *(const u3_noun *)left, b = *(const u3_noun *)right;
  int cmp = earlier(a, b);
  if (cmp || c3y == u3r_sing(a, b))
    return cmp;
  return u3qc_dor(a, b) == c3y ? -1 : 1;
}

static int operand(u3_noun type, u3_noun tree) {
  return c3y == u3du(type) && u3h(type) == c3__fork &&
         c3y == u3r_sing(u3t(type), tree);
}

u3_noun lm_tap(u3_noun tree, u3_noun list) {
  if (!order || !depth || frames[depth - 1].kind != 2)
    return list;
  u3_noun args = u3t(frames[depth - 1].nest_key);
  if (!operand(u3h(args), tree) && !operand(u3h(u3t(args)), tree))
    return list;
  ++taps;
  size_t len = 0;
  for (u3_noun l = list; l; l = u3t(l))
    ++len;
  if (len < 2)
    return list;
  u3_noun *members = malloc(len * sizeof(*members));
  u3_assert(members);
  size_t i = 0;
  for (u3_noun l = list; l; l = u3t(l))
    members[i++] = u3k(u3h(l));
  qsort(members, len, sizeof(*members), compare_members);
  u3_noun result = 0;
  while (i)
    result = u3nc(members[--i], result);
  free(members);
  if (c3n == u3r_sing(result, list))
    ++moved;
  u3z(list);
  return result;
}

// Trace-only approximation. Fold a fork as a multiset of masked member mugs.
// Leave non-tree tails alone. Never use this digest for noun equality.
static int fold_tree(u3_noun tree, U *sum) {
  if (!tree)
    return 1;
  if (c3n == u3du(tree) || c3n == u3du(u3t(tree)))
    return 0;
  U x = erase(u3h(tree));
  x = (x ^ (x >> 16)) * 0xbf58476d1ce4e5b9ULL;
  *sum += (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
  return fold_tree(u3h(u3t(tree)), sum) && fold_tree(u3t(u3t(tree)), sum);
}
