//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

static auto tp_obsidian_description_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return "smooth obsidian";
}

[[nodiscard]] auto tp_load_obsidian() -> bool
{
  TRACE();

  auto *tp   = tp_load("obsidian"); // keep as string for scripts
  auto  name = tp_name(tp);
  // begin sort marker1 {
  thing_description_set(tp, tp_obsidian_description_get);
  tp_flag_set(tp, is_able_to_fall);
  tp_flag_set(tp, is_blit_centered);
  tp_flag_set(tp, is_blit_if_has_seen);
  tp_flag_set(tp, is_blit_shown_in_chasms);
  tp_flag_set(tp, is_dead_on_falling);
  tp_flag_set(tp, is_described_cursor);
  tp_flag_set(tp, is_flat);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_obsidian);
  tp_flag_set(tp, is_one_per_tile);
  tp_flag_set(tp, is_physics_water);
  tp_flag_set(tp, is_tick_end_delay);
  tp_flag_set(tp, is_tiled);
  tp_is_immune_to_add(tp, THING_EVENT_FIRE_DAMAGE);
  tp_is_immune_to_add(tp, THING_EVENT_MELEE_DAMAGE);
  tp_is_immune_to_add(tp, THING_EVENT_WATER_DAMAGE);
  tp_name_a_or_an_set(tp, "obsidian");
  tp_name_apostrophize_set(tp, "obsidians'");
  tp_name_long_set(tp, "obsidian");
  tp_name_pluralize_set(tp, "obsidian");
  tp_name_short_set(tp, "obsidian");
  tp_weight_set(tp, WEIGHT_VVVHEAVY); // grams
  tp_z_depth_set(tp, MAP_Z_DEPTH_LIQUID2);
  // end sort marker1 }

  auto delay = 1200;

  auto *tile = tile_find_mand(name + ".IS_JOIN_BL");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL, tile);

  tile = tile_find_mand(name + ".IS_JOIN_BL2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_BLOCK");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, RED);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, WHITE);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BLOCK, tile);

  tile = tile_find_mand(name + ".IS_JOIN_BR");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR, tile);

  tile = tile_find_mand(name + ".IS_JOIN_BR2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_HORIZ");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_HORIZ, tile);

  tile = tile_find_mand(name + ".IS_JOIN_LEFT");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_LEFT, tile);

  tile = tile_find_mand(name + ".IS_JOIN_NODE");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_NODE, tile);

  tile = tile_find_mand(name + ".IS_JOIN_RIGHT");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_RIGHT, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T_1");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_1, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T_2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T_3");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_3, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T180_1");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_1, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T180_2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T180_3");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_3, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T180");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T270_1");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_1, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T270_2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T270_3");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_3, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T270");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T90_1");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_1, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T90_2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T90_3");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_3, tile);

  tile = tile_find_mand(name + ".IS_JOIN_T90");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90, tile);

  tile = tile_find_mand(name + ".IS_JOIN_TL");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL, tile);

  tile = tile_find_mand(name + ".IS_JOIN_TL2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_TOP");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TOP, tile);

  tile = tile_find_mand(name + ".IS_JOIN_BOT");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BOT, tile);

  tile = tile_find_mand(name + ".IS_JOIN_TR");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR, tile);

  tile = tile_find_mand(name + ".IS_JOIN_TR2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_VERT");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_VERT, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X1_180");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_180, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X1_270");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_270, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X1_90");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_90, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X1");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X2_180");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_180, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X2_270");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_270, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X2_90");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_90, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X2");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X3_180");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3_180, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X3");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X4_180");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_180, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X4_270");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_270, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X4_90");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_90, tile);

  tile = tile_find_mand(name + ".IS_JOIN_X4");
  tile_delay_ms_set(tile, delay);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_bg_color_set(tile, GRAY10);
  tile_ascii_bg_color_change_set(tile, true);
  tile_ascii_fg_color_set(tile, GRAY40);
  tile_ascii_fg_char_set(tile, L'0');
  tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4, tile);

  return true;
}
