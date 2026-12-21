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
#include "my_gl.hpp" // NOLINT
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_sdl_proto.hpp" // NOLINT
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_tp_inlines.hpp"
#include "my_types.hpp"
#include "my_wid.hpp"

#include <algorithm>
#include <cstdint>
#include <vector>

static void level_blit_light(Gamep g, Levelsp v, Levelp l, color c)
{
  TRACE_DEBUG();

  //
  // Get the pixel extents of the map on screen
  //
  int visible_map_tl_x = 0;
  int visible_map_tl_y = 0;
  int visible_map_br_x = 0;
  int visible_map_br_y = 0;
  game_visible_map_pix_get(g, &visible_map_tl_x, &visible_map_tl_y, &visible_map_br_x, &visible_map_br_y);

  spoint tl1;
  spoint br1;
  spoint tl2;
  spoint br2;
  //
  // Get the on screen pixel coordinates of the top left and bottom right tiles
  //
  //    auto single_pix_size = game_map_single_pix_size_get(g);
  thing_display_get_tile_info(g, v, l, bpoint(0, 0), NULL_TP, NULL_THING, tl1, br1, nullptr);
  thing_display_get_tile_info(g, v, l, bpoint(MAP_WIDTH - 1, MAP_HEIGHT - 1), NULL_TP, NULL_THING, tl2, br2, nullptr);

  tl1.x = static_cast< short >(tl1.x + visible_map_tl_x);
  tl1.y = static_cast< short >(tl1.y + visible_map_tl_y);
  br2.x = static_cast< short >(br2.x + visible_map_tl_x);
  br2.y = static_cast< short >(br2.y + visible_map_tl_y);

  //
  // glScissor coordinates are inverted
  //
  auto y = game_window_pix_height_get(g) - visible_map_br_y;
  auto w = visible_map_br_x - visible_map_tl_x;
  auto h = visible_map_br_y - visible_map_tl_y;

  //
  // As we display the light map zoomed in, we need to clip it
  //
  glEnable(GL_SCISSOR_TEST);
  glScissor(visible_map_tl_x, y, w, h);

  //
  // Blit the entire light map, scaled to the pixel size of the zoomed in mode
  //
  blit_init();
  blit((int) (g_fbo_tex_id[ FBO_MAP_LIGHT ]), 0, 1, 1, 0, tl1.x, tl1.y, br2.x, br2.y, c);
  blit_flush();

  // sdl_fbo_dump(g, FBO_MAP_LIGHT_MASK, "FBO_MAP_LIGHT_MASK");
  // sdl_fbo_dump(g, FBO_MAP_LIGHT, "FBO_MAP_LIGHT");

  glDisable(GL_SCISSOR_TEST);
}

static void level_blit_light_mask(Gamep g, Levelsp v, Levelp l, color c)
{
  TRACE_DEBUG();

  //
  // Get the pixel extents of the map on screen
  //
  int visible_map_tl_x = 0;
  int visible_map_tl_y = 0;
  int visible_map_br_x = 0;
  int visible_map_br_y = 0;
  game_visible_map_pix_get(g, &visible_map_tl_x, &visible_map_tl_y, &visible_map_br_x, &visible_map_br_y);

  //
  // Zoomed in. Partial map visible.
  //
  spoint tl1;
  spoint br1;
  spoint tl2;
  spoint br2;
  //
  // Get the on screen pixel coordinates of the top left and bottom right tiles
  //
  //    auto single_pix_size = game_map_single_pix_size_get(g);
  thing_display_get_tile_info(g, v, l, bpoint(0, 0), NULL_TP, NULL_THING, tl1, br1, nullptr);
  thing_display_get_tile_info(g, v, l, bpoint(MAP_WIDTH - 1, MAP_HEIGHT - 1), NULL_TP, NULL_THING, tl2, br2, nullptr);

  tl1.x = static_cast< short >(tl1.x + visible_map_tl_x);
  tl1.y = static_cast< short >(tl1.y + visible_map_tl_y);
  br2.x = static_cast< short >(br2.x + visible_map_tl_x);
  br2.y = static_cast< short >(br2.y + visible_map_tl_y);

  //
  // glScissor coordinates are inverted
  //
  auto y = game_window_pix_height_get(g) - visible_map_br_y;
  auto w = visible_map_br_x - visible_map_tl_x;
  auto h = visible_map_br_y - visible_map_tl_y;

  //
  // As we display the light map zoomed in, we need to clip it
  //
  glEnable(GL_SCISSOR_TEST);
  glScissor(visible_map_tl_x, y, w, h);

  //
  // Blit the entire light map, scaled to the pixel size of the zoomed in mode
  //
  blit_init();
  blit((int) (g_fbo_tex_id[ FBO_MAP_LIGHT_MASK ]), 0, 1, 1, 0, tl1.x, tl1.y, br2.x, br2.y, c);
  blit_flush();

  // sdl_fbo_dump(g, FBO_MAP_LIGHT_MASK, "FBO_MAP_LIGHT_MASK");
  // sdl_fbo_dump(g, FBO_MAP_LIGHT, "FBO_MAP_LIGHT");

  glDisable(GL_SCISSOR_TEST);
}

