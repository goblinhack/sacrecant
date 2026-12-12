//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_main.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

static void tp_wall_melt(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  ThingEvent e {
      .reason     = "by melting",     //
      .event_type = THING_EVENT_MELT, //
  };

  THING_DBG(g, v, l, me, "dead due to melting");
  TRACE_INDENT();

  thing_dead(g, v, l, me, e);
  (void) thing_spawn(g, v, l, tp_first(is_lava), me);
}

[[nodiscard]] auto tp_load_wall() -> bool
{
  TRACE();

  for (auto variant = 1; variant <= WALL_VARIANTS; variant++) {
    std::string const name = "wall" + std::to_string(variant);
    auto             *tp   = tp_load(name);
    // begin sort marker1 {
    thing_on_melt_set(tp, tp_wall_melt);
    tp_distance_light_penetration_pixels_set(tp, TILE_WIDTH);
    tp_flag_set(tp, is_blit_if_has_seen);
    tp_flag_set(tp, is_blit_obscures);
    tp_flag_set(tp, is_blit_shown_in_chasms);
    tp_flag_set(tp, is_collision_square);
    tp_flag_set(tp, is_meltable);
    tp_flag_set(tp, is_obs_to_beam);
    tp_flag_set(tp, is_obs_to_cursor_path);
    tp_flag_set(tp, is_obs_to_explosion);
    tp_flag_set(tp, is_obs_to_falling_onto);
    tp_flag_set(tp, is_obs_to_fire);
    tp_flag_set(tp, is_obs_to_gas);
    tp_flag_set(tp, is_obs_to_hearing);
    tp_flag_set(tp, is_obs_to_jumping_onto);
    tp_flag_set(tp, is_obs_to_jumping_over);
    tp_flag_set(tp, is_obs_to_movement);
    tp_flag_set(tp, is_obs_to_paths);
    tp_flag_set(tp, is_obs_to_spawning);
    tp_flag_set(tp, is_obs_to_teleporting_onto);
    tp_flag_set(tp, is_obs_to_throwing_onto);
    tp_flag_set(tp, is_obs_to_vision);
    tp_flag_set(tp, is_one_per_tile);
    tp_flag_set(tp, is_physics_explosion);
    tp_flag_set(tp, is_physics_temperature);
    tp_flag_set(tp, is_stone);
    tp_flag_set(tp, is_wall_walker_pass_through);
    tp_flag_set(tp, is_wall);
    tp_health_set(tp, "1d200+100");
    tp_is_immune_to_add(tp, THING_EVENT_MELEE_DAMAGE);
    tp_is_immune_to_add(tp, THING_EVENT_WATER_DAMAGE);
    tp_name_a_or_an_set(tp, "a wall");
    tp_name_apostrophize_set(tp, "walls'");
    tp_name_long_set(tp, "wall");
    tp_name_pluralize_set(tp, "walls");
    tp_name_short_set(tp, "wall");
    tp_priority_set(tp, THING_PRIORITY_WALL);
    tp_temperature_damage_at_set(tp, 50); // celsius
    tp_temperature_initial_set(tp, 20);   // celsius
    tp_temperature_melts_at_set(tp, 300); // celsius
    tp_variant_set(tp, variant);
    tp_weight_set(tp, WEIGHT_VVHEAVY); // grams
    tp_z_depth_set(tp, MAP_Z_DEPTH_WALL);
    // end sort marker1 }

    if (variant <= WALL_TILED_VARIANTS) {
      tp_flag_set(tp, is_tiled);
    }

    int tile_width  = TILE_WIDTH;
    int tile_height = TILE_HEIGHT;

    tp_flag_set(tp, is_blit_on_ground);

    if (variant <= WALL_TILED_VARIANTS) {
      auto *tile = tile_find_mand(name + ".IS_JOIN_BL");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL, tile);


      tile = tile_find_mand(name + ".IS_JOIN_BL2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_BLOCK");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BLOCK, tile);


      tile = tile_find_mand(name + ".IS_JOIN_BR");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR, tile);


      tile = tile_find_mand(name + ".IS_JOIN_BR2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_HORIZ");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_HORIZ, tile);


      tile = tile_find_mand(name + ".IS_JOIN_LEFT");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_LEFT, tile);


      tile = tile_find_mand(name + ".IS_JOIN_NODE");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_NODE, tile);


      tile = tile_find_mand(name + ".IS_JOIN_RIGHT");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_RIGHT, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T_1");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_1, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T_2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T_3");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_3, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T180_1");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_1, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T180_2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T180_3");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_3, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T180");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T270_1");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_1, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T270_2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T270_3");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_3, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T270");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T90_1");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_1, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T90_2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T90_3");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_3, tile);


      tile = tile_find_mand(name + ".IS_JOIN_T90");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90, tile);


      tile = tile_find_mand(name + ".IS_JOIN_TL");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL, tile);


      tile = tile_find_mand(name + ".IS_JOIN_TL2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_TOP");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TOP, tile);


      tile = tile_find_mand(name + ".IS_JOIN_BOT");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BOT, tile);


      tile = tile_find_mand(name + ".IS_JOIN_TR");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR, tile);


      tile = tile_find_mand(name + ".IS_JOIN_TR2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_VERT");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_VERT, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X1_180");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_180, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X1_270");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_270, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X1_90");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_90, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X1");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X2_180");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_180, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X2_270");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_270, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X2_90");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_90, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X2");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X3_180");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3_180, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X3");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X4_180");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_180, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X4_270");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_270, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X4_90");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_90, tile);


      tile = tile_find_mand(name + ".IS_JOIN_X4");
      tile_ascii_fg_char_set(tile, L'#');
      tile_ascii_fg_color_set(tile, BLACK);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, THISTLE);
      tile_ascii_bg_color_darken_set(tile, true);
      tile_size_set(tile, tile_width, tile_height);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4, tile);

    } else {
      for (auto i = 1; i <= 62; i++) {
        auto *tile = tile_find_mand(name + "." + std::to_string(i));
        tile_ascii_fg_char_set(tile, L'#');
        tile_ascii_fg_color_set(tile, BLACK);
        tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
        tile_ascii_bg_color_set(tile, THISTLE);
        tile_size_set(tile, tile_width, tile_height);
        tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);

        tp_distance_light_penetration_pixels_set(tp, tile_width / 2);
      }
    }
  }

  return true;
}
