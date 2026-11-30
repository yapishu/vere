/// @file

#include "jets/q.h"
#include "jets/w.h"
#include "noun.h"

/* +open:ap expands a gate call in two steps. %cnsg lays out arguments
** along the sample's right spine. %cntr evaluates each edit under the
** original subject, which is at slot 3 after the gate is pushed.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L8507-L8527
*/
static u3_weak
_open_cnsg(u3_noun wing, u3_noun gate, u3_noun args)
{
  u3_noun edits, *end = &edits;
  u3_atom axe = 6;
  u3_noun anon = u3nt(c3n, 0, u3_nul);
  while ( c3y == u3du(args) ) {
    u3_noun arg = u3h(args), *head, *next;
    args = u3t(args);
    u3_atom slot = args ? u3qc_peg(axe, 2) : u3k(axe);
    u3_noun path = u3nt(u3k(anon), u3nc(c3y, slot), u3_nul);
    *end = u3i_defcons(&head, &next);
    end = next;
    *head = u3nc(path, u3k(arg));
    if ( args ) {
      u3_atom sibling = u3qc_peg(axe, 3);
      u3z(axe);
      axe = sibling;
    }
  }
  *end = u3_nul;
  u3z(anon);
  u3z(axe);
  if ( args ) { u3z(edits); return u3_none; }
  return u3nq(c3__cntr, u3k(wing), u3k(gate), edits);
}

static u3_weak
_open_cntr(u3_noun wing, u3_noun gate, u3_noun edits)
{
  if ( !edits ) {
    return u3nt(c3__tsgr, u3k(gate), u3nc(c3__wing, u3k(wing)));
  }
  u3_noun at = wing;
  while ( c3y == u3du(at) ) at = u3t(at);
  if ( at ) return u3_none;

  u3_noun changes, *end = &changes;
  u3_noun tail = u3nc(0, 3), path, gen;
  while ( c3y == u3du(edits) && c3y == u3r_cell(u3h(edits), &path, &gen) ) {
    u3_noun *head, *next;
    *end = u3i_defcons(&head, &next);
    end = next;
    *head = u3nc(u3k(path), u3nt(c3__tsgr, u3k(tail), u3k(gen)));
    edits = u3t(edits);
  }
  *end = u3_nul;
  u3z(tail);
  if ( edits ) { u3z(changes); return u3_none; }

  u3_noun way = u3nc(u3nc(c3y, 2), u3_nul);
  u3_noun arm = u3qb_weld(wing, way);
  u3z(way);
  return u3nt(c3__tsls, u3k(gate), u3nt(c3__cnts, arm, changes));
}

/* +unreel composes the wings of a mold reference from right to left. */
static u3_weak
_open_unreel(u3_noun wing, u3_noun rest)
{
  u3_noun pro, *end = &pro;
  while ( c3y == u3du(rest) ) {
    u3_noun *head, *next;
    u3_noun args = u3i_defcons(&head, &next);
    *head = u3nc(c3__wing, u3k(wing));
    *end = u3nc(c3__tsgl, args);
    end = next;
    wing = u3h(rest);
    rest = u3t(rest);
  }
  *end = u3nc(c3__wing, u3k(wing));
  if ( rest ) { u3z(pro); return u3_none; }
  return pro;
}

/* +unfold calls a mold builder with each argument wrapped in %ktcl. */
static u3_weak
_open_unfold(u3_noun fun, u3_noun specs)
{
  u3_noun args, *end = &args;
  while ( c3y == u3du(specs) ) {
    u3_noun *head, *next;
    *end = u3i_defcons(&head, &next);
    *head = u3nc(c3__ktcl, u3k(u3h(specs)));
    end = next;
    specs = u3t(specs);
  }
  *end = u3_nul;
  if ( specs ) { u3z(args); return u3_none; }
  return u3nt(c3__cncl, u3k(fun), args);
}

static u3_weak
_open_reference(u3_noun tag, u3_noun arg)
{
  u3_noun p, q;
  switch ( tag ) {
    case c3__bcmc: return u3k(arg);
    case c3__loop: return u3nc(c3__limb, u3k(arg));
    case c3__like:
    case c3__make:
      if ( c3n == u3r_cell(arg, &p, &q) ) return u3_none;
      return tag == c3__like ? _open_unreel(p, q) : _open_unfold(p, q);
    default: return u3_none;
  }
}

/* +factory needs both +spore and +relative for a structured mold. Compute
** them in one traversal. A referenced gate serves both expressions.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7876-L7909
** https://ics-archive.science.uu.nl/research/techreps/repo/CS-2014/2014-013.pdf
*/
typedef struct {
  u3_noun sample, relative;
} _open_mold;

