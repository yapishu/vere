// Include in the offline replay probe. No atom payload leaves the process.
#include "zlib.h"
typedef struct {
  uint32_t slot, bytes, compressed, group, next;
} pp_atom;
static pp_atom *atoms;
static size_t atom_count;

static void pp_compress(void) {
  size_t n = 0;
  for (size_t i = 0; i < pp_len; i++)
    if ((pp_data[i] & 2) && pp_id[i] >= 259)
      n++;
  atoms = calloc(n, sizeof(*atoms));
  uint32_t *table = calloc(n + 1, sizeof(*table));
  if (!table || (n && !atoms))
    abort();
  for (size_t i = 0; i < pp_len; i++) {
    if (!(pp_data[i] & 2) || pp_id[i] < 259)
      continue;
    u3a_atom *a = u3a_into(i * 4);
    uint32_t size = (pp_id[i] - 3) * 4;
    const Bytef *src = (const Bytef *)a->buf_w;
    uint32_t hash = crc32(0, src, size) % (n + 1);
    uint32_t group = atom_count;
    for (uint32_t j = table[hash]; j; j = atoms[j - 1].next) {
      pp_atom other = atoms[j - 1];
      if (other.bytes != size)
        continue;
      u3a_atom *b = u3a_into(other.slot * 4);
      if (!memcmp(b->buf_w, src, size)) {
        group = other.group;
        break;
      }
    }
    uLongf len = compressBound(size), got = size;
    Bytef *buf = malloc(len), *out = malloc(size);
    if (!buf || !out || compress2(buf, &len, src, size, 1) != Z_OK ||
        uncompress(out, &got, buf, len) != Z_OK || got != size ||
        memcmp(out, src, size))
      abort();
    free(buf);
    free(out);
    atoms[atom_count] = (pp_atom){i, size, len, group, table[hash]};
    table[hash] = ++atom_count;
  }
  free(table);
  fprintf(stderr, "ATOM roundtrips=%zu\n", atom_count);
}

static void pp_write_atoms(void) {
  FILE *out = fopen(getenv("PACK_ATOMS"), "wx");
  if (!out)
    abort();
  for (size_t i = 0; i < atom_count; i++) {
    pp_atom a = atoms[i];
    size_t end = a.slot + (12ULL + a.bytes + 15) / 16;
    if (end > pp_len)
      abort();
    unsigned access = 0;
    for (size_t j = a.slot; j < end; j++)
      access |= (pp_data[j] & 5) | ((pp_pages[j / 256] & 5) << 1);
    if (fprintf(out, "%u %u %u %u\n", a.bytes, a.compressed, a.group, access) <
        0)
      abort();
  }
  if (fclose(out))
    abort();
}
