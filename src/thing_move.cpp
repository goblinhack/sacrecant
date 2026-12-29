//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_fpoint.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tile.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include <cstdint>

//
// Handles manual and mouse follow moves
//
[[nodiscard]] auto thing_move_to(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool
{
  TRACE();
  if (compiler_unused) {
    THING_DBG(g, v, l, me, "move to (%d,%d)", to.x, to.y);
  }

  if (is_oob(to)) [[unlikely]] {
    return false;
  }

  const auto at = thing_at(g, v, l, me);
  if (to == at) {
    return false;
  }

  const auto delta = to - at;

  if (thing_is_wooden_leg(g, v, l, me)) {
    if (! thing_is_jumping(me)) {
      return thing_jump_to(g, v, l, me, to);
    }
  }

  //
  // We call moving-to when the move cannot fail
  //
  thing_on_moving_to(g, v, l, me, to);
  (void) thing_pop(g, v, me);

  spoint pix_at;
  pix_at.x = at.x * TILE_WIDTH;
  pix_at.y = at.y * TILE_HEIGHT;

  thing_pix_at_set(g, v, l, me, pix_at);
  thing_moving_from_set(me, at);
  thing_at_set(g, v, l, me, to);

  //
  // The move is complete now
  //
  (void) thing_push(g, v, l, me);
  thing_on_moved(g, v, l, me);

  //
  // Interpolate the move
  //
  thing_is_moving_set(g, v, l, me);

  //
  // If we're an engulfer, move the unlucky engulfed things inside us along with us as we move
  //
  if (thing_is_able_to_engulf(me)) {
    FOR_ALL_THINGS_AT(g, v, l, it, at)
    {
      if (thing_is_engulfed(it)) {
        THING_DBG(g, v, l, it, "is engulfed and needs to follow the engulfer");

        if (! thing_move_to(g, v, l, it, to)) {
          THING_DBG(g, v, l, it, "is engulfed but could not be moved");
          (void) thing_is_engulfed_try_unset(g, v, l, it);
        }
      }
    }
  }

  //
  // Move all minions
  //
  if (thing_is_mob(me)) {
    thing_mob_move_minions_offset(g, v, l, me, delta);
  }

  //
  // Move all followers
  //
  if (thing_is_leader(g, v, l, me)) {
    thing_leader_move_followers_offset(g, v, l, me, delta);
  }

  FOR_ALL_HOOKS(g, v, l, me, hook)
  {
    THING_DBG(g, v, l, me, "move hooks");
    TRACE_INDENT();
    THING_DBG(g, v, l, hook, "move hook");
    TRACE_INDENT();

    (void) thing_move_to(g, v, l, hook, to);

    FOR_ALL_FOLLOWERS(g, v, l, hook, follower)
    {
      if (thing_is_monst(follower)) {
        continue;
      }

      THING_DBG(g, v, l, hook, "move followers");
      TRACE_INDENT();
      THING_DBG(g, v, l, follower, "move follower");
      TRACE_INDENT();

      (void) thing_move_to(g, v, l, follower, to);
    }
  }

  return true;
}

//
// Handles shoving to a location. We can't move there yet.
//
[[nodiscard]] auto thing_shove_to(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool
{
  TRACE();

  if (is_oob(to)) [[unlikely]] {
    return false;
  }

  auto at = thing_at(g, v, l, me);
  if (to == at) {
    return false;
  }

  auto ret = thing_shove_handle(g, v, l, me, to);
  if (ret) {
    THING_DBG(g, v, l, me, "shoved");
  } else {
    THING_DBG(g, v, l, me, "failed to shove");
  }

  return ret;
}

//
// Handles immediate moves even across levels.
//
// This is used for teleporting, falling etc...
//
[[nodiscard]] auto thing_warp_to(Gamep g, Levelsp v, Levelp new_level, Thingp me, bpoint to) -> bool
{
  THING_DBG(g, v, new_level, me, "warp to @%d,%d", to.x, to.y);

  TRACE_INDENT();

  if (is_oob(to)) [[unlikely]] {
    thing_err(g, v, new_level, me, "warp to oob %d,%d", to.x, to.y);
    return false;
  }

  bool  did_level_changed_for_player = false;
  auto *old_level                    = thing_level(g, v, me);
  if (old_level == nullptr) [[unlikely]] {
    thing_err(g, v, new_level, me, "warp to oob %d,%d, failed, no old level", to.x, to.y);
    return false;
  }

  if (new_level != old_level) {
    LEVEL_DBG(g, v, new_level, "warp to this level");
  }

  //
  // Need to reset vision when leaving a level
  //
  if (thing_is_player(me)) {
    if (old_level != new_level) {
      did_level_changed_for_player = true;
    }
  }

  //
  // Check if already present at the destination.
  //
  const auto at = thing_at(g, v, thing_level(g, v, me), me);
  if ((new_level == old_level) && (to == at)) {
    //
    // No need to pop. If might be an inventory item though, so make sure and push
    // it onto the map after this check.
    //
  } else {
    //
    // If the player is following a path and we teleport warp, then we want to stop
    // following that path.
    //
    if (thing_is_player(me)) {
      player_state_change(g, v, old_level, PLAYER_STATE_NORMAL);
    }

    //
    // Complete the current move
    //
    thing_move_finish(g, v, old_level, me);

    //
    // Remove from the current level or position
    //
    (void) thing_pop(g, v, me);
  }

  spoint pix_at;
  pix_at.x = at.x * TILE_WIDTH;
  pix_at.y = at.y * TILE_HEIGHT;

  THING_DBG(g, v, new_level, me, "set new location");
  TRACE_INDENT();

  thing_pix_at_set(g, v, new_level, me, pix_at);
  thing_at_set(g, v, new_level, me, to);

  //
  // For newly spawned things, like a beam_weapon weapon, we do not want to see interpolation else
  // the thing will glide over the level to the new location
  //
  thing_moving_from_set(me, to);

  //
  // Join the level.
  //
  (void) thing_push(g, v, new_level, me);

  //
  // Need to update with the new pixel position
  //
  thing_update_pos(g, v, new_level, me);

  //
  // For a time period e.g. post teleport, we want to ignore mouse moves until the player is
  // centered once more.
  //
  if (thing_is_player(me)) {
    level_forced_auto_scroll(g, v, new_level);
  }

  //
  // Enter the new level callback. Do this after updating position so that light update works.
  //
  if (did_level_changed_for_player) {
    THING_DBG(g, v, new_level, me, "warped to @%d,%d with level change for player", to.x, to.y);
    TRACE_INDENT();

    //
    // Notify player
    //
    (void) level_changed_for_player(g, v, new_level->level_arr_idx);
  }

  //
  // In case of level change or teleport, need to update things
  //
  if (thing_is_player(me)) {
    //
    // Update minimaps and lighting
    //
    THING_DBG(g, v, new_level, me, "update visibility at destination");
    TRACE_INDENT();

    level_update_visibility(g, v, new_level);
  }

  new_level->is_tick_requested = true;

  THING_DBG(g, v, new_level, me, "moved to new location");
  TRACE_INDENT();

  //
  // Move all minions
  //
  if (thing_is_mob(me)) {
    thing_mob_warp_minions_to(g, v, old_level, new_level, me, at, to);
  }

  //
  // Move all followers
  //
  if (thing_is_able_to_be_a_leader(me)) {
    thing_leader_warp_followers_to(g, v, old_level, new_level, me, at, to);
  }

  FOR_ALL_HOOKS(g, v, new_level, me, hook)
  {
    THING_DBG(g, v, new_level, me, "move hooks");
    TRACE_INDENT();
    THING_DBG(g, v, new_level, hook, "move hook");
    TRACE_INDENT();

    (void) thing_warp_to(g, v, new_level, hook, to);

    FOR_ALL_FOLLOWERS(g, v, new_level, hook, follower)
    {
      if (thing_is_monst(follower)) {
        continue;
      }

      THING_DBG(g, v, new_level, hook, "move followers");
      TRACE_INDENT();
      THING_DBG(g, v, new_level, follower, "move follower");
      TRACE_INDENT();

      (void) thing_warp_to(g, v, new_level, follower, to);
    }
  }

  return true;
}

//
// Move to the next tile is completed. Need to stop interpolating.
// There could be more tiles to pop.
//
void thing_move_finish(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto *player_struct = thing_player_struct(g);
  if (player_struct == nullptr) [[unlikely]] {
    return;
  }

  //
  // Need to complete the interpolation or the thing will appear to be on
  // the previous tile
  //
  if (thing_is_moving(me)) {
    thing_interpolate(g, v, l, me, 1.0);
  }
  me->thing_dt = 0;

  auto at = thing_at(g, v, l, me);
  thing_moving_from_set(me, at);

  thing_is_lunging_set(g, v, l, me, false);
  thing_is_recoil_set(g, v, l, me, false);
  thing_is_teleporting_unset(g, v, l, me);
  thing_is_moving_unset(g, v, l, me);
  thing_is_jumping_unset(g, v, l, me);
  thing_is_thrown_unset(g, v, l, me, thing_owner(g, v, l, me));

  //
  // If we've gotten away from an engulfer, unset the state
  //
  if (! level_is_able_to_engulf_bool(g, v, l, at)) {
    (void) thing_is_engulfed_try_unset(g, v, l, me);
  }

  //
  // If we've gotten away from an ensarer, unset the state
  //
  if (! level_is_able_to_ensnare_bool(g, v, l, at)) {
    (void) thing_is_ensnared_try_unset(g, v, l, me);
  }

  thing_dmap(g, v, l, me);
  thing_update_pos(g, v, l, me);

  //
  // Check minions have not strayed too far
  //
  auto *mob = thing_minion_mob_get(g, v, l, me);
  if (mob != nullptr) {
    thing_mob_minions_kill_if_too_far(g, v, l, me);
  }

  //
  // Check followers have not strayed too far
  //
  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (leader != nullptr) {
    thing_leader_followers_kill_if_too_far(g, v, l, me);
  }
}

//
// Post init/warp, we need to update the position so we can determine the level draw bounds
//
void thing_update_pos(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto   real_at = thing_real_at(g, v, l, me);
  spoint pix_at;
  pix_at.x = (short) ((int) (real_at.x * (float) (TILE_WIDTH)));
  pix_at.y = (short) ((int) (real_at.y * (float) (TILE_HEIGHT)));
  thing_pix_at_set(g, v, l, me, pix_at);

  //
  // Update hidden status
  //
  if ((thing_is_blit_when_obscured_faded(me) || thing_is_blit_when_obscured_outline(me))
      && level_alive_is_blit_obscures(g, v, l, thing_at(g, v, l, me)) != nullptr) {
    thing_is_hidden_set(g, v, l, me, true);
  } else {
    thing_is_hidden_set(g, v, l, me, false);
  }
}

[[nodiscard]] auto thing_move_remaining(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }

  return me->_move_remaining;
}

[[nodiscard]] auto thing_move_remaining_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }
  return me->_move_remaining = (int16_t) (val);
}

