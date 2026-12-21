//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_color.hpp"
#include "my_color_defs.hpp"
#include "my_font.hpp"
#include "my_game.hpp"
#include "my_game_defs.hpp"
#include "my_game_inlines.hpp"
#include "my_gl.hpp" // NOLINT
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_random.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tile.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <numbers>

#include "my_bpoint.hpp"

static std::map< bpoint, Tilep > thing_tile_map;

void tp_display_init(Tpp tp)
{
  TRACE();

  if (tp_is_blit_centered(tp)) {
    if (tp_is_blit_on_ground(tp)) {
      tp_err(tp, "both blit on_ground and centered are set");
    }
  } else if (tp_is_blit_on_ground(tp)) {
    // ok
  } else if (tp_is_blit_bg(tp)) {
    // ok
  } else {
    //    tp_err(tp, "neither blit on_ground or centered are set");
  }
}

void thing_display_reset(Gamep g, Levelsp v, Levelp l)
{
  TRACE();
  thing_tile_map.clear();
}

using ThingBlitOptions = struct ThingBlitOptions {
public:
  bool  outlined {};
  bool  outline_w_invis_inside {};
  bool  outline_w_black_inside {};
  int   outline_size {};
  bool  outline_square {};
  color outline_color {BLACK};
  bool  white_mask {};
  color mask_color {WHITE};
};

static void thing_display_tile_blit(Gamep g, const bpoint &p, Tilep &tile, //
                                    float x1, float y1, float x2, float y2, const spoint tl, const spoint br, FboEnum fbo, const color &c,
                                    ThingBlitOptions *opt = nullptr)
{
  TRACE_DEBUG();

  if (g_opt_ascii) {
    if (tile_ascii_is_set(tile)) {
      float const tex_width   = br.x - tl.x;
      float const font_aspect = static_cast< float >(UI_FONT_WIDTH) / static_cast< float >(UI_FONT_HEIGHT);
      float       diff        = tex_width - (tex_width * font_aspect);

      spoint ntl = tl;
      spoint nbr = br;

      //
      // 2 is the correct value, but 4 looks a bit better
      //
      if (tile_ascii_is_wide(tile)) {
        diff /= 4;
      } else {
        diff /= 2;
      }

      ntl.x += static_cast< int >(diff);
      nbr.x -= static_cast< int >(diff);

      if ((fbo == FBO_MAP_ASCII_BG) || (fbo == FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG)) {
        const auto bg_char = tile_ascii_bg_char(tile);
        if (bg_char != 0) {
          auto *bg_tile = font_ui->font_get_tile(bg_char);
          if (bg_tile != nullptr) {
            auto col = tile_ascii_bg_color(tile);

            float bg_x1 = {};
            float bg_x2 = {};
            float bg_y1 = {};
            float bg_y2 = {};

            tile_coords(bg_tile, &bg_x1, &bg_y1, &bg_x2, &bg_y2);

            //
            // Some tiles like walls, we want to darken the colors to add interest
            //
            if (tile_ascii_bg_color_darken(tile)) {
              col = color_change_hue(col, 10);

              const int      max_color_darken_idx = MAP_WIDTH * MAP_HEIGHT;
              static uint8_t color_darken_value[ max_color_darken_idx ];

              auto idx = (p.x + (p.y * MAP_WIDTH)) % max_color_darken_idx;
              if (color_darken_value[ idx ] == 0) {
                color_darken_value[ idx ] = OS_RANDOM_RANGE(0, 40);
              }

              auto color_darken = color_darken_value[ idx ];
              if (col.r > color_darken) {
                col.r -= color_darken;
              }
              if (col.g > color_darken) {
                col.g -= color_darken;
              }
              if (col.b > color_darken) {
                col.b -= color_darken;
              }
            }

            if (tile_ascii_bg_color_change(tile)) {
              col = color_change_hue(col, 10);

              using ColorChange = struct {
                uint32_t last_change;
                uint8_t  val;
              };

              const int          max_color_change_idx = MAP_WIDTH * MAP_HEIGHT;
              static ColorChange color_change_value[ max_color_change_idx ];

              auto idx = (p.x + (p.y * MAP_WIDTH)) % max_color_change_idx;
              if (color_change_value[ idx ].val == 0) {
                color_change_value[ idx ].val         = OS_RANDOM_RANGE(0, 40);
                color_change_value[ idx ].last_change = static_cast< uint32_t >(game_time_ms_cached() - OS_RANDOM_RANGE(0, 900));
              }

              auto color_change = color_change_value[ idx ].val;
              if (col.r > color_change) {
                col.r -= color_change;
              }
              if (col.g > color_change) {
                col.g -= color_change;
              }
              if (col.b > color_change) {
                col.b -= color_change;
              }

              if (game_time_have_x_hundredths_passed_since(100, static_cast< ts_t >(color_change_value[ idx ].last_change))) {
                if (OS_RANDOM_RANGE(0, 100) < 5) {
                  color_change_value[ idx ].val = 0;
                }
              }
            }

            if (opt != nullptr) {
              if (opt->outlined) {
                tile_blit_outlined(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, col, opt->outline_color, opt->outline_size, opt->outline_square);
              } else if (opt->outline_w_invis_inside) {
                tile_blit_outline_w_invis_inside(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, opt->outline_color);
              } else if (opt->outline_w_black_inside) {
                tile_blit_outline_w_black_inside(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, opt->outline_color);
              } else if (opt->white_mask) {
                tile_blit_white_mask(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, opt->mask_color);
              } else {
                err("no blit option set");
              }
            } else {
              tile_blit(bg_tile, bg_x1, bg_y1, bg_x2, bg_y2, tl, br, col);
            }
          }
        }
      }

      if ((fbo == FBO_MAP_ASCII_FG) || (fbo == FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG)) {
        const auto col     = tile_ascii_fg_color(tile);
        const auto fg_char = tile_ascii_fg_char(tile);
        if (fg_char != 0) {
          tile = font_ui->font_get_tile(fg_char);

          if (game_request_to_display_dry_run_get(g)) {
            //
            // Save the topmost fg tile
            //
            thing_tile_map[ p ] = tile;
            return;
          }

          //
          // Only show the top fg tile
          //
          if (thing_tile_map[ p ] != tile) {
            return;
          }

          if (opt != nullptr) {
            if (opt->outlined) {
              tile_blit_outlined(tile, x1, y1, x2, y2, ntl, nbr, col, opt->outline_color, opt->outline_size, opt->outline_square);
            } else if (opt->outline_w_invis_inside) {
              tile_blit_outline_w_invis_inside(tile, x1, y1, x2, y2, ntl, nbr, opt->outline_color);
            } else if (opt->outline_w_black_inside) {
              tile_blit_outline_w_black_inside(tile, x1, y1, x2, y2, ntl, nbr, opt->outline_color);
            } else if (opt->white_mask) {
              tile_blit_white_mask(tile, x1, y1, x2, y2, ntl, nbr, opt->mask_color);
            } else {
              err("no blit option set");
            }
          } else {
            if (color_eq(c, WHITE)) {
              tile_blit(tile, x1, y1, x2, y2, ntl, nbr, col);
            } else {
              tile_blit(tile, x1, y1, x2, y2, ntl, nbr, c);
            }
          }
        }
      }

      //
      // Don't fall through to pixel art drawing
      //
      return;
    }
  }

  if (opt != nullptr) {
    if (opt->outlined) {
      tile_blit_outlined(tile, x1, y1, x2, y2, tl, br, c, opt->outline_color, opt->outline_size, opt->outline_square);
    } else if (opt->outline_w_invis_inside) {
      tile_blit_outline_w_invis_inside(tile, x1, y1, x2, y2, tl, br, opt->outline_color);
    } else if (opt->outline_w_black_inside) {
      tile_blit_outline_w_black_inside(tile, x1, y1, x2, y2, tl, br, opt->outline_color);
    } else if (opt->white_mask) {
      tile_blit_white_mask(tile, x1, y1, x2, y2, tl, br, opt->mask_color);
    } else {
      err("no blit option set");
    }
  } else {
    tile_blit(tile, x1, y1, x2, y2, tl, br, c);
  }
}

