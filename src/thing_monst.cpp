//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_dice_rolls.hpp"
#include "my_game_defs.hpp"
#include "my_game_inlines.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_random.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>

//
//
// Who attacked me?
//
using ThingClosestAttacker = struct ThingClosestAttacker {
  Thingp attacker {};
  float  attacker_dist {};
  bpoint attacker_at {};
};

using ThingEscape = struct ThingEscape {
  float  best_distance {};
  bool   flee_to_set {};
  bpoint flee_to {};
};

//
// Should this hurt monster back away from the player? If so, set "to" to the tile to step to.
//
// Bosses, minions and followers stand their ground.
//
static auto thing_monst_flee_assess_monst(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp attacker, ThingClosestAttacker &closest) -> void
{
  TRACE_DEBUG();

  if (me == nullptr) {
    return;
  }

  auto at            = thing_at(g, v, l, me);
  auto attacker_at   = thing_at(g, v, l, attacker);
  auto attacker_dist = distance(at, attacker_at);

  if (thing_is_dead(attacker)) {
    return;
  }

  //
  // Ignore dead attackers
  //
  if (thing_is_dead(attacker)) {
    return;
  }

  //
  // Ignore monsters on different levels
  //
  if (thing_level(g, v, attacker) != l) {
    return;
  }

  //
  // If it's a few tiles away and we can't see the attacker any more, ignore it
  //
  if (attacker_dist > 1) {
    //
    // It's distant. Can we see it?
    //
    if (! thing_vision_can_see_tile(g, v, l, me, attacker_at)) {
      //
      // No, ignore
      //
      return;
    }
  } else {
    //
    // Else it's close enough, it could be obscured in bushes, so don't rely on vision.
    //
  }

  if ((closest.attacker == nullptr) || (attacker_dist < closest.attacker_dist)) {
    closest.attacker      = attacker;
    closest.attacker_dist = attacker_dist;
    closest.attacker_at   = attacker_at;
  }
}

//
// Assess this tile to see if it is the best to escape to
//
static auto thing_monst_flee_assess_escape_tile(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &escape_cand, ThingEscape &escape,
                                                ThingClosestAttacker &closest) -> void
{
  TRACE_DEBUG();

  if (is_oob(escape_cand)) {
    return;
  }

  if (level_is_empty_bool(g, v, l, escape_cand)) {
    return;
  }

  float const escape_distance = distance(escape_cand, closest.attacker_at);
  if (escape_distance <= escape.best_distance) {
    //
    // This point is worse, as in closer or the same to the attacker
    //
    return;
  }

  if (! thing_can_move_to_ai(g, v, l, me, escape_cand)) {
    //
    // Can't move here anyway
    //
    return;
  }

  //
  // This is a better choice of escape
  //
  escape.best_distance = escape_distance;
  escape.flee_to       = escape_cand;
  escape.flee_to_set   = true;
}

//
// Should this hurt monster back away from the player? If so, set "to" to the tile to step to.
//
// Bosses, minions and followers stand their ground.
//
[[nodiscard]] static auto thing_monst_flee_tile(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  //
  // High morale creatures
  //
  if (thing_is_boss(me) || thing_is_minion(g, v, l, me) || thing_is_follower(g, v, l, me)) {
    return false;
  }

  if (! thing_is_able_to_flee(me)) {
    return false;
  }

  THING_DBG(g, v, l, me, "should flee");
  TRACE_INDENT();

  //
  // Are we injured enough?
  //
  auto const health = thing_health(g, v, l, me);
  if ((health <= 0) || (health * 3 >= thing_health_max(g, v, l, me))) {
    return false;
  }

  auto const at = thing_at(g, v, l, me);

  //
  // Find the closest attacker to us
  //
  ThingClosestAttacker closest {};

  FOR_ALL_ATTACKER_SLOTS_NO_BREAK(g, v, l, me, slot, attacker)
  {
    if (attacker == nullptr) {
      continue;
    }

    //
    // Ignore dead attackers
    //
    if (thing_is_dead(attacker)) {
      *slot = {};
      continue;
    }

    //
    // Ignore monsters on different levels
    //
    if (thing_level(g, v, attacker) != l) {
      *slot = {};
      continue;
    }

    thing_monst_flee_assess_monst(g, v, l, me, attacker, closest);
  }

  //
  // Also consider the player as a general thread
  //
  thing_monst_flee_assess_monst(g, v, l, me, thing_player(g), closest);

  if (closest.attacker == nullptr) {
    return false;
  }

  //
  // We have something to flee from.
  //
  THING_DBG(g, v, l, me, "flee: from %s", to_string(g, v, l, closest.attacker).c_str());

  //
  // Find a tile that is further from the closest attacker
  //
  const std::initializer_list< bpoint > points = {
      bpoint(-1, -1), bpoint(1, -1), bpoint(0, -1), bpoint(-1, 0), bpoint(1, 0), bpoint(0, 0), bpoint(-1, 1), bpoint(1, 1), bpoint(0, 1),
  };

  ThingEscape escape {};
  escape.best_distance = closest.attacker_dist;

  for (auto delta : points) {
    auto escape_cand = at + delta;

    thing_monst_flee_assess_escape_tile(g, v, l, me, escape_cand, escape, closest);
  }

  //
  // Add additional points if the monster can jump flee
  //
  if (thing_is_able_to_jump(g, v, l, me) || thing_is_able_to_jump_attack(g, v, l, me)) {
    auto jump_distance = (int8_t) ((int) (ceil(thing_distance_jump(g, v, l, me))));

    for (auto delta : points) {
      auto escape_cand = at + (delta * jump_distance);
      thing_monst_flee_assess_escape_tile(g, v, l, me, escape_cand, escape, closest);
    }
  }

  if (escape.flee_to_set) {
    THING_DBG(g, v, l, me, "flee: to @%d,%d", escape.flee_to.x, escape.flee_to.y);

    if (! thing_move_path_apply(g, v, l, me, std::vector< bpoint > {escape.flee_to})) {
      THING_DBG(g, v, l, me, "flee: to @%d,%d, failed to apply", escape.flee_to.x, escape.flee_to.y);
      return false;
    }

    ThingTarget s {};

    s.score      = 10000;
    s.target_at  = escape.flee_to;
    s.is_fleeing = 1u;
    s.is_set     = 1u;

    thing_monst_target_set(g, v, l, me, s);

    monst_state_change(g, v, l, me, MONST_STATE_CHASING);
  } else {
    THING_DBG(g, v, l, me, "flee: no tile");
  }

  return escape.flee_to_set;
}

