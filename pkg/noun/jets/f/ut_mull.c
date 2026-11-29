/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

/* +open expands =+(a b) to =>([a +1] b). +mull checks a under %noun,
** then checks b under the two extended subjects. The recursive calls run
** the local arm of +mull inside the gate's ordinary Nock battery.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10212-L10214
*/
static c3_o
_mull_push(u3_noun gen, u3_noun* head, u3_noun* body)
{
  u3_noun arg, slot;
  if ( c3n == u3r_pq(gen, c3__tsls, head, body) ) {
    if ( c3n == u3r_pq(gen, c3__tsgr, &arg, body) ||
         c3n == u3r_cell(arg, head, &slot) ||
         c3n == u3du(slot) || u3h(slot) != 0 || u3t(slot) != 1 ) return c3n;
  }
  return u3du(*head);
}

static u3_noun
_mull_body(u3_noun cor)
{
  return u3n_nock_on(cor, u3k(u3h(cor)));
}

/* Check gen under the current sample and goal. Consumes gen. */
static u3_noun
_mull_gen(u3_noun cor, u3_noun gen)
{
  return _mull_body(u3i_molt(u3k(cor), {u3x_sam_7, gen}));
}

/* +mull checks the operands of .= and .? under %noun. Both tests produce
** bool. A conditional uses only their successful check, so their operands
** can run on the original battery without constructing the boolean type.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10178-L10184
*/
static void
_mull_test(u3_noun cor, u3_noun test, u3_noun tag, u3_noun arg)
{
  u3_noun a, b;
  if ( tag == c3__dtts && c3y == u3r_cell(arg, &a, &b) ) {
    b = u3k(b);
    u3z(_mull_gen(cor, u3k(a)));
    u3z(_mull_gen(cor, b));
  }
  else if ( tag == c3__dtwt ) {
    u3z(_mull_gen(cor, u3k(arg)));
  }
  else {
    a = u3nt(c3__atom, 'f', u3nc(0, 0));
    b = u3nt(c3__atom, 'f', u3nc(0, 1));
    u3_noun flag = u3kf_fork(u3nt(a, b, 0));
    u3z(_mull_body(u3i_molt(u3k(cor), {u3x_sam_2, flag}, {u3x_sam_7, u3k(test)})));
  }
}

/* With a universal goal and unchanged subjects distinct from %void, +mull checks
** both arms in the same context and forks the two pairs componentwise.
** ?> and ?< each supply one void arm.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10221-L10243
*/
static u3_weak
_mull_cond(u3_noun cor, u3_noun gen)
{
  u3_noun tag, arg, test, yes, no = u3_none, kind, data;
  if ( c3n == u3r_cell(gen, &tag, &arg) ||
       (tag != c3__wtcl && tag != c3__wtgr && tag != c3__wtgl) ||
       c3n == u3r_cell(arg, &test, &yes) ||
       (tag == c3__wtcl && c3n == u3r_cell(yes, &yes, &no)) ||
       c3n == u3r_cell(test, &kind, &data) || !u3qfu_chip_same(kind, data) ||
       u3x_at(u3x_sam_2, cor) != c3__noun ||
       u3x_at(u3x_con_sam, cor) == c3__void ||
       u3x_at(u3x_sam_6, cor) == c3__void ) return u3_none;

  yes = u3k(yes);
  if ( no != u3_none ) no = u3k(no);
  _mull_test(cor, test, kind, data);

  u3_noun hi = _mull_gen(cor, yes);
  u3_noun lo = no == u3_none ? u3nc(c3__void, c3__void) : _mull_gen(cor, no);
  if ( tag == c3__wtgl ) { u3_noun tmp = hi; hi = lo; lo = tmp; }
  u3_noun left  = u3kf_fork(u3nt(u3k(u3h(hi)), u3k(u3h(lo)), u3_nul));
  u3_noun right = u3kf_fork(u3nt(u3k(u3t(hi)), u3k(u3t(lo)), u3_nul));
  u3z(hi); u3z(lo);
  return u3nc(left, right);
}

static u3_noun
_mull_walk(u3_noun cor)
{
  u3_noun head, body;
  while ( c3y == _mull_push(u3x_at(u3x_sam_7, cor), &head, &body) ) {
    u3_noun sut = u3x_at(u3x_con_sam, cor), dox = u3x_at(u3x_sam_6, cor);
    if ( sut == c3__void || dox == c3__void ) break;

    body = u3k(body);
    sut = u3k(sut);
    dox = u3k(dox);
    u3_noun sub = u3i_molt(u3k(cor), {u3x_sam_2, c3__noun},
                                     {u3x_sam_7, u3k(head)});
    u3_noun val = _mull_body(sub);
    u3_noun left = u3qf_cell(u3h(val), sut);
    u3_noun right = u3qf_cell(u3t(val), dox);
    u3z(val); u3z(sut); u3z(dox);

    cor = u3i_molt(cor, {u3x_sam_6, right}, {u3x_sam_7, body},
                        {u3x_con_sam, left});
  }
  u3_weak pro = _mull_cond(cor, u3x_at(u3x_sam_7, cor));
  if ( pro == u3_none ) return _mull_body(cor);
  u3z(cor);
  return pro;
}

static u3_noun
_mull(u3_noun cor, c3_t push_t)
{
  u3_noun bat, sut, gol, dox, gen, van;

  if (  (c3n == u3r_mean(cor, {u3x_sam_2, &gol},
                              {u3x_sam_6, &dox},
                              {u3x_sam_7, &gen},
                              {u3x_con, &van}))
     || (u3_none == (bat = u3r_at(u3x_bat, van)))
     || (u3_none == (sut = u3r_at(u3x_sam, van))) )
  {
    return u3m_bail(c3__fail);
  }
  else {
    u3_weak vet = u3r_at(u3qfu_van_vet, van);
    c3_m  fun_m = 141 + c3__mull + ((!!vet) << 8);
    u3_noun key = u3z_key_5(fun_m, sut, gol, dox, gen, bat);
    u3_weak pro = u3z_find(u3z_memo_toss, key);

    if ( u3_none != pro ) {
      u3z(key);
      return pro;
    }
    else {
      if ( push_t && (vet == c3y || vet == c3n) &&
           !(u3C.wag_h & (u3o_trace | u3o_debug_cpu)) ) {
        pro = _mull_walk(u3k(cor));
      }
      else {
        pro = _mull_body(u3k(cor));
      }
      return u3z_save(u3z_memo_toss, key, pro);
    }
  }
}

u3_noun
u3wfu_mull(u3_noun cor)
{
  return _mull(cor, 0);
}

u3_noun
u3wfu_mull_135(u3_noun cor)
{
  return _mull(cor, 1);
}