/* +factory consumes leading source annotations before entering +spore. */
static u3_noun
_open_spots(u3_noun src, u3_noun end, u3_noun gen)
{
  while ( src != end ) {
    u3_noun args = u3t(src);
    gen = u3nt(c3__dbug, u3k(u3h(args)), gen);
    src = u3t(args);
  }
  return gen;
}

/* +decorate stacks spots from the inside out and keeps the innermost name. */
static u3_noun
_open_decorate(u3_noun src, u3_noun end, u3_noun gen)
{
  u3_weak name = u3_none;
  for ( ; src != end; src = u3t(u3t(src)) ) {
    u3_noun field = u3h(u3t(src));
    switch ( u3h(src) ) {
      case c3__dbug: gen = u3nt(c3__dbug, u3k(field), gen); break;
      case c3__name: name = field; break;
    }
  }
  return name == u3_none ? gen : u3nt(c3__note, u3nt(c3__made, u3k(name), 0), gen);
}

static u3_noun*
_open_prefix(u3_noun* slot, u3_noun tag, u3_noun field)
{
  u3_noun *head, *tail;
  *slot = u3nc(tag, u3i_defcons(&head, &tail));
  *head = u3k(field);
  return tail;
}

static c3_o _open_pair(u3_noun src, u3_noun start, u3_atom axe,
                       c3_w* left, c3_o typed, _open_mold* out);

static c3_o
_open_tuple(u3_noun src, u3_noun end, u3_noun list, u3_atom axe,
            c3_w* left, c3_o typed, _open_mold* out)
{
  u3_noun item, more;
  if ( !*left || c3n == u3r_cell(list, &item, &more) ) return c3n;
  --*left;
  u3_atom slot = more ? u3qc_peg(axe, 2) : u3k(axe);
  c3_o ok = _open_pair(item, item, slot, left, typed, out);
  u3z(slot);
  if ( c3n == ok ) return c3n;
  if ( more ) {
    _open_mold tail;
    slot = u3qc_peg(axe, 3);
    ok = _open_tuple(src, end, more, slot, left, typed, &tail);
    u3z(slot);
    if ( c3n == ok ) {
      u3z(out->sample); u3z(out->relative);
      return c3n;
    }
    out->sample = u3nc(out->sample, tail.sample);
    out->relative = u3nc(out->relative, tail.relative);
  }
  /* +relative decorates each remaining tuple, including the last field. */
  out->relative = _open_decorate(src, end, out->relative);
  return c3y;
}

/* Falling back after the last arm would discard all earlier guards. Check
** the field kinds and size first. The constructors validate their payloads.
*/
static c3_o
_open_arm_kinds(u3_noun list, c3_w* left)
{
  do {
    u3_noun arm, tag, arg;
    if ( !*left || c3n == u3r_cell(list, &arm, &list) ) return c3n;
    --*left;
    for (;;) {
      if ( c3n == u3r_cell(arm, &tag, &arg) ) return c3n;
      if ( tag != c3__name && tag != c3__dbug && tag != c3__bcts ) break;
      if ( c3n == u3r_cell(arg, 0, &arm) ) return c3n;
    }
    switch ( tag ) {
      case c3__bccl:
      case c3__bcwt:
      case c3__bccn:
        if ( c3n == _open_arm_kinds(arg, left) ) return c3n;
        break;
      case c3__base:
      case c3__leaf:
      case c3__bccb:
      case c3__bcmc:
      case c3__make:
      case c3__like: break;
      default: return c3n;
    }
  } while ( list );
  return c3y;
}

/* +switch checks the head of the typed example, while +choice checks
** the whole example. The last alternative supplies the default sample.
** https://engineering.purdue.edu/~milind/publications/pldi2019b/
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7966-L8021
*/
static c3_o
_open_alternatives(u3_noun tag, u3_noun list, u3_atom axe, c3_w* left,
                   _open_mold* out)
{
  c3_w budget = *left;
  if ( c3n == _open_arm_kinds(list, &budget) ) return c3n;
  u3_noun body, *end = &body;
  u3_atom slot = (tag == c3__bccn) ? u3qc_peg(axe, 2) : u3k(axe);
  u3_noun wing = u3nc(u3nc(c3y, slot), 0);
  u3_noun arm, rest;
  while ( *left && c3y == u3r_cell(list, &arm, &rest) ) {
    --*left;
    _open_mold alt;
    /* +switch and +choice inspect a typed example for each guard. */
    if ( c3n == _open_pair(arm, arm, axe, left, rest ? c3y : c3n, &alt) ) break;
    if ( !rest ) {
      *end = alt.relative;
      out->relative = body;
      out->sample = alt.sample;
      u3z(wing);
      return c3y;
    }
    u3_noun test = alt.sample;
    if ( tag == c3__bccn ) test = u3nt(c3__tsgl, u3nc(0, 2), test);
    u3_noun cond = u3nt(c3__fits, test, u3k(wing));
    u3_noun *yes, *no;
    *end = u3nt(c3__wtcl, cond, u3i_defcons(&yes, &no));
    *yes = alt.relative;
    end = no;
    list = rest;
  }
  *end = u3_nul;
  u3z(body); u3z(wing);
  return c3n;
}

