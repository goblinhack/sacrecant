//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_fov_map.hpp"
#include "my_fov_map_inlines.hpp"
#include "my_game_defs.hpp"
#include "my_game_inlines.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <cstdint>
#include <string>

//
// Something blocking the fov?
//
[[nodiscard]] auto tp_vision_blocker(Gamep g, Levelsp v, Levelp l, Thingp me, Tpp it) -> bool
{
  //
  // Some monsters can see through walls
  //
  if (thing_is_able_to_see_through_walls(me)) {
    if (tp_is_wall(it)) {
      return false;
    }
  }

  //
  // Monsters can see through secret doors
  //
  if (thing_is_monst(me)) {
    if (tp_is_door_secret(it)) {
      return false;
    }
  }

  //
  // See invisible?
  //
  if (tp_is_invisible(it)) {
    if (! thing_is_able_to_see_invisible(me)) {
      return false;
    }
  }

  if (tp_is_obs_to_vision(it)) {
    //
    // Things that are submerged should not block you, if you are less submerged
    //
    auto sub_it = 0;
    auto sub_me = thing_submerged_pct(me);

    if ((sub_it != 0) && (sub_me != 0)) {
      if (sub_it >= sub_me) {
        return false;
      }
    }
    return true;
  }

  return false;
}

//
// Something blocking the fov?
//
[[nodiscard]] auto thing_vision_blocker(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp it) -> bool
{
  //
  // Some monsters can see through walls
  //
  if (thing_is_able_to_see_through_walls(me)) {
    if (thing_is_wall(it)) {
      return false;
    }
  }

  //
  // Monsters can see through secret doors
  //
  if (thing_is_monst(me)) {
    if (thing_is_door_secret(it)) {
      return false;
    }
  }

  //
  // Dead foliage should not block
  //
  if (thing_is_dead(it)) {
    return false;
  }

  //
  // Open doors should not block
  //
  if (thing_is_open(it)) {
    return false;
  }

  //
  // See invisible?
  //
  if (thing_is_invisible(g, v, l, it)) {
    if (! thing_is_able_to_see_invisible(me)) {
      return false;
    }
  }

  if (thing_is_obs_to_vision(it)) {
    //
    // Things that are submerged should not block you, if you are less submerged
    //
    auto sub_it = thing_submerged_pct(it);
    auto sub_me = thing_submerged_pct(me);

    if ((sub_it != 0) && (sub_me != 0)) {
      if (sub_it >= sub_me) {
        return false;
      }
    }
    return true;
  }

  return false;
}

void thing_vision_reset(Gamep g, Levelsp v, Levelp l, Thingp t)
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, t);
  if (ext != nullptr) {
    ext->has_seen = {{0}};
    ext->can_see  = {{0}};
  }

  if (thing_is_player(t)) {
    auto *light = thing_player_struct(g);
    if (light != nullptr) {
      light->is_lit = {{0}};
    }
  }
}

[[nodiscard]] auto thing_vision_can_see_tile(Gamep g, Levelsp v, Levelp l, Thingp t, bpoint p) -> bool
{
  TRACE_DEBUG();

  auto *ext = thing_ext_struct(g, v, t);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (is_oob(p)) [[unlikely]] {
    return false;
  }

  //
  // Check the thing is on the same level.
  //
  auto *t_level = game_level_get(g, v, t->level_arr_idx);
  if ((t_level != nullptr) && (t_level != l)) {
    return false;
  }

  return (uint32_t) (fov_map_get(&ext->can_see, (uint8_t) (p.x), (uint8_t) (p.y))) != 0U;
}

void thing_can_see_dump(Gamep g, Levelsp v, Levelp l, Thingp t)
{
  auto *ext = thing_ext_struct(g, v, t);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  THING_DBG(g, v, l, t, "can see:");
  TRACE_INDENT();

  for (auto y = 0; y < MAP_HEIGHT; y++) {
    std::string debug;
    for (auto x = 0; x < MAP_WIDTH; x++) {
      bpoint const p(x, y);

      auto target = thing_monst_target(g, v, l, t);
      if (target.is_set != 0U) {
        if (p == target.target_at) {
          debug += "G";
          continue;
        }
      }

      if (thing_is_player(t)) {
        debug += "@";
        continue;
      }

      if (p == thing_at(g, v, l, t)) {
        debug += "m";
        continue;
      }

      if (level_is_wall_bool(g, v, l, p)) {
        debug += "#";
        continue;
      }

      if ((uint32_t) (fov_map_get(&ext->can_see, (uint8_t) (p.x), (uint8_t) (p.y))) != 0U) {
        debug += "*";
        continue;
      }

      if ((uint32_t) (fov_map_get(&ext->has_seen, (uint8_t) (p.x), (uint8_t) (p.y))) != 0U) {
        debug += "o";
        continue;
      }

      debug += ".";
    }

    THING_DBG(g, v, l, t, "can see: %s", debug.c_str());
  }
  THING_DBG(g, v, l, t, "-");
}