//
// Is the monst surrounded? If so, skip doing expensive AI calculations
//
[[nodiscard]] static auto thing_monst_is_surrounded(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE();

  auto at = thing_at(g, v, l, me);

  return ! thing_can_move_to_possible(g, v, l, me, at - bpoint(1, 0)) &&  //
         ! thing_can_move_to_possible(g, v, l, me, at - bpoint(-1, 0)) && //
         ! thing_can_move_to_possible(g, v, l, me, at - bpoint(0, 1)) &&  //
         ! thing_can_move_to_possible(g, v, l, me, at - bpoint(0, -1));
}

[[nodiscard]] static auto thing_monst_ai_dumb_solve(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &at, const bpoint &target)
    -> std::vector< bpoint >
{
  TRACE();

  std::vector< bpoint > out;

  if (target.x > at.x) {
    if (target.y > at.y) {
      auto nexthop = at + bpoint(1, 1);
      if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
        out.push_back(nexthop);
        return out;
      }
    }

    if (target.y < at.y) {
      auto nexthop = at + bpoint(1, -1);
      if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
        out.push_back(nexthop);
        return out;
      }
    }

    auto nexthop = at + bpoint(1, 0);
    if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
      out.push_back(nexthop);
      return out;
    }
  }

  if (target.x < at.x) {
    if (target.y > at.y) {
      auto nexthop = at + bpoint(-1, 1);
      if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
        out.push_back(nexthop);
        return out;
      }
    }

    if (target.y < at.y) {
      auto nexthop = at + bpoint(-1, -1);
      if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
        out.push_back(nexthop);
        return out;
      }
    }

    auto nexthop = at + bpoint(-1, 0);
    if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
      out.push_back(nexthop);
      return out;
    }
  }

  if (target.y > at.y) {
    auto nexthop = at + bpoint(0, 1);
    if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
      out.push_back(nexthop);
      return out;
    }
  }

  if (target.y < at.y) {
    auto nexthop = at + bpoint(0, -1);
    if (thing_can_move_to_possible(g, v, l, me, nexthop)) {
      out.push_back(nexthop);
      return out;
    }
  }

  //
  // Try again, but be dumb and don't care if there is an obstacle in the way
  //
  if (target.x > at.x) {
    if (target.y > at.y) {
      auto nexthop = at + bpoint(1, 1);
      out.push_back(nexthop);
      return out;
    }

    if (target.y < at.y) {
      auto nexthop = at + bpoint(1, -1);
      out.push_back(nexthop);
      return out;
    }

    auto nexthop = at + bpoint(1, 0);
    out.push_back(nexthop);
    return out;
  }

  if (target.x < at.x) {
    if (target.y > at.y) {
      auto nexthop = at + bpoint(-1, 1);
      out.push_back(nexthop);
      return out;
    }

    if (target.y < at.y) {
      auto nexthop = at + bpoint(-1, -1);
      out.push_back(nexthop);
      return out;
    }

    auto nexthop = at + bpoint(-1, 0);
    out.push_back(nexthop);
    return out;
  }

  if (target.y > at.y) {
    auto nexthop = at + bpoint(0, 1);
    out.push_back(nexthop);
    return out;
  }

  if (target.y < at.y) {
    auto nexthop = at + bpoint(0, -1);
    out.push_back(nexthop);
    return out;
  }

  return out;
}

[[nodiscard]] auto thing_monst_ai_solve(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &at, const bpoint &target) -> std::vector< bpoint >
{
  TRACE();

  //
  // Is the monst surrounded? If so, skip doing expensive AI calculations
  //
  if (thing_monst_is_surrounded(g, v, l, me)) {
    THING_DBG(g, v, l, me, "choose target: monst is surrounded, wait");
    TRACE_INDENT();
    return thing_monst_ai_dumb_solve(g, v, l, me, at, target);
  }

  if (thing_is_dumb_ai(me)) {
    return thing_monst_ai_dumb_solve(g, v, l, me, at, target);
  }

  return astar_solve(g, v, l, me, at, target);
}

//
// Already over the player? Used for engulfers.
//
static auto thing_monst_is_over_target_player(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  if (compiler_unused) {
    thing_can_see_dump(g, v, l, me);
  }

  auto *player_level = game_level_get(g, v, player->level_arr_idx);
  auto *monst_level  = game_level_get(g, v, me->level_arr_idx);
  if (player_level != monst_level) {
    return false;
  }

  auto target   = thing_at(g, v, l, player);
  auto monst_at = thing_at(g, v, l, me);
  if (target == monst_at) {
    THING_DBG(g, v, l, me, "choose target: over player");
    thing_monst_target_set(g, v, l, me, target);
    return true;
  }

  return false;
}

