// Drive Ford at successive Clay revisions on one disposable inner road.
#include "../noun/lemma.h"
#include <time.h>

static u3_noun _fb_run(u3_noun ignored) {
  unsigned rev, last = 0;
  char file[256], out[320];
  FILE *input = fopen("plan", "r");
  u3_assert(input);
  while (2 == fscanf(input, "%u %255s", &rev, file)) {
    if (last && rev != last)
      lm_reset();
    last = rev;
    snprintf(out, sizeof out, "%u-%s.bin", rev, file);
    u3_noun path = u3nc(c3__hoon, u3_nul);
    char *part;
    while ((part = strrchr(file, '/'))) {
      path = u3nc(u3i_string(part + 1), path);
      *part = 0;
    }
    path = u3nc(u3i_string(file), path);
    u3_noun beak = u3nq(0, u3i_string("groups"), c3__ud, rev);
    u3_noun arg = u3nq(c3__beam, c3_s2('c', 'a'), beak, path);
    for (char *c = out; *c; c++)
      if (*c == '/')
        *c = '-';
    lm_begin(out);
    clock_t start = clock();
    u3_noun res = u3v_peek(u3nt(u3nc(0, 0), c3n, arg));
    u3_noun dat;
    if (c3n == u3du(res) || u3h(res) ||
        c3n == u3r_p(u3t(res), c3_s4('v', 'a', 's', 'e'), &dat)) {
      fprintf(stderr, "invalid %s\n", out);
      _exit(2);
    }
    fprintf(stderr, "%s %.4f %08x ", out,
            (double)(clock() - start) / CLOCKS_PER_SEC, u3r_mug(dat));
    lm_finish();
    u3z(res);
  }
  _exit(0);
}
