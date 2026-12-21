//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_random.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

[[nodiscard]] auto tp_load_floor() -> bool
{
  TRACE();

  for (auto variant = 1; variant <= FLOOR_VARIANTS; variant++) {
    std::string const name = "floor" + std::to_string(variant);
    auto             *tp   = tp_load(name);
    // begin sort marker1 {
    tp_flag_set(tp, is_able_to_fall);
    tp_flag_set(tp, is_blit_centered);
    tp_flag_set(tp, is_blit_if_has_seen);
    tp_flag_set(tp, is_blit_shown_in_chasms);
    tp_flag_set(tp, is_dead_on_falling);
    tp_flag_set(tp, is_floor);
    tp_flag_set(tp, is_one_per_tile);
    tp_variant_set(tp, variant);
    tp_weight_set(tp, WEIGHT_VVHEAVY); // grams
    tp_z_depth_set(tp, MAP_Z_DEPTH_FLOOR);
    // end sort marker1 }

    for (auto i = 1; i <= 16; i++) {
      auto *tile = tile_find_mand(name + "." + std::to_string(i));
      tile_size_set(tile, TILE_WIDTH, TILE_HEIGHT);
      tile_ascii_fg_char_set(tile, FONT_CHAR_DOT);

      color col    = WHITE;
      auto  darken = OS_RANDOM_RANGE(0, 150);
      if (col.r > darken) {
        col.r = static_cast< uint8_t >(col.r - darken);
      }
      if (col.g > darken) {
        col.g = static_cast< uint8_t >(col.g - darken);
      }
      if (col.b > darken) {
        col.b = static_cast< uint8_t >(col.b - darken);
      }

      tile_ascii_fg_color_set(tile, col);
      tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
      tile_ascii_bg_color_set(tile, BLACK);
      tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
    }
  }

  return true;
}
