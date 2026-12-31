//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_font.hpp"
#include "../../my_level_inlines.hpp"
#include "../../my_main.hpp"
#include "../../my_random.hpp"
#include "../../my_sound.hpp"
#include "../../my_sprintf.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_ui.hpp"
#include "my_spell_common.hpp"

static const std::string tp_spell_watery_grave_upgrade_1_increase_radius = "increase radius and range";

static auto tp_spell_watery_grave_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return                                                                                         //
      UI_INFO1_FMT_STR "Summon deep water to cast your enemies into!\n"                          //
      UI_INFO2_FMT_STR "This spell will summon deep water on all viable floor tiles in range.\n" //
      UI_INFO1_FMT_STR "Upgrades are as follows:\n"                                              //
      UI_INFO1_FMT_STR "- Radius and range:\n"                                                   //
      UI_INFO2_FMT_STR "  One extra tile radius per upgrade.\n";                                 //
}

static bool tp_spell_watery_grave_on_cast_request(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user, ThingEvent &e)
{
  TRACE();

  return tp_spell_common_on_cast_request(g, v, l, spell, user, e);
}

static bool tp_spell_watery_grave_on_cast_per_tile(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user, bpoint p, ThingEvent &e)
{
  TRACE();

  (void) thing_spawn(g, v, l, tp_first(is_effect_white_explosion), p);

  if (level_is_obs_to_spawning(g, v, l, p)) {
    if (level_is_lava(g, v, l, p)) {
      //
      // Make an exception for lava, so we can create obsidian
      //
    } else {
      //
      // Block spawning
      //
      return true;
    }
  }

  if (level_is_critical_to_dungeon_design_bool(g, v, l, p)) {
    return true;
  }

  if (level_is_dirt_bool(g, v, l, p) || //
      level_is_floor_bool(g, v, l, p)) {
    (void) thing_spawn(g, v, l, tp_find_random(g, v, l, is_water_shallow), p);
    (void) thing_spawn(g, v, l, tp_find_random(g, v, l, is_water_deep), p);
  }

  return true;
}

static bool tp_spell_watery_grave_on_cast_do(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user, ThingEvent &e)
{
  TRACE();

  return tp_spell_common_on_cast_do(g, v, l, spell, user, e, tp_spell_watery_grave_on_cast_per_tile);
}

static auto tp_spell_watery_grave_on_upgrade_possible(Gamep g, Levelsp v, Levelp l, Thingp me, TpSpellUpgrade u) -> bool
{
  TRACE();

  bool upgradeable = false;

  if (u.name == tp_spell_watery_grave_upgrade_1_increase_radius) {
    upgradeable = (thing_spell_radius(g, v, l, me) < thing_spell_radius_max(g, v, l, me));
    upgradeable |= (thing_spell_range(g, v, l, me) < thing_spell_range_max(g, v, l, me));
  }

  return upgradeable;
}

static auto tp_spell_watery_grave_on_upgrade_do(Gamep g, Levelsp v, Levelp l, Thingp me, TpSpellUpgrade u) -> bool
{
  TRACE();

  if (u.name == tp_spell_watery_grave_upgrade_1_increase_radius) {
    THING_DBG(g, v, l, me, "upgrade radius");
    TRACE_INDENT();
    (void) thing_spell_radius_incr(g, v, l, me);
    (void) thing_spell_range_incr(g, v, l, me);
    return true;
  }

  return false;
}

[[nodiscard]] auto tp_load_spell_watery_grave() -> bool
{
  TRACE();

  auto *tp   = tp_load("spell_watery_grave"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  thing_detail_set(tp, tp_spell_watery_grave_get);
  thing_on_cast_do_set(tp, tp_spell_watery_grave_on_cast_do);
  thing_on_cast_request_set(tp, tp_spell_watery_grave_on_cast_request);
  thing_on_upgrade_do_set(tp, tp_spell_watery_grave_on_upgrade_do);
  thing_on_upgrade_possible_set(tp, tp_spell_watery_grave_on_upgrade_possible);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_memory_ext);
  tp_flag_set(tp, is_spell);
  tp_name_long_set(tp, "watery grave");
  tp_spell_cost_set(tp, 1);
  tp_spell_mana_cost_set(tp, 5);
  tp_spell_radius_max_set(tp, 6);
  tp_spell_radius_set(tp, 2);
  tp_spell_range_max_set(tp, 12);
  tp_spell_range_set(tp, 8);
  tp_stat_set(tp, THING_STAT_ARCANA_BIO, "11");
  // end sort marker1 }

  tp_spell_upgrade_add(tp,
                       TpSpellUpgrade {
                           .type = "1", //
                           .name = tp_spell_watery_grave_upgrade_1_increase_radius,
                       });
  tp_spell_option_add(tp,
                      TpSpellOption {
                          .type = "1", //
                          .name = spell_option_targeted,
                      });
  tp_spell_option_add(tp,
                      TpSpellOption {
                          .type = "2", //
                          .name = spell_option_radial,
                      });
  tp_spell_option_add(tp,
                      TpSpellOption {
                          .type = "3", //
                          .name = spell_option_radial_excluding_player_tile,
                      });

  auto *tile = tile_find_mand("icon_" + name);
  tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);

  tile_ascii_bg_color_set(tile, BLUE);
  tile_ascii_bg_char_set(tile, FONT_CHAR_BLOCK);
  tile_ascii_fg_color_set(tile, WHITE);
  tile_ascii_fg_char_set(tile, L'?');

  tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);

  return true;
}