static void level_display_effect_spell_target(Gamep g, Levelsp v, Levelp l, FboEnum fbo)
{
  TRACE_DEBUG();

  auto *player = thing_player(g);
  if (player == nullptr) {
    return;
  }

  //
  // Cursors do not use up slots on the map, to avoid them interacting with anything
  //
  static Tpp tp_once;
  if (tp_once == nullptr) {
    tp_once = tp_find_mand("effect_spell_target");
  }

  switch (game_state(g)) {
    case STATE_CHOOSE_SPELL_TARGET :
      {
        auto *e = game_spell_tmp_while_targeting_get(g);
        if (e != nullptr) {
          auto *spell = e->spell_info.spell;
          if (spell != nullptr) {
            auto radius      = thing_spell_radius(g, v, l, spell);
            auto spell_range = thing_spell_range(g, v, l, spell);

            if (distance(v->cursor_at, thing_at(g, v, l, player)) > (float) (spell_range)) {
              return;
            }

            for (auto dx = -radius; dx <= radius; dx++) {
              for (auto dy = -radius; dy <= radius; dy++) {
                bpoint const effect(v->cursor_at.x + dx, v->cursor_at.y + dy);

                if (is_oob(effect)) {
                  continue;
                }

                if (distance(effect, v->cursor_at) > (float) (radius)) {
                  continue;
                }

                spoint    tl;
                spoint    br;
                TileIndex tile_index = 0;
                thing_display_get_tile_info(g, v, l, effect, tp_once, NULL_THING, tl, br, &tile_index);
                thing_display(g, v, l, effect, tp_once, NULL_THING, tl, br, tile_index, fbo);
              }
            }
          }
        }
      }
      break;
    case STATE_PLAYING :             [[fallthrough]];
    case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
    case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
    case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
    case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
    case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
    case STATE_SPELLBOOK_MENU :      [[fallthrough]];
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
    case STATE_MAIN_MENU :           [[fallthrough]];
    case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
    case STATE_QUIT_MENU :           [[fallthrough]];
    case STATE_QUITTING :            [[fallthrough]];
    case STATE_SAVE_MENU :           [[fallthrough]];
    case STATE_GAME_OVER_MENU :      [[fallthrough]];
    case STATE_THROW_MENU :          [[fallthrough]];
    case GAME_STATE_ENUM_MAX :       return;
  }
}

