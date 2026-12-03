//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_color_defs.hpp"
#include "my_game_popups.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_random.hpp"
#include "my_string.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <algorithm>
#include <vector>

//
// Who really dunnit?
//
auto thing_get_attacker(Gamep g, Levelsp v, Levelp l, Thingp attacker) -> Thingp
{
  if (attacker == nullptr) {
    return nullptr;
  }

  auto *fired_by = thing_missile_fired_by_get(g, v, l, attacker);
  if (fired_by != nullptr) {
    return fired_by;
  }

  auto *owner = thing_owner(g, v, l, attacker);
  if (owner != nullptr) {
    return owner;
  }

  return attacker;
}

//
// Who really dunnit?
//
auto thing_get_attacker(Gamep g, Levelsp v, Levelp l, ThingEvent &e) -> Thingp
{
  auto *attacker = e.source;

  return thing_get_attacker(g, v, l, attacker);
}

//
// The monster missed
//
static void thing_attack_missed_other(Gamep g, Levelsp v, Levelp l, Thingp attacker, Thingp victim, ThingEvent &e)
{
  TRACE();

  auto at = thing_at(g, v, l, victim);
  game_popup_text_add(g, at.x, at.y, "Misses it!", WHITE);

  //
  // Player can see the infighting message?
  //
  auto *player = thing_player(g);
  if (player != nullptr) {
    auto damage_name = e.special_attack.name;

    std::string by_the_thing;
    auto       *fired_by = thing_missile_fired_by_get(g, v, l, attacker);
    if (fired_by != nullptr) {
      if (fired_by == victim) {
        by_the_thing = "it's " + thing_name_long(g, v, l, attacker);
      } else {
        by_the_thing = thing_name_apostrophize_the(g, v, l, fired_by) + " " + thing_name_long(g, v, l, attacker);
      }
    } else {
      by_the_thing = thing_name_long_the(g, v, l, attacker);
    }

    if (thing_vision_can_see_tile(g, v, l, player, thing_at(g, v, l, victim))) {
      auto victim_the_thing = thing_name_long_the(g, v, l, victim);

      topcon(UI_WARN_FMT_STR "%s misses %s." UI_RESET_FMT, string_capitalize_first(by_the_thing).c_str(), victim_the_thing.c_str());
    }
  }
}

//
// The monster missed
//
static void thing_attack_missed_player(Gamep g, Levelsp v, Levelp l, Thingp attacker, Thingp player, ThingEvent &e)
{
  TRACE();

  auto at = thing_at(g, v, l, player);
  game_popup_text_add(g, at.x, at.y, "Misses you!", WHITE);

  auto damage_name = e.special_attack.name;

  std::string by_the_thing;
  auto       *fired_by = thing_missile_fired_by_get(g, v, l, attacker);
  if (fired_by != nullptr) {
    if (fired_by == player) {
      by_the_thing = "your " + thing_name_long(g, v, l, attacker);
    } else {
      by_the_thing = thing_name_apostrophize_the(g, v, l, fired_by) + " " + thing_name_long(g, v, l, attacker);
    }
  } else {
    by_the_thing = thing_name_long_the(g, v, l, attacker);
  }

  topcon(UI_WARN_FMT_STR "%s misses." UI_RESET_FMT, string_capitalize_first(by_the_thing).c_str());
}

//
// The player missed
//
static void thing_attack_player_missed(Gamep g, Levelsp v, Levelp l, Thingp attacker_player, Thingp it)
{
  TRACE();

  if (thing_is_monst(it)) {
    auto at = thing_at(g, v, l, attacker_player);
    game_popup_text_add(g, at.x, at.y, "You miss", WHITE);
  }

  auto the_thing_name_long = thing_name_long_the(g, v, l, it);
  auto The_thing_name_long = string_capitalize_first(the_thing_name_long);
  auto by_player           = thing_name_long(g, v, l, attacker_player);

  topcon("You miss %s.", the_thing_name_long.c_str());
}