static u3_noun
_open_home(u3_noun expr)
{
  return u3nt(c3__tsgr, u3nc(c3__wing, u3nc(u3nc(c3y, 7), 0)), expr);
}

static u3_noun
_open_noun_sample(void)
{
  u3_noun nil = u3nt(c3__rock, 0, 0);
  u3_noun gen = u3nq(c3__dttr, u3k(nil), u3k(nil), u3nt(c3__rock, 0, 1));
  return u3nt(c3__ktls, gen, nil);
}

/* +basal constructs the example. +basic checks the value at the input axis.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7695-L7719
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7915-L7953
*/
static c3_o
_open_base(u3_noun bas, u3_atom axe, c3_o typed, _open_mold* out)
{
  u3_noun sam, rel, aura;
  if ( c3y == u3r_p(bas, c3__atom, &aura) ) {
    if ( c3n == u3ud(aura) ) return c3n;
    u3_atom atom = 0;
    if ( aura == c3__da ) {
      /* +basal uses ~2000.1.1 as the date sample. */
      c3_d date[2] = {0, u3m_time_sec_in(946684800)};
      atom = u3i_chubs(2, date);
    }
    sam = u3nt(c3__sand, u3k(aura), atom);
    u3_noun wing = u3nc(u3nc(c3y, u3k(axe)), 0);
    u3_noun fetch = u3nc(0, u3k(axe));
    u3_noun path = u3nc(u3nc(u3nt(c3n, 0, u3nc(0, c3__ruth)), 0), 0);
    u3_noun check = u3nq(c3__wtpt, wing, u3k(fetch), u3nc(c3__zpzp, 0));
    u3_noun call = u3nq(c3__cnls, u3nc(c3__limb, c3__ruth),
                        u3nt(c3__sand, c3__ta, u3k(aura)), fetch);
    rel = u3nt(c3__ktls, u3k(sam), u3nq(c3__zppt, path, check, call));
  }
  else switch ( bas ) {
    case c3__noun:
      sam = _open_noun_sample();
      rel = u3nc(0, u3k(axe));
      break;
    case c3__cell: {
      u3_noun noun = _open_noun_sample();
      sam = u3nc(u3k(noun), noun);
      u3_noun wing = u3nc(u3nc(c3y, u3k(axe)), 0);
      u3_noun head = u3nc(c3__wing, u3nc(u3nc(c3y, 2), u3k(wing)));
      u3_noun tail = u3nc(c3__wing, u3nc(u3nc(c3y, 3), wing));
      rel = u3nt(c3__ktls, u3k(sam), u3nc(head, tail));
    } break;
    case c3__flag: {
      u3_noun nil = u3nt(c3__rock, 0, 0), fetch = u3nc(0, u3k(axe));
      sam = u3nt(c3__ktls, u3nt(c3__dtts, u3k(nil), u3k(nil)), u3k(nil));
      u3_noun yes = u3nt(c3__dtts, nil, u3k(fetch));
      u3_noun no = u3nt(c3__dtts, u3nt(c3__rock, 0, 1), fetch);
      rel = u3nq(c3__wtcl, yes, u3nt(c3__rock, 'f', 0),
                 u3nt(c3__wtgr, no, u3nt(c3__rock, 'f', 1)));
    } break;
    case c3__null:
      sam = u3nt(c3__rock, 'n', 0);
      rel = u3nt(c3__wtgr, u3nt(c3__dtts, u3nc(c3__bust, c3__noun), u3nc(0, u3k(axe))), u3k(sam));
      break;
    case c3__void:
      rel = u3nc(c3__zpzp, 0);
      sam = (c3y == typed) ? u3k(rel) : u3nt(c3__rock, 'n', 0);
      break;
    default: return c3n;
  }
  out->sample = sam;
  out->relative = rel;
  return c3y;
}