[[nodiscard]] auto thing_move_remaining_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }
  return (me->_move_remaining = (int16_t) (me->_move_remaining + val));
}

[[nodiscard]] auto thing_move_remaining_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }
  if (me->_move_remaining - val <= 0) {
    return me->_move_remaining = 0;
  }
  return (me->_move_remaining = (int16_t) (me->_move_remaining - val));
}

[[nodiscard]] auto thing_moving_from(Thingp me) -> bpoint
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return {0, 0};
  }
  return me->_moving_from;
}

void thing_moving_from_set(Thingp me, const bpoint &val)
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return;
  }
  me->_moving_from = val;
}

//
// Return false to ignore this obstacle
//
[[nodiscard]] static auto thing_should_ignore_obstacle(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Ignore dead doors
  //
  if (thing_is_dead(obs)) {
    if (! thing_is_obs_when_dead(obs)) {
      return true;
    }
  }

  //
  // Ignore open doors
  //
  if (thing_is_openable(obs)) {
    if (thing_is_open(obs)) {
      return true;
    }
  }

  if (player_or_monst != nullptr) {
    if (thing_is_player(player_or_monst)) {
      if (thing_is_magic_wall(obs)) {
        //
        // Only ignore if we have keys
        //
        return thing_keys_carried(g, v, l, player_or_monst) != 0;
      }
    }

    //
    // e.g. a mob, monst, locked door vault and this is a wall walker, ensure we cannot pass
    //
    if (thing_is_obs_to_wall_walker(obs)) {
      if (thing_is_wall_walker(g, v, l, player_or_monst)) {
        return false;
      }
    }

    if (thing_is_wall(obs)) {
      if (thing_is_wall_walker(g, v, l, player_or_monst)) {
        return true;
      }
    }

    //
    // e.g. a vault and this is an ethereal monst, ensure we cannot pass
    //
    if (thing_is_obs_to_ethereal(obs)) {
      if (thing_is_ethereal(g, v, l, player_or_monst)) {
        return false;
      }
    }

    //
    // Check for flatness first. It is cheap, while levitating and flying have to search hooks and inventory.
    //
    if (thing_is_flat(obs)) {
      if (thing_is_levitating(g, v, l, player_or_monst) || thing_is_flying(g, v, l, player_or_monst)) {
        return true;
      }
    }
  }

  return false;
}

