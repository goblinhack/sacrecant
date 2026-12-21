//
// Copyright goblinhack@gmail.com
//

#include "my_age_map_inlines.hpp"
#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_dmap.hpp"
#include "my_fov_map_inlines.hpp"
#include "my_game_defs.hpp"
#include "my_level_inlines.hpp"
#include "my_main.hpp"
#include "my_random.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <cstdint>
#include <cstring>
#include <utility>

//
// Is this follower attached to a leader?
//
[[nodiscard]] auto thing_follower_leader_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp
{
  if (me == nullptr) {
    return nullptr;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return nullptr;
  }

  if (ext->leader_id == 0U) {
    return nullptr;
  }

  return thing_find(g, v, ext->leader_id);
}

//
// Get the leader of leaders
//
[[nodiscard]] auto thing_follower_top_leader_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> Thingp
{
  Thingp top_leader = {};
  auto  *tmp        = me;

  while (tmp != nullptr) {
    //
    // Get the next leader
    //
    tmp = thing_follower_leader_get(g, v, l, tmp);
    if (tmp == nullptr) {
      break;
    }

    //
    // Save the topmost leader
    //
    top_leader = tmp;

    //
    // Check for loops!
    //
    if (tmp == me) {
      break;
    }
  }

  return top_leader;
}

//
// Is there a shared leader?
//
[[nodiscard]] auto thing_followers_have_same_leader(Gamep g, Levelsp v, Levelp l, Thingp a, Thingp b) -> Thingp
{
  auto *top_leader_a = thing_follower_top_leader_get(g, v, l, a);
  if (top_leader_a == nullptr) {
    return nullptr;
  }

  auto *top_leader_b = thing_follower_top_leader_get(g, v, l, b);
  if (top_leader_b == nullptr) {
    return nullptr;
  }

  if (top_leader_a == top_leader_b) {
    return top_leader_a;
  }

  return nullptr;
}

//
// Get the dmap associated with the leader
//
[[nodiscard]] auto thing_follower_get_leader_dmap(Gamep g, Levelsp v, Levelp l, Thingp me) -> Dmap *
{
  TRACE();

  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (leader == nullptr) {
    return nullptr; // can be normal if detached
  }

  auto *leader_ext = thing_dmap_struct(g, v, leader);
  if (leader_ext == nullptr) {
    return nullptr;
  }

  return &leader_ext->dmap;
}

//
// Detach a follower from its leader
//
[[nodiscard]] auto thing_follower_detach_me_from_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE();

  if (me == nullptr) {
    return false;
  }

  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (leader == nullptr) {
    return false; // can be normal if detached
  }

  THING_DBG(g, v, l, me, "detach me from leader");
  TRACE_INDENT();

  return thing_leader_detach_follower(g, v, l, leader, me);
}

//
// Collect all possible points we could wander to in the given dmap.
// The points are arranged in a radius around the dmap goal, which was
// what was presumably used to create the dmap.
//
[[nodiscard]] static auto thing_follower_get_leader_dmap_target_cand(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint dmap_goal, Dmap *dmap,
                                                                     int radius, bpoint &target) -> bool
{
  TRACE();

  //
  // Look at tiles surrounding the leader for somewhere to wander to
  //
  // Inclusive, so the candidates are symmetric about the goal (-radius .. +radius).
  target.x = static_cast< int8_t >(dmap_goal.x - radius + PCG_RANDOM_RANGE_INCLUSIVE(0, radius * 2));
  target.y = static_cast< int8_t >(dmap_goal.y - radius + PCG_RANDOM_RANGE_INCLUSIVE(0, radius * 2));

  if (is_oob_or_border(target)) [[unlikely]] {
    return false;
  }

  if (target == dmap_goal) {
    return false;
  }

  if (target == thing_at(g, v, l, me)) {
    return false;
  }

  if (std::cmp_greater_equal(dmap->val[ target.x ][ target.y ], radius)) {
    return false;
  }

  if (! thing_can_move_to_ai(g, v, l, me, target)) {
    return false;
  }

  return true;
}