//
// Shift the coordinates of a tile by a given percentage, so the bottom is
// trimmed and looks submerged.
//
static void thing_display_apply_submerged_pct(Gamep g, spoint &tl, spoint &br, //
                                              float &y1, float &y2, float percent)
{
  TRACE_DEBUG();

  //
  // This is the height of the water tile in pixels
  //
  auto        one_pix_height                   = game_map_single_pix_size_get(g);
  float const water_tile_full_height_in_pixels = static_cast< float >(one_pix_height * TILE_HEIGHT);

  //
  // This is how deep the water is in pixels
  //
  auto pc                    = percent / 100.0F;
  auto water_depth_in_pixels = static_cast< int >(pc * water_tile_full_height_in_pixels);

  //
  // Round the depth to the nearest whole pixel
  //
  water_depth_in_pixels -= water_depth_in_pixels % one_pix_height;

  //
  // The object is submerged based on the depth of the water e.g. 24% submerged.
  //
  auto obj_pct_submerged = (static_cast< float >(water_depth_in_pixels) / water_tile_full_height_in_pixels);

  //
  // Therefore if the object is taller than the water, we need to scale the pct down.
  // e.g. if the thing is 2 tiles tall, then the 24% becomes 12% submerged.
  // This way short and tall things are submerged only by the depth of the hole they stand in.
  //
  obj_pct_submerged *= (water_tile_full_height_in_pixels / (br.y - tl.y));

  //
  // Remove the submerged part of the tile from the coordinates
  //
  auto removed = static_cast< int >((br.y - tl.y) * obj_pct_submerged);
  br.y -= removed;

  //
  // Do the same for the texture.
  //
  y2 -= (y2 - y1) * obj_pct_submerged;
}

