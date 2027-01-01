//
// Copyright goblinhack@gmail.com
//

#include "my_ascii.hpp"
#include "my_callstack.hpp"
#include "my_color_defs.hpp"
#include "my_game.hpp"
#include "my_game_inlines.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tile.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"
#include "my_wid.hpp"
#include "my_wid_popup.hpp"
#include "my_wids.hpp"

#include <format>
#include <utility>

static WidPopup *wid_rightbar;
static Widp      wid_minimap;
static auto      minimap_size = 14;

void wid_rightbar_create_minimap_level(Gamep g)
{
  TRACE();

  spoint const tl(TERM_WIDTH - minimap_size - 1, TERM_HEIGHT - minimap_size - 1);
  spoint const br(TERM_WIDTH - 1, TERM_HEIGHT - 1);

  wid_minimap = wid_new_window(g, "level map");
  if (wid_minimap == nullptr) {
    return;
  }

  wid_set_pos(wid_minimap, tl, br);
  wid_set_tilename(TILE_LAYER_BOX_FG, wid_minimap, "FBO_MINIMAP_LEVEL");
  wid_set_mode(wid_minimap, WID_MODE_OVER);
  wid_set_color(wid_minimap, WID_COLOR_BG, WHITE);
  wid_set_mode(wid_minimap, WID_MODE_NORMAL);
  wid_set_color(wid_minimap, WID_COLOR_BG, WHITE);

  //
  // Cannot have a border, as the map border pixels will overlap the window frame
  //
  wid_set_style(wid_minimap, UI_WID_STYLE_SPARSE_NONE);

  wid_update(g, wid_minimap);
}

[[nodiscard]] auto wid_rightbar_thing_info_count(Gamep g, Levelsp v) -> int
{
  int wid_thing_info_count {};

  //
  // Show alive things first
  //
  for (auto n = 0; std::cmp_less(n, v->describe_count); n++) {
    auto *t = thing_find_optional(g, v, v->describe[ n ]);
    if (t == nullptr) [[unlikely]] {
      continue;
    }

    if (thing_is_player(t)) {
      continue;
    }

    if (thing_is_dead(t)) {
      continue;
    }

    if (compiler_unused) {
      thing_con(g, v, thing_level(g, v, t), t, "rightbar");
    }

    wid_thing_info_count++;
  }

  //
  // Show dead things last
  //
  for (auto n = 0; std::cmp_less(n, v->describe_count); n++) {
    auto *t = thing_find_optional(g, v, v->describe[ n ]);
    if (t == nullptr) [[unlikely]] {
      continue;
    }

    if (thing_is_player(t)) {
      continue;
    }

    if (! thing_is_dead(t)) {
      continue;
    }

    if (compiler_unused) {
      thing_con(g, v, thing_level(g, v, t), t, "rightbar");
    }

    wid_thing_info_count++;
  }

  return wid_thing_info_count;
}

static auto wid_rightbar_thing_info_add(Gamep g, Levelsp v, Levelp l) -> bool
{
  bool got_one = {};

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case STATE_ITEM_MENU :           [[fallthrough]];
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_INVENTORY_MENU :      [[fallthrough]];
    case STATE_PLAYING :
      for (auto n = 0; std::cmp_less(n, v->describe_count); n++) {
        auto *t = thing_find_optional(g, v, v->describe[ n ]);
        if (t == nullptr) [[unlikely]] {
          continue;
        }

        if (thing_is_player(t)) {
          continue;
        }

        //
        // Show alive things first
        //
        if (thing_is_dead(t)) {
          continue;
        }

        wid_thing_info(g, v, l, t, wid_rightbar, UI_RIGHTBAR_WIDTH, true /* detail */);
        got_one = true;
      }

      for (auto n = 0; std::cmp_less(n, v->describe_count); n++) {
        auto *t = thing_find_optional(g, v, v->describe[ n ]);
        if (t == nullptr) [[unlikely]] {
          continue;
        }

        if (thing_is_player(t)) {
          continue;
        }

        //
        // Show dead things last
        //
        if (! thing_is_dead(t)) {
          continue;
        }

        wid_thing_info(g, v, l, t, wid_rightbar, UI_RIGHTBAR_WIDTH, true /* detail */);
        got_one = true;
      }
      break;
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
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
    case GAME_STATE_ENUM_MAX :       break;
  }

  if (! got_one) {
    auto *sac = game_sacrifice_mouse_over_currently_get(g);
    if (sac != nullptr) {
      wid_thing_info(g, v, l, sac, wid_rightbar, UI_RIGHTBAR_WIDTH, true /* detail */);
      got_one = true;
    }
  }

  if (! got_one) {
    auto *sac = game_cand_sacrifice_get_prev(g);
    if (sac != nullptr) {
      wid_thing_info(g, v, l, sac, wid_rightbar, UI_RIGHTBAR_WIDTH, true /* detail */);
      got_one = true;
    }
  }

  if (! got_one) {
    auto *spell = game_spell_mouse_over_currently_get(g);
    if (spell != nullptr) {
      wid_thing_info(g, v, l, spell, wid_rightbar, UI_RIGHTBAR_WIDTH, true /* detail */);
      got_one = true;
    }
  }

  if (! got_one) {
    auto *spell = game_cand_spell_get_prev(g);
    if (spell != nullptr) {
      wid_thing_info(g, v, l, spell, wid_rightbar, UI_RIGHTBAR_WIDTH, true /* detail */);
      got_one = true;
    }
  }

  return got_one;
}

