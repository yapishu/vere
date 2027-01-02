// Keep completed invocations of at least 65,536 dispatches, or temporary
// memo misses of at least 1,024 dispatches in the memo experiment.
// The offline analyzer can apply different hint filters to both builds.
enum { RD_WISH, RD_PRINT, RD_FAST, RD_SPIN, RD_LOOP, RD_OTHER, RD_MINE, RD_TAGS };
static uint64_t rd_last[RD_TAGS], rd_counts[RD_TAGS], rd_rows, rd_total;
static FILE* rd_out;
static int rd_memos;
static uint64_t* rd_miss_stack;
static size_t rd_miss_depth, rd_miss_cap;
static uint64_t rd_epoch, rd_born[65536];

// Distinguish consecutive children that reuse the same loom addresses.
void
rd_new_road(void)
{
  unsigned depth = u3m_road_depth();
  u3_assert(depth < 65536);
  rd_born[depth] = ++rd_epoch;
}

typedef struct {
  uint64_t start, end, code, subject, answer, label, flags;
} rd_range;

typedef struct {
  uint64_t start, code, subject, label;
  int tail;
} rd_frame;
static rd_frame* rd_frames;
static size_t rd_depth, rd_capacity;

static inline void
rd_enter(u3n_prog* p, uint64_t subject, int tail)
{
  if ( rd_depth == rd_capacity ) {
    rd_capacity = rd_capacity ? 2 * rd_capacity : 1024;
    rd_frames = c3_realloc(rd_frames, rd_capacity * sizeof(*rd_frames));
  }
  rd_frames[rd_depth++] = (rd_frame){reads_ops, rd_code(p), subject, 0, tail};
}

static inline void
rd_kick(u3n_prog* p, uint64_t subject, int tail, u3_noun axis, u3_noun core)
{
  rd_enter(p, subject, tail);
  // Formula mugs label the report only. Membership uses the whole program.
  if ( !rd_memos && c3y == u3a_is_cat(axis) ) {
    u3_noun fol = axis == 2 ? u3h(core) : u3r_at(axis, core);
    u3_assert(u3_none != fol);
    rd_frames[rd_depth-1].label = ((uint64_t)u3r_mug(fol) << 32) | axis;
  }
}

#define rd_slot(x) ((void)0)
#define rd_opaque(kind, input, output) ((void)0)
#define rd_operand(kind, input) ((void)0)
#define rd_equal(x, y) ((void)0)

static inline void
rd_effect(unsigned kind, u3_noun n)
{
  if ( !rd_active ) return;
  unsigned i;
  switch ( kind ) {
    case 12: i = RD_WISH; break;
    case 14: i = RD_PRINT; break;
    case 15: i = RD_FAST; break;
    case 17: {
      u3_noun tag = c3y == u3du(n) ? u3h(n) : n;
      i = tag == c3__spin ? RD_SPIN : tag == c3__loop ? RD_LOOP : RD_OTHER;
    } break;
    default: abort();
  }
  rd_last[i] = reads_ops;
  rd_counts[i]++;
}

// At a FAST site, distinguish a cached _cj_fine check from a trip
// through the registration machinery. A slow check can be idempotent.
void
reads_mine(void)
{
  if ( rd_active ) {
    rd_last[RD_MINE] = reads_ops;
    rd_counts[RD_MINE]++;
  }
}

static void
rd_emit(uint64_t start, uint64_t code, uint64_t subject, u3_noun result, uint64_t label)
{
  unsigned flags = 0;
  for ( unsigned i=0; i<RD_TAGS; i++ ) {
    if ( rd_last[i] > start ) flags |= 1u << i;
  }
  rd_range r = {start, reads_ops, code, subject, rd_value(result), label, flags};
  u3_assert(fwrite(&r, sizeof(r), 1, rd_out) == 1);
  rd_rows++;
}

static inline void
rd_miss(void)
{
  if ( rd_miss_depth == rd_miss_cap ) {
    rd_miss_cap = rd_miss_cap ? 2 * rd_miss_cap : 1024;
    rd_miss_stack = c3_realloc(rd_miss_stack, rd_miss_cap * sizeof(uint64_t));
  }
  rd_miss_stack[rd_miss_depth++] = reads_ops;
}

static inline void
rd_save(u3_noun cid, u3_noun key, u3_noun product)
{
  u3_assert(rd_miss_depth);
  uint64_t start = rd_miss_stack[--rd_miss_depth];
  if ( u3z_memo_toss == cid && reads_ops - start >= 1024 ) {
    u3_noun subject = u3h(key), formula = u3t(key);
    rd_emit(start, rd_value(formula), rd_value(subject), product,
            (uint64_t)u3r_mug(formula) << 32);
    if ( reads_ops - start >= 16777216 ) {
      unsigned depth = u3m_road_depth();
      u3_assert(depth < 65536);
      fprintf(stderr, "WINDOW %" PRIu64 " %" PRIu64 " %u %u %" PRIu64 " %u %u\n",
              start, reads_ops, u3r_mug(formula), depth, rd_born[depth],
              u3h_wyt(u3R->cax.har_p), u3r_mug(subject));
    }
  }
}

static inline void
rd_leave(u3_noun result)
{
  int tail;
  do {
    u3_assert(rd_depth);
    rd_frame f = rd_frames[--rd_depth];
    if ( !rd_memos && reads_ops - f.start >= 65536 ) {
      rd_emit(f.start, f.code, f.subject, result, f.label);
    }
    if ( !rd_depth ) rd_total += reads_ops - f.start;
    tail = f.tail;
  } while ( tail );
}

static uint64_t rd_reentries;

void
reads_begin(unsigned rev, unsigned phase)
{
  u3_assert(!rd_depth && !rd_active);
  rd_init();
  rd_active = 1;
  rd_memos = getenv("READS_MEMOS") != NULL;
  rd_out = fopen(rd_memos ? "memos.bin" : "ranges.bin", "ab");
  u3_assert(rd_out);
  memset(rd_last, 0, sizeof(rd_last));
  memset(rd_counts, 0, sizeof(rd_counts));
  rd_rows = rd_total = rd_reentries = 0;
  reads_ops = reads_calls = reads_jets = reads_burns = 0;
  reads_ford[0] = reads_ford[1] = 0;
}

void
reads_end(void)
{
  rd_active = 0;
  u3_assert(!rd_depth && !rd_miss_depth && !fclose(rd_out) && rd_total == reads_ops);
  fprintf(stderr, "RANGES %" PRIu64, rd_rows);
  for ( unsigned i=0; i<RD_TAGS; i++ ) fprintf(stderr, " %" PRIu64, rd_counts[i]);
  fprintf(stderr, "\n");
}

void
reads_test(void)
{
  _exit(4);
}
