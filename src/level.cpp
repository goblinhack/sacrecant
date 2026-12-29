//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_game_inlines.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_ptrcheck.hpp"
#include "my_random.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tile.hpp"
#include "my_tp.hpp"
#include "my_tp_class.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wids.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

LevelOpt g_level_opt;

void no_levels_pointer()
{
  TRACE();

  warn("no levels pointer");
}

void no_level_pointer()
{
  TRACE();

  warn("no level pointer");
}

void level_verify(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  VERIFY(MTYPE_GAME, g);
  VERIFY(MTYPE_LEVELS, v);

  FOR_ALL_LEVELS(g, v, o)
  {
    if (o == l) {
      return;
    }
  }

  warn("unknown level pointer %p", (void *) (l));
}

//
// Are we on the level selection level?
//
[[nodiscard]] auto level_is_level_select(Gamep g, Levelsp v, Levelp l) -> bool
{
  TRACE();

  if ((g == nullptr) || (v == nullptr) || (l == nullptr)) {
    return false;
  }

  return l->level_arr_idx == LEVEL_ARR_IDX_LEVEL_SELECT;
}

void level_init(Gamep g, Levelsp v, Levelp l, LevelArrIdx n)
{
  TRACE();

  memset(l, 0, SIZEOF(*l));

  l->is_initialized = true;
  l->level_arr_idx  = n;
  l->biome          = level_to_biome(g, v, l);
}

[[nodiscard]] auto levels_memory_alloc(Gamep g) -> Levelsp
{
  TRACE();

  auto *v = game_levels_get(g);
  if (v != nullptr) {
    return v;
  }

  //
  // Allocate the level as a flat C structure to allow history rewind
  //
  // NOTE: if we use "new" here, the initialization is visibly slower.
  // DO NOT USE C++ classes or types
  //
  v = (Levelsp) (MYZALLOC(SIZEOF(*v), "v"));
  if (v == nullptr) [[unlikely]] {
    return nullptr;
  }
  NEWPTR(MTYPE_LEVELS, v, "levels");

  return v;
}

static void levels_memory_free(Gamep g, Levelsp v)
{
  DBG("levels free memory");
  TRACE_INDENT();

  VERIFY(MTYPE_LEVELS, v);
  MYFREE(v);
  OLDPTR(MTYPE_LEVELS, v);

  thing_alloc_free_fini(g);

  (void) game_levels_set(g, nullptr);
}

void levels_destroy(Gamep g, Levelsp v)
{
  DBG("levels destroy");
  TRACE_INDENT();

  FOR_ALL_LEVELS(g, v, iter)
  {
    TRACE();
    level_destroy(g, v, iter);
  }

  levels_memory_free(g, v);
}

void level_finalize(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  (void) level_select_calculate_next_level_down(g, v, l, true);
  v->level_count++;
}

void levels_finalize(Gamep g, Levelsp v)
{
  DBG("levels finalize");
  TRACE_INDENT();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  if (v == nullptr) [[unlikely]] {
    no_levels_pointer();
    return;
  }

  v->level_count = 0;
  FOR_ALL_LEVELS(g, v, iter)
  {
    TRACE();
    level_finalize(g, v, iter);
  }
}

void level_enter(Gamep g, Levelsp v, Levelp l, Thingp player)
{
  LEVEL_DBG(g, v, l, "Level entered");
  TRACE_INDENT();

  l->player_has_entered_level = true;

  thing_on_level_enter(g, v, l, player);
}

void level_is_completed_by_player_exiting(Gamep g, Levelsp v, Levelp l)
{
  //
  // Clear signs of previous failure
  //
  l->player_fell_out_of_level = false;

  if (l->player_completed_level_via_exit) {
    return;
  }
  l->player_completed_level_via_exit = true;

  LEVEL_DBG(g, v, l, "Level completed");
  TRACE_INDENT();

  auto *player_struct = thing_player_struct(g);
  if (player_struct != nullptr) {
    player_struct->levels_completed++;
  }
}

void level_is_completed_by_player_falling(Gamep g, Levelsp v, Levelp l)
{
  l->player_fell_out_of_level = true;

  topcon(UI_IMPORTANT_FMT_STR "You tumble into the void." UI_RESET_FMT);
}

