//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_color_defs.hpp"
#include "my_game_defs.hpp"
#include "my_game_popups.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_string.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_tp_inlines.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <string>
#include <utility>
#include <vector>

[[nodiscard]] auto thing_damage_calculate(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType event_type) -> int
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  THING_DBG(g, v, l, me, "damage calculate");
  TRACE_INDENT();

  int final_damage {};
  int new_damage {};
  int initial_damage {};
  int additional_damage {};

  auto *tp = thing_tp(me);

  final_damage   = tp_damage(tp, event_type);
  initial_damage = final_damage;

  //
  // Add on damage modifier from owner if any
  //
  // If this is say a ring, and it has an owner, the damage mod called from
  // the owners perspective should include the stat for both the owner and
  // any carried items, like the ring.
  //
  Thingp from = thing_get_attacker(g, v, l, me);

  if ((from != nullptr) && (from != me)) {
    THING_DBG(g, v, l, from, "this the real attacker:");
    THING_DBG(g, v, l, me, "this is the current attacker:");
    TRACE_INDENT();

    additional_damage = thing_stat_mod(g, v, l, from, THING_STAT_DMG);
    if (additional_damage != 0) {
      new_damage = final_damage + additional_damage;
      if (new_damage != final_damage) {
        THING_DBG(g, v, l, from, "damage: %d->%d (from DMG stat)", final_damage, new_damage);
        final_damage = new_damage;
      }
    }
  }

  additional_damage = thing_stat_mod(g, v, l, me, THING_STAT_DMG);
  if (additional_damage != 0) {
    new_damage = final_damage + additional_damage;
    if (new_damage != final_damage) {
      THING_DBG(g, v, l, me, "damage: %d->%d (from DMG stat)", final_damage, new_damage);
      final_damage = new_damage;
    }
  }

  if (final_damage != initial_damage) {
    THING_DBG(g, v, l, me, "base damage: %d", initial_damage);
    THING_DBG(g, v, l, me, "final damage: %d", final_damage);
  }

  if (thing_is_player(me)) {
    if (g_opt_robot) {
      final_damage *= 10;
    }
  }

  return final_damage;
}

//
// Roll for damage
//
[[nodiscard]] auto tp_damage(Tpp tp, ThingEventType val) -> int
{
  TRACE_DEBUG();
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return 0;
  }

  if (val >= THING_EVENT_ENUM_MAX) {
    tp_err(tp, "bad value in tp for %s, %d", __FUNCTION__, val);
    return 0;
  }

  return tp->damage[ val ].roll();
}

[[nodiscard]] auto tp_damage_max(Tpp tp, ThingEventType event_type) -> int
{
  TRACE();
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return 0;
  }

  if (event_type >= THING_EVENT_ENUM_MAX) {
    tp_err(tp, "bad value in tp for %s, %d", __FUNCTION__, event_type);
    return 0;
  }

  int damage = 0;

  for (const auto &d : tp->special_attacks) {
    auto spec = d.second;
    damage    = std::max(damage, spec.dice.max_roll());
  }

  return std::max(damage, tp->damage[ event_type ].max_roll());
}

[[nodiscard]] static auto tp_damage_max(Tpp tp) -> int
{
  TRACE();

  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return 0;
  }

  int damage = 0;

  FOR_ALL_THING_EVENT(e) { damage = std::max(damage, tp_damage_max(tp, e)); }

  return damage;
}

[[nodiscard]] auto thing_damage_max(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType event_type) -> int
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  return tp_damage_max(thing_tp(me), event_type);
}

//
// What is the most damage this thing can do
//
[[nodiscard]] auto thing_damage_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE();

  int max_damage {};
  int new_damage {};
  int initial_damage {};

  auto *tp = thing_tp(me);
  if (tp == nullptr) [[unlikely]] {
    return 0;
  }

  max_damage     = std::max(max_damage, tp_damage_max(tp));
  initial_damage = max_damage;

  THING_DBG(g, v, l, me, "base damage max: %d", max_damage);
  TRACE_INDENT();

  for (const auto &d : tp->special_attacks) {
    auto val  = d.second;
    auto what = val.what;
    if (! what.empty()) {
      auto *what_tp = tp_find_mand(what);
      if (what_tp != nullptr) {
        new_damage = std::max(max_damage, tp_damage_max(what_tp));
        if (new_damage != max_damage) {
          TP_DBG(what_tp, "damage max: %d->%d (special attack)", max_damage, new_damage);
          max_damage = new_damage;
        }
      }
    }
  }

  FOR_ALL_WORN_TYPES(w)
  {
    auto *weapon = thing_worn_get(g, v, l, me, w);
    if (weapon != nullptr) {
      new_damage = std::max(max_damage, thing_damage_max(g, v, l, weapon));
      if (new_damage != max_damage) {
        THING_DBG(g, v, l, weapon, "damage max: %d->%d (item)", max_damage, new_damage);
        max_damage = new_damage;
      }
    }
  }

  new_damage = max_damage + thing_stat_mod(g, v, l, me, THING_STAT_DMG);
  if (new_damage != max_damage) {
    THING_DBG(g, v, l, me, "damage max: %d->%d (dmg stat)", max_damage, new_damage);
    max_damage = new_damage;
  }

  auto attack_count = tp_attack_count_max_per_tick_get(thing_tp(me));
  if (attack_count != 0) {
    new_damage = max_damage * attack_count;

    if (new_damage != max_damage) {
      THING_DBG(g, v, l, me, "damage max: %d->%d (attack count)", max_damage, new_damage);
      max_damage = new_damage;
    }
  }

  if (max_damage != initial_damage) {
    THING_DBG(g, v, l, me, "final damage max: %d", max_damage);
  }

  return max_damage;
}