void thing_display_get_tile_info(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp_maybe_null, Thingp t_maybe_null, spoint &tl, spoint &br,
                                 uint16_t *tile_index)
{
  TRACE_DEBUG();

  int const zoom = game_map_zoom_get(g, v, l);
  int const dw   = TILE_WIDTH * zoom;
  int const dh   = TILE_HEIGHT * zoom;
  Tilep     tile = nullptr;

  tile = thing_display_get_tile_info(g, v, l, p, tp_maybe_null, t_maybe_null);
  if (tile != nullptr) {
    //
    // Allow override of the tile
    //
    if (tile_index != nullptr) {
      *tile_index = tile_global_index(tile);
    }
  } else if (t_maybe_null != nullptr) {
    //
    // Things
    //
    if (tile_index != nullptr) {
      *tile_index = t_maybe_null->tile_index;
    }
  } else if (tp_maybe_null != nullptr) {
    //
    // Cursor or tps with no thing, like floor tiles
    //
    if (tp_is_tiled(tp_maybe_null)) {
      //
      // Border tiles
      //
      FOR_ALL_TP_SLOTS_AT_NO_BREAK(g, v, l, p, slot, tp)
      {
        if (tp == tp_maybe_null) {
          tile = tp_tiles_get(tp, slot->anim_type, slot->anim_index);
        }
      }
    } else {
      //
      // Floor tiles
      //
      auto ntiles = tp_tiles_size(tp_maybe_null, THING_ANIM_TYPE_IDLE);
      if (ntiles != 0) {
        static unsigned int tile_rand[ MAP_WIDTH ][ MAP_HEIGHT ];
        static bool         tile_rand_init {};
        int                 x {};
        int                 y {};

        if (! tile_rand_init) {
          tile_rand_init = true;
          FOR_ALL_MAP_POINTS_NO_BREAK(g, v, l, x, y) { tile_rand[ x ][ y ] = OS_RAND(); }
        }

        tile = tp_tiles_get(tp_maybe_null, THING_ANIM_TYPE_IDLE, static_cast< AnimIndex >(tile_rand[ p.x ][ p.y ] % ntiles));
      } else {
        tile = tp_tiles_get(tp_maybe_null, THING_ANIM_TYPE_IDLE, 0);
      }
    }

    if (tile != nullptr) {
      if (tile_index != nullptr) {
        *tile_index = tile_global_index(tile);
      }
    }
  } else {
    static Tilep no_tile;
    if (no_tile == nullptr) {
      no_tile = tile_find_mand("none");
    }
    tile = no_tile;

    if (tile_index != nullptr) {
      *tile_index = tile_global_index(tile);
    }
  }

  if (tile_index != nullptr) {
    tile = tile_index_to_tile(*tile_index);
  }

  if (tile == nullptr) {
    tile = tile_find_mand("none");
  }

  if (t_maybe_null != nullptr) {
    //
    // All things
    //
    tl = thing_pix_at(t_maybe_null);
    tl.x *= zoom;
    tl.y *= zoom;
  } else {
    //
    // Cursor
    //
    tl.x = static_cast< short >(p.x * dw);
    tl.y = static_cast< short >(p.y * dh);
  }

  tl -= v->pixel_map_at;

  auto pix_height = tile_height(tile) * zoom;
  auto pix_width  = tile_width(tile) * zoom;

  if (g_opt_ascii) {
    if ((tp_maybe_null != nullptr) && tp_is_internal(tp_maybe_null)) {
      //
      // Internal things like level select boxes and backgrounds
      //
      if (pix_height > TILE_WIDTH * zoom * 2) {
        //
        // Keep backgrounds as is
        //
      } else {
        pix_width  = TILE_WIDTH * zoom;
        pix_height = TILE_HEIGHT * zoom;
      }
    } else {
      pix_width  = TILE_WIDTH * zoom;
      pix_height = TILE_HEIGHT * zoom;
    }

    //
    // Need to handle multi tiles for bosses. There is a single Thing for the
    // boss and various multi tiles adjacent that point back to the same Thing.
    // Therefore we need to look at the distance from the multi tile to the
    // actual boss thing and move the tile there.
    //
    if ((t_maybe_null != nullptr) && thing_is_boss(t_maybe_null)) {
      auto at     = thing_at(g, v, l, t_maybe_null);
      auto offset = p - at;

      tl.x += pix_width * offset.x;
      tl.y += pix_height * offset.y;
      br.x = static_cast< short >(tl.x + pix_width);
      br.y = static_cast< short >(tl.y + pix_height);
    }
  }

  //
  //    centered       centered      on_ground     on_ground
  // ..............     (same)        (same)     ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ....14x14.....  ...12x12....  ...12x12....  ....14x14.....
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  ..............
  // ..............  ............  ............  .............. <---- ground level
  // ..............
  //
  if (tp_maybe_null != nullptr) {
    if (tp_is_blit_centered(tp_maybe_null)) {
      tl.x -= (pix_width - dw) / 2;
      tl.y -= (pix_height - dh) / 2;
    } else if (tp_is_blit_on_ground(tp_maybe_null)) {
      tl.x -= (pix_width - dw) / 2;
      tl.y -= (pix_height - dh);
    }
  }

  if (t_maybe_null != nullptr) {
    if (thing_is_jumping(t_maybe_null)) {
      auto jump_height = static_cast< int >((sinf(std::numbers::pi_v< float > * t_maybe_null->thing_dt)) * static_cast< float >(dh));
      jump_height *= THING_JUMP_HEIGHT_ANIM_TILES;
      tl.y -= jump_height;
      br.y -= jump_height;
    }

    if (thing_is_thrown(t_maybe_null)) {
      auto throw_height = static_cast< int >((sinf(std::numbers::pi_v< float > * t_maybe_null->thing_dt)) * static_cast< float >(dh));
      throw_height *= THING_THROW_HEIGHT_ANIM_TILES;
      tl.y -= throw_height;
      br.y -= throw_height;
    }
  }

  //
  // Update the br coords if we changed the position
  //
  br.x = static_cast< short >(tl.x + pix_width);
  br.y = static_cast< short >(tl.y + pix_height);

  if (t_maybe_null != nullptr) {
    //
    // Flippable?
    //
    if (! g_opt_ascii) {
      if (tp_is_animated_can_hflip(tp_maybe_null)) {
        if (thing_is_dir_left(t_maybe_null) || thing_is_dir_tl(t_maybe_null) || thing_is_dir_bl(t_maybe_null)) {
          std::swap(tl.x, br.x);
        }
      }
    }

    //
    // Increase the size of effects so that we can see the when over bosses
    //
    if (thing_is_effect(t_maybe_null)) {
      auto *leader = thing_follower_leader_get(g, v, l, t_maybe_null);
      if (leader != nullptr) {
        if (thing_is_hook(leader)) {
          auto *owner = thing_hook_owner_get(g, v, l, leader);
          if (owner != nullptr) {
            if (thing_is_boss(owner)) {
              tl.x -= pix_width;
              br.x += pix_width;
              tl.y -= pix_height;
              br.y += pix_height;
            }
          }
        }
      }
    }

    //
    // Lunging?
    //
    thing_lunge_modify_position(g, v, l, t_maybe_null, tl, br);

    //
    // Recoiling?
    //
    thing_recoil_modify_position(g, v, l, t_maybe_null, tl, br);
  }
}

