/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"
#include "noun.h"

/* +fond resolves a wing from right to left. A natural match carries a vein
** (the path through the subject) and either a leg type or a set of arms.
** An unresolved step returns u3_none so Hoon evaluates the whole wing.
** https://github.com/urbit/urbit/blob/bd3973dc97c0f4ac8eae5fddfa15c39d522eb8d0/pkg/arvo/sys/hoon.hoon#L9376-L9535
*/

static u3_noun
_fond_miss(void)
{
  return u3nt(c3n, c3y, 0);
}

typedef struct _fond_seen {
  u3_noun hold;
  const struct _fond_seen* parent;
} _fond_seen;

/* An axis starts with 1. Each descent appends 0 for a head or 1 for a
** tail. Remember just the head depths until a match needs its axis.
*/
typedef struct _fond_head {
  c3_d depth;
  const struct _fond_head* parent;
} _fond_head;

static u3_atom
_fond_axis(c3_d len_d, const _fond_head* head)
{
  c3_w top_w = ~(c3_w)0 >> (u3a_word_bits - 1 - len_d % u3a_word_bits);
  c3_w* buf_w = &top_w;
  u3i_slab sab_u;

  if ( len_d >= u3a_word_bits ) {
    u3i_slab_bare(&sab_u, 0, len_d + 1);
    buf_w = sab_u.buf_w;
    memset(buf_w, 0xff, (sab_u.len_w - 1) * sizeof(c3_w));
    buf_w[sab_u.len_w - 1] = top_w;
  }
  for ( ; head; head = head->parent ) {
    c3_d bit_d = len_d - head->depth;
    buf_w[bit_d / u3a_word_bits] &= ~((c3_w)1 << (bit_d % u3a_word_bits));
  }
  return (len_d < u3a_word_bits) ? u3i_word(top_w) : u3i_slab_moot(&sab_u);
}

typedef struct {
  u3_noun van;
  const _fond_head* head;
  const _fond_seen* seen;
  c3_w fuel;
  c3_y kel_y;
} _fond_walk;

static u3_weak
_fond_name(u3_noun sut, u3_noun name, u3_noun way, u3_noun vein,
           c3_d len_d, c3_w dep_w, _fond_walk* walk);

/* +twin joins natural matches at the same vein. A punt lets Hoon
** produce its own trace for conflicting matches.
*/
static u3_weak
_fond_twin(u3_noun a, u3_noun b)
{
  if ( a == u3_nul ) return u3k(b);
  if ( b == u3_nul || c3y == u3r_sing(a, b) ) return u3k(a);
  if ( u3h(a) != c3y || u3h(b) != c3y ) return u3_none;

  u3_noun path = u3h(u3t(a));
  u3_noun x = u3t(u3t(a)), y = u3t(u3t(b));
  if ( c3n == u3r_sing(path, u3h(u3t(b))) || u3h(x) != u3h(y) ) {
    return u3_none;
  }
  if ( u3h(x) == c3y ) {
    u3_noun typ = u3kf_fork(u3nt(u3k(u3t(x)), u3k(u3t(y)), u3_nul));
    return u3nq(c3y, u3k(path), c3y, typ);
  }
  x = u3t(x);
  y = u3t(y);
  if ( c3n == u3r_sing(u3h(x), u3h(y)) ) return u3_none;
  return u3nq(c3y, u3k(path), c3n,
              u3nc(u3k(u3h(x)), u3qdi_uni(u3t(x), u3t(y))));
}

/* Fold +twin from the end of ~(tap in set), without allocating its list.
** On a punt the caller still owns the accumulated port.
*/
static c3_o
_fond_fork(u3_noun set, u3_noun name, u3_noun way, u3_noun vein,
           c3_d len_d, c3_w dep_w, _fond_walk* walk, u3_noun* port)
{
  if ( set == u3_nul ) return c3y;
  u3_noun typ, lef, rit;
  if ( !dep_w || !walk->fuel || c3n == u3r_trel(set, &typ, &lef, &rit) ||
       c3n == _fond_fork(lef, name, way, vein, len_d, dep_w-1, walk, port) ) {
    return c3n;
  }
  u3_weak hit = _fond_name(typ, name, way, vein, len_d, dep_w-1, walk);
  if ( hit == u3_none ) return c3n;
  u3_weak pro = _fond_twin(hit, *port);
  u3z(hit);
  if ( pro == u3_none ) return c3n;
  u3z(*port);
  *port = pro;
  return _fond_fork(rit, name, way, vein, len_d, dep_w-1, walk, port);
}

