// ++ot-raw:dejs:format applies the converter for each key to (~(got by map) key)
// and returns the results as a tuple. The sample and the lexical environment
// are both supplied by the caller.
// https://github.com/urbit/urbit/blob/192187b2975c6a06840c9630fae9394aac09a8e8/pkg/arvo/sys/zuse.hoon#L4044-L4053

enum { _cj_object_mug = 399861864 };

static c3_t
_cj_object_code(u3_noun form, c3_l mug, const c3_y hash[32])
{
  if ( form == u3_none || c3n == u3du(form) || u3r_mug(form) != mug ) return 0;
  c3_d len;
  c3_y *bytes, digest[32];
  u3s_jam_xeno(form, &len, &bytes);
  urcrypt_shay(bytes, len, digest);
  c3_free(bytes);
  return !memcmp(hash, digest, sizeof(digest));
}

static c3_t
_cj_object_formula(u3_noun form)
{
  static const c3_y hash[32] = {
    0x39,0x73,0x00,0x78,0x6c,0xd6,0x9b,0x75,0xd5,0x0f,0xc7,0x94,0x48,0x7d,0xec,0xd3,
    0x4c,0xf4,0xdd,0xa3,0x13,0xe2,0xcd,0x23,0x01,0x76,0xfc,0x65,0xdb,0x89,0x85,0x8f
  };
  return _cj_object_code(form, _cj_object_mug, hash);
}

// [8 [1 0] [[1 battery] 0 1]] returns [battery 0 subject].
// A named constructor also registers this core at its context, axis 7.
static u3_weak
_cj_object_constructor(u3_weak form, u3_noun name)
{
  u3_noun bind, result, constant, subject, battery;
  if ( name ) {
    u3_noun hint, clue, body, tag, literal, value, parent, hooks;
    if ( form == u3_none || c3n == u3r_pq(form, 7, &form, &hint) ||
         c3n == u3r_pq(hint, 11, &clue, &body) ||
         c3n == u3r_p(body, 0, &subject) || subject != 1 ||
         c3n == u3r_cell(clue, &tag, &literal) || tag != c3__fast ||
         c3n == u3r_p(literal, 1, &value) ||
         c3n == u3r_trel(value, &tag, &parent, &hooks) ||
         tag != name || hooks || c3n == u3r_p(parent, 0, &subject) || subject != 7 ) {
      return u3_none;
    }
  }
  if ( form == u3_none || c3n == u3r_pq(form, 8, &bind, &result) ||
       c3n == u3r_p(bind, 1, &constant) || constant ||
       c3n == u3r_cell(result, &constant, &subject) ||
       c3n == u3r_p(constant, 1, &battery) ||
       c3n == u3r_p(subject, 0, &constant) || constant != 1 ) return u3_none;
  return battery;
}

// An unregistered battery always executes its own formula at a kick.
static c3_t
_cj_object_plain(u3_noun battery)
{
  u3_weak bar = _cj_find_cold(battery);
  if ( bar != u3_none ) {
    u3z(bar);
    return 0;
  }
  if ( (u3C.wag_h & u3o_hashless) || !u3h_wyt(u3H->rod_u.jed.hot_p) ) return 1;
  u3_noun bash = _cj_bash(battery);
  c3_t plain = u3h_git(u3H->rod_u.jed.hot_p, bash) == u3_none;
  u3z(bash);
  return plain;
}

// A single dynamic parent at 7 selects the same location for every sample.
static c3_t
_cj_object_parent(u3_noun battery)
{
  u3_weak bar = _cj_find_cold(battery);
  if ( bar == u3_none ) return 0;
  u3_noun reg = u3t(bar), paths = u3t(reg);
  c3_t fixed = !u3h(reg) && c3y == u3du(paths) && !u3t(paths) && u3h(u3h(paths)) == 7;
  u3z(bar);
  return fixed;
}

static u3_weak
_cj_object_location(u3_noun core, u3_noun name)
{
  u3_weak bar = u3_none, loc = _cj_spot_cold(core, &bar);
  if ( bar != u3_none ) u3z(bar);
  if ( name && loc != u3_none ) {
    u3_noun axis = _cj_loc_axe(loc);
    c3_t match = axis == 7 && u3h(u3t(loc)) == name && !u3t(u3t(loc));
    u3z(axis);
    if ( !match ) {
      u3z(loc);
      return u3_none;
    }
  }
  return loc;
}