//
// Can we chase the player?
//
static auto thing_monst_apply_target_path_if_possible(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_in) -> bool
{
  TRACE();

  bool avoiding {};
  auto target   = target_in;
  auto monst_at = thing_at(g, v, l, me);
  auto dist     = distance(monst_at, target);
  auto v_dist   = thing_distance_vision(g, v, l, me);
  if (v_dist == 0) {
    thing_err(g, v, l, me, "choose target: monst has no vision distance");
    return false;
  }

  if (dist > (float) (v_dist)) {
    THING_DBG(g, v, l, me, "choose target: player is too far (player %f) (vision %d)", (double) (dist), v_dist);
    return false;
  }

  if (dist < (float) (thing_distance_avoid_target(g, v, l, me))) {
    THING_DBG(g, v, l, me, "choose target: player is too close (player %f) (vision %d)", (double) (dist), v_dist);
    TRACE_INDENT();

    //
    // Can we attack here?
    //
    if (dist <= 1) {
      if (level_is_attackable_by_monst_bool(g, v, l, target)) {
        THING_DBG(g, v, l, me, "choose target: close enough to attack");
        TRACE_INDENT();

        if (thing_attack_at(g, v, l, me, target)) {
          THING_DBG(g, v, l, me, "choose target: close attack");
          monst_state_change(g, v, l, me, MONST_STATE_NORMAL);
          return false;
        }
      }
    }

    THING_DBG(g, v, l, me, "choose target: opposite direction (%d,%d)", target.x, target.y);
    target   = monst_at + (monst_at - target);
    avoiding = true;
  }

  THING_DBG(g, v, l, me, "astar thing_monst_apply_target_path_if_possible");
  auto p = thing_monst_ai_solve(g, v, l, me, monst_at, target);
  if (p.empty()) {
    THING_DBG(g, v, l, me, "choose target: no path to target at (%d,%d)", target.x, target.y);
    return false;
  }

  //
  // Some monsters don't like to get too close
  //
  if (! avoiding) {
    auto d = thing_distance_avoid_target(g, v, l, me);
    while (! p.empty() && (d-- > 0)) {
      p.pop_back();
    }
  }

  if (thing_move_path_apply(g, v, l, me, p)) {
    thing_monst_target_set(g, v, l, me, target);
    THING_DBG(g, v, l, me, "choose target: found path to target");
    return true;
  }

  THING_DBG(g, v, l, me, "choose target: failed to apply path to target");
  return false;
}

//
// Can we hear the player at some location close by?
//
static auto thing_monst_can_hear_player_nearby(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  THING_DBG(g, v, l, me, "choose target: check monst hearing");
  TRACE_INDENT();

  auto at     = thing_at(g, v, l, me);
  auto target = thing_at(g, v, l, player);

  //
  // Can we hear anything half way?
  //
  auto middle = (target + at) / 2;
  if (thing_vision_can_hear_tile(g, v, l, me, middle)) {
    THING_DBG(g, v, l, me, "choose target: can hear something half way to player %d,%d", middle.x, middle.y);
    if (thing_monst_apply_target_path_if_possible(g, v, l, me, middle)) {
      return true;
    }
  }

  //
  // Try some alternative hearing targets
  //
  for (auto tries = 0; tries < THING_MONST_AI_TRIES; tries++) {
    auto alt_target = middle + bpoint(PCG_RANDOM_RANGE_INCLUSIVE(-5, 5), PCG_RANDOM_RANGE_INCLUSIVE(-5, 5));
    if (is_oob(alt_target)) {
      continue;
    }

    if (thing_vision_can_hear_tile(g, v, l, me, alt_target)) {
      THING_DBG(g, v, l, me, "choose target: can hear something at %d,%d", alt_target.x, alt_target.y);
      if (thing_monst_apply_target_path_if_possible(g, v, l, me, alt_target)) {
        return true;
      }
    }
  }

  THING_DBG(g, v, l, me, "choose target: cannot hear the player");
  return false;
}

//
// Can we chase the player?
//
static auto thing_monst_choose_target_player(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (compiler_unused) {
    thing_can_see_dump(g, v, l, me);
  }

  auto *player_level = game_level_get(g, v, player->level_arr_idx);
  auto *monst_level  = game_level_get(g, v, me->level_arr_idx);
  if (player_level != monst_level) {
    THING_DBG(g, v, l, me, "choose target: different level from player");
    return false;
  }

  //
  // Can the monst hear this tile?
  //
  auto at       = thing_at(g, v, l, me);
  auto target   = thing_at(g, v, l, player);
  auto can_hear = thing_vision_can_hear_tile(g, v, l, me, target);

  //
  // Can the monst see this tile?
  //
  if (! thing_vision_can_see_tile(g, v, l, me, target)) {
    THING_DBG(g, v, l, me, "choose target: cannot see player");

    //
    // No. Can it hear something?
    //
    if (can_hear) {
      THING_DBG(g, v, l, me, "choose target: cannot see, but can hear player");
    } else if (thing_monst_can_hear_player_nearby(g, v, l, me)) {
      THING_DBG(g, v, l, me, "choose target: cannot see, but can hear player nearby");
      return true;
    } else {
      THING_DBG(g, v, l, me, "choose target: cannot see and cannot hear player");
      return false;
    }
  }

  //
  // We can technically see the player. However, they might be hidden.
  //

  //
  // Invisible
  //
  if (thing_is_invisible(g, v, l, player)) {
    //
    // Can the monst see regardless?
    //
    if (! thing_is_able_to_see_invisible(me)) {
      //
      // But silent?
      //
      if (can_hear) {
        THING_DBG(g, v, l, me, "choose target: cannot see invisible, but can hear player");
      } else if (thing_monst_can_hear_player_nearby(g, v, l, me)) {
        THING_DBG(g, v, l, me, "choose target: cannot see invisible, but can hear player nearby");
        return true;
      } else {
        THING_DBG(g, v, l, me, "choose target: cannot see invisible and cannot hear player");

        auto attacked_at = thing_attacked_at(g, v, l, me);
        if (adjacent(attacked_at, at)) {
          if (level_is_player_bool(g, v, l, attacked_at)) {
            THING_DBG(g, v, l, me, "choose target: cannot see invisible but player is still here");
          } else {
            THING_DBG(g, v, l, me, "choose target: cannot see invisible and player is gone");
            return false;
          }
        } else {
          return false;
        }
      }
    }
  }

  return thing_monst_apply_target_path_if_possible(g, v, l, me, target);
}