//
// Solid black outline
//
static void thing_display_outlined_blit(Gamep g, Tpp tp, const bpoint &p, spoint tl, spoint br, Tilep tile, //
                                        float x1, float y1, float x2, float y2, FboEnum fbo, const color &fg, const color &outline)
{
  TRACE_DEBUG();

  //
  // Outlined?
  //
  auto single_pix_size = game_map_single_pix_size_get(g);

  //
  // Disable outlines when zoomed out
  //
  if (game_map_zoom_is_full_map_visible(g)) {
    single_pix_size = 0;
  }

  ThingBlitOptions opt = {};

  opt.outlined       = true;
  opt.outline_size   = single_pix_size;
  opt.outline_square = tp_is_blit_square_outlined(tp);
  opt.outline_color  = outline;

  thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);
}

//
// Show an outline if obscured? e.g. foliage and the player hiding in it
//
[[nodiscard]] static auto thing_display_invisible(Gamep g, Levelsp v, Levelp l, const bpoint &p, Thingp t_maybe_null, spoint tl, spoint br,
                                                  Tilep tile, float x1, float y1, float x2, float y2, FboEnum fbo, color fg) -> bool
{
  TRACE_DEBUG();

  //
  // Flash if hidden
  //
  if (t_maybe_null == nullptr) {
    return false;
  }

  if (! thing_is_invisible(g, v, l, t_maybe_null)) {
    return false;
  }

  //
  // Player cannot see it when invisible.
  //
  if (! thing_is_player(t_maybe_null)) {
    return true;
  }

  thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg);

  ThingBlitOptions opt = {};

  opt.outline_w_invis_inside = true;
  opt.outline_color          = BLUE;

  thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);

  return true;
}

//
// Show an outline if obscured? e.g. foliage and the player hiding in it
//
[[nodiscard]] static auto thing_display_hidden(Gamep g, Levelsp v, Levelp l, const bpoint &p, Thingp t_maybe_null, spoint tl, spoint br,
                                               Tilep tile, float x1, float y1, float x2, float y2, FboEnum fbo, color fg) -> bool
{
  TRACE_DEBUG();

  //
  // Flash if hidden
  //
  if (t_maybe_null == nullptr) {
    return false;
  }

  auto h = thing_is_hidden(t_maybe_null);
  if (h == 0) {
    return false;
  }

  if (thing_is_blit_when_obscured_faded(t_maybe_null)) {
    fg.a = static_cast< uint8_t >(h);
    thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg);
  } else if (thing_is_blit_when_obscured_outline(t_maybe_null)) {
    color c = WHITE;
    c.a     = static_cast< uint8_t >(h);

    ThingBlitOptions opt = {};

    opt.outline_w_invis_inside = true;
    opt.outline_color          = c;

    thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);
  } else if (t_maybe_null != nullptr) {
    thing_err(g, v, l, t_maybe_null, "need to set obscured type");
  }

  return true;
}