static c3_t
_cj_object_interpreted(u3_noun loc, u3_noun axis)
{
  u3j_core* core;
  u3j_harm* arm;
  u3_noun label;
  c3_o jet = _cj_nail(loc, axis, &label, &core, &arm);
  u3z(label);
  return jet == c3n;
}

// Follow the two calls in ++got. Its literal body calls ++need on ++get.
// Both native drivers and their registrations must already match. The
// constructor kicks in the layer and in the door must execute their formulas.
static c3_t
_cj_object_lookup(u3a_child_road* kid, u3_noun layer)
{
  static const c3_y got_hash[32] = {
    0xec,0xd2,0xaa,0xba,0xf9,0x28,0x1b,0x47,0x54,0x03,0x87,0xe0,0xc0,0x15,0x05,0x46,
    0x1f,0xc9,0x16,0x2d,0xae,0x9d,0x1b,0xdb,0xe7,0x58,0x98,0xb5,0x09,0x5a,0xf7,0xb2
  };
  u3_weak by = _cj_object_constructor(u3r_at(6103, layer), c3__by);
  if ( by == u3_none ) return 0;
  // The axes of got and get in the door are 701 and 764.
  u3_weak got = _cj_object_constructor(u3r_at(445, by), 0);
  u3_weak get = _cj_object_constructor(u3r_at(508, by), c3__get);
  u3_weak need = _cj_object_constructor(u3r_at(1502, layer), c3__need);
  if ( get == u3_none || need == u3_none || !_cj_object_code(got, 1222283564, got_hash) ||
       !_cj_object_plain(got) || !_cj_object_parent(by) ||
       !_cj_object_parent(get) || !_cj_object_parent(need) ) return 0;

  u3_noun door = u3nt(u3k(by), 0, u3k(layer));
  u3_noun getter = u3nt(u3k(get), 0, u3k(door));
  u3_noun unwrap = u3nt(u3k(need), 0, u3k(layer));
  u3_weak lib = _cj_object_location(layer, 0), map = _cj_object_location(door, c3__by);
  u3_weak find = _cj_object_location(getter, c3__get), unit = _cj_object_location(unwrap, c3__need);
  const u3j_harm* get_arm = u3j_gate_fixed_driver(getter);
  const u3j_harm* need_arm = u3j_gate_fixed_driver(unwrap);
  c3_t match = lib != u3_none && map != u3_none && find != u3_none && unit != u3_none &&
               _cj_object_interpreted(lib, 6103) && _cj_object_interpreted(lib, 1502) &&
               _cj_object_interpreted(map, 701) && _cj_object_interpreted(map, 764) &&
               get_arm && get_arm->fun_f == u3wdb_get && need_arm && need_arm->fun_f == u3wb_need;
  if ( lib != u3_none ) u3z(lib);
  if ( map != u3_none ) u3z(map);
  if ( find != u3_none ) u3z(find);
  if ( unit != u3_none ) u3z(unit);
  u3z(unwrap);
  u3z(getter);
  u3z(door);
  if ( match ) {
    u3m_hold();
    kid->object.get = get_arm;
    kid->object.need = need_arm;
    kid->object.layer = (c3y == u3a_is_ancestor(u3R, layer)) ? layer : 0;
    u3m_hold_done();
  }
  return match;
}

static c3_t
_cj_object_live(const u3a_child_road* kid)
{
  return kid->object.get->liv == c3y && kid->object.get->ice == c3y &&
         kid->object.need->liv == c3y && kid->object.need->ice == c3y;
}