//
// If not the player, is there something we like
//
static auto thing_monst_choose_best_target(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "choose best target:");
  TRACE_INDENT();

  if (! thing_is_intelligent(me)) {
    return false;
  }

  ThingAi opt       = {};
  opt.prefer_closer = true;
  return thing_monst_ai_target_find(g, v, l, me, opt);
}

//
// Choose somewhere random that we can see
//
static auto thing_monst_choose_something_we_can_wander_to(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "choose wander target");
  TRACE_INDENT();

  ThingAi opt      = {};
  opt.wander       = true;
  opt.prefer_older = true;
  return thing_monst_ai_target_find(g, v, l, me, opt);
}

//
// Return true on a successful move (or a popup asking more info)
//
[[nodiscard]] static auto thing_monst_move_try(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint target, bpoint to) -> bool
{
  THING_DBG(g, v, l, me, "move try");
  TRACE_INDENT();

  auto at = thing_at(g, v, l, me);

  //
  // Check if engulfed
  //
  if (thing_is_engulfed(me)) {
    //
    // Give a chance of escape
    //
    THING_DBG(g, v, l, me, "move try: not possible, engulfed, lunge");
    if (thing_stat_success(g, v, l, me, THING_STAT_LUCK, TARGET_ROLL_ENGULFED)) {
      (void) thing_is_engulfed_try_unset(g, v, l, me);
    } else {
      (void) thing_lunge(g, v, l, me, to);
      return false;
    }
  }

  //
  // Check if ensnared
  //
  if (thing_is_ensnared(me)) {
    //
    // Give a chance of escape
    //
    THING_DBG(g, v, l, me, "move try: not possible, ensnared, lunge");
    if (thing_stat_success(g, v, l, me, THING_STAT_DEX, TARGET_ROLL_ENSNARED)) {
      (void) thing_is_ensnared_try_unset(g, v, l, me);
    } else {
      (void) thing_lunge(g, v, l, me, to);
      return false;
    }
  }

  //
  // This is for spiders that do not move conventionally, but jump
  //
  auto try_to_jump_if_possible = ! thing_is_able_to_move(g, v, l, me);

  //
  // Pirnana does not always move, but jumps sometimes
  //
  if (thing_is_able_to_jump_attack(g, v, l, me)) {
    if (d100() < thing_jump_attack_pct_chance(me)) {
      try_to_jump_if_possible = true;
    }
  }

  //
  // If we cannot move, can we jump
  //
  if (try_to_jump_if_possible) {
    //
    // If we can jump, try to
    //
    if (thing_is_able_to_jump(g, v, l, me) || thing_is_able_to_jump_attack(g, v, l, me)) {
      THING_DBG(g, v, l, me, "move try: cannot move, jump?");

      if (! adjacent(at, to)) {
        switch (thing_assess_tile(g, v, l, to, me)) {
          case THING_ENVIRON_HATES :    break;
          case THING_ENVIRON_DISLIKES : break;
          case THING_ENVIRON_NEUTRAL :  [[fallthrough]];
          case THING_ENVIRON_LIKES :
            THING_DBG(g, v, l, me, "move try: jump to (%d,%d)", to.x, to.y);
            if (thing_jump_to(g, v, l, me, to, false)) {
              return true;
            }
            break;
          case THING_ENVIRON_ENUM_MAX : break;
        }
      }

      //
      // Try to reach the final target
      //
      if (! adjacent(at, target)) {
        switch (thing_assess_tile(g, v, l, target, me)) {
          case THING_ENVIRON_HATES :    break;
          case THING_ENVIRON_DISLIKES : break;
          case THING_ENVIRON_NEUTRAL :  [[fallthrough]];
          case THING_ENVIRON_LIKES :
            THING_DBG(g, v, l, me, "move try: jump to target (%d,%d)", target.x, target.y);
            if (thing_jump_to(g, v, l, me, target, false)) {
              return true;
            }
            break;
          case THING_ENVIRON_ENUM_MAX : break;
        }
      }

      //
      // Jump half way?
      //
      auto middle = (target + to) / 2;
      if (! adjacent(at, middle)) {
        switch (thing_assess_tile(g, v, l, middle, me)) {
          case THING_ENVIRON_HATES :    break;
          case THING_ENVIRON_DISLIKES : break;
          case THING_ENVIRON_NEUTRAL :  [[fallthrough]];
          case THING_ENVIRON_LIKES :
            THING_DBG(g, v, l, me, "move try: jump to middle (%d,%d)", middle.x, middle.y);
            if (thing_jump_to(g, v, l, me, middle, false)) {
              return true;
            }
            break;
          case THING_ENVIRON_ENUM_MAX : break;
        }
      }

      //
      // Try some alternative jump targets
      //
      for (auto tries = 0; tries < 10; tries++) {
        auto const dx         = (int8_t) (PCG_RANDOM_RANGE_INCLUSIVE(-2, 2));
        auto const dy         = (int8_t) (PCG_RANDOM_RANGE_INCLUSIVE(-2, 2));
        auto       alt_target = middle + bpoint(dx, dy);
        THING_DBG(g, v, l, me, "move try (%d): assess alt, middle (%d,%d)", tries, middle.x, middle.y);
        THING_DBG(g, v, l, me, "move try (%d): assess alt, delta (%d,%d)", tries, dx, dy);
        THING_DBG(g, v, l, me, "move try (%d): assess alt (%d,%d)", tries, alt_target.x, alt_target.y);

        if (! adjacent(at, alt_target)) {
          THING_DBG(g, v, l, me, "move try (%d): not adjacent (%d,%d)", tries, alt_target.x, alt_target.y);

          switch (thing_assess_tile(g, v, l, alt_target, me)) {
            case THING_ENVIRON_HATES :    break;
            case THING_ENVIRON_DISLIKES : break;
            case THING_ENVIRON_NEUTRAL :
              THING_DBG(g, v, l, me, "move try (%d): neutral to (%d,%d)", tries, alt_target.x, alt_target.y);
              [[fallthrough]];
            case THING_ENVIRON_LIKES :
              THING_DBG(g, v, l, me, "move try (%d): jump to alt (%d,%d)", tries, alt_target.x, alt_target.y);
              if (thing_jump_to(g, v, l, me, alt_target, false)) {
                return true;
              }
              break;
            case THING_ENVIRON_ENUM_MAX : break;
          }
        }
      }
    }

    //
    // Gave up
    //
    THING_DBG(g, v, l, me, "move try: could not move");
    (void) thing_lunge(g, v, l, me, to);
    return false;
  }

  if (thing_can_move_to_attempt(g, v, l, me, to)) {
    TRACE_INDENT();

    THING_DBG(g, v, l, me, "move try: successfully moved");
    return true;
  }

  if (thing_can_move_to_attempt_by_shoving(g, v, l, me, to)) {
    //
    // Can we shove it out of the way to move?
    //
    THING_DBG(g, v, l, me, "move try: can move to by shoving");
    TRACE_INDENT();

    if (thing_shove_to(g, v, l, me, to)) {
      //
      // Do not step onto the thing we just shoved.
      //
      return level_is_dead_on_shoving(g, v, l, to) == nullptr;
    }
  }

  if (thing_can_move_to_attempt_by_opening(g, v, l, me, to)) {
    //
    // Can we open it allow movement?
    //
    THING_DBG(g, v, l, me, "move try: can move to by opening");
    TRACE_INDENT();

    if (thing_move_to(g, v, l, me, to)) {
      return true;
    }
  }

  if (thing_can_move_to_attempt_by_engulfing(g, v, l, me, to)) {
    //
    // Can we open it allow movement?
    //
    THING_DBG(g, v, l, me, "move try: can move to by engulfing");
    TRACE_INDENT();

    if (thing_move_to(g, v, l, me, to)) {
      return true;
    }
  }

  //
  // Can it jump there?
  //
  if (! adjacent(at, to)) {
    if (thing_jump_to(g, v, l, me, to, false)) {
      return true;
    }
  }

  //
  // Bumped into obstacle
  //
  THING_DBG(g, v, l, me, "move try: did not succeedd");
  (void) thing_lunge(g, v, l, me, to);
  return false;
}

