// Linux x86-64, 32-bit nouns. One disposable road per sequence of
// revisions. Keep the Ford cache across edits and clear temporary memos.
#include <time.h>
#include <sys/wait.h>

extern uint64_t reads_ops, reads_calls, reads_jets, reads_burns, reads_ford[2];
extern void reads_begin(unsigned rev, unsigned phase);
extern void reads_end(void);

static u3_noun
_fs_run(u3_noun unused)
{
  if ( getenv("READS_TEST") ) {
    extern void reads_test(void);
    reads_test();
    _exit(0);
  }
  FILE* plan = fopen("plan", "r");
  u3_assert(plan);
  char name[128];
  unsigned rev, last = 0, phase = 0;
  // Read the whole plan before forking. The parent keeps the baseline
  // warm in memory. Each child sees exactly the same Ford cache.
  struct request { unsigned rev; char name[128]; } rows[512];
  size_t count = 0, i = 0;
  while ( 2 == fscanf(plan, "%u %127[a-z0-9-]", &rev, name) ) {
    u3_assert(count < 512);
    rows[count].rev = rev;
    strcpy(rows[count++].name, name);
  }
  u3_assert(feof(plan) && count);
  fclose(plan);
  while ( i < count ) {
    rev = rows[i].rev;
    if ( last && rev != last ) {
      if ( phase ) _exit(0);
      pid_t child = fork();
      u3_assert(child >= 0);
      if ( child ) {
        int status;
        u3_assert(child == waitpid(child, &status, 0));
        u3_assert(WIFEXITED(status) && !WEXITSTATUS(status));
        while ( i < count && rows[i].rev == rev ) i++;
        continue;
      }
      phase = 1;
      if ( getenv("READS_RETAIN") ) {
        fprintf(stderr, "RETAIN %u %u\n", rev, u3h_wyt(u3R->cax.har_p));
      }
      else {
        if ( u3R->cax.har_p ) u3h_free(u3R->cax.har_p);
        u3R->cax.har_p = 0;
      }
    }
    strcpy(name, rows[i++].name);
    last = rev;
    u3_noun path = u3nq(u3i_string("app"), u3i_string(name), c3__hoon, u3_nul);
    u3_noun beak = u3nq(0, u3i_string("groups"), c3__ud, rev);
    u3_noun arg = u3nq(c3__beam, c3_s2('c','a'), beak, path);
    reads_begin(rev, phase);
    clock_t start = clock();
    u3_noun res = u3v_peek(u3nt(u3nc(0,0), c3n, arg));
    double cpu = (double)(clock() - start) / CLOCKS_PER_SEC;
    reads_end();
    u3_noun dat;
    if ( c3n == u3du(res) || u3h(res) ||
         c3n == u3r_p(u3t(res), c3_s4('v','a','s','e'), &dat) ) {
      fprintf(stderr, "invalid vase %u %s\n", rev, name);
      _exit(3);
    }
    fprintf(stderr, "READS %u %s %.6f %" PRIu64 " %" PRIu64 " %" PRIu64
            " %" PRIu64 " %" PRIu64 " %" PRIu64 " %08x\n",
            rev, name, cpu, reads_ops, reads_calls, reads_jets, reads_burns,
            reads_ford[0], reads_ford[1], u3r_mug(dat));
    if ( getenv("READS_JAM") ) {
      c3_d len;
      c3_y* buf;
      u3s_jam_xeno(dat, &len, &buf);
      char out[180];
      snprintf(out, sizeof(out), "%u-%s.jam", rev, name);
      FILE* file = fopen(out, "wx");
      u3_assert(file && fwrite(buf, 1, len, file) == len && !fclose(file));
      c3_free(buf);
    }
    u3z(res);
  }

  _exit(0);
}
