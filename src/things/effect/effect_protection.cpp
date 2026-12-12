//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_font.hpp"
#include "../../my_sound.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

[[nodiscard]] auto tp_load_effect_protection() -> bool
{
  TRACE();

  auto *tp   = tp_load("effect_protection"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  tp_flag_set(tp, is_able_to_move_diagonally);
  tp_flag_set(tp, is_able_to_move);
  tp_flag_set(tp, is_animated_can_hflip);
  tp_flag_set(tp, is_animated);
  tp_flag_set(tp, is_blit_centered);
  tp_flag_set(tp, is_blit_shown_in_chasms);
  tp_flag_set(tp, is_effect_protection);
  tp_flag_set(tp, is_effect);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_memory_ext);
  tp_flag_set(tp, is_one_per_tile);
  tp_flag_set(tp, is_removable_on_err);
  tp_flag_set(tp, is_wait_on_dead_anim);
  tp_z_depth_set(tp, MAP_Z_DEPTH_EFFECT);
  // end sort marker1 }

  auto delay = 100;

  for (auto frame = 0; frame < 4; frame++) {
    auto *tile = tile_find_mand(name + std::string(".idle.") + std::to_string(frame));
    tile_delay_ms_set(tile, delay);

    if (frame & 1) {
      tile_ascii_bg_color_set(tile, BLUE);
    } else {
      tile_ascii_bg_color_set(tile, CYAN);
    }
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);

    tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
  }

  return true;
}
