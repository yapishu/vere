// A bounded search compares an invariant atom with consecutive byte windows.
// The two exits are literals. Only the offset changes.
// Loop idiom recognition in LLVM uses the same induction-variable check.
// https://llvm.org/doxygen/LoopIdiomVectorize_8cpp_source.html
typedef struct {
  u3_noun index, limit, width, needle, data;
  u3_noun cmp_lib, cut_lib, cmp_arm, cut_arm;
  u3_noun match, exhausted;
} _n_window;

static u3_noun
_n_window_pop(u3_noun fol)
{
  u3_noun pop, body;
  if ( c3y == u3r_pq(fol, 7, &pop, &body) && _n_fold_slot(pop, 3) ) {
    return _n_scan_body(body);
  }
  return fol;
}

static c3_t
_n_window_call(u3_noun fol, u3_noun* lib, u3_noun* arm,
               u3_noun* a, u3_noun* b)
{
  u3_noun get, kick;
  return c3y == u3r_pq(_n_scan_body(fol), 8, &get, &kick) &&
         _n_gate_operands(_n_scan_body(get), kick, lib, arm, a, b) &&
         c3y == u3a_is_cat(*lib);
}

static c3_t
_n_window_read(u3_noun fol, _n_window* w)
{
  u3_noun cmp, end, more, test, hit, again, needle, cut;
  u3_noun a, b, size, args, range, hay, pos, width, bloq;
  u3_noun arm, edit, patch, subject, axis, next, inc, src;
  if ( c3n == u3r_pqr(_n_scan_body(fol), 6, &cmp, &end, &more) ||
       !_n_window_call(cmp, &w->cmp_lib, &w->cmp_arm, &a, &b) ||
       !_n_scan_arg(a, &w->index) || !_n_scan_arg(b, &w->limit) ) return 0;
  if ( c3n == u3r_p(_n_scan_body(end), 1, &w->exhausted) ||
       c3n == u3r_pqr(_n_scan_body(more), 6, &test, &hit, &again) ||
       c3n == u3r_p(_n_scan_body(hit), 1, &w->match) ||
       c3n == u3a_is_cat(w->match) || c3n == u3a_is_cat(w->exhausted) ||
       c3n == u3r_pq(_n_scan_body(test), 5, &needle, &cut) ||
       !_n_scan_slot(needle, &w->needle) ||
       !_n_window_call(cut, &w->cut_lib, &w->cut_arm, &size, &args) ||
       c3n == u3r_p(_n_window_pop(size), 1, &bloq) || bloq != 3 ||
       c3n == u3r_cell(args, &range, &hay) || !_n_scan_arg(hay, &w->data) ) return 0;

  u3_noun pair = _n_window_pop(range);
  if ( c3n == u3r_cell(pair, &pos, &width) ) return 0;
  c3_t (*slot)(u3_noun, u3_noun*) = (pair == range) ? _n_scan_arg : _n_scan_slot;
  if ( !slot(pos, &axis) || axis != w->index || !slot(width, &w->width) ||
       c3n == u3r_pq(_n_scan_body(again), 9, &arm, &edit) || arm != 2 ||
       c3n == u3r_pq(edit, 10, &patch, &subject) || !_n_fold_slot(subject, 1) ||
       c3n == u3r_cell(patch, &axis, &next) || axis != w->index ||
       c3n == u3r_p(_n_scan_body(next), 4, &inc) ||
       !_n_scan_slot(inc, &src) || src != axis || !_n_scan_relative(axis, 3) ) return 0;

  const u3_noun fixed[] = {w->limit, w->width, w->needle, w->data, w->cmp_lib, w->cut_lib};
  for ( size_t i = 0; i < c3_array_len(fixed); ++i ) {
    if ( _n_scan_relative(axis, fixed[i]) || _n_scan_relative(fixed[i], axis) ) return 0;
  }
  return 1;
}

c3_s
u3n_window_limit(u3_noun fol)
{
  _n_window w;
  return _n_window_read(fol, &w) && w.limit > 2 && w.limit <= UINT16_MAX ? w.limit : 0;
}

// Fine checks may unify equal subtrees. Look up each library separately
// and read the text after both checks. The plan contains only direct atoms.
static c3_t
_n_window_driver(u3_noun core, u3_noun library, const u3j_site* make, u3_funk worker)
{
  u3_weak lib = u3r_at(library, core);
  return lib != u3_none && _n_fold_driver(make, lib, make - 1, worker);
}

static const c3_y*
_n_window_bytes(const u3_atom* atom)
{
  STATIC_ASSERT(c3_endian == c3_endian_little, "atom byte order");
  if ( c3y == u3a_is_cat(*atom) ) return (const c3_y*)atom;
  return (const c3_y*)((u3a_atom*)u3a_to_ptr(*atom))->buf_w;
}

u3_weak
u3n_window_try(u3_noun core, const u3n_prog* arm)
{
  const u3j_site* sites = arm->cal_u.sit_u;
  _n_window w;
  if ( arm->byc_u.entry_s <= 1 || arm->cal_u.len_w != 5 ) return u3_none;
  c3_w lim = u3r_at(arm->byc_u.entry_s, core);
  if ( c3n == u3a_is_cat(lim) || lim < 8 ) return u3_none;
  if ( (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram | u3o_verbose)) ||
       c3n == u3du(core) || sites[0].axe != 2 || sites[0].bat != u3h(core) ||
       sites[0].pog_p != u3of(u3n_prog, arm) || !_n_window_read(u3h(core), &w) ||
       w.limit != arm->byc_u.entry_s ||
       sites[2].axe != w.cut_arm || sites[4].axe != w.cmp_arm ||
       c3n == u3j_site_unregistered(sites) ||
       !_n_window_driver(core, w.cut_lib, sites + 2, u3wc_cut) ||
       !_n_window_driver(core, w.cmp_lib, sites + 4, u3wa_gth) ) return u3_none;

  c3_w pos = u3r_at(w.index, core);
  if ( c3n == u3a_is_cat(pos) || pos > lim || lim - pos < 8 ) return u3_none;
  u3_weak width = u3r_at(w.width, core), hay = u3r_at(w.data, core);
  u3_weak needle = u3r_at(w.needle, core);
  if ( c3n == u3a_is_cat(width) || !width || needle == u3_none || c3n == u3ud(needle) ||
       hay == u3_none || c3n == u3ud(hay) || u3r_met(3, needle) != width ) return u3_none;

  // +cut zero-extends partial windows. Only complete windows of exactly
  // the needle width have the same equality as a byte substring search.
  c3_w len = u3r_met(3, hay);
  if ( width > len || lim > len - width ) return u3_none;
  return memmem(_n_window_bytes(&hay) + pos, lim - pos + width,
                _n_window_bytes(&needle), width) ? w.match : w.exhausted;
}