static void level_display_cursor(Gamep g, Levelsp v, Levelp l, const bpoint &p, FboEnum fbo)
{
  TRACE_DEBUG();

  Tpp tp = nullptr;

  if (compiler_unused) {
    auto *player = thing_player(g);
    if (player != nullptr) {
      spoint const a = tile_location_to_pixel(g, v, l, thing_at(g, v, l, player));
      topcon("(a) %d,%d", a.x, a.y);
      spoint const b = thing_to_pixel(g, v, l, player);
      topcon("(b) %d,%d", b.x, b.y);
    }
  }

  switch (v->cursor[ p.x ][ p.y ]) {
    case CURSOR_NONE :
      //
      // Normal case. No cursor or anything else here.
      //
      return;
    case CURSOR_PATH :
      {
        //
        // No cursor path during level selection
        //
        if (level_is_level_select(g, v, l)) {
          return;
        }

        //
        // If the player is dead, then don't show the move path, but do allow them to move
        // the cursor around so they can still look at the level/cause of death.
        //
        auto *player = thing_player(g);
        if ((player != nullptr) && thing_is_dead(player)) {
          break;
        }

        switch (game_state(g)) {
          case STATE_PLAYING :             break;
          case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
          case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
          case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
          case STATE_PLAYER_SELECT_MENU :  [[fallthrough]];
          case STATE_TEMPLE_SELECT_MENU :  [[fallthrough]];
          case STATE_SPELL_LEARN_MENU :    [[fallthrough]];
          case STATE_SPELLBOOK_MENU :      [[fallthrough]];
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
          case STATE_MAIN_MENU :           [[fallthrough]];
          case STATE_MOVE_WARNING_MENU :   [[fallthrough]];
          case STATE_QUIT_MENU :           [[fallthrough]];
          case STATE_QUITTING :            [[fallthrough]];
          case STATE_SAVE_MENU :           [[fallthrough]];
          case STATE_GAME_OVER_MENU :      [[fallthrough]];
          case STATE_THROW_MENU :          [[fallthrough]];
          case GAME_STATE_ENUM_MAX :       return;
        }

        //
        // Cursors do not use up slots on the map, to avoid them interacting with anything
        //
        static Tpp tp_once;
        if (tp_once == nullptr) {
          tp_once = tp_find_mand("cursor_path");
        }
        tp = tp_once;
        break;
      }
    case CURSOR_AT :
      {
        //
        // Cursors do not use up slots on the map, to avoid them interacting with anything
        //
        static Tpp tp_once;
        if (tp_once == nullptr) {
          tp_once = tp_find_mand("cursor_at");
        }
        tp                = tp_once;
        v->cursor_visible = true;
        break;
      }
  }

  if (tp != nullptr) {
    spoint    tl;
    spoint    br;
    TileIndex tile_index = 0;
    thing_display_get_tile_info(g, v, l, p, tp, NULL_THING, tl, br, &tile_index);
    thing_display(g, v, l, p, tp, NULL_THING, tl, br, tile_index, fbo);
  }
}

//
// Top level cursor
//
static void level_display_cursor(Gamep g, Levelsp v, Levelp l, FboEnum fbo)
{
  TRACE_DEBUG();

  if (level_is_level_select(g, v, l)) {
    //
    // ok
    //
  } else if (! level_is_player_level(g, v, l)) {
    //
    // Don't show the cursor on the lower level
    //
    return;
  }

  //
  // Show the spell target area
  //
  level_display_effect_spell_target(g, v, l, fbo);

  //
  // Show the cursor and path
  //
  for (auto y = v->miny; y < v->maxy; y++) {
    for (auto x = v->minx; x < v->maxx; x++) {
      bpoint const p(x, y);
      level_display_cursor(g, v, l, p, fbo);
    }
  }
}

//
// Display a single thing that is already known to be at the given z depth
//
static void level_display_thing(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t, MapZDepthType depth, FboEnum fbo)
{
  TRACE_DEBUG();

  //
  // Do not show the special overlay tile unless showing the overlay it belongs in
  //
  if (fbo != FBO_MAP_PIXELART_LAVA_OVERLAY) {
    if ((tp != nullptr) && tp_is_lava_bg(tp)) {
      return;
    }
  }

  switch (fbo) {
    case FBO_MAP_PIXELART_FLOOR_WATER_LAVA :
      if (depth > MAP_Z_DEPTH_LAVA) {
        return;
      }
      break;

    case FBO_MAP_PIXELART_LAVA_OVERLAY :
      if (depth != MAP_Z_DEPTH_LAVA) {
        return;
      }
      break;

    case FBO_MAP_PIXELART_FG :
      if (depth <= MAP_Z_DEPTH_LAVA) {
        return;
      }
      break;

    case FBO_MAP_PIXELART_OVERLAY :               [[fallthrough]];
    case FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES : [[fallthrough]];
    case FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG :       [[fallthrough]];
    case FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG :       [[fallthrough]];
    case FBO_MAP_ASCII_BG :                       [[fallthrough]];
    case FBO_MAP_ASCII_FG :
      //
      // All tiles are shown
      //
      break;
    default : break;
  }

  spoint    tl;
  spoint    br;
  TileIndex tile_index = 0;
  thing_display_get_tile_info(g, v, l, p, tp, t, tl, br, &tile_index);
  thing_display(g, v, l, p, tp, t, tl, br, tile_index, fbo);
}

