//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_dice_rolls.hpp"
#include "../../my_game_popups.hpp"
#include "../../my_level.hpp"
#include "../../my_main.hpp"
#include "../../my_music.hpp"
#include "../../my_random.hpp"
#include "../../my_sound.hpp"
#include "../../my_thing.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tile.hpp"
#include "../../my_font.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_ui.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"
#include "my_player.hpp"

void tp_player1_on_spawned(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent *e_maybe_null)
{
  TRACE();
  THING_DBG(g, v, l, me, "player spawned");

  if (g_opt_tests) {
    return;
  }

  //
  // Look ahead to the sacrifices we're going to add
  //
  for (auto chosen_sac : game_chosen_sacrifice_get(g)) {
    if (tp_is_weaponless_on_spawn(chosen_sac)) {
      return;
    }
  }

  const std::initializer_list< std::string > items = {
      "wand_fire", //
                   // "pot_prot",  //
                   // "staff_fire", //
  };

  if (! thing_carry(g, v, l, me, items)) {
    thing_err(g, v, l, me, "failed to carry");
  }

  if (compiler_unused) {
    (void) thing_hook_add(g, v, l, me, tp_find_mand("sac_wooden_leg"));
    (void) thing_hook_add(g, v, l, me, tp_find_mand("sac_wall_walker"));
  }
}

auto tp_player1_detail_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return                                                                                     //
      UI_INFO1_FMT_STR "The choice for the sacrecant that doesn't like to sacrifice much!\n" //
      UI_INFO2_FMT_STR "This sacrecant has generous health and no stat penalties.\n"         //
      UI_INFO3_FMT_STR "It really depends on how you define 'generous'...\n";                //
}

[[nodiscard]] auto tp_load_player1() -> bool
{
  auto *tp   = tp_load("player1"); // keep as string for scripts
  auto  name = tp_name(tp);

  tp_load_player_common(tp);

  //
  // The tests are tailored to work on the common player
  //
  if (! g_opt_tests) {
    // begin sort marker1 {
    thing_detail_set(tp, tp_player1_detail_get);
    thing_on_spawned_set(tp, tp_player1_on_spawned);
    tp_difficulty_set(tp, THING_DIFFICULTY_EASY_1);
    tp_health_set(tp, "250");
    tp_mana_set(tp, 100);
    tp_name_long_set(tp, "cowardly wizard");
    tp_sac_points_set(tp, 5);
    tp_stat_set(tp, THING_STAT_ATT, "10");
    tp_stat_set(tp, THING_STAT_DEF, "10");
    tp_stat_set(tp, THING_STAT_PSI, "10");
    // end sort marker1 }
  }

  auto delay = 1000;

  for (auto frame = 0; frame < 2; frame++) {
    auto *tile = tile_find_mand(name + std::string(".idle.") + std::to_string(frame));
    tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
    tile_delay_ms_set(tile, delay);
    tile_ascii_fg_char_set(tile, L'@');
    tile_ascii_fg_color_set(tile, CYAN);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BLACK);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);
  }

  for (auto frame = 0; frame < 1; frame++) {
    auto *tile = tile_find_mand(name + std::string(".dead.") + std::to_string(frame));
    tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
    tile_delay_ms_set(tile, delay);
    tile_ascii_fg_char_set(tile, L'@');
    tile_ascii_fg_color_set(tile, RED);
    tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
    tile_ascii_bg_color_set(tile, BLACK);
    tp_tiles_push_back(tp, THING_ANIM_TYPE_DEAD, tile);
  }

  return true;
}
