//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_dice_rolls.hpp"
#include "my_fov_map.hpp"
#include "my_fov_map_inlines.hpp" // NOLINT
#include "my_game_defs.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_random.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

//
// Assess this tile to see if it is the best to escape to
//
static auto thing_monst_flee_assess_escape_tile(Gamep g, Levelsp v, Levelp l, Thingp me, ThingTarget &target, ThingAi &opt) -> void
{
  TRACE_DEBUG();

  float const escape_distance = distance(target.target_at, opt.closest.attacker_at);

  if (escape_distance < opt.escape.best_distance) {
    //
    // This point is worse, as in closer or the same to the attacker
    //
    return;
  }

  //
  // This is a better choice of escape. Prefer further away
  //
  THING_DBG(g, v, l, me, "new best escape_distance %f", (double) escape_distance);
  opt.escape.best_distance = escape_distance;
  target.score += 1000;
  target.score += escape_distance * 100;
}

//
// Do some common assessment of this tile. Return false to ignore the tile.
//
auto thing_monst_ai_assess_tile(Gamep g, Levelsp v, Levelp l, Thingp me, ThingTarget &target, ThingAi &opt) -> bool
{
  TRACE();

  if (is_oob_or_border(target.target_at)) {
    return false;
  }

  //
  // For tests, don't count empty spaces as an attempt
  //
  if (level_is_empty_bool(g, v, l, target.target_at)) {
    return false;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if ((uint32_t) (fov_map_get(&ext->can_see, (uint8_t) (target.target_at.x), (uint8_t) (target.target_at.y))) != 0U) {
    //
    // Prefer tiles we can see with a higher score
    //
    target.score = 2;
  } else if ((uint32_t) (fov_map_get(&ext->has_seen, (uint8_t) (target.target_at.x), (uint8_t) (target.target_at.y))) != 0U) {
    //
    // Prefer tiles we have seen with a slightly lower higher score
    //
    if (opt.prefer_older) {
      target.score = 3;
    } else {
      target.score = 1;
    }
  } else {
    //
    // Ignore unseen tiles
    //
    return false;
  }

  //
  // The tile might be something we like, like meat. However, if that meat is attacking us
  // and we want to flee, then it's no longer a thing we like.
  //
  if (opt.is_fleeing && opt.closest.attacker) {
    if (thing_at(g, v, l, opt.closest.attacker) == target.target_at) {
      target.score = -target.score;
    }
  }

  //
  // Assess this tile
  //
  switch (thing_assess_tile(g, v, l, target.target_at, me)) {
    case THING_ENVIRON_HATES :    return false;
    case THING_ENVIRON_DISLIKES : return false;
    case THING_ENVIRON_NEUTRAL :  break;
    case THING_ENVIRON_LIKES :    target.score *= 1000; break;
    case THING_ENVIRON_ENUM_MAX : break;
  }

  return true;
}

//
// Get a vector of all the things we can attack here
//
[[nodiscard]] auto thing_monst_ai_get_attack_cands(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_at, ThingAi &opt, ThingEvent *e)
    -> std::vector< ThingTarget >
{
  std::vector< ThingTarget > cands;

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
    ThingTarget cand = {};

    cand.target_at = target_at;
    cand.id        = it->id;
    cand.is_set    = 1U;

    if (it == attacker) {
      THING_DBG(g, v, l, attacker, "cand-ignore self: %s", to_string(g, v, l, cand).c_str());
      continue;
    }

    if (opt.is_fleeing) {
      if (opt.closest.attacker == it) {
        THING_DBG(g, v, l, attacker, "cand-ignore monst: %s as fleeing closest attacker", to_string(g, v, l, cand).c_str());
        continue;
      }

      if (thing_is_monst(it) || thing_is_player(it)) {
        THING_DBG(g, v, l, attacker, "cand-ignore monst: %s as fleeing", to_string(g, v, l, cand).c_str());
        continue;
      }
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
  std::ranges::sort(cands, [ = ](const ThingTarget &a, const ThingTarget &b) -> bool {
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
// Choose somewhere random that we can see
//
auto thing_monst_ai_target_find(Gamep g, Levelsp v, Levelp l, Thingp me, ThingAi &opt) -> bool
{
  THING_DBG(g, v, l, me, "choose best ai target");
  TRACE_INDENT();

  auto focus = thing_at(g, v, l, me);

  //
  // Wandering around the leader?
  //
  bpoint leader_at {};
  auto  *leader = thing_follower_leader_get(g, v, l, me);
  if (leader != nullptr) {
    leader_at = thing_at(g, v, l, leader);
  } else {
    opt.prefer_closer_to_leader = false;
  }

  if (opt.prefer_closer_to_leader) {
    focus = leader_at;
  }

  //
  // Wandering around a mob
  //
  bpoint mob_at {};
  auto  *mob = thing_minion_mob_get(g, v, l, me);
  if (mob != nullptr) {
    mob_at = thing_at(g, v, l, mob);
  }

  //
  // How far to look for a target?
  //
  int const radius = thing_distance_vision(g, v, l, me) + 1;
  if (radius == 0) {
    thing_err(g, v, l, me, "unexpected value for radius");
    return false;
  }

  THING_DBG(g, v, l, me, "choose target: @%d,%d radius: %d", focus.x, focus.y, radius);
  TRACE_INDENT();

  auto diameter          = radius * 2;
  auto tile_was_assessed = 0;
  auto loop_count        = 0;
  auto max_tries         = THING_MONST_AI_TRIES;

  //
  // Quick check to avoid tiles we already looked at.
  //
  FovMap tried = {};

  ThingTarget best_target = {};
  ThingTarget target      = {};
  auto        old_target  = thing_monst_target(g, v, l, me);

  //
  // Keep trying to find a target
  //
  while ((tile_was_assessed < max_tries) && (loop_count++ < max_tries * 10)) {
    //
    // Get a new target.
    //
    target             = {};
    target.target_at.x = (int8_t) ((int) (focus.x) - radius + PCG_RANDOM_RANGE_INCLUSIVE(0, diameter));
    target.target_at.y = (int8_t) ((int) (focus.y) - radius + PCG_RANDOM_RANGE_INCLUSIVE(0, diameter));
    target.is_set      = 1U;

    if (opt.is_fleeing) {
      //
      // Skip the old target if fleeing
      //
      target.is_fleeing = true;
    } else if (old_target.is_set != 0U) {
      //
      // Reuse and prefer the old target.
      //
      THING_DBG(g, v, l, me, "old target: %s", to_string(g, v, l, old_target).c_str());

      target = old_target;
      target.score += 1000;
      old_target.is_set = 0U;

      if (old_target.id != 0U) {
        auto *old_thing = thing_find_optional(g, v, old_target.id);
        if ((old_thing != nullptr) && ! thing_is_dead(old_thing)) {
          target.target_at = thing_at(g, v, l, old_thing);
          target.score += 1000;
        }
      }

      if (target.is_fleeing != 0U) {
        best_target = target;
        continue;
      }
    }

    if (is_oob_or_border(target.target_at)) {
      continue;
    }

    if (level_is_empty_bool(g, v, l, target.target_at)) {
      continue;
    }

    //
    // Skip already tried tiles
    //
    if (fov_map_get(&tried, (uint8_t) (target.target_at.x), (uint8_t) (target.target_at.y))) {
      continue;
    }
    fov_map_set(&tried, (uint8_t) (target.target_at.x), (uint8_t) (target.target_at.y));

    if (! thing_monst_ai_assess_tile(g, v, l, me, target, opt)) {
      continue;
    }

    tile_was_assessed++;

    //
    // Make sure the minion stays close to the mob
    //
    if (mob != nullptr) {
      if (distance(target.target_at, mob_at) >= (float) (thing_distance_minion_from_mob_max(g, v, l, me))) {
        continue;
      }
    }

    if (opt.prefer_closer_to_leader) {
      //
      // We're already trying to choose a target close to the leader
      //
    } else {
      //
      // Make sure followers stays close to the leader
      //
      if (leader != nullptr) {
        if (distance(target.target_at, leader_at) >= (float) (thing_distance_follower_from_leader_max(g, v, l, me))) {
          continue;
        }
      }
    }

    //
    // Add some extra score for this tile, if it helps us escape our attacker
    //
    if (opt.is_fleeing) {
      thing_monst_flee_assess_escape_tile(g, v, l, me, target, opt);
    }

    THING_DBG(g, v, l, me, "tile score: %s", to_string(g, v, l, target).c_str());
    TRACE_INDENT();

    //
    // Get the best attack cand at this tile.
    //
    if (thing_is_intelligent(me)) {
      target.is_set = 0U;
      for (auto cand : thing_monst_ai_get_attack_cands(g, v, l, me, target.target_at, opt)) {
        //
        // Merge with the current score
        //
        cand.score += target.score;
        target        = cand;
        target.is_set = 1U;
        break;
      }

      //
      // No attack cand?
      //
      if (target.is_set == 0U) {
        THING_DBG(g, v, l, me, "no attack cand target found");

        //
        // If actively wanting to attack, we must have a target.
        //
        if (! opt.wander && ! opt.is_fleeing) {
          continue;
        }

        //
        // Else, no problem. We're just wandering.
        //
        target.is_set = 1U;
      }
    }

    if (opt.prefer_closer) {
      //
      // Prefer closer tile
      //
      target.score += ((int) (MAP_WIDTH)) - distance(focus, target.target_at);
    } else {
      //
      // Prefer tiles further away.
      //
      target.score += distance(focus, target.target_at);
    }

    THING_DBG(g, v, l, me, "final tile score: %s", to_string(g, v, l, target).c_str());
    TRACE_INDENT();

    //
    // If we have a best target, avoid solving AI if it is worse
    //
    if ((best_target.is_set != 0U) && (target.score < best_target.score)) {
      THING_DBG(g, v, l, me, "not as good as best: (curr) %s", to_string(g, v, l, target).c_str());
      THING_DBG(g, v, l, me, "not as good as best: (best) %s", to_string(g, v, l, best_target).c_str());
      continue;
    }

    //
    // Check this is a tile we want to potentially walk to.
    // Just because we can see it, doesn't mean it's somewhere we want to go.
    //
    if (! thing_can_move_to_ai(g, v, l, me, target.target_at)) {
      continue;
    }

    //
    // But can we reach this tile?
    //
    auto path_to_reach = thing_monst_ai_solve(g, v, l, me, focus, target.target_at);
    if (path_to_reach.empty()) {
      THING_DBG(g, v, l, me, "no path to: %s", to_string(g, v, l, target).c_str());
      continue;
    }

    if (! thing_move_path_apply(g, v, l, me, path_to_reach)) {
      THING_DBG(g, v, l, me, "apply path failed for: %s", to_string(g, v, l, target).c_str());
      continue;
    }

    best_target = target;
    thing_monst_target_set(g, v, l, me, target);
  }

  if (best_target.is_set != 0U) {
    if (opt.is_fleeing) {
      THING_DBG(g, v, l, me, "choose target, flee: %s", to_string(g, v, l, best_target).c_str());
    } else {
      THING_DBG(g, v, l, me, "choose target, best: %s", to_string(g, v, l, best_target).c_str());
    }
    return true;
  }

  return false;
}