//
// Change the current level
//
[[nodiscard]] auto level_changed_for_player(Gamep g, Levelsp v, LevelArrIdx level_arr_idx) -> Levelp
{
  DBG("level change to %u", level_arr_idx);
  TRACE_INDENT();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    no_thing_player_pointer();
    return nullptr;
  }

  VERIFY(MTYPE_LEVELS, v);

  //
  // Check we're not trying to jump off the end of the levels
  //
  LevelSelect const *s = &v->level_select;
  if (s == nullptr) {
    ERR("no level selection created");
    return nullptr;
  }

  if (level_arr_idx == LEVEL_ARR_IDX_LEVEL_SELECT) {
    //
    // Enter level selection
    //
    DBG("level change to %u (level select)", level_arr_idx);
  } else if ((level_arr_idx > s->level_count) && ((bool) (s->level_count))) {
    //
    // Jump to the last real level
    //
    level_arr_idx = s->level_count - 1;
    DBG("level change to %u (max level)", level_arr_idx);
  }

  Level *old_level = game_level_get(g, v); // NOLINT
  if (game_level_populate(g, v, level_arr_idx) == nullptr) {
    topcon("The dungeon is still under construction and cannot be entered (BUG)");
    return old_level;
  }

  VERIFY(MTYPE_LEVELS, v);

  Level *new_level = game_level_get(g, v);

  if (old_level == new_level) {
    if (new_level->level_arr_idx == 0) {
      if (compiler_unused) {
        topcon("Welcome to " UI_IMPORTANT_FMT_STR "Sacrecant" UI_RESET_FMT ". A literal work in progress...");
      }
    }
    return new_level;
  }

  THING_DBG(g, v, old_level, player, "this is the old level");
  THING_DBG(g, v, new_level, player, "this is the new level");
  TRACE_INDENT();

  level_scroll_warp_to_focus(g, v, new_level);
  level_debug(g, v, new_level);

  //
  // Clear out old descriptions
  //
  level_cursor_describe_clear(g, v);

  if (level_is_level_select(g, v, new_level)) {
    botcon_newline();
    game_state_change(g, STATE_LEVEL_SELECT_MENU, "level change");

    if (v->tick == 0U) {
      topcon("Choose your starting level, mortal.");
      topcon_newline();
      topcon("Mouse hover over levels to preview contents.");
    } else {
      topcon("Choose your next level, mortal.");
    }

    wid_level_select(g, v, new_level);
  } else if (new_level->player_completed_level_via_exit) {
    topcon_newline();
    topcon("You re-enter level %u of dungeon '%s'.", new_level->level_arr_idx + 1, game_seed_name_get(g));
    game_state_change(g, STATE_PLAYING, "re-enter level");
  } else if (new_level->player_fell_out_of_level) {
    topcon_newline();
    topcon("You stumble back into level %u of dungeon '%s'.", new_level->level_arr_idx + 1, game_seed_name_get(g));
    game_state_change(g, STATE_PLAYING, "old-level");
  } else if (level_arr_idx > 0) {
    topcon_newline();
    topcon("You enter level %u of dungeon '%s'.", new_level->level_arr_idx + 1, game_seed_name_get(g));
    game_state_change(g, STATE_PLAYING, "new level");
    if (level_is_boss_level(g, v, new_level)) {
      topcon_newline();
      topcon(UI_IMPORTANT_FMT_STR "Prepare thyself sinner!" UI_RESET_FMT);
    }
  } else if (v->tick != 0U) {
    topcon_newline();
    topcon("You re-enter the dungeon '%s'.", game_seed_name_get(g));
    game_state_change(g, STATE_PLAYING, "new level");
  } else {
    topcon_newline();
    topcon("You enter the first level of dungeon '%s'.", game_seed_name_get(g));
    game_state_change(g, STATE_PLAYING, "new level");
  }

  //
  // Notify player
  //
  level_enter(g, v, new_level, player);

  //
  // Wake up bosses
  //
  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK_UNSAFE(g, v, new_level, it)
  {
    TRACE();
    thing_on_level_changed_for_player(g, v, new_level, it, player);
  }

  level_update_visibility(g, v, new_level);
  game_request_to_remake_ui_set(g);

  if (level_is_level_select(g, v, new_level)) {
    game_tip(g, "level-select", "Pick an open door to enter a level. You can save your game here.");
  } else {
    game_tip(g, "first-level", "Find the way out. Use your SPs to buy spells.");
  }

  //
  // Autosave on each move between levels. Not at the start of a new game, else it would overwrite the
  // autosave of the previous run before anything has happened in this one.
  //
  if (v->tick != 0U) {
    game_request_to_save_snapshot_set(g);
  }

  return new_level;
}