//
// We're trying to attack at this tile. What do we hit first?
//
static auto thing_attack_at_do(Gamep g, Levelsp v, Levelp l, Thingp attacker, Thingp me, ThingEvent *e_in = nullptr) -> bool
{
  TRACE();

  THING_DBG(g, v, l, attacker, "attack it");
  THING_DBG(g, v, l, me, "me");

  auto *source     = attacker;
  auto  event_type = THING_EVENT_MELEE_DAMAGE;

  //
  // Digestion damage
  //
  if (thing_is_engulfed(me)) {
    if (thing_is_able_to_engulf(attacker)) {
      //
      // As we're in the melee path, this can crit too!
      //
      event_type = THING_EVENT_ENGULF_DAMAGE;
    }
  }

  //
  // Default event.
  //
  ThingEvent e {
      .reason     = "melee",    //
      .event_type = event_type, //
      .source     = source,     //
  };

  if (e_in == nullptr) {
    //
    // Careful here, as this does cause a random number generation, so can break tests if
    // you move this.
    //
    e.damage = thing_damage_calculate(g, v, l, source, event_type);
  } else {
    //
    // Already given an event. Do not recalculate damage.
    //
    e = *e_in;
    if (e.source != nullptr) {
      attacker = e.source;
    } else {
      e.source = attacker;
    }
  }

  auto victim_at   = thing_at(g, v, l, me);
  auto attacker_at = thing_at(g, v, l, attacker);

  //
  // Keep track of where we tried to attack
  //
  thing_attacked_at_set(g, v, l, attacker, victim_at);

  //
  // Even if the attack fails, make the monster point at the target
  //
  thing_set_dir_from_target(g, v, l, attacker, victim_at);

  //
  // Check not too many attacks
  //
  if (thing_is_monst(attacker) || thing_is_player(attacker)) {
    //
    // NOTE: door slam attack and anything else I've not thought of, bypasses this
    //
    THING_DBG(g, v, l, attacker, "attack");

    if (thing_attack_count_per_tick_incr(g, v, l, attacker) > tp_attack_count_max_per_tick_get(thing_tp(attacker))) {
      THING_DBG(g, v, l, attacker, "exceeded max attack count (%d vs %d), ignore", //
                thing_attack_count_per_tick(g, v, l, attacker),                    //
                tp_attack_count_max_per_tick_get(thing_tp(attacker)));
      return false;
    }
  }

  //
  // Lunge attack, even if missing
  //
  if (thing_is_engulfed(attacker)) {
    (void) thing_lunge(g, v, l, attacker, victim_at + bpoint(OS_RANDOM_RANGE_INCLUSIVE(-1, 1), OS_RANDOM_RANGE_INCLUSIVE(-1, 1)));
    if (thing_is_player(attacker)) {
      topcon("You struggle to escape!");
    }
  } else {
    (void) thing_lunge(g, v, l, attacker, victim_at);
  }

  //
  // Attack or miss
  //
  // The attack modifier, say +4 has to beat the defence, say 10
  // We roll d20 and add 4 .
  //
  auto def = thing_stat(g, v, l, me, THING_STAT_DEF);

  //
  // Passing the event here allows for crit attacks
  //
  auto is_hit = thing_stat_success(g, v, l, attacker, THING_STAT_ATT, def, e);

  if (thing_is_always_hit(me)) {
    is_hit = true;
  }

  if (! is_hit) {
    if (! thing_on_missing(g, v, l, attacker, me, e)) {
      return false;
    }

    if (thing_is_monst(attacker)) {
      // Misses you
      if (adjacent(attacker_at, victim_at)) {
        if (thing_is_player(me)) {
          thing_attack_missed_player(g, v, l, attacker, me, e);
        } else {
          thing_attack_missed_other(g, v, l, attacker, me, e);
        }
      }
      return false;
    }

    if (thing_is_player(attacker)) {
      // You miss
      thing_attack_player_missed(g, v, l, attacker, me);
      return false;
    }
  }

  //
  // Keep track of who attacked us
  //
  if (thing_is_monst(attacker)) {
    if (thing_is_player(me)) {
      auto *p = thing_player_struct(g);
      if (p != nullptr) {
        p->attacked_by[ tp_id_get(thing_tp(attacker)) ]++;
      }
    }
  }

  THING_DBG(g, v, l, me, "apply damage");
  TRACE_INDENT();

  thing_damage_apply(g, v, l, me, e);

  if (thing_is_dead(me)) {
    if (! thing_on_killing(g, v, l, attacker, me, e)) {
      return false;
    }
  }

  return true;
}

