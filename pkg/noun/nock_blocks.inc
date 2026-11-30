// Fuse (rep bite (turn (rip bite atom) gate)). Preserve the callback's
// effects and every product needed by the final consumer.
// https://www.cs.tufts.edu/~nr/cs257/archive/duncan-coutts/stream-fusion.pdf
u3_weak
u3n_literal_driver(u3_noun context, const u3j_site* make,
                   const u3j_site* call, u3_funk worker)
{
  if ( !make->pog_p ) return u3_none;
  const u3n_prog* pre = u3to(u3n_prog, make->pog_p);
  if ( pre->byc_u.ops_y[0] != PREF || pre->lit_u.len_w != 2 + pre->reg_u.len_w )
    return u3_none;
  return u3j_site_driver(context, make, pre, call, worker);
}

u3_weak
u3n_blocks_try(u3_noun cor, const u3n_prog* prog)
{
  if ( prog->byc_u.entry_s != 2 || prog->cal_u.len_w != 6 ||
       (u3C.wag_h & (u3o_debug_cpu | u3o_trace | u3o_debug_ram | u3o_verbose)) )
    return u3_none;
  u3_noun sample, context, bite, atom, gate, bloq, step;
  if ( c3n == u3du(cor) || c3n == u3r_cell(u3t(cor), &sample, &context) ||
       c3n == u3du(context) || c3n == u3r_trel(sample, &bite, &atom, &gate) ||
       !atom || c3n == u3ud(atom) || c3n == u3r_bite(bite, &bloq, &step) ||
       step != 1 || bloq > u3a_word_bits_log ) return u3_none;
  c3_w words;
  const c3_w* input = u3r_word_buffer(&atom, &words);
  // The split and pack workers address these blocks with word-sized bit offsets.
  if ( words > (c3_w_max >> u3a_word_bits_log) ) return u3_none;

  u3j_site* sites = prog->cal_u.sit_u;
  u3_weak rep = u3n_literal_driver(context, sites + 5, sites, u3wc_rep);
  if ( rep == u3_none ||
       u3n_literal_driver(context, sites + 4, sites + 1, u3wb_turn) == u3_none ||
       u3n_literal_driver(context, sites + 3, sites + 2, u3wc_rip) == u3_none ) return u3_none;

  // The callback may unify equal subjects or change a call site's registration.
  u3k(rep); u3k(context); u3k(bite); u3k(atom);
  u3n_arm_effect();
  c3_w count = u3r_met(bloq, atom), width = (c3_w)1 << bloq;
  c3_w mask = ~(c3_w)0 >> (u3a_word_bits - width);
  u3j_site site;
  if ( count == 1 ) u3j_gate_prep_owned(&site, u3k(gate));
  else u3j_gate_prep(&site, u3k(gate));

  u3n_byte_range range;
  c3_t translate = bloq == 3 && u3n_gate_range(&site, &range);
  u3i_slab slab = {0};
  c3_w packed = count;
  u3_noun suffix = u3_nul, *end = &suffix;
  for ( c3_w i = 0; i < count; i++ ) {
    c3_w word = i >> (u3a_word_bits_log - bloq);
    c3_w shift = (i << bloq) & (u3a_word_bits - 1);
    c3_w block = (input[word] >> shift) & mask;
    u3_noun pro;
    if ( translate ) {
      c3_i byte = (c3_i)block;
      pro = (range.first <= byte && byte < range.end) ? byte + range.shift : byte;
    }
    else pro = u3j_gate_slam(&site, u3i_word(block));
    if ( packed == count && c3y == u3a_is_cat(pro) && pro <= mask ) {
      if ( pro != block ) {
        if ( !slab.buf_w ) u3i_slab_from(&slab, atom, bloq, count);
        slab.buf_w[word] ^= (block ^ pro) << shift;
      }
    }
    else {
      if ( packed == count ) packed = i;
      u3_noun *head, *tail;
      *end = u3i_defcons(&head, &tail);
      *head = pro;
      end = tail;
    }
  }
  *end = u3_nul;
  u3j_gate_lose(&site);

  u3_noun result;
  if ( packed == count && u3n_literal_driver(context, sites + 5, sites, u3wc_rep) == rep ) {
    result = slab.buf_w ? u3i_slab_mint(&slab) : u3k(atom);
  }
  else {
    // The original consumer receives every full value, including cells and
    // high bits. Run it at its original site after the last callback.
    const c3_w* data = slab.buf_w ? slab.buf_w : input;
    while ( packed ) {
      --packed;
      c3_w word = packed >> (u3a_word_bits_log - bloq);
      c3_w shift = (packed << bloq) & (u3a_word_bits - 1);
      suffix = u3nc(u3i_word((data[word] >> shift) & mask), suffix);
    }
    if ( slab.buf_w ) u3i_slab_free(&slab);
    u3_noun target = u3nt(u3k(rep), u3nc(u3k(bite), suffix), u3k(context));
    result = u3j_site_kick(target, sites);
    if ( result == u3_none ) result = u3n_burn(sites->pog_p, target);
  }
  u3z(atom); u3z(bite); u3z(context); u3z(rep);
  return result;
}
