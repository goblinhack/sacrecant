//
// Copyright goblinhack@gmail.com
//

#include "../../../my_callstack.hpp"
#include "../../../my_color_defs.hpp"
#include "../../../my_font.hpp"
#include "../../../my_level.hpp"
#include "../../../my_thing.hpp"
#include "../../../my_thing_callbacks.hpp"
#include "../../../my_tile.hpp"
#include "../../../my_tp.hpp"
#include "../../../my_tps.hpp"
#include "../../../my_types.hpp"

static auto tp_cursor_path_display_get_tile_info(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null) -> Tilep
{
  TRACE();

  //
  // Default tile
  //
  Tilep tile = tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_NOPATH, 0);

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return tile;
  }

  //
  // Not seen this tile?
  //
  if (! level_has_seen(g, v, l, p)) {
    return tile;
  }

  if (level_is_cursor_path_warning_bool(g, v, l, p, player)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_WARNING, 0);
  }

  if (level_is_cursor_path_hazard_bool(g, v, l, p, player)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_HAZARD, 0);
  }

  tile = tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_NORMAL, 0);

  return tile;
}

[[nodiscard]] auto tp_load_cursor_path() -> bool
{
  auto *tp   = tp_load("cursor_path"); // keep as string for scripts
  auto  name = tp_name(tp);
  // begin sort marker1 {
  thing_display_get_tile_info_set(tp, tp_cursor_path_display_get_tile_info);
  tp_flag_set(tp, is_blit_on_ground);
  tp_flag_set(tp, is_blit_shown_in_overlay);
  tp_flag_set(tp, is_cursor_path);
  tp_flag_set(tp, is_internal);
  // end sort marker1 }

  auto *tile = tile_find_mand("cursor_path.nopath");
  {
    color c = GRAY20;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_NOPATH, tile);
  }

  {
    tile    = tile_find_mand("cursor_path.normal");
    color c = GRAY70;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_NORMAL, tile);
  }

  {
    tile    = tile_find_mand("cursor_path.warning");
    color c = ORANGE;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_WARNING, tile);
  }

  {
    tile    = tile_find_mand("cursor_path.hazard");
    color c = RED;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_HAZARD, tile);
  }

  return true;
}