[[nodiscard]] auto tp_damage_types(Tpp tp) -> std::vector< ThingEventType >
{
  TRACE();

  std::vector< ThingEventType > out;

  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return out;
  }

  FOR_ALL_THING_EVENT(e)
  {
    if (tp_damage_max(tp, e) != 0) {
      out.push_back(e);
    }
  }

  return out;
}

//
// What damage types can be done?
//
[[nodiscard]] auto thing_damage_types(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::vector< ThingEventType >
{
  TRACE();

  std::vector< ThingEventType > out;

  auto *tp = thing_tp(me);
  if (tp == nullptr) [[unlikely]] {
    return out;
  }

  {
    auto tmp = tp_damage_types(tp);
    out.insert(out.end(), tmp.begin(), tmp.end());
  }

  for (const auto &d : tp->special_attacks) {
    auto val = d.second;

    out.push_back(val.event_type);

    auto what = val.what;
    if (! what.empty()) {
      auto *what_tp = tp_find_mand(what);
      if (what_tp != nullptr) {
        auto tmp = tp_damage_types(what_tp);
        out.insert(out.end(), tmp.begin(), tmp.end());
      }
    }
  }

  FOR_ALL_WORN_TYPES(w)
  {
    auto *weapon = thing_worn_get(g, v, l, me, w);
    if (weapon != nullptr) {
      auto tmp = thing_damage_types(g, v, l, weapon);
      out.insert(out.end(), tmp.begin(), tmp.end());
    }
  }

  return out;
}

//
// The player has been attacked
//
static void thing_damage_to_player(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  auto *it = e.source;

  //
  // Popup for damage
  //
  std::string msg;
  if (e.crit) {
    msg = "CRIT! -" + std::to_string(e.damage);
  } else {
    msg = "-" + std::to_string(e.damage);
  }
  auto at = thing_at(g, v, l, me);
  game_popup_text_add(g, at.x, at.y, msg, RED);

  auto damage_name = e.special_attack.name;

  if (it != nullptr) {
    std::string by_the_thing;
    auto       *fired_by = thing_missile_fired_by_get(g, v, l, it);
    if (fired_by != nullptr) {
      if (fired_by == me) {
        by_the_thing = "your " + thing_name_long(g, v, l, it);
      } else {
        by_the_thing = thing_name_apostrophize_the(g, v, l, fired_by) + " " + thing_name_long(g, v, l, it);
      }
    } else {
      by_the_thing = thing_name_long_the(g, v, l, it);
    }

    switch (e.event_type) {
      case THING_EVENT_THROWN : //
        topcon(UI_WARN_FMT_STR "You are thrown by %s for %d damage!" UI_RESET_FMT, by_the_thing.c_str(), e.damage);
        break;
      case THING_EVENT_SHOVED : //
        topcon(UI_WARN_FMT_STR "You are shoved by %s for %d damage." UI_RESET_FMT, by_the_thing.c_str(), e.damage);
        break;
      case THING_EVENT_CRUSH_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You are crushed by %s for %d damage." UI_RESET_FMT, by_the_thing.c_str(), e.damage);
        break;
      case THING_EVENT_ENGULF_DAMAGE :
        if (e.crit) {
          topcon(UI_WARN_FMT_STR "You suffer %d critted digestive damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
        } else {
          topcon(UI_WARN_FMT_STR "You suffer %d digestive damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
        }
        break;
      case THING_EVENT_SPELL_DAMAGE :  [[fallthrough]];
      case THING_EVENT_THROWN_DAMAGE : [[fallthrough]];
      case THING_EVENT_POISON_DAMAGE : [[fallthrough]];
      case THING_EVENT_MELEE_DAMAGE :
        if (damage_name.empty()) {
          if (e.crit) {
            damage_name = "critted";
          } else {
            damage_name = "hit";
          }
        } else {
          if (e.crit) {
            damage_name = "critted(" + damage_name + ")";
          } else {
            damage_name = "hit(" + damage_name + ")";
          }
        }

        if (thing_attack_count_per_tick(g, v, l, it) > 1) {
          //
          // This is an assumption that only the player is being attacked.
          // We don't have a count per creature. This will be ok most of the time.
          //
          topcon(UI_WARN_FMT_STR "You are %s again by %s for %d damage." UI_RESET_FMT, damage_name.c_str(), by_the_thing.c_str(), e.damage);
        } else {
          topcon(UI_WARN_FMT_STR "You are %s by %s for %d damage." UI_RESET_FMT, damage_name.c_str(), by_the_thing.c_str(), e.damage);
        }
        break;
      case THING_EVENT_WATER_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You suffer %d water damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
        break;
      case THING_EVENT_EXPLOSION_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You suffer %d concussive damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
        break;
      case THING_EVENT_GAS_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You choke in %s for %d damage." UI_RESET_FMT, by_the_thing.c_str(), e.damage);
        break;
      case THING_EVENT_ENERGY_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You suffer %d blast damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
        break;
      case THING_EVENT_FIRE_DAMAGE :
        if (e.temperature_damage) {
          if (e.nested_damage) {
            if (thing_is_lava(it)) {
              topcon(UI_WARN_FMT_STR "You suffer additional %d damage from bathing in lava!" UI_RESET_FMT, e.damage);
            } else if (thing_is_fire(it)) {
              topcon(UI_WARN_FMT_STR "You suffer additional %d damage standing in the flames!" UI_RESET_FMT, e.damage);
            } else if (thing_is_water_shallow(it) || thing_is_water_deep(it)) {
              topcon(UI_WARN_FMT_STR "You suffer additional %d damage from the boiling water." UI_RESET_FMT, e.damage);
            } else if (thing_is_steam(it)) {
              topcon(UI_WARN_FMT_STR "You suffer additional %d damage from the scalding steam." UI_RESET_FMT, e.damage);
            } else {
              topcon(UI_WARN_FMT_STR "You suffer additional %d fire damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
            }
          } else {
            if (thing_is_lava(it)) {
              topcon(UI_WARN_FMT_STR "You suffer %d damage from wading in lava!" UI_RESET_FMT, e.damage);
            } else if (thing_is_fire(it)) {
              topcon(UI_WARN_FMT_STR "You suffer %d damage from standing in the flames!" UI_RESET_FMT, e.damage);
            } else if (thing_is_water_shallow(it) || thing_is_water_deep(it)) {
              topcon(UI_WARN_FMT_STR "You suffer %d damage from the boiling water." UI_RESET_FMT, e.damage);
            } else if (thing_is_steam(it)) {
              topcon(UI_WARN_FMT_STR "You suffer %d damage from the scalding steam." UI_RESET_FMT, e.damage);
            } else {
              topcon(UI_WARN_FMT_STR "You suffer %d fire damage from %s." UI_RESET_FMT, e.damage, by_the_thing.c_str());
            }
          }
        } else {
          if (thing_is_lava(it)) {
            topcon(UI_WARN_FMT_STR "You suffer %d damage in lava!" UI_RESET_FMT, e.damage);
          } else if (thing_is_fire(it)) {
            topcon(UI_WARN_FMT_STR "You suffer %d damage in fire!" UI_RESET_FMT, e.damage);
          } else if (thing_is_water_shallow(it) || thing_is_water_deep(it)) {
            topcon(UI_WARN_FMT_STR "You suffer %d damage in boiling water!" UI_RESET_FMT, e.damage);
          } else if (thing_is_steam(it)) {
            topcon(UI_WARN_FMT_STR "You suffer %d damage in scalding steam!" UI_RESET_FMT, e.damage);
          } else {
            topcon(UI_WARN_FMT_STR "You suffer %d fire damage from %s!" UI_RESET_FMT, e.damage, by_the_thing.c_str());
          }
        }
        break;
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_EATEN :            [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_OPEN :             [[fallthrough]];
      case THING_EVENT_GAME_OVER :        [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_FALL :             [[fallthrough]];
      case THING_EVENT_CARRIED :          [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED :   [[fallthrough]];
      case THING_EVENT_MELT :             [[fallthrough]];
      case THING_EVENT_USER_INITIATED :   [[fallthrough]];
      case THING_EVENT_SPAWNED :          [[fallthrough]];
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
        break;
    }
  } else {
    switch (e.event_type) {
      case THING_EVENT_THROWN : //
        topcon(UI_WARN_FMT_STR "You took %d thrown damage!" UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_FALL : //
        topcon(UI_WARN_FMT_STR "You took %d fall damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_SHOVED : //
        topcon(UI_WARN_FMT_STR "You took %d shove damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_CRUSH_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d crush damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_ENGULF_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d digestion damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_POISON_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d poison damage." UI_RESET_FMT, e.damage);
        topcon(UI_WARN_FMT_STR "You are being poisoned." UI_RESET_FMT);
        break;
      case THING_EVENT_SPELL_DAMAGE :  [[fallthrough]];
      case THING_EVENT_THROWN_DAMAGE : [[fallthrough]];
      case THING_EVENT_MELEE_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d melee damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_WATER_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d water damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_GAS_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d choking damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_EXPLOSION_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d explosion damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_ENERGY_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d blinding damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_FIRE_DAMAGE : //
        topcon(UI_WARN_FMT_STR "You took %d burning damage." UI_RESET_FMT, e.damage);
        break;
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_OPEN :             [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_EATEN :            [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_GAME_OVER :        [[fallthrough]];
      case THING_EVENT_CARRIED :          [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED :   [[fallthrough]];
      case THING_EVENT_MELT :             [[fallthrough]];
      case THING_EVENT_USER_INITIATED :   [[fallthrough]];
      case THING_EVENT_SPAWNED :          [[fallthrough]];
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
    }
  }
}

//
// The player has attacked
//
static void thing_damage_by_player(Gamep g, Levelsp v, Levelp l, Thingp it, ThingEvent &e)
{
  TRACE();

  auto *player = e.source;

  //
  // Popup for damage to monsters
  //
  if (thing_is_attackable_by_player(it) && ! thing_is_dead(it) && ! thing_is_corpse(it)) {
    std::string msg;
    if (e.crit) {
      msg = "CRIT! -" + std::to_string(e.damage);
    } else {
      msg = "-" + std::to_string(e.damage);
    }
    auto at = thing_at(g, v, l, it);
    game_popup_text_add(g, at.x, at.y, msg, WHITE);
  }

  if ((player != nullptr) && thing_is_loggable(it)) {
    auto the_thing_name_long = thing_name_long_the(g, v, l, it);
    auto The_thing_name_long = string_capitalize_first(the_thing_name_long);
    auto by_player           = thing_name_long(g, v, l, player);

    switch (e.event_type) {
      case THING_EVENT_THROWN : //
        topcon("You throw %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_SHOVED : //
        topcon("You shove %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_CRUSH_DAMAGE : //
        topcon("%s is crushed by %s.", The_thing_name_long.c_str(), by_player.c_str());
        break;
      case THING_EVENT_THROWN_DAMAGE : //
        topcon("You target and hit %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_ENGULF_DAMAGE : //
        topcon("You digest %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_POISON_DAMAGE : //
        topcon("You poison %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_SPELL_DAMAGE :
      case THING_EVENT_MELEE_DAMAGE :
        if (e.crit) {
          topcon("You crit %s.", the_thing_name_long.c_str());
        } else {
          topcon("You hit %s.", the_thing_name_long.c_str());
        }
        break;
      case THING_EVENT_WATER_DAMAGE : //
        topcon("%s suffers water damage from %s.", The_thing_name_long.c_str(), by_player.c_str());
        break;
      case THING_EVENT_GAS_DAMAGE : //
        topcon("You gas %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_EXPLOSION_DAMAGE : //
        topcon("You blast %s.", the_thing_name_long.c_str());
        break;
      case THING_EVENT_ENERGY_DAMAGE : //
        if (thing_is_monst(it)) {
          topcon("You dazzle %s.", the_thing_name_long.c_str());
        } else {
          topcon("You blast %s.", the_thing_name_long.c_str());
        }
        break;
      case THING_EVENT_FIRE_DAMAGE : //
        if (thing_is_burning(player)) {
          //
          // The player is burning.
          //
          auto n = thing_name_long_the(g, v, l, it, TEXT_EXCLUDE_BURNING | TEXT_INCLUDE_OWNER);

          if (thing_is_burning(it)) {
            topcon(UI_IMPORTANT_FMT_STR "Your burning body burns %s." UI_RESET_FMT, n.c_str());
          } else {
            topcon(UI_IMPORTANT_FMT_STR "Your burning body sets fire to %s." UI_RESET_FMT, n.c_str());
          }
        } else {
          //
          // The player is not burning.
          //
          auto n = thing_name_long_the(g, v, l, it, TEXT_EXCLUDE_BURNING);
          topcon(UI_IMPORTANT_FMT_STR "You burn %s." UI_RESET_FMT, n.c_str());
        }
        break;
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_OPEN :             [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_EATEN :            [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_FALL :             [[fallthrough]];
      case THING_EVENT_GAME_OVER :        [[fallthrough]];
      case THING_EVENT_CARRIED :          [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED :   [[fallthrough]];
      case THING_EVENT_MELT :             [[fallthrough]];
      case THING_EVENT_USER_INITIATED :   [[fallthrough]];
      case THING_EVENT_SPAWNED :          [[fallthrough]];
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
        break;
    }
  }
}

//
// Something has attacked
//
static void thing_damage_by_other(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  if (thing_is_dead(me) || thing_is_corpse(me)) {
    return;
  }

  if (! thing_on_same_level_as_player(g, v, me)) {
    return;
  }

  auto at = thing_at(g, v, l, me);

  if (! thing_vision_can_see_tile(g, v, l, player, at)) {
    return;
  }

  //
  // Popup for damage to monsters
  //
  {
    std::string msg;
    if (e.crit) {
      msg = "CRIT! -" + std::to_string(e.damage);
    } else {
      msg = "-" + std::to_string(e.damage);
    }
    game_popup_text_add(g, at.x, at.y, msg, WHITE);
  }

  auto the_thing = string_capitalize_first(thing_name_long_the(g, v, l, me));

  std::string by_attacker;
  if (e.source != nullptr) {
    auto *fired_by = thing_missile_fired_by_get(g, v, l, e.source);
    if (fired_by != nullptr) {
      by_attacker = thing_name_apostrophize_the(g, v, l, fired_by) + " " + thing_name_long(g, v, l, e.source);
    } else {
      by_attacker = thing_name_long_the(g, v, l, e.source);
    }

    switch (e.event_type) {
      case THING_EVENT_THROWN : //
        topcon("%s is thrown by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_SHOVED : //
        topcon("%s is knocked over by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_CRUSH_DAMAGE : //
        topcon("%s is crushed by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_ENGULF_DAMAGE : //
        topcon("%s is engulfed by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_POISON_DAMAGE : //
        topcon("%s is poisoned.", the_thing.c_str());
        break;
      case THING_EVENT_THROWN_DAMAGE : [[fallthrough]];
      case THING_EVENT_SPELL_DAMAGE :  [[fallthrough]];
      case THING_EVENT_MELEE_DAMAGE : //
        topcon("%s is hit by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_WATER_DAMAGE : //
        topcon("%s is hit with water damage from %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_GAS_DAMAGE : //
        topcon("%s is choking from %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_EXPLOSION_DAMAGE : //
        topcon("%s is hit with blast damage from %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_FIRE_DAMAGE : //
        topcon("%s is burnt by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_ENERGY_DAMAGE : //
        topcon("%s is blasted by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_EATEN : //
        topcon("%s is eaten by %s.", the_thing.c_str(), by_attacker.c_str());
        break;
      case THING_EVENT_CARRIED :          [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED :   break;
      case THING_EVENT_OPEN :             [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_GAME_OVER :        [[fallthrough]];
      case THING_EVENT_FALL :             [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_MELT :             [[fallthrough]];
      case THING_EVENT_USER_INITIATED :   [[fallthrough]];
      case THING_EVENT_SPAWNED :          [[fallthrough]];
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
        break;
    }
  } else {
    switch (e.event_type) {
      case THING_EVENT_THROWN : //
        topcon("%s is thrown.", the_thing.c_str());
        break;
      case THING_EVENT_SHOVED : //
        topcon("%s is knocked over.", the_thing.c_str());
        break;
      case THING_EVENT_CRUSH_DAMAGE : //
        topcon("%s is crushed.", the_thing.c_str());
        break;
      case THING_EVENT_ENGULF_DAMAGE : //
        topcon("%s is engulfed.", the_thing.c_str());
        break;
      case THING_EVENT_POISON_DAMAGE : //
        topcon("%s is poisoned.", the_thing.c_str());
        break;
      case THING_EVENT_THROWN_DAMAGE : [[fallthrough]];
      case THING_EVENT_SPELL_DAMAGE :  [[fallthrough]];
      case THING_EVENT_MELEE_DAMAGE : //
        topcon("%s is hit.", the_thing.c_str());
        break;
      case THING_EVENT_WATER_DAMAGE : //
        topcon("%s is damaged by water.", the_thing.c_str());
        break;
      case THING_EVENT_GAS_DAMAGE : //
        topcon("%s is gassed.", the_thing.c_str());
        break;
      case THING_EVENT_EXPLOSION_DAMAGE : //
        topcon("%s is blasted.", the_thing.c_str());
        break;
      case THING_EVENT_FIRE_DAMAGE : //
        topcon("%s is burning.", the_thing.c_str());
        break;
      case THING_EVENT_ENERGY_DAMAGE : //
        topcon("%s is blasted.", the_thing.c_str());
        break;
      case THING_EVENT_EATEN : //
        topcon("%s is being eaten.", the_thing.c_str());
        break;
      case THING_EVENT_CARRIED :          [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED :   break;
      case THING_EVENT_OPEN :             [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_GAME_OVER :        [[fallthrough]];
      case THING_EVENT_FALL :             [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_MELT :             [[fallthrough]];
      case THING_EVENT_USER_INITIATED :   [[fallthrough]];
      case THING_EVENT_SPAWNED :          break;
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
        break;
    }
  }
}

//
// Do not apply too much for one event
//
static void thing_damage_cap_for_this_event(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  const auto h = thing_health_max(g, v, l, me);

  //
  // Limit the damage that can occur this event.
  //
  auto max_damage_this_time = h / 4;
  max_damage_this_time      = std::max(max_damage_this_time, 1);

  if (e.damage > max_damage_this_time) {
    auto old_d = e.damage;
    e.damage   = max_damage_this_time;
    THING_DBG(g, v, l, me, "%s: limit damage %d->%d", to_string(g, v, l, e).c_str(), old_d, e.damage);
  }
}

//
// Do not apply too much damage per tick
//
static void thing_damage_cap_for_this_tick(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  const auto h = thing_health_max(g, v, l, me);

  //
  // Limit the total damage that can occur per tick.
  //
  auto max_damage_per_tick = h / 3;
  max_damage_per_tick      = std::max(max_damage_per_tick, 1);

  auto d_total = thing_damage_this_tick_incr(g, v, l, me, e.damage);
  if (d_total > max_damage_per_tick) {
    auto old_d = e.damage;
    e.damage -= d_total - max_damage_per_tick;
    e.damage = std::max(e.damage, 0);
    THING_DBG(g, v, l, me, "%s: limit per tick damage %d->%d", to_string(g, v, l, e).c_str(), old_d, e.damage);
  }
}

//
// Do not apply too much damage per tick
//
static void thing_damage_cap(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  if (! thing_is_damage_capped(me)) {
    return;
  }

  thing_damage_cap_for_this_event(g, v, l, me, e);
  thing_damage_cap_for_this_tick(g, v, l, me, e);
}

//
// Apply a damage type to a thing
//
void thing_damage_apply(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  THING_DBG(g, v, l, me, "apply damage to me: %s", to_string(g, v, l, e).c_str());
  TRACE_INDENT();

  auto *tp = thing_tp(me);

  Thingp player   = thing_player(g);
  Thingp attacker = nullptr;
  Thingp target   = me;
  if (e.source != nullptr) {
    attacker = thing_get_attacker(g, v, l, e.source);
    if (attacker == nullptr) {
      attacker = e.source;
    }
  }

  if (e.source != nullptr) {
    THING_DBG(g, v, l, e.source, "current attacker");
    if (attacker != nullptr) {
      THING_DBG(g, v, l, attacker, "real attacker");
    }
  }

  //
  // Indestructible?
  //
  if (thing_is_indestructible(me)) {
    THING_DBG(g, v, l, me, "%s: no damage as indestructible", to_string(g, v, l, e).c_str());
    return;
  }

  //
  // Already dead?
  //
  if (thing_is_dead(me)) {
    THING_DBG(g, v, l, me, "%s: no damage as already dead", to_string(g, v, l, e).c_str());
    if (thing_is_blasted_when_dead(me) || thing_is_obs_when_dead(me)) {
      thing_is_hit_set(g, v, l, me, THING_HIT_FLASH_ANIM_MS);
    }

    if (! thing_is_blasted_when_dead(me)) {
      return;
    }
  }

  //
  // Immune to this attack?
  //
  if (thing_is_immune_to(g, v, l, me, e.event_type)) {
    THING_DBG(g, v, l, me, "%s: no damage as immune", to_string(g, v, l, e).c_str());
    if (thing_is_player(me)) {
      if ((e.source != nullptr) && (player == thing_owner(g, v, l, e.source))) {
        //
        // Quiet messages from your own burning items
        //
      } else if ((e.source != nullptr) && thing_is_lava(e.source)) {
        //
        // Lava does fire damage, but looks odd saying "from the fire'
        //
        topcon(UI_GOOD_FMT_STR "You are immune to the lava and take no damage." UI_RESET_FMT);
      } else {
        topcon(UI_GOOD_FMT_STR "You are immune to the %s and take no damage." UI_RESET_FMT, ThingEventType_to_string(e.event_type).c_str());
      }
    }
    THING_DBG(g, v, l, me, "%s: attack blocked, no damage due to immune", to_string(g, v, l, e).c_str());
    return;
  }

  //
  // Prone and resistant at the same time?
  //
  if (thing_is_prone_to(g, v, l, me, e.event_type) && thing_is_resistant_to(g, v, l, me, e.event_type)) {
    if ((e.source != nullptr) && (player == thing_owner(g, v, l, e.source))) {
      //
      // Quiet messages from your own burning items
      //
    } else if ((e.source != nullptr) && thing_is_lava(e.source)) {
      //
      // Lava does fire damage, but looks odd saying "from the fire'
      //
      topcon(UI_GOOD_FMT_STR "You are resistant to the lava and take no damage." UI_RESET_FMT);
    } else {
      topcon(UI_GOOD_FMT_STR "You are resistant to the %s and take no damage." UI_RESET_FMT, ThingEventType_to_string(e.event_type).c_str());
    }
    THING_DBG(g, v, l, me, "%s: attack blocked, no damage due to prone and resistant", to_string(g, v, l, e).c_str());
    return;
  }

  //
  // Prone to this attack?
  //
  if (thing_is_prone_to(g, v, l, me, e.event_type)) {
    e.damage *= 2;
    THING_DBG(g, v, l, me, "%s: double damage as prone", to_string(g, v, l, e).c_str());

    if (thing_is_player(me)) {
      topcon(UI_GOOD_FMT_STR "You take double damage from the %s." UI_RESET_FMT, ThingEventType_to_string(e.event_type).c_str());
    }
  }

  //
  // Resistant to this attack?
  //
  if (thing_is_resistant_to(g, v, l, me, e.event_type)) {
    e.damage /= 2;
    THING_DBG(g, v, l, me, "%s: half damage as resistant", to_string(g, v, l, e).c_str());

    if (e.damage <= 0) {
      if (thing_is_player(me)) {
        if ((e.source != nullptr) && (player == thing_owner(g, v, l, e.source))) {
          //
          // Quiet messages from your own burning items
          //
        } else {
          topcon(UI_GOOD_FMT_STR "You take no damage from the %s." UI_RESET_FMT, ThingEventType_to_string(e.event_type).c_str());
        }
      }
      THING_DBG(g, v, l, me, "%s: attack blocked, no damage due to resistant", to_string(g, v, l, e).c_str());
      return;
    }

    if (thing_is_player(me)) {
      topcon(UI_GOOD_FMT_STR "You take half damage from the %s." UI_RESET_FMT, ThingEventType_to_string(e.event_type).c_str());
    }
  }

  //
  // Who attacked?
  //
  if (e.source != nullptr) {
    //
    // Thing callback for the current attacker
    //
    THING_DBG(g, v, l, e.source, "call current attacker hooks:");
    TRACE_INDENT();
    if (! thing_on_attacking(g, v, l, e.source, target, e)) {
      THING_DBG(g, v, l, me, "%s: attack blocked", to_string(g, v, l, e).c_str());
      return;
    }

    //
    // Call the hooks for the original attacker
    //
    if (attacker != nullptr) {
      THING_DBG(g, v, l, attacker, "call real attacker hooks:");
      TRACE_INDENT();

      FOR_ALL_HOOKS(g, v, l, attacker, buff)
      { //
        (void) thing_on_attacking(g, v, l, buff, target, e);
      }

      FOR_ALL_ACTIVE_ITEMS(g, v, l, attacker, item)
      { //
        (void) thing_on_attacking(g, v, l, item, target, e);
      }
    }
  }

  //
  // Critical attack?
  //
  if (e.crit) {
    e.damage *= 2;
  }

  //
  // Limit damage?
  //
  thing_damage_cap(g, v, l, me, e);

  //
  // No damage?
  //
  if (e.damage <= 0) {
    THING_DBG(g, v, l, me, "%s: no damage to apply", to_string(g, v, l, e).c_str());
    if ((attacker != nullptr) && thing_is_player(attacker)) {
      topcon("You do no %s damage!", ThingEventType_to_string(e.event_type).c_str());
    }
    return;
  }

  //
  // Allow buffs to reduce damage
  //
  FOR_ALL_HOOKS(g, v, l, me, hook)
  { //
    (void) thing_on_damage(g, v, l, hook, e);
  }

  //
  // Allow rings to reduce damage
  //
  FOR_ALL_ACTIVE_ITEMS(g, v, l, me, item)
  { //
    (void) thing_on_damage(g, v, l, item, e);
  }

  if (e.damage <= 0) {
    THING_DBG(g, v, l, me, "%s: no damage to apply due to buffs", to_string(g, v, l, e).c_str());
    return;
  }

  //
  // Per thing callback
  //
  if (! thing_on_damage(g, v, l, me, e)) {
    THING_DBG(g, v, l, me, "%s: no damage due to callback", to_string(g, v, l, e).c_str());
    return;
  }

  //
  // Log the reason for attack?
  //
  THING_DBG(g, v, l, me, "%s: apply damage", to_string(g, v, l, e).c_str());
  TRACE_INDENT();

  //
  // Change the health
  //
  if (thing_health_decr(g, v, l, me, e.damage) <= 0) {
    //
    // Fatal damage
    //
    switch (e.event_type) {
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_ENERGY_DAMAGE :    [[fallthrough]];
      case THING_EVENT_EXPLOSION_DAMAGE : [[fallthrough]];
      case THING_EVENT_GAS_DAMAGE :       [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_EATEN :            [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_FALL :             [[fallthrough]];
      case THING_EVENT_THROWN :           [[fallthrough]];
      case THING_EVENT_SHOVED :           [[fallthrough]];
      case THING_EVENT_CRUSH_DAMAGE :     [[fallthrough]];
      case THING_EVENT_THROWN_DAMAGE :    [[fallthrough]];
      case THING_EVENT_ENGULF_DAMAGE :    [[fallthrough]];
      case THING_EVENT_POISON_DAMAGE :    [[fallthrough]];
      case THING_EVENT_SPELL_DAMAGE :     [[fallthrough]];
      case THING_EVENT_MELEE_DAMAGE :     break;
      case THING_EVENT_FIRE_DAMAGE :
        {
          auto temp_burn = tp_temperature_burns_at_get(tp);
          if ((temp_burn != 0) && (thing_temperature(me) > temp_burn)) {
            if (level_is_water_deep_bool(g, v, l, thing_at(g, v, l, me))) {
              //
              // No steam
              //
            } else if (level_is_water_shallow_bool(g, v, l, thing_at(g, v, l, me))) {
              if (! level_is_steam_bool(g, v, l, thing_at(g, v, l, me))) {
                THING_DBG(g, v, l, me, "spawn steam over water due to fire damage");
                TRACE_INDENT();
                (void) thing_spawn(g, v, l, tp_first(is_steam), me);
              }
            }

            thing_is_burning_set(g, v, l, me);
          }

          auto temp_melt = tp_temperature_melts_at_get(tp);
          if ((temp_melt != 0) && (thing_temperature(me) > temp_melt)) {
            thing_melt(g, v, l, me);
          }

          if (! level_is_fire_bool(g, v, l, thing_at(g, v, l, me))) {
            if (level_is_flammable_bool(g, v, l, thing_at(g, v, l, me))) {
              THING_DBG(g, v, l, me, "spawn flames as tile is flammable");
              TRACE_INDENT();
              (void) thing_spawn(g, v, l, tp_first(is_fire_normal), me);
            } else if (thing_is_combustible(me)) {
              THING_DBG(g, v, l, me, "spawn flames as thing is combustible");
              TRACE_INDENT();
              (void) thing_spawn(g, v, l, tp_first(is_fire_normal), me);
            }
          }
        }
        break;
      case THING_EVENT_WATER_DAMAGE :
        {
          if (! level_is_steam_bool(g, v, l, thing_at(g, v, l, me))) {
            THING_DBG(g, v, l, me, "spawn steam due to water damage");
            TRACE_INDENT();
            (void) thing_spawn(g, v, l, tp_first(is_steam), me);
          }
        }
        break;
      case THING_EVENT_OPEN :           [[fallthrough]];
      case THING_EVENT_CARRIED :        [[fallthrough]];
      case THING_EVENT_GAME_OVER :      [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED : [[fallthrough]];
      case THING_EVENT_MELT :           [[fallthrough]];
      case THING_EVENT_USER_INITIATED : [[fallthrough]];
      case THING_EVENT_SPAWNED :        [[fallthrough]];
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
        break;
    }

    THING_DBG(g, v, l, me, "dead due to damage");
    TRACE_INDENT();

    thing_dead(g, v, l, me, e);
  } else {
    //
    // Non fatal damage
    //
    if (thing_is_player(me)) {
      thing_damage_to_player(g, v, l, me, e);
    } else if ((attacker != nullptr) && thing_is_player(attacker)) {
      thing_damage_by_player(g, v, l, me, e);
    } else if (thing_is_monst(me)) {
      thing_damage_by_other(g, v, l, me, e);
    }

    //
    // Damage type specifics
    //
    switch (e.event_type) {
      case THING_EVENT_FIRE_DAMAGE :
        //
        // Needed to allow things like projectiles to heat targets
        //
        if (e.source != nullptr) {
          if (! l->is_handling_temperature_changes) {
            l->is_handling_temperature_changes = true;
            level_thing_pair_temperature_handle(g, v, l, me, e.source, e);
            l->is_handling_temperature_changes = false;
          }
        }
        break;
      case THING_EVENT_NONE :             [[fallthrough]];
      case THING_EVENT_FINI :             [[fallthrough]];
      case THING_EVENT_USED :             [[fallthrough]];
      case THING_EVENT_EATEN :            [[fallthrough]];
      case THING_EVENT_LEVITATED :        [[fallthrough]];
      case THING_EVENT_LIFESPAN_EXPIRED : [[fallthrough]];
      case THING_EVENT_FALL :             [[fallthrough]];
      case THING_EVENT_THROWN :           [[fallthrough]];
      case THING_EVENT_SHOVED :           [[fallthrough]];
      case THING_EVENT_CRUSH_DAMAGE :     [[fallthrough]];
      case THING_EVENT_THROWN_DAMAGE :    [[fallthrough]];
      case THING_EVENT_ENGULF_DAMAGE :    [[fallthrough]];
      case THING_EVENT_POISON_DAMAGE :    [[fallthrough]];
      case THING_EVENT_SPELL_DAMAGE :     [[fallthrough]];
      case THING_EVENT_MELEE_DAMAGE :     [[fallthrough]];
      case THING_EVENT_ENERGY_DAMAGE :    [[fallthrough]];
      case THING_EVENT_WATER_DAMAGE :     [[fallthrough]];
      case THING_EVENT_EXPLOSION_DAMAGE : [[fallthrough]];
      case THING_EVENT_GAS_DAMAGE :       [[fallthrough]];
      case THING_EVENT_OPEN :             [[fallthrough]];
      case THING_EVENT_CARRIED :          [[fallthrough]];
      case THING_EVENT_GAME_OVER :        [[fallthrough]];
      case THING_EVENT_CARRIED_MERGED :   [[fallthrough]];
      case THING_EVENT_MELT :             [[fallthrough]];
      case THING_EVENT_SPAWNED :          [[fallthrough]];
      case THING_EVENT_USER_INITIATED :   break;
      case THING_EVENT_ENUM_MAX : //
        ERR("unexpected event: %s", ThingEventType_to_string(e.event_type).c_str());
        break;
    }
  }

  //
  // Flash the thing red
  //
  thing_is_hit_set(g, v, l, me, THING_HIT_FLASH_ANIM_MS);

  THING_DBG(g, v, l, me, "post damage");
}

[[nodiscard]] auto thing_damage_this_tick(Thingp t) -> int
{
  TRACE_DEBUG();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }
  return t->_damage_this_tick;
}

[[nodiscard]] auto thing_damage_this_tick_set(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> int
{
  TRACE_DEBUG();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }

  if (std::cmp_greater(val, std::numeric_limits< decltype(t->_damage_this_tick) >::max())) {
    thing_err(g, v, l, t, "value overflow: %d", val);
    return 0;
  }

  return t->_damage_this_tick = (uint8_t) (val);
}

[[nodiscard]] auto thing_damage_this_tick_incr(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> int
{
  TRACE_DEBUG();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }

  //
  // The accumulator is small, so saturate rather than wrap. A wrapped total would look smaller than the
  // per tick damage cap and so allow far more damage than intended.
  //
  const int max_val = std::numeric_limits< decltype(t->_damage_this_tick) >::max();
  const int total   = std::clamp((int) (t->_damage_this_tick) + val, 0, max_val);

  return t->_damage_this_tick = static_cast< decltype(t->_damage_this_tick) >(total);
}

[[nodiscard]] auto thing_damage_this_tick_decr(Gamep g, Levelsp v, Levelp l, Thingp t, int val) -> int
{
  TRACE_DEBUG();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return 0;
  }

  if ((int) (t->_damage_this_tick) - val <= 0) {
    return t->_damage_this_tick = 0;
  }

  return (t->_damage_this_tick = (uint8_t) (t->_damage_this_tick - val));
}

[[nodiscard]] auto thing_is_damage_capped(Thingp t) -> bool
{
  TRACE_DEBUG();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(t), is_damage_capped) != 0;
}
