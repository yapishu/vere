// A page-local forest. Slots outside blocks stay verbatim, including allocator
// metadata. A restored page preserves every address, cached mug and refcount.
static size_t cell_blocks, cell_members;
static void put32(uint8_t **dst, uint32_t x) {
  memcpy(*dst, &x, 4);
  *dst += 4;
}
static uint32_t get32(const uint8_t **src) {
  uint32_t x;
  memcpy(&x, *src, 4);
  *src += 4;
  return x;
}

static int local_child(uint32_t x, size_t first) {
  if ((x & 0xc0000000u) != 0xc0000000u)
    return -1;
  size_t y = x & 0x3fffffffu;
  if (y - first >= 256 || !bit(cell_bits, y))
    return -1;
  return ((u3a_cell *)u3_Loom)[y].use_w == 1 ? (int)(y - first) : -1;
}

static int cell_encode(size_t page, uint8_t *out) {
  const u3a_cell *cells = (const u3a_cell *)page_at(page);
  size_t first = page * 256;
  uint8_t interior[256] = {0}, seen[256] = {0};
  int roots[256], nr = 0, parts = 0, members = 0;
  for (int i = 0; i < 256; i++)
    if (bit(cell_bits, first + i)) {
      for (int s = 0; s < 2; s++) {
        int y = local_child(s ? cells[i].tel : cells[i].hed, first);
        if (y >= 0) {
          if (interior[y])
            abort();
          interior[y] = 1;
        }
      }
    }
  for (int i = 0; i < 256; i++)
    if (bit(cell_bits, first + i) && !interior[i])
      roots[nr++] = i;
  uint8_t *p = out + 1;
  while (nr) {
    int q[31], k = 1;
    uint32_t leaves[32];
    int l = 0;
    uint64_t shape = 1;
    q[0] = roots[--nr];
    for (int j = 0; j < k; j++) {
      const u3a_cell *a = cells + q[j];
      for (int s = 0; s < 2; s++) {
        uint32_t x = s ? a->tel : a->hed;
        int y = local_child(x, first);
        if (y >= 0 && k < 31) {
          shape |= 1ULL << (2 * j + 1 + s);
          q[k++] = y;
        } else {
          leaves[l++] = x;
          if (y >= 0)
            roots[nr++] = y;
        }
      }
    }
    if (k < 3)
      continue;
    if (l != k + 1)
      abort();
    parts++;
    members += k;
    memcpy(p, &shape, 8);
    p += 8;
    put32(&p, cells[q[0]].use_w);
    for (int j = 0; j < k; j++) {
      if (seen[q[j]])
        abort();
      seen[q[j]] = 1;
      *p++ = q[j];
      put32(&p, cells[q[j]].mug_w);
    }
    for (int j = 0; j < l; j++)
      put32(&p, leaves[j]);
  }
  if (!parts)
    return 0;
  out[0] = parts;
  for (int i = 0; i < 256; i++)
    if (!seen[i]) {
      memcpy(p, cells + i, 16);
      p += 16;
    }
  if (p - out >= 4096)
    abort();
  cell_blocks += parts;
  cell_members += members;
  return p - out;
}
static int cell_decode(size_t page, uint8_t *out, const uint8_t *src,
                       size_t length) {
  const uint8_t *p = src + 1;
  uint8_t seen[256] = {0};
  u3a_cell *cells = (u3a_cell *)out;
  for (int b = 0; b < src[0]; b++) {
    uint64_t shape;
    memcpy(&shape, p, 8);
    p += 8;
    int k = __builtin_popcountll(shape);
    uint32_t refs = get32(&p);
    const uint8_t *ids = p;
    p += 5 * k;
    int next = 1;
    for (int j = 0; j < k; j++) {
      int id = ids[5 * j];
      seen[id] = 1;
      u3a_cell *a = cells + id;
      a->use_w = j ? 1 : refs;
      memcpy(&a->mug_w, ids + 5 * j + 1, 4);
      for (int s = 0; s < 2; s++) {
        uint32_t x = (shape >> (2 * j + 1 + s)) & 1
                         ? 0xc0000000u | (page * 256 + ids[5 * next++])
                         : get32(&p);
        if (s)
          a->tel = x;
        else
          a->hed = x;
      }
    }
  }
  for (int i = 0; i < 256; i++)
    if (!seen[i]) {
      memcpy(cells + i, p, 16);
      p += 16;
    }
  return (size_t)(p - src) == length;
}
