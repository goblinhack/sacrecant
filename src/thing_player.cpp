//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_fpoint.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_game_inlines.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_line.hpp"
#include "my_main.hpp"
#include "my_sound.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp" // NOLINT
#include "my_tp.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid_warning.hpp"
#include "my_wids.hpp"

#include <cstddef>
#include <cstdint>
#include <ranges>
#include <string>
#include <vector>

void no_thing_player_pointer()
{
  TRACE();

  err("no player pointer");
}

void thing_player_init(Gamep g)
{
  TRACE();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    ERR("no levels");
    return;
  }

  if (v->player_id == 0U) {
    ERR("no player");
    return;
  }
  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return;
  }

  player_state_change(g, v, l, PLAYER_STATE_NORMAL);
}

[[nodiscard]] auto thing_player_spawn(Gamep g, Levelsp v, Levelp l, Tpp tp, const bpoint at) -> bool
{
  TRACE();

  //
  // Spawn the player
  //
  auto *player = thing_spawn(g, v, l, tp, at);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  //
  // Add the chosen sacrifice
  //
  for (auto *chosen_sacrifice : game_chosen_sacrifice_get(g)) {
    if (thing_hook_add(g, v, l, player, chosen_sacrifice) == nullptr) {
      return false;
    }
  }

  //
  // Add the chosen boosts
  //
  for (auto *chosen_boost : game_chosen_boost_get(g)) {
    if (thing_hook_add(g, v, l, player, chosen_boost) == nullptr) {
      return false;
    }
  }

  //
  // Get all the sac_points from our sacrifices
  //
  FOR_ALL_SACRIFICES(g, v, l, player, sacrifice)
  { //
    (void) thing_sac_points_incr(g, v, l, player, thing_sac_points(g, v, l, sacrifice));
  }

  //
  // Get all the sac_points from our boosts
  //
  FOR_ALL_BOOSTS(g, v, l, player, boost)
  { //
    (void) thing_sac_points_incr(g, v, l, player, thing_sac_points(g, v, l, boost));
  }

  return true;
}

[[nodiscard]] auto thing_player(Gamep g) -> Thingp
{
  TRACE();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return nullptr;
  }

  if (v->player_id == 0U) {
    return nullptr;
  }

  return thing_find(g, v, v->player_id);
}

[[nodiscard]] auto thing_player_level(Gamep g) -> Levelp
{
  TRACE();

  auto *me = thing_player(g);
  if (me == nullptr) {
    return nullptr;
  }

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return nullptr;
  }

  return game_level_get(g, v, me->level_arr_idx);
}

//
// Replace the mouse path upon mouse down events
//
// Returns true if the path was replaced.
//
[[nodiscard]] static auto thing_player_replace_current_mouse_path(Gamep g, Levelsp v, Levelp l, Thingp player) -> bool
{
  THING_DBG(g, v, l, player, "replace current path");
  TRACE_INDENT();

  //
  // Need to recreate the path first, as the me may have moved since the last mouse move
  //
  level_cursor_path_recreate(g, v, l);

  //
  // Skip pointless recreates of the path
  //
  if (level_cursor_path_identical(g, v, l, player)) {
    THING_DBG(g, v, l, player, "identical path");
    return false;
  }

  player_state_change(g, v, l, PLAYER_STATE_PATH_REQUESTED);

  //
  // Apply the new path
  //
  if (! level_cursor_copy_mouse_path_to_player(g, v, l)) {
    THING_DBG(g, v, l, player, "failed to replace current path");
    return false;
  }

  THING_DBG(g, v, l, player, "replaced current path");
  TRACE_INDENT();

  (void) player_check_if_target_needs_move_confirm(g, v, l, player, v->cursor_at);

  return true;
}

//
// Pass the event to things for consumption e.g. doors
//
[[nodiscard]] static auto thing_player_pass_event_to_other_things(Gamep g, Levelsp v, Levelp l, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();

  FOR_ALL_THINGS_AT(g, v, l, it, v->cursor_at)
  {
    if (thing_mouse_down(g, v, l, it, x, y, (int) (button))) {
      //
      // Processed an event, like door closing
      //
      return true;
    }
  }

  return false;
}