void level_destroy(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if ((l == nullptr) || ! l->is_initialized) {
    return;
  }

  IF_DEBUG2
  {
    DBG("Level destroy %u dump all", l->level_arr_idx);
    FOR_ALL_THINGS_ON_LEVEL_NO_BREAK(g, v, l, t) { THING_DBG(g, v, l, t, "dump"); }
  }

  //
  // Remove all things
  //
  DBG("Level destroy %u", l->level_arr_idx);
  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK_UNSAFE(g, v, l, t) { thing_fini(g, v, l, t); }
  DBG("Level destroyed %u", l->level_arr_idx);

  //
  // Try again, in case something was created during destruction
  //
  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK(g, v, l, t) { thing_fini(g, v, l, t); }

  //
  // Check all things are gone
  //
  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK(g, v, l, t) { thing_err(g, v, l, t, "thing still on level after destroying it"); }

  //
  // Remove all tps
  //
  FOR_ALL_TPS_ON_LEVEL_NO_BREAK(g, v, l, tp) { (void) tp_pop(g, v, l, tp, bpoint(_x_, _y_)); }

  //
  // Clean up the level select snake walk
  //
  if (level_is_level_select(g, v, l)) {
    level_select_destroy(g, v, l);
  }

  memset(l, 0, SIZEOF(*l));
}

[[nodiscard]] auto level_populate_thing_id_at(Gamep g, Levelsp v, Levelp l, const bpoint &p, int slot, ThingId id) -> bool
{
  TRACE();

  if (is_oob(p)) [[unlikely]] {
    return false;
  }

  l->thing_id[ p.x ][ p.y ][ slot ] = id;
  return true;
}

[[nodiscard]] auto level_get_thing_id_at(Gamep g, Levelsp v, Levelp l, const bpoint &p, int slot) -> ThingId
{
  TRACE();

  if (is_oob(p)) [[unlikely]] {
    return 0;
  }

  return l->thing_id[ p.x ][ p.y ][ slot ];
}

