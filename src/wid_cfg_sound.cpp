//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_main.hpp"
#include "my_music.hpp"
#include "my_sdl_compat.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_spoint.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_popup.hpp"
#include "my_wids.hpp"

#include <cstdint>
#include <string>

static WidPopup *wid_cfg_sound_window;
static bool      local_g_config_changed;

static void wid_cfg_sound_destroy()
{
  TRACE();
  delete wid_cfg_sound_window;
  wid_cfg_sound_window   = nullptr;
  local_g_config_changed = false;
}

[[nodiscard]] static auto wid_cfg_sound_cancel(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();
  con("Sound config menu: Reload config");
  if (local_g_config_changed) {
    local_g_config_changed = false;
    (void) game_load_config(g);

    //
    // The mixer has to be told the music volume is back to the saved value
    //
    music_update_volume(g);
  }
  wid_cfg_sound_destroy();
  wid_options_menu_select(g);
  return true;
}

[[nodiscard]] static auto wid_cfg_sound_save(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();

  con("Sound config menu: Save config for sound");
  game_save_config(g);

  wid_cfg_sound_destroy();
  wid_options_menu_select(g);
  return true;
}

[[nodiscard]] static auto wid_cfg_sound_back(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();

  //
  // Going back without saving is the same as cancel. The back key (and escape) already do this, so
  // make sure the button does too, else the changed volumes (including the music volume already
  // applied to the mixer) stay in effect without having been saved.
  //
  return wid_cfg_sound_cancel(g, w, x, y, button);
}

[[nodiscard]] static auto wid_cfg_sound_effects_volume_incr(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();
  local_g_config_changed = true;
  con("Sound config menu: Increment sound volume");
  auto vol = game_sound_volume_get(g);
  game_sound_volume_set(g, vol + 1);
  if (game_sound_volume_get(g) > MIX_MAX_VOLUME) {
    game_sound_volume_set(g, MIX_MAX_VOLUME);
  }
  wid_cfg_sound_select(g);
  return true;
}

[[nodiscard]] static auto wid_cfg_sound_effects_volume_decr(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();
  local_g_config_changed = true;
  con("Sound config menu: Decrement sound volume");
  auto vol = game_sound_volume_get(g);
  game_sound_volume_set(g, vol - 1);
  if (game_sound_volume_get(g) < 0) {
    game_sound_volume_set(g, 0);
  }
  wid_cfg_sound_select(g);
  return true;
}

[[nodiscard]] static auto wid_cfg_sound_music_volume_incr(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();
  local_g_config_changed = true;
  con("Sound config menu: Increment music volume");
  auto vol = game_music_volume_get(g);
  game_music_volume_set(g, vol + 1);
  if (game_music_volume_get(g) > MIX_MAX_VOLUME) {
    game_music_volume_set(g, MIX_MAX_VOLUME);
  }
  wid_cfg_sound_select(g);
  music_update_volume(g);
  return true;
}

[[nodiscard]] static auto wid_cfg_sound_music_volume_decr(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();
  local_g_config_changed = true;
  con("Sound config menu: Decrement music volume");
  auto vol = game_music_volume_get(g);
  game_music_volume_set(g, vol - 1);
  if (game_music_volume_get(g) < 0) {
    game_music_volume_set(g, 0);
  }
  wid_cfg_sound_select(g);
  music_update_volume(g);
  return true;
}

[[nodiscard]] static auto wid_cfg_sound_key_down(Gamep g, Widp w, const struct SDL_Keysym *key) -> bool
{
  TRACE();

  if (sdlk_eq(*key, game_key_console_get(g))) {
    ((void) sound_play(g, "keypress"));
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
              case 'c' :
              case 'C' :
                (void) sound_play(g, "keypress");
                (void) wid_cfg_sound_cancel(g, nullptr, 0, 0, 0);
                return true;
              case 's' :
              case 'S' :
                (void) sound_play(g, "keypress");
                (void) wid_cfg_sound_save(g, nullptr, 0, 0, 0);
                return true;
              case 'b' :
              case 'B' :
#ifndef WEB_BUILD
              case SDLK_ESCAPE :
#endif
                (void) sound_play(g, "keypress");
                (void) wid_cfg_sound_cancel(g, nullptr, 0, 0, 0);
                return true;
            }
          }
      }
  }

  return false;
}

