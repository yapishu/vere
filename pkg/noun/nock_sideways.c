/// Optional sideways evaluation of a tagged binary set fold, included by nock.c.
#include "jets/w.h"

static c3_t
_batch_slot(u3_noun fol, c3_w axis)
{
  u3_noun slot;
  return c3y == u3r_p(fol, 0, &slot) && slot == axis;
}

// A speculative subject may lack a parent. Check each step before following
// it. A changing sample also requires a first parent independent of axis 6.
static c3_t
_batch_fine(u3p(u3j_fink) pos, u3_noun core, unsigned varying)
{
  if ( !pos ) return 0;
  const u3j_fink* fine = u3to(u3j_fink, pos);
  if ( fine->len_w < varying ) return 0;
  for ( unsigned i = 0; i < varying; i++ ) {
    if ( fine->fis_u[i].pax != 7 ) return 0;
  }
  for ( c3_w i = 0; i < fine->len_w; i++ ) {
    if ( c3n == u3du(core) || c3n == u3r_sing(u3h(core), fine->fis_u[i].bat) ) return 0;
    core = u3r_at(fine->fis_u[i].pax, core);
    if ( core == u3_none ) return 0;
  }
  return c3y == u3r_sing(core, fine->sat);
}

static c3_t
_batch_soft(const u3j_site* site, u3_noun core, unsigned varying)
{
  if ( !site->pog_p || c3n == u3du(core) || site->bat == u3_none ||
       c3n == u3r_sing(site->bat, u3h(core)) ) return 0;
  if ( site->loc == u3_none ) return c3y == u3j_site_unregistered(site);
  return site->jet_o == c3n && _batch_fine(site->fin_p, core, varying);
}

// Evaluate just a literal gate constructor and check that its optional
// registration is the no-op already established at that exact program site.
static u3_weak
_batch_factory(const u3j_site* site, u3_noun core, unsigned varying)
{
  if ( !_batch_soft(site, core, varying) ) return u3_none;
  u3_noun fol = u3r_at(site->axe, core), make, tail, hint, clue = u3_none;
  if ( fol == u3_none ) return u3_none;
  if ( c3y == u3r_pq(fol, 7, &make, &tail) ) {
    u3_noun body, literal;
    if ( c3n == u3r_pq(tail, 11, &hint, &body) || !_batch_slot(body, 1) ||
         c3n == u3r_p(hint, c3__fast, &literal) || c3n == u3r_p(literal, 1, &clue) ) return u3_none;
    fol = make;
  }
  u3_noun sample, pair, lit, slot, bat, val;
  if ( c3n == u3r_pq(fol, 8, &sample, &pair) ||
       c3n == u3r_cell(pair, &lit, &slot) || !_batch_slot(slot, 1) ||
       c3n == u3r_p(lit, 1, &bat) ) return u3_none;
  if ( c3n == u3r_p(sample, 1, &val) ) {
    if ( !_batch_slot(sample, 6) || (val = u3r_at(6, core)) == u3_none ) return u3_none;
  }
  u3_noun gate = u3nt(u3k(bat), u3k(val), u3k(core));
  if ( clue != u3_none ) {
    const u3n_prog* arm = u3to(u3n_prog, site->pog_p);
    if ( arm->reg_u.len_w != 1 || arm->reg_u.rit_u->clu == u3_none ||
         c3n == u3r_sing(arm->reg_u.rit_u->clu, clue) ||
         !_batch_fine(arm->reg_u.rit_u->fin_p, gate, varying ? 2 : 0) ) {
      u3z(gate);
      return u3_none;
    }
  }
  return gate;
}

//  Decode once for the entire frontier. The first test guards the
//  excluded arm. Its body is unreachable for every admitted tag.
//  The two child kicks replace just sample 6, leaving battery and
//  context unchanged. Factory 4 reads only the fixed context.
static int
_batch_decode(const u3n_prog* p)
{
  const c3_y prefix[] = {FABK,12,SANB,2,SBIN,24};
  const c3_y body[] = {
    FABK,12,SANB,1,SBIN,4, FABL,13,SBIP,37,
    FABK,12,SANB,0,TOSS, FABK,127,KICB,4,
    SNOC,HEAD,SWAP,TALL,COPY,SWAP,FABL,26,MUSM,KICB,3,MUSM,KICB,2,
    SNOL,HEAD,SWAP,TALL,COPY,SWAP,FABL,27,MUSM,KICB,1,MUSM,TICB,0,HALT
  };
  return p->byc_u.len_w == 30 + sizeof(body) && p->cal_u.len_w >= 5 &&
         p->lit_u.len_w >= 3 && p->lit_u.non[1] == c3__full &&
         p->lit_u.non[0] == c3_s4('h','a','l','f') &&
         p->lit_u.non[2] != p->lit_u.non[1] &&
         p->lit_u.non[2] != p->lit_u.non[0] &&
         !memcmp(p->byc_u.ops_y, prefix, sizeof(prefix)) &&
         !memcmp(p->byc_u.ops_y + 30, body, sizeof(body));
}