//
// Should the tile at p be displayed in this FBO? This does not depend on the z depth so it only
// needs to be evaluated once per tile.
//
static auto level_display_tile_wanted(Gamep g, Levelsp v, Levelp level_above, Levelp l, const bpoint &p, FboEnum fbo, Thingp player,
                                      Levelp player_level, bool is_level_select) -> bool
{
  auto display_tile = false;

  switch (fbo) {
    case FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG :
    case FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG :
      if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
        break;
      }

      [[fallthrough]];

    case FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES :
      if (level_has_seen_cached(g, v, l, p)) {
        //
        // Has seen previously
        //
        display_tile = true;
      }
      break;

    case FBO_MAP_PIXELART_FLOOR_WATER_LAVA :
      if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
        //
        // Can see currently
        //
        display_tile = true;
      }
      break;

    case FBO_MAP_PIXELART_LAVA_OVERLAY :
      if (level_above != nullptr) {
        display_tile = level_is_lava_cached(g, v, l, p);
      } else if (level_has_seen_cached(g, v, l, p)) {
        display_tile = level_is_lava_cached(g, v, l, p);
      }
      break;

    case FBO_MAP_ASCII_BG :
      if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
        //
        // Can see currently
        //
        display_tile = true;
      }

      //
      // Only show things we have seen previously
      //
      if (level_has_seen_cached(g, v, l, p)) {
        //
        // Certain things, like exits, once seen, are always lit above the light
        //
        if (level_is_blit_shown_in_overlay_bool(g, v, l, p)) {
          //
          // Always show
          //
          display_tile = true;
        }
      }
      break;

    case FBO_MAP_ASCII_FG :
      if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
        //
        // Can see currently
        //
        display_tile = true;
      }

      //
      // Only show things we have seen previously
      //
      if (level_has_seen_cached(g, v, l, p)) {
        //
        // Certain things, like exits, once seen, are always lit above the light
        //
        if (level_is_blit_shown_in_overlay_bool(g, v, l, p)) {
          //
          // Always show
          //
          display_tile = true;
        }
      }

      //
      // Need to show hidden things in the overlay e.g. a ghost inside a wall
      //
      if (! display_tile) {
        //
        // But only for base tiles that we have seen already. Else a hidden ghost
        // might briefly appear off screen
        //
        if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
          FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
          {
            if (thing_is_player(it) && thing_is_invisible(g, v, l, it)) {
              display_tile = true;
              break;
            }

            if (thing_is_hidden(it) != 0) {
              display_tile = true;
              break;
            }

            if (thing_is_flying(g, v, l, it) || thing_is_levitating(g, v, l, it) || thing_is_jumping(it) || thing_is_thrown(it)) {
              display_tile = true;
              break;
            }
          }
        }
      }
      break;

    case FBO_MAP_PIXELART_FG :
      if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
        //
        // Can see currently
        //
        display_tile = true;
      }
      break;

    case FBO_MAP_PIXELART_OVERLAY :
      //
      // Only show things we have seen previously
      //
      if (level_has_seen_cached(g, v, l, p)) {
        //
        // Certain things, like exits, once seen, are always lit above the light
        //
        if (level_is_blit_shown_in_overlay_bool(g, v, l, p)) {
          //
          // Always show
          //
          display_tile = true;
        }
      }

      //
      // Need to show hidden things in the overlay e.g. a ghost inside a wall
      //
      if (! display_tile) {
        //
        // But only for base tiles that we have seen already. Else a hidden ghost
        // might briefly appear off screen
        //
        if (thing_vision_can_see_tile(g, v, player_level, player, p)) {
          FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
          {
            if (thing_is_player(it) && thing_is_invisible(g, v, l, it)) {
              display_tile = true;
              break;
            }

            if (thing_is_hidden(it) != 0) {
              display_tile = true;
              break;
            }

            if (thing_is_flying(g, v, l, it) || thing_is_levitating(g, v, l, it) || thing_is_jumping(it) || thing_is_thrown(it)) {
              display_tile = true;
              break;
            }
          }
        }
      }
      break;

    default : break;
  }

  IF_DEBUG { display_tile = true; }
  else if (is_level_select)
  {
    //
    // No lighting in level selection
    //
    display_tile = true;
  }

  if (display_tile) {
    if (level_above != nullptr) {
      if (! level_is_chasm_cached(g, v, level_above, p)) {
        //
        // Viewing through a chasm: only show this tile if the level above is a chasm
        //
        display_tile = false;
      }
    }
  }

  return display_tile;
}

