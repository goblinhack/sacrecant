//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_color.hpp"
#include "my_color_defs.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_game_popups.hpp"
#include "my_gl.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <algorithm>
#include <list>
#include <string>

void game_popup_text_add(Gamep g, int x, int y, const std::string &text, color c)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  if (is_oob(x, y)) [[unlikely]] {
    ERR("popup text is oob");
    return;
  }

  //
  // Merge numeric values if we can
  //
  try {
    auto value1 = std::stoi(text);
    for (auto *i : *game_popups_get(g, x, y)) {
      try {
        //
        // Don't merge popups that are fading out
        //
        if (game_time_have_x_ms_passed_since(POPUP_DURATION_MS / 4, static_cast< ts_t >(i->created))) {
          continue;
        }

        auto value2 = std::stoi(i->text);
        i->text     = std::to_string(value1 + value2);
        i->created  = static_cast< uint32_t >(user_visible_time_ms_cached());
        i->fg       = c;
        i->y_offset = 0;
        return;
      } catch (...) {
        ;
      }
    }
  } catch (...) {
    ;
  }

  //
  // Merge identical values if we can
  //
  for (auto *i : *game_popups_get(g, x, y)) {
    if (i->text == text) {
      i->count++;
      i->y_offset = 0;
      return;
    }
  }

  auto *l        = game_popups_get(g, x, y);
  auto *popup    = new GamePopup;
  popup->text    = text;
  popup->created = static_cast< uint32_t >(user_visible_time_ms_cached());
  popup->fg      = c;
  l->push_front(popup);
}

void game_popups_age(Gamep g)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  auto *const present = game_popups_ptr_get(g);

  for (auto y = 0; y < MAP_HEIGHT; y++) {
    for (auto x = 0; x < MAP_WIDTH; x++) {

      if ((*present)[ static_cast< size_t >(x) ][ static_cast< size_t >(y) ].all.empty()) {
        continue;
      }

      //
      // Age out popups
      //
      std::list< GamePopup * > out;
      for (auto *i : *game_popups_get(g, x, y)) {
        if (! game_time_have_x_ms_passed_since(POPUP_DURATION_MS, static_cast< ts_t >(i->created))) {
          out.push_back(i);
        } else {
          delete i;
        }
      }

      game_popups_set(g, x, y, out);
    }
  }
}

void game_popups_display(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  auto *const present = game_popups_ptr_get(g);

  for (auto y = 0; y < MAP_HEIGHT; y++) {
    for (auto x = 0; x < MAP_WIDTH; x++) {

      if ((*present)[ static_cast< size_t >(x) ][ static_cast< size_t >(y) ].all.empty()) {
        continue;
      }

      spoint last_tl = {};
      spoint last_br = {};

      const auto debug = false;
      if (debug) {
        con("(%d,%d)", x, y);
      }

      for (auto *i : *game_popups_get(g, x, y)) {
        TileIndex    tile_index = 0;
        bpoint const p(x, y);
        spoint       tl = {};
        spoint       br = {};

        //
        // Get the coords of the tile on the map this text would be over
        //
        static Tpp tp_once;
        if (tp_once == nullptr) {
          tp_once = tp_find_mand("cursor_path");
        }
        thing_display_get_tile_info(g, v, l, p, tp_once, NULL_THING, tl, br, &tile_index);

        //
        // Make the text look a bit more squarish
        //
        auto dx = br.x - tl.x;
        br.x    = static_cast< short >(tl.x + static_cast< int >((static_cast< float >(dx) * 0.7)));

        //
        // Fade out and raise the text up with a percentage
        //
        //
        // Clamp, as the age check that removes popups uses a different clock. An age past 100% would make the alpha below go negative and wrap.
        //
        float const pct
            = std::min(1.0F, static_cast< float >(static_cast< uint32_t >(user_visible_time_ms_cached()) - i->created) / static_cast< float >(POPUP_DURATION_MS));

        //
        // Fade out
        //
        color fg = i->fg;
        color bg = BLACK;

        fg.a = static_cast< uint8_t >(255 - static_cast< int >(255.0 * pct / 2));
        bg.a = static_cast< uint8_t >(255 - static_cast< int >(255.0 * pct));

        //
        // Rise up
        //
        const auto tile_height = br.y - tl.y;
        auto ascend_height     = static_cast< int >(pct * static_cast< float >(tile_height) * static_cast< float >(POPUP_DURATION_TILE_HEIGHT));
        tl.y -= ascend_height;
        br.y -= ascend_height;

        //
        // Start the text above the player
        //
        tl.y -= tile_height / 2;
        br.y -= tile_height / 2;
        tl.y -= i->y_offset;
        br.y -= i->y_offset;

        br.y = static_cast< short >(tl.y + (tile_height / 2));

        if (debug) {
          con("popup: %s %u..%u last %u...%u", i->text.c_str(), tl.y, br.y, last_tl.y, last_br.y);
        }

        //
        // Avoid overlapping popups
        //
        while (((tl.y >= last_tl.y) && (tl.y <= last_br.y)) || ((br.y >= last_tl.y) && (br.y <= last_br.y))) {
          auto offset = 1;
          i->y_offset += static_cast< uint32_t >(offset);
          tl.y -= offset;
          br.y -= offset;

          if (debug) {
            con("popup: changed to '%s' %u..%u last %u...%u", i->text.c_str(), tl.y, br.y, last_tl.y, last_br.y);
          }
        }

        auto text = i->text;
        if (i->count != 0U) {
          text += "x";
          text += std::to_string(i->count + 1);
        }

        //
        // Disable outlines when zoomed out
        //
#ifndef WEB_BUILD
        //
        // Too slow and doesn't add a lot. It's especially slow in the web build.
        //
        if (compiler_unused) {
          if (! game_map_zoom_is_full_map_visible(g)) {
            blit_init();
            thing_blit_text(g, v, l, tl, br, text, bg, true /* outline */);
            blit_flush();
          }
        }
#endif

        blit_init();
        thing_blit_text(g, v, l, tl, br, text, fg, false /* outline */);
        blit_flush();

        last_tl = tl;
        last_br = br;
      }

      if (debug) {
        con("-");
      }
    }
  }
}

void game_popups_clear(Gamep g)
{
  TRACE();

  if (g == nullptr) [[unlikely]] {
    no_game_pointer();
    return;
  }

  auto *const present = game_popups_ptr_get(g);

  for (auto y = 0; y < MAP_HEIGHT; y++) {
    for (auto x = 0; x < MAP_WIDTH; x++) {

      if ((*present)[ static_cast< size_t >(x) ][ static_cast< size_t >(y) ].all.empty()) {
        continue;
      }

      auto *l = game_popups_get(g, x, y);
      for (auto *p : *l) {
        delete p;
      }
      l->clear();
    }
  }
}
