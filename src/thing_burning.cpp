//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_dice_rolls.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_tp_inlines.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

void thing_continue_to_burn_check(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto *tp = thing_tp(me);

  if (! thing_is_burning(me)) {
    return;
  }

  //
  // Over water?
  //
  if (level_is_water_deep_bool(g, v, l, thing_at(g, v, l, me))) {
    thing_is_burning_unset(g, v, l, me);

    if (thing_is_player(me)) {
      topcon(UI_GOOD_FMT_STR "You extinguish the flames in the deep water!" UI_RESET_FMT);
    }

    return;
  }

  if (level_is_water_shallow_bool(g, v, l, thing_at(g, v, l, me))) {
    thing_is_burning_unset(g, v, l, me);

    if (thing_is_player(me)) {
      topcon(UI_GOOD_FMT_STR "You extinguish the flames in the cool water!" UI_RESET_FMT);
    }

    if (! level_is_steam_bool(g, v, l, thing_at(g, v, l, me))) {
      (void) thing_spawn(g, v, l, tp_first(is_steam), me);
    }
    return;
  }

  //
  // Good luck
  //
  if (tp_chance_success(tp, THING_CHANCE_CONTINUE_TO_BURN)) {
    //
    // Poor thing
    //
    thing_is_burning_unset(g, v, l, me);

    if (thing_is_player(me)) {
      topcon(UI_GOOD_FMT_STR "You stop burning!" UI_RESET_FMT);
    }
    return;
  }

  //
  // Bad luck
  //
  if (tp_chance_fail(tp, THING_CHANCE_CONTINUE_TO_BURN)) {
    //
    // Spawn more flames?
    //
    if (! thing_is_flying(g, v, l, me) && ! thing_is_levitating(g, v, l, me)) {
      if (thing_is_combustible(me)) {
        if (level_count_is_fire(g, v, l, thing_at(g, v, l, me)) < 2) {
          THING_DBG(g, v, l, me, "spawn additional flames");
          TRACE_INDENT();
          (void) thing_spawn(g, v, l, tp_first(is_fire_normal), me);

          if (thing_is_player(me)) {
            if (thing_is_immune_to(g, v, l, me, THING_EVENT_FIRE_DAMAGE)) {
              topcon(UI_IMPORTANT_FMT_STR "The flames intensify, but you don't care!" UI_RESET_FMT);
            } else {
              topcon(UI_IMPORTANT_FMT_STR "The flames intensify!" UI_RESET_FMT);
            }
          }
        }
      }
    }

    //
    // Don't let the fire age out.
    //
    auto *f = level_is_fire(g, v, l, thing_at(g, v, l, me));
    if (f != nullptr) {
      THING_DBG(g, v, l, me, "keep the fire burning");
      (void) thing_lifespan_incr(g, v, l, f, 2);
    }
  }

  ThingEvent e {
      .reason     = "continue to burn",
      .event_type = THING_EVENT_FIRE_DAMAGE, //
      .damage     = d4(),                    //
  };

  if (level_is_lava_bool(g, v, l, thing_at(g, v, l, me))) {
    //
    // The lava will do enough damage already
    //
  } else if (level_is_fire_bool(g, v, l, thing_at(g, v, l, me))) {
    //
    // The fire will do damage also
    //
  } else if (thing_is_burning(me)) {
    //
    // Apply burning damage
    //
    THING_DBG(g, v, l, me, "apply burning damage");
    TRACE_INDENT();

    thing_damage_apply(g, v, l, me, e);
  }

  if (! level_is_smoke_bool(g, v, l, thing_at(g, v, l, me))) {
    THING_DBG(g, v, l, me, "spawn smoke");
    (void) thing_spawn(g, v, l, tp_first(is_smoke), me);
  }
}

[[nodiscard]] auto thing_is_burning(Thingp me) -> bool
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }
  return me->_is_burning;
}

void thing_is_burning_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  if (thing_is_immune_to(g, v, l, me, THING_EVENT_FIRE_DAMAGE)) {
    THING_DBG(g, v, l, me, "is immune to burning");
    val = false;
  }

  if (me->_is_burning == static_cast< int >(val)) {
    return;
  }

  me->_is_burning = val;

  auto *owner  = thing_owner(g, v, l, me);
  auto *player = thing_player(g);

  if (val) {
    if (thing_is_player(me)) {
      //
      // You start burning
      //
      topcon(UI_IMPORTANT_FMT_STR "You start to burn!" UI_RESET_FMT);
    } else if (owner != nullptr) {
      //
      // A carried item starts burning
      //
      if (thing_is_player(owner)) {
        //
        // Your carried item starts burning
        //
        auto name = thing_name_long(g, v, l, me, TEXT_EXCLUDE_BURNING);
        if (thing_is_metal(me)) {
          topcon(UI_IMPORTANT_FMT_STR "Your %s starts to glow red hot!" UI_RESET_FMT, name.c_str());
        } else {
          topcon(UI_IMPORTANT_FMT_STR "Your %s starts to burn!" UI_RESET_FMT, name.c_str());
        }
      } else if (player != nullptr) {
        //
        // Someone else's carried item starts burning. Can we see it?
        //
        if (thing_vision_can_see_tile(g, v, l, player, thing_at(g, v, l, owner))) {
          auto The_thing = thing_name_apostrophize_The(g, v, l, owner);
          auto name      = thing_name_long(g, v, l, me, TEXT_EXCLUDE_BURNING);
          if (thing_is_metal(me)) {
            topcon(UI_IMPORTANT_FMT_STR "%s %s starts to glow red hot!" UI_RESET_FMT, The_thing.c_str(), name.c_str());
          } else {
            topcon(UI_IMPORTANT_FMT_STR "%s %s starts to burn!" UI_RESET_FMT, The_thing.c_str(), name.c_str());
          }
        }
      }
    } else if (player != nullptr) {
      //
      // An item starts burning. Can we see it?
      //
      if (thing_vision_can_see_tile(g, v, l, player, thing_at(g, v, l, me))) {
        auto the_thing = thing_name_long_The(g, v, l, me, TEXT_EXCLUDE_BURNING);
        if (thing_is_metal(me)) {
          topcon(UI_WARN_FMT_STR "%s starts to glow red hot!" UI_RESET_FMT, the_thing.c_str());
        } else {
          topcon(UI_WARN_FMT_STR "%s starts to burn!" UI_RESET_FMT, the_thing.c_str());
        }
      }
    }

    THING_DBG(g, v, l, me, "is burning set, %u degrees", thing_temperature(me));
  } else {
    //
    // Reset the temperature
    //
    auto *tp = thing_tp(me);
    (void) thing_temperature_set(g, v, l, me, tp_temperature_initial_get(tp));

    THING_DBG(g, v, l, me, "is no longer burning, %u degrees", thing_temperature(me));
  }
}

void thing_is_burning_unset(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE_DEBUG();

  thing_is_burning_set(g, v, l, me, false);
}
