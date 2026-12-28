//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_color_defs.hpp"
#include "my_dice_rolls.hpp"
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
#include <cmath>
#include <cstdint>
#include <string>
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

  //
  // Player can see the infighting message?
  //
  auto *player = thing_player(g);
  if (player != nullptr) {
    if (thing_vision_can_see_tile(g, v, l, player, thing_at(g, v, l, victim))) {
      auto damage_name = e.special_attack.name;

      std::string by_the_thing;
      auto       *fired_by = thing_missile_fired_by_get(g, v, l, attacker);
      if (fired_by != nullptr) {
        if (fired_by == victim) {
          by_the_thing = "its " + thing_name_long(g, v, l, attacker);
        } else {
          by_the_thing = thing_name_apostrophize_the(g, v, l, fired_by) + " " + thing_name_long(g, v, l, attacker);
        }
      } else {
        by_the_thing = thing_name_long_the(g, v, l, attacker);
      }

      game_popup_text_add(g, at.x, at.y, "Misses it!", WHITE);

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
[[nodiscard]] auto thing_attack_thing(Gamep g, Levelsp v, Levelp l, Thingp attacker, Thingp victim, ThingEvent *e_in) -> bool
{
  TRACE();

  THING_DBG(g, v, l, attacker, "attacker");
  TRACE_INDENT();
  THING_DBG(g, v, l, victim, "victim");
  TRACE_INDENT();

  auto *source     = attacker;
  auto  event_type = THING_EVENT_MELEE_DAMAGE;

  //
  // Digestion damage
  //
  if (thing_is_engulfed(victim)) {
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

  auto victim_at   = thing_at(g, v, l, victim);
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
    THING_DBG(g, v, l, attacker, "check attack count");
    TRACE_INDENT();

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
  auto def = thing_stat(g, v, l, victim, THING_STAT_DEF);

  //
  // Passing the event here allows for crit attacks
  //
  auto is_hit = thing_stat_success(g, v, l, attacker, THING_STAT_ATT, def, e);

  if (thing_is_always_hit(victim)) {
    is_hit = true;
  }

  if (! is_hit) {
    if (! thing_on_missing(g, v, l, attacker, victim, e)) {
      return false;
    }

    if (thing_is_monst(attacker)) {
      // Misses you
      if (adjacent(attacker_at, victim_at)) {
        if (thing_is_player(victim)) {
          thing_attack_missed_player(g, v, l, attacker, victim, e);
        } else {
          thing_attack_missed_other(g, v, l, attacker, victim, e);
        }
      }
      return false;
    }

    if (thing_is_player(attacker)) {
      // You miss
      thing_attack_player_missed(g, v, l, attacker, victim);
      return false;
    }
  }

  //
  // Keep track of who attacked us
  //
  if (thing_is_monst(attacker)) {
    if (thing_is_player(victim)) {
      auto *p = thing_player_struct(g);
      if (p != nullptr) {
        p->attacked_by[ tp_id_get(thing_tp(attacker)) ]++;
      }
    }
  }

  THING_DBG(g, v, l, victim, "apply damage");
  TRACE_INDENT();

  thing_damage_apply(g, v, l, victim, e);

  if (thing_is_dead(victim)) {
    if (! thing_on_killing(g, v, l, attacker, victim, e)) {
      return false;
    }
  }

  return true;
}

//
// Can we attack this tile potentially?
//
[[nodiscard]] auto thing_attack_proximity_check(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_at, ThingEvent *e) -> bool
{
  THING_DBG(g, v, l, me, "attack proximity check at @%d,%d", target_at.x, target_at.y);
  TRACE_INDENT();

  auto attacker_at = thing_at(g, v, l, me);

  if (attacker_at == target_at) {
    //
    // Needed for engulfing and door slam attacks
    //
    THING_DBG(g, v, l, me, "same tile attack allowed");
  } else if (thing_is_able_to_fire_weapons(me)) {
    //
    // Check player or monster is able to fire weapons
    //
    if (thing_is_player(me)) {
      //
      // Melee attack?
      //
      if ((e != nullptr) && (e->event_type == THING_EVENT_MELEE_DAMAGE)) {
        if (adjacent(attacker_at, target_at)) {
          THING_DBG(g, v, l, me, "player melee attack");
        } else {
          THING_DBG(g, v, l, me, "player is not adjacent and cannot melee attack");
          return false;
        }
      } else {
        //
        // If the player cannot fire, make sure they are adjacent
        //
        if (thing_worn_get(g, v, l, me, WORN_TYPE_WEAPON) != nullptr) {
          THING_DBG(g, v, l, me, "player can fire weapons");
        } else {
          if (adjacent(attacker_at, target_at)) {
            THING_DBG(g, v, l, me, "player melee as adjacent and cannot fire weapons");
          } else {
            THING_DBG(g, v, l, me, "player is not adjacent and cannot fire weapons");
            return false;
          }
        }
      }
    } else {
      //
      // Needed for monsters that can fire and do melee.
      //
      THING_DBG(g, v, l, me, "not adjacent, but can fire weapons");
    }
  } else if (! adjacent(attacker_at, target_at)) {
    //
    // Melee only monsters needs to be adjacent.
    //
    THING_DBG(g, v, l, me, "not adjacent, attack not allowed");
    return false;
  } else {
    //
    // Likely melee
    //
    THING_DBG(g, v, l, me, "adjacent, melee attack allowed");
  }

  return true;
}

//
// Get a vector of all the things we can attack here
//
[[nodiscard]] auto thing_attack_cands_get(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_at, ThingEvent *e)
    -> std::vector< ThingScore >
{
  std::vector< ThingScore > cands;

  auto *attacker = me;

  if ((e != nullptr) && (e->source != nullptr)) {
    attacker = e->source;
  }

  auto  my_health      = thing_health(g, v, l, attacker);
  auto  my_health_max  = thing_health_max(g, v, l, attacker);
  auto *leader         = thing_follower_top_leader_get(g, v, l, attacker);
  auto  at             = thing_at(g, v, l, attacker);
  auto  distance_avoid = thing_distance_avoid_target(g, v, l, attacker);

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, target_at)
  {
    ThingScore cand = {};

    cand.target_at = target_at;
    cand.id        = it->id;
    cand.is_set    = 1U;

    if (it == attacker) {
      THING_DBG(g, v, l, attacker, "cand-ignore self: %s", to_string(g, v, l, cand).c_str());
      continue;
    }

    //
    // Don't let argusul get too close
    //
    if (distance_avoid != 0) {
      auto dist = (int) (ceil(distance(at, target_at)));
      if (dist <= distance_avoid) {
        THING_DBG(g, v, l, attacker, "cand-ignore too close: %s", to_string(g, v, l, cand).c_str());
        continue;
      }
    }

    //
    // Should we ignore this candidate?
    //
    if ((e != nullptr) && (e->event_type == THING_EVENT_MELEE_DAMAGE)) {
      //
      // Don't melee attack dead things
      //
      if (thing_is_dead(it)) {
        THING_DBG(g, v, l, attacker, "cand-ignore dead: %s", to_string(g, v, l, cand).c_str());
        continue;
      }
    } else {
      //
      // But allow beam weapons to hit corpses.
      //
      if (thing_is_dead(it)) {
        if (! thing_is_blasted_when_dead(it)) {
          THING_DBG(g, v, l, attacker, "cand-ignore when dead: %s", to_string(g, v, l, cand).c_str());
          continue;
        }
      }
    }

    //
    // Monster attacking a follower?
    //
    if (thing_is_follower(g, v, l, attacker)) {
      if (leader == it) {
        //
        // I am a follower and it is my leader, do not attack it
        //
        THING_DBG(g, v, l, attacker, "cand-ignore leader: %s", to_string(g, v, l, cand).c_str());
        continue;
      }

      //
      // If the same leader as me, do not attack fellow followers
      //
      auto *o_leader = thing_follower_top_leader_get(g, v, l, it);
      if ((leader != nullptr) && (leader == o_leader)) {
        //
        // I am a follower and it has the same leader, do not attack it
        //
        THING_DBG(g, v, l, attacker, "cand-ignore shared leader: %s", to_string(g, v, l, cand).c_str());
        continue;
      }

      if (attacker == o_leader) {
        //
        // I am a follower and it is also following me, do not attack it
        //
        THING_DBG(g, v, l, attacker, "cand-ignore my follower: %s", to_string(g, v, l, cand).c_str());
        continue;
      }

      if ((leader != nullptr) && thing_is_player(leader)) {
        //
        // I am a follower and my leader is the player. If the player would attack this thing, I can attack it.
        //
        if (thing_is_attackable_by_player(it)) {
          cand.score += 100;
          THING_DBG(g, v, l, attacker, "cand-add, player leader can attack: %s", to_string(g, v, l, cand).c_str());
          cands.push_back(cand);
          continue;
        }

      } else {
        //
        // I am a follower and my leader is a monster. If my leader would attack this thing, I can attack it.
        //
        if (thing_is_attackable_by_monst(g, v, l, attacker, it)) {
          cand.score += 100;
          THING_DBG(g, v, l, attacker, "cand-add, monst leader can attack: %s", to_string(g, v, l, cand).c_str());
          cands.push_back(cand);
          continue;
        }
      }
    }

    if (thing_is_leader(g, v, l, attacker)) {
      //
      // If the same leader as me, do not attack fellow followers
      //
      auto *o_leader = thing_follower_top_leader_get(g, v, l, it);
      if ((leader != nullptr) && (leader == o_leader)) {
        //
        // I am a leader and it has the same leader, do not attack it
        //
        THING_DBG(g, v, l, attacker, "cand-ignore same leader: %s", to_string(g, v, l, cand).c_str());
        continue;
      }

      if (attacker == o_leader) {
        //
        // I am a leader and it is following me, do not attack it
        //
        THING_DBG(g, v, l, attacker, "cand-ignore my follower: %s", to_string(g, v, l, cand).c_str());
        continue;
      }

      if ((leader != nullptr) && thing_is_player(leader)) {
        //
        // I am a leader and my own leader is the player. If the player would attack this thing, I can attack it.
        //
        if (thing_is_attackable_by_player(it)) {
          cand.score += 100;
          THING_DBG(g, v, l, attacker, "cand-add, top player leader can attack: %s", to_string(g, v, l, cand).c_str());
          cands.push_back(cand);
          continue;
        }
      } else {
        //
        // I am a leader and my own leader is a monster. If my leader would attack this thing, I can attack it.
        //
        if (thing_is_attackable_by_monst(g, v, l, attacker, it)) {
          cand.score += 100;
          THING_DBG(g, v, l, attacker, "cand-add, top monst leader can attack: %s", to_string(g, v, l, cand).c_str());
          cands.push_back(cand);
          continue;
        }
      }
    }

    if (thing_is_monst(attacker)) {
      auto it_health = thing_health(g, v, l, it);

      //
      // Can we eats it?
      //
      if (thing_is_meat_eater(attacker) && thing_is_meat(it)) {
        //
        // Don't have monsters eating each other of the same species
        //
        if (level_is_same_obj_type_at(g, v, l, target_at, thing_tp(attacker))) {
          //
          // Unless a cannibal
          //
          if (thing_is_cannibal(attacker)) {
            if (it_health <= my_health / 2) {
              cand.score += (float) (it_health);
              THING_DBG(g, v, l, attacker, "cand-add, cannibal: %s", to_string(g, v, l, cand).c_str());
              cands.push_back(cand);
              continue;
            }

            if (d100() < 20) {
              cand.score += (float) (it_health / 2);
              THING_DBG(g, v, l, attacker, "cand-add, opportunistic cannibal: %s", to_string(g, v, l, cand).c_str());
              cands.push_back(cand);
              continue;
            }

            THING_DBG(g, v, l, attacker, "cand-ignore, cannibal, but too strong : %s", to_string(g, v, l, cand).c_str());
            continue;
          }
        }

        if (thing_is_monst(it) || thing_is_player(it)) {
          //
          // Until we allow monsters to eat corpses
          //
          if (thing_is_dead(it)) {
            THING_DBG(g, v, l, attacker, "cand-ignore meat monst: %s", to_string(g, v, l, cand).c_str());
            continue;
          }

          //
          // Prefer weaker candidates.
          //
          cand.score -= (float) (it_health);
          cands.push_back(cand);
          THING_DBG(g, v, l, attacker, "cand-add meat monst: %s", to_string(g, v, l, cand).c_str());
          continue;
        }

        //
        // Eat when hungry.
        //
        if (thing_is_edible(it)) {
          if (thing_is_able_to_eat_food(attacker)) {
            if (my_health < my_health_max) {
              cand.score += (float) (it_health);
              cands.push_back(cand);
              THING_DBG(g, v, l, attacker, "cand-add food: %s", to_string(g, v, l, cand).c_str());
              continue;
            }
          }
        }

        THING_DBG(g, v, l, attacker, "cand-ignore food: %s", to_string(g, v, l, cand).c_str());
        continue;
      }

      if (thing_is_attackable_by_monst(g, v, l, attacker, it)) {
        cands.push_back(cand);
        THING_DBG(g, v, l, attacker, "cand-add default attackable: %s", to_string(g, v, l, cand).c_str());
        continue;
      }
    } else if (thing_is_player(attacker)) {
      if (thing_is_attackable_by_player(it)) {
        THING_DBG(g, v, l, attacker, "cand-add player-attack: %s", to_string(g, v, l, cand).c_str());
        cands.push_back(cand);
      }
    }
  }

  if (cands.empty()) {
    return cands;
  }

  //
  // Sort by priority and then score
  //
  std::ranges::sort(cands, [ = ](const ThingScore &a, const ThingScore &b) -> bool {
    //
    // Ensure things like monsters always win over for lesser targets, for example doors
    //
    auto *ta = thing_find_optional(g, v, a.id);
    if (ta) {
      auto *tb = thing_find_optional(g, v, b.id);
      if (tb) {
        if (thing_priority(ta) < thing_priority(tb)) {
          return true;
        }
      }
    }

    return a.score < b.score;
  });

  for (auto cand : cands) {
    THING_DBG(g, v, l, attacker, "cand-sorted: %s", to_string(g, v, l, cand).c_str());
  }

  return cands;
}

//
// We're trying to attack at this tile. What do we hit first?
//
[[nodiscard]] auto thing_attack_at(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_at, ThingEvent *e) -> bool
{
  THING_DBG(g, v, l, me, "attack at @%d,%d", target_at.x, target_at.y);
  TRACE_INDENT();

  if (! thing_attack_proximity_check(g, v, l, me, target_at, e)) {
    THING_DBG(g, v, l, me, "no, proximity check failed");
    return false;
  }

  TRACE_INDENT();

  auto cands = thing_attack_cands_get(g, v, l, me, target_at, e);
  if (cands.empty()) {
    return false;
  }

  for (auto cand : cands) {
    auto *victim = thing_find_optional(g, v, cand.id);
    if (victim == nullptr) {
      continue;
    }

    THING_DBG(g, v, l, me, "attack cand: %s", to_string(g, v, l, victim).c_str());
    TRACE_INDENT();

    if (thing_attack_thing(g, v, l, me, victim, e)) {
      THING_DBG(g, v, l, me, "monst: attack success");
      return true;
    }

    THING_DBG(g, v, l, me, "monst: attack missed");
  }

  THING_DBG(g, v, l, me, "monst: all attacks missed");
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

  return ext->_attack_count_per_tick = (uint8_t) (val);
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

  return (ext->_attack_count_per_tick = (uint8_t) (ext->_attack_count_per_tick + val));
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

  if ((int) (ext->_attack_count_per_tick) - val <= 0) {
    return ext->_attack_count_per_tick = 0;
  }

  return (ext->_attack_count_per_tick = (uint8_t) (ext->_attack_count_per_tick - val));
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

[[nodiscard]] auto thing_is_attackable_by_monst(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp victim) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  //
  // If we cannot attack it, no point continuing
  //
  if (tp_flag(thing_tp(victim), is_attackable_by_monst) == 0) {
    return false;
  }

  if (thing_is_monst(victim)) {
    //
    // It's another monster. Don't attack stronger monsters
    //
    auto my_health = thing_health(g, v, l, me);
    auto it_health = thing_health(g, v, l, victim);

    if (it_health >= my_health) {
      return false;
    }
  } else if (thing_is_meat(victim) && thing_is_meat_eater(me)) {
    //
    // Is it edible? If not hungry, ignore the food
    //
    auto my_health_max = thing_health_max(g, v, l, me);
    auto my_health     = thing_health(g, v, l, me);

    if (my_health >= my_health_max / 2) {
      //
      // Not hungry enough
      //
      return false;
    }
  }

  return true;
}