//
// Render the level to an FBO
//
static void level_display_fbo_do(Gamep g, Levelsp v, Levelp level_above, Levelp l, FboEnum fbo)
{
  TRACE_DEBUG();

  const bool is_level_select = level_is_level_select(g, v, l);

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  auto *player_level = thing_player_level(g);
  if (player_level == nullptr) {
    return;
  }

  //
  // Display tiles in z prio order.
  //
  // Per row, gather the things on every tile we want to show once, and then draw them in z depth
  // order. A stable counting sort by depth keeps the x then slot order within a depth, so the draw
  // order is unchanged, but we no longer walk every slot of every tile once per z depth.
  //
  struct RowEntry {
    Thingp        t;
    Tpp           tp;
    int           x;
    MapZDepthType depth;
  };

  constexpr int row_max    = (int) (MAP_WIDTH) * (int) (MAP_THING_SLOTS);
  const bool    monochrome =                       //
      (fbo == FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG) || //
      (fbo == FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG) || //
      (fbo == FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES);

  std::vector< RowEntry > row_data;
  row_data.reserve(row_max);

  for (auto y = v->miny; y < v->maxy; y++) {
    row_data.clear();

    for (auto x = v->minx; x < v->maxx; x++) {
      bpoint const p(x, y);

      if (! level_display_tile_wanted(g, v, level_above, l, p, fbo, player, player_level, is_level_select)) {
        continue;
      }

      FOR_ALL_TP_SLOTS_AT_NO_BREAK(g, v, l, p, slot, tp)
      {
        if (tp != nullptr) {
          auto depth = tp_z_depth_get(tp);
          row_data.push_back({nullptr, tp, x, depth});
        }
      }

      FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, p)
      {
        auto *tp    = tp_find(it->tp_id);
        auto  depth = thing_z_depth_get(g, v, l, it);
        row_data.push_back({it, tp, x, depth});
      }
    }

    if (row_data.empty()) [[unlikely]] {
      continue;
    }

    //
    // Stable counting sort by depth.
    //
    std::ranges::sort(row_data, [](const RowEntry &a, const RowEntry &b) -> bool { return a.depth < b.depth; });

    g_monochrome = monochrome;
    for (const auto &r : row_data) {
      level_display_thing(g, v, l, bpoint(r.x, y), r.tp, r.t, r.depth, fbo);
    }
    g_monochrome = false;
  }

  if (fbo == FBO_MAP_PIXELART_LAVA_OVERLAY) {
    bpoint const p(0, 0);

    FOR_ALL_TPS_AT(g, v, l, tp, p)
    {
      if (tp_is_lava_bg(tp)) {
        level_display_thing(g, v, l, p, tp, nullptr, MAP_Z_DEPTH_LAVA, fbo);
      }
    }
  }
}

//
// Render the level to a specific FBO. This will involve filtering based on the FBO.
//
static void level_display_fbo(Gamep g, Levelsp v, Levelp level_above, Levelp l, FboEnum fbo)
{
  TRACE_DEBUG();

  //
  // What level is the player on?
  //
  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  blit_fbo_bind(fbo);
  {
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    gl_clear();

    blit_init();
    level_display_fbo_do(g, v, level_above, l, fbo);
    blit_flush();

    //
    // Blit the cursor if needed
    //
    switch (fbo) {
      case FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG :
      case FBO_MAP_ASCII_BG :
      case FBO_MAP_PIXELART_OVERLAY :
        if (wid_over == nullptr) {
          switch (game_state(g)) {
            case STATE_CHOOSE_THROW_TARGET : [[fallthrough]];
            case STATE_CHOOSE_SPELL_TARGET : [[fallthrough]];
            case STATE_LEVEL_SELECT_MENU :   [[fallthrough]];
            case STATE_PLAYING :
              blit_init();
              level_display_cursor(g, v, l, fbo);
              blit_flush();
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
            case GAME_STATE_ENUM_MAX :      break;
          }
        }
      default : break;
    }

    //
    // Popups (like damage to the player)
    //
    game_popups_display(g, v, l);
  }
  blit_fbo_unbind();
}

