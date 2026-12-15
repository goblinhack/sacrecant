//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_main.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_spoint.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_popup.hpp"
#include "my_wids.hpp"

#include <SDL_keyboard.h>
#include <SDL_keycode.h>
#include <cmath>
#include <cstdint>

static WidPopup *wid_quit_window;

void wid_quit_destroy(Gamep g)
{
  if (wid_quit_window == nullptr) {
    return;
  }

  con("Quit menu: destroy");
  TRACE_INDENT();

  delete wid_quit_window;
  wid_quit_window = nullptr;
  game_state_reset(g, "widget quit destroy");
}

[[nodiscard]] static auto wid_quit_yes(Gamep g, Widp w, int x, int y, uint32_t button) -> bool
{
  con("Quit menu: yes");
  TRACE_INDENT();

  if (game_levels_get(g) != nullptr) {
    log("continue game");

    game_destroy_levels(g);
    wid_quit_destroy(g);
    wid_main_menu_select(g);
  } else {
    log("exit game");

    wid_quit_destroy(g);
    DIE_CLEAN("player chose quit");
  }
  return true;
}

[[nodiscard]] static auto wid_quit_no(Gamep g, Widp w, int x, int y, uint32_t button) -> bool
{
  con("Quit menu: no");
  TRACE_INDENT();

  wid_quit_destroy(g);

  if (game_levels_get(g) == nullptr) {
    wid_main_menu_select(g);
  }
  return true;
}

[[nodiscard]] static auto wid_quit_key_down(Gamep g, Widp w, const struct SDL_Keysym *key) -> bool
{
  con("Quit menu: key down");
  TRACE_INDENT();

  if (sdlk_eq(*key, game_key_console_get(g))) {
    (void) sound_play(g, "keypress");
    return false;
  }

  switch (key->mod) {
    case KMOD_LCTRL :
    case KMOD_RCTRL :
    default :
      switch (key->sym) {
        default :
          {
            TRACE();
            auto c = wid_event_to_char(key);
            switch (c) {
              case 'y' :
              case 'Y' :
                (void) sound_play(g, "keypress");
                (void) wid_quit_yes(g, nullptr, 0, 0, 0);
                return true;
              case 'n' :
              case 'N' :
                (void) sound_play(g, "keypress");
                (void) wid_quit_no(g, nullptr, 0, 0, 0);
                return true;
              case 'b' :
              case 'B' :
#ifndef WEB_BUILD
              case SDLK_ESCAPE :
#endif
                (void) sound_play(g, "keypress");
                (void) wid_quit_no(g, nullptr, 0, 0, 0);
                return true;
            }
          }
      }
  }

  return false;
}

void wid_quit_select(Gamep g)
{
  con("Quit menu: select");
  TRACE_INDENT();

  if (wid_quit_window != nullptr) {
    wid_quit_destroy(g);
  }

  auto m = TERM_WIDTH / 2;
  auto n = TERM_HEIGHT / 2;

  if (game_levels_get(g) != nullptr) {
    n = TERM_HEIGHT / 3;
  }

  spoint const outer_tl(m - (UI_WID_POPUP_WIDTH_NORMAL / 2), n - 3);
  spoint const outer_br(m + (UI_WID_POPUP_WIDTH_NORMAL / 2), n + 3);
  auto         width = outer_br.x - outer_tl.x;

  wid_quit_window = new WidPopup(g, "game quit", outer_tl, outer_br, nullptr, "", false, false);
  {
    TRACE();
    Widp w = wid_quit_window->wid_popup_container;
    wid_set_on_key_down(w, wid_quit_key_down);
  }

  int y_at = 0;
  {
    TRACE();
    auto *p = wid_quit_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Quit");

    spoint const tl(0, y_at);
    spoint const br(width, y_at);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text(w, "Quit game?");
  }

  y_at = 2;
  {
    TRACE();
    auto *p = wid_quit_window->wid_text_area->wid_text_area;
    auto *w = wid_new_green_button(g, p, "Yes");

    spoint const tl(0, y_at);
    spoint const br((width / 2) - 2, y_at + 2);
    wid_set_on_mouse_down(w, wid_quit_yes);
    wid_set_pos(w, tl, br);
    wid_set_text(w, UI_HIGHLIGHT_FMT_STR "Y" UI_RESET_FMT "es");
  }

  {
    TRACE();
    auto *p = wid_quit_window->wid_text_area->wid_text_area;
    auto *w = wid_new_red_button(g, p, "No");

    spoint const tl(width / 2, y_at);
    spoint const br(width - 2, y_at + 2);
    wid_set_on_mouse_down(w, wid_quit_no);
    wid_set_pos(w, tl, br);
    wid_set_text(w, UI_HIGHLIGHT_FMT_STR "N" UI_RESET_FMT "o");
  }

  wid_update(g, wid_quit_window->wid_text_area->wid_text_area);

  game_state_change(g, STATE_QUIT_MENU, "quit select");
}
