//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_game_inlines.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wids.hpp"

#include <SDL_keyboard.h>
#include <SDL_keycode.h>
#include <cstdint>
#include <vector>

//
// Return true on the event being consumed
//
[[nodiscard]] auto game_mouse_down(Gamep g, int x, int y, uint32_t button) -> bool
{
  DBG("game mouse down");
  TRACE_INDENT();

  if (! g_opt_robot) {
    if (wid_some_recent_event_occurred()) {
      topcon("game mouse down, ignore, some event occurred");
      return false;
    }
  }

  if (g == nullptr) [[unlikely]] {
    DBG("game mouse down, ignore, no game");
    return false;
  }

  //
  // Follow the mouse path?
  //
  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    DBG("game mouse down, ignore, no levels");
    return true;
  }

  //
  // Have a level?
  //
  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    DBG("game mouse down, ignore, no level");
    return false;
  }

  //
  // If in level select mode, enter the new level
  //
  if (level_is_level_select(g, v, l)) {
    (void) level_select_mouse_down(g, v, l);
    return true;
  }

  //
  // Over the map?
  //
  if (! level_cursor_is_valid(g, v)) {
    DBG("game mouse down, ignore, no cursor valid");
    return false;
  }

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_PLAYING :             break;
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       DBG("game mouse down, ignore, not playing"); return false;
  }

  //
  // Returns true on the event being consumed
  //
  return thing_player_mouse_down(g, v, l, x, y, button);
}

[[nodiscard]] auto game_mouse_up(Gamep g, int x, int y, uint32_t button) -> bool { return false; }