[[nodiscard]] static auto thing_monst_attack(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "monst attack");
  TRACE_INDENT();

  auto target = thing_monst_target(g, v, l, me);
  if (target.is_set == 0U) {
    return false;
  }

  return thing_attack_at(g, v, l, me, target.target_at);
}

//
// Move to the next path on the popped path if it exits.
//
[[nodiscard]] static auto thing_monst_move_to_next(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE();

  auto target = thing_monst_target(g, v, l, me);
  if (target.is_set == 0U) {
    return false;
  }

  THING_DBG(g, v, l, me, "move to next (%s)", to_string(g, v, l, target).c_str());
  TRACE_INDENT();

  auto at = thing_at(g, v, l, me);

  //
  // If already moving, do not pop the next path tile
  //
  if (thing_is_moving(me)) {
    THING_DBG(g, v, l, me, "move to next: already moving");
    return false;
  }

  //
  // Get the next tile to move to
  //
  bpoint nexthop = {};

  if (! thing_move_path_pop(g, v, l, me, nexthop)) {
    //
    // If could not pop, then no path is left
    //
    THING_DBG(g, v, l, me, "move to next: no move path to pop");
    return false;
  }

  THING_DBG(g, v, l, me, "move to next: nexthop (%d,%d)", nexthop.x, nexthop.y);
  TRACE_INDENT();

  //
  // If we have remaining moves and it is not possible to move to the next tile
  // then we pop moves off of the path to see if we can reach any of them
  //
  if (thing_move_path_size(g, v, l, me) != 0) {
    if (thing_can_move_to_ai(g, v, l, me, nexthop)) {
      THING_DBG(g, v, l, me, "nexthop allowed by ai");
    } else {
      THING_DBG(g, v, l, me, "nexthop blocked by ai (remaining path size %d)", thing_move_path_size(g, v, l, me));
      TRACE_INDENT();

      while (thing_move_path_pop(g, v, l, me, nexthop)) {
        THING_DBG(g, v, l, me, "pop nexthop (%d,%d)", nexthop.x, nexthop.y);
        TRACE_INDENT();

        //
        // Need to check the truncated path isn't something we don't like, like lava
        //
        if (thing_can_move_to_ai(g, v, l, me, nexthop)) {
          THING_DBG(g, v, l, me, "nexthop (%d,%d) allowed by ai", nexthop.x, nexthop.y);
          TRACE_INDENT();

          if (adjacent(at, nexthop)) {
            if (thing_move_to(g, v, l, me, nexthop)) {
              THING_DBG(g, v, l, me, "moved to nexthop");
              return false;
            }
          } else {
            if (thing_jump_to(g, v, l, me, nexthop)) {
              //
              // If could jump, then abort the path walk
              //
              if (thing_is_able_to_jump_land_then_pounce(g, v, l, me)) {
                THING_DBG(g, v, l, me, "jumped to nexthop; pounce?");
                return false;
              }

              THING_DBG(g, v, l, me, "jumped to nexthop; stop");
              monst_state_change(g, v, l, me, MONST_STATE_NORMAL);
              return true;
            }
          }
        } else {
          THING_DBG(g, v, l, me, "nexthop (%d,%d) blocked by ai", nexthop.x, nexthop.y);
        }
      }

      //
      // Something was in the way of jumping. Best to stop rather than accidentally
      // walk into a chasm.
      //
      THING_DBG(g, v, l, me, "move to next: not possible, lunge");
      TRACE_INDENT();

      (void) thing_lunge(g, v, l, me, nexthop);
      return false;
    }
  }

  if (! thing_monst_move_try(g, v, l, me, target.target_at, nexthop)) {
    //
    // If could not move, then abort the path walk
    //
    if (level_is_invisible_bool(g, v, l, nexthop, me)) {
      THING_DBG(g, v, l, me, "move to next: could not move due to invisible thing");
      TRACE_INDENT();

      if (thing_attack_at(g, v, l, me, nexthop)) {
        THING_DBG(g, v, l, me, "move to next: could not move due to invisible thing, attacked it");
        TRACE_INDENT();
        thing_monst_target_set(g, v, l, me, nexthop);
        return true;
      }
    }

    THING_DBG(g, v, l, me, "move to next: could not move");
    return false;
  }

  //
  // If we're mid jump already, stop
  //
  if (thing_is_jumping(me)) {
    THING_DBG(g, v, l, me, "move to next: jumping already");
    return true;
  }

  if (! thing_is_able_to_move(g, v, l, me)) {
    THING_DBG(g, v, l, me, "move to next: unable to move");
    (void) thing_lunge(g, v, l, me, nexthop);
    return true;
  }

  if (target.is_set != 0U) {
    if (! thing_is_flying(g, v, l, me) && ! thing_is_levitating(g, v, l, me)) {
      if (thing_is_able_to_jump(g, v, l, me)) {
        //
        // Jump over chasm?
        //
        if (level_is_chasm_bool(g, v, l, nexthop)) {
          return thing_jump_to(g, v, l, me, target.target_at);
        }

        //
        // Jump over lava or something else we hate?
        //
        switch (thing_assess_tile(g, v, l, nexthop, me)) {
          case THING_ENVIRON_HATES :    return thing_jump_to(g, v, l, me, target.target_at);
          case THING_ENVIRON_DISLIKES : break;
          case THING_ENVIRON_NEUTRAL :  break;
          case THING_ENVIRON_LIKES :    break;
          case THING_ENVIRON_ENUM_MAX : break;
        }
      }
    }
  }

  return thing_move_to(g, v, l, me, nexthop);
}

