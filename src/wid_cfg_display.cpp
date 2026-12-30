//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_cpp_template.hpp"
#include "my_game.hpp"
#include "my_gfx.hpp"
#include "my_globals.hpp"
#include "my_main.hpp" // NOLINT
#include "my_sdl_compat.hpp"
#include "my_sdl_event.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_spoint.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_popup.hpp"
#include "my_wids.hpp"

#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>
#include <vector>

static WidPopup *wid_cfg_display_window;

static SDL_DisplayMode pending_mode;
static bool            pending_mode_set;
static bool            menu_was_created_due_to_game_restarting;

static void wid_cfg_display_destroy()
{
  if (wid_cfg_display_window == nullptr) {
    return;
  }

  con("Display config menu: destroy");
  TRACE_INDENT();

  delete wid_cfg_display_window;
  wid_cfg_display_window = nullptr;
}

[[nodiscard]] static auto wid_cfg_display_save(Gamep g, int y, uint32_t button) -> bool
{
  con("Display config menu: save");
  TRACE_INDENT();

  game_save_config(g);

  wid_cfg_display_destroy();

  g_need_restart_with_given_arguments = "--restart-in-gfx-menu";
  wid_main_menu_destroy(g);

  return true;
}

[[nodiscard]] static auto wid_cfg_display_cancel(Gamep g, int y, uint32_t button) -> bool
{
  con("Display config menu: cancel");
  TRACE_INDENT();

  //
  // Do not carry an un-applied resolution over to the next time the menu is opened
  //
  pending_mode_set = false;

  wid_cfg_display_destroy();
  if (menu_was_created_due_to_game_restarting) {
    wid_options_menu_destroy(g);
    wid_main_menu_select(g);
  } else {
    wid_options_menu_select(g);
  }
  return true;
}

[[nodiscard]] static auto wid_cfg_display_back(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: back");
  TRACE_INDENT();

  pending_mode_set = false;

  wid_cfg_display_destroy();
  if (menu_was_created_due_to_game_restarting) {
    wid_options_menu_destroy(g);
    wid_main_menu_select(g);
  } else {
    wid_options_menu_select(g);
  }
  return true;
}

[[nodiscard]] static auto wid_cfg_display_vsync_enable_toggle(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: vsync toggle");
  TRACE_INDENT();

  if (gfx_vsync_enable_get(g)) {
    gfx_vsync_enable_unset(g);
  } else {
    gfx_vsync_enable_set(g);
  }
  gfx_vsync_update(g);

  (void) wid_cfg_display_save(g, 0, 0);
  return true;
}

[[nodiscard]] static auto wid_cfg_display_font_toggle(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: font toggle");
  TRACE_INDENT();

  if (game_config_font_get(g) == UI_FONT_1) {
    game_config_font_set(g, UI_FONT_2);
  } else if (game_config_font_get(g) == UI_FONT_2) {
    game_config_font_set(g, UI_FONT_ASCII);
  } else {
    game_config_font_set(g, UI_FONT_1);
  }

  gfx_update(g);

  (void) wid_cfg_display_save(g, 0, 0);
  return true;
}

[[nodiscard]] static auto wid_cfg_display_fullscreen_toggle(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: fullscreen toggle");
  TRACE_INDENT();

  if (game_gfx_fullscreen_get(g)) {
    game_gfx_fullscreen_unset(g);
  } else {
    game_gfx_fullscreen_set(g);
  }

  if (game_gfx_fullscreen_get(g)) {
    game_gfx_fullscreen_desktop_unset(g);
  }

  if (game_gfx_fullscreen_get(g)) {
    sdl_compat_set_window_fullscreen(sdl.window, SDL_WINDOW_FULLSCREEN);
  } else if (game_gfx_fullscreen_desktop_get(g)) {
    sdl_compat_set_window_fullscreen(sdl.window, SDL_WINDOW_FULLSCREEN_DESKTOP);
  } else {
    sdl_compat_set_window_fullscreen(sdl.window, 0);
  }

  (void) wid_cfg_display_save(g, 0, 0);
  return true;
}

