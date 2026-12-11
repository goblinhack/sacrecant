//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_fpoint.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_callbacks.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include <vector>

void thing_on_use_weapon_request_set(Tpp tp, thing_on_use_weapon_request_t callback)
{
  TRACE();
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return;
  }
  tp->on_use_weapon_request = callback;
}

[[nodiscard]] auto thing_on_use_weapon_request(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp user) -> Tpp
{
  TRACE();
  auto *tp = thing_tp(me);
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return nullptr;
  }
  if (tp->on_use_weapon_request == nullptr) {
    //
    // Assume success
    //
    return nullptr;
  }

  if (user != nullptr) {
    if (! thing_is_player(user) && ! thing_is_monst(user)) {
      thing_err(g, v, l, user, "unexpected thing for %s", __FUNCTION__);
      return nullptr;
    }
  }

  return tp->on_use_weapon_request(g, v, l, me, user);
}

void thing_on_use_weapon_set(Tpp tp, thing_on_use_weapon_t callback)
{
  TRACE();
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return;
  }
  tp->on_use_weapon = callback;
}

auto thing_on_use_weapon(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp user, const fpoint &target) -> void
{
  TRACE();
  auto *tp = thing_tp(me);
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return;
  }
  if (tp->on_use_weapon == nullptr) {
    //
    // Assume success
    //
    return;
  }

  if (user != nullptr) {
    if (! thing_is_player(user) && ! thing_is_monst(user)) {
      thing_err(g, v, l, user, "unexpected thing for %s", __FUNCTION__);
      return;
    }
  }

  tp->on_use_weapon(g, v, l, me, user, target);
}

void thing_get_weapon_list_set(Tpp tp, thing_get_weapon_list_t callback)
{
  TRACE();
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return;
  }
  tp->get_weapon_list = callback;
}

[[nodiscard]] auto thing_get_weapon_list(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::vector< Tpp >
{
  TRACE();

  std::vector< Tpp > none;

  auto *tp = thing_tp(me);
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return none;
  }
  if (tp->get_weapon_list == nullptr) {
    //
    // Assume success
    //
    return none;
  }

  return tp->get_weapon_list(g, v, l, me);
}

[[nodiscard]] auto thing_fire_at(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp item, Tpp fire_what, const bpoint &target) -> bool
{
  THING_DBG(g, v, l, me, "fire @%d,%d", target.x, target.y);
  TRACE_INDENT();

  //
  // No firing when dead!
  //
  if (thing_is_dead(me)) {
    THING_DBG(g, v, l, me, "fire beam weapon, no as firer dead");
    return false;
  }

  //
  // Decrement charge count if we have a thing. A thing with N charges gets N shots. The shot that uses up
  // the last charge must still be fired, and only then does the thing discharge. Previously the last charge
  // was consumed without firing, so a thing with N charges only fired N-1 times.
  //
  bool discharged_now = false;
  if (item != nullptr) {
    if (thing_charge_count(g, v, l, item) <= 0) {
      //
      // Nothing left to fire with.
      //
      if (thing_is_dead_when_discharged(item)) {
        ThingEvent e {
            .reason     = "by discharging",             //
            .event_type = THING_EVENT_LIFESPAN_EXPIRED, //
        };

        if (thing_is_player(me)) {
          auto the_thing = thing_name_long_The(g, v, l, item);
          topcon("%s disintegrates.", the_thing.c_str());
        }

        thing_dead(g, v, l, item, e);
      }
      return false;
    }

    discharged_now = thing_charge_count_decr(g, v, l, item) <= 0;
  }

  bool fired = true;

  //
  // Fire away!
  //
  if (tp_is_beam_weapon(fire_what)) {
    if (! thing_beam_weapon_fire_at(g, v, l, me, fire_what, target)) {
      fired = false;
    }
  } else if (! thing_proj_launch_at(g, v, l, me, fire_what, target)) {
    fired = false;
  }

  //
  // That was the last charge, so the thing is now spent.
  //
  if (discharged_now && thing_is_dead_when_discharged(item)) {
    ThingEvent e {
        .reason     = "by discharging",             //
        .event_type = THING_EVENT_LIFESPAN_EXPIRED, //
    };

    if (thing_is_player(me)) {
      auto the_thing = thing_name_long_The(g, v, l, item);
      topcon("%s disintegrates.", the_thing.c_str());
    }

    thing_dead(g, v, l, item, e);
  }

  return fired;
}