[[nodiscard]] static auto thing_monst_choose_target(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "choose target");
  TRACE_INDENT();

  if (thing_dormant(g, v, l, me) != 0) {
    THING_DBG(g, v, l, me, "choose target: wait, dormant");
    return false;
  }

  if (thing_is_jumping(me)) {
    THING_DBG(g, v, l, me, "choose target: wait for jump to complete");
    return false;
  }

  if (thing_is_follower(g, v, l, me)) {
    THING_DBG(g, v, l, me, "choose target: thing is a follower");
    TRACE_INDENT();
    return thing_follower_choose_target_near_leader(g, v, l, me);
  }

  if (thing_monst_is_over_target_player(g, v, l, me)) {
    THING_DBG(g, v, l, me, "choose target: over player");
    TRACE_INDENT();
    monst_state_change(g, v, l, me, MONST_STATE_CHASING);
    return true;
  }

  bool const flee   = thing_monst_flee_tile(g, v, l, me);
  auto      *player = thing_player(g);

  if (thing_monst_choose_best_target(g, v, l, me)) {
    if (! flee || (player == nullptr) || (thing_monst_target(g, v, l, me).target_at != thing_at(g, v, l, player))) {
      THING_DBG(g, v, l, me, "choose target: found best target");
      TRACE_INDENT();
      monst_state_change(g, v, l, me, MONST_STATE_CHASING);
      return true;
    }
  }

  if (flee) {
    THING_DBG(g, v, l, me, "choose target: hurt, run away");
    return true;
  }

  if (thing_monst_choose_target_player(g, v, l, me)) {
    THING_DBG(g, v, l, me, "choose target: found player target");
    TRACE_INDENT();
    monst_state_change(g, v, l, me, MONST_STATE_CHASING);
    return true;
  }

  if (thing_is_minion(g, v, l, me)) {
    THING_DBG(g, v, l, me, "choose target: one near mob?");
    TRACE_INDENT();

    if (thing_minion_choose_target_near_mob(g, v, l, me)) {
      auto target = thing_monst_target(g, v, l, me);
      THING_DBG(g, v, l, me, "choose target: minion found a target: %s", to_string(g, v, l, target).c_str());
      monst_state_change(g, v, l, me, MONST_STATE_WANDER);
      return true;
    }
  }

  THING_DBG(g, v, l, me, "choose target: one we can see?");
  if (thing_monst_choose_something_we_can_wander_to(g, v, l, me)) {
    auto target = thing_monst_target(g, v, l, me);
    THING_DBG(g, v, l, me, "choose target: monst found a target: %s", to_string(g, v, l, target).c_str());
    TRACE_INDENT();
    monst_state_change(g, v, l, me, MONST_STATE_WANDER);
    return true;
  }

  THING_DBG(g, v, l, me, "choose target: none");

  return false;
}

