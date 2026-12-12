//
// Copyright goblinhack@gmail.com
//

#include "../../../my_callstack.hpp"
#include "../../../my_color_defs.hpp"
#include "../../../my_font.hpp"
#include "../../../my_tile.hpp"
#include "../../../my_tp.hpp"
#include "../../../my_tps.hpp"
#include "../../../my_types.hpp"
#include "../../../my_ui.hpp"

[[nodiscard]] auto tp_load_level_closed() -> bool
{
  TRACE();

  auto *tp   = tp_load("level_closed"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  tp_flag_set(tp, is_animated_sync_first);
  tp_flag_set(tp, is_animated);
  tp_flag_set(tp, is_blit_on_ground);
  tp_flag_set(tp, is_internal);
  tp_flag_set(tp, is_level_closed_icon);
  tp_z_depth_set(tp, MAP_Z_DEPTH_OBJ);
  // end sort marker1 }

  for (auto frame = 0; frame < 2; frame++) {
    const auto delay = 500; /* ms */
    auto      *tile  = tile_find_mand(name + std::string(".") + std::to_string(frame));
    tile_delay_ms_set(tile, delay);

    tile_ascii_bg_color_set(tile, GRAY50);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, FONT_CHAR_OMEGA);

    tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
  }

  for (auto frame = 0; frame < 2; frame++) {
    const auto delay = 500; /* ms */
    auto      *tile  = tile_find_mand(name + std::string(".over.") + std::to_string(frame));
    tile_delay_ms_set(tile, delay);

    tile_ascii_bg_color_set(tile, GRAY50);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_fg_color_set(tile, WHITE);
    tile_ascii_fg_char_set(tile, FONT_CHAR_OMEGA);

    tp_tiles_push_back(tp, THING_ANIM_TYPE_MOUSE_OVER, tile);
  }

  return true;
}
