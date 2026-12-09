//
// Copyright goblinhack@gmail.com
//

#include "../../../my_callstack.hpp"
#include "../../../my_font.hpp"
#include "../../../my_level.hpp"
#include "../../../my_main.hpp"
#include "../../../my_thing.hpp"
#include "../../../my_thing_callbacks.hpp"
#include "../../../my_thing_inlines.hpp"
#include "../../../my_tile.hpp"
#include "../../../my_tp.hpp"
#include "../../../my_tps.hpp"
#include "../../../my_types.hpp"

static auto tp_cursor_at_display_get_tile_info(Gamep g, Levelsp v, Levelp l, const bpoint &p, Tpp tp, Thingp t_maybe_null) -> Tilep
{
  TRACE();

  //
  // Default tile
  //
  Tilep tile = tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_NOPATH, 0);

  if (level_is_level_select(g, v, l)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_NORMAL, 0);
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return tile;
  }

  //
  // Targeting?
  //
  if (game_state(g) == STATE_CHOOSE_THROW_TARGET) {
    if (distance(p, thing_at(g, v, l, player)) > thing_distance_throw(g, v, l, player)) {
      //
      // Too far
      //
      return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_TARGET_OUT_OF_RANGE, 0);
    }

    if (! thing_vision_can_see_tile(g, v, l, player, p)) {
      //
      // Can't see this tile
      //
      return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_TARGET_CANNOT_SEE, 0);
    }
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_TARGET, 0);
  }

  //
  // Spell targeting
  //
  if (game_state(g) == STATE_CHOOSE_SPELL_TARGET) {
    auto e = game_spell_tmp_while_targeting_get(g);
    if (e) {
      auto spell = e->spell_info.spell;
      if (spell) {
        if (distance(p, thing_at(g, v, l, player)) > thing_spell_range(g, v, l, spell)) {
          //
          // Too far
          //
          return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_TARGET_OUT_OF_RANGE, 0);
        }

        if (! thing_vision_can_see_tile(g, v, l, player, p)) {
          //
          // Can't see this tile
          //
          return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_TARGET_CANNOT_SEE, 0);
        }

        return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_TARGET, 0);
      }
    }
  }

  //
  // Not seen this tile?
  //
  if (! level_has_seen(g, v, l, p)) {
    return tile;
  }

  //
  // Non zero cursor path, change the cursor to a positive color
  //
  auto *ext = thing_ext_struct(g, v, player);
  if (ext == nullptr) {
    return tile;
  }

  if (level_is_cursor_path_warning_bool(g, v, l, p, player)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_WARNING, 0);
  }

  if (level_is_cursor_path_hazard_bool(g, v, l, p, player)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_HAZARD, 0);
  }

  //
  // If we have a path, show the cursor highlighted
  //
  if ((level_cursor_path_size(g) != 0) || (thing_move_path_size(g, v, l, player) != 0)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_NORMAL, 0);
  }

  //
  // No path yet, hovering on player
  //
  if (p == thing_at(g, v, l, player)) {
    return tp_tiles_get(tp, THING_ANIM_TYPE_CURSOR_NORMAL, 0);
  }

  return tile;
}

[[nodiscard]] auto tp_load_cursor_at() -> bool
{
  auto *tp   = tp_load("cursor_at"); // keep as string for scripts
  auto  name = tp_name(tp);
  // begin sort marker1 {
  thing_display_get_tile_info_set(tp, tp_cursor_at_display_get_tile_info);
  tp_flag_set(tp, is_blit_on_ground);
  tp_flag_set(tp, is_blit_shown_in_overlay);
  tp_flag_set(tp, is_cursor);
  tp_flag_set(tp, is_internal);
  // end sort marker1 }

  auto *tile = tile_find_mand("cursor_at.nopath");
  {
    color c = GRAY;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_NOPATH, tile);
  }

  {
    tile    = tile_find_mand("cursor_at.normal");
    color c = GREEN;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_NORMAL, tile);
  }

  {
    tile    = tile_find_mand("cursor_at.warning");
    color c = ORANGE;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_WARNING, tile);
  }

  {
    tile    = tile_find_mand("cursor_at.hazard");
    color c = RED;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_HAZARD, tile);
  }

  {
    tile    = tile_find_mand("cursor_at.target");
    color c = GREEN;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_TARGET, tile);
  }

  {
    tile    = tile_find_mand("cursor_at.target_cannot_see");
    color c = GRAY;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_TARGET_CANNOT_SEE, tile);
  }

  {
    tile    = tile_find_mand("cursor_at.target_out_of_range");
    color c = RED;
    c.a     = 200;
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, c);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_CURSOR_TARGET_OUT_OF_RANGE, tile);
  }

  return true;
}