//
// We're trying to attack at this tile. What do we hit first?
//
[[nodiscard]] auto thing_attack_at(Gamep g, Levelsp v, Levelp l, Thingp attacker, const bpoint &attack_at, ThingEvent *e) -> bool
{
  THING_DBG(g, v, l, attacker, "attack at @%d,%d", attack_at.x, attack_at.y);
  TRACE_INDENT();

  auto attacker_at = thing_at(g, v, l, attacker);

  if (attacker_at == attack_at) {
    //
    // Needed for engulfing and door slam attacks
    //
    THING_DBG(g, v, l, attacker, "attack same tile");
  } else if (thing_is_able_to_fire_weapons(attacker)) {
    //
    // Check player or monster is able to fire weapons
    //
    if (thing_is_player(attacker)) {
      //
      // Melee attack?
      //
      if ((e != nullptr) && (e->event_type == THING_EVENT_MELEE_DAMAGE)) {
        THING_DBG(g, v, l, attacker, "player melee attack");

        if (! adjacent(attacker_at, attack_at)) {
          THING_DBG(g, v, l, attacker, "player is not adjacent and cannot melee attack");
          return false;
        }
      } else {
        //
        // If the player cannot fire, make sure they are adjacent
        //
        if (thing_worn_get(g, v, l, attacker, WORN_TYPE_WEAPON) != nullptr) {
          THING_DBG(g, v, l, attacker, "player can fire weapons");
        } else {
          THING_DBG(g, v, l, attacker, "player cannot fire weapons");

          if (! adjacent(attacker_at, attack_at)) {
            THING_DBG(g, v, l, attacker, "player is not adjacent and cannot fire weapons");
            return false;
          }
        }
      }
    } else {
      //
      // Needed for monsters that can fire and do melee.
      //
      THING_DBG(g, v, l, attacker, "not adjacent but can fire weapons");
    }
  } else if (! adjacent(attacker_at, attack_at)) {
    //
    // Melee only monsters needs to be adjacent.
    //
    THING_DBG(g, v, l, attacker, "not adjacent");
    return false;
  } else {
    //
    // Likely melee
    //
    THING_DBG(g, v, l, attacker, "melee attack adjacent tile");
  }

  std::vector< Thingp > cands;

  auto *leader = thing_follower_leader_get(g, v, l, attacker);

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, o, attack_at)
  {
    if (o == attacker) {
      continue;
    }

    if (thing_is_monst(attacker) || ((e != nullptr) && (e->source != nullptr) && thing_is_monst(e->source))) {
      //
      // Attack outside the cult
      //
      if (thing_is_follower(g, v, l, attacker)) {
        if (o == leader) {
          continue;
        }

        auto *o_leader = thing_follower_leader_get(g, v, l, o);
        if (leader == o_leader) {
          continue;
        }

        if (thing_is_player(leader)) {
          if (thing_is_attackable_by_player(leader)) {
            cands.push_back(o);
          }
        } else {
          if (thing_is_attackable_by_monst(leader)) {
            cands.push_back(o);
          }
        }
      } else if (thing_is_attackable_by_monst(o)) {
        cands.push_back(o);
      } else if (thing_is_flesh_eater(attacker) && thing_is_flesh(o)) {
        THING_DBG(g, v, l, o, "add flesh candidate");
        cands.push_back(o);
      }
    } else if (thing_is_player(attacker) || ((e != nullptr) && (e->source != nullptr) && thing_is_player(e->source))) {
      if (thing_is_attackable_by_player(o)) {
        cands.push_back(o);
      }
    } else {
      continue;
    }
  }

  if (cands.empty()) {
    (void) thing_lunge(g, v, l, attacker, attack_at);
    return false;
  }

  //
  // Sort by priority
  //
  std::ranges::sort(cands, [](Thingp a, Thingp b) -> bool { return thing_priority(a) < thing_priority(b); });

  if (compiler_unused) {
    for (auto *cand : cands) {
      THING_DBG(g, v, l, cand, "prio %u", thing_priority(cand));
    }
  }

  for (auto *cand : cands) {
    //
    // Should we ignore this candidate?
    //
    if ((e != nullptr) && (e->event_type == THING_EVENT_MELEE_DAMAGE)) {
      //
      // Don't melee attack dead things
      //
      if (thing_is_dead(cand)) {
        THING_DBG(g, v, l, cand, "ignore dead cand");
        continue;
      }
    } else {
      //
      // But allow beam weapons to hit corpses.
      //
      if (thing_is_dead(cand)) {
        if (! thing_is_blasted_when_dead(cand)) {
          THING_DBG(g, v, l, cand, "ignore dead cand");
          continue;
        }
        THING_DBG(g, v, l, cand, "hit dead cand");
      }
    }

    THING_DBG(g, v, l, attacker, "attack cand");
    if (thing_attack_at_do(g, v, l, attacker, cand, e)) {
      return true;
    }
  }
  return false;
}

[[nodiscard]] auto thing_attack_count_per_tick(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) {
    return 0;
  }

  return ext->_attack_count_per_tick;
}

[[nodiscard]] auto thing_attack_count_per_tick_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) {
    return 0;
  }

  return ext->_attack_count_per_tick = val;
}

[[nodiscard]] auto thing_attack_count_per_tick_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) {
    return 0;
  }

  return ext->_attack_count_per_tick += val;
}

[[nodiscard]] auto thing_attack_count_per_tick_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) {
    return 0;
  }

  if (static_cast< int >(ext->_attack_count_per_tick) - val <= 0) {
    return ext->_attack_count_per_tick = 0;
  }

  return ext->_attack_count_per_tick -= val;
}

[[nodiscard]] auto thing_is_attackable_by_player(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(me), is_attackable_by_player) != 0;
}

[[nodiscard]] auto thing_is_attackable_by_monst(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(me), is_attackable_by_monst) != 0;
}
