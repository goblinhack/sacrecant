//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_cpp_template.hpp"
#include "my_game.hpp"
#include "my_game_inlines.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_music.hpp"
#include "my_sdl_compat.hpp"
#include "my_sdl_proto.hpp"
#include "my_sound.hpp"
#include "my_spoint.hpp"
#include "my_string.hpp"
#include "my_thing.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_popup.hpp"
#include "my_wids.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <utility>
#include <vector>

static WidPopup *wid_dead_window;

void wid_dead_fini(Gamep g)
{
  TRACE();

  delete wid_dead_window;
  wid_dead_window = nullptr;
}

static void wid_dead_close(Gamep g)
{
  con("Dead menu: close");
  TRACE();

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    err("Dead menu: no levels");
    return;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    err("Dead menu: no level");
    return;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    err("Dead menu: no player");
    return;
  }

  con("Dead menu: show statistics");
  wid_statistics_show(g, v, l, player);

  if (g_opt_quick_start) {
    //    DIE_CLEAN("Quick quit");
  }

  wid_dead_fini(g);
  con("Dead menu: closed");
}

[[nodiscard]] static auto wid_dead_key_down(Gamep g, Widp w, const struct SDL_Keysym *key) -> bool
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
              case 'q' :
              case 'Q' :
                con("Dead menu: quit pressed");
                (void) sound_play(g, "keypress");
                if (g_opt_quick_start) {
                  DIE_CLEAN("Quick quit");
                }

                ((void) sound_play(g, "keypress"));
                wid_dead_close(g);
                return true;
#ifndef WEB_BUILD
              case SDLK_ESCAPE :
                {
                  con("Dead menu: escape pressed");
                  TRACE();

                  ((void) sound_play(g, "keypress"));
                  wid_dead_close(g);
                  return true;
                }
#endif
            }
          }
      }
  }

  //
  // Allow fallback to the player game input, so they player can do things like change the zoom
  //
  return false;
}

[[nodiscard]] static auto wid_dead_mouse_down(Gamep g, Widp w, int x, int y, uint32_t button) -> bool // NOLINT
{
  TRACE();
  wid_dead_close(g);

  return true;
}

