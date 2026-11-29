/// @file

#ifndef U3_CUE_ATOM_H
#define U3_CUE_ATOM_H

#include "imprison.h"
#include "ur/bitstream.h"

// The reader writes one byte per eight payload bits, up to the end of the
// input. Zero the missing suffix and word padding before minting the atom.
static inline u3_atom
_cue_read_atom(ur_bsr_t* reader, c3_d width)
{
  u3i_slab slab;
  u3i_slab_bare(&slab, 0, width);
  size_t written = c3_min(reader->left, (width + 7) >> 3);
  size_t size = (size_t)slab.len_w * u3a_word_bytes;
  memset(slab.buf_y + written, 0, size - written);
  ur_bsr_bytes_any(reader, width, slab.buf_y);
  return u3i_slab_mint_bytes(&slab);
}

#endif
