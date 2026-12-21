//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_main.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_time.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_popup.hpp"
#include "my_wids.hpp"
#include <cstdint>

static WidPopup *wid_leftbar;
static bool      wid_leftbar_detail;
static uint32_t  wid_leftbar_last_change_ms;

[[nodiscard]] static auto wid_leftbar_create_window(Gamep g) -> bool;

static void wid_leftbar_over_begin(Gamep g, Widp w, int /*relx*/, int /*rely*/, int /*wheelx*/, int /*wheely*/)
{
  TRACE();

  if (! wid_leftbar_detail) {
    wid_leftbar_detail         = true;
    wid_leftbar_last_change_ms = static_cast< uint32_t >(user_visible_time_ms());
    (void) wid_leftbar_create_window(g);
  }
}

static void wid_leftbar_over_end(Gamep g, Widp w) { TRACE(); }

static void wid_leftbar_tick(Gamep g, Widp w)
{
  TRACE();

  if (wid_get_top_parent(wid_over) == wid_leftbar->wid_popup_container) {
    wid_leftbar_last_change_ms = static_cast< uint32_t >(user_visible_time_ms());
    return;
  }

  if (static_cast< uint32_t >(user_visible_time_ms()) - wid_leftbar_last_change_ms < 2000) {
    return;
  }

  if (! wid_leftbar_detail) {
    return;
  }

  wid_leftbar_detail = false;
  (void) wid_leftbar_create_window(g);
}

[[nodiscard]] static auto wid_leftbar_create_window(Gamep g) -> bool
{
  TRACE();
  DBG2("remake leftbar");

  wid_leftbar_fini(g);

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto         width = UI_LEFTBAR_WIDTH;
  spoint const tl(0, 0);
  spoint const br(width - 1, TERM_HEIGHT - 1);
  wid_leftbar = new WidPopup(g, "left bar", tl, br, nullptr, "", false, false);
  if (wid_leftbar == nullptr) {
    return false;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    player = game_mouse_over_player_get(g);
    if (player == nullptr) [[unlikely]] {
      player = game_cand_player_get_thing(g);
      if (player == nullptr) [[unlikely]] {
        return false;
      }
    }
  }

  auto *l = thing_level(g, v, player);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto *tp = thing_tp(player);
  if (tp == nullptr) [[unlikely]] {
    return false;
  }

  bool detail = wid_leftbar_detail;

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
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
    case STATE_PLAYING :             break;
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   detail = true; break;
    case GAME_STATE_ENUM_MAX :       break;
  }

  wid_thing_info(g, v, l, player, wid_leftbar, UI_LEFTBAR_WIDTH, detail);

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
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
    case STATE_PLAYING :             wid_leftbar->compress(g); break;
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       break;
  }

  wid_set_on_mouse_over_begin(wid_leftbar->wid_popup_container, wid_leftbar_over_begin);
  wid_set_on_mouse_over_end(wid_leftbar->wid_popup_container, wid_leftbar_over_end);
  wid_set_ignore_scroll_events(wid_leftbar->wid_popup_container, true);
  wid_set_on_tick(wid_leftbar->wid_popup_container, wid_leftbar_tick);

  return true;
}

void wid_leftbar_fini(Gamep g)
{
  TRACE();

  delete wid_leftbar;
  wid_leftbar = nullptr;
}

[[nodiscard]] auto wid_leftbar_init(Gamep g) -> bool
{
  TRACE();

  if (wid_leftbar != nullptr) {
    if (wid_get_top_parent(wid_over) == wid_leftbar->wid_popup_container) {
      return true;
    }
  }

  return wid_leftbar_create_window(g);
}
