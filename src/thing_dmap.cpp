//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_dmap.hpp"
#include "my_game_defs.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>

[[nodiscard]] auto thing_is_dmap(Gamep g, Levelsp v, Levelp l, Thingp t) -> bool
{
  TRACE_DEBUG();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }

  if (thing_leader_follower_count_get(g, v, l, t) > 0) {
    return true;
  }

  return tp_flag(thing_tp(t), is_dmap) != 0;
}

//
// Get the dmap associated with the thing
//
[[nodiscard]] auto thing_get_dmap(Gamep g, Levelsp v, Levelp l, Thingp me) -> Dmap *
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return nullptr;
  }

  if (compiler_unused) {
    THING_DBG(g, v, l, me, "dmap id %08x", ext->dmap_id);
  }

  auto *dmap = thing_dmap_struct(g, v, me);
  if (dmap == nullptr) [[unlikely]] {
    return nullptr;
  }

  return &dmap->dmap;
}

//
// Create a dmap for a player, mob, monst etc... with the thing itself being the target.
// This serves as a way for monsters to reach the player, mob etc...
//
void thing_dmap(Gamep g, Levelsp v, Levelp l, Thingp me, bool reverse)
{
  TRACE();

  if (! thing_is_dmap(g, v, l, me)) {
    return;
  }

  if (thing_is_dead(me)) {
    return;
  }

  if (! level_is_player_level(g, v, l)) {
    return;
  }

  int8_t minx = 0;
  int8_t miny = 0;
  int8_t maxx = MAP_WIDTH - 1;
  int8_t maxy = MAP_HEIGHT - 1;

  auto at = thing_at(g, v, l, me);

  if (thing_is_player(me)) {
    //
    // Need to dmap with the full map
    //
  } else {
    //
    // Only need enough for followers etc to find us
    //
    int8_t radius = 0;

    FOR_ALL_MINIONS(g, v, l, me, minion) { radius = std::max(radius, (int8_t) (thing_distance_minion_from_mob_max(g, v, l, minion))); }

    FOR_ALL_FOLLOWERS(g, v, l, me, follower)
    {
      radius = std::max(radius, (int8_t) (thing_distance_follower_from_leader_max(g, v, l, follower)));
    }

    if (radius != 0) {
      minx = at.x - radius;
      maxx = at.x + radius;
      miny = at.y - radius;
      maxy = at.y + radius;

      minx = std::max(minx, (int8_t) (0));
      miny = std::max(miny, (int8_t) (0));
      maxx = std::min(maxx, (int8_t) (MAP_WIDTH - 1));
      maxy = std::min(maxy, (int8_t) (MAP_HEIGHT - 1));
    }
  }

  auto *dmap = thing_dmap_struct(g, v, me);
  if (dmap == nullptr) [[unlikely]] {
    return;
  }

  memset(&dmap->dmap.val, DMAP_IS_PASSABLE, sizeof(dmap->dmap));

  //
  // maxx/maxy are the last valid map indices, so the loops must include them. Else the
  // last row and column are never checked and are always treated as passable.
  //
  for (auto y = miny; y <= maxy; y++) {
    for (auto x = minx; x <= maxx; x++) {
      bpoint const p(x, y);

      if (! thing_can_move_to_ai(g, v, l, me, p)) {
        dmap->dmap.val[ x ][ y ] = DMAP_IS_WALL;
      }
    }
  }

  auto target = thing_at(g, v, l, me);
  if (reverse) {
    dmap->dmap.val[ target.x ][ target.y ] = DMAP_IS_GOAL_REVERSE;
  } else {
    dmap->dmap.val[ target.x ][ target.y ] = DMAP_IS_GOAL;
  }

  auto dmap_start = bpoint(minx, miny);
  auto dmap_end   = bpoint(maxx, maxy);

  if (compiler_unused) {
    dmap_print(&dmap->dmap, target, dmap_start, dmap_end);
  }

  auto start = game_time_ms();

  if (reverse) {
    dmap_process_reverse(&dmap->dmap, dmap_start, dmap_end);
  } else {
    dmap_process(&dmap->dmap, dmap_start, dmap_end);
  }

  if (compiler_unused) {
    THING_DBG(g, v, l, me, "thing dmap");
    dmap_print(&dmap->dmap, target, dmap_start, dmap_end);
  }

  auto end = game_time_ms();

  if ((end - start) != 0) {
    if (g_thread_id == MAIN_THREAD) {
      THING_DBG(g, v, l, me, "dmap took %u ms", end - start);
    }
  }
}
