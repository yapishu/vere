// Linux, single-threaded play on disposable checkpoint copies only.
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <time.h>

static size_t image_bytes(void) {
  return (size_t)u3P.img_u.pgs_w << (u3a_page + u3a_word_bytes_shift);
}

static double demand_time(clockid_t clock) {
  struct timespec t;
  if (clock_gettime(clock, &t))
    abort();
  return t.tv_sec + t.tv_nsec / 1e9;
}

// An untouched view of the file keeps private COW pages out of this count.
static size_t cached_kib(void) {
  size_t len = image_bytes(), pages = len / 4096, count = 0;
  void *view = mmap(NULL, len, PROT_NONE, MAP_PRIVATE, u3P.img_u.fid_i, 0);
  unsigned char *vec = malloc(pages);
  if (!vec || view == MAP_FAILED || mincore(view, len, vec))
    abort();
  for (size_t i = 0; i < pages; ++i)
    count += vec[i] & 1;
  free(vec);
  if (munmap(view, len))
    abort();
  return 4 * count;
}

static void demand_sample(const char *phase, uint64_t event) {
  struct rusage r;
  double wall = demand_time(CLOCK_MONOTONIC);
  double cpu = demand_time(CLOCK_PROCESS_CPUTIME_ID);
  if (getrusage(RUSAGE_SELF, &r))
    abort();
  uintptr_t lo = (uintptr_t)u3_Loom, hi = lo + image_bytes();
  size_t rss = 0, anon = 0, image = 0, cow = 0;
  char line[1024];
  int inside = 0;
  FILE *f = fopen("/proc/self/smaps", "r");
  if (!f)
    abort();
  while (fgets(line, sizeof(line), f)) {
    size_t a, b, k;
    if (sscanf(line, "%zx-%zx", &a, &b) == 2)
      inside = a >= lo && b <= hi;
    else if (sscanf(line, "Rss: %zu", &k) == 1) {
      rss += k;
      if (inside)
        image += k;
    } else if (sscanf(line, "Anonymous: %zu", &k) == 1) {
      anon += k;
      if (inside)
        cow += k;
    }
  }
  if (ferror(f) || fclose(f) || !rss)
    abort();
  fprintf(stderr,
          "DEMAND %s %lu %.6f %.6f %zu %zu %zu %zu %zu %zu %ld %ld %ld %ld\n",
          phase, event, wall, cpu, rss, anon, image, cow, image_bytes() / 1024,
          cached_kib(), r.ru_maxrss, r.ru_minflt, r.ru_majflt, r.ru_inblock);
}

enum {
  keep = 0,
  drop_rss = 1,
  drop_cache = 2,
  trim_cold = 3,
  pack_only = 4,
  pack_drop = 6,
  reset_only = 7,
  meld_only = 8,
  meld_drop = 10
};
static int demand_mode;

static int demand_dirty(size_t i) {
  return (u3P.dit_d[i / 64] >> (i % 64)) & 1;
}

// Clear only clean translations after boot. Leave the kernel's cache warm.
// The normal replay faults its working set back into this mapping.
static void demand_start(uint64_t event) {
  const char *value = getenv("DEMAND_MODE");
  if (!value || strlen(value) != strspn(value, "0123456789") || !*value ||
      strlen(value) > 2 || sysconf(_SC_PAGESIZE) != 4096 || !image_bytes() ||
      (u3C.wag_h & (u3o_no_demand | u3o_dryrun | u3o_swap)))
    abort();
  demand_mode = atoi(value);
  if (demand_mode > meld_drop || demand_mode == 5 || demand_mode == 9)
    abort();
  demand_sample("start", event);
  if (demand_mode != trim_cold && demand_mode != reset_only)
    return;
  double start = demand_time(CLOCK_MONOTONIC);
  size_t bytes = image_bytes() / u3P.img_u.pgs_w, runs = 0;
  for (size_t i = 0; i < u3P.img_u.pgs_w;) {
    if (demand_dirty(i)) {
      ++i;
      continue;
    }
    size_t first = i++;
    while (i < u3P.img_u.pgs_w && !demand_dirty(i))
      ++i;
    if (madvise((char *)u3_Loom + first * bytes, (i - first) * bytes,
                MADV_DONTNEED))
      abort();
    ++runs;
  }
  fprintf(stderr, "RESET %zu %.6f\n", runs,
          demand_time(CLOCK_MONOTONIC) - start);
  demand_sample("reset", event);
}

// Advise only ranges of at least 128 KiB with no present or swapped
// page after warmup. Inspect the mappings before save remaps dirty pages.
static void demand_cold(void) {
  size_t n = image_bytes() / 4096;
  uint64_t *entries = malloc(n * sizeof(*entries));
  int fd = open("/proc/self/pagemap", O_RDONLY);
  if (!entries || fd < 0 ||
      pread(fd, entries, n * 8, ((uintptr_t)u3_Loom / 4096) * 8) !=
          (ssize_t)(n * 8) ||
      close(fd))
    abort();
  size_t count = 0, runs = 0;
  for (size_t i = 0; i < n;) {
    if (entries[i] >> 62) {
      ++i;
      continue;
    }
    size_t first = i++;
    while (i < n && !(entries[i] >> 62))
      ++i;
    if (i - first < 32)
      continue;
    if (posix_fadvise(u3P.img_u.fid_i, first * 4096, (i - first) * 4096,
                      POSIX_FADV_DONTNEED))
      abort();
    ++runs;
    count += i - first;
  }
  free(entries);
  fprintf(stderr, "COLD %zu %zu\n", runs, count * 4);
}

static void demand_boundary(uint64_t event) {
  int mode = demand_mode;
  demand_sample("before", event);
  double start = demand_time(CLOCK_MONOTONIC);
  if (mode == trim_cold)
    demand_cold();
  if (mode == pack_only || mode == pack_drop)
    u3m_pack();
  if (mode == meld_only || mode == meld_drop)
    u3_meld_all(stderr, u3_melt_memo);
  double compact = demand_time(CLOCK_MONOTONIC);
  u3m_save();
  double saved = demand_time(CLOCK_MONOTONIC);
  demand_sample("saved", event);
  // Only pages already clean and mapped from the saved image are eligible.
  if (!image_bytes())
    abort();
  for (size_t i = 0; i < u3P.img_u.pgs_w; ++i)
    if (demand_dirty(i))
      abort();
  double begin = demand_time(CLOCK_MONOTONIC);
  int evict = mode == drop_cache || mode == pack_drop || mode == meld_drop;
  if ((mode == drop_rss || evict) &&
      madvise(u3_Loom, image_bytes(), MADV_DONTNEED))
    abort();
  if (evict &&
      posix_fadvise(u3P.img_u.fid_i, 0, image_bytes(), POSIX_FADV_DONTNEED))
    abort();
  double done = demand_time(CLOCK_MONOTONIC);
  fprintf(stderr, "ACTION %d %.6f %.6f %.6f\n", mode, compact - start,
          saved - compact, done - begin);
  demand_sample("after", event);
}

static void demand_end(uint64_t event) {
  demand_sample("finish", event);
  if (getenv("DEMAND_JAM")) {
    c3_d len;
    c3_y *buf;
    u3s_jam_xeno(u3A->roc, &len, &buf);
    FILE *out = fopen(getenv("DEMAND_JAM"), "wx");
    if (!out || fwrite(buf, 1, len, out) != len || fclose(out))
      abort();
    free(buf);
  }
}
