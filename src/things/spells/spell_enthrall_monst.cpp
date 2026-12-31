//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_level_inlines.hpp"
#include "../../my_main.hpp"
#include "../../my_sound.hpp"
#include "../../my_sprintf.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_ui.hpp"
#include "my_spell_common.hpp"

static const std::string tp_spell_enthrall_monst_upgrade_1_increase_radius = "increase radius and range";

static auto tp_spell_enthrall_monst_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return                                                                                                  //
      UI_INFO1_FMT_STR "Create your own army of compliant and enthralled minions with this dark spell.\n" //
      UI_INFO1_FMT_STR "Upgrades are as follows:\n"                                                       //
      UI_INFO1_FMT_STR "- Radius and range:\n"                                                            //
      UI_INFO2_FMT_STR "  One extra tile radius per upgrade.\n";                                          //
}

static bool tp_spell_enthrall_monst_on_cast_request(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user, ThingEvent &e)
{
  TRACE();

  return tp_spell_common_on_cast_request(g, v, l, spell, user, e);
}

static bool tp_spell_enthrall_monst_on_cast_per_tile(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp attacker, const bpoint &p, ThingEvent &e)
{
  TRACE();

  (void) thing_spawn(g, v, l, tp_first(is_effect_white_explosion), p);

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, victim, p)
  {
    if (victim == attacker) {
      continue;
    }

    if (thing_is_dead(victim)) {
      continue;
    }

    if (thing_is_player(victim)) {
      continue;
    }

    if (! thing_is_monst(victim)) {
      continue;
    }

    if (thing_is_boss(victim)) {
      continue;
    }

    if (thing_is_enthralled(victim)) {
      continue;
    }

    if (! thing_is_able_to_be_buffed(victim)) {
      continue;
    }

    auto *leader = thing_follower_leader_get(g, v, l, victim);
    if (leader == attacker) {
      continue;
    }

    if (thing_leader_follower_count_get(g, v, l, attacker) >= thing_follower_count_max(g, v, l, attacker)) {
      auto the_thing = thing_name_long_the(g, v, l, victim);
      topcon(UI_WARN_FMT_STR "You fail to enthrall the %s. Your puny mind is over-stretched!" UI_RESET_FMT, the_thing.c_str());
      continue;
    }

    //
    // Does the attack succeed?
    //
    auto def     = thing_stat(g, v, l, victim, THING_STAT_PSI);
    auto success = thing_stat_success(g, v, l, attacker, THING_STAT_PSI, def, e);
    if (! success) {
      auto the_thing = thing_name_long_the(g, v, l, victim);
      topcon(UI_WARN_FMT_STR "You fail to enthrall the %s. It resists your mind!" UI_RESET_FMT, the_thing.c_str());
      continue;
    }

    if (! thing_leader_adopt(g, v, l, attacker, victim)) {
      continue;
    }

    if (! thing_hook_add(g, v, l, victim, tp_find_mand("debuff_enthrall"))) {
      //
      // Failed to fully enthrall
      //
      (void) thing_follower_detach_me_from_leader(g, v, l, victim);

      if (thing_is_player(attacker)) {
        auto the_thing = thing_name_long_the(g, v, l, victim);
        topcon(UI_WARN_FMT_STR "You fail to enthrall the %s." UI_RESET_FMT, the_thing.c_str());
      }
      continue;
    }

    if (thing_is_player(attacker)) {
      auto the_thing = thing_name_long_the(g, v, l, victim);
      topcon(UI_GOOD_FMT_STR "You enthrall the %s." UI_RESET_FMT, the_thing.c_str());
    }
  }

  return true;
}

static bool tp_spell_enthrall_monst_on_cast_do(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user, ThingEvent &e)
{
  TRACE();

  auto old_count = thing_leader_follower_count_get(g, v, l, user);

  auto out = tp_spell_common_on_cast_do(g, v, l, spell, user, e, tp_spell_enthrall_monst_on_cast_per_tile);

  auto new_count = thing_leader_follower_count_get(g, v, l, user);

  if (thing_is_player(user)) {
    if (old_count == new_count) {
      topcon(UI_GOOD_FMT_STR "You fail to enthrall anything!" UI_RESET_FMT);
      thing_sound_play(g, v, l, user, "error");
    }
  } else {
    topcon(UI_GOOD_FMT_STR "You feel powerful!" UI_RESET_FMT);
    thing_sound_play(g, v, l, user, "bonus");
  }

  return out;
}

static auto tp_spell_enthrall_monst_on_upgrade_possible(Gamep g, Levelsp v, Levelp l, Thingp me, TpSpellUpgrade u) -> bool
{
  TRACE();

  bool upgradeable = false;

  if (u.name == tp_spell_enthrall_monst_upgrade_1_increase_radius) {
    upgradeable = (thing_spell_radius(g, v, l, me) < thing_spell_radius_max(g, v, l, me));
    upgradeable |= (thing_spell_range(g, v, l, me) < thing_spell_range_max(g, v, l, me));
  }

  return upgradeable;
}

static auto tp_spell_enthrall_monst_on_upgrade_do(Gamep g, Levelsp v, Levelp l, Thingp me, TpSpellUpgrade u) -> bool
{
  TRACE();

  if (u.name == tp_spell_enthrall_monst_upgrade_1_increase_radius) {
    THING_DBG(g, v, l, me, "upgrade radius");
    TRACE_INDENT();
    (void) thing_spell_radius_incr(g, v, l, me);
    (void) thing_spell_range_incr(g, v, l, me);
    return true;
  }

  return false;
}

[[nodiscard]] auto tp_load_spell_enthrall_monst() -> bool
{
  TRACE();

  auto *tp   = tp_load("spell_enthrall_monst"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  thing_detail_set(tp, tp_spell_enthrall_monst_get);
  thing_on_cast_do_set(tp, tp_spell_enthrall_monst_on_cast_do);
  thing_on_cast_request_set(tp, tp_spell_enthrall_monst_on_cast_request);
  thing_on_upgrade_do_set(tp, tp_spell_enthrall_monst_on_upgrade_do);
  thing_on_upgrade_possible_set(tp, tp_spell_enthrall_monst_on_upgrade_possible);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_memory_ext);
  tp_flag_set(tp, is_spell);
  tp_name_long_set(tp, "enthrall monst");
  tp_spell_cost_set(tp, 4);
  tp_spell_mana_cost_set(tp, 20);
  tp_spell_radius_max_set(tp, 6);
  tp_spell_radius_set(tp, 2);
  tp_spell_range_max_set(tp, 12);
  tp_spell_range_set(tp, 8);
  tp_stat_set(tp, THING_STAT_ARCANA_NECRO, "11");
  // end sort marker1 }

  tp_spell_upgrade_add(tp,
                       TpSpellUpgrade {
                           .type = "1", //
                           .name = tp_spell_enthrall_monst_upgrade_1_increase_radius,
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

  auto *tile = tile_find_mand("icon_" + name);
  tile_size_set(tile, OUTLINE_TILE_WIDTH, OUTLINE_TILE_HEIGHT);
  tp_tiles_push_back(tp, THING_ANIM_TYPE_IDLE, tile);

  return true;
}