//
// Called multiple times per tick potentially. If the monster has enough
// move_remaining then it can move or attack again.
//
void thing_monst_event_loop(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  if (thing_is_dead(me)) {
    return;
  }

  if (! level_is_player_level(g, v, l)) {
    return;
  }

  THING_DBG(g, v, l, me, "monst event loop, move_rem %d", thing_move_remaining(g, v, l, me));
  TRACE_INDENT();

  const int player_speed = thing_speed(g, v, l, player);
  auto      rem          = thing_move_remaining(g, v, l, me);
  auto      at           = thing_at(g, v, l, me);
  auto      player_at    = thing_at(g, v, l, player);

  //
  // If we have run out of moves, stop
  //
  if (rem < player_speed) {
    THING_DBG(g, v, l, me, "no more moves this tick, move_rem %d", thing_move_remaining(g, v, l, me));

    //
    // But can we attack even if we cannot move?
    //
    if (rem > 0) {
      if (tp_attack_count_max_per_tick_get(thing_tp(me)) > 1) {
        if (thing_monst_attack(g, v, l, me)) {
          THING_DBG(g, v, l, me, "in between move: attack");
          (void) thing_move_remaining_set(g, v, l, me, 0);
        } else {
          THING_DBG(g, v, l, me, "no attack target set, and at end of move");
        }
      }
    }

    return;
  }

  (void) thing_move_remaining_decr(g, v, l, me, player_speed);

  THING_DBG(g, v, l, me, "move speed remaining %d", thing_move_remaining(g, v, l, me));
  TRACE_INDENT();

  if (compiler_unused) {
    thing_can_see_dump(g, v, l, me);
  }

  //
  // Dormancy tick
  //
  if (thing_dormant(g, v, l, me) != 0) {
    THING_DBG(g, v, l, me, "dormant");
    return;
  }

  //
  // Early state check
  //
  switch (monst_state(g, v, l, me)) {
    case MONST_STATE_INIT : //
      monst_state_change(g, v, l, me, MONST_STATE_NORMAL);
      [[fallthrough]];
    case MONST_STATE_NORMAL :
      {
        THING_DBG(g, v, l, me, "try to attack");
        TRACE_INDENT();

        //
        // A hurt monster that can get away does so instead of attacking
        //
        if (thing_monst_flee_tile(g, v, l, me)) {
          THING_DBG(g, v, l, me, "can flee");
          break;
        }

        if (thing_monst_attack(g, v, l, me)) {
          return;
        }

        THING_DBG(g, v, l, me, "no attack target, choose one");
        TRACE_INDENT();

        (void) thing_monst_choose_target(g, v, l, me);
      }
      break;
    case MONST_STATE_DEAD :
      //
      break;
    case MONST_STATE_CHASING :
      //
      // Might need to rethink the target if it has moved. If we can no longer
      // see the player, keep going as it might have moved and we could be able
      // to see them again.
      //
      if (! thing_monst_choose_target(g, v, l, me)) {
        THING_DBG(g, v, l, me, "lost target, but keep going");
      }
      break;
    case MONST_STATE_WANDER :
      //
      // While wandering, if we see the player, change direction, but keep wandering
      // to the original target if we can't reach them
      //
      if (thing_is_boss(me) || thing_vision_can_see_tile(g, v, l, me, player_at)) {
        if (thing_monst_choose_target(g, v, l, me)) {
          THING_DBG(g, v, l, me, "sighted target");
          monst_state_change(g, v, l, me, MONST_STATE_CHASING);
        }
      }
      break;
    case MONST_STATE_ENUM_MAX : break;
  }

  //
  // Post thinking state check
  //
  auto old_target = thing_monst_target(g, v, l, me);
  switch (monst_state(g, v, l, me)) {
    case MONST_STATE_INIT : //
      break;
    case MONST_STATE_NORMAL : //
      break;
    case MONST_STATE_DEAD :
      //
      break;
    case MONST_STATE_CHASING : [[fallthrough]];
    case MONST_STATE_WANDER :
      //
      // If we are unable to move, or we reach the target, move back to normal state so we can decide what to do.
      //
      if (! thing_monst_move_to_next(g, v, l, me)) {
        if (old_target.is_set != 0U) {
          THING_DBG(g, v, l, me, "end of move, old target (%s)", to_string(g, v, l, old_target).c_str());
        } else {
          THING_DBG(g, v, l, me, "end of move, no old target");
        }

        monst_state_change(g, v, l, me, MONST_STATE_NORMAL);

        //
        // To avoid one move of sitting idle, can we choose a new target and keep on moving?
        //
        at = thing_at(g, v, l, me);

        if ((old_target.is_set != 0U) && ((at == old_target.target_at) || adjacent(at, old_target.target_at))) {
          //
          // We're probably lunging at the player right now. No need to try to move again.
          //
          THING_DBG(g, v, l, me, "end of move: adjacent to target");
          TRACE_INDENT();

          //
          // Can we engulf or eat the target?
          //
          if (thing_can_move_to_attempt_by_engulfing(g, v, l, me, old_target.target_at)) {
            THING_DBG(g, v, l, me, "move try: can engulf adjacent");
            TRACE_INDENT();

            if (thing_move_to(g, v, l, me, old_target.target_at)) {
              break;
            }
          }

          //
          // Can we attack here?
          //
          if (thing_attack_at(g, v, l, me, old_target.target_at)) {
            THING_DBG(g, v, l, me, "end of move: attack");
            break;
          }
          break;
        }

        //
        // Did we get a new target?
        //
        if (! thing_monst_choose_target(g, v, l, me)) {
          break;
        }

        auto new_target = thing_monst_target(g, v, l, me);
        if (new_target.is_set != 0U) {
          THING_DBG(g, v, l, me, "new target (%s)", to_string(g, v, l, new_target).c_str());
          TRACE_INDENT();

          if (old_target.target_at == new_target.target_at) {
            //
            // If it is the same target, do not try to fail to move to the same tile again.
            //
            THING_DBG(g, v, l, me, "same target (%s)", to_string(g, v, l, new_target).c_str());
            monst_state_change(g, v, l, me, MONST_STATE_NORMAL);

            //
            // Can we attack here?
            //
            if (thing_attack_at(g, v, l, me, new_target.target_at)) {
              THING_DBG(g, v, l, me, "end of move: same target, attacked (%s)", to_string(g, v, l, new_target).c_str());
              break;
            }

            THING_DBG(g, v, l, me, "end of move: same target, do not continue (%s)", to_string(g, v, l, new_target).c_str());
            break;
          }

          (void) thing_monst_move_to_next(g, v, l, me);
          THING_DBG(g, v, l, me, "end of move: done");
        } else {
          THING_DBG(g, v, l, me, "end of move, no new target");
        }
      }
      break;
    case MONST_STATE_ENUM_MAX : break;
  }
}

