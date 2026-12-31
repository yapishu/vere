// Exercise page encoding with synthetic postorder and shuffled cell IDs.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
  uint32_t use_w, mug_w, hed, tel;
} u3a_cell;
static u3a_cell u3_Loom[512];
static uint8_t cell_bits[64];
static int bit(uint8_t *m, size_t i) { return (m[i / 8] >> (i % 8)) & 1; }
static uint8_t *page_at(size_t p) { return (uint8_t *)(u3_Loom + 256 * p); }
#include "cell-codec.h"

static uint32_t state = 31;
static uint32_t draw(void) {
  state ^= state << 13;
  state ^= state >> 17;
  state ^= state << 5;
  return state;
}
int main(void) {
  int order[256];
  uint8_t buf[4096];
  u3a_cell result[256];
  for (int t = 0; t < 10000; t++) {
    for (int i = 0; i < 256; i++)
      order[i] = i;
    for (int i = 255; i > 0; i--) {
      int j = draw() % (i + 1), tmp = order[j];
      order[j] = order[i];
      order[i] = tmp;
    }
    memset(cell_bits, 0, sizeof(cell_bits));
    int n = t < 256 ? t + 1 : (int)(draw() % 256) + 1;
    for (int i = 0; i < 256; i++) {
      int pos = 256 + order[i];
      u3a_cell *cell = u3_Loom + pos;
      *cell = (u3a_cell){0, draw(), draw() >> 1, 0xc0000042u};
      if (i >= n)
        continue;
      cell_bits[pos / 8] |= 1u << (pos % 8);
      if (i) {
        int id = 256 + order[i - 1];
        cell->tel = 0xc0000000u | id;
        u3_Loom[id].use_w++;
        if (t >= 256 && draw() % 3 == 0) {
          id = 256 + order[draw() % i];
          cell->hed = 0xc0000000u | id;
          u3_Loom[id].use_w++;
        }
      }
    }
    u3_Loom[256 + order[n - 1]].use_w++;
    int len = cell_encode(1, buf);
    if (t < 256)
      assert(!!len == (n >= 3));
    if (!len)
      continue;
    assert(len < 4096 && cell_decode(1, (uint8_t *)result, buf, len));
    assert(memcmp(result, page_at(1), 4096) == 0);
  }
  printf("10000 pages, %zu blocks, %zu cells\n", cell_blocks, cell_members);
}