//
// Additional level flag filters e.g. open doors are not obstacles
//
[[nodiscard]] static auto level_flag_filter(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me, Thingp it) -> bool
{
  TRACE_DEBUG();

  if (it == nullptr) {
    return true;
  }

  //
  // Check where "me" is null and/or there are common code paths
  // for obstacles
  //
  switch (f) {
    case is_obs_to_jumping_out_of :
      if (thing_is_water_deep(it)) {
        if (thing_is_fish(me) && thing_is_able_to_jump(g, v, l, me)) {
          return true; // filter out i.e. ignore
        }
      }
      [[fallthrough]];
    case is_obs_to_throwing_onto :    [[fallthrough]];
    case is_cursor_path_warning :     [[fallthrough]];
    case is_cursor_path_hazard :      [[fallthrough]];
    case is_cursor_path_jump_over :   [[fallthrough]];
    case is_obs_to_movement :         [[fallthrough]];
    case is_obs_to_paths :            [[fallthrough]];
    case is_obs_to_cursor_path :      [[fallthrough]];
    case is_obs_to_explosion :        [[fallthrough]];
    case is_obs_to_falling_onto :     [[fallthrough]];
    case is_obs_to_fire :             [[fallthrough]];
    case is_obs_to_jumping_onto :     [[fallthrough]];
    case is_obs_to_jumping_over :     [[fallthrough]];
    case is_obs_to_throwing_over :    [[fallthrough]];
    case is_obs_to_hearing :          [[fallthrough]];
    case is_obs_to_gas :              [[fallthrough]];
    case is_obs_to_teleporting_onto : [[fallthrough]];
    case is_obs_to_wall_walker :
      //
      // Wall walker  monsters should not be stopped by e.g dead monsters
      //
      [[fallthrough]];
    case is_obs_to_beam :
      //
      // Should be able to move onto dead things
      //
      if (thing_is_dead(it)) {
        if (! thing_is_obs_when_dead(it)) {
          return true; // filter out i.e. ignore
        }
      }

      //
      // Should be able to move onto open things like doors
      //
      if (thing_is_open(it)) {
        return true; // filter out i.e. ignore
      }
      break;

    case is_able_to_fall :
      if (thing_is_falling(it) != 0) {
        return true; // filter out i.e. ignore
      }
      break;
    default : break;
  }

  if (me != nullptr) {
    switch (f) {
      case is_obs_to_vision :
        if (! thing_vision_blocker(g, v, l, me, it)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_obs_to_jumping_out_of :
        if (! thing_is_obs_to_jumping_out_of(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_obs_to_jumping_onto :
        if (! thing_is_obs_to_jumping_onto(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_obs_to_jumping_over :
        if (! thing_is_obs_to_jumping_over(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_cursor_path_warning :
        if (! thing_is_cursor_path_warning(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_cursor_path_jump_over :
        if (! thing_is_cursor_path_jump_over(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_cursor_path_hazard :
        if (! thing_is_cursor_path_hazard(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_obs_to_movement :
        if (! thing_is_obs_to_movement(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_obs_to_paths :
        if (! thing_is_obs_to_paths(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;
      case is_obs_to_cursor_path :
        if (! thing_is_obs_to_cursor_path(g, v, l, it, me)) {
          return true; // filter out i.e. ignore
        }
        break;

      default : break;
    }
  }

  return false;
}

//
// Additional level flag filters e.g. open doors are not obstacles
//
[[nodiscard]] static auto level_flag_filter(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me, Tpp it) -> bool
{
  TRACE_DEBUG();

  if (it == nullptr) {
    return true;
  }

  //
  // Check where "me" is null and/or there are common code paths
  // for obstacles
  //
  switch (f) {
    case is_obs_to_jumping_out_of :
      if (tp_is_water_deep(it)) {
        if (thing_is_fish(me) && thing_is_able_to_jump(g, v, l, me)) {
          return true; // filter out i.e. ignore
        }
      }
      [[fallthrough]];
    default : break;
  }

  if (me != nullptr) {
    switch (f) {
      case is_obs_to_vision :
        if (! tp_vision_blocker(g, v, l, me, it)) {
          return true; // filter out i.e. ignore
        }
        break;

      default : break;
    }
  }

  return false;
}

//
// Additional level flag filters e.g. open doors are not obstacles
//
[[nodiscard]] static auto level_flag_filter_needed(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me) -> bool
{
  Thingp it = nullptr;

  return level_flag_filter(g, v, l, f, me, it);
}

[[nodiscard]] auto level_find_all(Gamep g, Levelsp v, Levelp l, ThingFlagType f) -> std::vector< Thingp >
{
  TRACE();

  Thingp                me = nullptr;
  std::vector< Thingp > out;

  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);
  if (filter_needed) {
    FOR_ALL_THINGS_ON_LEVEL_NO_BREAK_UNSAFE(g, v, l, it)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      out.push_back(it);
    }
  } else {
    FOR_ALL_THINGS_ON_LEVEL_NO_BREAK_UNSAFE(g, v, l, it)
    {
      if (tp_flag(thing_tp(it), f) != 0) {
        out.push_back(it);
      }
    }
  }

  return out;
}

[[nodiscard]] auto level_find_all(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p) -> std::vector< Thingp >
{
  TRACE();

  std::vector< Thingp > out;
  Thingp                me = nullptr;

  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);
  if (filter_needed) {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      out.push_back(it);
    }
  } else {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      if (tp_flag(thing_tp(it), f) != 0) {
        out.push_back(it);
      }
    }
  }

  return out;
}

//
// For all things, OR in the bitmap of flags this thing has set
// This allows fast checking of what is on a tile
//
void level_update_flags(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  memset(l->flag, 0, sizeof(l->flag));

  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK_UNSAFE(g, v, l, t)
  {
    auto *tp = thing_tp(t);
    auto  at = thing_at(g, v, l, t);

    auto *tile_flags = l->flag[ at.x ][ at.y ];
    for (size_t i = 0; i < sizeof(tp->flag_bits); i++) {
      tile_flags[ i ] = (uint8_t) (tile_flags[ i ] | tp->flag_bits[ i ]);
    }
  }
}

//
// Is this flag set at this tile in the cache?
//
[[nodiscard]] auto level_flag_cached(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p) -> bool
{
  TRACE_DEBUG();

  if (is_oob(p)) [[unlikely]] {
    return false;
  }

  return (l->flag[ p.x ][ p.y ][ f / 8 ] & (1U << (f % 8))) != 0;
}

//
// Is this flag set at this tile?
//
[[nodiscard]] auto level_flag(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p, Thingp me) -> Thingp
{
  TRACE_DEBUG();

  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);

  if (filter_needed) {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      return it;
    }
  } else {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      if (tp_flag(thing_tp(it), f) != 0) {
        return it;
      }
    }
  }

  return nullptr;
}

[[nodiscard]] auto level_flag(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me) -> Thingp
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return nullptr;
  }

  return level_flag(g, v, l, f, thing_at(g, v, l, me), me);
}

[[nodiscard]] auto level_flag_bool(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p, Thingp me) -> bool
{
  TRACE_DEBUG();

  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);

  if (filter_needed) {
    FOR_ALL_TPS_AT(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(it, f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      return true;
    }

    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      return true;
    }
  } else {
    FOR_ALL_TPS_AT(g, v, l, it, p)
    {
      if (tp_flag(it, f) != 0) {
        return true;
      }
    }

    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      if (tp_flag(thing_tp(it), f) != 0) {
        return true;
      }
    }
  }

  return false;
}

[[nodiscard]] auto level_flag_bool(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me) -> bool
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  return level_flag_bool(g, v, l, f, thing_at(g, v, l, me), me);
}

//
// Filter to only alive things
//
[[nodiscard]] auto level_alive(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p, Thingp me) -> Thingp
{
  TRACE();

  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);

  if (filter_needed) {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      if (thing_is_dead(it)) {
        continue;
      }

      return it;
    }
  } else {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      if (thing_is_dead(it)) {
        continue;
      }

      if (tp_flag(thing_tp(it), f) != 0) {
        return it;
      }
    }
  }

  return nullptr;
}

[[nodiscard]] auto level_alive(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me) -> Thingp
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return nullptr;
  }

  return level_alive(g, v, l, f, thing_at(g, v, l, me), me);
}

