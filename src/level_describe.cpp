//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_string.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp" // NOLINT
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wids.hpp"

#include <cstdint>
#include <cstring>
#include <string>

//
// Update the count of things being described
//
void level_cursor_describe_update(Gamep g, Levelsp v)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  if (v == nullptr) [[unlikely]] {
    no_levels_pointer();
    return;
  }

  v->describe_count = 0;

  for (uint32_t const i : v->describe) {
    if (i != 0U) {
      v->describe_count++;
    }
  }

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_PLAYING :             (void) wid_rightbar_init(g); break;
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       break;
  }
}

//
// Add a thing to be described
//
[[nodiscard]] auto level_cursor_describe_add(Gamep g, Levelsp v, Thingp t) -> bool
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return false;
  }

  if (v == nullptr) [[unlikely]] {
    no_levels_pointer();
    return false;
  }

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }

  //
  // Some states, like casting a spell, we want to keep the spell description visible.
  //
  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       return false;
  }

  //
  // If it exists already, do not add it
  //
  for (uint32_t const i : v->describe) {
    auto *cand = thing_find_optional(g, v, i);
    if (cand == t) {
      return true;
    }
  }

  //
  // Try to add in an empty slot
  //
  for (uint32_t &i : v->describe) {
    auto *cand = thing_find_optional(g, v, i);
    if (cand == nullptr) {
      i = t->id;
      level_cursor_describe_update(g, v);
      return true;
    }
  }

  return false;
}

//
// Remove a thing from the describe array
//
[[nodiscard]] auto level_cursor_describe_remove(Gamep g, Levelsp v, Thingp t) -> bool
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return false;
  }

  if (v == nullptr) [[unlikely]] {
    no_levels_pointer();
    return false;
  }

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }

  for (uint32_t &i : v->describe) {
    if (t->id == i) {
      i = 0;
      level_cursor_describe_update(g, v);
      return true;
    }
  }
  return false;
}

//
// Reset what things are being described
//
void level_cursor_describe_clear(Gamep g, Levelsp v)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  if (v == nullptr) [[unlikely]] {
    no_levels_pointer();
    return;
  }

  if (v->describe_count != 0U) {
    memset(v->describe, 0, sizeof(v->describe));
    level_cursor_describe_update(g, v);
  }
}

//
// Describe what is under the cursor
//
void level_cursor_describe(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  if (v == nullptr) [[unlikely]] {
    no_levels_pointer();
    return;
  }

  if (l == nullptr) [[unlikely]] {
    no_level_pointer();
    return;
  }

  //
  // If we are over the left bar and are describing a thing, keep it
  //
  if (wid_over != nullptr) {
    return;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  //
  // Only if over the map
  //
  if (! level_cursor_is_valid(g, v)) {
    return;
  }

  //
  // Only if seen
  //
  auto at = v->cursor_at;
  IF_DEBUG2
  {
    //
    // Allow to query all tiles in debug mode
    //
  }
  else
  {
    if (! thing_vision_can_see_tile(g, v, l, player, at)) {
      botcon_newline();
      botcon_newline();
      if (compiler_unused) {
        botcon("cannot see here.");
      }
      return;
    }
  }

  std::string all_things_description;

  level_cursor_describe_clear(g, v);

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, at)
  {
    if (! thing_is_described_cursor(it)) {
      continue;
    }

    auto one_desc = thing_description_get(g, v, l, it);
    if (one_desc.empty()) {
      continue;
    }

    //
    // So we give a warning prior to collecting burning things
    //
    if ((thing_is_hot(it) != 0) || thing_is_burning(it)) {
      one_desc = thing_name_long(g, v, l, it);
    }

    auto one_detail = thing_detail_get(g, v, l, it);
    if (! one_detail.empty()) {
      (void) level_cursor_describe_add(g, v, it);
    }

    //
    // Water and deep water exist at the same tile. Don't describe twice.
    //
    if (thing_is_water_shallow(it) && (level_is_water_deep_bool(g, v, l, at))) {
      continue;
    }

    one_desc = string_capitalize_first(one_desc);

    if (all_things_description.empty()) {
      all_things_description = one_desc;
      continue;
    }

    all_things_description += ". ";
    all_things_description += one_desc;
  }

  botcon_newline();

  if (((int) (all_things_description.empty())) != 0) {
    if (compiler_unused) {
      botcon("Nothing here.");
    }
    botcon_newline();
    return;
  }

  if ((int) (all_things_description.size()) > UI_BOTCON_WIDTH - 1) {
    botcon("Multiple items here.");
    return;
  }

  all_things_description += ".";
  wid_botcon_log(all_things_description);
}