//
// Display the entire level into either
//
// FBO_FULL_SCREEN_LEVEL_CURR - the current player level
// FBO_FULL_SCREEN_LEVEL_BELOW - the level below
//
static void level_display_fbos(Gamep g, Levelsp v, Levelp level_above, Levelp l)
{
  TRACE_DEBUG();

  gl_enter_2d_mode(g, game_map_fbo_width_get(g), game_map_fbo_height_get(g));

  const bool is_level_select = level_is_level_select(g, v, l);

  if (level_above == nullptr) {
    if (g_opt_ascii) {
      level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG);
      // sdl_fbo_dump(g, FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG, "FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG");

      // Draw twice for ascii mode. Once to see which fg tile is top and then again for the top fg tile
      thing_display_reset(g, v, l); // Prepare for drawing all things into the fbo
      game_request_to_display_dry_run_set(g);
      level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG);
      level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_FG);
      game_request_to_display_dry_run_unset(g);
      level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG);
      // sdl_fbo_dump(g, FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG, "FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG");
    } else {
      level_display_fbo(g, v, level_above, l, FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES);
      // sdl_fbo_dump(g, FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES, "FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES");
    }
  }

  if (g_opt_ascii) {
    level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_BG);
    // sdl_fbo_dump(g, FBO_MAP_ASCII_BG, "FBO_MAP_ASCII_BG");

    // Draw twice for ascii mode. Once to see which fg tile is top and then again for the top fg tile
    thing_display_reset(g, v, l); // Prepare for drawing all things into the fbo
    game_request_to_display_dry_run_set(g);
    level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_FG);
    game_request_to_display_dry_run_unset(g);
    level_display_fbo(g, v, level_above, l, FBO_MAP_ASCII_FG);
    // sdl_fbo_dump(g, FBO_MAP_ASCII_FG, "FBO_MAP_ASCII_FG");
  } else {
    level_display_fbo(g, v, level_above, l, FBO_MAP_PIXELART_FLOOR_WATER_LAVA);
    // sdl_fbo_dump(g, FBO_MAP_PIXELART_FLOOR_WATER_LAVA, "FBO_MAP_PIXELART_FLOOR_WATER_LAVA");

    level_display_fbo(g, v, level_above, l, FBO_MAP_PIXELART_LAVA_OVERLAY);
    // sdl_fbo_dump(g, FBO_MAP_PIXELART_LAVA_OVERLAY, "FBO_MAP_PIXELART_LAVA_OVERLAY");

    level_display_fbo(g, v, level_above, l, FBO_MAP_PIXELART_FG);
    // sdl_fbo_dump(g, FBO_MAP_PIXELART_FG, "FBO_MAP_PIXELART_FG");
  }

  if (level_above == nullptr) {
    level_display_fbo(g, v, level_above, l, FBO_MAP_PIXELART_OVERLAY);
    // sdl_fbo_dump(g, FBO_MAP_PIXELART_OVERLAY, "FBO_MAP_PIXELART_OVERLAY");
  }

  //
  // Get the pixel extents of the map on screen
  //
  int visible_map_tl_x = 0;
  int visible_map_tl_y = 0;
  int visible_map_br_x = 0;
  int visible_map_br_y = 0;
  game_visible_map_pix_get(g, &visible_map_tl_x, &visible_map_tl_y, &visible_map_br_x, &visible_map_br_y);

  gl_enter_2d_mode(g, game_window_pix_width_get(g), game_window_pix_height_get(g));

  if (DEBUG2 || is_level_select) {
    //
    // No lighting for level selection
    //
    blit_fbo_bind(FBO_FULL_SCREEN_VISIBLE_TILES);
    {
      if (g_opt_ascii) {
        glBlendFunc(GL_ONE, GL_ZERO);
        blit_fbo(g, FBO_MAP_ASCII_BG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        blit_fbo(g, FBO_MAP_ASCII_FG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
      } else {
        //
        // Blit the floor tiles, water, lava, ripples
        //
        glBlendFunc(GL_ONE, GL_ZERO);
        blit_fbo(g, FBO_MAP_PIXELART_FLOOR_WATER_LAVA, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);

        //
        // Blit the lava scrolling pattern
        //
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        blit_fbo(g, FBO_MAP_PIXELART_LAVA_OVERLAY, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);

        //
        // Blit all other tiles, walls, objects
        //
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        blit_fbo(g, FBO_MAP_PIXELART_FG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
      }

      //
      // Note, no light masking
      //
    }
    blit_fbo_unbind();
  } else {
    //
    // Blit the dark background tiles that have been seen previously and mask out the light so
    // we see only the background tiles not lit.
    //
    {
      blit_fbo_bind(FBO_FULL_SCREEN_PREVIOUSLY_SEEN_TILES);
      {
        if (g_opt_ascii) {
          glBlendFunc(GL_ONE, GL_ZERO);
          blit_fbo(g, FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
          glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
          blit_fbo(g, FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
        } else {
          glBlendFunc(GL_ONE, GL_ZERO);
          level_blit_light_mask(g, v, l, WHITE);
          glBlendFunc(GL_ONE_MINUS_DST_ALPHA, GL_ZERO);
          blit_fbo(g, FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
        }
      }
      blit_fbo_unbind();
    }

    //
    // Blit the fuzzy light
    //
    {
      blit_fbo_bind(FBO_FULL_SCREEN_VISIBLE_TILES);
      {
        if (g_opt_ascii) {
          glBlendFunc(GL_ONE, GL_ZERO); // no need to gl_clear
          blit_fbo(g, FBO_MAP_ASCII_BG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
          glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
          blit_fbo(g, FBO_MAP_ASCII_FG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
        } else {
          //
          // Blit the floor tiles, water, lava, ripples
          //
          glBlendFunc(GL_ONE, GL_ZERO); // no need to gl_clear
          blit_fbo(g, FBO_MAP_PIXELART_FLOOR_WATER_LAVA, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);

          //
          // Blit the lava scrolling pattern
          //
          glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
          blit_fbo(g, FBO_MAP_PIXELART_LAVA_OVERLAY, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);

          //
          // Blit all other tiles, walls, objects
          //
          glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
          blit_fbo(g, FBO_MAP_PIXELART_FG, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);

          //
          // Blit the fuzzy white light
          //
          glBlendFunc(GL_ZERO, GL_SRC_ALPHA);
          level_blit_light(g, v, l, WHITE);
        }
      }
      blit_fbo_unbind();
    }
  }

  //
  // Blit to the level below and then next time we enter here, the level above on top of that.
  // There are holes in the level above (chasms) that allow you to see the level below through them.
  //
  if (level_above != nullptr) {
    //
    // This is the level below. We only need to show visible tiles.
    //
    blit_fbo_bind(FBO_FULL_SCREEN_LEVEL_BELOW);
    {
      glBlendFunc(GL_ONE, GL_ZERO); // no need to gl_clear
      blit_fbo(g, FBO_FULL_SCREEN_VISIBLE_TILES, WHITE);
    }
    blit_fbo_unbind();
  } else {
    //
    // This is the level above.
    //
    blit_fbo_bind(FBO_FULL_SCREEN_LEVEL_CURR);
    {
      glBlendFunc(GL_ONE, GL_ZERO); // no need to gl_clear

      if (is_level_select) {
        //
        // Level selection has no hidden tiles
        //
        blit_fbo(g, FBO_FULL_SCREEN_VISIBLE_TILES, WHITE);
      } else {
        //
        // Show the previously seen tiles and then the current visible ones
        //
        blit_fbo(g, FBO_FULL_SCREEN_PREVIOUSLY_SEEN_TILES, WHITE);

        //
        // Overlay the visible tiles
        //
        if (g_opt_ascii) {
          glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        } else {
          glBlendFunc(GL_ONE_MINUS_DST_ALPHA, GL_ONE);
        }

        blit_fbo(g, FBO_FULL_SCREEN_VISIBLE_TILES, WHITE);
      }

      //
      // Blit things that are always shown (regardless of debug mode) once seen (and popups)
      //
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
      blit_fbo(g, FBO_MAP_PIXELART_OVERLAY, visible_map_tl_x, visible_map_tl_y, visible_map_br_x, visible_map_br_y, WHITE);
    }
    blit_fbo_unbind();
  }

  // sdl_fbo_dump(g, FBO_FULL_SCREEN_LEVEL_CURR, "FBO_FULL_SCREEN_LEVEL_CURR");
  // sdl_fbo_dump(g, FBO_FULL_SCREEN_LEVEL_BELOW, "FBO_FULL_SCREEN_LEVEL_BELOW");
  // sdl_fbo_dump(g, FBO_FULL_SCREEN_PREVIOUSLY_SEEN_TILES, "FBO_FULL_SCREEN_PREVIOUSLY_SEEN_TILES");
  // sdl_fbo_dump(g, FBO_FULL_SCREEN_VISIBLE_TILES, "FBO_FULL_SCREEN_VISIBLE_TILES");
}

//
// Merge the level below and the one above into a single FBO we can blit each loop
//
static void level_display_merge(Gamep g, Levelsp v, Levelp l)
{
  TRACE_DEBUG();

  //
  // Give a tint to the level below
  //
  auto c = GRAY50;

  switch (level_to_biome(g, v, l)) {
    case BIOME_DUNGEON : break;
    case BIOME_BOGLAND :
      c   = GREEN;
      c.b = 200;
      break;
    case BIOME_NETHERVOID :
      c   = GRAY20;
      c.b = 200;
      break;
    case BIOME_GRAVEYARD :
      c   = GREEN;
      c.b = 200;
      break;
    case BIOME_UNDERHELL :
      c   = RED;
      c.b = 200;
      break;
    case BIOME_NONE :     [[fallthrough]];
    case BIOME_ENUM_MAX : break;
  }

  blit_fbo_bind(FBO_FULL_SCREEN_LEVEL_MERGED);
  {
    //
    // Combine the FBOs into the final map
    //
    glBlendFunc(GL_ONE, GL_ZERO); // no need to gl_clear
    blit_fbo(g, FBO_FULL_SCREEN_LEVEL_BELOW, c);

    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    blit_fbo(g, FBO_FULL_SCREEN_LEVEL_CURR, WHITE);
  }
  blit_fbo_unbind();

  // sdl_fbo_dump(g, FBO_FULL_SCREEN_LEVEL_BELOW, "FBO_FULL_SCREEN_LEVEL_BELOW");
  // sdl_fbo_dump(g, FBO_FULL_SCREEN_LEVEL_CURR, "FBO_FULL_SCREEN_LEVEL_CURR");
}

void level_display(Gamep g, Levelsp v, Levelp l)
{
  TRACE_DEBUG();

  //
  // Do we need to update the frame buffer as rapidly as the event loop?
  //
  static uint32_t update {};
  if (! game_time_have_x_hundredths_passed_since(2, (ts_t) (update))) {
    return;
  }
  update = (uint32_t) (game_time_ms());

  //
  // Set later
  //
  v->cursor_visible = false;

  //
  // Soft scroll to the player
  //
  level_scroll_to_focus(g, v, l);

  //
  // Animate both levels
  //
  FOR_ALL_TICKING_LEVELS(g, v, iter) { level_anim(g, v, iter); }

  if (level_is_level_select(g, v, l)) {
    //
    // Animate the level selection too
    //
    level_anim(g, v, l);
  } else {
    if (g_opt_ascii) {
      //
      // Showing the level below is too hard to see
      //
    } else {
      //
      // Get the next level for falling into and displaying under chasms.
      //
      auto *level_below = level_select_get_next_level_down(g, v, l);
      if (level_below != nullptr) {
        level_display_fbos(g, v, l, level_below);
      }
    }
  }

  level_display_fbos(g, v, nullptr, l);

  level_display_merge(g, v, l);

  //
  // Save the old pixel offset for restoring it after zoom toggling
  //
  v->pixel_map_at_for_zoom[ game_map_zoom_get(g, v, l) ] = v->pixel_map_at;

  //
  // Light flicker
  //
  static uint32_t last_flicker {};
  if (game_time_have_x_hundredths_passed_since(THING_LIGHT_FLICKER_ANIM_MS, (ts_t) (last_flicker))) {
    level_raycast(g, v, l);
    last_flicker = (uint32_t) (game_time_ms_cached());
  }
}

void level_blit(Gamep g)
{
  TRACE_DEBUG();

  //
  // Blit the merged lower and current level in one
  //
  glBlendFunc(GL_ONE, GL_ZERO); // no need to gl_clear
  blit_fbo(g, FBO_FULL_SCREEN_LEVEL_MERGED, WHITE);
}