[[nodiscard]] auto game_mouse_motion(Gamep g, int x, int y, int /*relx*/, int /*rely*/, int wheelx, int wheely) -> bool
{
  DBG("game mouse motion");
  TRACE();

  if (g == nullptr) [[unlikely]] {
    DBG("game motion, ignore, no game");
    return false;
  }

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  //
  // Have a level?
  //
  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_PLAYING :
      //
      // Update the cursor path
      //
      game_request_to_update_cursor_set(g);

      //
      // Over the map?
      //
      if (! level_cursor_is_valid(g, v)) {
        //
        // No, allow this so we can scroll the map when really zoomed out and we can go beyond the map edges
        //
        // return false;
      }

      level_scroll_delta(g, v, l, spoint(wheelx, -wheely));
      break;
    case STATE_LEVEL_SELECT_MENU :
      //
      // Update the cursor path
      //
      game_request_to_update_cursor_set(g);

      //
      // Scroll up and down only
      //
      level_scroll_delta(g, v, l, spoint(0, -wheely));

      //
      // To allow previews of levels
      //
      level_select_mouse_motion(g, v, l);
      break;
    case STATE_PLAYER_SELECT_MENU : [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU : [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :   [[fallthrough]];
    case STATE_SPELLBOOK_MENU :     [[fallthrough]];
    case STATE_COLLECT_MENU :       [[fallthrough]];
    case STATE_DEAD_MENU :          [[fallthrough]];
    case STATE_STATISTICS_MENU :    [[fallthrough]];
    case STATE_GENERATED :          [[fallthrough]];
    case STATE_GENERATING :         [[fallthrough]];
    case STATE_INIT :               [[fallthrough]];
    case STATE_INVENTORY_MENU :     [[fallthrough]];
    case STATE_ITEM_MENU :          [[fallthrough]];
    case STATE_KEYBOARD_MENU :      [[fallthrough]];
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

  return true;
}

#ifndef WEB_BUILD
[[nodiscard]] auto game_event_save(Gamep g) -> bool
{
  DBG("saving");
  TRACE();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  if (thing_is_dead(player)) {
    return false;
  }

  switch (game_state(g)) {
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You can only save games when you exit the level." UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  if (! level_is_level_select(g, v, l)) {
    IF_DEBUG
    {
      //
      // Allow saves when debugging
      //
    }
    else
    {
      //
      // No saves
      //
      topcon(UI_WARN_FMT_STR "You can only save games when you exit the level." UI_RESET_FMT);
      (void) sound_play(g, "error");
      return true;
    }
  }

  if (l->tick_in_progress) {
    game_request_to_save_game_set(g);
  } else {
    wid_save_select(g);
  }

  return true;
}

[[nodiscard]] auto game_event_load(Gamep g) -> bool
{
  DBG("loading");
  TRACE_INDENT();

  switch (game_state(g)) {
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       (void) sound_play(g, "error"); return false;
  }

  wid_load_select(g);

  return true;
}
#endif

[[nodiscard]] auto game_event_wait(Gamep g) -> bool
{
  DBG("wait");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    (void) sound_play(g, "error");
    topcon(UI_WARN_FMT_STR "Waiting failed." UI_RESET_FMT);
    return false;
  }

  if (thing_is_dead(player)) {
    topcon(UI_WARN_FMT_STR "You can't wait when you are dead!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You can't wait in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  //
  // Avoid duplicate wait messages
  //
  if (level_tick_is_in_progress(g, v, l) || level_tick_begin_is_requested(g, v, l)) {
    return true;
  }

  if (level_tick_begin_requested(g, v, l, "player waiting")) {
    topcon("You wait...");

    (void) thing_stamina_incr(g, v, l, player, 1);
  }

  return true;
}

[[nodiscard]] auto game_event_inventory(Gamep g) -> bool
{
  DBG("inventory");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "Inventory failed!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "Inventory cannot be opened in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  wid_inventory_show(g, v, l, player);

  return true;
}

[[nodiscard]] auto game_event_learn(Gamep g) -> bool
{
  DBG("learn");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "Spell learning failed!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot learn spells in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  wid_spell_learn(g, v, l, player);

  return true;
}

[[nodiscard]] auto game_event_cast(Gamep g) -> bool
{
  DBG("learn");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "Casting failed!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot cast spells in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  wid_spellbook(g, v, l, player);

  return true;
}

[[nodiscard]] auto game_event_cast_spell(Gamep g, Thingp spell, const std::string &option_name) -> bool
{
  DBG("cast");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot cast spells in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "You have no spell to cast!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (spell == nullptr) {
    topcon(UI_WARN_FMT_STR "You have no spell to cast!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  game_spell_mouse_over_currently_set(g, spell);
  game_request_to_remake_ui_set(g);

  if (! thing_spell_cast(g, v, l, spell, player, option_name)) {
    topcon(UI_WARN_FMT_STR "Spell casting failed!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  return true;
}

[[nodiscard]] auto game_event_cast_spell_slot(Gamep g, int index) -> bool
{
  DBG("cast");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot cast spells in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "You have no spell to cast!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  auto *spell = thing_spellbook_get_spell_n(g, v, l, player, index);
  if (spell == nullptr) {
    topcon(UI_WARN_FMT_STR "You have no spell to cast in slot %u!" UI_RESET_FMT, index + 1);
    (void) sound_play(g, "error");
    return false;
  }

  return game_event_cast_spell(g, spell);
}

[[nodiscard]] auto game_event_descend(Gamep g) -> bool
{
  DBG("descend");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot descend in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "You cannot descend !" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (thing_is_dead(player)) {
    topcon(UI_WARN_FMT_STR "You cannot descend when dead!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (! level_is_exit_bool(g, v, l, thing_at(g, v, l, player))) {
    topcon(UI_WARN_FMT_STR "There is no level exit here to descend." UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  player_reached_exit(g, v, l, player);

  (void) level_tick_begin_requested(g, v, l, "player descending");

  return true;
}

[[nodiscard]] auto game_event_ascend(Gamep g) -> bool
{
  DBG("ascend");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot descend in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "You cannot ascend!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (thing_is_dead(player)) {
    topcon(UI_WARN_FMT_STR "You cannot ascend when dead!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (! level_is_entrance_bool(g, v, l, thing_at(g, v, l, player))) {
    topcon(UI_WARN_FMT_STR "There is no level entrance here to ascend." UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  THING_DBG(g, v, l, player, "descend");
  TRACE_INDENT();

  player_reached_entrance(g, v, l);

  (void) level_tick_begin_requested(g, v, l, "player ascending");

  return true;
}

static auto game_event_jump(Gamep g) -> bool
{
  DBG("jump");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot jump in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "You cannot jump!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (thing_is_dead(player)) {
    topcon(UI_WARN_FMT_STR "You cannot jump when dead!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  auto to = v->cursor_at;
  auto at = thing_at(g, v, l, player);

  THING_DBG(g, v, l, player, "jump attempt to (%d,%d)", to.x, to.y);
  TRACE_INDENT();

  //
  // Can't jump when levitating.
  //
  if (thing_is_levitating(g, v, l, player)) {
    THING_DBG(g, v, l, player, "move instead to (%d,%d)", to.x, to.y);
    TRACE_INDENT();

    //
    // Use the existing mouse path
    //
    level_cursor_copy_mouse_path_to_player(g, v, l);

    player_state_change(g, v, l, PLAYER_STATE_PATH_REQUESTED);

    if (! player_check_if_target_needs_move_confirm(g, v, l, player, v->cursor_at)) {
      //
      // We may not be adjacent to the jump target, so allow the player to walk there
      //
      player_state_change(g, v, l, PLAYER_STATE_FOLLOWING_PATH);
    }
    return true;
  }

  if (level_is_cursor_path_jump_over_hazard_or_obstacle_bool(g, v, l, to, player)) {
    //
    // If there is a hazard at the target, then go through the normal mouse
    // code which will walk up to the edge of the chasm and then jump, and
    // can offer a confirm box.
    //
    THING_DBG(g, v, l, player, "trying to jump into hazard");
    level_cursor_copy_mouse_path_to_player(g, v, l);

    //
    // If trying to jump diagonally between walls, the move path will be zero
    // in size. However we want to allow the jump.
    //
    if (thing_move_path_size(g, v, l, player) == 0) {
      if (adjacent(to, at)) {
        std::vector< bpoint > move_path;
        move_path.push_back(to);
        level_cursor_copy_path_to_player(g, v, l, move_path);
      }
    }

    if (thing_move_path_size(g, v, l, player) == 0) {
      topcon("I can't jump there.");
      return false;
    }

    player_state_change(g, v, l, PLAYER_STATE_PATH_REQUESTED);

    if (! player_check_if_target_needs_move_confirm(g, v, l, player, v->cursor_at)) {
      //
      // We may not be adjacent to the jump target, so allow the player to walk there
      //
      player_state_change(g, v, l, PLAYER_STATE_FOLLOWING_PATH);
    }
    return true;
  }

  if (level_tick_is_in_progress(g, v, l) || level_tick_begin_is_requested(g, v, l)) {
    topcon(UI_WARN_FMT_STR "You cannot jump that quickly!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return true;
  }

  //
  // Else, just jump, which cannot be done by mouse means unless it is
  // obvious and the target is a chasm.
  //
  if (! player_jump(g, v, l, player, v->cursor_at)) {
    return false;
  }

  return true;
}

static auto game_event_throw(Gamep g) -> bool
{
  DBG("throw");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  switch (game_state(g)) {
    case STATE_PLAYING :             break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :
      topcon(UI_WARN_FMT_STR "You cannot throw in this state!" UI_RESET_FMT);
      (void) sound_play(g, "error");
      return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    topcon(UI_WARN_FMT_STR "You cannot throw!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (thing_is_dead(player)) {
    topcon(UI_WARN_FMT_STR "You cannot throw when dead!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return false;
  }

  if (level_tick_is_in_progress(g, v, l) || level_tick_begin_is_requested(g, v, l)) {
    topcon(UI_WARN_FMT_STR "You cannot throw that quickly!" UI_RESET_FMT);
    (void) sound_play(g, "error");
    return true;
  }

  std::vector< Thingp > items;

  //
  // Collect all throwable items
  //
  FOR_ALL_INVENTORY_ITEMS(g, v, l, player, item)
  {
    if (thing_is_throwable(item)) {
      items.push_back(item);
    }
  }

  if (items.empty()) {
    topcon(UI_WARN_FMT_STR "You have nothing that can be thrown." UI_RESET_FMT);
    (void) sound_play(g, "error");
    return true;
  }

  wid_throw_item_show(g, v, l, player, items);

  return true;
}

static auto game_event_abort(Gamep g) -> bool
{
  DBG("throw");
  TRACE_INDENT();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  if (level_is_level_select(g, v, l)) {
    (void) sound_play(g, "error");
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    (void) sound_play(g, "error");
    return false;
  }

  if (thing_is_dead(player)) {
    (void) sound_play(g, "error");
    return false;
  }

  if (level_tick_is_in_progress(g, v, l) || level_tick_begin_is_requested(g, v, l)) {
    (void) sound_play(g, "error");
    return true;
  }

  game_state_reset(g, "aborted task");
  (void) sound_play(g, "error");
  return true;
}

[[nodiscard]] auto game_event_help(Gamep g) -> bool
{
  DBG("help");
  TRACE_INDENT();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  if (thing_is_dead(player)) {
    return false;
  }

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_PLAYING :             break;
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       DBG("ignore, not playing"); return false;
  }

  wid_cfg_help_select(g);

  return true;
}

[[nodiscard]] auto game_event_quit(Gamep g) -> bool
{
  DBG("quitting");
  TRACE_INDENT();

  switch (game_state(g)) {
    case STATE_PLAYING :             [[fallthrough]];
    case STATE_MAIN_MENU :           break;
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       DBG("ignore, not playing"); return false;
  }

  if (g_opt_quick_start) {
    DIE_CLEAN("Quick quit");
  }

  if (g_opt_level_select_menu || g_opt_player_select_menu || g_opt_game_over_select_menu) {
    DIE_CLEAN("Quick quit from level select");
  }

  wid_quit_select(g);

  return true;
}

[[nodiscard]] auto game_input(Gamep g, const SDL_Keysym *key) -> bool
{
  DBG("pressed a key");
  TRACE_INDENT();

  if (g == nullptr) [[unlikely]] {
    DBG("pressed a key; no game");
    return false;
  }

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    DBG("pressed a key; no levels");
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    DBG("pressed a key; no player");
    return false;
  }

  if (sdlk_eq(*key, game_key_console_get(g))) {
    DBG("pressed a key; over console, ignore");
    (void) sound_play(g, "keypress");
    return false;
  }

  if (sdlk_eq(*key, game_key_quit_get(g))) {
    DBG("pressed quit key");
    (void) sound_play(g, "keypress");
    (void) game_event_quit(g);
    return true;
  }

  if (sdlk_eq(*key, game_key_help_get(g))) {
    DBG("pressed help key");
    TRACE_INDENT();
    (void) sound_play(g, "keypress");
    (void) game_event_help(g);
    return true;
  }

#ifndef WEB_BUILD
  if (sdlk_eq(*key, game_key_load_get(g))) {
    DBG("pressed load key");
    TRACE_INDENT();
    DBG("Loading game");
    (void) sound_play(g, "keypress");
    (void) game_event_load(g);
    return true;
  }

  if (sdlk_eq(*key, game_key_save_get(g))) {
    DBG("pressed save key");
    TRACE_INDENT();
    (void) sound_play(g, "keypress");
    (void) game_event_save(g);
    return true;
  }
#endif

  if (sdlk_eq(*key, game_key_abort_get(g))) {
    DBG("pressed abort key");
    TRACE_INDENT();
    game_event_abort(g);
    return true;
  }

  switch (game_state(g)) {
    case STATE_LEVEL_SELECT_MENU :
      if (sdlk_eq(*key, game_key_ascii_toggle_get(g))) {
        DBG("Zoom alt");
        game_map_ascii_toggle(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }
      break;

    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_PLAYING :
      if (sdlk_eq(*key, game_key_zoom_in_get(g))) {
        DBG("Zoom in");
        game_map_zoom_incr(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }
      if (sdlk_eq(*key, game_key_zoom_toggle_get(g))) {
        DBG("Zoom alt");
        game_map_zoom_toggle(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_ascii_toggle_get(g))) {
        DBG("Zoom alt");
        game_map_ascii_toggle(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_wait_get(g))) {
        DBG("pressed wait key");
        (void) game_event_wait(g);
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_inventory_get(g))) {
        DBG("pressed inventory key");
        (void) game_event_inventory(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_learn_get(g))) {
        DBG("pressed learn key");
        (void) game_event_learn(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_cast_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell1_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 0);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell2_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 1);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell3_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 2);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell4_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 3);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell5_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 4);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell6_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 5);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell7_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 6);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell8_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 7);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell9_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 8);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell10_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 9);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell11_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 10);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell12_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 11);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell13_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 12);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell14_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 13);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell15_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 14);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell16_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 15);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell17_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 16);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell18_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 17);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell19_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 18);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_spell20_get(g))) {
        DBG("pressed cast key");
        (void) game_event_cast_spell_slot(g, 19);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_ascend_get(g))) {
        DBG("pressed ascend key");
        (void) game_event_ascend(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_descend_get(g))) {
        DBG("pressed descend key");
        (void) game_event_descend(g);
        (void) sound_play(g, "keypress");
        return false; // To avoid click noise
      }

      if (sdlk_eq(*key, game_key_jump_get(g))) {
        DBG("pressed jump key");
        TRACE_INDENT();
        game_event_jump(g);
        (void) sound_play(g, "keypress");
        return true;
      }

      if (sdlk_eq(*key, game_key_throw_get(g))) {
        DBG("pressed throw key");
        TRACE_INDENT();
        game_event_throw(g);
        (void) sound_play(g, "keypress");
        return true;
      }

      if (sdlk_eq(*key, game_key_fire_get(g))) {
        if (g_opt_robot) {
          if (! thing_is_dead(player)) {
            auto *l = thing_level(g, v, player);
            if (l != nullptr) {
              (void) player_fire(g, v, l, 0, 0, nullptr, v->cursor_at);
            }
            return true;
          }
        }
        return false;
      }
      if (sdlk_eq(*key, game_key_move_up_get(g))) {
        return false;
      }
      if (sdlk_eq(*key, game_key_move_down_get(g))) {
        return false;
      }
      if (sdlk_eq(*key, game_key_move_left_get(g))) {
        return false;
      }
      if (sdlk_eq(*key, game_key_move_right_get(g))) {
        return false;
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
    case GAME_STATE_ENUM_MAX :      DBG("game mouse down, ignore, not playing"); return false;
  }

  switch (key->mod) {
    case KMOD_LCTRL :
    case KMOD_RCTRL :
    default :
      switch (key->sym) {
        default :
          {
            auto c = wid_event_to_char(key);
            switch (c) {
              case '0' :
              case '1' :
              case '2' :
              case '3' :
              case '4' :
              case '5' :
              case '6' :
              case '7' :
              case '8' :
              case '9' :
              case 'a' :
              case 'b' :
              case 'c' :
              case 'd' :
              case 'e' :
              case 'f' :
              case 'g' :
              case 'h' :
              case 'i' :
              case 'j' :
              case 'k' :
              case 'l' :
              case 'm' :
              case 'n' :
              case 'o' :
              case 'p' :
              case 'q' :
              case 'r' :
              case 's' :
              case 't' :
              case 'u' :
              case 'v' :
              case 'w' :
              case 'x' :
              case 'y' :
              case 'z' :
              case '?' :
              case '-' :
              case '+' :
              case '=' : (void) game_event_help(g);
            }
          }
      }
  }

  switch (game_state(g)) {
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_GENERATED :           [[fallthrough]];
    case STATE_GENERATING :          [[fallthrough]];
    case STATE_INIT :                [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_KEYBOARD_MENU :       [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_LOAD_MENU :           [[fallthrough]];
    case STATE_LOADED :              [[fallthrough]];
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case STATE_PLAYING :             [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : game_state_reset(g, "pressed escape"); break;
    case GAME_STATE_ENUM_MAX :       DBG("game input, ignore, not playing"); return false;
  }

  return false;
}