[[nodiscard]] static auto wid_cfg_display_fullscreen_desktop_toggle(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: desktop toggle");
  TRACE_INDENT();

  if (game_gfx_fullscreen_desktop_get(g)) {
    game_gfx_fullscreen_desktop_unset(g);
  } else {
    game_gfx_fullscreen_desktop_set(g);
  }

  if (game_gfx_fullscreen_desktop_get(g)) {
    game_gfx_fullscreen_unset(g);
  }

  if (game_gfx_fullscreen_get(g)) {
    sdl_compat_set_window_fullscreen(sdl.window, SDL_WINDOW_FULLSCREEN);
  } else if (game_gfx_fullscreen_desktop_get(g)) {
    sdl_compat_set_window_fullscreen(sdl.window, SDL_WINDOW_FULLSCREEN_DESKTOP);
  } else {
    sdl_compat_set_window_fullscreen(sdl.window, 0);
  }

  (void) wid_cfg_display_save(g, 0, 0);
  return true;
}

[[nodiscard]] static auto wid_cfg_display_borderless_toggle(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: borderless toggle");
  TRACE_INDENT();

  if (game_gfx_borderless_get(g)) {
    game_gfx_borderless_unset(g);
  } else {
    game_gfx_borderless_set(g);
  }

  SDL_SetWindowBordered(sdl.window, game_gfx_borderless_get(g) ? SDL_TRUE : SDL_FALSE); // NOLINT

  (void) wid_cfg_display_save(g, 0, 0);
  return true;
}

[[nodiscard]] static auto wid_cfg_other_fps_counter_toggle(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: fps toggle");
  TRACE_INDENT();

  if (game_fps_counter_get(g)) {
    game_fps_counter_unset(g);

  } else {
    game_fps_counter_set(g);
  }

  (void) wid_cfg_display_save(g, 0, 0);
  return true;
}

[[nodiscard]] static auto wid_cfg_display_resolution_apply(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: apply");
  TRACE_INDENT();

  SDL_DisplayMode const mode = pending_mode;
  pending_mode_set           = false;

  game_config_pix_width_set(g, mode.w);
  game_config_pix_height_set(g, mode.h);
  SDL_SetWindowSize(sdl.window, mode.w, mode.h);
  (void) wid_cfg_display_save(g, 0, 0);

  return true;
}

//
// The mac menu bar can mean the current requested resolution is slightly
// different from what we can request. Find the closest match.
//
static auto wid_cfg_display_find_closest_resolution() -> std::string
{
  TRACE();

  int w {};
  int h {};
  SDL_GetWindowSize(sdl.window, &w, &h);

  auto current_res = std::to_string(w) + "x" + std::to_string(h);
  log("find closest resolution to %s:", current_res.c_str());

  //
  // Find the closest mode
  //
  int         dist      = 0;
  int         best_dist = INT_MAX;
  std::string best_cand;

  auto n = sdl_compat_num_display_modes();
  for (int i = 0; i < n; ++i) {
    SDL_DisplayMode mode;
    sdl_compat_get_display_mode(i, &mode);

    auto cand_res = std::to_string(mode.w) + "x" + std::to_string(mode.h);
    dist          = abs(((w - mode.w) * 10000) + (h - mode.h));
    log(" - candidate %s dist %d", cand_res.c_str(), dist);

    if (dist < best_dist) {
      best_cand = std::to_string(mode.w) + "x" + std::to_string(mode.h);
      best_dist = dist;
    }
  }

  if (! best_cand.empty()) {
    log(" - best %s", best_cand.c_str());
    return best_cand;
  }

  //
  // Failsafe, just choose a matching mode
  //
  if (best_cand.empty()) {
    for (int i = 0; i < n; ++i) {
      SDL_DisplayMode mode;
      sdl_compat_get_display_mode(i, &mode);
      best_cand = std::to_string(mode.w) + "x" + std::to_string(mode.h);
      break;
    }
  }

  log("chose fallback resolution of: %s", best_cand.c_str());

  return best_cand;
}

