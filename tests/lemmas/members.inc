// Inspect one divergent +fork in isolated cold traces. Only the diagnostic
// copies are normalized. The compiler always sees the unmodified product.
#include "serial.h"
static u3_noun clean_copy(u3_noun x, u3p(u3h_root) table) {
  if (c3n == u3du(x))
    return u3k(x);
  u3_weak old = u3h_get(table, x);
  if (old != u3_none)
    return old;
  u3_noun l = u3h(x), r = u3t(x), val;
  if (l == c3__dbug && c3y == u3du(r))
    val = u3nt(l, 0, clean_copy(u3t(r), table));
  else if (l == c3__spot && c3y == u3du(r) && u3h(r) == 1)
    val = u3nt(l, 1, 0);
  else
    val = u3nc(clean_copy(l, table), clean_copy(r, table));
  u3h_put(table, x, u3k(val));
  return val;
}

static void dump_members(u3_noun tree, unsigned *index, u3p(u3h_root) table) {
  if (!tree)
    return;
  u3_noun member = u3h(tree);
  u3_noun stripped = clean_copy(member, table);
  c3_d len;
  c3_y *bytes;
  char name[64];
  snprintf(name, sizeof name, "member-%u.jam", (*index)++);
  u3s_jam_xeno(stripped, &len, &bytes);
  FILE *out = fopen(name, "wx");
  u3_assert(out && fwrite(bytes, 1, len, out) == len && !fclose(out));
  fprintf(stderr, "%s raw=%08x normalized=%08x\n", name, u3r_mug(member),
          u3r_mug(stripped));
  free(bytes);
  u3z(stripped);
  dump_members(u3h(u3t(tree)), index, table);
  dump_members(u3t(u3t(tree)), index, table);
}