/* +repo uses a leg at Kelvin 135 and a list of legs at Kelvin 137.
** Reuse a completed expansion
** on this road. Unknown expansions and fan cycles go through Hoon.
*/
static u3_weak
_fond_hold(u3_noun sut, u3_noun name, u3_noun way, u3_noun vein,
           c3_d len_d, c3_w dep_w, _fond_walk* walk)
{
  u3_noun item = u3t(sut);
  u3_weak fan = u3r_at(u3qfu_van_fan, walk->van);
  if ( c3n == u3du(item) || fan == u3_none ||
       u3r_at(u3qfu_van_vet, walk->van) > 1 ) return u3_none;

  for ( const _fond_seen* at = walk->seen; at; at = at->parent ) {
    if ( c3y == u3r_sing(at->hold, sut) ) return u3_nul;
  }
  if ( c3y == u3qdi_has(fan, item) ) return u3_none;

  u3_weak typ = u3qfu_rest_find(walk->van, sut, walk->kel_y);
  if ( typ == u3_none ) return u3_none;

  _fond_seen here = {sut, walk->seen};
  walk->seen = &here;
  u3_weak pro = _fond_name(typ, name, way, vein, len_d, dep_w-1, walk);
  walk->seen = here.parent;
  u3z(typ);
  return pro;
}

static u3_weak
_fond_name(u3_noun sut, u3_noun name, u3_noun way, u3_noun vein,
           c3_d len_d, c3_w dep_w, _fond_walk* walk)
{
  u3_noun tag, p, q;
  if ( !dep_w || !walk->fuel ) return u3_none;
  walk->fuel--;

next:
  if ( sut == c3__void ) return u3_nul;
  if ( sut == c3__noun ) return _fond_miss();
  if ( c3n == u3du(sut) ) return u3_none;
  if ( u3h(sut) == c3__hold ) {
    return _fond_hold(sut, name, way, vein, len_d, dep_w, walk);
  }
  if ( u3h(sut) == c3__fork ) {
    u3_noun port = u3_nul;
    if ( c3y == _fond_fork(u3t(sut), name, way, vein, len_d, dep_w, walk, &port) ) {
      return port;
    }
    u3z(port);
    return u3_none;
  }
  if ( c3n == u3r_trel(sut, &tag, &p, &q) ) return u3_none;

  switch ( tag ) {
    case c3__atom: return _fond_miss();
    case c3__hint: return _fond_name(q, name, way, vein, len_d, dep_w-1, walk);
    case c3__face: {
      if ( c3n == u3ud(p) ) return u3_none;
      if ( c3n == u3r_sing(p, name) ) return _fond_miss();
      u3_noun axis = _fond_axis(len_d, walk->head);
      u3_noun path = u3nt(u3_nul, u3nc(u3_nul, axis), u3k(vein));
      return u3nq(c3y, path, c3y, u3k(q));
    }
    case c3__cell: {
      //  Simple faces hide their payload. Skip a field that cannot match
      //  and resume the search at its tail, including a core or a fork.
      //
      u3_noun field;
      if ( p == c3__noun ||
           (c3y == u3r_trel(p, &tag, &field, 0) &&
            (tag == c3__atom || (tag == c3__face && c3y == u3ud(field) &&
                                 c3n == u3r_sing(field, name)))) ) {
        sut = q;
        len_d++;
        goto next;
      }
      _fond_head here = {len_d + 1, walk->head};
      walk->head = &here;
      u3_weak hed = _fond_name(p, name, way, vein, len_d+1, dep_w-1, walk);
      walk->head = here.parent;
      if ( hed == u3_none || hed == u3_nul || u3h(hed) == c3y ) return hed;
      u3z(hed);
      return _fond_name(q, name, way, vein, len_d+1, dep_w-1, walk);
    }
    case c3__core: {
      u3_noun pol, met, dom;
      if ( c3n == u3r_mean(sut, {58, &pol}, {59, &met}, {63, &dom}) ||
           (pol != c3__wet && pol != c3__dry) ) return u3_none;

      //  Kelvin 135 stores the arm map directly in each chapter.
      //
      u3_noun arm = (135 == walk->kel_y) ? u3qf_loot(name, dom)
                                         : u3qf_loot_136(name, dom);
      if ( arm != u3_nul ) {
        u3_noun hit = u3t(arm);
        u3_noun axe = u3qc_peg(2, u3h(hit));
        u3_noun leg = u3nc(u3k(sut), u3nc(pol, u3k(u3t(hit))));
        u3_noun set = u3nt(leg, u3_nul, u3_nul);
        u3_noun axis = _fond_axis(len_d, walk->head);
        u3_noun path = u3nc(u3nc(u3_nul, axis), u3k(vein));
        u3z(arm);
        return u3nq(c3y, path, c3n, u3nc(axe, set));
      }
      if ( met == c3__gold || way == c3__free ) {
        return _fond_name(p, name, way, vein, len_d+1, dep_w-1, walk);
      }
      return u3_none;
    }
    default: return u3_none;
  }
}