//
// Flag + is open
//
[[nodiscard]] auto level_open(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p, Thingp me) -> Thingp
{
  TRACE();

  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);

  if (filter_needed) {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      if (! thing_is_open(it)) {
        continue;
      }

      return it;
    }
  } else {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      if (! thing_is_open(it)) {
        continue;
      }

      if (tp_flag(thing_tp(it), f) != 0) {
        return it;
      }
    }
  }

  return nullptr;
}

[[nodiscard]] auto level_open(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp me) -> Thingp
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return nullptr;
  }

  return level_open(g, v, l, f, thing_at(g, v, l, me), me);
}

//
// Count things
//
[[nodiscard]] auto level_count(Gamep g, Levelsp v, Levelp l, ThingFlagType f, bpoint p) -> uint32_t
{
  TRACE();

  uint32_t count = 0;

  Thingp     me            = nullptr;
  const auto filter_needed = level_flag_filter_needed(g, v, l, f, me);

  if (filter_needed) {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      //
      // Test the flag first; the filter is much more expensive
      //
      if (tp_flag(thing_tp(it), f) == 0) {
        continue;
      }

      if (level_flag_filter(g, v, l, f, me, it)) {
        continue;
      }

      if (thing_is_dead(it)) {
        continue;
      }

      count++;
    }
  } else {
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
    {
      if (thing_is_dead(it)) {
        continue;
      }

      if (tp_flag(thing_tp(it), f) != 0) {
        count++;
      }
    }
  }

  return count;
}

[[nodiscard]] auto level_count(Gamep g, Levelsp v, Levelp l, ThingFlagType f, Thingp t) -> uint32_t
{
  TRACE();

  return level_count(g, v, l, f, thing_at(g, v, l, t));
}

