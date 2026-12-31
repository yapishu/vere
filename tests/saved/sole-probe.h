// Linux probe for private disposable snapshots only.
#include <time.h>

typedef struct {
  uint64_t dev, ino, size, sec, nsec;
} saved_file;

enum { saved_stat_mode, saved_full_mode, saved_id_mode };

typedef struct {
  uint64_t version, event, hat, hint, word, mode;
  c3_h id[4];
  saved_file image, binary;
  c3_y digest[32];
  struct {
    uint64_t lines, members, floor, distance;
    c3_y digest[32];
  } table[2];
  c3_y check[32];
} saved_header;

static double saved_now(void) {
  struct timespec t;
  if (clock_gettime(CLOCK_MONOTONIC, &t))
    abort();
  return t.tv_sec + t.tv_nsec * 1e-9;
}

static saved_file saved_stat(struct stat *st) {
  return (saved_file){st->st_dev, st->st_ino, st->st_size, st->st_ctim.tv_sec,
                      st->st_ctim.tv_nsec};
}

static int saved_dir(void) {
  char path[8192];
  int n = snprintf(path, sizeof path, "%s/.urb/chk", u3C.dir_c);
  if (n < 0 || (size_t)n >= sizeof path)
    return -1;
  return open(path, O_RDONLY | O_DIRECTORY | O_NOFOLLOW);
}

// Hash each 1 MiB chunk in order, then hash the array of digests.
// Bounded off-loom storage avoids faulting the entire image into the loom.
static int saved_digest(uint64_t bytes, c3_y *out) {
  const size_t chunk = 1 << 20;
  size_t n = (bytes + chunk - 1) / chunk;
  c3_y *buf = malloc(chunk), *parts = malloc(32 * n);
  int ok = buf && parts;
  for (size_t i = 0; ok && i < n; i++) {
    size_t len = c3_min(bytes - i * chunk, chunk);
    ssize_t r = pread(u3P.img_u.fid_i, buf, len, i * chunk);
    if (r != (ssize_t)len) {
      ok = 0;
      break;
    }
    urcrypt_shay(buf, len, parts + 32 * i);
  }
  if (ok)
    urcrypt_shay(parts, 32 * n, out);
  free(parts);
  free(buf);
  return ok;
}

static int saved_id(saved_header *h, const char *mode) {
  struct stat image, exe;
  if (sizeof(c3_w) != 4 ||
      (u3C.wag_h & (u3o_dryrun | u3o_swap | u3o_no_demand)) || !u3R->hcz_w ||
      u3h_wyt(u3R->dup_p) || _cm_sole_meas_on() ||
      (strcmp(mode, "full") && strcmp(mode, "stat") && strcmp(mode, "id")) ||
      fstat(u3P.img_u.fid_i, &image) ||
      image.st_size != (off_t)u3P.img_u.pgs_w * (sizeof(c3_w) << u3a_page) ||
      image.st_size <= 0)
    return 0;
  h->version = 3;
  h->event = u3A->eve_d;
  h->hat = u3R->hat_p;
  h->hint = u3R->hcz_w;
  h->word = sizeof(c3_w);
  h->mode = !strcmp(mode, "full") ? saved_full_mode : saved_stat_mode;
  h->image.size = image.st_size;
  if (!strcmp(mode, "id")) {
    // Every save draws a new ID, so an equal one names the same bytes. The
    // files themselves may be moved, copied or restored.
    static const c3_h none[4];
    memcpy(h->id, u3R->sid_h, sizeof h->id);
    h->mode = saved_id_mode;
    return u3m_Save_id_t && memcmp(h->id, none, sizeof none) != 0;
  }
  if (stat("/proc/self/exe", &exe))
    return 0;
  h->image = saved_stat(&image);
  h->binary = saved_stat(&exe);
  return 1;
}

static int saved_io(int fd, void *ptr, size_t left, int writing) {
  c3_y *p = ptr;
  while (left) {
    ssize_t n = writing ? write(fd, p, left) : read(fd, p, left);
    if (n < 0 && errno == EINTR)
      continue;
    if (n <= 0)
      return 0;
    p += n;
    left -= n;
  }
  return 1;
}