/* An anonymous limb selects the current type through one name. Hints
** are transparent. A fork or hold defers to the full wing evaluator.
*/
static u3_weak
_fond_anon(u3_noun sut, u3_noun skip, u3_noun vein)
{
  for ( c3_w i = 0; i < 40; i++ ) {
    if ( sut == c3__void ) return u3_nul;
    if ( sut != c3__noun ) {
      u3_noun tag, p, q;
      if ( c3n == u3r_trel(sut, &tag, &p, &q) ) return u3_none;
      if ( tag == c3__hint ) { sut = q; continue; }
      if ( tag == c3__face ) sut = q;
      else if ( tag != c3__atom && tag != c3__cell && tag != c3__core ) return u3_none;
    }
    if ( skip ) return u3nt(c3n, c3y, skip - 1);
    return u3nq(c3y, u3nt(u3_nul, u3nc(u3_nul, 1), u3k(vein)), c3y, u3k(sut));
  }
  return u3_none;
}

/* Project an axis through a type. Each fork member sees the same unconsumed
** axis. +fork combines their projections, dropping void and duplicates.
** https://github.com/urbit/urbit/blob/bd3973dc97c0f4ac8eae5fddfa15c39d522eb8d0/pkg/arvo/sys/hoon.hoon#L10489-L10532
*/
static u3_weak
_peek_axis(u3_noun sut, u3_noun way, c3_w axe_w, c3_w bit_w,
           c3_w dep_w, c3_w* fuel_w, c3_t forks_t);

static c3_o
_peek_fork(u3_noun set, u3_noun way, c3_w axe_w, c3_w bit_w,
           c3_w dep_w, c3_w* fuel_w, u3_noun* types)
{
  if ( set == u3_nul ) return c3y;
  u3_noun typ, lef, rit;
  if ( !dep_w || !*fuel_w || c3n == u3r_trel(set, &typ, &lef, &rit) ) {
    return c3n;
  }
  --*fuel_w;
  //  Nested projections can unify nouns as they build a fork.
  //
  u3k(lef); u3k(rit);
  c3_o ret_o = c3n;
  u3_weak pro = _peek_axis(typ, way, axe_w, bit_w, dep_w-1, fuel_w, 1);
  if ( pro != u3_none ) {
    *types = u3nc(pro, *types);
    if ( c3y == _peek_fork(lef, way, axe_w, bit_w, dep_w-1, fuel_w, types) ) {
      ret_o = _peek_fork(rit, way, axe_w, bit_w, dep_w-1, fuel_w, types);
    }
  }
  u3z(rit); u3z(lef);
  return ret_o;
}