[[nodiscard]] auto level_is_same_obj_type_at(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp) -> bool
{
  TRACE();

  if (l == nullptr) [[unlikely]] {
    return false;
  }

  if (is_oob(p)) [[unlikely]] {
    return false;
  }

  FOR_ALL_TPS_AT(g, v, l, o_tp, p)
  {
    if (o_tp == tp) {
      return true;
    }
  }

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
  {
    //
    // This check is needed to handle walls that are destroyed, but not yet popped.
    //
    if (thing_is_dead(it)) {
      continue;
    }

    if (thing_tp(it) == tp) {
      return true;
    }
  }

  return false;
}

void level_bounds_set(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  VERIFY(MTYPE_LEVELS, v);

  int const zoom = game_map_zoom_get(g, v, l);
  auto      dw   = TILE_WIDTH * zoom;
  auto      dh   = TILE_HEIGHT * zoom;

  //
  // The number of tiles additionally to draw to avoid clipping
  //
  auto clipping_border = 0; // Need more for large bosses

  if (level_is_boss_level(g, v, l)) {
    clipping_border = 6; // Need more for large bosses
  } else {
    clipping_border = 3; // Enough for large effects
  }

  //
  // Set the scroll bounds
  //
  if (level_is_level_select(g, v, l)) {
    //
    // We need to allow overflow for when the map is really zoomed out
    //
    v->pixel_map_at.x = std::max< short >(v->pixel_map_at.x, 0);
    v->pixel_map_at.y = std::max< short >(v->pixel_map_at.y, 0);
  }

  v->pixel_max.x = (short) ((MAP_WIDTH * dw) - game_map_fbo_width_get(g));
  v->pixel_max.y = (short) ((MAP_HEIGHT * dh) - game_map_fbo_height_get(g));

  //
  // Overflow?
  //
  if (level_is_level_select(g, v, l)) {
    //
    // We need to allow overflow for when the map is really zoomed out
    //
    v->pixel_map_at.x = std::min(v->pixel_map_at.x, v->pixel_max.x);
    v->pixel_map_at.y = std::min(v->pixel_map_at.y, v->pixel_max.y);
  }

  //
  // Set the tile bounds
  //
  int tmp_minx = v->pixel_map_at.x / dw;
  int tmp_miny = v->pixel_map_at.y / dh;
  tmp_minx -= clipping_border;
  tmp_miny -= clipping_border;

  tmp_minx = std::max(tmp_minx, 0);
  tmp_miny = std::max(tmp_miny, 0);

  int tmp_maxx = (v->pixel_map_at.x + game_map_fbo_width_get(g)) / dw;
  int tmp_maxy = (v->pixel_map_at.y + game_map_fbo_height_get(g)) / dh;

  tmp_maxx += clipping_border;
  tmp_maxy += clipping_border;

  tmp_maxx = std::min(tmp_maxx, (int) (MAP_WIDTH));
  tmp_maxy = std::min(tmp_maxy, (int) (MAP_HEIGHT));

  v->minx = tmp_minx;
  v->miny = tmp_miny;
  v->maxx = tmp_maxx;
  v->maxy = tmp_maxy;

  //
  // We need to animate all the level tiles in sync, so might as well draw the whole level
  //
  if (level_is_level_select(g, v, l)) {
    v->minx = 0;
    v->miny = 0;
    v->maxx = MAP_WIDTH;
    v->maxy = MAP_HEIGHT;
  }
}

[[nodiscard]] auto level_is_empty_bool(Gamep g, Levelsp v, Levelp l, const bpoint &p) -> bool
{
  TRACE_DEBUG();

  FOR_ALL_TPS_AT(g, v, l, it, p) { return false; }

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
  {
    if (thing_is_internal(it)) {
      continue;
    }
    return false;
  }

  return true;
}

[[nodiscard]] auto level_get_random_coord(Gamep g, Levelsp v, Levelp l) -> bpoint
{
  TRACE_DEBUG();

  bpoint p;

  while (true) {
    p.x = (int8_t) (PCG_RANDOM_RANGE(MAP_BORDER, MAP_WIDTH - MAP_BORDER));
    p.y = (int8_t) (PCG_RANDOM_RANGE(MAP_BORDER, MAP_HEIGHT - MAP_BORDER));
    if (is_oob_or_border(p)) {
      continue;
    }

    if (level_is_empty_bool(g, v, l, p)) {
      continue;
    }

    return p;
  }
}