static void thing_display_blit(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null, spoint tl, spoint br, Tilep tile,
                               float x1, float y1, float x2, float y2, FboEnum fbo, color fg)
{
  TRACE_DEBUG();

  switch (fbo) {
    case FBO_MAP_ASCII_PREVIOUSLY_SEEN_BG : [[fallthrough]];
    case FBO_MAP_ASCII_PREVIOUSLY_SEEN_FG : [[fallthrough]];
    case FBO_MAP_PIXELART_PREVIOUSLY_SEEN_TILES :
      //
      // If any monsters leak through to here, check again if they are meant to be shown or not.
      // They're not...
      //
      if (t_maybe_null != nullptr) {
        if (! thing_is_blit_if_has_seen(t_maybe_null)) {
          return;
        }
      }
      break;

    case FBO_MAP_ASCII_FG :
      //
      // Hidden things need to be shown on top of walls or foliage
      //
      if (thing_display_invisible(g, v, l, p, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg)) {
        return;
      }

      if (thing_display_hidden(g, v, l, p, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg)) {
        return;
      }

      if (t_maybe_null != nullptr) {
        //
        // Player in bushes
        //
        if (thing_is_hidden(t_maybe_null) != 0) {
          //
          // Obscured
          //
          return;
        }

        //
        // If engulfed, need to be shown inside the monster
        //
        if (thing_is_engulfed(t_maybe_null)) {
          //
          // MAP_Z_DEPTH_ENGULFING_MONST should handle the ordering
          //
          return;
        }
      }
      break;

    case FBO_MAP_PIXELART_OVERLAY :
      ////////////////////////////////////////////////////////////////////////////////////////////
      // DO NOT show the player in the overlay unconditionally as it then obscures tall pillars.
      ////////////////////////////////////////////////////////////////////////////////////////////

      //
      // Hidden things need to be shown on top of walls or foliage
      //
      if (thing_display_invisible(g, v, l, p, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg)) {
        return;
      }

      if (thing_display_hidden(g, v, l, p, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg)) {
        return;
      }

      if (t_maybe_null != nullptr) {
        //
        // Jumping/thrown/levitating things need to be seen over other things
        //
        if (thing_is_levitating(g, v, l, t_maybe_null) || //
            thing_is_jumping(t_maybe_null) ||             //
            thing_is_thrown(t_maybe_null)) {
          break;
        }

        //
        // Player in bushes
        //
        if (thing_is_hidden(t_maybe_null) != 0) {
          //
          // Obscured
          //
          return;
        }

        //
        // If engulfed, need to be shown inside the monster
        //
        if (thing_is_engulfed(t_maybe_null)) {
          //
          // MAP_Z_DEPTH_ENGULFING_MONST should handle the ordering
          //
          return;
        }
      }

      //
      // Things like exits and entrances are shown in color once seen
      //
      if (! tp_is_blit_shown_in_overlay(tp)) {
        return;
      }

      break;

    default : break;
  }

  //
  // If invisible, nothing to see
  //
  if (t_maybe_null != nullptr) {
    if (thing_is_invisible(g, v, l, t_maybe_null)) {
      return;
    }
  }

  //
  // Outline it?
  //
  if (tp_is_blit_outlined(tp) || tp_is_blit_square_outlined(tp)) {
    thing_display_outlined_blit(g, tp, p, tl, br, tile, x1, y1, x2, y2, fbo, fg, BLACK);
    return;
  }

  //
  // Keep alpha unmodified for reflections
  //
  if (t_maybe_null != nullptr) {
    if (thing_is_water_shallow(t_maybe_null)) {
      switch (level_to_biome(g, v, l)) {
        case BIOME_DUNGEON : break;
        case BIOME_BOGLAND :
          {
            auto new_fg = GREEN2;
            fg.r        = new_fg.r;
            fg.g        = new_fg.g;
            fg.b        = new_fg.b;
          }
          break;
        case BIOME_NETHERVOID : break;
        case BIOME_GRAVEYARD :  break;
        case BIOME_UNDERHELL :  break;
        case BIOME_NONE :       [[fallthrough]];
        case BIOME_ENUM_MAX :   break;
      }
    } else if (thing_is_wall(t_maybe_null)) {
      switch (level_to_biome(g, v, l)) {
        case BIOME_DUNGEON : break;
        case BIOME_BOGLAND :
          {
            auto new_fg = GREEN;
            fg.r        = new_fg.r;
            fg.g        = new_fg.g;
            fg.b        = new_fg.b;
          }
          break;
        case BIOME_NETHERVOID : break;
        case BIOME_GRAVEYARD :  break;
        case BIOME_UNDERHELL :  break;
        case BIOME_NONE :       [[fallthrough]];
        case BIOME_ENUM_MAX :   break;
      }
    }
  }

  thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg);
}

//
// Display a spinning falling thing
//
static void thing_display_falling(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t, spoint tl, spoint br, Tilep tile, //
                                  float x1, float y1, float x2, float y2, FboEnum fbo, color fg)
{
  TRACE_DEBUG();

  int const fall_height = thing_is_falling(t);
  int const dh          = static_cast< int >(((0.5F * (static_cast< float >(br.y - tl.y))) / static_cast< float >(500)) * static_cast< float >(fall_height));

  auto mid = (tl + br) / static_cast< short >(2);
  blit_flush();
  gl_matrix_push();
  gl_matrix_translate(mid.x, mid.y, 0);
  float const ang = static_cast< float >(dh * 10);
  gl_matrix_rotate(ang, 0.0F, 0.0F, 1.0F);
  gl_matrix_translate(-mid.x, -mid.y, 0);
  thing_display_blit(g, v, l, p, tp, t, tl, br, tile, x1, y1, x2, y2, fbo, fg);
  blit_flush();
  gl_matrix_pop();
}

//
// Display a spinning thing
//
static void thing_display_rotated(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t, spoint tl, spoint br, Tilep tile, //
                                  float x1, float y1, float x2, float y2, FboEnum fbo, color fg)
{
  TRACE_DEBUG();

  auto mid = (tl + br) / static_cast< short >(2);
  blit_flush();
  gl_matrix_push();
  gl_matrix_translate(mid.x, mid.y, 0);
  float const ang = static_cast< float >(t->angle) * (180.0F / std::numbers::pi_v< float >);
  gl_matrix_rotate(ang, 0.0F, 0.0F, 1.0F);
  gl_matrix_translate(-mid.x, -mid.y, 0);
  thing_display_blit(g, v, l, p, tp, t, tl, br, tile, x1, y1, x2, y2, fbo, fg);
  blit_flush();
  gl_matrix_pop();
}

