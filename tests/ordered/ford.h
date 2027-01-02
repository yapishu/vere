// Linux, offline grab on a disposable fake ship. Time only the Ford
// scries. Jam their complete vases after timing and exit without saving.
#include <sys/resource.h>

static u3_noun
_fs_agent(const char* desk, const char* name)
{
  u3_noun path = u3nq(u3i_string("app"), u3i_string(name), c3__hoon, u3_nul);
  u3_noun arg = u3nq(c3__once, c3_s2('c','a'), u3i_string(desk), path);
  u3_noun res = u3v_peek(u3nt(u3nc(0,0), c3n, arg));
  u3_noun tag, dat, val;
  u3_assert(c3y == u3r_cell(res, &tag, &dat) && !tag);
  u3_assert(c3y == u3r_pq(dat, c3__omen, 0, &val));
  u3_assert(c3y == u3r_p(val, c3_s4('v','a','s','e'), &dat));
  u3_assert(c3y == u3du(dat));
  u3k(dat);
  u3z(res);
  return dat;
}

static double
_fs_time(struct timeval t)
{
  return t.tv_sec + 1e-6 * t.tv_usec;
}

static u3_noun
_fs_run(u3_noun unused)
{
  const char* desk = getenv("U3_FORD_DESK");
  const char* agents[] = { "hits", "hits-fileserver", "s3-server" };
  u3_noun vases[3];
  u3_assert(!strcmp(desk, "hits") || !strcmp(desk, "jars"));
  int first = !strcmp(desk, "hits") ? 0 : 2;
  int limit = !first ? 2 : 3;
  u3_assert(c3n == u3a_is_north(u3R));
  if ( u3C.san_w ) {
    u3_assert(u3R->how.fag_w & u3a_flag_sand);
    u3_assert((u3R->bas_p - u3R->rut_p) == ((c3_d)u3C.san_w << 18));
  }

  // Stage the memory used by the nested roads before the clock starts.
  // Touch one word per 4 KiB in free space only. Never advance a cursor.
  if ( getenv("U3_FORD_PREFAULT") ) {
    const c3_w high = 640u << 18, low = 64u << 18;
    const c3_w zone = u3C.san_w << 18;
    const c3_w base = u3C.san_w ? u3R->bas_p : u3R->rut_p;
    u3_assert(u3R->hat_p - u3R->cap_p > 3 * high && sizeof(c3_w) == 4);
    u3_assert(zone + low < u3R->hat_p - u3R->cap_p);
    for ( c3_w i = 1024; i <= low; i += 1024 ) {
      *(volatile c3_w*)u3a_into(u3R->cap_p + i) = 0;
      // The counted heap of the next ascending road starts past its zone.
      *(volatile c3_w*)u3a_into(u3R->cap_p + zone + i) = 0;
      if ( u3C.san_w && base - i >= u3R->rut_p && base - i < u3R->san_p ) {
        *(volatile c3_w*)u3a_into(base - i) = 0;
      }
    }
    for ( c3_w i = 1024; i <= high; i += 1024 ) {
      *(volatile c3_w*)u3a_into(u3R->hat_p - i) = 0;
    }
  }

  struct rusage a, b;
  c3_d sand = u3e_Meter.sfl_d[0], counted = u3e_Meter.sfl_d[1];
  c3_d before = uv_hrtime();
  getrusage(RUSAGE_SELF, &a);
  for ( int i = first; i < limit; i++ ) {
    vases[i] = _fs_agent(desk, agents[i]);
  }
  getrusage(RUSAGE_SELF, &b);
  c3_d elapsed = uv_hrtime() - before;

  fprintf(stderr, "ford %.9f %.6f %.6f %ld %ld %ld %" PRIu64 " %" PRIu64 " %u\n",
          elapsed * 1e-9, _fs_time(b.ru_utime) - _fs_time(a.ru_utime),
          _fs_time(b.ru_stime) - _fs_time(a.ru_stime),
          b.ru_minflt - a.ru_minflt, b.ru_majflt - a.ru_majflt, b.ru_maxrss,
          u3e_Meter.sfl_d[0] - sand, u3e_Meter.sfl_d[1] - counted,
          u3C.san_w ? u3R->bas_p - u3R->san_p : 0);
  for ( int i = first; i < limit; i++ ) {
    c3_d len;
    c3_y* buf;
    u3s_jam_xeno(vases[i], &len, &buf);
    FILE* file = fopen(agents[i], "wx");
    u3_assert(file && fwrite(buf, 1, len, file) == len && !fclose(file));
    c3_free(buf);
  }
  _exit(0);
}
