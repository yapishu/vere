// Linux only. Include in the offline grab command after u3m_boot.
#include <dirent.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sched.h>

static double
_fb_real(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static double
_fb_cpu(void)
{
  struct rusage us;
  getrusage(RUSAGE_SELF, &us);
  return us.ru_utime.tv_sec + us.ru_stime.tv_sec
       + (us.ru_utime.tv_usec + us.ru_stime.tv_usec) * 1e-6;
}

static u3_noun
_fb_peek(const char* dir, const char* name)
{
  u3_noun path = u3nq(u3i_string(dir), u3i_string(name), c3__hoon, u3_nul);
  const char* desk = getenv("FORD_DESK");
  u3_noun arg = u3nq(c3__once, c3_s2('c','a'), u3i_string(desk ? desk : "groups"), path);
  u3_noun res = u3v_peek(u3nt(u3nc(0,0), c3n, arg));
  u3_noun tag, dat, val;
  if ( c3n == u3r_cell(res, &tag, &dat) || tag
    || c3n == u3r_pq(dat, c3__omen, 0, &val)
    || c3n == u3r_p(val, c3_s4('v','a','s','e'), &dat)
    || c3n == u3du(dat) ) {
    fprintf(stderr, "invalid /%s/%s\n", dir, name);
    _exit(2);
  }
  u3k(dat);
  u3z(res);
  return dat;
}

#ifdef FORD_PRESSURE
c3_d bench_puts, bench_evictions, bench_high, bench_kicks, bench_skips;
#endif

static void
_fb_batch(int i, double start)
{
  char label[64], name[64][64];
  u3_noun out[64];
  snprintf(label, sizeof label, "batch%d", i);
  FILE* f = fopen(label, "r");
  u3_assert(f);
  int cpu, n = 0;
  u3_assert(1 == fscanf(f, "%d", &cpu));
  unsigned long mask = 1UL << cpu;
  u3_assert(0 == sched_setaffinity(0, sizeof mask, (void*)&mask));
  while ( n < 64 && 1 == fscanf(f, "%63s", name[n]) ) n++;
  fclose(f);
  u3_assert(n && n < 64);
#ifdef FORD_PRESSURE
  bench_puts = bench_evictions = bench_high = bench_kicks = bench_skips = 0;
#endif
  for ( int j = 0; j < n; j++ ) {
    double t = _fb_real();
    out[j] = _fb_peek("app", name[j]);
    fprintf(stderr, "agent %d %s %.6f\n", i, name[j], _fb_real()-t);
  }
  double done = _fb_real()-start;
#ifdef FORD_PRESSURE
  fprintf(stderr, "pressure %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
          bench_puts, bench_evictions, bench_high, bench_kicks, bench_skips);
#endif
  snprintf(label, sizeof label, "done%d", i);
  f = fopen(label, "wx");
  u3_assert(f);
  fprintf(f, "%.6f %.6f\n", done, _fb_cpu());
  fclose(f);
  // Hold the products until the timing and memory samples are complete.
  while ( access("verify", F_OK) ) usleep(20000);
  for ( int j = 0; j < n; j++ ) {
    c3_d len;
    c3_y* buf;
    u3s_jam_xeno(out[j], &len, &buf);
    f = fopen(name[j], "wx");
    u3_assert(f && fwrite(buf, 1, len, f) == len);
    fclose(f);
    c3_free(buf);
  }
  _exit(0);
}

static u3_noun
_fb_run(u3_noun count)
{
  DIR* tasks = opendir("/proc/self/task");
  struct dirent* e;
  int threads = 0;
  while ( (e = readdir(tasks)) ) threads += (e->d_name[0] != '.');
  closedir(tasks);
  u3_assert(1 == threads);
  double cpu = _fb_cpu();
  double start = _fb_real();
  if ( !access("warm", F_OK) ) {
    u3z(_fb_peek("lib", "rail"));
    fprintf(stderr,"rail %.6f\n", _fb_real()-start);
  }
  if ( count == 1 ) {
    FILE* f = fopen("parent", "wx");
    fprintf(f, "%.6f\n", -cpu);
    fclose(f);
    _fb_batch(0, start);
  }
  u3_assert(count == 4);
  for ( int i = 0; i < 4; i++ ) {
    pid_t pid = fork();
    u3_assert(pid >= 0);
    if ( !pid ) _fb_batch(i, start);
    fprintf(stderr, "fork %d %d %.6f\n", i, pid, _fb_real()-start);
  }
  FILE* f = fopen("parent", "wx");
  fprintf(f, "%.6f\n", _fb_cpu()-cpu);
  fclose(f);
  int status, bad = 0;
  for ( int i = 0; i < 4; i++ ) {
    if ( wait(&status) < 0 || status ) bad = 1;
  }
  _exit(bad);
}