static u3_weak
_peek_axis(u3_noun sut, u3_noun way, c3_w axe_w, c3_w bit_w,
           c3_w dep_w, c3_w* fuel_w, c3_t forks_t)
{
  while ( bit_w ) {
    if ( !dep_w || !*fuel_w ) return u3_none;
    dep_w--;
    --*fuel_w;
    if ( sut == c3__noun || sut == c3__void ) return sut;
    if ( c3n == u3du(sut) ) return u3_none;
    u3_noun tag = u3h(sut), p, q;
    if ( tag == c3__fork ) {
      if ( !forks_t ) return u3_none;
      u3_noun types = u3_nul;
      if ( c3n == _peek_fork(u3t(sut), way, axe_w, bit_w, dep_w, fuel_w, &types) ) {
        u3z(types);
        return u3_none;
      }
      return u3kf_fork(types);
    }
    if ( c3n == u3r_cell(u3t(sut), &p, &q) ) return u3_none;
    switch ( tag ) {
      case c3__hint: case c3__face: sut = q; continue;
      case c3__atom: return c3__void;
      case c3__cell: sut = (axe_w & bit_w) ? q : p; break;
      case c3__core:
        if ( !(axe_w & bit_w) ) return c3__noun;
        if ( way != c3__free && u3r_at(59, sut) != c3__gold ) return u3_none;
        sut = p;
        break;
      default: return u3_none;
    }
    bit_w >>= 1;
  }
  return u3k(sut);
}

/* Project a nonzero word axis. A read ahead of a memo lookup punts at a
** fork so that it cannot construct a union on an already cached call.
*/
u3_weak
u3qfu_peek_word(u3_noun sut, u3_noun way, c3_w axe_w, c3_t forks_t)
{
  if ( !axe_w ) return u3_none;
  c3_w bit_w = ((c3_w)1 << (c3_bits_word(axe_w) - 1)) >> 1;
  c3_w fuel_w = 512;
  return _peek_axis(sut, way, axe_w, bit_w, 80, &fuel_w, forks_t);
}

static u3_weak
_peek(u3_noun sut, u3_noun way, u3_atom axe)
{
  if ( c3n == u3a_is_cat(axe) ) return u3_none;
  return u3qfu_peek_word(sut, way, axe, 1);
}

u3_weak
u3qfu_fond(u3_noun van, u3_noun sut, u3_noun way, u3_noun hyp, c3_y kel_y)
{
  u3_noun wing = hyp, limbs[16];
  c3_o axes_o = c3y;
  c3_w len_w = 0;
  _fond_walk walk = {.van = van, .fuel = 256, .kel_y = kel_y};
  while ( hyp != u3_nul ) {
    if ( len_w == 16 || c3n == u3du(hyp) ) return u3_none;
    u3_noun limb = u3h(hyp);
    if ( c3n == u3du(limb) || u3h(limb) != c3y ||
         c3n == u3a_is_cat(u3t(limb)) ) axes_o = c3n;
    limbs[len_w++] = limb;
    hyp = u3t(hyp);
  }

  //  A wing of axes is already its own vein. Retain the path and
  //  carry just the projected type from one axis to the next. A fork
  //  can unify nouns during projection, so take the direct axes first.
  //
  if ( c3y == axes_o ) {
    for ( c3_w i = 0; i < len_w; i++ ) limbs[i] = u3t(limbs[i]);
    u3k(wing);
    u3_noun typ = u3k(sut);
    while ( len_w ) {
      u3_weak next = _peek(typ, way, limbs[--len_w]);
      u3z(typ);
      if ( next == u3_none ) {
        u3z(wing);
        return u3_none;
      }
      typ = next;
    }
    return u3nq(c3y, wing, c3y, typ);
  }

  //  The first limb reads sut directly. Later limbs borrow their
  //  subject and vein from the preceding port.
  //
  u3_noun owner = u3k(sut), vein = u3_nul;
  for (;;) {
    u3_noun limb = limbs[--len_w];
    u3_weak port = u3_none;
    if ( c3y == u3ud(limb) ) {
      port = _fond_name(sut, limb, way, vein, 0, 40, &walk);
    }
    else if ( u3h(limb) == c3y && c3y == u3a_is_cat(u3t(limb)) ) {
      c3_w axe_w = u3t(limb);
      u3_weak typ = _peek(sut, way, axe_w);
      if ( typ != u3_none ) {
        port = u3nq(c3y, u3nc(u3nc(u3_nul, axe_w), u3k(vein)), c3y, typ);
      }
    }
    else {
      u3_noun tag, skip, unit, mark, name;
      if ( c3y == u3r_trel(limb, &tag, &skip, &unit) && tag == c3n &&
           c3y == u3a_is_cat(skip) ) {
        if ( unit == u3_nul ) {
          port = _fond_anon(sut, skip, vein);
        }
        else if ( !skip && c3y == u3r_cell(unit, &mark, &name) &&
                  mark == u3_nul && c3y == u3ud(name) ) {
          port = _fond_name(sut, name, way, vein, 0, 40, &walk);
        }
      }
    }
    u3z(owner);
    if ( port == u3_none || !len_w ) return port;
    if ( port == u3_nul ) return u3_none;
    if ( u3h(port) == c3n ) return port;
    owner = port;
    vein = u3h(u3t(port));
    u3_noun match = u3t(u3t(port));
    if ( u3h(match) == c3y ) sut = u3t(match);
    else {
      u3_noun set = u3t(u3t(match));
      if ( u3h(u3t(set)) != u3_nul || u3t(u3t(set)) != u3_nul ) {
        u3z(port);
        return u3_none;
      }
      sut = u3h(u3h(set));
    }
  }
}