void thing_has_seen_dump(Gamep g, Levelsp v, Levelp l, Thingp t)
{
  auto *ext = thing_ext_struct(g, v, t);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  THING_DBG(g, v, l, t, "has seen:");
  TRACE_INDENT();

  for (auto y = 0; y < MAP_HEIGHT; y++) {
    std::string debug;
    for (auto x = 0; x < MAP_WIDTH; x++) {
      bpoint const p(x, y);

      if (p == thing_at(g, v, l, t)) {
        debug += "@";
        continue;
      }

      if (level_is_wall_bool(g, v, l, p)) {
        debug += "#";
        continue;
      }

      if ((uint32_t) (fov_map_get(&ext->has_seen, (uint8_t) (p.x), (uint8_t) (p.y))) != 0U) {
        debug += "*";
        continue;
      }

      debug += ".";
    }

    THING_DBG(g, v, l, t, "has seen: %s", debug.c_str());
  }
}

void thing_vision_calculate(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto max_radius = thing_distance_vision(g, v, l, me);
  if (max_radius == 0) {
    return;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  FovContext ctx;

  ctx.g                  = g;
  ctx.v                  = v;
  ctx.l                  = l;
  ctx.me                 = me;
  ctx.pov                = thing_at(g, v, l, me);
  ctx.thing_at_in_pixels = thing_pix_at(me);
  ctx.max_radius         = max_radius;
  ctx.can_see_tile       = &ext->can_see;
  ctx.has_seen_tile      = &ext->has_seen;

  if (thing_is_player(me)) {
    ctx.light_walls = true; // Needed for ascii mode
  } else {
    ctx.light_walls = false; // If this is set, monsters will be able to see through foliage at the edge of vision
  }

  level_fov(ctx);

  IF_DEBUG2
  {
    if (compiler_unused) {
      THING_DBG(g, v, l, me, "dir %s", ThingDirType_to_string(me->dir).c_str());
      thing_can_see_dump(g, v, l, me);
    }
  }
}

[[nodiscard]] auto thing_distance_vision(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  auto d = ext->_distance_vision;
  if (d == 0) {
    return d;
  }

  if (! level_is_boss_level(g, v, l)) {
    //
    // Reduce vision in some biomes
    //
    if (thing_is_player(me)) {
      switch (level_to_biome(g, v, l)) {
        case BIOME_DUNGEON :    break;
        case BIOME_BOGLAND :    d /= 4; break;
        case BIOME_NETHERVOID : break;
        case BIOME_GRAVEYARD :  break;
        case BIOME_UNDERHELL :  d /= 2; break;
        case BIOME_NONE :       [[fallthrough]];
        case BIOME_ENUM_MAX :   break;
      }
    }
  }

  if (thing_is_myopic(g, v, l, me)) {
    d /= 8;
  }

  if (d == 0) {
    d = 1;
  }

  return d;
}

[[nodiscard]] auto thing_distance_vision_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return ext->_distance_vision = (int8_t) (val);
}

[[nodiscard]] auto thing_distance_vision_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return (ext->_distance_vision = (int8_t) (ext->_distance_vision + val));
}

[[nodiscard]] auto thing_distance_vision_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  if ((int) (ext->_distance_vision) - val <= 0) {
    return ext->_distance_vision = 0;
  }

  return (ext->_distance_vision = (int8_t) (ext->_distance_vision - val));
}

[[nodiscard]] auto thing_is_vision_360_degrees(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  if (tp_flag(thing_tp(me), is_vision_360_degrees) != 0) {
    return true;
  }

  FOR_ALL_HOOKS(g, v, l, me, hook)
  {
    if (thing_is_vision_360_degrees(g, v, l, hook)) {
      return true;
    }
  }

  FOR_ALL_ACTIVE_ITEMS(g, v, l, me, item)
  {
    if (thing_is_vision_360_degrees(g, v, l, item)) {
      return true;
    }
  }

  return false;
}

[[nodiscard]] auto thing_is_vision_180_degrees(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  if (tp_flag(thing_tp(me), is_vision_180_degrees) != 0) {
    return true;
  }

  FOR_ALL_HOOKS(g, v, l, me, hook)
  {
    if (thing_is_vision_180_degrees(g, v, l, hook)) {
      return true;
    }
  }

  FOR_ALL_ACTIVE_ITEMS(g, v, l, me, item)
  {
    if (thing_is_vision_180_degrees(g, v, l, item)) {
      return true;
    }
  }

  return false;
}