[[nodiscard]] static auto wid_cfg_display_resolution_incr(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: resolution incr");
  TRACE_INDENT();

  //
  // What is the starting resolution?
  //
  std::string current_res;

  if (pending_mode_set) {
    current_res = std::to_string(pending_mode.w) + "x" + std::to_string(pending_mode.h);
    con("Display config menu: Increment resolution (pending %s)", current_res.c_str());
  } else {
    current_res = wid_cfg_display_find_closest_resolution();
    con("Display config menu: Increment resolution (current %s)", current_res.c_str());
  }

  auto                                     n = sdl_compat_num_display_modes();
  std::string                              chosen;
  std::vector< std::string >               cands;
  std::map< std::string, SDL_DisplayMode > modes;
  for (int i = 0; i < n; ++i) {
    SDL_DisplayMode mode;
    sdl_compat_get_display_mode(i, &mode);
    auto cand = std::to_string(mode.w) + "x" + std::to_string(mode.h);
    push_back_if_unique(cands, cand);
    modes[ cand ] = mode;
  }
  for (int i = 0; std::cmp_less(i, cands.size()); ++i) {
    const auto &cand = cands[ (size_t) (i) ];
    if (current_res == cand) {
      if (i > 0) {
        chosen = cands[ (size_t) (i - 1) ];
        log(" - candidate: %s (current)", cand.c_str());
      } else {
        log(" - candidate: %s (at max)", cand.c_str());
      }
    } else {
      log(" - candidate: %s", cand.c_str());
    }
  }
  if (! chosen.empty()) {
    SDL_DisplayMode const mode = modes[ chosen ];
    log(" - chosen: %s", chosen.c_str());
    pending_mode_set = true;
    pending_mode     = mode;
    con("Display config menu: Pending resolution %s", chosen.c_str());

    //
    // Redraw the menu, but remember how we got here, else back/cancel will go to the wrong menu
    //
    wid_cfg_display_select(g, menu_was_created_due_to_game_restarting);
  } else {
    (void) sound_play(g, "error");
    con("Display config menu: At maximum resolution (current %s)", current_res.c_str());
  }

  return true;
}

[[nodiscard]] static auto wid_cfg_display_resolution_decr(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  con("Display config menu: resolution decr");
  TRACE_INDENT();

  //
  // What is the starting resolution?
  //
  std::string current_res;

  if (pending_mode_set) {
    current_res = std::to_string(pending_mode.w) + "x" + std::to_string(pending_mode.h);
    con("Display config menu: Decrement resolution (pending %s)", current_res.c_str());
  } else {
    current_res = wid_cfg_display_find_closest_resolution();
    con("Display config menu: Decrement resolution (current %s)", current_res.c_str());
  }

  auto                                     n = sdl_compat_num_display_modes();
  std::string                              chosen;
  std::vector< std::string >               cands;
  std::map< std::string, SDL_DisplayMode > modes;
  for (int i = 0; i < n; ++i) {
    SDL_DisplayMode mode;
    sdl_compat_get_display_mode(i, &mode);
    auto cand = std::to_string(mode.w) + "x" + std::to_string(mode.h);
    push_back_if_unique(cands, cand);
    modes[ cand ] = mode;
  }
  for (int i = 0; std::cmp_less(i, cands.size()); ++i) {
    const auto &cand = cands[ (size_t) (i) ];
    if (current_res == cand) {
      if (i < (int) (cands.size()) - 1) {
        chosen = cands[ (size_t) (i + 1) ];
        log(" - candidate: %s (current)", cand.c_str());
      } else {
        log(" - candidate: %s (at max)", cand.c_str());
      }
    } else {
      log(" - candidate: %s", cand.c_str());
    }
  }
  if (! chosen.empty()) {
    SDL_DisplayMode const mode = modes[ chosen ];
    log(" - chosen: %s", chosen.c_str());
    pending_mode_set = true;
    pending_mode     = mode;
    con("Display config menu: Pending resolution %s", chosen.c_str());

    //
    // Redraw the menu, but remember how we got here, else back/cancel will go to the wrong menu
    //
    wid_cfg_display_select(g, menu_was_created_due_to_game_restarting);
  } else {
    (void) sound_play(g, "error");
    con("Display config menu: At minimum resolution (current %s)", current_res.c_str());
  }

  return true;
}

[[nodiscard]] static auto wid_cfg_display_key_down(Gamep g, Widp w, const struct SDL_Keysym *key) -> bool
{
  con("Display config menu: key down");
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
              case 'c' :
              case 'C' :
                (void) sound_play(g, "keypress");
                (void) wid_cfg_display_cancel(g, 0, 0);
                return true;
              case 's' :
              case 'S' :
                (void) sound_play(g, "keypress");
                (void) wid_cfg_display_save(g, 0, 0);
                return true;
              case 'b' :
              case 'B' :
#ifndef WEB_BUILD
              case SDLK_ESCAPE :
#endif
                (void) sound_play(g, "keypress");
                (void) wid_cfg_display_cancel(g, 0, 0);
                return true;
            }
          }
      }
  }

  return false;
}