//
// Low health visual
//
static void thing_low_health(Gamep g, const bpoint &p, spoint tl, spoint br, Tilep tile, //
                             float x1, float y1, float x2, float y2, FboEnum fbo, color fg)
{
  TRACE();

  auto        pulse = THING_IS_HIDDEN_PULSE_ANIM_MS; // ms
  float const mid   = pulse / 2;
  auto const  n     = static_cast< float >(game_time_ms_cached() % pulse);
  float       i     = 0;
  uint8_t     a     = 0;

  if (n == mid) {
    i = 255;
  } else if (n > mid) {
    i = (n - mid) / mid;
    i *= 100;
    i = 255 - i;
  } else {
    i = n / mid;
    i *= 100;
    i = 155 + i;
  }

  i = std::max< float >(i, 0);
  i = std::min< float >(i, 255);

  a = static_cast< uint8_t >(i);

  color c = RED;
  c.a     = a;

  ThingBlitOptions opt = {};

  opt.outline_w_invis_inside = true;
  opt.outline_color          = c;

  thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);
}

static void thing_levitating_shadow(Gamep g, const bpoint &p, spoint tl, spoint br, Tilep tile, //
                                    float x1, float y1, float x2, float y2, FboEnum fbo)
{
  TRACE_DEBUG();

  auto const  time_step       = static_cast< float >(game_time_ms_cached());
  float       height          = br.y - tl.y;
  float const single_pix_size = height / (static_cast< float >(tile_height(tile) * 4));
  auto        offset          = static_cast< int >(height) / 16;

  tl.y -= offset;
  br.y -= offset;

  height *= (float) sinf((time_step / 1000.0F) * std::numbers::pi_v< float >);
  height /= 16.0F;
  height = static_cast< float >(static_cast< int >(std::floor((height / single_pix_size)) * single_pix_size));

  tl.y -= static_cast< int >(height);
  br.y -= static_cast< int >(height);

  color fg = BLACK;
  fg.a     = 150;

  thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg);
}

static void thing_levitating_bounce(spoint &tl, spoint &br, Tilep tile)
{
  TRACE_DEBUG();

  auto const  time_step       = static_cast< float >(game_time_ms_cached());
  float       height          = br.y - tl.y;
  float const single_pix_size = height / (static_cast< float >(tile_height(tile) * 4));
  auto        offset          = static_cast< int >(height) / 4;

  tl.y -= offset;
  br.y -= offset;

  height *= (float) sinf((time_step / 1000.0F) * std::numbers::pi_v< float >);
  height /= 8.0F;
  height = static_cast< float >(static_cast< int >(std::floor((height / single_pix_size)) * single_pix_size));

  tl.y -= static_cast< int >(height);
  br.y -= static_cast< int >(height);
}

//
// Handle all the various lighting modes to display a thing
//
static void thing_display_it(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null, spoint tl, spoint br, Tilep tile,
                             float x1, float y1, float x2, float y2, FboEnum fbo, color fg)
{
  TRACE_DEBUG();

  IF_DEBUG2
  {
    fg.r = 255;
    fg.g = 255;
    fg.b = 255;
  }

  if (t_maybe_null == nullptr) {
    //
    // Probably the cursor
    //
    thing_display_blit(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);
    return;
  }

  //
  // Rotate when falling
  //
  if (static_cast< double >(t_maybe_null->angle) != 0.0) {
    thing_display_rotated(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);
    return;
  }

  //
  // Adjust for levitating
  //
  if (thing_is_able_to_be_levitated(t_maybe_null)) {
    if (thing_is_levitating(g, v, l, t_maybe_null)) {
      if (! thing_is_dead(t_maybe_null)) {
        if (! thing_is_boss(t_maybe_null)) {
          if (fbo == FBO_MAP_PIXELART_FG) {
            thing_levitating_shadow(g, p, tl, br, tile, x1, y1, x2, y2, fbo);
          }
          thing_levitating_bounce(tl, br, tile);
        }
      }
    }
  }

  //
  // If we have alpha values in the texture, the end of one triangle line and the start of another creates
  // a visible strip
  //
  thing_display_blit(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);

  //
  // Low health visual
  //
  if (! thing_is_dead(t_maybe_null)) {
    if (thing_is_player(t_maybe_null)) {
      //
      // If low on health, orange outline
      //
      auto h_max = thing_health_max(g, v, l, t_maybe_null);
      auto h     = thing_health(g, v, l, t_maybe_null);

      if (h < h_max / 10) {
        thing_low_health(g, p, tl, br, tile, x1, y1, x2, y2, fbo, fg);
      }
    }
  }

  //
  // Flash red outline if hit
  //
  if (thing_is_hit(t_maybe_null) != 0) {
    //
    // Solid white
    //
    if (thing_is_blit_hit_solid_white(t_maybe_null)) {
      ThingBlitOptions opt = {};

      opt.white_mask = true;

      thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);
      return;
    }

    float a = (static_cast< float >(thing_is_hit(t_maybe_null)) / static_cast< float >(THING_HIT_FLASH_ANIM_MS));
    a *= 255.0F;
    a = static_cast< float >(std::min(static_cast< int >(a), 255));

    //
    // Fading red outline, invisible inside
    //
    if (thing_is_blit_hit_outline_w_invis_inside(t_maybe_null)) {
      color outline = RED;
      outline.a     = static_cast< uint8_t >(a);

      ThingBlitOptions opt = {};

      opt.outline_w_invis_inside = true;
      opt.outline_color          = outline;

      thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);
      return;
    }

    //
    // Fading red outline, black inside
    //
    if (thing_is_blit_hit_outline_w_black_inside(t_maybe_null)) {
      color outline = RED;
      outline.a     = static_cast< uint8_t >(a);

      ThingBlitOptions opt = {};

      opt.outline_w_black_inside = true;
      opt.outline_color          = outline;

      thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, fg, &opt);
      return;
    }

    //
    // Just red
    //
    {
      color hit_color = RED;
      hit_color.a     = static_cast< uint8_t >(a);

      ThingBlitOptions opt = {};

      opt.white_mask = true;
      opt.mask_color = hit_color;

      thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, hit_color, &opt);
    }

    return;
  }

  if ((thing_is_hot(t_maybe_null) != 0) && ! thing_is_dead(t_maybe_null)) {
    //
    // Pulse when hot. But not when dead. Else a monster killed by a proj_fire will pulse!
    //
    if (! thing_is_always_hot(t_maybe_null)) {
      color hot_color = ORANGE;
      hot_color.a     = static_cast< uint8_t >(thing_is_hot(t_maybe_null));

      ThingBlitOptions opt = {};

      opt.white_mask = true;
      opt.mask_color = hot_color;

      thing_display_tile_blit(g, p, tile, x1, y1, x2, y2, tl, br, fbo, hot_color, &opt);
    }
  }
}