//
// Return true on the event being consumed
//
[[nodiscard]] auto thing_player_mouse_down(Gamep g, Levelsp v, Levelp l, int x, int y, uint32_t button) -> bool // NOLINT
{
  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return true;
  }

  THING_DBG(g, v, l, player, "thing mouse down in: %s / %s", game_state_to_string(game_state(g)).c_str(),
            player_state_to_string(player_state(g, v)).c_str());
  TRACE_INDENT();

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET :
      {
        if (player != nullptr) {
          auto *item = thing_find(g, v, game_throw_id_get(g));
          if (item != nullptr) {
            if (! thing_throw_to(g, v, l, player, item, v->cursor_at)) {
              topcon(UI_WARN_FMT_STR "You failed to throw the item." UI_RESET_FMT);
              (void) sound_play(g, v, l, "error");
            }
          }
        }
        game_state_reset(g, "finished throwing");
      }
      break;
    case STATE_CHOOSE_SPELL_TARGET :
      {
        if (player != nullptr) {
          auto *e = game_spell_tmp_while_targeting_get(g);
          if (e != nullptr) {
            e->spell_info.target     = v->cursor_at;
            e->spell_info.target_set = true;
            if (! thing_spell_cast_target(g, v, l, e)) {
              topcon(UI_WARN_FMT_STR "You failed to cast the spell there." UI_RESET_FMT);
              (void) sound_play(g, v, l, "error");
            }
          }
        }
        game_state_reset(g, "finished casting");
      }
      break;
    case STATE_PLAYING :
      switch (player_state(g, v)) {
        case PLAYER_STATE_INIT :
          //
          // Player not initialized yet
          //
          break;
        case PLAYER_STATE_DEAD :
          //
          // No player mouse events when dead
          //
          break;
        case PLAYER_STATE_NORMAL :
          //
          // Give a chance to open/close doors first.
          //
          if (thing_player_pass_event_to_other_things(g, v, l, x, y, button)) {
            break;
          }

          //
          // Replace the mouse path
          //
          (void) thing_player_replace_current_mouse_path(g, v, l, player);
          break;
        case PLAYER_STATE_PATH_REQUESTED :
          //
          // Player wants to start following or replace the current path.
          //
          break;
        case PLAYER_STATE_MOVE_CONFIRM_REQUESTED :
          //
          // Wait for confirmation.
          //
          break;
        case PLAYER_STATE_FOLLOWING_PATH :
          //
          // Already following a path. Allow the player to change the path.
          //
          if (player != nullptr) {
            (void) thing_player_replace_current_mouse_path(g, v, l, player);
          }
          break;
        case PLAYER_STATE_ENUM_MAX : break;
      }
      break;
    case STATE_COLLECT_MENU :       [[fallthrough]];
    case STATE_DEAD_MENU :          [[fallthrough]];
    case STATE_STATISTICS_MENU :    [[fallthrough]];
    case STATE_GENERATED :          [[fallthrough]];
    case STATE_GENERATING :         [[fallthrough]];
    case STATE_INIT :               [[fallthrough]];
    case STATE_INVENTORY_MENU :     [[fallthrough]];
    case STATE_ITEM_MENU :          [[fallthrough]];
    case STATE_KEYBOARD_MENU :      [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :  [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU : [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU : [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :   [[fallthrough]];
    case STATE_SPELLBOOK_MENU :     [[fallthrough]];
    case STATE_LOAD_MENU :          [[fallthrough]];
    case STATE_LOADED :             [[fallthrough]];
    case STATE_MAIN_MENU :          [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :  [[fallthrough]];
    case STATE_QUIT_MENU :          [[fallthrough]];
    case STATE_QUITTING :           [[fallthrough]];
    case STATE_SAVE_MENU :          [[fallthrough]];
    case STATE_GAME_OVER_MENU :     [[fallthrough]];
    case STATE_THROW_MENU :         [[fallthrough]];
    case GAME_STATE_ENUM_MAX :      DBG("game motion, ignore, not playing"); return false;
  }

  //
  // Suppress mouse click
  //
  return false;
}

//
// Called per display loop
//
static void thing_player_cursor_loop(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  //
  // If the cursor moved, update what we see
  //
  if (game_request_to_update_cursor_get(g)) {
    level_cursor_path_recreate(g, v, l);
    level_cursor_describe(g, v, l);
    game_request_to_update_cursor_unset(g);
  }
}

//
// Called per display loop
//
void thing_player_event_loop(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  switch (game_state(g)) {
    case STATE_PLAYING :
    case STATE_CHOOSE_THROW_TARGET :
    case STATE_CHOOSE_SPELL_TARGET :
      //
      // If the me pressed the mouse, we need to apply the current cursor path and start moving.
      //
      switch (player_state(g, v)) {
        case PLAYER_STATE_INIT :
          //
          // Player not initialized yet
          //
          if (g_opt_level_select_menu) {
            thing_player_cursor_loop(g, v, l);
          }
          break;
        case PLAYER_STATE_DEAD :
          //
          // No moving when dead
          //
          break;
        case PLAYER_STATE_NORMAL :
          //
          // If the cursor moved, update what we see
          //
          thing_player_cursor_loop(g, v, l);
          break;
        case PLAYER_STATE_PATH_REQUESTED :
          //
          // Player wants to start following or replace the current path.
          //
          (void) level_cursor_copy_mouse_path_to_player(g, v, l);
          break;
        case PLAYER_STATE_MOVE_CONFIRM_REQUESTED :
          //
          // Wait for confirmation.
          //
          break;
        case PLAYER_STATE_FOLLOWING_PATH :
          //
          // Already following a path. Allow the player to mouse around looking for
          // a better path while moving.
          //
          thing_player_cursor_loop(g, v, l);
          break;
        case PLAYER_STATE_ENUM_MAX : break;
      }
      break;
    case STATE_GAME_OVER_MENU :     [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :  [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU : [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU : [[fallthrough]];
    case STATE_STATISTICS_MENU :    [[fallthrough]];
    case STATE_DEAD_MENU :
      //
      // If the cursor moved, update what we see
      //
      thing_player_cursor_loop(g, v, l);
      break;
    case STATE_INIT :              [[fallthrough]];
    case STATE_MAIN_MENU :         [[fallthrough]];
    case STATE_QUITTING :          [[fallthrough]];
    case STATE_MOVE_WARNING_MENU : [[fallthrough]];
    case STATE_KEYBOARD_MENU :     [[fallthrough]];
    case STATE_LOAD_MENU :         [[fallthrough]];
    case STATE_LOADED :            [[fallthrough]];
    case STATE_SAVE_MENU :         [[fallthrough]];
    case STATE_QUIT_MENU :         [[fallthrough]];
    case STATE_INVENTORY_MENU :    [[fallthrough]];
    case STATE_COLLECT_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :        [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :  [[fallthrough]];
    case STATE_SPELLBOOK_MENU :    [[fallthrough]];
    case STATE_ITEM_MENU :         [[fallthrough]];
    case STATE_GENERATING :        [[fallthrough]];
    case STATE_GENERATED :         [[fallthrough]];
    case GAME_STATE_ENUM_MAX :     break;
  }
}

[[nodiscard]] auto player_state_to_string(PlayerStateType state) -> std::string
{
  TRACE();
  return PlayerStateType_to_string(state);
}

[[nodiscard]] auto player_state(Gamep g, Levelsp v) -> PlayerStateType
{
  TRACE();
  return v->_player_state;
}

void player_state_change(Gamep g, Levelsp v, Levelp l, PlayerStateType new_state)
{
  TRACE();

  auto *me = thing_player(g);
  if (me == nullptr) {
    return;
  }

  auto old_state = v->_player_state;

  if (v->_player_state == new_state) {
    return;
  }

  switch (old_state) {
    case PLAYER_STATE_INIT :
      //
      // Player not initialized yet
      //
      player_move_requests_reset(g, v);
      break;
    case PLAYER_STATE_DEAD :
      //
      // Player is dead.
      //
      return;
    case PLAYER_STATE_NORMAL :
      //
      // Replace the mouse path
      //
      break;
    case PLAYER_STATE_PATH_REQUESTED :
      //
      // Player wants to start following or replace the current path.
      //
      break;
    case PLAYER_STATE_MOVE_CONFIRM_REQUESTED :
      //
      // Wait for confirmation.
      //
      break;
    case PLAYER_STATE_FOLLOWING_PATH :
      //
      // Already following a path, stick to it until completion.
      //
      break;
    case PLAYER_STATE_ENUM_MAX : break;
  }

  //
  // Set here to stop recursion.
  //
  v->_player_state = new_state;

  //
  // Why oh why change state
  //
  THING_DBG(g, v, l, me, "player state change: %s -> %s", player_state_to_string(old_state).c_str(), player_state_to_string(new_state).c_str());
  TRACE_INDENT();

  switch (new_state) {
    case PLAYER_STATE_INIT :
      //
      // Player not initialized yet
      //
      break;
    case PLAYER_STATE_DEAD :
      //
      // No need of a mouse path when dead.
      //
      level_cursor_path_reset(g, v, l);

      player_move_requests_reset(g, v);
      break;
    case PLAYER_STATE_NORMAL :
      //
      // If we're hit while moving, we return to this state and so need to clear the mouse path
      //
      level_cursor_path_reset(g, v, l);

      if (old_state == PLAYER_STATE_FOLLOWING_PATH) {
        //
        // Only auto scroll at the start and end of moving
        //
        v->requested_auto_scroll = true;
      }
      break;
    case PLAYER_STATE_PATH_REQUESTED :
      //
      // Player wants to start following or replace the current path.
      //
      break;
    case PLAYER_STATE_MOVE_CONFIRM_REQUESTED :
      //
      // Wait for confirmation.
      //
      break;
    case PLAYER_STATE_FOLLOWING_PATH :
      //
      // Already following a path, stick to it until completion.
      //
      if (old_state != PLAYER_STATE_FOLLOWING_PATH) {
        //
        // Only auto scroll at the start and end of moving
        //
        v->requested_auto_scroll = true;
      }
      break;
    case PLAYER_STATE_ENUM_MAX : break;
  }
}

//
// Return true on the event being consumed
//
static void player_check_if_target_needs_move_confirm_callback(Gamep g, bool val)
{
  if (val) {
    game_state_change(g, STATE_PLAYING, "callback: got 'Yes' warning confirmation");
  } else {
    game_state_change(g, STATE_PLAYING, "callback: got 'No' warning confirmation");
  }

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return;
  }

  auto *me = thing_player(g);
  if (me == nullptr) {
    return;
  }

  auto at = thing_at(g, v, l, me);

  if (val) {
    THING_DBG(g, v, l, me, "callback: got 'Yes' warning confirmation");
  } else {
    THING_DBG(g, v, l, me, "callback: got 'No' warning confirmation");
  }
  TRACE_INDENT();

  switch (player_state(g, v)) {
    case PLAYER_STATE_INIT :
      //
      // Player not initialized yet
      //
      break;
    case PLAYER_STATE_DEAD :
      //
      // Player is dead
      //
      return;
    case PLAYER_STATE_NORMAL :
      //
      // Replace the mouse path
      //
      break;
    case PLAYER_STATE_PATH_REQUESTED :
      //
      // Player wants to start following or replace the current path.
      //
      break;
    case PLAYER_STATE_MOVE_CONFIRM_REQUESTED :
      //
      // Wait for confirmation.
      //
      if (val) {
        //
        // Player accepted
        //
        THING_DBG(g, v, l, me, "player confirmed move, path size %d", thing_move_path_size(g, v, l, me));
        TRACE_INDENT();

        thing_move_path_dump(g, v, l, me);
        thing_move_path_confirm(g, v, l, me);

        //
        // We can be called here for jumps and move confirm requests
        //
        bpoint move_next {};
        if (thing_move_path_peek(g, v, l, me, move_next)) {
          if (! adjacent(move_next, at)) {
            //
            // If not adjacent, this is hopefully a jump confirm request
            //
            THING_DBG(g, v, l, me, "player confirmed jump");
            TRACE_INDENT();
            (void) thing_jump_to(g, v, l, me, move_next);
            (void) level_tick_begin_requested(g, v, l, "player confirmed a jump");
          } else {
            //
            // Else just a confirmed move
            //
            THING_DBG(g, v, l, me, "player confirmed move");
            TRACE_INDENT();
            player_state_change(g, v, l, PLAYER_STATE_FOLLOWING_PATH);
          }
        } else {
          //
          // Not sure how this happens
          //
          THING_DBG(g, v, l, me, "player confirmed move, but no move path");
          TRACE_INDENT();
          player_state_change(g, v, l, PLAYER_STATE_FOLLOWING_PATH);
        }
      } else {
        //
        // Player declined
        //
        THING_DBG(g, v, l, me, "player declined move");
        TRACE_INDENT();
        player_state_change(g, v, l, PLAYER_STATE_NORMAL);
        player_move_requests_reset(g, v);
      }
      break;
    case PLAYER_STATE_FOLLOWING_PATH :
      //
      // Already following a path, stick to it until completion.
      //
      break;
    case PLAYER_STATE_ENUM_MAX : break;
  }

  if (! val) {
    level_cursor_path_reset(g, v, l);
    thing_move_path_reset(g, v, l, me);
  }
}

//
// Return true on a popup confirming the request to move
//
// Boss level, no warning is given
//
[[nodiscard]] static auto player_check_if_target_needs_location_confirm(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool
{
  THING_DBG(g, v, l, me, "player move: check if needs move confirm (move path size %d)", thing_move_path_size(g, v, l, me));
  TRACE_INDENT();

  //
  // No hand holding on boss levels
  //
  if (level_is_boss_level(g, v, l)) {
    return false;
  }

  //
  // Double check before jumping in chasms or lava
  //
  if (! thing_is_ethereal(g, v, l, me) && ! thing_is_flying(g, v, l, me) && ! thing_is_levitating(g, v, l, me)) {
    if (level_is_needs_move_confirm_bool(g, v, l, to)) {
      if (level_is_chasm_bool(g, v, l, to)) {
        std::string const msg = "Do you really want to leap into a chasm?";
        player_state_change(g, v, l, PLAYER_STATE_MOVE_CONFIRM_REQUESTED);
        game_state_change(g, STATE_MOVE_WARNING_MENU, "need warning confirmation");
        if (g_opt_tests) {
          player_check_if_target_needs_move_confirm_callback(g, true);
        } else {
          wid_warning(g, msg, player_check_if_target_needs_move_confirm_callback);
        }
        return true;
      }

      if (level_alive_is_brazier(g, v, l, to) != nullptr) {
        std::string const msg = "Do you really want to kick over the brazier?";
        player_state_change(g, v, l, PLAYER_STATE_MOVE_CONFIRM_REQUESTED);
        game_state_change(g, STATE_MOVE_WARNING_MENU, "need warning confirmation");
        if (g_opt_tests) {
          player_check_if_target_needs_move_confirm_callback(g, true);
        } else {
          wid_warning(g, msg, player_check_if_target_needs_move_confirm_callback);
        }
        return true;
      }

      //
      // If not already in lava, warn about moving into it
      //
      if (! level_is_lava_bool(g, v, l, thing_at(g, v, l, me))) {
        if (level_is_lava_bool(g, v, l, to)) {
          if (! thing_is_immune_to(g, v, l, me, THING_EVENT_FIRE_DAMAGE)) {
            std::string const msg = "Do you really want to leap into lava?";
            player_state_change(g, v, l, PLAYER_STATE_MOVE_CONFIRM_REQUESTED);
            game_state_change(g, STATE_MOVE_WARNING_MENU, "need warning confirmation");
            if (g_opt_tests) {
              player_check_if_target_needs_move_confirm_callback(g, true);
            } else {
              wid_warning(g, msg, player_check_if_target_needs_move_confirm_callback);
            }
            return true;
          }
        }
      }
    }
  }

  return false;
}

//
// Return true on a popup confirming the request to move
//
// Boss level, no warning is given
//
[[nodiscard]] auto player_check_if_target_needs_move_confirm(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool
{
  THING_DBG(g, v, l, me, "player move: check if needs move confirm (move path size %d)", thing_move_path_size(g, v, l, me));
  TRACE_INDENT();

  if (! adjacent(thing_at(g, v, l, me), to)) {
    return false;
  }

  return player_check_if_target_needs_location_confirm(g, v, l, me, to);
}

//
// Return true on a popup confirming the request to move
//
// Boss level, no warning is given
//
[[nodiscard]] auto player_check_if_target_needs_jump_confirm(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool
{
  THING_DBG(g, v, l, me, "player jump: check if needs move confirm (move path size %d)", thing_move_path_size(g, v, l, me));
  TRACE_INDENT();

  return player_check_if_target_needs_location_confirm(g, v, l, me, to);
}

//
// Return true on a successful move (or a popup asking more info)
//
[[nodiscard]] static auto player_move_try(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to, bool move_confirmed, bool need_path) -> bool
{
  if (need_path) {
    if (move_confirmed) {
      THING_DBG(g, v, l, me, "player move try (need path, confirmed move)");
    } else {
      THING_DBG(g, v, l, me, "player move try (need path)");
    }
  } else {
    if (move_confirmed) {
      THING_DBG(g, v, l, me, "player move try (confirmed move)");
    } else {
      THING_DBG(g, v, l, me, "player move try");
    }
  }
  TRACE_INDENT();

  if (! move_confirmed) {
    if (player_check_if_target_needs_move_confirm(g, v, l, me, to)) {
      //
      // A popup is present
      //
      if (thing_move_path_size(g, v, l, me) == 0) {
        std::vector< bpoint > pending_path;
        pending_path.push_back(to);
        (void) thing_move_path_confirmed(g, v, l, me, pending_path);
      }

      return false;
    }
  }

  //
  // Try to break free of the engulfer
  //
  if (thing_is_engulfed(me)) {
    if (thing_stat_success(g, v, l, me, THING_STAT_LUCK, TARGET_ROLL_ENGULFED)) {
      topcon(UI_IMPORTANT_FMT_STR "You are engulfed but break free!" UI_RESET_FMT);
      (void) thing_is_engulfed_try_unset(g, v, l, me);
    } else {
      THING_DBG(g, v, l, me, "move to next: not possible, engulfed, lunge");
      (void) thing_lunge(g, v, l, me, to);
      topcon(UI_IMPORTANT_FMT_STR "You are engulfed and cannot move!" UI_RESET_FMT);
      (void) level_tick_begin_requested(g, v, l, "player failed to move");
      return false;
    }
  }

  //
  // Try to break free of the ensnarer
  //
  if (thing_is_ensnared(me)) {
    if (thing_stat_success(g, v, l, me, THING_STAT_DEX, TARGET_ROLL_ENSNARED)) {
      topcon(UI_IMPORTANT_FMT_STR "You were ensnared but break free!" UI_RESET_FMT);
      (void) thing_is_ensnared_try_unset(g, v, l, me);
    } else {
      THING_DBG(g, v, l, me, "move to next: not possible, ensnared, lunge");
      (void) thing_lunge(g, v, l, me, to);
      topcon(UI_IMPORTANT_FMT_STR "You are ensnared and cannot move!" UI_RESET_FMT);
      (void) level_tick_begin_requested(g, v, l, "player failed to move");
      return false;
    }
  }

  //
  // Held?
  //
  if (! thing_is_able_to_move(g, v, l, me)) {
    topcon(UI_IMPORTANT_FMT_STR "You are being held and cannot move!" UI_RESET_FMT);
    (void) level_tick_begin_requested(g, v, l, "player failed to move");
    return false;
  }

  if (thing_can_move_to_attempt(g, v, l, me, to)) {
    //
    // Fake a mouse path for movement
    //
    THING_DBG(g, v, l, me, "player move try: can move to");

    if (need_path) {
      std::vector< bpoint > move_path;
      move_path.push_back(to);
      player_state_change(g, v, l, PLAYER_STATE_PATH_REQUESTED);
      level_cursor_copy_path_to_player(g, v, l, move_path);
      (void) player_check_if_target_needs_move_confirm(g, v, l, me, to);
    }
    return true;
  }

  THING_DBG(g, v, l, me, "player move attempt did not succeed, try shoving");
  TRACE_INDENT();

  //
  // Don't want to melee attack a locked door if we have a key
  //
  auto can_unlock = (level_alive_is_door_locked(g, v, l, to) != nullptr) && (thing_keys_carried(g, v, l, me) != 0);

  auto *item = thing_worn_get(g, v, l, me, WORN_TYPE_WEAPON);

  //
  // Don't melee attack a door we can open!
  //
  if ((item == nullptr) && ! can_unlock && (level_alive_is_attackable_by_player(g, v, l, to) != nullptr)) {
    //
    // Prefer to attack versus shoving if we have no weapon and we can attack it.
    //
    (void) thing_lunge(g, v, l, me, to);
    (void) level_tick_begin_requested(g, v, l, "player attacks an obstacle");
  } else if (thing_can_move_to_attempt_by_shoving(g, v, l, me, to)) {
    //
    // Can we shove it out of the way to move?
    //
    THING_DBG(g, v, l, me, "player move try: can move to by shoving");

    if (need_path) {
      std::vector< bpoint > move_path;
      move_path.push_back(to);
      player_state_change(g, v, l, PLAYER_STATE_PATH_REQUESTED);
      level_cursor_copy_path_to_player(g, v, l, move_path);

      //
      // If this needs confirmation, then do not continue onto shoving.
      //
      if (player_check_if_target_needs_move_confirm(g, v, l, me, to)) {
        //
        // A popup is present
        //
        return true;
      }
    }

    if (thing_shove_to(g, v, l, me, to)) {
      (void) level_tick_begin_requested(g, v, l, "player shoved");

      //
      // Do not step onto the thing we just shoved.
      //
      return level_is_dead_on_shoving(g, v, l, to) == nullptr;
    }
    (void) level_tick_begin_requested(g, v, l, "player failed to shove");

  } else if (thing_can_move_to_attempt_by_opening(g, v, l, me, to)) {
    //
    // Can we open it allow movement?
    //
    THING_DBG(g, v, l, me, "player move try: can move to by opening");

    if (thing_move_to(g, v, l, me, to)) {
      (void) level_tick_begin_requested(g, v, l, "player opened a door to move");
      return true;
    }
    (void) level_tick_begin_requested(g, v, l, "player failed to open something in the way");

  } else if (thing_can_move_to_diagonal_is_blocked(g, v, l, me, to)) {
    //
    // Can we jump diagonally?
    //
    THING_DBG(g, v, l, me, "diagonal move blocked; try to jump");

    if (thing_jump_to(g, v, l, me, to, false)) {
      (void) level_tick_begin_requested(g, v, l, "player jumped");
      return true;
    }
    (void) level_tick_begin_requested(g, v, l, "player could not pass diagonal obstacle");

  } else {
    (void) thing_lunge(g, v, l, me, to);
    (void) level_tick_begin_requested(g, v, l, "player bumped into obstacle");
  }

  THING_DBG(g, v, l, me, "player move attempt did not succeed");
  TRACE_INDENT();

  {
    THING_DBG(g, v, l, me, "player melee attack attempt");
    TRACE_INDENT();

    auto event_type = THING_EVENT_MELEE_DAMAGE;
    auto damage     = thing_damage_calculate(g, v, l, me, event_type);

    ThingEvent e {
        .reason     = "player melee attack", //
        .event_type = event_type,            //
        .damage     = damage,                //
        .source     = me,                    //
    };

    THING_DBG(g, v, l, me, "player melee attack at @%d,%d", to.x, to.y);
    TRACE_INDENT();

    if (thing_attack_at(g, v, l, me, to, &e)) {
      THING_DBG(g, v, l, me, "player melee attack success");
    }
  }

  //
  // If could not move, then abort the path walk
  //
  player_state_change(g, v, l, PLAYER_STATE_NORMAL);

  return false;
}

auto player_move_to(Gamep g, Levelsp v, Levelp l, bpoint to) -> bool
{
  TRACE();

  if (game_state(g) != STATE_PLAYING) {
    player_move_requests_reset(g, v);
    return false;
  }

  auto *me = thing_player(g);
  if (me == nullptr) {
    return false;
  }

  THING_DBG(g, v, l, me, "player move to (%d,%d)", to.x, to.y);
  TRACE_INDENT();

  //
  // LevelGenOverride any mouse request with the key move.
  //
  level_cursor_path_reset(g, v, l);

  //
  // Wait until the end of the tick
  //
  if (level_tick_is_in_progress(g, v, l)) {
    return false;
  }

  const bool need_path      = true;
  const bool move_confirmed = false;

  auto success = player_move_try(g, v, l, me, to, move_confirmed, need_path);
  if (success) {
    THING_DBG(g, v, l, me, "player move success to (%d,%d)", to.x, to.y);
    player_move_requests_reset(g, v);
  } else {
    THING_DBG(g, v, l, me, "player move fail to (%d,%d)", to.x, to.y);
  }

  return success;
}

static auto player_move_delta(Gamep g, Levelsp v, Levelp l, int dx, int dy) -> bool
{
  TRACE();

  auto *me = thing_player(g);
  if (me == nullptr) {
    return false;
  }

  auto         at = thing_at(g, v, l, me);
  bpoint const to(at.x + dx, at.y + dy);

  THING_DBG(g, v, l, me, "player move delta to (%d,%d)", to.x, to.y);
  TRACE_INDENT();

  auto success = player_move_to(g, v, l, to);
  if (success) {
    THING_DBG(g, v, l, me, "player move delta success to (%d,%d)", to.x, to.y);
    player_move_requests_reset(g, v);
  } else {
    THING_DBG(g, v, l, me, "player move delta fail to (%d,%d)", to.x, to.y);
  }

  return success;
}

[[nodiscard]] auto player_fire(Gamep g, Levelsp v, Levelp l, int /*dx*/, int /*dy*/, Tpp fire_what, bpoint target) -> bool
{
  Thingp item = nullptr;

  auto *me = thing_player(g);
  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  THING_DBG(g, v, l, me, "player fire @%d,%d", target.x, target.y);
  TRACE_INDENT();

  //
  // No firing when dead!
  //
  if (thing_is_dead(me)) {
    THING_DBG(g, v, l, me, "fire beam weapon, no as firer dead");
    return false;
  }

  //
  // Don't fire while moving. The player can end up shooting themselves.
  //
  if (compiler_unused) {
    //
    // It's a more arcade like feeling to allow this tho
    //
    if (thing_is_moving(me)) {
      THING_DBG(g, v, l, me, "player fire @%d,%d, no as is moving", target.x, target.y);
      return false;
    }
  }

  //
  // Wait until the end of the tick
  //
  if (level_tick_is_in_progress(g, v, l)) {
    THING_DBG(g, v, l, me, "player fire @%d,%d, no as tick in progress", target.x, target.y);
    return false;
  }

  player_move_requests_reset(g, v);

  if (target != bpoint(0, 0)) {
    //
    // Use the given target
    //
  } else if (v->cursor_visible) {
    target = v->cursor_at;
  } else {
    fpoint const delta = thing_get_direction(g, v, l, me);
    target             = make_bpoint(thing_real_at(g, v, l, me) + delta);
  }

  //
  // If engulfed, you can't really fire off weapons
  //
  if (thing_is_engulfed(me)) {
    THING_DBG(g, v, l, me, "player is engulfed");
    (void) level_tick_begin_requested(g, v, l, "player attack engulfer");

    auto attack_at = thing_at(g, v, l, me);

    THING_DBG(g, v, l, me, "player attack engulfer at @%d,%d", attack_at.x, attack_at.y);
    TRACE_INDENT();

    (void) thing_attack_at(g, v, l, me, attack_at);
    return true;
  }

  //
  // What item do we fire?
  //
  item = thing_worn_get(g, v, l, me, WORN_TYPE_WEAPON);

  //
  // Don't want to melee attack a locked door if we have a key
  //
  auto       can_unlock    = (level_alive_is_door_locked(g, v, l, target) != nullptr) && (thing_keys_carried(g, v, l, me) != 0);
  bool const cannot_unlock = ! can_unlock;

  if (fire_what != nullptr) {
    //
    // Tests usually hit here
    //
  } else if ((item == nullptr) && cannot_unlock) {
    //
    // If no weapon and the mouse is over something we can attack (and we cannot unlock it), hit it!
    //
    THING_DBG(g, v, l, me, "player fire @%d,%d, no try melee", target.x, target.y);

    if (level_alive_is_attackable_by_player(g, v, l, target) != nullptr) {
      THING_DBG(g, v, l, me, "player melee attack attempt at %d,%d", target.x, target.y);
      TRACE_INDENT();

      //
      // Miss or fail, this is a tick
      //
      if (thing_attack_at(g, v, l, me, target)) {
        THING_DBG(g, v, l, me, "player melee attack success");
        (void) level_tick_begin_requested(g, v, l, "player melee attack target");
        return true;
      }

      (void) level_tick_begin_requested(g, v, l, "player missed melee attack target");
      return false;
    }

    //
    // Bump instead
    //
    if (! v->msg_melee_warned) {
      v->msg_melee_warned = true;
      topcon(UI_IMPORTANT_FMT_STR "You have no weapon to wield. Try walking into enemies for melee attacks instead." UI_RESET_FMT);
    }

    return false;
  } else {
    //
    // We can get here with no weapon if there is a locked door at the target and we have a key. Check
    // that we have a weapon before asking it to fire, rather than after.
    //
    if (item == nullptr) {
      topcon(UI_IMPORTANT_FMT_STR "You have no weapon to use." UI_RESET_FMT);
      return false;
    }

    //
    // Fire!
    //
    fire_what = thing_on_use_weapon_request(g, v, l, item, me);
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (fire_what == nullptr) {
    thing_err(g, v, l, item, "nothing to fire");
    return false;
  }

  if (game_state(g) != STATE_PLAYING) {
    THING_DBG(g, v, l, me, "player fire @%d,%d, no not in playing state", target.x, target.y);

    player_move_requests_reset(g, v);
    return false;
  }

  //
  // Set direction on firing
  //
  thing_set_dir_from_target(g, v, l, me, target);

  auto dir = thing_get_direction(g, v, l, me);

  //
  // Recoil on firing
  //
  auto at = thing_real_at(g, v, l, me);
  (void) thing_recoil(g, v, l, me, make_bpoint(at - dir));

  //
  // No firing in deep water
  //
  if (level_is_water_deep_bool(g, v, l, thing_at(g, v, l, me))) {
    topcon("The deep water is preventing you from firing a volley!");
    return false;
  }

  if (! thing_fire_at(g, v, l, me, item, fire_what, target)) {
    auto the_thing = thing_name_long_the(g, v, l, item);
    topcon(UI_IMPORTANT_FMT_STR "You are unable to fire %s." UI_RESET_FMT, the_thing.c_str());
  }

  return level_tick_begin_requested(g, v, l, "player fired");
}

//
// All keys have been released, forget any accumulation of events
//
void player_move_requests_reset(Gamep g, Levelsp v)
{
  TRACE();

  v->requested_fire       = false;
  v->requested_move_up    = false;
  v->requested_move_down  = false;
  v->requested_move_left  = false;
  v->requested_move_right = false;
}

//
// Allow moves to accumulate so we can do diagonal moves.
//
void player_move_accum(Gamep g, Levelsp v, Levelp l, bool up, bool down, bool left, bool right, bool fire)
{
  TRACE();

  if (fire) {
    v->requested_fire = fire;
  }

  if (up) {
    v->requested_move_up = up;
  }

  if (down) {
    v->requested_move_down = down;
  }

  if (left) {
    v->requested_move_left = left;
  }

  if (right) {
    v->requested_move_right = right;
  }
}

//
// Attempt to move
//
[[nodiscard]] auto player_move_request(Gamep g, bool up, bool down, bool left, bool right, bool fire) -> bool
{
  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *me = thing_player(g);
  if (me == nullptr) {
    return false;
  }

  THING_DBG(g, v, l, me, "player move request u=%d d=%d l=%d r=%d fire=%d", (int) (up), (int) (down), (int) (left), (int) (right), (int) (fire));
  TRACE_INDENT();

  if (game_state(g) != STATE_PLAYING) {
    player_move_requests_reset(g, v);
    return false;
  }

  player_move_accum(g, v, l, up, down, left, right, fire);

  //
  // If a move is in progress, do nothing
  //
  if (level_tick_is_in_progress(g, v, l)) {
    return false;
  }

  if (v->requested_fire) {
    if (v->requested_move_up) {
      if (v->requested_move_left) {
        (void) player_fire(g, v, l, -1, -1);
      } else if (v->requested_move_right) {
        (void) player_fire(g, v, l, 1, -1);
      } else {
        (void) player_fire(g, v, l, 0, -1);
      }
    } else if (v->requested_move_down) {
      if (v->requested_move_left) {
        (void) player_fire(g, v, l, -1, 1);
      } else if (v->requested_move_right) {
        (void) player_fire(g, v, l, 1, 1);
      } else {
        (void) player_fire(g, v, l, 0, 1);
      }
    } else if (v->requested_move_left) {
      (void) player_fire(g, v, l, -1, 0);
    } else if (v->requested_move_right) {
      (void) player_fire(g, v, l, 1, 0);
    } else {
      (void) player_fire(g, v, l, 0, 0);
    }
  }

  if (v->requested_move_up) {
    if (v->requested_move_left) {
      if (! player_move_delta(g, v, l, -1, -1)) {
        if (! player_move_delta(g, v, l, -1, 0)) {
          if (! player_move_delta(g, v, l, 0, -1)) {
            // success
          }
        }
      }
    } else if (v->requested_move_right) {
      if (! player_move_delta(g, v, l, 1, -1)) {
        if (! player_move_delta(g, v, l, 1, 0)) {
          if (! player_move_delta(g, v, l, 0, -1)) {
            // success
          }
        }
      }
    } else {
      player_move_delta(g, v, l, 0, -1);
    }
  } else if (v->requested_move_down) {
    if (v->requested_move_left) {
      if (! player_move_delta(g, v, l, -1, 1)) {
        if (! player_move_delta(g, v, l, -1, 0)) {
          if (! player_move_delta(g, v, l, 0, 1)) {
            // success
          }
        }
      }
    } else if (v->requested_move_right) {
      if (! player_move_delta(g, v, l, 1, 1)) {
        if (! player_move_delta(g, v, l, 1, 0)) {
          if (! player_move_delta(g, v, l, 0, 1)) {
            // success
          }
        }
      }
    } else {
      player_move_delta(g, v, l, 0, 1);
    }
  } else if (v->requested_move_left) {
    player_move_delta(g, v, l, -1, 0);
  } else if (v->requested_move_right) {
    player_move_delta(g, v, l, 1, 0);
  }

  return true;
}

//
// Handle common level exit interactions
//
static void player_leave_current_level_and_change_to_level_num(Gamep g, Levelsp v, LevelArrIdx level_num = LEVEL_ARR_IDX_LEVEL_SELECT)
{
  DBG("leave current level and change to new level");
  TRACE_INDENT();

  level_select_update_grid_tiles(g, v);
  level_cursor_path_reset(g, v, game_level_get(g, v));
  (void) level_changed_for_player(g, v, level_num);
  game_request_to_remake_ui_set(g);
}

//
// Force move a me to a specific level
//
void player_warp_to_specific_level(Gamep g, Levelsp v, Levelp l, LevelArrIdx level_num)
{
  DBG("warp to specific level");
  TRACE_INDENT();

  player_leave_current_level_and_change_to_level_num(g, v, level_num);

  auto *me = thing_player(g);
  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  auto *new_level = level_changed_for_player(g, v, level_num);
  if (new_level == nullptr) {
    thing_err(g, v, l, me, "failed to move me to level %u", level_num);
    return;
  }

  thing_level_warp_to_entrance(g, v, new_level, me);
}

//
// Handle level exit interactions
//
void player_reached_exit_do(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if (! game_request_reached_exit_get(g)) {
    return;
  }

  level_log(g, v, l, "player reached exit handler");
  TRACE_INDENT();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    level_err(g, v, l, "no player to reach exit");
    return;
  }

  game_request_reached_exit_unset(g);

  level_is_completed_by_player_exiting(g, v, l);

  if (level_is_boss_final_level(g, v, l)) {
    thing_is_game_over_set(g, v, l, player);
  } else {
    thing_on_level_reached_exit(g, v, l, player);

    player_leave_current_level_and_change_to_level_num(g, v, LEVEL_ARR_IDX_LEVEL_SELECT);
  }
}

//
// Handle level exit interactions
//
void player_reached_exit(Gamep g, Levelsp v, Levelp l, Thingp player)
{
  TRACE();

  level_log(g, v, l, "player reached exit");
  TRACE_INDENT();

  if (g_opt_robot) {
    ThingEvent ev = {};
    ev.reason     = "robot reached exit";
    thing_dead(g, v, l, player, ev);
  } else {
    game_request_reached_exit_set(g);
  }
}

//
// Handle level temple interactions
//
void player_reached_temple_do(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if (! game_request_reached_temple_get(g)) {
    return;
  }

  level_log(g, v, l, "player reached temple handler");
  TRACE_INDENT();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    level_err(g, v, l, "no player to reach temple");
    return;
  }

  game_request_reached_temple_unset(g);

  thing_on_level_reached_temple(g, v, l, player);

  wid_temple_sacrifice_select(g, v, l, player);
}

//
// Handle level temple interactions
//
void player_reached_temple(Gamep g, Levelsp v, Levelp l, Thingp player)
{
  TRACE();

  level_log(g, v, l, "player reached temple");
  TRACE_INDENT();

  if (g_opt_robot) {
    ThingEvent ev = {};
    ev.reason     = "robot reached temple";
    thing_dead(g, v, l, player, ev);
  } else {
    game_request_reached_temple_set(g);
  }
}

//
// Handle level entrance interactions
//
void player_reached_entrance_do(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if (! game_request_reached_entrance_get(g)) {
    return;
  }

  game_request_reached_entrance_unset(g);

  level_log(g, v, l, "player reached entrance handler");
  TRACE_INDENT();

  player_leave_current_level_and_change_to_level_num(g, v, LEVEL_ARR_IDX_LEVEL_SELECT);
}

//
// Handle level entrance interactions
//
void player_reached_entrance(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  level_log(g, v, l, "player reached entrance");
  TRACE_INDENT();

  game_request_reached_entrance_set(g);
}

//
// Handle the player falling out of the level
//
void player_fell(Gamep g, Levelsp v, Levelp l, Levelp next_level, Thingp /*me*/)
{
  TRACE();

  level_cursor_path_reset(g, v, l);
  level_is_completed_by_player_falling(g, v, l);

  if (next_level != level_changed_for_player(g, v, next_level->level_arr_idx)) {
    ERR("unexpected level found");
    return;
  }
}

//
// Handle interactions for a thing at its location
//
void player_collision_handle(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  THING_DBG(g, v, l, me, "%s", __FUNCTION__);
  TRACE_INDENT();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  auto at = thing_at(g, v, l, me);

  FOR_ALL_THINGS_AT(g, v, l, it, at)
  {
    THING_DBG(g, v, l, it, "process player collision");
    TRACE_INDENT();

    if (game_state(g) != STATE_PLAYING) {
      THING_DBG(g, v, l, me, "game state changed while processing collision");
      return;
    }

    //
    // Open secret doors automatically
    //
    if (thing_is_openable(it)) {
      if (thing_open(g, v, l, it, me /* opener */)) {
        if (thing_is_dead(it)) {
          continue;
        }
      } else {
        //
        // Failed to open
        //
        continue;
      }

      if (game_state(g) != STATE_PLAYING) {
        THING_DBG(g, v, l, me, "game state changed while opening an item");
        return;
      }
    }

    //
    // At the end of the popped path or not?
    //
    if (thing_move_path_size(g, v, l, me) != 0) {
      //
      // If still more tiles to pop, do not descend automatically
      //
      if (thing_is_exit(it)) {
        //
        // To enabled the descend shortcut
        //
        game_request_to_remake_ui_set(g);
        return;
      }

      if (thing_is_entrance(it)) {
        //
        // To enabled the ascent shortcut
        //
        game_request_to_remake_ui_set(g);
        return;
      }
    } else {
      //
      // If at the end of the move path then we can enter or leave when we get to that final tile.
      //
      if (thing_is_exit(it)) {
        //
        // Descend
        //
        player_reached_exit(g, v, l, me);
        return;
      }

      if (thing_is_temple(it)) {
        //
        // Descend
        //
        player_reached_temple(g, v, l, me);
        return;
      }

      if (thing_is_entrance(it)) {
        //
        // Ascend
        //
        player_reached_entrance(g, v, l);
        return;
      }
    }
  }
}

//
// Handle me jumping
//
[[nodiscard]] auto player_jump(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint to) -> bool
{
  TRACE();
  THING_DBG(g, v, l, me, "player jump to @%d,%d", to.x, to.y);

  auto *player_struct = thing_player_struct(g);
  if (player_struct == nullptr) {
    ERR("no player struct found");
    return false;
  }

  //
  // If jumping too far, truncate the jump
  //
  auto how_far_i_can_jump = thing_distance_jump(g, v, l, me);
  if (how_far_i_can_jump == 0) {
    topcon(UI_WARN_FMT_STR "You are too tired to jump." UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  auto at        = thing_at(g, v, l, me);
  auto jump_path = draw_line(at, to, (size_t) (how_far_i_can_jump + 1));
  bool warn      = true;

  for (auto intermediate : std::ranges::reverse_view(jump_path)) {
    if (thing_jump_to(g, v, l, me, to, intermediate, warn)) {

      if (player_check_if_target_needs_move_confirm(g, v, l, me, intermediate)) {
        return true;
      }

      (void) level_tick_begin_requested(g, v, l, "player jumped");
      player_state_change(g, v, l, PLAYER_STATE_FOLLOWING_PATH);
      return true;
    }
    warn = false;
  }

  (void) level_tick_begin_requested(g, v, l, "player could not to jump");

  //
  // Held?
  //
  if (! thing_is_able_to_move(g, v, l, me)) {
    topcon(UI_IMPORTANT_FMT_STR "You are being held and cannot jump!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  topcon(UI_WARN_FMT_STR "You could not jump!" UI_RESET_FMT);
  (void) sound_play(g, "error");
  return false;
}

//
// Move to the next path on the popped path if it exits.
//
[[nodiscard]] auto player_move_to_next(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  //
  // If already moving, do not pop the next path tile
  //
  if (thing_is_moving(me)) {
    THING_DBG(g, v, l, me, "player move to next: already moving, delay");
    return false;
  }

  //
  // If not following a path, then nothing to pop
  //
  switch (player_state(g, v)) {
    case PLAYER_STATE_INIT :
      //
      // Player not initialized yet
      //
      THING_DBG(g, v, l, me, "player is not initialized");
      break;
    case PLAYER_STATE_DEAD :
      //
      // No moving when dead
      //
      return false;
    case PLAYER_STATE_NORMAL :
      //
      // Replace the mouse path
      //
      return false;
    case PLAYER_STATE_PATH_REQUESTED :
      //
      // Player wants to start following or replace the current path.
      //
      return false;
    case PLAYER_STATE_MOVE_CONFIRM_REQUESTED :
      //
      // Wait for confirmation.
      //
      return false;
    case PLAYER_STATE_FOLLOWING_PATH :
      //
      // Already following a path, stick to it until completion.
      //
      THING_DBG(g, v, l, me, "player is following a path");
      break;
    case PLAYER_STATE_ENUM_MAX : break;
  }

  THING_DBG(g, v, l, me, "player move to next in %s", player_state_to_string(player_state(g, v)).c_str());
  TRACE_INDENT();

  //
  // Get the next tile to move to
  //
  bpoint move_next      = {};
  bool   move_confirmed = {};

  thing_move_path_dump(g, v, l, me);

  THING_DBG(g, v, l, me, "player pop next move");
  TRACE_INDENT();

  if (! thing_move_path_pop(g, v, l, me, move_confirmed, move_next)) {
    //
    // If could not pop, then no path is left
    //
    THING_DBG(g, v, l, me, "player pop next move; no path left");
    TRACE_INDENT();

    player_state_change(g, v, l, PLAYER_STATE_NORMAL);
    return false;
  }

  bpoint move_destination = {};
  if (thing_move_path_target(g, v, l, me, move_destination)) {
    THING_DBG(g, v, l, me, "player has a path to target");
    TRACE_INDENT();

    if (level_is_water_deep_bool(g, v, l, move_next, me)) {
      //
      // No need to jump in deep water
      //
    } else if (level_is_cursor_path_jump_over_hazard_or_obstacle_bool(g, v, l, move_next, me)) {
      THING_DBG(g, v, l, me, "player has a path to target, but it is a hazard");
      TRACE_INDENT();

      if (thing_jump_to(g, v, l, me, move_destination)) {
        THING_DBG(g, v, l, me, "player has a path to target, but can jump to it");
        TRACE_INDENT();

        //
        // If we're jumping onto a chasm still, maybe a few tiles away, we want
        // the player to have a chance to say no
        //
        bool const need_path = false;
        if (level_is_cursor_path_jump_over_hazard_or_obstacle_bool(g, v, l, move_destination, me)) {
          THING_DBG(g, v, l, me, "player move to next try, due to hazard (%d,%d)", move_next.x, move_next.y);
          TRACE_INDENT();
          if (! player_move_try(g, v, l, me, move_next, move_confirmed, need_path)) {
            return false;
          }
        }

        //
        // If could jump, then abort the path walk
        //
        (void) level_tick_begin_requested(g, v, l, "player jumped to avoid a hazard");
        player_state_change(g, v, l, PLAYER_STATE_NORMAL);
        return false;
      }

      //
      // Something was in the way of jumping. Best to stop rather than accidentally
      // walk into a chasm.
      //
      (void) level_tick_begin_requested(g, v, l, "player could not jump to avoid a hazard");
      player_state_change(g, v, l, PLAYER_STATE_NORMAL);
      return false;
    }
  }

  THING_DBG(g, v, l, me, "player move to next (%d,%d)", move_next.x, move_next.y);
  TRACE_INDENT();

  bool const need_path = false;
  if (! player_move_try(g, v, l, me, move_next, move_confirmed, need_path)) {
    return false;
  }

  if (thing_move_to(g, v, l, me, move_next)) {
    (void) level_tick_begin_requested(g, v, l, "player moved to next");
  } else {
    (void) level_tick_begin_requested(g, v, l, "player could not move to move to next location");
  }

  return true;
}