static int
_batch_prove(const u3n_prog* p, u3_noun cor)
{
  const u3j_site* s = p->cal_u.sit_u;
  if ( s[0].axe != 2 || s[1].axe != 2 || s[3].axe != 2 ||
       s[2].axe != 174 || s[4].axe != 6102 ||
       s[1].pog_p != u3of(u3n_prog,p) || s[3].pog_p != s[1].pog_p ||
       !_batch_soft(s + 1, cor, 1) || !_batch_soft(s + 3, cor, 1) ||
       s->loc == u3_none || s->jet_o != c3y || !s->ham_u ||
       s->ham_u->fun_f != u3wdi_uni || s->ham_u->liv != c3y ||
       s->ham_u->ice != c3y ) return 0;
  u3_weak seed = u3r_at(127, cor);
  if ( seed == u3_none ) return 0;
  u3_weak outer = _batch_factory(s + 4, seed, 0);
  if ( outer == u3_none ) return 0;
  u3_weak inner = _batch_factory(s + 2, outer, 1);
  int ok = inner != u3_none && _batch_fine(s->fin_p, inner, 2);
  if ( inner != u3_none ) u3z(inner);
  u3z(outer);
  return ok;
}

//  Each address is one pending invocation. Back edges identify both
//  the waiting parent and its operand. Index zero ends an edge list.
enum { batch_limit = 4096, batch_width = 1024 };
typedef struct {
  u3_noun node, tag, data, product;
  c3_s child[2], next[2], first, need;
} _batch_lane;

typedef struct {
  _batch_lane lane[batch_limit + 1];
  c3_s queue[batch_limit + 1];
  c3_s index[batch_limit * 2];
  c3_h stamp[batch_limit * 2];
  c3_h generation, used, ready, dup;
#ifdef U3_SIDEWAYS_STATS
  c3_h width;
#endif
} _batch_work;

//  One Vere worker, no reentry. The probe never runs arbitrary Nock.
//  Nothing in the workspace roots a noun across calls.
static _batch_work _batch;

static c3_h
_batch_intern(_batch_work* w, u3_noun node)
{
#ifndef U3_SIDEWAYS_REPEAT
  c3_h slot = ((c3_d)node * 11400714819323198485ULL) >> 51;
  while ( w->stamp[slot] == w->generation ) {
    c3_h i = w->index[slot];
    if ( w->lane[i].node == node ) {
      w->dup++;
      return i;
    }
    slot = (slot + 1) & (2 * batch_limit - 1);
  }
#endif
  if ( w->used == batch_limit ) return 0;
  c3_h i = ++w->used;
#ifndef U3_SIDEWAYS_REPEAT
  w->stamp[slot] = w->generation;
  w->index[slot] = i;
#endif
  w->lane[i] = (_batch_lane){.node=node};
  return i;
}