//
// What can we attack for the leader?
//
[[nodiscard]] static auto thing_follower_choose_attack_target_near_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "choose leader target: best");
  TRACE_INDENT();

  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (leader == nullptr) {
    return false;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  THING_DBG(g, v, l, leader, "my leader");
  TRACE_INDENT();

  auto at        = thing_at(g, v, l, me);
  auto leader_at = thing_at(g, v, l, leader);

  auto radius = thing_distance_vision(g, v, l, leader) + 1;
  if (radius == 0) {
    return false;
  }

  bpoint best_target;
  float  best_score = 0;
  float  score      = 0;

  //
  // Could avoid memsetting this by using uninitialized memory but
  // it means the tests are not deterministic
  //
  bool tried[ MAP_WIDTH ][ MAP_HEIGHT ] = {{0}};

  for (auto y = leader_at.y - radius; y <= leader_at.y + radius; y++) {
    for (auto x = leader_at.x - radius; x <= leader_at.x + radius; x++) {
      bpoint const target(x, y);

      if (is_oob(target)) {
        continue;
      }

      if (tried[ target.x ][ target.y ]) {
        continue;
      }
      tried[ target.x ][ target.y ] = true;

      if (target == leader_at) {
        continue;
      }

      if (static_cast< uint32_t >(fov_map_get(&ext->can_see, static_cast< uint8_t >(x), static_cast< uint8_t >(y))) != 0U) {
        score = 2;
      } else if (static_cast< uint32_t >(age_map_get(&ext->has_seen, static_cast< uint8_t >(x), static_cast< uint8_t >(y))) != 0U) {
        score = 1;
      } else {
        continue;
      }

      if (compiler_unused) {
        THING_DBG(g, v, l, me, "choose leader target: consider %d,%d", x, y);
      }

      bool skip {};
      switch (thing_assess_tile(g, v, l, target, me)) {
        case THING_ENVIRON_HATES :    skip = true; break;
        case THING_ENVIRON_DISLIKES : skip = true; break;
        case THING_ENVIRON_NEUTRAL :  break;
        case THING_ENVIRON_LIKES :    score *= 100; break;
        case THING_ENVIRON_ENUM_MAX : break;
      }

      if (skip) {
        THING_DBG(g, v, l, me, "choose leader target: skip");
        continue;
      }

      bool   got_cand = {};
      Thingp cand     = {};

      for (auto *it : thing_attack_cands_get(g, v, l, me, target)) {
        THING_DBG(g, v, l, me, "cand attack: %s", to_string(g, v, l, it).c_str());

        got_cand = true;
        cand     = it;
        score += 200;
        break;
      }

      if (! got_cand) {
        continue;
      }

      auto p = thing_monst_ai_solve(g, v, l, me, at, target);
      if (p.empty()) {
        THING_DBG(g, v, l, me, "cand attack: %s (%d,%d) score %f (no path)", to_string(g, v, l, cand).c_str(), target.x, target.y, static_cast< double >(best_score));
        continue;
      }

      auto leader_distance = distance(leader_at, target);

      score -= leader_distance;

      THING_DBG(g, v, l, me, "cand attack: %s (%d,%d) (leader dist %f) score %f (best %f)", to_string(g, v, l, cand).c_str(), target.x, target.y,
                static_cast< double >(leader_distance), static_cast< double >(score), static_cast< double >(best_score));

      if (score > best_score) {

        if (! thing_move_path_apply(g, v, l, me, p)) {
          THING_DBG(g, v, l, me, "cand attack: %s (%d,%d) score %f (no path to apply)", to_string(g, v, l, cand).c_str(), target.x, target.y,
                    static_cast< double >(best_score));
          continue;
        }

        best_score  = score;
        best_target = target;
        thing_monst_target_set(g, v, l, me, target);
        THING_DBG(g, v, l, me, "best cand attack: %s (%d,%d) score %f", to_string(g, v, l, cand).c_str(), target.x, target.y, static_cast< double >(best_score));
      }
    }
  }

  if (best_score > 0) {
    thing_monst_target_set(g, v, l, me, best_target);
    THING_DBG(g, v, l, me, "chose leader target: best (%d,%d) score %f", best_target.x, best_target.y, static_cast< double >(best_score));
    return true;
  }

  return false;
}