void wid_cfg_sound_select(Gamep g)
{
  TRACE();
  if (wid_cfg_sound_window != nullptr) {
    //
    // The volume buttons rebuild this window to show the new value. Destroying it clears the changed
    // flag, so keep it, else cancel would not reload the config.
    //
    bool const config_changed = local_g_config_changed;
    wid_cfg_sound_destroy();
    local_g_config_changed = config_changed;
  }

  auto m = TERM_WIDTH / 2;

  spoint const outer_tl(m - 16, (TERM_HEIGHT / 2) - 8);
  spoint const outer_br(m + 16, (TERM_HEIGHT / 2) + 8);

  auto width = outer_br.x - outer_tl.x - 2;

  wid_cfg_sound_window = new WidPopup(g, "Config sound select", outer_tl, outer_br, nullptr, "", false, false);

  {
    TRACE();
    Widp w = wid_cfg_sound_window->wid_popup_container;
    wid_set_on_key_down(w, wid_cfg_sound_key_down);
  }

  int y_at = 0;
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "configuration");

    spoint const tl(1, y_at);
    spoint const br(width, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text(w, "Volume (max " + std::to_string(MIX_MAX_VOLUME) + ")");
  }

  y_at = 3;
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_back_button(g, p, "BACK");

    spoint const tl(1, y_at);
    spoint const br(6, y_at + 2);
    wid_set_on_mouse_down(w, wid_cfg_sound_back);
    wid_set_pos(w, tl, br);
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_save_button(g, p, "Save");

    spoint const tl(width - 15, y_at);
    spoint const br(width - 10, y_at + 2);
    wid_set_on_mouse_down(w, wid_cfg_sound_save);
    wid_set_pos(w, tl, br);
    wid_set_text(w, UI_HIGHLIGHT_FMT_STR "S" UI_RESET_FMT "ave");
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_cancel_button(g, p, "Cancel");

    spoint const tl(width - 8, y_at);
    spoint const br(width - 1, y_at + 2);
    wid_set_on_mouse_down(w, wid_cfg_sound_cancel);
    wid_set_pos(w, tl, br);
    wid_set_text(w, UI_HIGHLIGHT_FMT_STR "C" UI_RESET_FMT "ancel");
  }

  y_at += 4;
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Effects volume");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w);
    wid_set_text(w, "Effects");
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bar_button(g, p, "Effects volume value");

    spoint const tl(width / 2, y_at);
    spoint const br((width / 2) + 8, y_at);
    wid_set_pos(w, tl, br);
    wid_set_text(w, std::to_string(game_sound_volume_get(g)));
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Effects value +");

    spoint const tl((width / 2) + 9, y_at);
    spoint const br((width / 2) + 11, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_sound_effects_volume_incr);
    wid_set_on_mouse_held(w, wid_cfg_sound_effects_volume_incr);
    wid_set_text(w, "+");
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Effects value -");

    spoint const tl((width / 2) + 12, y_at);
    spoint const br((width / 2) + 14, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_sound_effects_volume_decr);
    wid_set_on_mouse_held(w, wid_cfg_sound_effects_volume_decr);
    wid_set_text(w, "-");
  }

  y_at += 4;
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Music volume");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w);
    wid_set_text(w, "Music");
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bar_button(g, p, "Music volume value");

    spoint const tl(width / 2, y_at);
    spoint const br((width / 2) + 8, y_at);
    wid_set_pos(w, tl, br);
    wid_set_text(w, std::to_string(game_music_volume_get(g)));
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Music value +");

    spoint const tl((width / 2) + 9, y_at);
    spoint const br((width / 2) + 11, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_sound_music_volume_incr);
    wid_set_on_mouse_held(w, wid_cfg_sound_music_volume_incr);
    wid_set_text(w, "+");
  }
  {
    TRACE();
    auto *p = wid_cfg_sound_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Music value -");

    spoint const tl((width / 2) + 12, y_at);
    spoint const br((width / 2) + 14, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_sound_music_volume_decr);
    wid_set_on_mouse_held(w, wid_cfg_sound_music_volume_decr);
    wid_set_text(w, "-");
  }

  wid_update(g, wid_cfg_sound_window->wid_text_area->wid_text_area);
}
