/// @file

#include "jets/q.h"
#include "jets/w.h"

#include "noun.h"

static c3_m
_rest_fun(u3_weak vet)
{
  return 141 + c3__rest + ((!!vet) << 8);
}

u3_noun
u3qfu_rest_key(u3_noun van, u3_noun sut, u3_noun leg)
{
  return u3z_key_3(_rest_fun(u3r_at(u3qfu_van_vet, van)), sut, leg, u3h(van));
}

typedef struct {
  c3_m    fun_m;
  u3_noun sut, leg, bat;
  c3_h    mug_h, mid_h, end_h;
  u3_weak key;
} _rest_query;

// The three fresh cells have the same mugs used to probe the table.
static u3_noun
_rest_key(_rest_query* q)
{
  if ( u3_none == q->key ) {
    q->key = u3z_key_3(q->fun_m, q->sut, q->leg, q->bat);
    u3a_cell* root = u3a_to_ptr(q->key);
    u3a_cell* mid = u3a_to_ptr(root->tel);
    u3a_cell* end = u3a_to_ptr(mid->tel);
    root->mug_w = q->mug_h;
    mid->mug_w = q->mid_h;
    end->mug_w = q->end_h;
  }
  return q->key;
}

// Shared siblings leave one edge to compare. A short leg can prove its
// own equality before the probe needs to allocate and pin an owning key.
static c3_t
_rest_shared(u3_noun a, u3_noun b)
{
  for ( c3_w i = 0; a != b && i < 4; ++i ) {
    u3_noun ah, at, bh, bt;
    if ( c3n == u3r_cell(a, &ah, &at) || c3n == u3r_cell(b, &bh, &bt) ) return 0;
    if ( ah == bh ) { a = at; b = bt; }
    else if ( at == bt ) { a = ah; b = bh; }
    else return 0;
  }
  return a == b;
}

static c3_o
_rest_match(u3_noun stored, void* ptr_v)
{
  _rest_query* q = ptr_v;
  u3_noun sut, leg, bat;
  if ( q->key != u3_none ) return u3r_sing(q->key, stored);
  if ( u3r_mug(stored) != q->mug_h ) return c3n;
  if ( c3y == u3r_pqr(stored, q->fun_m, &sut, &leg, &bat) && q->bat == bat ) {
    if ( q->sut == sut && q->leg == leg ) return c3y;
    // +repo asks for [[%hold leg] leg]. When both keys repeat their own
    // leg, comparing it once settles both fields. Pin the query fields
    // before equality can unify descendants.
    if ( c3y == u3du(q->sut) && c3y == u3du(sut) &&
         u3h(q->sut) == u3h(sut) && u3t(q->sut) == q->leg && u3t(sut) == leg ) {
      if ( _rest_shared(q->leg, leg) ) return c3y;
      _rest_key(q);
      return u3r_sing(q->leg, leg);
    }
  }
  return u3r_sing(_rest_key(q), stored);
}

// A miss produces the ordinary owning key when the caller can save it.
static u3_weak
_rest_find(c3_m fun_m, u3_noun sut, u3_noun leg, u3_noun bat, u3_noun* save)
{
  _rest_query q = { .fun_m = fun_m, .sut = sut, .leg = leg, .bat = bat, .key = u3_none };
  q.end_h = u3r_mug_cell(leg, bat);
  q.mid_h = u3r_mug_both(u3r_mug(sut), q.end_h);
  q.mug_h = u3r_mug_both(u3r_mug_word(fun_m), q.mid_h);
  u3_weak pro = u3h_get_memo_with(q.mug_h, _rest_match, &q);
  if ( u3_none == pro && save ) *save = _rest_key(&q);
  else if ( q.key != u3_none ) u3z(q.key);
  return pro;
}

//  +repo in Kelvin 135 passes the leg itself. Kelvin 136 and 137 pass
//  a singleton list. A miss leaves expansion to the caller's Hoon arm.
//
u3_weak
u3qfu_rest_find(u3_noun van, u3_noun sut, c3_y kel)
{
  u3_weak vet = u3r_at(u3qfu_van_vet, van);
  if ( vet > 1 ) return u3_none;
  u3_noun item = u3t(sut);
  u3_noun leg = kel == 135 ? u3k(item) : u3nc(u3k(item), u3_nul);
  u3_weak typ = _rest_find(_rest_fun(vet), sut, leg, u3h(van), 0);
  u3z(leg);
  return typ;
}