//
// Display a single thing to an FBO
//
void thing_display(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null, spoint tl, spoint br, TileIndex tile_index,
                   FboEnum fbo)
{
  TRACE_DEBUG();

  bool is_falling = false;

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  //
  // What level are we currently displaying?
  //
  const auto is_level_select = level_is_level_select(g, v, l);

  if (t_maybe_null != nullptr) {
    is_falling = thing_is_falling(t_maybe_null) > 0;
  }

  if ((tp != nullptr) && tp_is_lava_bg(tp)) {
    //
    // Lava effect is always shown
    //
    blit_flush();
    blit_init();
    glBlendFunc(GL_DST_ALPHA, GL_ONE_MINUS_DST_ALPHA);
  } else if (DEBUG || is_level_select) {
    //
    // No hiding of objects
    //
  } else {
    //
    // What level is the player on?
    //
    auto *player_level = game_level_get(g, v, player->level_arr_idx);
    if (player_level == nullptr) [[unlikely]] {
      return;
    }

    //
    // If we're blitting the level below, filter to only things we can see through chasms
    //
    if (player_level != l) {
      if (! tp_is_blit_shown_in_chasms(tp)) {
        return;
      }
    }

    if ((t_maybe_null != nullptr) && ! thing_vision_can_see_tile(g, v, player_level, player, p)) {
      //
      // We cannot see this tile currently.
      //
      if (thing_is_blit_if_has_seen(t_maybe_null)) {
        //
        // But if it has been seen, then show it, if allowed.
        //
        // Note that we use the level_ version. This is because you could have flames and a mob
        // on the same tile. We would only see the flames without this check.
        //
      } else if (is_falling) {
        //
        // The thing is not currently seen and has not been seen previously.
        // If the thing is falling, always show it in the background, else things appear to vanish.
        //
      } else {
        //
        // The thing is not currently seen and has not been seen previously. Hide it.
        //
        return;
      }
    }
  }

  auto *tile = tile_index_to_tile(tile_index);
  if (tile == nullptr) {
    return;
  }

  color fg = WHITE;
  float x1 = {};
  float x2 = {};
  float y1 = {};
  float y2 = {};

  tile_coords(tile, &x1, &y1, &x2, &y2);

  if (g_opt_ascii) {
    if (tile_ascii_is_set(tile)) {
      auto ch = tile_ascii_fg_char(tile);
      if (ch != 0) {
        tile = font_ui->font_get_tile(ch);
        if (tile != nullptr) {
          tile_coords(tile, &x1, &y1, &x2, &y2);
          if (tile == nullptr) {
            return;
          }
        }

        tile = tile_index_to_tile(tile_index);
      }
    }
  }

  if (t_maybe_null != nullptr) {
    //
    // Handle various effects
    //
    if (is_falling) {
      thing_display_falling(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);
      return;
    }

    //
    // Update submerged status
    //
    thing_submerged_update(g, v, l, t_maybe_null);

    int submerged_pct = 0;
    if ((submerged_pct = thing_submerged_pct(t_maybe_null)) != 0) {
      //
      // Submerge the tile if it is over some kind of liquid.
      //
      if (submerged_pct != 0) {
        if (thing_is_reeds(t_maybe_null)) {
          thing_display_it(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);
        } else {
          thing_display_apply_submerged_pct(g, tl, br, y1, y2, static_cast< float >(submerged_pct));
          thing_display_it(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);
        }

        //
        // Add a reflection
        //
        if (fbo != FBO_MAP_PIXELART_OVERLAY) {
          //
          // Reflections only in water. Not lava!
          //
          if (level_is_lava_cached(g, v, l, p)) {
            //
            // No reflection
            //
            return;
          }

          if (level_is_water_shallow_cached(g, v, l, p)) {
            fg.a /= 2;
            fg.r /= 2;
            fg.g /= 2;
            fg.b /= 2;
            auto h = br.y - tl.y;
            std::swap(br.y, tl.y);
            tl.y += h;
            br.y += h;
          }
        }
      }
    }
  }

  if ((tp != nullptr) && tp_is_lava_bg(tp)) {
    //
    // A bit of a hack. Make the lava scroll slowly.
    //
    static float    tex_y_offset;
    static uint32_t last_flicker {};

    if (game_time_have_x_hundredths_passed_since(THING_LAVA_SCROLL_ANIM_MS, static_cast< ts_t >(last_flicker))) {
      tex_y_offset += 1.0F / static_cast< float >(static_cast< int >(MAP_HEIGHT) * static_cast< int >(TILE_HEIGHT));
      last_flicker = static_cast< uint32_t >(game_time_ms_cached());
    }

    thing_display_it(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1 + tex_y_offset, x2, y2 + tex_y_offset, fbo, fg);
    blit_flush();

    //
    // Reset so the other tiles are as per normal
    //
    blit_init();
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  } else {
    //
    // Draw either the full thing, or the part of the thing that is below the water, as we
    // drew the part above the water earlier.
    //
    thing_display_it(g, v, l, p, tp, t_maybe_null, tl, br, tile, x1, y1, x2, y2, fbo, fg);
  }
}

