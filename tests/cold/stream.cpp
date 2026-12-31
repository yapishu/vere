// Stream the postorder graph from the replay probe. Depth and pending decisions
// bound scratch space. One additional bit per cell records emitted blocks.
// A forced cut starts a new component and can change the cost optimum.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
using namespace std;

struct Node {
  uint32_t access, refs;
  int32_t child[2];
};
constexpr int cap = 31;
struct Row {
  int size;
  int64_t visits, cost[cap + 1];
}; // cost[0]: close the block here
struct Done {
  int32_t id;
  uint32_t sub;
  uint8_t best, left[cap + 1];
}; // finished cell, postorder
struct Frame {
  int32_t id;
  int8_t next;
  int8_t has;
};

static int bytes(int k, bool palloc) {
  if (k == 1)
    return 16;
  int b = (16 + 4 * (k + 1) + 15) & ~15;
  return palloc ? 1 << (32 - __builtin_clz(b - 1)) : b;
}

int main(int argc, char **argv) {
  if (argc < 5) {
    fprintf(stderr, "usage: stream graph access-mask palloc twice-lambda "
                    "[limit] [depth]\n");
    return 1;
  }
  int fd = open(argv[1], O_RDONLY);
  struct stat st;
  if (fd < 0 || fstat(fd, &st))
    return 1;
  if (st.st_size <= 0 || st.st_size % sizeof(Node) ||
      st.st_size / sizeof(Node) >= (1u << 30))
    return 1;
  int n = st.st_size / sizeof(Node);
  const Node *g =
      (const Node *)mmap(0, st.st_size, PROT_READ, MAP_SHARED, fd, 0);
  close(fd);
  if (g == MAP_FAILED)
    return 1;
  const int mask = atoi(argv[2]), penalty = atoi(argv[4]);
  const bool palloc = atoi(argv[3]);
  const size_t LIMIT = argc > 5 ? atol(argv[5]) : 16384,
               DEPTH = argc > 6 ? atol(argv[6]) : 4096;
  if (!LIMIT || !DEPTH || LIMIT > (1ul << 30) || DEPTH > (1ul << 30) ||
      mask < 0 || mask > 15 || penalty < 0 || penalty > 16)
    return 1;
  for (int i = 0; i < n; i++) {
    if (!g[i].refs)
      return 1;
    for (int y : g[i].child)
      if (y < -1 || y >= i)
        return 1;
  }
  // LIMIT is the target for early emission. Bound pending decisions and
  // frames together even when no completed subtree reaches 256 cells.
  const size_t budget = std::max(DEPTH, 4 * LIMIT);
  auto selected = [&](int i) { return i >= 0 && !(g[i].access & mask); };
  vector<bool> inside(
      n); // one bit a cell; a forwarding mark does this job in the loom
  vector<Done> done;
  vector<Frame> stack;
  vector<Row> rows;
  size_t peak = 0;
  int64_t total = 0, count = 0, nblocks = 0, hot = 0, touched = 0, lost = 0,
          forced = 0, hops = 0;
  auto inner = [&](int i) { return selected(i) && g[i].refs == 1; };

  // Write the blocks of the finished subtree whose root is done[at]; check that
  // each one decodes.
  vector<pair<uint32_t, int>> todo;
  auto measure = [&]() {
    peak = max(peak, done.capacity() * sizeof(Done) +
                         rows.capacity() * sizeof(Row) +
                         stack.capacity() * sizeof(Frame) +
                         todo.capacity() * sizeof(todo[0]));
  };
  auto emit = [&](uint32_t at) {
    todo.push_back({at, 1});
    while (!todo.empty()) {
      measure();
      auto [root, depth] = todo.back();
      todo.pop_back();
      struct Item {
        int32_t id;
        int32_t at;
        int size;
      } q[2 * cap + 1];
      int32_t slots[cap + 1];
      int used = 0, end = 1, k = done[root].best;
      uint64_t shape = 0;
      bool hit = false;
      q[0] = {done[root].id, (int32_t)root, k};
      for (int j = 0; j < end; j++) {
        if (!q[j].size) {
          slots[used++] = q[j].id;
          if (q[j].at >= 0)
            todo.push_back({(uint32_t)q[j].at, depth + 1});
          continue;
        }
        const Done &d = done[q[j].at];
        assert(!inside[d.id]);
        inside[d.id] = true;
        count++;
        hops += depth;
        if (g[d.id].access & 4) {
          hot++;
          hit = true;
        }
        shape |= 1ull << j;
        int part[2] = {d.left[q[j].size], q[j].size - 1 - d.left[q[j].size]};
        // children sit just before their parent: right subtree last, left
        // subtree before it
        int32_t pos[2] = {-1, -1};
        int32_t p = q[j].at - 1;
        for (int s = 1; s >= 0; s--) {
          int y = g[d.id].child[s];
          if (p >= 0 && inner(y) && done[p].id == y) {
            pos[s] = p;
            p -= done[p].sub;
          }
        }
        for (int s = 0; s < 2; s++) {
          assert(!part[s] || pos[s] >= 0);
          q[end++] = {g[d.id].child[s], pos[s], part[s]};
        }
      }
      assert(end == 2 * k + 1 && used == k + 1);
      for (int j = 0; j < end; j++)
        if (q[j].size) {
          int rank = __builtin_popcountll(shape & ((1ull << j) - 1));
          for (int s = 0; s < 2; s++) {
            int p = 2 * rank + 1 + s;
            int v = (shape >> p) & 1
                        ? q[p].id
                        : slots[p - __builtin_popcountll(shape &
                                                         ((1ull << p) - 1))];
            assert(v == g[q[j].id].child[s]);
          }
        }
      int c = bytes(k, palloc);
      total += c;
      nblocks++;
      if (hit && c < 16 * k) {
        lost += 16 * k - c;
        touched++;
      }
    }
  };

  for (int top = n - 1; top >= 0;
       top--) { // parents have higher IDs, so an unpacked cell is a root
    if (!selected(top) || inside[top])
      continue;
    stack.push_back({top, 0, 0});
    while (!stack.empty()) {
      Frame &f = stack.back();
      const Node &v = g[f.id];
      if (f.next < 2) {
        int s = f.next++, y = v.child[s];
        if (inner(y) && !inside[y]) {
          // Each open frame still needs one decision when unwinding.
          // Leave room even for a chain of tiny completed left subtrees.
          if (stack.size() < DEPTH && stack.size() + done.size() < budget) {
            f.has |= 1 << s;
            stack.push_back({y, 0, 0});
          } else
            forced++; // Defer y to the reverse scan.
        }
        continue;
      }
      static const Row empty{};
      const int has = f.has, id = f.id;
      size_t top_ = rows.size();
      const Row &r = has & 2 ? rows[top_ - 1] : empty,
                &l = has & 1 ? rows[top_ - 1 - !!(has & 2)] : empty;
      Row row{};
      Done d{};
      d.id = id;
      d.sub = 1;
      if (has & 2)
        d.sub += done.back().sub;
      if (has & 1)
        d.sub += done[done.size() - 1 - (has & 2 ? done.back().sub : 0)].sub;
      row.size = min(cap, 1 + l.size + r.size);
      row.visits = 1 + l.visits + r.visits;
      fill_n(row.cost, row.size + 1, INT64_MAX);
      for (int h = 0; h <= min(cap - 1, l.size); h++)
        for (int t = 0; t <= min(cap - 1 - h, r.size); t++) {
          int64_t z = l.cost[h] + r.cost[t];
          int k = h + t + 1;
          if (z < row.cost[k]) {
            row.cost[k] = z;
            d.left[k] = h;
          }
        }
      for (int k = 1; k <= row.size; k++) {
        int64_t z = row.cost[k] + 2 * bytes(k, palloc) + penalty * row.visits;
        if (z < row.cost[0]) {
          row.cost[0] = z;
          d.best = k;
        }
      }
      rows.resize(top_ - !!(has & 1) - !!(has & 2));
      done.push_back(d);
      stack.pop_back();
      assert(done.size() + stack.size() <= budget);
      measure();
      if (stack.empty()) {
        emit(done.size() - 1);
        done.clear();
      } else if (done.size() > LIMIT &&
                 d.sub >= 256) { // commit this subtree now and forget it
        emit(done.size() - 1);
        done.resize(done.size() - d.sub);
        forced++;
        stack.back().has &= ~(1 << (stack.back().next - 1));
      } else {
        rows.push_back(row);
        measure();
      }
    }
    assert(rows.empty() && done.empty());
  }
  int64_t want = 0;
  for (int i = 0; i < n; i++)
    want += selected(i);
  assert(count == want);
  printf("cells=%ld blocks=%ld plain=%ld packed=%ld saving=%ld day2_cells=%ld "
         "day2_smaller_blocks=%ld expansion=%ld\n",
         count, nblocks, 16 * count, total, 16 * count - total, hot, touched,
         lost);
  fprintf(stderr,
          "scratch=%zu bytes, marks=%zu bytes, forced cuts=%ld, average blocks "
          "per lookup=%.3f\n",
          peak, inside.capacity() / 8, forced,
          count ? double(hops) / count : 0.0);
  munmap((void *)g, st.st_size);
}