static c3_o
_open_pair(u3_noun src, u3_noun start, u3_atom axe, c3_w* left, c3_o typed, _open_mold* out)
{
  u3_noun at = start, tag, arg, q;
  for (;;) {
    if ( c3n == u3r_cell(at, &tag, &arg) ) return c3n;
    if ( tag != c3__name && tag != c3__dbug && tag != c3__bcts ) break;
    if ( c3n == u3r_cell(arg, 0, &at) ) return c3n;
  }

  switch ( tag ) {
    case c3__bcmc:
    case c3__like:
    case c3__make: {
      u3_weak gen = _open_reference(tag, arg);
      if ( gen == u3_none ) return c3n;
      out->sample = (c3y == typed)
        ? _open_home(u3nt(c3__tsgl, u3nc(c3__limb, 0), u3k(gen)))
        : u3nt(c3__tsgl, u3nc(0, 6), u3k(gen));
      out->relative = u3nq(c3__cncl, _open_home(gen), u3nc(0, u3k(axe)), 0);
    } break;
    case c3__bccb:
      out->relative = _open_home(u3k(arg));
      out->sample = (c3y == typed) ? u3k(out->relative) : u3nt(c3__rock, 'n', 0);
      break;
    case c3__leaf:
      if ( c3n == u3r_cell(arg, 0, &q) ) return c3n;
      out->sample = u3nc(c3__rock, u3k(arg));
      out->relative = u3nt(c3__wtgr,
        u3nt(c3__dtts, u3nc(0, u3k(axe)), u3nt(c3__rock, 0, u3k(q))),
        u3k(out->sample));
      break;
    case c3__base:
      if ( c3n == _open_base(arg, axe, typed, out) ) return c3n;
      break;
    case c3__bccn:
    case c3__bcwt:
      if ( c3y == typed || c3n == _open_alternatives(tag, arg, axe, left, out) ) return c3n;
      break;
    case c3__bccl:
      if ( c3n == _open_tuple(src, at, arg, axe, left, typed, out) ) return c3n;
      break;
    default: return c3n;
  }
  if ( tag != c3__bccl ) out->relative = _open_decorate(src, at, out->relative);

  u3_noun sample, relative, *s = &sample, *r = &relative;
  u3_noun group = src;
  for ( u3_noun n = start; n != at; n = u3t(u3t(n)) ) {
    u3_noun field = u3h(u3t(n));
    if ( c3n == typed && u3h(n) == c3__dbug ) s = _open_prefix(s, c3__dbug, field);
    if ( u3h(n) == c3__bcts ) {
      u3_noun *next = _open_prefix(s, c3__ktts, field);
      if ( c3y == typed ) {
        *s = _open_decorate(group, n, *s);
        group = u3t(u3t(n));
      }
      s = next;
      r = _open_prefix(r, c3__ktts, field);
    }
  }
  *s = (c3y == typed) ? _open_decorate(group, at, out->sample) : out->sample;
  *r = out->relative;
  out->sample = _open_spots(src, start, sample);
  out->relative = relative;
  return c3y;
}

static u3_weak
_open_gate(u3_noun src, u3_noun start)
{
  /* Bound traversal of tuple fields and union alternatives. */
  c3_w left = 64;
  _open_mold mold;
  if ( c3n == _open_pair(src, start, 6, &left, c3n, &mold) ) return u3_none;
  u3_noun sample = u3nt(c3__ktls, u3nc(c3__bust, c3__noun), mold.sample);
  u3_noun equal = u3nt(c3__dtts, u3nc(0, 14), u3nc(0, 2));
  return u3nt(c3__brcl, u3nc(c3__ktsg, sample),
              u3nt(c3__tsls, mold.relative, u3nt(c3__tsls, equal, u3nc(0, 6))));
}

/* +open invokes +factory in a fresh +ax door. An indirection with an
** empty default opens directly at home. +decorate restores the spots
** accumulated by +factory, starting with the innermost annotation.
** https://github.com/urbit/urbit/blob/5a187feded/pkg/arvo/sys/hoon.hoon#L7876-L7896
*/
static u3_weak
_open_factory(u3_noun spec)
{
  u3_noun at = spec, tag, arg, b;
  while ( c3y == u3r_pq(at, c3__dbug, 0, &b) ) at = b;
  if ( c3n == u3r_cell(at, &tag, &arg) ) return u3_none;
  switch ( tag ) {
    case c3__name:
    case c3__bcts:
    case c3__bccl:
    case c3__bccb:
    case c3__bccn:
    case c3__bcwt:
    case c3__base:
    case c3__leaf: return _open_gate(spec, at);
    default: {
      u3_weak pro = _open_reference(tag, arg);
      return pro == u3_none ? u3_none : _open_spots(spec, at, pro);
    }
  }
}

u3_noun
u3wfp_open(u3_noun cor)
{
  u3_noun gen, tag, arg, wing, gate, edits;
  if ( u3_none == (gen = u3r_at(u3x_sam, cor)) ||
       c3n == u3r_cell(gen, &tag, &arg) ) return u3_none;
  if ( tag == c3__ktcl ) return _open_factory(arg);
  if ( (tag != c3__cnsg && tag != c3__cntr) ||
       c3n == u3r_trel(arg, &wing, &gate, &edits) ) return u3_none;
  return tag == c3__cnsg ? _open_cnsg(wing, gate, edits)
                         : _open_cntr(wing, gate, edits);
}