// A subject push puts its value at slot 2. Each further push moves that
// value down the tail. +play gives these intervening expressions an
// inhabited type without evaluating their operands.
// https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L10542-L10591
static u3_weak
_rest_pushed(u3_noun gen)
{
  u3_noun val, body, head, tag, axis;
  c3_w slot = 2;
  if ( c3n == u3r_pq(gen, c3__tsls, &val, &body) ) return u3_none;
  while ( c3y == u3r_pq(body, c3__tsls, &head, &body) ) {
    if ( slot >= (1U << 30) || c3n == u3r_cell(head, &tag, 0) ) return u3_none;
    switch ( tag ) {
      case c3__dtts: case c3__dtwt: case c3__fits: case c3__wthx:
      case c3__dtls: case c3__dttr: case c3__zpts: break;
      default: return u3_none;
    }
    slot = (slot + 1) << 1;
  }
  return (c3y == u3r_p(body, 0, &axis) && axis == slot) ? val : u3_none;
}

// +rest checks the active leg before adding it to fan and calling +play.
// https://github.com/urbit/urbit/blob/5a187fededc4582a34fcd6055c67bb63e0917b94/pkg/arvo/sys/hoon.hoon#L10823-L10830
//
static u3_weak
_rest_play(u3_noun van, u3_noun leg)
{
  u3_weak fan = u3r_at(u3qfu_van_fan, van);
  if ( fan == u3_none || c3n == u3du(leg) ||
       c3y == u3qdi_has(fan, leg) ) return u3_none;

  u3_noun set = u3qdi_put(fan, leg);
  u3_noun gen = u3k(u3t(leg));
  van = u3i_molt(u3k(van), {u3x_sam, u3k(u3h(leg))}, {u3qfu_van_fan, set});
  u3_noun gate = u3j_kink(van, u3qfu_van_play_135);
  u3_weak val = _rest_pushed(gen);
  if ( val == u3_none ) return u3n_slam_on(gate, gen);

  u3k(val);
  u3j_site site;
  u3j_gate_prep_owned(&site, gate);
  const u3j_harm* arm = u3j_gate_driver(&site);
  u3_weak sut = u3r_at(u3x_con_sam, site.bat);
  c3_t empty = 0;
  if ( arm && arm->fun_f == u3wfu_play_135 && sut != u3_none ) {
    empty = (sut == c3__void);
    u3z(gen);
    gen = val;
  }
  else u3z(val);

  u3_noun typ = u3j_gate_slam(&site, gen);
  u3j_gate_lose(&site);
  // A void subject makes the pushed cell void after its head is inferred.
  if ( empty ) { u3z(typ); return c3__void; }
  return typ;
}

static u3_noun
_rest(u3_noun cor, c3_y kel_y)
{
  u3_noun sut, leg, van;

  if ( (c3n == u3r_mean(cor, {u3x_sam, &leg}, {u3x_con, &van}))
     || (u3_none == (sut = u3r_at(u3x_sam, van))) )
  {
    return u3m_bail(c3__fail);
  }
  else {
    u3_noun key;
    c3_m fun_m = _rest_fun(u3r_at(u3qfu_van_vet, van));
    u3_weak pro = _rest_find(fun_m, sut, leg, u3h(van), &key);

    if ( u3_none != pro ) {
      return pro;
    }
    else {
      if ( 135 == kel_y ) {
        // Equality can unify fields. Read the leg through its owning key.
        leg = u3h(u3t(u3t(key)));
        pro = _rest_play(u3x_at(u3x_con, cor), leg);
      }
      if ( u3_none == pro ) {
        pro = u3n_nock_on(u3k(cor), u3k(u3x_at(u3x_bat, cor)));
      }
      return u3z_save(u3z_memo_toss, key, pro);
    }
  }
}

u3_noun
u3wfu_rest_135(u3_noun cor)
{
  return _rest(cor, 135);
}

u3_noun
u3wfu_rest(u3_noun cor)
{
  return _rest(cor, 0);
}
