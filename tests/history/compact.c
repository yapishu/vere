// From compact.c in heap-as-history.zip. Offline test on trusted dumps only.
// Input and output are private, native-endian, 32-bit noun histories.
// Compact an append-only noun history in two straight passes, using one bit of memory
// per 4-byte word. Record format from tests/ordered/history.h: a cell is [head tail
// tag|mug], an atom is [words length mug]. A reference with the high bit set is the
// index of a record's last word. Children always come first.
//   compact pack  <log> <roots> <keep> <out> <outroots> keep the newest <keep> versions
//   compact check <log> <roots> <keep> <out> <outroots> compare every kept version,
//   every atom
#define _GNU_SOURCE
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
typedef uint32_t w;
typedef uint64_t d;
#define BIT 0x80000000u
#define IDX(r) ((r) & 0x7fffffffu)
#define CH (1u << 20) /* words per chunk: 4 MB */
typedef struct {
  w root, top;
} ver;
static void die(const char *m)
{
  perror(m);
  exit(1);
}
static void need(int ok, const char *m)
{
  if (!ok) {
    fprintf(stderr, "bad history: %s\n", m);
    exit(2);
  }
}
static double now(void)
{
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + t.tv_nsec * 1e-9;
}
static void rd(int f, void *b, size_t n, off_t o)
{
  char *p = b;
  while (n) {
    ssize_t r = pread(f, p, n, o);
    if (r <= 0)
      die("read");
    p += r;
    n -= r;
    o += r;
  }
}
static void wr(int f, const void *b, size_t n)
{
  const char *p = b;
  while (n) {
    ssize_t r = write(f, p, n);
    if (r <= 0)
      die("write");
    p += r;
    n -= r;
  }
}
static void pw(int f, const void *b, size_t n, off_t o)
{
  const char *p = b;
  while (n) {
    ssize_t r = pwrite(f, p, n, o);
    if (r <= 0)
      die("write");
    p += r;
    n -= r;
    o += r;
  }
}
static ver *roots(const char *p, w *n)
{
  int f = open(p, O_RDONLY);
  struct stat s;
  if (f < 0 || fstat(f, &s))
    die(p);
  need(s.st_size > 0 && !(s.st_size % sizeof(ver)) &&
           (d)s.st_size / sizeof(ver) <= UINT32_MAX,
       "version count");
  ver *v = malloc(s.st_size);
  need(v != NULL, "version array");
  rd(f, v, s.st_size, 0);
  close(f);
  *n = s.st_size / sizeof(ver);
  w prev = 0;
  for (w i = 0; i < *n; i++) {
    need(prev <= v[i].top && v[i].top <= BIT, "version order");
    need(!(v[i].root & BIT) || IDX(v[i].root) < v[i].top, "version root");
    prev = v[i].top;
  }
  return v;
}
static d *bm;
static w *rank_;
static inline int get(w i)
{
  return bm[i >> 6] >> (i & 63) & 1;
}
static inline void set(w i)
{
  bm[i >> 6] |= 1ull << (i & 63);
}
static void setrange(w a, w b)
{
  while (a < b) {
    if (!(a & 63) && b - a >= 64) {
      bm[a >> 6] = ~0ull;
      a += 64;
    } else
      set(a++);
  }
}
static inline w moved(w r)
{
  if (!(r & BIT))
    return r;
  w i = IDX(r), b = i >> 9;
  w n = rank_[b];
  for (w k = b << 3; k < (i >> 6); k++)
    n += __builtin_popcountll(bm[k]);
  d m = bm[i >> 6] & (~0ull >> (63 - (i & 63)));
  return BIT | (n + __builtin_popcountll(m) - 1);
}
static int pack(char **a)
{
  w nv;
  ver *v = roots(a[3], &nv);
  w keep = atoi(a[4]);
  need(keep > 0 && keep <= nv, "keep count");
  w first = nv - keep;
  int f = open(a[2], O_RDONLY);
  if (f < 0)
    die(a[2]);
  w top = v[nv - 1].top;
  need(top <= BIT, "arena size");
  struct stat s;
  if (fstat(f, &s))
    die("fstat");
  need((d)s.st_size >= (d)top * 4, "short file");
  double t0 = now();
  bm = calloc(((d)top + 63) / 64 + 1, 8);
  rank_ = malloc(((d)top / 512 + 2) * 4);
  for (w i = first; i < nv; i++)
    if (v[i].root & BIT) {
      need(v[i].top <= top && IDX(v[i].root) < v[i].top, "root past its version");
      set(IDX(v[i].root));
    }
  // Visit parents before children. Every reference to a live record
  // marks its last word before the scan arrives there.
  w *buf = malloc((d)2 * CH * 4);
  need(bm && rank_ && buf, "packing memory");
  w lo = top;
  d recs = 0, liver = 0;
  w at = top;
#define LOAD(need_lo) /* make [need_lo,at) available */                                \
  if (need_lo < lo) {                                                                  \
    w nl = need_lo > CH ? ((need_lo) & ~(CH - 1)) : 0;                                 \
    w cnt = at - nl;                                                                   \
    if (cnt > cap) {                                                                   \
      cap = cnt;                                                                       \
      buf = realloc(buf, (d)cap * 4);                                                  \
      need(buf != NULL, "window");                                                     \
    }                                                                                  \
    w keepw = at - lo;                                                                 \
    memmove(buf + (lo - nl), buf, (d)keepw * 4);                                       \
    rd(f, buf, (d)(lo - nl) * 4, (off_t)nl * 4);                                       \
    posix_fadvise(f, (off_t)lo * 4, 0, POSIX_FADV_DONTNEED);                           \
    lo = nl;                                                                           \
  }
  w cap = 2 * CH;
  while (at) {
    if (at < lo)
      lo = at; /* a long atom can reach below the loaded chunk */
    need(at >= 3, "stray words");
    LOAD((at - 3));
    w *e = buf + (at - 1 - lo);
    w len = (*e & BIT) ? 3 : 0;
    if (!len) {
      need(e[-1] && e[-1] <= at - 2, "atom length");
      len = 2 + e[-1];
    }
    recs++;
    if (get(at - 1)) {
      liver++;
      w st = at - len;
      if (*e & BIT) {
        for (int k = 1; k <= 2; k++)
          if (e[-k] & BIT) {
            need(IDX(e[-k]) < st, "newer child");
            set(IDX(e[-k]));
          }
      }
      setrange(st, at);
    }
    at -= len;
  }
  w n = 0;
  for (d b = 0; b <= (d)top / 512; b++) {
    rank_[b] = n;
    for (d k = b * 8; k < b * 8 + 8 && k < ((d)top + 63) / 64; k++)
      n += __builtin_popcountll(bm[k]);
  }
  double t1 = now();
  // Copy the marked records in reverse order. Count marked words up
  // to each reference to determine its new offset.
  int o = open(a[5], O_RDWR | O_CREAT | O_EXCL, 0600);
  if (o < 0)
    die(a[5]);
  if (ftruncate(o, (off_t)n * 4))
    die("ftruncate");
  w *ob = malloc((d)CH * 4);
  need(ob != NULL, "output window");
  w os = n, ol = CH;
  at = lo = top; /* ob[ol..CH) holds output words [os, ..) not yet written */
#define PUT(p, c)                                                                      \
  {                                                                                    \
    const w *s_ = (p);                                                                 \
    w c_ = (c);                                                                        \
    while (c_) {                                                                       \
      w k_ = c_ < ol ? c_ : ol;                                                        \
      ol -= k_;                                                                        \
      c_ -= k_;                                                                        \
      os -= k_;                                                                        \
      memcpy(ob + ol, s_ + c_, (d)k_ * 4);                                             \
      if (!ol) {                                                                       \
        pw(o, ob, (d)CH * 4, (off_t)os * 4);                                           \
        ol = CH;                                                                       \
      }                                                                                \
    }                                                                                  \
  }
  while (at) {
    if (at < lo)
      lo = at;
    LOAD((at - 3));
    w *e = buf + (at - 1 - lo);
    w len = (*e & BIT) ? 3 : 2 + e[-1];
    if (get(at - 1)) {
      if (*e & BIT) {
        e[-1] = moved(e[-1]);
        e[-2] = moved(e[-2]);
      }
      w st = at - len;
      LOAD(st);
      e = buf + (st - lo);
      PUT(e, len);
    }
    at -= len;
  }
  pw(o, ob + ol, (d)(CH - ol) * 4, 0);
  need(os == 0, "size");
  if (fsync(o))
    die("fsync");
  close(o);
  ver *nvs = malloc((d)keep * 8);
  need(nvs != NULL, "new roots");
  for (w i = 0; i < keep; i++) {
    ver x = v[first + i];
    w tp = 0;
    if (x.top) {
      w j = x.top - 1;
      tp = rank_[j >> 9];
      for (w k = (j >> 9) << 3; k < (j >> 6); k++)
        tp += __builtin_popcountll(bm[k]);
      tp += __builtin_popcountll(bm[j >> 6] & (~0ull >> (63 - (j & 63))));
    }
    nvs[i] = (ver){moved(x.root), tp};
  }
  int g = open(a[6], O_WRONLY | O_CREAT | O_EXCL, 0600);
  if (g < 0)
    die(a[6]);
  wr(g, nvs, (d)keep * 8);
  if (fsync(g) || close(g))
    die("write roots");
  struct rusage u;
  getrusage(RUSAGE_SELF, &u);
  printf("keep %u: %.1f -> %.1f MiB, %lu of %lu records | mark %.2f s, move %.2f s | "
         "peak memory %.1f MiB\n",
         keep, top * 4. / 1048576., n * 4. / 1048576, (long)liver, (long)recs, t1 - t0,
         now() - t1, u.ru_maxrss / 1024.);
  return 0;
}
static int check(char **a)
{
  w n1, n2;
  ver *v = roots(a[3], &n1), *u = roots(a[6], &n2);
  w keep = n2;
  need(n2 == (w)atoi(a[4]) && n2 <= n1, "wrong retained count");
  int f = open(a[2], O_RDONLY), g = open(a[5], O_RDONLY);
  struct stat s1, s2;
  if (fstat(f, &s1) || fstat(g, &s2))
    die("fstat");
  need((d)s1.st_size == (d)v[n1 - 1].top * 4 && (d)s2.st_size == (d)u[n2 - 1].top * 4,
       "wrong data size");
  w *x = mmap(0, s1.st_size, PROT_READ, MAP_SHARED, f, 0),
    *y = mmap(0, s2.st_size, PROT_READ, MAP_SHARED, g, 0);
  w *seen = calloc(s1.st_size / 4, 4);
  size_t cap = 8192;
  w *st = malloc(cap * sizeof(w));
  need(x != MAP_FAILED && y != MAP_FAILED && seen && st, "checker memory");
  d pairs = 0;
  for (w i = 0; i < keep; i++) {
    d sp = 0;
    st[sp++] = v[n1 - keep + i].root;
    st[sp++] = u[i].root;
    while (sp) {
      w q = st[--sp], p = st[--sp];
      if (!(p & BIT)) {
        need(p == q, "direct atom differs");
        continue;
      }
      need((q & BIT) != 0, "kind differs");
      need(IDX(p) >= 2 && IDX(q) >= 2 && IDX(p) < v[n1 - keep + i].top &&
               IDX(q) < u[i].top,
           "bad reference");
      if (seen[IDX(p)]) {
        need(seen[IDX(p)] == q, "sharing differs");
        continue;
      }
      seen[IDX(p)] = q;
      pairs++;
      w *e = x + IDX(p), *h = y + IDX(q);
      need(*e == *h, "mug differs");
      if (*e & BIT) {
        if (sp + 4 > cap) {
          cap *= 2;
          st = realloc(st, cap * sizeof(w));
          need(st != NULL, "checker stack");
        }
        st[sp++] = e[-2];
        st[sp++] = h[-2];
        st[sp++] = e[-1];
        st[sp++] = h[-1];
      } else {
        need(e[-1] < IDX(p) && h[-1] < IDX(q) && e[-1] == h[-1] &&
                 !memcmp(e - 1 - e[-1], h - 1 - h[-1], 4ull * e[-1]),
             "atom differs");
      }
    }
  }
  printf("   checked: %u versions, %lu records identical\n", keep, (long)pairs);
  return 0;
}
int main(int n, char **a)
{
  if (n == 7 && !strcmp(a[1], "pack"))
    return pack(a);
  if (n == 7 && !strcmp(a[1], "check"))
    return check(a);
  fprintf(stderr, "usage: compact pack|check data roots keep out outroots\n");
  return 1;
}