//
// Given a leader, choose somewhere to wander, near the leader.
//
[[nodiscard]] static auto thing_follower_choose_wander_target_near_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "choose wander target: near leader");
  TRACE_INDENT();

  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (leader == nullptr) {
    THING_DBG(g, v, l, me, "choose wander target: no leader");
    return false; // can be normal if detached
  }

  auto *dmap = thing_follower_get_leader_dmap(g, v, l, me);
  if (dmap == nullptr) {
    THING_DBG(g, v, l, me, "choose wander target: no leader dmap");
    return false;
  }

  auto follower_at = thing_at(g, v, l, me);
  auto leader_at   = thing_at(g, v, l, leader);

  //
  // How far to look for a target?
  //
  auto radius = thing_distance_vision(g, v, l, leader) + 1;
  if (radius == 0) {
    THING_DBG(g, v, l, me, "choose wander target: no radius");
    return false;
  }

  //
  // Keep trying to find a target
  //
  bpoint target;
  int    tries = THING_MONST_AI_TRIES;

  while (tries-- > 0) {
    if (! thing_follower_get_leader_dmap_target_cand(g, v, l, me, leader_at, dmap, radius, target)) {
      continue;
    }

    THING_DBG(g, v, l, me, "astar thing_follower_choose_target_near_leader");
    auto p = astar_solve(g, v, l, me, follower_at, target);
    if (p.empty()) {
      continue;
    }

    if (thing_move_path_apply(g, v, l, me, p)) {
      thing_monst_target_set(g, v, l, me, target);
      THING_DBG(g, v, l, me, "chose target: wander around leader");
      return true;
    }
  }

  return false;
}

//
// Given a leader, choose somewhere to wander, near the leader.
//
[[nodiscard]] auto thing_follower_choose_target_near_leader(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  THING_DBG(g, v, l, me, "choose leader target:");
  TRACE_INDENT();

  if (thing_follower_choose_attack_target_near_leader(g, v, l, me)) {
    monst_state_change(g, v, l, me, MONST_STATE_CHASING);
    return true;
  }

  if (thing_follower_choose_wander_target_near_leader(g, v, l, me)) {
    monst_state_change(g, v, l, me, MONST_STATE_WANDER);
    return true;
  }

  return false;
}

//
// Returns true if it is POSSIBLE for this thing to move to this location.
// e.g. it is possible for a chasm or monst to move into a chasm. Does not
// mean the monst wants to do that.
//
// We do not change direction upon this attempt; purely a check only
//
[[nodiscard]] auto thing_follower_can_move_to_possible(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool
{
  TRACE();

  //
  // If a follower, check we're not moving too far from the leader
  //
  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (leader == nullptr) {
    //
    // If unleashed, ignore
    //
    return true;
  }

  if (distance(thing_at(g, v, l, leader), to) > static_cast< float >(thing_distance_follower_from_leader_max(g, v, l, me))) {
    return false;
  }

  return true;
}

[[nodiscard]] auto thing_is_follower(Gamep g, Levelsp v, Levelp l, Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  auto *leader = thing_follower_leader_get(g, v, l, me);
  return leader != nullptr;
}

void thing_is_follower_set(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  //
  // Need to choose new targets
  //
  thing_monst_target_clear(g, v, l, me);
}

[[nodiscard]] auto thing_follower_count_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  auto out = thing_stat_mod(g, v, l, me, THING_STAT_PSI);

  out += ext->_follower_count_max;

  if (out < 0) {
    return 0;
  }
  if (out >= THING_FOLLOWER_MAX) {
    return THING_FOLLOWER_MAX;
  }

  return out;
}

[[nodiscard]] auto thing_follower_count_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if (val > THING_FOLLOWER_MAX) {
    thing_croak(g, v, l, me, "trying to set follower max too high");
    val = THING_FOLLOWER_MAX;
  }

  return ext->_follower_count_max = static_cast< uint8_t >(val);
}

[[nodiscard]] auto thing_follower_count_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if (ext->_follower_count_max + val >= THING_FOLLOWER_MAX) {
    return ext->_follower_count_max = THING_FOLLOWER_MAX;
  }

  return ext->_follower_count_max += val;
}

[[nodiscard]] auto thing_follower_count_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if (static_cast< int >(ext->_follower_count_max) - val <= 0) {
    return ext->_follower_count_max = 0;
  }
  return ext->_follower_count_max -= val;
}

[[nodiscard]] auto thing_distance_follower_from_leader_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  return ext->_distance_follower_from_leader_max;
}

[[nodiscard]] auto thing_distance_follower_from_leader_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  return ext->_distance_follower_from_leader_max = static_cast< int8_t >(val);
}