void wid_dead_select(Gamep g, const std::string &reason)
{
  TRACE();

  con("Dead menu: select");
  sound_fade_out(g);

  if (game_request_to_end_game_reason_get(g) == "game over") {
    wid_game_over_select(g);
    return;
  }

  (void) music_play(g, "dead");

  log("Dead menu: reason: %s", reason.c_str());

  game_state_change(g, STATE_DEAD_MENU, "player is dead");

  spoint const tl(0, TERM_HEIGHT - 30);
  spoint const br(UI_LEFTBAR_WIDTH - 1, TERM_HEIGHT - 1);
  auto         width = br.x - tl.x - 1;

  wid_dead_window = new WidPopup(g, "game dead", tl, br, nullptr, "", false, false);

  wid_set_on_key_down(wid_dead_window->wid_popup_container, wid_dead_key_down);
  wid_raise(g, wid_dead_window->wid_popup_container);

  auto grave_text_width = 18;

  wid_set_do_not_lower(wid_dead_window->wid_popup_container);

  wid_dead_window->log_empty_line(g);
  wid_dead_window->log_empty_line(g);
  wid_dead_window->log_empty_line(g);
  wid_dead_window->log(g, " .------------.   ");
  wid_dead_window->log(g, "/     Rest     \\  ");
  wid_dead_window->log(g, " /       In       \\ ");
  wid_dead_window->log(g, "/      Pieces      \\");
  wid_dead_window->log(g, "|                  |");
  wid_dead_window->log(g, "|                  |");
  wid_dead_window->log(g, "|                  |");

  //
  // Center the player name
  //
  {
    std::string text = string_capitalize_all(game_player_name_get(g));
    if (std::cmp_greater(text.size(), grave_text_width)) {
      //
      // A name from a hand edited config can be longer than the grave. Do not let the padding go negative.
      //
      text.resize((size_t) (grave_text_width));
    }
    int const pad     = grave_text_width - (int) (text.size());
    int       lhs_pad = pad / 2;
    int       rhs_pad = pad - lhs_pad;

    std::string grave_name = "|";
    while ((lhs_pad--) > 0) {
      grave_name += " ";
    }
    grave_name += text;
    while ((rhs_pad--) > 0) {
      grave_name += " ";
    }
    grave_name += "|";

    wid_dead_window->log(g, grave_name);
  }

  wid_dead_window->log(g, "|                  |");

  const std::initializer_list< std::string > epitaphs = {
      "A brave end.",
      "A noble end.",
      "A pointless end.",
      "As lifeless as a Norwegian blue.",
      "At rest. Sort of.",
      "Bade farewell to life.",
      "Bit the dust.",
      "Bought the farm.",
      "Came to a sticky end.",
      "Came. Tried. Failed.",
      "Croaked it.",
      "Crossed the great divide.",
      "Dead, what? When?",
      "Died horribly.",
      "Fell off the perch.",
      "Fought bravely...",
      "Gave up the ghost.",
      "Gave up too soon",
      "Gone and dearly missed",
      "Goodbye cruel world.",
      "Had your final summons.",
      "Has gone to a better place.",
      "Had such high hopes",
      "Is a better place.",
      "Kicked the bucket.",
      "Left this mortal coil.",
      "Life was hard. Take it easy now.",
      "Me, dead? never",
      "Not sure how that happened.",
      "Off to the happy hunting ground.",
      "Paid the piper.",
      "Passed on.",
      "Profoundly dead.",
      "Pushing up the daisies now.",
      "Sadly departed.",
      "Six feet under.",
      "Snuffed it.",
      "Suddenly expired.",
      "Well, could have gone a lot worse...",
      "The Gods are disappointed in you...",
      "Their number was up.",
      "Try 3D Monster Maze instead.",
      "Was a noble pursuit.",
      "Was the G.O.A.T. Was.",
      "Welcomed to the afterlife!",
      "Well, that could have been worse.",
      "You tried.",
  };

  std::vector< std::string > epitaphs_arr(epitaphs);
  auto                       epitaph = rand_one_of(epitaphs_arr);

  //
  // Center the death mockery
  //
  {
    std::vector< std::string > const d = string_split(string_capitalize_all(epitaph), grave_text_width);

    for (const auto &text : d) {
      int const pad     = (grave_text_width - (int) (text.size()));
      int       lhs_pad = pad / 2;
      int       rhs_pad = pad - lhs_pad;

      std::string death_reason = " |";
      while ((lhs_pad--) > 0) {
        death_reason += " ";
      }
      death_reason += text;
      while ((rhs_pad--) > 0) {
        death_reason += " ";
      }
      death_reason += "|";

      wid_dead_window->log(g, death_reason);
    }
  }

  wid_dead_window->log(g, "|                  |");
  wid_dead_window->log(g, "|                  |");

  //
  // Center the death reason
  //
  {
    std::vector< std::string > const d = string_split(string_capitalize_all(reason), grave_text_width);

    for (const auto &text : d) {
      int const pad     = (grave_text_width - (int) (text.size()));
      int       lhs_pad = pad / 2;
      int       rhs_pad = pad - lhs_pad;

      std::string death_reason = " |";
      while ((lhs_pad--) > 0) {
        death_reason += " ";
      }
      death_reason += text;
      while ((rhs_pad--) > 0) {
        death_reason += " ";
      }
      death_reason += "|";

      wid_dead_window->log(g, death_reason);
    }
  }

  wid_dead_window->log(g, "|                  |");
  wid_dead_window->log(g, "|     " UI_YELLOW_FMT_STR "*" UI_RESET_FMT "            |");
  wid_dead_window->log(g, "|     " UI_GREEN_FMT_STR "|" UI_RESET_FMT "        " UI_YELLOW_FMT_STR "*" UI_RESET_FMT "   |");
  wid_dead_window->log(g, UI_GREEN_FMT_STR ".,." UI_RESET_FMT "|" UI_GREEN_FMT_STR "'" UI_RESET_FMT "__" UI_GREEN_FMT_STR "'\"|" UI_RESET_FMT
                                           "___" UI_GREEN_FMT_STR "'\"'" UI_RESET_FMT "_" UI_GREEN_FMT_STR "\"|'" UI_RESET_FMT
                                           "__|" UI_GREEN_FMT_STR ",,." UI_RESET_FMT);
  wid_dead_window->log_empty_line(g);

  auto *p = wid_dead_window->wid_text_area->wid_text_area;
  auto *w = wid_new_continue_button(g, p, "dead");

  {
    spoint const tl2(9, 24);
    spoint const br2(width - 11, 26);

    wid_set_pos(w, tl2, br2);
    wid_set_on_mouse_down(w, wid_dead_mouse_down);
  }

  wid_update(g, wid_dead_window->wid_text_area->wid_text_area);
}