void wid_cfg_display_select(Gamep g, bool menu_was_created_due_to_game_restarting_in)
{
  con("Display config menu: select");
  TRACE();

  if (wid_cfg_display_window != nullptr) {
    wid_cfg_display_destroy();
  }

  menu_was_created_due_to_game_restarting = menu_was_created_due_to_game_restarting_in;

  auto m = TERM_WIDTH / 2;

  spoint const outer_tl(m - 27, (TERM_HEIGHT / 2) - 18);
  spoint const outer_br(m + 27, (TERM_HEIGHT / 2) + 18);

  auto width = outer_br.x - outer_tl.x - 2;

  wid_cfg_display_window = new WidPopup(g, "Gfx select", outer_tl, outer_br, nullptr, "", false, false);
  {
    TRACE();
    Widp w = wid_cfg_display_window->wid_popup_container;
    wid_set_on_key_down(w, wid_cfg_display_key_down);
  }

  int y_at = 0;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "configuration");

    spoint const tl(1, y_at);
    spoint const br(width, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text(w, "Display configuration");
  }

  y_at = 3;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_back_button(g, p, "BACK");

    spoint const tl(1, y_at);
    spoint const br(6, y_at + 2);
    wid_set_on_mouse_down(w, wid_cfg_display_back);
    wid_set_pos(w, tl, br);
  }

  if (pending_mode_set) {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_menu_button(g, p, "Apply");

    spoint const tl(10, y_at);
    spoint const br(16, y_at + 2);
    wid_set_on_mouse_down(w, wid_cfg_display_resolution_apply);
    wid_set_pos(w, tl, br);
    wid_set_text(w, "Apply");
  }

  /////////////////////////////////////////////////////////////////////////
  // resolution
  /////////////////////////////////////////////////////////////////////////
  y_at += 4;

  if (pending_mode_set) {
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_square_button(g, p, "Resolution");

      spoint const tl(1, y_at);
      spoint const br(12, y_at);
      wid_set_shape_none(w);
      wid_set_pos(w, tl, br);
      wid_set_text_lhs(w, true);
      wid_set_text(w, "Requested");
    }
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_square_button(g, p, "Resolution value");

      spoint const tl(width / 2, y_at);
      spoint const br((width / 2) + 10, y_at + 0);
      wid_set_shape_none(w);
      wid_set_pos(w, tl, br);

      auto res = std::to_string(pending_mode.w) + "x" + std::to_string(pending_mode.h);

      wid_set_text(w, res);
      wid_set_text_lhs(w, true);
    }

    y_at++;
  }

  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Resolution");

    spoint const tl(1, y_at);
    spoint const br(12, y_at);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Display");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Resolution value");

    spoint const tl(width / 2, y_at);
    spoint const br((width / 2) + 10, y_at + 0);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);

    auto res = std::to_string(game_window_pix_width_get(g)) + "x" + std::to_string(game_window_pix_height_get(g));

    wid_set_text(w, res);
    wid_set_text_lhs(w, true);
  }

  if (game_window_pix_width_get(g) != game_config_pix_width_get(g)) {
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_square_button(g, p, "Game resolution");

      spoint const tl(1, y_at + 1);
      spoint const br(15, y_at + 1);
      wid_set_shape_none(w);
      wid_set_pos(w, tl, br);
      wid_set_text_lhs(w, true);
      wid_set_text(w, "Game");
    }
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_square_button(g, p, "Resolution value");

      spoint const tl(width / 2, y_at + 1);
      spoint const br((width / 2) + 10, y_at + 1);
      wid_set_shape_none(w);
      wid_set_pos(w, tl, br);

      auto res = std::to_string(game_config_pix_width_get(g)) + "x" + std::to_string(game_config_pix_height_get(g));

      wid_set_text(w, res);
      wid_set_text_lhs(w, true);
    }
  }

  if (! game_gfx_fullscreen_desktop_get(g)) {
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_bright_button(g, p, "Resolution value +");

      spoint const tl((width / 2) + 12, y_at);
      spoint const br((width / 2) + 14, y_at + 2);
      wid_set_pos(w, tl, br);
      wid_set_on_mouse_down(w, wid_cfg_display_resolution_incr);
      wid_set_text(w, "+");
    }
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_bright_button(g, p, "Resolution value -");

      spoint const tl((width / 2) + 16, y_at);
      spoint const br((width / 2) + 18, y_at + 2);
      wid_set_pos(w, tl, br);
      wid_set_on_mouse_down(w, wid_cfg_display_resolution_decr);
      wid_set_text(w, "-");
    }
  }
  y_at += 2;

  /////////////////////////////////////////////////////////////////////////
  // Terminal
  /////////////////////////////////////////////////////////////////////////
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Terminal");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Terminal");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Terminal value");

    spoint const tl(width / 2, y_at);
    spoint const br((width / 2) + 12, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);

    auto res = std::to_string(TERM_WIDTH) + "x" + std::to_string(TERM_HEIGHT);
    wid_set_text(w, res);
    wid_set_text_lhs(w, true);
  }
  y_at += 1;

  /////////////////////////////////////////////////////////////////////////
  // ascii font
  /////////////////////////////////////////////////////////////////////////
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Font actual pixel size");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Font actual pixel size");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Font size value");

    spoint const tl(width / 2, y_at);
    spoint const br((width / 2) + 12, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);

    auto fw  = game_ascii_pix_width_get(g);
    auto fh  = game_ascii_pix_height_get(g);
    auto res = std::to_string(fw) + "x" + std::to_string(fh);
    wid_set_text(w, res);
    wid_set_text_lhs(w, true);
  }
  y_at += 2;

  /////////////////////////////////////////////////////////////////////////
  // Fullscreen desktop
  /////////////////////////////////////////////////////////////////////////
  y_at++;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Full desktop");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Full desktop");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Fullscreen value");

    spoint const tl(23, y_at);
    spoint const br(37, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_display_fullscreen_desktop_toggle);

    if (game_gfx_fullscreen_desktop_get(g)) {
      wid_set_text(w, "True");
    } else {
      wid_set_text(w, "False");
    }
  }

  if (game_gfx_fullscreen_desktop_get(g)) {
    y_at += 4;
    {
      TRACE();
      auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
      auto *w = wid_new_square_button(g, p, "Notice");

      spoint const tl(1, y_at);
      spoint const br(width - 2, y_at);
      wid_set_shape_none(w);
      wid_set_pos(w, tl, br);
      wid_set_text(w, "^^ Disable to change resolution ^^");
      wid_set_text_lhs(w, true);
    }
  }

  /////////////////////////////////////////////////////////////////////////
  // Fullscreen
  /////////////////////////////////////////////////////////////////////////
  y_at += 3;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Fullscreen");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Fullscreen");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Fullscreen value");

    spoint const tl(23, y_at);
    spoint const br(37, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_display_fullscreen_toggle);

    if (game_gfx_fullscreen_get(g)) {
      wid_set_text(w, "True");
    } else {
      wid_set_text(w, "False");
    }
  }

  /////////////////////////////////////////////////////////////////////////
  // Borderless
  /////////////////////////////////////////////////////////////////////////
  y_at += 3;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Borderless");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Borderless window");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Borderless");

    spoint const tl(23, y_at);
    spoint const br(37, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_display_borderless_toggle);

    if (game_gfx_borderless_get(g)) {
      wid_set_text(w, "True");
    } else {
      wid_set_text(w, "False");
    }
  }

  /////////////////////////////////////////////////////////////////////////
  // vsync
  /////////////////////////////////////////////////////////////////////////
  y_at += 3;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Vertical sync");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Vertical sync");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Vertical sync value");

    spoint const tl(23, y_at);
    spoint const br(37, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_display_vsync_enable_toggle);

    if (gfx_vsync_enable_get(g)) {
      wid_set_text(w, "True");
    } else {
      wid_set_text(w, "False");
    }
  }

  /////////////////////////////////////////////////////////////////////////
  // font
  /////////////////////////////////////////////////////////////////////////
  y_at += 3;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "Font");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "Font");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "Font value");

    spoint const tl(23, y_at);
    spoint const br(37, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_display_font_toggle);

    if (game_config_font_get(g) == UI_FONT_1) {
      wid_set_text(w, "PressStart");
    } else if (game_config_font_get(g) == UI_FONT_2) {
      wid_set_text(w, "Pixel");
    } else {
      wid_set_text(w, "Ascii");
    }
  }

  //////////////////////////////////////////////////////////////////////
  // fps
  //////////////////////////////////////////////////////////////////////
  y_at += 3;
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_square_button(g, p, "FPS counter");

    spoint const tl(1, y_at);
    spoint const br(width / 2, y_at + 2);
    wid_set_shape_none(w);
    wid_set_pos(w, tl, br);
    wid_set_text_lhs(w, true);
    wid_set_text(w, "FPS counter");
  }
  {
    TRACE();
    auto *p = wid_cfg_display_window->wid_text_area->wid_text_area;
    auto *w = wid_new_bright_button(g, p, "FPS counter value");

    spoint const tl(23, y_at);
    spoint const br(37, y_at + 2);
    wid_set_pos(w, tl, br);
    wid_set_on_mouse_down(w, wid_cfg_other_fps_counter_toggle);

    if (game_fps_counter_get(g)) {
      wid_set_text(w, "True");
    } else {
      wid_set_text(w, "False");
    }
  }

  wid_update(g, wid_cfg_display_window->wid_text_area->wid_text_area);
}