static c3_o
_fond_way(u3_noun way)
{
  return __(way == c3__read || way == c3__rite ||
            way == c3__free || way == c3__both);
}

u3_weak
u3wfu_peek(u3_noun cor)
{
  u3_noun way, axe, sut;
  if ( c3n == u3r_mean(cor, {u3x_sam_2, &way}, {u3x_sam_3, &axe},
                            {u3x_con_sam, &sut}) || c3n == _fond_way(way) ) {
    return u3_none;
  }
  return _peek(sut, way, axe);
}

static u3_weak
_fond_gate(u3_noun cor, c3_y kel_y)
{
  u3_noun way, hyp, sut;
  if ( c3n == u3r_mean(cor, {u3x_sam_2, &way}, {u3x_sam_3, &hyp},
                            {u3x_con_sam, &sut}) ||
       c3n == _fond_way(way) ) {
    return u3_none;
  }

  return u3qfu_fond(u3x_at(u3x_con, cor), sut, way, hyp, kel_y);
}

u3_weak
u3wfu_fond_135(u3_noun cor)
{
  return _fond_gate(cor, 135);
}

u3_weak
u3wfu_fond_137(u3_noun cor)
{
  return _fond_gate(cor, 137);
}

/* +find returns a natural +fond match directly. Let Hoon handle synthetic
** ports and produce the trace for a failed lookup.
*/
static u3_weak
_find_gate(u3_noun cor, c3_y kel_y)
{
  u3_weak port = _fond_gate(cor, kel_y);
  if ( port == u3_none ) return u3_none;
  if ( c3y == u3du(port) && c3y == u3h(port) ) return port;
  u3z(port);
  return u3_none;
}

u3_weak
u3wfu_find_135(u3_noun cor)
{
  return _find_gate(cor, 135);
}

u3_weak
u3wfu_find_137(u3_noun cor)
{
  return _find_gate(cor, 137);
}

