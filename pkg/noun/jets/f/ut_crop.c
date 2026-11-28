/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

/* An atom type carries either an open range or a unit containing its literal.
** Kelvin 135 +crop compares the units independently of the atom aura.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L9124-L9176
*/
static u3_weak
_crop_unit(u3_noun typ)
{
  u3_noun aur, uni, lit;
  if ( c3y == u3r_pq(typ, c3__atom, &aur, &uni) && c3y == u3ud(aur) &&
       (!uni || (c3y == u3r_p(uni, 0, &lit) && c3y == u3ud(lit))) ) return uni;
  return u3_none;
}

typedef struct {
  u3_weak single;  // Open atom, single literal unit, or u3_none for a union.
  u3p(u3h_root) literals;
  u3_noun kept;
} _crop_atoms;

static c3_t
_crop_has(const _crop_atoms* cut, u3_noun uni)
{
  if ( !cut->single ) return 1;
  if ( !uni ) return 0;
  if ( cut->literals ) return u3_none != u3h_git(cut->literals, u3t(uni));
  return cut->single != u3_none && c3y == u3r_sing(cut->single, uni);
}

/* Collect the reference literals, then keep each subject alternative for
** which no reference matches. Neither walk evaluates a Hoon expression.
*/
static c3_t
_crop_walk(_crop_atoms* cut, u3_noun tree, c3_t collect, c3_w depth, c3_w* fuel)
{
  while ( tree ) {
    u3_noun typ, lef, rit;
    if ( !*fuel || c3n == u3r_trel(tree, &typ, &lef, &rit) ) return 0;
    --*fuel;
    u3_weak uni = _crop_unit(typ);
    if ( uni == u3_none ) return 0;
    if ( collect ) {
      if ( !uni ) cut->single = 0;
      else if ( cut->single ) u3h_put(cut->literals, u3t(uni), 0);
    }
    else if ( !_crop_has(cut, uni) ) {
      cut->kept = u3nc(u3k(typ), cut->kept);
    }
    if ( lef && (!depth || !_crop_walk(cut, lef, collect, depth-1, fuel)) ) return 0;
    tree = rit;
  }
  return 1;
}

static u3_weak
_crop_atom_union(u3_noun sut, u3_noun ref)
{
  c3_t many = c3y == u3r_p(sut, c3__fork, 0);
  u3_weak unit = many ? u3_none : _crop_unit(sut);
  if ( !many && unit == u3_none ) return u3_none;

  _crop_atoms cut = { _crop_unit(ref), 0, 0 };
  u3_weak pro = u3_none;
  // Bound speculative work on mixed unions before resuming the gate.
  c3_w fuel = 8192;
  if ( cut.single == u3_none ) {
    if ( c3n == u3r_p(ref, c3__fork, 0) ) return u3_none;
    if ( many && c3y == u3r_sing(sut, ref) ) return c3__void;
    cut.literals = u3h_new();
    if ( !_crop_walk(&cut, u3t(ref), 1, 32, &fuel) ) goto done;
  }
  if ( !many ) pro = _crop_has(&cut, unit) ? c3__void : u3k(sut);
  else if ( _crop_walk(&cut, u3t(sut), 0, 32, &fuel) ) {
    // Every survivor is an atom type. Bulk insertion also normalizes duplicates.
    pro = u3kf_fork_set(u3qdi_gas(0, cut.kept));
  }

done:
  if ( cut.literals ) u3h_free(cut.literals);
  u3z(cut.kept);
  return pro;
}

static u3_noun
_crop(u3_noun cor, c3_t atoms)
{
  u3_noun bat, sut, ref, van;

  if (  (c3n == u3r_mean(cor, {u3x_sam, &ref}, {u3x_con, &van}))
     || (u3_none == (bat = u3r_at(u3x_bat, van)))
     || (u3_none == (sut = u3r_at(u3x_sam, van))) )
  {
    return u3m_bail(c3__fail);
  }
  else {
    u3_weak vet = u3r_at(u3qfu_van_vet, van);
    c3_m  fun_m = 141 + c3__crop + ((!!vet) << 8);
    u3_noun key = u3z_key_3(fun_m, sut, ref, bat);
    u3_weak pro = u3z_find(u3z_memo_toss, key);

    if ( u3_none != pro ) {
      u3z(key);
      return pro;
    }
    else {
      if ( atoms && vet <= 1 && !(u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ) {
        u3_noun args = u3t(key);
        pro = _crop_atom_union(u3h(args), u3h(u3t(args)));
      }
      if ( pro == u3_none ) pro = u3n_nock_on(u3k(cor), u3k(u3h(cor)));
      return u3z_save(u3z_memo_toss, key, pro);
    }
  }
}

u3_noun
u3wfu_crop_135(u3_noun cor)
{
  return _crop(cor, 1);
}

u3_noun
u3wfu_crop(u3_noun cor)
{
  return _crop(cor, 0);
}
