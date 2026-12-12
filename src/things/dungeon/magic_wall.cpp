//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_level_inlines.hpp"
#include "../../my_main.hpp"
#include "../../my_sound.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

static void tp_magic_wall_group_destroy(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  std::vector< Thingp > group;
  auto                  group_id = me->group_id;

  FOR_ALL_GROUP_THINGS_ON_LEVEL(g, v, l, o, group_id)
  {
    group.push_back(o);
    thing_group_member_leave(g, v, l, o);
  }

  for (auto o : group) {
    thing_dead(g, v, l, o, e);
  }
}

static void tp_magic_wall_on_death(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  if (! me->group_id) {
    return;
  }

  auto *player = thing_player(g);
  if (player != nullptr) {
    auto player_at = thing_at(g, v, l, player);
    if (thing_on_same_level_as_player(g, v, me)) {
      if (thing_vision_can_see_tile(g, v, l, player, player_at)) {
        topcon(UI_WARN_FMT_STR "The magic wall opens!" UI_RESET_FMT);
      } else {
        topcon("You hear a magic wall open!");
      }

      thing_sound_play(g, v, l, me, "bell");
    } else {
      topcon("You hear a very distant magic_wall collapse!");
    }
  }

  tp_magic_wall_group_destroy(g, v, l, me, e);
}

[[nodiscard]] auto tp_load_magic_wall() -> bool
{
  TRACE();

  for (auto variant = 1; variant <= TRANSPARENT_WALL_VARIANTS; variant++) {
    std::string const name = "magic_wall" + std::to_string(variant);
    auto             *tp   = tp_load(name);
    // begin sort marker1 {
    thing_on_death_set(tp, tp_magic_wall_on_death);
    tp_flag_set(tp, is_blit_centered);
    tp_flag_set(tp, is_blit_if_has_seen);
    tp_flag_set(tp, is_blit_obscures);
    tp_flag_set(tp, is_blit_shown_in_chasms);
    tp_flag_set(tp, is_blit_shown_in_overlay);
    tp_flag_set(tp, is_collision_square);
    tp_flag_set(tp, is_described_cursor);
    tp_flag_set(tp, is_grouped_thing);
    tp_flag_set(tp, is_magic_wall);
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
    tp_flag_set(tp, is_one_per_tile);
    tp_flag_set(tp, is_stone);
    tp_flag_set(tp, is_tiled);
    tp_health_set(tp, "100");
    tp_name_a_or_an_set(tp, "a magic wall");
    tp_name_apostrophize_set(tp, "magic walls'");
    tp_name_long_set(tp, "magic wall");
    tp_name_pluralize_set(tp, "magic walls");
    tp_name_short_set(tp, "magic wall");
    tp_priority_set(tp, THING_PRIORITY_WALL);
    tp_variant_set(tp, variant);
    tp_weight_set(tp, WEIGHT_VVHEAVY); // grams
    tp_z_depth_set(tp, MAP_Z_DEPTH_MAGIC_WALL);
    // end sort marker1 }

    auto tile_width  = 20;
    auto tile_height = 20;

    color c = CYAN;
    c.a     = 200;

    auto *tile = tile_find_mand(name + ".IS_JOIN_BL");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BL2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BL2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BLOCK");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BLOCK, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BR");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BR2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BR2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_HORIZ");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_HORIZ, tile);

    tile = tile_find_mand(name + ".IS_JOIN_LEFT");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_LEFT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_NODE");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_NODE, tile);

    tile = tile_find_mand(name + ".IS_JOIN_RIGHT");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_RIGHT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T_1");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T_2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T_3");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180_1");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180_2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180_3");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T180");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270_1");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270_2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270_3");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T270");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90_1");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90_2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90_3");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90_3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_T90");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_T90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TL");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TL2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TL2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TOP");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TOP, tile);

    tile = tile_find_mand(name + ".IS_JOIN_BOT");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_BOT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TR");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR, tile);

    tile = tile_find_mand(name + ".IS_JOIN_TR2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_TR2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_VERT");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_VERT, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1_180");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1_270");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1_90");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1_90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X1");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X1, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2_180");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2_270");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2_90");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2_90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X2");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X2, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X3_180");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X3");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X3, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4_180");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_180, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4_270");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_270, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4_90");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4_90, tile);

    tile = tile_find_mand(name + ".IS_JOIN_X4");
    tile_size_set(tile, tile_width, tile_height);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tile_ascii_bg_color_change_set(tile, true);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, L'*');
    tp_tiles_push_back(tp, THING_ANIM_TYPE_JOIN_X4, tile);
  }

  return true;
}