/* +fire constructs a hold for a dry arm in its gold context.
** For a wet arm, +redo returns the payload unchanged when it equals
** the context or the context is a leaf. Only a lone wet identity
** returns the core itself.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9563-L9590
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10670-L10674
*/
static u3_weak
_play_arm(u3_noun arm, c3_t single)
{
  u3_noun cor, foot, gen, pol, pay, coil, garb, ctx, dom;
  if ( c3n == u3r_cell(arm, &cor, &foot) ||
       c3n == u3r_cell(foot, &pol, &gen) ||
       c3n == u3r_pq(cor, c3__core, &pay, &coil) ||
       c3n == u3r_trel(coil, &garb, &ctx, &dom) ) return u3_none;

  if ( pol == c3__wet ) {
    if ( single && c3y == u3du(gen) && !u3h(gen) && 1 == u3t(gen) ) {
      return u3k(cor);
    }
    if ( ctx != c3__noun && ctx != c3__void &&
         !(c3y == u3du(ctx) && (u3h(ctx) == c3__atom || u3h(ctx) == c3__core)) &&
         c3n == u3r_sing(pay, ctx) ) return u3_none;
    return u3nt(c3__hold, u3k(cor), u3k(gen));
  }
  u3_noun nam, mode, met;
  if ( pol != c3__dry || c3n == u3r_trel(garb, &nam, &mode, &met) ) return u3_none;
  u3_noun gold = met == c3__gold ? u3k(coil)
    : u3nt(u3nt(u3k(nam), u3k(mode), c3__gold), u3k(ctx), u3k(dom));
  return u3nt(c3__hold, u3nt(c3__core, u3k(ctx), gold), u3k(gen));
}

static u3_weak
_play_fire(u3_noun van, u3_noun set)
{
  u3_noun arm, lef, rit;
  if ( c3n != u3r_at(u3qfu_van_vet, van) ||
       c3n == u3r_trel(set, &arm, &lef, &rit) ) return u3_none;
  if ( !lef && !rit ) return _play_arm(arm, 1);

  u3_noun arms = u3qdi_tap(set), types = u3_nul;
  for ( u3_noun at = arms; at; at = u3t(at) ) {
    u3_weak typ = _play_arm(u3h(at), 0);
    if ( typ == u3_none ) {
      u3z(types); u3z(arms);
      return u3_none;
    }
    types = u3nc(typ, types);
  }
  u3z(arms);
  return u3kf_fork(u3kb_flop(types));
}