[[nodiscard]] auto monst_state_to_string(MonstState state) -> std::string
{
  TRACE();
  return MonstState_to_string(state);
}

[[nodiscard]] auto monst_state(Gamep g, Levelsp v, Levelp l, Thingp me) -> MonstState
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return MONST_STATE_INIT;
  }

  return ext->_monst_state;
}

void monst_state_change(Gamep g, Levelsp v, Levelp l, Thingp me, MonstState new_state)
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  auto old_state = ext->_monst_state;

  switch (old_state) {
    case MONST_STATE_INIT :
      //
      break;
    case MONST_STATE_DEAD :
      //
      return;
    case MONST_STATE_NORMAL :
      //
      break;
    case MONST_STATE_CHASING :
      //
      break;
    case MONST_STATE_WANDER :
      //
      break;
    case MONST_STATE_ENUM_MAX : break;
  }

  if (ext->_monst_state == new_state) {
    IF_DEBUG { THING_DBG(g, v, l, me, "same state: %s", monst_state_to_string(new_state).c_str()); }
    return;
  }

  //
  // Set here to stop recursion.
  //
  ext->_monst_state = new_state;

  //
  // Why oh why change state
  //
  THING_DBG(g, v, l, me, "state change: %s -> %s", monst_state_to_string(old_state).c_str(), monst_state_to_string(new_state).c_str());

  switch (new_state) {
    case MONST_STATE_INIT :
      //
      break;
    case MONST_STATE_DEAD :
      //
      break;
    case MONST_STATE_NORMAL :
      //
      break;
    case MONST_STATE_CHASING :
      //
      break;
    case MONST_STATE_WANDER :
      //
      break;
    case MONST_STATE_ENUM_MAX : break;
  }
}

//
// Called at the beginning of each tick
//
void thing_monst_tick(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  THING_DBG(g, v, l, me, "monst tick");
  TRACE_INDENT();

  if (thing_is_dead(me)) {
    return;
  }

  if (! thing_is_monst(me)) {
    return;
  }

  if (! level_is_player_level(g, v, l)) {
    return;
  }

  //
  // Give the thing ability to move. This will be decremented each thing_monst_event_loop
  //
  (void) thing_move_remaining_incr(g, v, l, me, thing_speed(g, v, l, me));

  THING_DBG(g, v, l, me, "monst tick, move_rem %d dt %f", thing_move_remaining(g, v, l, me), (double) (me->thing_dt));
  TRACE_INDENT();

  auto start = game_time_ms();
  thing_monst_event_loop(g, v, l, me);
  auto end = game_time_ms();

  THING_DBG(g, v, l, me, "event loop done, took %u ms", end - start);
}

[[nodiscard]] auto thing_is_monst(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(me), is_monst) != 0;
}

[[nodiscard]] auto thing_is_monst1(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(me), is_monst1) != 0;
}

[[nodiscard]] auto thing_is_monst2(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }
  return tp_flag(thing_tp(me), is_monst2) != 0;
}

[[nodiscard]] auto thing_monst_target(Gamep g, Levelsp v, Levelp l, Thingp me) -> ThingTarget
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return {};
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return {};
  }

  return ext->_monst_target;
}

void thing_monst_target_set(Gamep g, Levelsp v, Levelp l, Thingp me, const ThingTarget &val)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  if (val.is_set == 0U) {
    thing_err(g, v, l, me, "target not set: %s", to_string(g, v, l, ext->_monst_target).c_str());
    return;
  }

  ext->_monst_target = val;

  THING_DBG(g, v, l, me, "target set: %s", to_string(g, v, l, ext->_monst_target).c_str());
}

void thing_monst_target_set(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &target_at)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  ext->_monst_target           = {};
  ext->_monst_target.target_at = target_at;
  ext->_monst_target.is_set    = 1U;

  THING_DBG(g, v, l, me, "target set: %s", to_string(g, v, l, ext->_monst_target).c_str());
}

void thing_monst_target_clear(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  ext->_monst_target = {};

  THING_DBG(g, v, l, me, "target clear");
}

[[nodiscard]] auto thing_attacked_at(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return {0, 0};
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return {0, 0};
  }

  return ext->_attacked_at;
}

void thing_attacked_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &val)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  ext->_attacked_at = val;

  if (compiler_unused) {
    THING_DBG(g, v, l, me, "attacked at set: %d,%d", val.x, val.y);
  }
}

[[nodiscard]] auto thing_distance_avoid_target(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return ext->_distance_avoid_target;
}

[[nodiscard]] auto thing_distance_avoid_target_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return ext->_distance_avoid_target = (int8_t) (val);
}

[[nodiscard]] auto thing_distance_avoid_target_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return (ext->_distance_avoid_target = (int8_t) (ext->_distance_avoid_target + val));
}

[[nodiscard]] auto thing_distance_avoid_target_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  if ((int) (ext->_distance_avoid_target) - val <= 0) {
    return ext->_distance_avoid_target = 0;
  }
  return ext->_distance_avoid_target -= (int8_t) (val);
}
