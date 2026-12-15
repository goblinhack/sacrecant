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

static auto tp_rock_description_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return "bedrock, without the bed";
}

static void tp_rock_melt(Gamep g, Levelsp v, Levelp l, Thingp me)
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

[[nodiscard]] auto tp_load_rock() -> bool
{
  TRACE();

  for (auto variant = 1; variant <= 1; variant++) {
    std::string const name = "rock" + std::to_string(variant);
    auto             *tp   = tp_load(name);
    // begin sort marker1 {
    thing_description_set(tp, tp_rock_description_get);
    thing_on_melt_set(tp, tp_rock_melt);
    tp_distance_light_penetration_pixels_set(tp, TILE_WIDTH);
    tp_flag_set(tp, is_blit_centered);
    tp_flag_set(tp, is_blit_if_has_seen);
    tp_flag_set(tp, is_blit_obscures);
    tp_flag_set(tp, is_blit_shown_in_chasms);
    tp_flag_set(tp, is_collision_square);
    tp_flag_set(tp, is_described_cursor);
    tp_flag_set(tp, is_loggable);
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
    tp_flag_set(tp, is_rock);
    tp_flag_set(tp, is_stone);
    tp_flag_set(tp, is_tiled);
    tp_flag_set(tp, is_wall_walker_pass_through);
    tp_health_set(tp, "1d200+200");
    tp_is_immune_to_add(tp, THING_EVENT_MELEE_DAMAGE);
    tp_is_immune_to_add(tp, THING_EVENT_WATER_DAMAGE);
    tp_name_a_or_an_set(tp, "a rock");
    tp_name_apostrophize_set(tp, "rocks'");
    tp_name_long_set(tp, "rock");
    tp_name_pluralize_set(tp, "rocks");
    tp_name_short_set(tp, "rock");
    tp_priority_set(tp, THING_PRIORITY_WALL);
    tp_temperature_damage_at_set(tp, 50); // celsius
    tp_temperature_initial_set(tp, 20);   // celsius
    tp_temperature_melts_at_set(tp, 250); // celsius
    tp_variant_set(tp, variant);
    tp_weight_set(tp, WEIGHT_VVVHEAVY); // grams
    tp_z_depth_set(tp, MAP_Z_DEPTH_WALL);
    // end sort marker1 }

    auto *tile = tile_find_mand(name + ".IS_JOIN_BL");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BL2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BLOCK");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BLOCK, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BR");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BR2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_HORIZ");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_HORIZ, tile);

    tile = tile_find_mand(name + ".IS_JOIN_LEFT");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_LEFT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_NODE");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_NODE, tile);

    tile = tile_find_mand(name + ".IS_JOIN_RIGHT");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_RIGHT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T_1");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T_2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T_3");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180_1");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180_2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180_3");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270_1");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270_2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270_3");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90_1");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90_2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90_3");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TL");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TL2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TOP");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TOP, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BOT");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BOT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TR");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TR2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_VERT");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_VERT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1_180");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1_270");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1_90");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2_180");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2_270");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2_90");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X3_180");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X3");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4_180");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4_270");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4_90");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4");
    tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
    tile_ascii_fg_char_set(tile, L'#');
    tile_ascii_fg_color_set(tile, TAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BROWN);
    tile_ascii_bg_color_darken_set(tile, true);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4, tile);
  }

  return true;
}