[[nodiscard]] static auto wid_rightbar_create_window(Gamep g) -> bool
{
  TRACE();
  DBG2("remake rightbar");

  wid_rightbar_fini(g);

  auto *v = game_levels_get(g);
  if (v == nullptr) [[unlikely]] {
    return false;
  }

  auto *l = game_level_get(g, v);
  if (l == nullptr) [[unlikely]] {
    return false;
  }

  auto         width = UI_RIGHTBAR_WIDTH;
  spoint const tl(TERM_WIDTH - width, 0);
  spoint const br(TERM_WIDTH - 1, TERM_HEIGHT - 1);
  wid_rightbar = new WidPopup(g, "right bar", tl, br, nullptr, "", false, false);

  switch (game_state(g)) {
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_DEAD_MENU :           [[fallthrough]];
    case STATE_STATISTICS_MENU :     [[fallthrough]];
    case STATE_PLAYING :             break;
    case STATE_COLLECT_MENU :        [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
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
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case STATE_CHOOSE_SPELL_TARGET :
      if (! wid_rightbar_thing_info_add(g, v, l)) {
        wid_rightbar_fini(g);
        return true;
      }
      wid_update(g, wid_rightbar->wid_popup_container);
      wid_rightbar->compress(g);
      return true;
    case GAME_STATE_ENUM_MAX : break;
  }

  if (wid_rightbar_thing_info_count(g, v) != 0) {
    //
    // Thing infos
    //
    wid_rightbar_thing_info_add(g, v, l);
  } else {
    //
    // Show level number etc...
    //
    wid_rightbar->log_empty_line(g);
    auto        bs = BiomeType_to_string(l->biome);
    std::string s;
    auto        num = l->level_arr_idx + 1;

    //
    // Boss level?
    //
    if (level_type_is_boss_level((LevelArrIdx) (num))) {
      s = std::format("{}:{} Seed:{}", bs, "boss", game_seed_name_get(g));
    } else {
      s = std::format("{}:L{} Seed:{}", bs, num, game_seed_name_get(g));
    }

    wid_rightbar->log(g, s);

    //
    // Add move count
    //
    auto mv = std::format("Move:{}", v->tick_move);
    wid_rightbar->log(g, mv);

    wid_rightbar->log_empty_line(g);
  }

  wid_rightbar_create_minimap_level(g);

  wid_update(g, wid_rightbar->wid_popup_container);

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
    case STATE_DEAD_MENU :           [[fallthrough]];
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
    case STATE_PLAYING :             wid_rightbar->compress(g); break;
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   break;
    case GAME_STATE_ENUM_MAX :       break;
  }

  return true;
}

void wid_rightbar_fini(Gamep g)
{
  TRACE();

  delete wid_rightbar;
  wid_rightbar = nullptr;

  wid_destroy_nodelay(g, &wid_minimap);
}

[[nodiscard]] auto wid_rightbar_init(Gamep g) -> bool
{
  TRACE();
  return wid_rightbar_create_window(g);
}