// Recursion reconstructs [same-battery map factory remaining-schema context].
// Verify the two literal constructors in the actual caller before unrolling it.
static c3_t
_cj_object_recurs(u3a_child_road* kid, u3_noun core, u3_noun bat)
{
  u3_weak caller = u3r_at(62, core), create = u3r_at(64446, core);
  u3_weak factory = u3r_at(14, core);
  if ( create == u3_none || caller == u3_none || factory == u3_none ) return 0;
  if ( kid->object.caller == caller && kid->object.constructor == create &&
       kid->object.factory == factory ) return 1;
  u3_weak inner = _cj_object_constructor(create, 0);
  u3_weak result = _cj_object_constructor(inner, 0);
  if ( result == u3_none || c3n == u3r_sing(inner, factory) || c3n == u3r_sing(result, bat) ||
       !_cj_object_plain(caller) || !_cj_object_plain(factory) || !_cj_object_plain(bat) ) return 0;
  if ( c3y == u3a_is_ancestor(u3R, caller) && c3y == u3a_is_ancestor(u3R, create) &&
       c3y == u3a_is_ancestor(u3R, factory) ) {
    u3m_hold();
    kid->object.caller = caller;
    kid->object.constructor = create;
    kid->object.factory = factory;
    u3m_hold_done();
  }
  return 1;
}

static u3_noun
_cj_object_frame(u3_noun core, u3_noun original, u3_noun schema)
{
  return original == schema ? u3k(core) : u3i_edit(u3k(core), 30, u3k(schema));
}

static u3_weak
_cj_object_read(u3_noun core)
{
  if ( !u3R->par_p || c3n == u3du(core) ||
       (u3C.wag_h & (u3o_trace | u3o_debug_cpu | u3o_debug_ram)) ) return u3_none;
  u3a_child_road* kid = (u3a_child_road*)u3R;
  if ( kid->object.running ) return u3_none;
  c3_d gen = u3j_registry_generation();
  if ( kid->object.generation != gen || kid->object.flags != u3C.wag_h ) {
    u3m_hold();
    memset(&kid->object, 0, sizeof(kid->object));
    kid->object.generation = gen;
    kid->object.flags = u3C.wag_h;
    u3m_hold_done();
  }
  u3_noun bat = u3h(core);
  if ( c3n == u3du(bat) ) return u3_none;
  if ( kid->object.battery != bat ) {
    if ( !_cj_object_formula(bat) ) return u3_none;
    if ( c3y == u3a_is_ancestor(u3R, bat) ) kid->object.battery = bat;
  }
  u3_weak schema = u3r_at(30, core), map = u3r_at(6, core), layer = u3r_at(32767, core);
  if ( schema == u3_none || c3n == u3du(schema) || map == u3_none || layer == u3_none ||
       c3n == u3du(layer) ||
       (u3t(schema) && !_cj_object_recurs(kid, core, bat)) ) return u3_none;
  if ( kid->object.layer != layer && !_cj_object_lookup(kid, layer) ) return u3_none;
  if ( gen != u3j_registry_generation() || !_cj_object_live(kid) ) return u3_none;

  u3_noun original = schema, previous = schema, value = 0, product = 0, *end = &product;
  u3n_arm_effect();
  kid->object.running = 1;
  while ( 1 ) {
    u3_noun entry, rest, key, gate;
    if ( c3n == u3r_cell(schema, &entry, &rest) || c3n == u3r_cell(entry, &key, &gate) ||
         c3n == u3ud(key) || c3n == u3du(gate) || c3n == u3du(u3t(gate)) ) break;
    u3_weak item = _tree_find_mode(map, key, 1, 1);
    if ( item == u3_none ) break;
    u3_noun caller = _cj_object_frame(core, original, schema);
    u3t_push_hint(c3__mean, u3nc(u3k(u3r_at(7637, bat)), caller));
    value = u3n_slam_on(u3k(gate), u3k(u3t(item)));
    u3t_drop();
    if ( !rest ) {
      *end = value;
      kid->object.running = 0;
      return product;
    }
    u3_noun *head, *tail;
    *end = u3i_defcons(&head, &tail);
    *head = value;
    *tail = 0;
    end = tail;
    previous = schema;
    schema = rest;
    if ( gen != u3j_registry_generation() || kid->object.flags != u3C.wag_h ||
         !_cj_object_live(kid) ) break;
  }
  if ( end == &product ) product = u3_none;
  else {
    // Run the continuation after the last completed converter exactly once.
    u3_noun frame = _cj_object_frame(core, original, previous);
    *end = u3n_nock_on(u3nc(u3k(value), frame), u3k(u3r_at(3839, bat)));
  }
  kid->object.running = 0;
  return product;
}
