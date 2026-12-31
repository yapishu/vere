// Offline layout model for the 32-bit noun replay probe.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>
using namespace std;

struct Node {
  uint32_t access, refs;
  int32_t child[2]; // postorder cell IDs, -1 for an opaque atom
};
static_assert(sizeof(Node) == 16);
constexpr int cap = 31;
struct Row {
  int size;
  int64_t visits, cost[cap + 1]; // cost[0] closes the block here
};
struct Decision {
  uint8_t best, left[cap + 1];
};

static int bytes(int k, bool palloc) {
  if (k == 1)
    return 16;
  int b = (16 + 4 * (k + 1) + 15) & ~15;
  return palloc ? 1 << (32 - __builtin_clz(b - 1)) : b;
}

int main(int argc, char **argv) {
  if (argc != 5) {
    fprintf(stderr, "usage: blocks graph access-mask palloc twice-lambda\n");
    return 1;
  }
  FILE *fp = fopen(argv[1], "rb");
  if (!fp)
    return 1;
  fseek(fp, 0, SEEK_END);
  long len = ftell(fp);
  assert(len > 0 && len % sizeof(Node) == 0 && len / sizeof(Node) < (1u << 30));
  rewind(fp);
  int n = len / sizeof(Node);
  vector<Node> g(n);
  if (fread(g.data(), sizeof(Node), n, fp) != (size_t)n)
    return 1;
  fclose(fp);
  int mask = atoi(argv[2]), palloc = atoi(argv[3]), penalty = atoi(argv[4]);
  assert(mask >= 0 && mask <= 15 && penalty >= 0 && penalty <= 16);
  auto selected = [&](int i) { return i >= 0 && !(g[i].access & mask); };
  auto inner = [&](int i) { return selected(i) && g[i].refs == 1; };
  vector<Decision> path(n);
  vector<unique_ptr<Row>> live(n);
  const Row empty{};
  int64_t count = 0;
  for (int i = 0; i < n; i++) {
    const auto &v = g[i];
    assert(v.refs);
    for (int y : v.child)
      assert(y >= -1 && y < i);
    if (!selected(i))
      continue;
    count++;
    // A row has only one possible consumer. Shared nodes always start a block.
    auto take = [&](int y) -> unique_ptr<Row> {
      if (!inner(y))
        return {};
      assert(live[y]);
      return move(live[y]);
    };
    auto a = take(v.child[0]), b = take(v.child[1]);
    const auto &l = a ? *a : empty, &r = b ? *b : empty;
    Row row{};
    row.size = min(cap, 1 + l.size + r.size);
    row.visits = 1 + l.visits + r.visits;
    fill_n(row.cost, row.size + 1, INT64_MAX);
    for (int h = 0; h <= min(cap - 1, l.size); h++) {
      for (int t = 0; t <= min(cap - 1 - h, r.size); t++) {
        int k = h + t + 1;
        auto z = l.cost[h] + r.cost[t];
        if (z < row.cost[k]) {
          row.cost[k] = z;
          path[i].left[k] = h;
        }
      }
    }
    for (int k = 1; k <= row.size; k++) {
      auto z = row.cost[k] + 2 * bytes(k, palloc) + penalty * row.visits;
      if (z < row.cost[0]) {
        row.cost[0] = z;
        path[i].best = k;
      }
    }
    if (inner(i)) {
      if (!a)
        a = b ? move(b) : make_unique<Row>();
      *a = row;
      live[i] = move(a);
    }
  }
  live.clear();
  live.shrink_to_fit();

  // Encode and check each block in a scratch buffer. IDs stand in for pointers.
  vector<bool> inside(n);
  int64_t total = 0, blocks = 0, hot = 0, touched = 0, lost = 0, decoded = 0;
  for (int i = n - 1; i >= 0; i--) {
    if (!selected(i) || inside[i])
      continue;
    int k = path[i].best;
    int ids[63] = {i}, sizes[63] = {k}, slots[32];
    uint64_t shape = 0;
    int used = 0, end = 1;
    bool hit = false;
    for (int j = 0; j < end; j++) {
      int id = ids[j], s = sizes[j];
      if (!s) {
        slots[used++] = id;
        continue;
      }
      assert(s <= cap && selected(id) && !inside[id]);
      inside[id] = true;
      decoded++;
      if (g[id].access & 4) {
        hot++;
        hit = true;
      }
      shape |= 1ULL << j;
      int left = path[id].left[s];
      for (int side = 0; side < 2; side++) {
        int y = g[id].child[side], part = side ? s - 1 - left : left;
        assert(end < 63 && part >= 0 && (!part || inner(y)));
        ids[end] = y;
        sizes[end++] = part;
      }
    }
    assert(end == 2 * k + 1 && used == k + 1);
    for (int j = 0; j < end; j++)
      if (sizes[j]) {
        int rank = __builtin_popcountll(shape & ((1ULL << j) - 1));
        for (int side = 0; side < 2; side++) {
          int p = 2 * rank + 1 + side;
          int pos = p - __builtin_popcountll(shape & ((1ULL << p) - 1));
          int value = ((shape >> p) & 1) ? ids[p] : slots[pos];
          assert(value == g[ids[j]].child[side]);
        }
      }
    int cost = bytes(k, palloc);
    total += cost;
    blocks++;
    if (hit && cost < 16 * k) {
      lost += 16 * k - cost;
      touched++;
    }
  }
  assert(decoded == count);
  printf("cells=%ld blocks=%ld plain=%ld packed=%ld saving=%ld day2_cells=%ld "
         "day2_smaller_blocks=%ld expansion=%ld\n",
         count, blocks, 16 * count, total, 16 * count - total, hot, touched,
         lost);
}