/* +open lowers a slot, limb or wing to %cnts with an empty edit list.
** +elbo then returns the leg type or fires the resolved arms.
*/
static u3_weak
_play(u3_noun van, u3_noun sut, u3_noun gen, c3_w fuel_w)
{
  u3_noun tag, arg, wing, rig;
  // +play infers these forms from one child under the same subject.
  // https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10560-L10584
  //
select:
  if ( !fuel_w-- || c3n == u3r_cell(gen, &tag, &arg) ) return u3_none;
  switch ( tag ) {
    // +play forks the two branch types. If +chip preserves the subject in
    // both directions, only the arms need inference. ?> and ?< supply one
    // void arm. +fork also normalizes a lone, possibly nested alternative.
    // https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10572-L10576
    //
    case c3__wtcl:
    case c3__wtgl:
    case c3__wtgr: {
      u3_noun test, yes, no = u3_none, kind, data;
      if ( c3n == u3r_cell(arg, &test, &yes) ||
           (tag == c3__wtcl && c3n == u3r_cell(yes, &yes, &no)) ||
           c3n == u3r_cell(test, &kind, &data) || !u3qfu_chip_same(kind, data) ) return u3_none;
      if ( sut == c3__void ) return c3__void;

      if ( no == u3_none ) {
        u3_weak typ = _play(van, sut, yes, fuel_w);
        return typ == u3_none ? u3_none : u3kf_fork(u3nc(typ, u3_nul));
      }

      // The first lookup can unify fields used by the second.
      u3k(van); u3k(sut); u3k(no);
      u3_weak a = _play(van, sut, yes, fuel_w);
      u3_weak b = a == u3_none ? u3_none : _play(van, sut, no, fuel_w);
      u3z(no); u3z(sut); u3z(van);
      if ( b != u3_none ) return u3kf_fork(u3nt(a, b, u3_nul));
      if ( a != u3_none ) u3z(a);
      return u3_none;
    }

    case c3__ktls:
    case c3__zpcm:
      if ( c3n == u3r_cell(arg, &gen, 0) ) return u3_none;
      goto select;
    case c3__ktcb:
    case c3__sggr:
      if ( c3n == u3r_cell(arg, 0, &gen) ) return u3_none;
      goto select;
    case c3__ktsg:
      gen = arg;
      goto select;

    // +grip opens a term annotation to [%tsgl [%tune name] child].
    // The composed %tune attaches the face to the child's inferred type.
    // https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L8248-L8254
    case c3__ktts:
    case c3__tsgl:
    case c3__tsgr: {
      u3_noun name, child;
      if ( c3n == u3r_cell(arg, &name, &child) ) return u3_none;
      if ( tag == c3__ktts ) {
        if ( c3n == u3ud(name) ) return u3_none;
      }
      else {
        if ( tag == c3__tsgr ) { child = name; name = u3t(arg); }
        if ( c3n == u3r_p(name, c3__tune, &name) ) return u3_none;
      }
      u3k(name);
      u3_weak typ = _play(van, sut, child, fuel_w);
      if ( typ != u3_none ) {
        u3_noun face = u3qf_face(name, typ);
        u3z(typ);
        typ = face;
      }
      u3z(name);
      return typ;
    }
    case c3__tune: return u3qf_face(arg, sut);
    case c3__dttr: return (c3y == u3du(arg)) ? c3__noun : u3_none;
    case c3__zpts: return c3__noun;
    case c3__lost:
    case c3__zpzp: return c3__void;
    case c3__hand: return (c3y == u3du(arg)) ? u3k(u3h(arg)) : u3_none;

    // +example:ax opens a base mold to its default expression. Only
    // the null aura retains its value in the inferred atom type.
    // https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7695-L7722
    case c3__bust: {
      u3_noun aura;
      if ( arg == c3__void ) return c3__void;
      if ( arg == c3__null ) aura = 'n';
      else if ( c3n == u3r_p(arg, c3__atom, &aura) || c3n == u3ud(aura) ||
                aura == 'f' ) return u3_none;
      return (aura == 'n') ? u3nq(c3__atom, 'n', u3_nul, u3_nul)
                           : u3nt(c3__atom, u3k(aura), u3_nul);
    }
    // A fixed atom has a singleton type. An ordinary unfixed atom
    // carries only its aura. Hoon checks booleans and invalid nulls.
    // https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10547-L10555
    case c3__rock:
    case c3__sand: {
      u3_noun aura, val;
      if ( c3n == u3r_cell(arg, &aura, &val) ||
           c3n == u3ud(aura) || c3n == u3ud(val) ) return u3_none;
      if ( tag == c3__sand ) {
        if ( aura == 'f' || (aura == 'n' && val) ) return u3_none;
        if ( aura != 'n' ) return u3nt(c3__atom, u3k(aura), u3_nul);
      }
      return u3nq(c3__atom, u3k(aura), u3_nul, u3k(val));
    }
    case 0: return _peek(sut, c3__read, arg);
    case c3__limb:
      if ( c3n == u3ud(arg) ) return u3_none;
      wing = u3nc(u3k(arg), u3_nul);
      break;
    case c3__wing: wing = arg; break;
    case c3__cnts:
      if ( c3n == u3r_cell(arg, &wing, &rig) || rig ) return u3_none;
      break;
    default: return u3_none;
  }

  u3_weak port = u3qfu_fond(van, sut, c3__read, wing, 135);
  if ( tag == c3__limb ) u3z(wing);
  if ( port == u3_none ) return u3_none;

  u3_noun match, kind, typ;
  u3_weak pro = u3_none;
  if ( c3y == u3r_qual(port, &match, 0, &kind, &typ) && match == c3y ) {
    if ( kind == c3y ) pro = u3k(typ);
    else if ( kind == c3n && c3y == u3du(typ) ) pro = _play_fire(van, u3t(typ));
  }
  u3z(port);
  return pro;
}

u3_weak
u3wfu_play_135(u3_noun cor)
{
  u3_noun gen, van, sut;
  if ( c3n == u3r_mean(cor, {u3x_sam, &gen}, {u3x_con, &van}) ||
       u3_none == (sut = u3r_at(u3x_sam, van)) ) return u3_none;
  return _play(van, sut, gen, 3);
}