[[nodiscard]] auto thing_is_obs_to_movement(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_obs_to_movement) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_obs_to_movement) != 0;
}

[[nodiscard]] auto thing_is_obs_to_cursor_path(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_obs_to_cursor_path) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_obs_to_cursor_path) != 0;
}

[[nodiscard]] auto thing_is_obs_to_paths(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_obs_to_paths) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_obs_to_paths) != 0;
}

[[nodiscard]] auto thing_is_obs_to_jumping_onto(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_obs_to_jumping_onto) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  //
  // Allow players to land on chasms intentionally. Monsters don't want to.
  //
  if (thing_is_chasm(obs)) {
    if (thing_is_player(player_or_monst)) {
      return false;
    }
  }

  //
  // Allow engulfers to land on you
  //
  if (thing_is_able_to_be_engulfed(g, v, l, obs)) {
    if (thing_is_able_to_engulf(player_or_monst)) {
      return false;
    }
  }

  return tp_flag(thing_tp(obs), is_obs_to_jumping_onto) != 0;
}

[[nodiscard]] auto thing_is_obs_to_jumping_over(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_obs_to_jumping_over) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_obs_to_jumping_over) != 0;
}

[[nodiscard]] auto thing_is_cursor_path_warning(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_cursor_path_warning) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_cursor_path_warning) != 0;
}

