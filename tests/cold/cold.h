// Linux, 32-bit nouns, disposable offline replay only.
#include "zlib.h"
#include <sys/mman.h>
#include <sys/resource.h>
enum { page_bytes = 4096, cells_per_page = 256 };
typedef struct {
  // Followers point at the first page. Leaders carry the byte range.
  uint32_t offset;
  uint16_t length;
  uint8_t count, touched; // 1 for a day-one touch, 2 for a shaped block
} cold_page;
static cold_page *map;
static uint8_t *arena, *cell_bits, *atom_pages;
static size_t page_count;
static uint64_t epoch, mid_event;
static double start_wall, start_cpu, pack_wall, pack_cpu;
// Mode bits select atoms (1), shaped cell blocks (2) or deflated
// cell pages (4). Mode 8 provides ordinary snapshot fault handling.
static int mode, stage;
static volatile sig_atomic_t restored;
static z_stream zs;
static double now_sec(int clock) {
  struct timespec t;
  clock_gettime(clock, &t);
  return t.tv_sec + t.tv_nsec * 1e-9;
}
static long rss_kib(void) {
  FILE *f = fopen("/proc/self/smaps_rollup", "r");
  char line[256];
  long rss = 0;
  if (!f)
    abort();
  while (fgets(line, sizeof line, f))
    if (sscanf(line, "Rss: %ld kB", &rss) == 1)
      break;
  fclose(f);
  if (!rss)
    abort();
  return rss;
}
static uint8_t *page_at(size_t i) {
  return (uint8_t *)u3_Loom + i * page_bytes;
}
static int bit(uint8_t *m, size_t i) { return (m[i / 8] >> (i % 8)) & 1; }
static void mark(uint8_t *m, size_t i) { m[i / 8] |= 1u << (i % 8); }
static void *reserve(size_t n) {
  void *p =
      mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (p == MAP_FAILED)
    abort();
  return p;
}
// Walk only the initial core. Discard the classification after packing.
static void classify(void) {
  size_t slots = page_count * cells_per_page;
  cell_bits = reserve(slots / 8);
  atom_pages = reserve(page_count);
  uint8_t *seen = reserve(slots / 8);
  size_t cap = 16384, n = 0;
  u3_noun *pending = malloc(4 * cap);
  if (!pending)
    abort();
  pending[n++] = u3A->roc;
  while (n) {
    u3_noun x = pending[--n];
    if (c3y == u3a_is_cat(x))
      continue;
    size_t id = x & 0x3fffffff;
    if (id >= slots)
      abort();
    if (bit(seen, id))
      continue;
    mark(seen, id);
    if (c3y == u3a_is_cell(x)) {
      mark(cell_bits, id);
      if (n + 2 > cap) {
        cap *= 2;
        pending = realloc(pending, 4 * cap);
        if (!pending)
          abort();
      }
      u3a_cell *c = u3a_to_ptr(x);
      pending[n++] = c->tel;
      pending[n++] = c->hed;
    } else {
      u3a_atom *a = u3a_to_ptr(x);
      if (a->len_w >= 1024) {
        size_t last = (id * 16 + 12 + 4ULL * a->len_w - 1) / page_bytes;
        if (last >= page_count)
          abort();
        for (size_t j = id / 256; j <= last; j++)
          atom_pages[j] = 1;
      }
    }
  }
  free(pending);
  munmap(seen, slots / 8);
}
#include "cell-codec.h"

