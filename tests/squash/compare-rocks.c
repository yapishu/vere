/* Compare the Arvo nouns in two stock cram files from the same log. */
#include <stdio.h>
#include <stdlib.h>
#include "serial.h"

static ur_nref
read_state(ur_root_t* root, const char* path)
{
  FILE* file = fopen(path, "rb");
  if ( !file || fseek(file, 0, SEEK_END) ) exit(2);
  long len = ftell(file);
  if ( len <= 0 || fseek(file, 0, SEEK_SET) ) exit(2);
  uint8_t* data = malloc(len);
  if ( !data || fread(data, 1, len, file) != (size_t)len ) exit(2);
  fclose(file);
  ur_nref rock;
  if ( ur_cue_good != ur_cue(root, len, data, &rock) ) exit(2);
  free(data);

  /* u3u_cram writes [%arvo state %hashboard registrations]. */
  if ( ur_nref_tag(rock) != ur_icell ||
       root->cells.heads[ur_nref_idx(rock)] != 0x6f767261 ) exit(2);
  ur_nref pair = root->cells.tails[ur_nref_idx(rock)];
  if ( ur_nref_tag(pair) != ur_icell ) exit(2);
  ur_nref state = root->cells.heads[ur_nref_idx(pair)];
  printf("%s  Arvo mug %u\n", path, ur_nref_mug(root, state));
  return state;
}

int
main(int argc, char** argv)
{
  if ( argc != 3 ) return 2;
  ur_root_t* root = ur_root_init();
  ur_nref a = read_state(root, argv[1]);
  ur_nref b = read_state(root, argv[2]);
  /* References are unique within one hash-consing arena. */
  int different = a != b;
  ur_root_free(root);
  puts(different ? "Arvo states differ" : "Arvo states match");
  return different;
}
