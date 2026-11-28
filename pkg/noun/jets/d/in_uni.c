/// @file

#include "jets/k.h"
#include "jets/q.h"
#include "jets/w.h"

#include "tree_merge.h"

// +uni splits and merges treap roots. Carry the two children until a root
// belongs to the result. A nonzero tree is the original, unchanged node.
// See Blelloch and Reid-Miller, https://www.cs.cmu.edu/~scandal/papers/treaps-spaa98.pdf
typedef struct {
  u3_noun tree, key, left, right;
  c3_h    mug, rank;
} _uni_node;

static _uni_node
_uni_node_read(u3_noun tree)
{
  _uni_node node = { .tree = tree };
  u3x_trel(tree, &node.key, &node.left, &node.right);
  node.mug = u3r_mug(node.key);
  node.rank = u3r_mug_word(node.mug);
  return node;
}

static u3_noun
_uni_node_take(_uni_node node)
{
  return node.tree ? u3k(node.tree)
                   : u3nt(u3k(node.key), u3k(node.left), u3k(node.right));
}

static void
_uni_set(_uni_node* node, u3_noun* child, u3_noun value)
{
  if ( *child != value ) {
    *child = value;
    node->tree = 0;
  }
}

typedef enum {
  _equal_left, _equal_right, _split_left, _split_right, _release
} _uni_step;

typedef struct {
  _uni_node root;
  u3_noun rest;  // other equal root, or the branch remaining after a split
  u3_noun sub;   // owned while a second union runs
  _uni_step step;
} _uni_frame;

static u3_noun
_in_uni(u3_noun tree, u3_noun other)
{
  u3a_pile pile;
  u3a_pile_prep(&pile, sizeof(_uni_frame), __alignof__(_uni_frame));
  // Keep short paths local and spill deeper continuations onto the road.
  _uni_frame local[16];
  size_t depth = 0;
  _uni_node a, b;
  _uni_frame* frame;
  u3_noun pro;
  c3_i tie;

  enter:
  if ( !tree || !other ) {
    pro = u3k(tree ? tree : other);
    goto done;
  }
  b = _uni_node_read(other);

  merge:
  if ( !tree ) {
    pro = _uni_node_take(b);
    goto done;
  }
  if ( tree == b.tree ) {
    // Recursive self-union checks every nonempty node it visits.
    u3q_tree_check(tree, 0);
    pro = u3k(tree);
    goto done;
  }
  a = _uni_node_read(tree);
  // Equal mugs imply equal ranks. One read-only +dor comparison resolves both.
  tie = a.rank == b.rank && a.key != b.key ? u3r_dor_cmp(a.key, b.key) : 0;
  frame = depth < c3_array_len(local) ? &local[depth] : u3a_push(&pile);
  ++depth;
  if ( a.rank == b.rank && !tie ) {
    frame->root = b;
    frame->rest = tree;
    frame->step = _equal_left;
    tree = a.left;
    other = b.left;
    goto enter;
  }
  if ( a.rank > b.rank || tie > 0 ) {
    _uni_node tmp = a; a = b; b = tmp;
    tie = -tie;
  }
  frame->root = a;
  if ( b.mug < a.mug || (b.mug == a.mug && tie > 0) ) {
    frame->rest = b.right;
    _uni_set(&b, &b.right, 0);
    frame->step = _split_left;
    tree = a.left;
  }
  else {
    frame->rest = b.left;
    _uni_set(&b, &b.left, 0);
    frame->step = _split_right;
    tree = a.right;
  }
  goto merge;

  done:
  // pro owns the result of the descent. Resume the innermost pending merge.
  while ( depth ) {
    frame = depth <= c3_array_len(local) ? &local[depth - 1] : u3a_peek(&pile);
    switch ( frame->step ) {
      case _equal_left:
        frame->sub = pro;
        frame->step = _equal_right;
        tree = u3t(u3t(frame->rest));
        other = frame->root.right;
        goto enter;

      case _equal_right: {
        b = frame->root;
        u3_noun branches = u3t(frame->rest);
        u3_noun left = frame->sub;
        if ( b.tree && b.left == left && b.right == pro ) {
          u3z(left); u3z(pro); pro = u3k(b.tree);
        }
        else if ( u3h(branches) == left && u3t(branches) == pro ) {
          u3z(left); u3z(pro); pro = u3k(frame->rest);
        }
        else pro = u3nt(u3k(b.key), left, pro);
      } break;

      case _split_left:
      case _split_right: {
        b = frame->root;
        u3_noun* child = frame->step == _split_left ? &b.left : &b.right;
        _uni_set(&b, child, pro);
        if ( frame->rest ) {
          tree = frame->rest;
          frame->sub = pro;
          frame->step = _release;
          goto merge;
        }
        u3_noun sub = pro;
        pro = _uni_node_take(b);
        u3z(sub);
      } break;

      case _release: u3z(frame->sub); break;
    }
    if ( --depth >= c3_array_len(local) ) u3a_drop(&pile);
  }
  u3a_pile_done(&pile);
  return pro;
}

u3_noun
u3kdi_uni(u3_noun a,
          u3_noun b)
{
  u3_noun c = u3qdi_uni(a, b);
  u3z(a); u3z(b);
  return c;
}

u3_noun
u3qdi_uni(u3_noun a,
          u3_noun b)
{
  if ( c3y == u3r_sing(a, b) ) {
    return u3k(a);
  }
  else {
    return _in_uni(a, b);
  }
}

u3_noun
u3wdi_uni(u3_noun cor)
{
  u3_noun a, b;
  u3x_mean(cor, {u3x_sam, &b}, {u3x_con_sam, &a});
  return u3qdi_uni(a, b);
}