// One preallocated inflater for the single-threaded replay process.
static _Alignas(16) uint8_t scratch[65536], verify[65536];
static size_t used;
static void *zmem(void *ctx, unsigned n, unsigned size) {
  size_t len = (1ULL * n * size + 15) & ~15ULL;
  if (len > sizeof scratch - used)
    return NULL;
  void *p = scratch + used;
  used += len;
  return p;
}
static void zdrop(void *ctx, void *address) {}
static int unpack(uint8_t *out, uint32_t bytes, uint8_t *src, uint32_t len) {
  if (inflateReset(&zs) != Z_OK)
    return 0;
  zs.next_in = src;
  zs.avail_in = len;
  zs.next_out = out;
  zs.avail_out = bytes;
  return inflate(&zs, Z_FINISH) == Z_STREAM_END && !zs.avail_in &&
         !zs.avail_out;
}
int cold_active;
int cold_fault(void *address) {
  size_t i = ((uintptr_t)address - (uintptr_t)u3_Loom) / page_bytes;
  if (i >= page_count)
    return 0;
  cold_page *p = map + i;
  if (stage == 1 && !p->touched) {
    p->touched = 1;
    if (mprotect(page_at(i), page_bytes, PROT_READ | PROT_WRITE))
      _exit(80);
    return 1;
  }
  if (stage == 2 && p->count) {
    if (!p->length)
      i = p->offset;
    p = map + i;
    size_t size = page_bytes * p->count;
    if (mprotect(page_at(i), size, PROT_READ | PROT_WRITE))
      _exit(81);
    if (p->touched == 2) {
      if (!cell_decode(i, page_at(i), arena + p->offset, p->length))
        _exit(83);
    } else if (!unpack(page_at(i), size, arena + p->offset, p->length))
      _exit(82);
    unsigned count = p->count;
    for (unsigned k = 0; k < count; k++)
      map[i + k].count = 0;
    restored += count;
    return 1;
  }
  return 0;
}
static void cold_begin(uint64_t time, uint64_t event) {
  (void)event;
  if (!(u3C.wag_h & u3o_no_demand) || !(u3C.wag_h & u3o_yolo) ||
      sysconf(_SC_PAGESIZE) != 4096 || sizeof(u3_noun) != 4)
    abort();
  const char *value = getenv("COLD_MODE");
  if (strlen(value) != 1 || value[0] < '0' || value[0] > '8')
    abort();
  mode = value[0] - '0';
  if (mode < 0 || (mode > 5 && mode != 8))
    abort();
  epoch = time;
  if (mode == 8) {
    cold_active = stage = 1;
    return;
  }
  page_count = u3R->hat_p / 1024;
  if (!page_count || page_count > UINT32_MAX / page_bytes || u3R->hat_p % 1024)
    abort();
  map = reserve(page_count * sizeof(*map));
  classify();
  zs.zalloc = zmem;
  zs.zfree = zdrop;
  if (inflateInit(&zs) != Z_OK)
    abort();
  cold_active = stage = 1;
  if (mprotect(u3_Loom, page_count * page_bytes, PROT_NONE))
    abort();
}
static void cold_pack(uint64_t event) {
  mid_event = event;
  if (mode == 8) {
    stage = 2;
    start_wall = now_sec(CLOCK_MONOTONIC);
    start_cpu = now_sec(CLOCK_PROCESS_CPUTIME_ID);
    return;
  }
  long before = rss_kib();
  struct rusage pre, post;
  getrusage(RUSAGE_SELF, &pre);
  double w = now_sec(CLOCK_MONOTONIC), c = now_sec(CLOCK_PROCESS_CPUTIME_ID);
  if (mprotect(u3_Loom, page_count * page_bytes, PROT_READ | PROT_WRITE))
    abort();
  arena = reserve(page_count * page_bytes);
  size_t consumed = 0, written = 0, regions = 0, peak = 0, cell_input = 0,
         cell_output = 0;
  stage = 2;
  for (size_t i = 0; i < page_count;) {
    if (map[i].touched) {
      i++;
      continue;
    }
    size_t count = 1;
    int cell = 0;
    if ((mode & 1) && atom_pages[i]) {
      while (count < 16 && i + count < page_count && !map[i + count].touched &&
             atom_pages[i + count])
        count++;
    } else if ((mode & 6) && !atom_pages[i]) {
      int occupancy = 0;
      for (int j = 0; j < 32; j++)
        occupancy += __builtin_popcount(cell_bits[32 * i + j]);
      if (occupancy < 192) {
        i++;
        continue;
      }
      cell = 1;
    } else {
      i++;
      continue;
    }
    uint32_t bytes = page_bytes * count;
    uLongf len = bytes - 1;
    if (cell && (mode & 2)) {
      len = cell_encode(i, arena + written);
      if (!len) {
        i++;
        continue;
      }
      if (!cell_decode(i, verify, arena + written, len) ||
          memcmp(verify, page_at(i), bytes))
        abort();
      map[i].touched = 2;
    } else {
      int status = compress2(arena + written, &len, page_at(i), bytes, 1);
      if (status == Z_BUF_ERROR) {
        i += count;
        continue;
      }
      if (status != Z_OK || !unpack(verify, bytes, arena + written, len) ||
          memcmp(verify, page_at(i), bytes))
        abort();
    }
    if (cell) {
      cell_input += bytes;
      cell_output += len;
    }
    map[i].offset = written;
    map[i].count = count;
    map[i].length = len;
    for (size_t j = i + 1; j < i + count; j++) {
      map[j].count = 1;
      map[j].offset = i;
    }
    written += len;
    regions++;
    if (written > consumed && written - consumed > peak)
      peak = written - consumed;
    if (mprotect(page_at(i), bytes, PROT_NONE) ||
        madvise(page_at(i), bytes, MADV_DONTNEED))
      abort();
    consumed += bytes;
    i += count;
  }
  getrusage(RUSAGE_SELF, &post);
  fprintf(stderr, "COLDPEAK previous=%ld during=%ld\n", pre.ru_maxrss,
          post.ru_maxrss);
  munmap(cell_bits, page_count * 32);
  munmap(atom_pages, page_count);
  pack_wall = now_sec(CLOCK_MONOTONIC) - w;
  pack_cpu = now_sec(CLOCK_PROCESS_CPUTIME_ID) - c;
  fprintf(stderr, "COLDCELLS in=%zu out=%zu blocks=%zu cells=%zu\n", cell_input,
          cell_output, cell_blocks, cell_members);
  fprintf(stderr,
          "COLDPACK mode=%d event=%lu before=%ld after=%ld input=%zu "
          "output=%zu extra=%zu regions=%zu cpu=%.6f wall=%.6f\n",
          mode, event, before, rss_kib(), consumed, written, peak, regions,
          pack_cpu, pack_wall);
  start_wall = now_sec(CLOCK_MONOTONIC);
  start_cpu = now_sec(CLOCK_PROCESS_CPUTIME_ID);
}
static void cold_end(uint64_t event) {
  double wall = now_sec(CLOCK_MONOTONIC) - start_wall,
         cpu = now_sec(CLOCK_PROCESS_CPUTIME_ID) - start_cpu;
  struct rusage r;
  getrusage(RUSAGE_SELF, &r);
  fprintf(stderr,
          "COLDEND mode=%d event=%lu events=%lu rss=%ld peak=%ld pages=%d "
          "cpu=%.6f wall=%.6f mug=%u\n",
          mode, event, event - mid_event, rss_kib(), r.ru_maxrss, restored, cpu,
          wall, u3r_mug(u3A->roc));
  for (size_t i = 0; i < page_count; i++)
    if (map[i].count && !cold_fault(page_at(i)))
      abort();
  if (getenv("COLD_JAM")) {
    c3_d len;
    c3_y *buf;
    u3s_jam_xeno(u3A->roc, &len, &buf);
    FILE *f = fopen(getenv("COLD_JAM"), "wx");
    if (!f || fwrite(buf, 1, len, f) != len || fclose(f))
      abort();
  }
  _exit(0);
}