[[nodiscard]] auto thing_is_cursor_path_hazard(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_cursor_path_hazard) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_cursor_path_hazard) != 0;
}

[[nodiscard]] auto thing_is_cursor_path_jump_over(Gamep g, Levelsp v, Levelp l, Thingp obs, Thingp player_or_monst) -> bool
{
  TRACE_DEBUG();

  if (obs == nullptr) [[unlikely]] {
    no_thing_pointer();
    return true;
  }

  //
  // Most things fail this cheap test, so do it before the obstacle filter
  //
  if (tp_flag(thing_tp(obs), is_cursor_path_jump_over) == 0) {
    return false;
  }

  if (thing_should_ignore_obstacle(g, v, l, obs, player_or_monst)) {
    return false;
  }

  return tp_flag(thing_tp(obs), is_cursor_path_jump_over) != 0;
}

[[nodiscard]] auto thing_is_needs_move_confirm(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(me), is_needs_move_confirm) != 0;
}

[[nodiscard]] auto thing_is_able_to_move_diagonally(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }

  if (thing_is_blocker_movement(g, v, l, me)) {
    return false;
  }

  return tp_flag(thing_tp(me), is_able_to_move_diagonally) != 0;
}

[[nodiscard]] auto thing_is_able_to_move(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }

  if (thing_is_blocker_movement(g, v, l, me)) {
    return false;
  }

  return tp_flag(thing_tp(me), is_able_to_move) != 0;
}
