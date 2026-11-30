/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

#include "list_walk.h"

static u3_noun*
_skim_step(u3j_site* site, u3_noun* list, u3_noun* end)
{
  u3_noun cur = *list, item = u3k(u3h(cur));
  if ( c3y == u3x_loob(u3j_gate_slam(site, u3k(item))) ) {
    u3_noun *head, *tail;
    *end = u3i_defcons(&head, &tail);
    *head = item;
    end = tail;
  }
  else u3z(item);
  *list = u3k(u3t(cur));
  u3z(cur);
  return end;
}

u3_noun
u3qb_skim(u3_noun a, u3_noun b)
{
  if ( !a ) return u3_nul;
  u3j_site site;
  u3j_gate_prep(&site, u3k(b));
  u3_noun pro;
  if ( c3y == u3j_gate_read_only(&site) ) pro = _walk_list(a, &site, _walk_skim);
  else {
    u3k(a);
    u3_noun* end = _skim_step(&site, &a, &pro);
    u3_weak rest = (c3y == u3du(a) && c3y == u3du(u3t(a))) ? u3n_skim_prefix(&site, a) : u3_none;
    if ( rest == u3_none ) {
      while ( a ) end = _skim_step(&site, &a, end);
      rest = u3_nul;
    }
    *end = rest;
    u3z(a);
  }
  u3j_gate_lose(&site);
  return pro;
}

u3_noun
u3wb_skim(u3_noun cor)
{
  u3_noun a, b;
  u3x_mean(cor, {u3x_sam_2, &a}, {u3x_sam_3, &b});
  return u3qb_skim(a, b);
}