static int saved_write(int dir, const char *mode) {
  saved_header h = {0};
  _cs_tab *tabs[2] = {&_cm_sole_u.vat_u, &_cm_sole_u.cel_u};
  if (!_cm_sole_u.ini_t || u3e_dirty() || !saved_id(&h, mode) ||
      tabs[1]->len_d != h.hint ||
      (h.mode == saved_full_mode && !saved_digest(h.image.size, h.digest)))
    return 0;
  for (int i = 0; i < 2; i++) {
    _cs_tab *t = tabs[i];
    h.table[i].lines = t->lin_d;
    h.table[i].members = t->len_d;
    h.table[i].floor = t->flo_d;
    h.table[i].distance = t->dmx_y;
    if (_cs_bytes(t) > UINT32_MAX)
      return 0;
    urcrypt_shay((c3_y *)t->lin_u, _cs_bytes(t), h.table[i].digest);
  }
  urcrypt_shay((c3_y *)&h, offsetof(saved_header, check), h.check);
  int fd =
      openat(dir, "sole.tmp", O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
  if (fd < 0)
    return 0;
  int ok = saved_io(fd, &h, sizeof h, 1);
  for (int i = 0; ok && i < 2; i++)
    ok = saved_io(fd, tabs[i]->lin_u, _cs_bytes(tabs[i]), 1);
  ok = ok && !fsync(fd);
  if (close(fd) || !ok || renameat(dir, "sole.tmp", dir, "sole.test")) {
    unlinkat(dir, "sole.tmp", 0);
    return 0;
  }
  return !fsync(dir);
}

// Nothing in the bitmap is published until both table payloads validate.
static int saved_load(int fd, const char *mode) {
  saved_header h, expected = {0};
  struct stat st;
  c3_y check[32];
  _cs_tab t[2] = {{0}, {0}};
  if (_cm_sole_u.ini_t || !saved_id(&expected, mode) || fstat(fd, &st) ||
      !S_ISREG(st.st_mode) || st.st_uid != geteuid() ||
      st.st_nlink != (expected.mode == saved_id_mode ? 1 : 0) ||
      !saved_io(fd, &h, sizeof h, 0))
    return 0;
  urcrypt_shay((c3_y *)&h, offsetof(saved_header, check), check);
  if (memcmp(h.check, check, 32) ||
      memcmp(&h, &expected, offsetof(saved_header, digest)) ||
      h.table[1].members != h.hint)
    return 0;
  uint64_t total = sizeof h;
  for (int i = 0; i < 2; i++) {
    uint64_t n = h.table[i].lines;
    if (n < _CS_LIN_MIN || n > h.hat / _CS_UNIT ||
        n > UINT32_MAX / sizeof(_cs_line) ||
        h.table[i].members >= n * _CS_PER ||
        h.table[i].distance > _CS_DIS_MAX || h.table[i].floor > n)
      return 0;
    t[i] = (_cs_tab){.lin_d = n,
                     .cap_d = n * _CS_PER,
                     .len_d = h.table[i].members,
                     .flo_d = h.table[i].floor,
                     .dmx_y = h.table[i].distance,
                     .cel_t = i};
    total += _cs_bytes(&t[i]);
  }
  if (total != (uint64_t)st.st_size ||
      (h.mode == saved_full_mode &&
       (!saved_digest(h.image.size, check) || memcmp(h.digest, check, 32))))
    return 0;
  for (int i = 0; i < 2; i++) {
    size_t len = _cs_bytes(&t[i]);
    t[i].lin_u = malloc(len);
    if (!t[i].lin_u || !saved_io(fd, t[i].lin_u, len, 0))
      goto done;
    urcrypt_shay((c3_y *)t[i].lin_u, len, check);
    if (memcmp(check, h.table[i].digest, 32))
      goto done;
  }
  _cm_sole_init();
  for (int i = 0; i < 2; i++) {
    uint64_t count = 0;
    for (uint64_t j = 0; j < t[i].cap_d; j++) {
      c3_h key = _cs_key(&t[i], j);
      c3_y dis = *_cs_dis(&t[i], j);
      if (!key && !dis)
        continue;
      if (!key || dis > t[i].dmx_y || (uint64_t)key * _CS_UNIT > h.hat ||
          (uint64_t)(key - 1) * _CS_UNIT < u3R->rut_p)
        goto undo;
      u3_noun x = _cs_noun(&t[i], key);
      if (u3a_sole_has(x))
        goto undo;
      _cm_sole_set(x);
      if (!(count++ % (1 + t[i].len_d / 32))) {
        c3_w mug = ((u3a_noun *)u3a_to_ptr(x))->mug_w;
        if (!mug || mug >> 31 || (_cs_home(&t[i], mug) + dis) % t[i].cap_d != j)
          goto undo;
      }
    }
    if (count != t[i].len_d)
      goto undo;
  }
  free(_cm_sole_u.vat_u.lin_u);
  free(_cm_sole_u.cel_u.lin_u);
  _cm_sole_u.vat_u = t[0];
  _cm_sole_u.cel_u = t[1];
  return 1;
undo:
  memset(u3a_Sole_w, 0, sizeof(c3_w) * _cm_sole_u.len_w);
done:
  free(t[0].lin_u);
  free(t[1].lin_u);
  return 0;
}

static void saved_log(const char *action, double start) {
  fprintf(stderr,
          "SOLE %s event=%lu atoms=%lu cells=%lu bytes=%lu seconds=%.6f\n",
          action, (uint64_t)u3A->eve_d, _cm_sole_u.vat_u.len_d,
          _cm_sole_u.cel_u.len_d,
          sizeof(saved_header) + _cs_bytes(&_cm_sole_u.vat_u) +
              _cs_bytes(&_cm_sole_u.cel_u),
          saved_now() - start);
}

// The adaptive walk is the optional miss path from tests/cold/demand.patch.
static struct {
  long start;
  size_t bytes, keys;
  int watch, changed;
} saved_advice;

static void saved_poll(void) {
  struct rusage r;
  if (saved_advice.watch && !(++saved_advice.keys % 256) &&
      !getrusage(RUSAGE_SELF, &r) &&
      r.ru_inblock - saved_advice.start > (long)(saved_advice.bytes / 512)) {
    saved_advice.watch = 0;
    saved_advice.changed = !madvise(u3_Loom, saved_advice.bytes, MADV_RANDOM);
    fprintf(stderr, "SOLE adaptive=%d\n", saved_advice.changed);
  }
}

static void saved_walk(void) {
  struct rusage r;
  if (getenv("SOLE_ADAPT") && !getrusage(RUSAGE_SELF, &r)) {
    saved_advice.start = r.ru_inblock;
    saved_advice.bytes = (size_t)u3P.img_u.pgs_w
                         << (u3a_page + u3a_word_bytes_shift);
    saved_advice.watch = 1;
  }
  u3m_sole_ream();
  if (saved_advice.changed && madvise(u3_Loom, saved_advice.bytes, MADV_NORMAL))
    abort();
  memset(&saved_advice, 0, sizeof saved_advice);
}

static void saved_boot(void) {
  const char *mode = getenv("SOLE_LOAD");
  if (!mode || !u3m_Save_id_t) {
    u3m_sole_ream();
    return;
  }
  double start = saved_now();
  int dir = saved_dir(), ok = 0;
  if (dir >= 0) {
    int fd = openat(dir, "sole.test", O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
    if (fd >= 0) {
      if (!strcmp(mode, "id")) {
        // Good until the next save changes the ID, so keep it for a restart.
        // Out of the way while loading: a crash in here means a walk next time.
        if (!renameat(dir, "sole.test", dir, "sole.try") && !fsync(dir)) {
          ok = saved_load(fd, mode);
          if (ok && !renameat(dir, "sole.try", dir, "sole.test"))
            fsync(dir);
        }
      } else if (!unlinkat(dir, "sole.test", 0) && !fsync(dir))
        ok = saved_load(fd, mode);
      close(fd);
    }
    unlinkat(dir, "sole.tmp", 0);
    unlinkat(dir, "sole.try", 0);
    close(dir);
  }
  if (!ok)
    saved_walk();
  saved_log(ok ? "hit" : "walk", start);
}

void saved_after_save(void) {
  const char *mode = getenv("SOLE_SAVE");
  if (!mode || !u3m_Save_id_t)
    return;
  double start = saved_now();
  int dir = saved_dir();
  int ok = dir >= 0 && saved_write(dir, mode);
  if (dir >= 0)
    close(dir);
  saved_log(ok ? "wrote" : "failed", start);
}