//
// Find the on screen pixel a thing is at
//
auto thing_to_pixel(Gamep g, Levelsp v, Levelp l, Thingp it) -> spoint
{
  TRACE();

  //
  // Get the visible map bounds
  //
  int visible_map_tl_x = 0;
  int visible_map_tl_y = 0;
  int visible_map_br_x = 0;
  int visible_map_br_y = 0;
  game_visible_map_pix_get(g, &visible_map_tl_x, &visible_map_tl_y, &visible_map_br_x, &visible_map_br_y);

  //
  // Get the size of the on screen map.
  //
  int w = 0;
  int h = 0;
  fbo_get_size(g, FBO_MAP_PIXELART_FLOOR_WATER_LAVA, w, h);

  int const zoom = game_map_zoom_get(g, v, l);

  auto        tl_pix_at = thing_pix_at(it);
  float const tl_px     = (static_cast< float >((tl_pix_at.x * zoom) - v->pixel_map_at.x)) / static_cast< float >(w);
  float const tl_py     = (static_cast< float >((tl_pix_at.y * zoom) - v->pixel_map_at.y)) / static_cast< float >(h);

  auto        br_pix_at = thing_pix_at(it) + spoint(TILE_WIDTH, TILE_HEIGHT);
  float const br_px     = (static_cast< float >((br_pix_at.x * zoom) - v->pixel_map_at.x)) / static_cast< float >(w);
  float const br_py     = (static_cast< float >((br_pix_at.y * zoom) - v->pixel_map_at.y)) / static_cast< float >(h);

  auto px = (tl_px + br_px) / 2;
  auto py = (tl_py + br_py) / 2;

  spoint pix;

  pix.x = static_cast< int16_t >(static_cast< float >(visible_map_tl_x) + ((static_cast< float >(visible_map_br_x - visible_map_tl_x)) * px));
  pix.y = static_cast< int16_t >(static_cast< float >(visible_map_tl_y) + ((static_cast< float >(visible_map_br_y - visible_map_tl_y)) * py));

  //  topcon("%d,%d vs %d,%d\n", pix.x, pix.y, sdl.mouse_x, sdl.mouse_y);

  return pix;
}

//
// Find the on screen pixel a tp is at
//
auto tile_location_to_pixel(Gamep g, Levelsp v, Levelp l, bpoint at) -> spoint
{
  TRACE();

  //
  // Get the visible map bounds
  //
  int visible_map_tl_x = 0;
  int visible_map_tl_y = 0;
  int visible_map_br_x = 0;
  int visible_map_br_y = 0;
  game_visible_map_pix_get(g, &visible_map_tl_x, &visible_map_tl_y, &visible_map_br_x, &visible_map_br_y);

  //
  // Get the size of the on screen map.
  //
  int w = 0;
  int h = 0;
  fbo_get_size(g, FBO_MAP_PIXELART_FLOOR_WATER_LAVA, w, h);

  int const zoom = game_map_zoom_get(g, v, l);

  auto        tl_pix_at = spoint(at.x * TILE_WIDTH, at.y * TILE_HEIGHT);
  float const tl_px     = (static_cast< float >((tl_pix_at.x * zoom) - v->pixel_map_at.x)) / static_cast< float >(w);
  float const tl_py     = (static_cast< float >((tl_pix_at.y * zoom) - v->pixel_map_at.y)) / static_cast< float >(h);

  auto        br_pix_at = tl_pix_at + spoint(TILE_WIDTH, TILE_HEIGHT);
  float const br_px     = (static_cast< float >((br_pix_at.x * zoom) - v->pixel_map_at.x)) / static_cast< float >(w);
  float const br_py     = (static_cast< float >((br_pix_at.y * zoom) - v->pixel_map_at.y)) / static_cast< float >(h);

  auto px = (tl_px + br_px) / 2;
  auto py = (tl_py + br_py) / 2;

  spoint pix;

  pix.x = static_cast< int16_t >(static_cast< float >(visible_map_tl_x) + ((static_cast< float >(visible_map_br_x - visible_map_tl_x)) * px));
  pix.y = static_cast< int16_t >(static_cast< float >(visible_map_tl_y) + ((static_cast< float >(visible_map_br_y - visible_map_tl_y)) * py));

  //  topcon("%d,%d vs %d,%d\n", pix.x, pix.y, sdl.mouse_x, sdl.mouse_y);

  return pix;
}