//  Every round runs the same tag projection, test and two child slot
//  instructions over its lanes. Reject the entire batch before computing
//  any union if the shape, width or size falls outside the plan.
static int
_batch_expand(_batch_work* w, u3_noun tree)
{
  if ( !++w->generation ) {
    memset(w->stamp, 0, sizeof(w->stamp));
    w->generation = 1;
  }
  w->used = w->ready = w->dup = 0;
#ifdef U3_SIDEWAYS_STATS
  w->width = 0;
#endif
  _batch_intern(w, tree);
  _batch_lane* v = w->lane;
  u3_noun witness = 0;
  int multiple = 0, simple = 1;
#ifdef U3_SIDEWAYS_SCALAR
  c3_h last = 0;
#endif
  for ( c3_h lo = 1, hi; lo <= w->used; lo = hi + 1 ) {
#ifdef U3_SIDEWAYS_SCALAR
    //  Control for projection order. Preserve the frontier limit, but
    //  complete both child projections of one item before the next.
    if ( lo > last ) {
      last = w->used;
      if ( last - lo >= batch_width ) return 0;
    }
    hi = lo;
#else
    hi = w->used;
    if ( hi - lo >= batch_width ) return 0;
#endif
#ifdef U3_SIDEWAYS_STATS
    w->width = c3_max(w->width, hi - lo + 1);
#endif
    for ( c3_h i = lo; i <= hi; i++ ) {
      if ( c3n == u3r_cell(v[i].node, &v[i].tag, &v[i].data) ) return 0;
    }
    for ( c3_h i = lo; i <= hi; i++ ) {
      if ( v[i].tag == c3__full ) {
        u3_noun val = v[i].data;
        if ( val ) {
          if ( witness && witness != val ) multiple = 1;
          witness = val;
          u3_noun l, r;
          if ( c3n == u3r_trel(val, 0, &l, &r) || l || r ) simple = 0;
        }
        v[i].product = val;
        w->queue[w->ready++] = i;
      }
      else {
        if ( v[i].tag != c3_s4('h','a','l','f') || c3n == u3du(v[i].data) ) return 0;
        v[i].need = 2;
      }
    }
    for ( c3_h side = 0; side < 2; side++ ) {
      for ( c3_h i = lo; i <= hi; i++ ) {
        if ( !v[i].need ) continue;
        u3_noun arg = side ? u3t(v[i].data) : u3h(v[i].data);
        c3_h j = _batch_intern(w, arg);
        if ( !j ) return 0;
        v[i].child[side] = j;
        v[i].next[side] = v[j].first;
        v[j].first = i * 2 + side;
      }
    }
  }
  //  Union is total over singleton sets and their unions. For one
  //  arbitrary nonzero value, only equality and empty identities occur.
  if ( w->used < 7 || w->ready > batch_width ||
       (multiple && (!simple || w->ready > 16)) ) return 0;

  //  Form the reduction order before retaining any products. A shared
  //  child can wake many parents, so bound these waves independently.
  c3_h end = w->ready;
  for ( c3_h start = 0; start < end; ) {
    c3_h next = end;
    for ( c3_h i = start; i < end; i++ ) {
      c3_h edge = v[w->queue[i]].first;
      while ( edge ) {
        c3_h parent = edge >> 1;
        if ( !--v[parent].need ) w->queue[next++] = parent;
        edge = v[parent].next[edge & 1];
      }
    }
    if ( next - end > batch_width ) return 0;
    start = end;
    end = next;
  }
  return end == w->used;
}

static u3_noun
_batch_reduce(_batch_work* w)
{
  _batch_lane* v = w->lane;
  for ( c3_h i = 0; i < w->ready; i++ ) u3k(v[w->queue[i]].product);
  for ( c3_h i = w->ready; i < w->used; i++ ) {
    _batch_lane* p = v + w->queue[i];
    u3_noun a = v[p->child[0]].product, b = v[p->child[1]].product;
    p->product = (!a || a == b) ? u3k(b) : !b ? u3k(a) : u3qdi_uni(a,b);
  }
  for ( c3_h i = 2; i <= w->used; i++ ) u3z(v[i].product);
  return v[1].product;
}

static u3_weak
_batch_try(u3_noun cor, const u3n_prog* p)
{
  if ( !u3R->par_p || (u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) ||
       !_batch_decode(p) ) return u3_none;
  u3_weak tree = u3r_at(6, cor);
  if ( tree == u3_none || c3n == u3du(tree) ||
       u3h(tree) != c3_s4('h','a','l','f') ) return u3_none;
  u3_noun left, right;
  if ( c3n == u3r_cell(u3t(tree), &left, &right) ||
       c3n == u3du(left) || c3n == u3du(right) ||
       (u3h(left) != u3h(tree) && u3h(right) != u3h(tree)) ) return u3_none;
  if ( !_batch_prove(p, cor) ) return u3_none;
  if ( !_batch_expand(&_batch, u3r_at(6, cor)) ) return u3_none;
#ifdef U3_SIDEWAYS_STATS
  static unsigned long long calls, lanes, duplicates, wide;
  calls++;
  lanes += _batch.used;
  duplicates += _batch.dup;
  wide += _batch.width >= 16;
  if ( calls < 32 || !(calls % 10000) ) {
    fprintf(stderr, "fold batches=%llu lanes=%llu duplicates=%llu wide=%llu last-width=%u\n",
            calls, lanes, duplicates, wide, _batch.width);
  }
#endif
  return _batch_reduce(&_batch);
}
