//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp" // NOLINT
#include "my_tp.hpp"
#include "my_tp_inlines.hpp"
#include "my_types.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <set>
#include <unordered_set>
#include <utility>
#include <vector>

//
// We don't walk this set, so unordered should be ok
//
static std::unordered_set< uint64_t > temperature_pair_interactions_this_tick;

//
// Reset the map of temperature interactions between pairs of objects
//
void level_temperature_reset(void)
{
  DBG("RESET");
  temperature_pair_interactions_this_tick.clear();
}

//
// Check we only check temperature interactions between pairs of objects once per tick
//
[[nodiscard]] static auto thing_temperature_handle_done_already(Gamep g, Levelsp v, Levelp l, Thingp obstacle, Thingp me) -> bool
{
  auto a = obstacle->id;
  auto b = me->id;

  if (a > b) {
    std::swap(a, b);
  }

  uint64_t const p = (static_cast< uint64_t >(a) << 32) | b;

  if (temperature_pair_interactions_this_tick.contains(p)) {
    return true;
  }

  temperature_pair_interactions_this_tick.insert(p);
  return false;
}

//
// Allow things to return to the initial temperature
//
void level_tick_begin_temperature(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  int x = 0;
  int y = 0;

  LEVEL_DBG(g, v, l, "tick begin temperature");
  TRACE_INDENT();

  FOR_ALL_MAP_POINTS_NO_BREAK(g, v, l, x, y)
  {
    bpoint                p(x, y);
    std::vector< Thingp > things;

    if (compiler_unused) {
      LEVEL_DBG(g, v, l, "handle begin temperature at (%d,%d)", p.x, p.y);
      TRACE_INDENT();
    }

    //
    // Collect all things at this point into a vector
    //
    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, t, p)
    {
      if (! thing_is_physics_temperature(t)) {
        continue;
      }

      //
      // We do not want newly spawned things that occur during the tick to cause
      // interactions else we get explosions that travel in the direction of the loop
      //
      // However, care is needed, so that the player (newly spawned at game creation)
      // if they step into lava on the first move, must be hit.
      //
      if (thing_is_spawned(t)) {
        continue;
      }

      //
      // Ignore burnt grass for example
      //
      if (thing_is_dead(t)) {
        if (! thing_is_blasted_when_dead(t)) {
          continue;
        }
      }

      things.push_back(t);

      //
      // Items can interact too
      //
      FOR_ALL_INVENTORY_ITEMS(g, v, l, t, an_item)
      {
        if (thing_is_physics_temperature(an_item)) {
          things.push_back(an_item);
        }
      }
    }

    //
    // This is emulating returning to ambient temperature
    //
    for (auto *t : things) {
      //
      // It could be dead now.
      //
      if (thing_is_dead(t)) {
        if (! thing_is_blasted_when_dead(t)) {
          continue;
        }
      }

      //
      // Only cool down if not being actively heated.
      //
      if (v->tick - t->tick_temperature_last_change < 5) {
        continue;
      }

      auto       *tp            = thing_tp(t);
      float const Ta            = static_cast< float >(thing_temperature(t));
      float const To            = static_cast< float >(tp_temperature_initial_get(thing_tp(t)));
      float const heat_capacity = tp_temperature_heat_capacity_get(tp);
      float const diff          = Ta - To;
      float const ndiff         = diff * (1.0F - ((HEAT_CAPACITY_MAX - heat_capacity) / HEAT_CAPACITY_MAX));
      int const   Tn            = static_cast< int >(std::floor(Ta - ndiff));

      //
      // No ice yet
      //
      if (static_cast< float >(Tn) > Ta) {
        continue;
      }

      //
      // No need to handle return to temperature
      //
      if (static_cast< float >(Tn) != Ta) {
        THING_DBG(g, v, l, t, "temperature return Ta %f To %f -> %d degrees", static_cast< double >(Ta), static_cast< double >(To), Tn);
        (void) thing_temperature_set(g, v, l, t, Tn);
      }
    }
  }
}

//
// Q is the heat transfer                           watts
// K is the thermal conductivity of the material
// A is the cross-sectional area in                 meters squared
// Thot Tcold the temperatures on either side       degrees
// d is the thickness of the material in meters     meters
//
// For example, if you have a wall with a thermal conductivity of 70 W/m·K, an area of 1 m²,
// a temperature difference of 50°C, and a thickness of 0.05m, the heat transfer would be
// calculated as follows:
//
// Q = K * A * (Thot - Tcold)
//     ----------------------
//              d
//
// Now for the change in temperature:
//
// dT is the change in temperature
// m  is the mass in g
// c  is the heat capacity in units per g
//
// dT = q / (c * m)
// Tfinal = Tinitial + (Q / (m * c))
//
static void thing_heat_exchange(Gamep g, Levelsp v, Levelp l, Thingp a, Thingp b, int &finalT)
{
  TRACE();

  auto       *tpA = thing_tp(a);
  float const Ta  = static_cast< float >(thing_temperature(a));
  float const Tb  = static_cast< float >(thing_temperature(b));

  finalT = static_cast< int >(Ta);

  //
  // If one party is ethereal, no temperature interactions
  //
  if (thing_is_ethereal(g, v, l, a) || thing_is_ethereal(g, v, l, b)) {
    return;
  }

  //
  // No point in having water tiles in the same tile interact
  //
  if (thing_is_water_common(a) && thing_is_water_common(b)) {
    return;
  }

  //
  // Weapons only heat up things they hit.
  //
  // Steam over water is handled as a special case.
  //
  // If we do turn on collision detection, for say water, then the water ends up boiling
  // off too soon. So the hack is just to ignore this case.
  //
  if (thing_is_projectile(a) || thing_is_beam_weapon(a)) {
    //
    // Avoid grass catching fire due to beams
    //
    if (thing_is_flat(b)) {
      return;
    }

    if (! thing_is_collision_detection_enabled(b)) {
      return;
    }
  }

  if (thing_is_projectile(b) || thing_is_beam_weapon(b)) {
    //
    // Avoid grass catching fire due to beams
    //
    if (thing_is_flat(a)) {
      return;
    }

    if (! thing_is_collision_detection_enabled(a)) {
      return;
    }
  }

  if (thing_is_flying(g, v, l, a) || thing_is_levitating(g, v, l, a)) {
    //
    // Avoid lava and water interactions
    //
    if (thing_is_flat(b)) {
      return;
    }
  }

  if (thing_is_flying(g, v, l, b) || thing_is_levitating(g, v, l, b)) {
    //
    // Avoid lava and water interactions
    //
    if (thing_is_flat(a)) {
      return;
    }
  }

  if (Ta == Tb) {
    return;
  }

  if (a->tick_temperature == v->tick) {
    return;
  }

  float const K  = tp_temperature_thermal_conductivity_get(tpA);
  float const c  = tp_temperature_heat_capacity_get(tpA);
  float const A  = 1.0F;
  float const dT = Tb - Ta;
  float const d  = 0.01F;
  float const Q  = (K * A * dT) / d;
  float       m  = static_cast< float >(thing_weight(a));

  //
  // We don't have ice yet
  //
  if (Q < 0) {
    return;
  }

  //
  // Fire has no weight, so give it some so the equations below average the temperatures.
  //
  // Take care not to give too much weight or you end up with steam able to heat up a
  // tile of water, which seems wrong.
  //
  if ((static_cast< int >(m)) == 0) {
    if (thing_is_gaseous(a) || thing_is_projectile(a) || thing_is_beam_weapon(a)) {
      m = 1;
    }
    if ((static_cast< int >(m)) == 0) {
      return;
    }
  }

  float const final_dT = (Q / (m * c));
  finalT               = static_cast< int >(ceilf((Ta) + final_dT));

  IF_DEBUG3
  {
    THING_DBG(g, v, l, a, "a");
    THING_DBG(g, v, l, b, "b");
  }
  THING_DBG(g, v, l, a, "heat exchange: Ta %f Tb %f dT %f K %f m %f c %f Q %f final dT %f => %d", static_cast< double >(Ta), static_cast< double >(Tb), static_cast< double >(dT), static_cast< double >(K), static_cast< double >(m), static_cast< double >(c), static_cast< double >(Q), static_cast< double >(final_dT), finalT);
}

void level_thing_pair_temperature_handle(Gamep g, Levelsp v, Levelp l, Thingp a, Thingp b, const ThingEvent &e)
{
  TRACE();

  //
  // Ensure only one interaction per tick
  //
  if (thing_temperature_handle_done_already(g, v, l, a, b)) {
    return;
  }

  if (thing_is_blasted_when_dead(a) || thing_is_blasted_when_dead(b)) {
    // ok
  } else if (thing_is_dead(a) || thing_is_dead(b)) {
    return;
  }

  //
  // To avoid the player firing a laser and walking into it and receiving damage.
  // We could make the player wait on the laser, but that makes the game feel sluggish.
  //
  if (a == thing_missile_fired_by_get(g, v, l, b)) {
    THING_DBG(g, v, l, a, "ignore for firer");
    THING_DBG(g, v, l, b, "ignore for firer");
    return;
  }
  if (b == thing_missile_fired_by_get(g, v, l, a)) {
    THING_DBG(g, v, l, a, "ignore for firer");
    THING_DBG(g, v, l, b, "ignore for firer");
    return;
  }

  int const Ta = thing_temperature(a);
  int const Tb = thing_temperature(b);

  THING_DBG(g, v, l, a, "temperature pair handle Ta %d", Ta);
  TRACE_INDENT();
  THING_DBG(g, v, l, b, "temperature pair handle Tb %d", Tb);
  TRACE_INDENT();

  //
  // The new temperatures
  //
  int Na = 0;
  thing_heat_exchange(g, v, l, a, b, Na);

  int Nb = 0;
  thing_heat_exchange(g, v, l, b, a, Nb);

  //
  // First step is to mark things as burning and change temperatures
  //
  if (Ta != Na) {
    a->tick_temperature_last_change = v->tick;
    THING_DBG(g, v, l, a, "temperature change (a) %d->%d degrees", Ta, Na);
    TRACE_INDENT();
    thing_temperature_handle(g, v, l, b, a, Na);
  }

  if (Tb != Nb) {
    b->tick_temperature_last_change = v->tick;
    THING_DBG(g, v, l, b, "temperature change (b) %d->%d degrees", Tb, Nb);
    TRACE_INDENT();
    thing_temperature_handle(g, v, l, a, b, Nb);
  }

  //
  // Next step is to apply burning damage if the temperature increases
  //
  // If it decreases (e.g. cooling in water) then no damage.
  //
  if (Na > Ta) {
    thing_temperature_damage_handle(g, v, l, b /* source */, a, Na, e);
  }

  if (Nb > Tb) {
    thing_temperature_damage_handle(g, v, l, a /* source */, b, Nb, e);
  }
}

void level_tick_end_temperature(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  LEVEL_DBG(g, v, l, "tick end temperature");
  TRACE_INDENT();

  int x = 0;
  int y = 0;

  if (l->is_handling_temperature_changes) {
    return;
  }
  l->is_handling_temperature_changes = true;

  FOR_ALL_MAP_POINTS_NO_BREAK(g, v, l, x, y)
  {
    std::vector< Thingp > things;

    //
    // Collect all things at this point into a vector
    //
    bpoint p(x, y);

    if (compiler_unused) {
      LEVEL_DBG(g, v, l, "handle end temperature at (%d,%d)", p.x, p.y);
      TRACE_INDENT();
    }

    FOR_ALL_THINGS_AT_UNSAFE(g, v, l, t, p)
    {
      if (! thing_is_physics_temperature(t)) {
        continue;
      }

      //
      // We do not want newly spawned things that occur during the tick to cause
      // interactions else we get explosions that travel in the direction of the loop
      //
      if (thing_is_spawned(t)) {
        continue;
      }

      //
      // Ignore burnt grass for example
      //
      if (thing_is_dead(t)) {
        if (! thing_is_blasted_when_dead(t)) {
          continue;
        }
      }

      things.push_back(t);

      //
      // Check if the thing needs to pulse
      //
      (void) thing_is_hot_check(g, v, l, t);

      FOR_ALL_INVENTORY_ITEMS(g, v, l, t, an_item)
      {
        if (thing_is_physics_temperature(an_item)) {
          things.push_back(an_item);

          //
          // Check if the thing needs to pulse
          //
          (void) thing_is_hot_check(g, v, l, an_item);
        }
      }
    }

    //
    // Make unique pairs
    //
    std::set< std::pair< Thingp, Thingp > > pairs;

    auto sz = static_cast< int >(things.size());
    for (auto i = 0; i < sz; i++) {
      for (auto j = 0; j < sz; j++) {
        auto *Ti = things[ static_cast< size_t >(i) ];
        auto *Tj = things[ static_cast< size_t >(j) ];
        if (Ti == Tj) {
          continue;
        }

        if (Ti->id > Tj->id) {
          std::swap(Ti, Tj);
        }

        pairs.insert(std::make_pair(Ti, Tj));
      }
    }

    std::vector< std::pair< Thingp, Thingp > > sorted_pairs;
    sorted_pairs.reserve(pairs.size());
    for (auto a_pair : pairs) {
      sorted_pairs.push_back(a_pair);
    }

    IF_DEBUG3
    {
      for (auto a_pair : sorted_pairs) {
        auto *a = a_pair.first;
        auto *b = a_pair.second;

        THING_DBG(g, v, l, a, "A before prio %d", a->_priority + b->_priority);
        THING_DBG(g, v, l, b, "B before");
      }
    }

    //
    // Sort by event priority
    //
    std::ranges::sort(sorted_pairs, [](const std::pair< Thingp, Thingp > &a, const std::pair< Thingp, Thingp > &b) -> bool {
      auto *t1 = a.first;
      auto *t2 = a.second;
      auto *t3 = b.first;
      auto *t4 = b.second;
      return t1->_priority + t2->_priority < t3->_priority + t4->_priority;
    });

    IF_DEBUG3
    {
      for (auto a_pair : sorted_pairs) {
        auto *a = a_pair.first;
        auto *b = a_pair.second;

        THING_DBG(g, v, l, a, "A after prio %d", a->_priority + b->_priority);
        THING_DBG(g, v, l, b, "B after");
      }
    }

    for (auto a_pair : sorted_pairs) {
      auto *a = a_pair.first;
      auto *b = a_pair.second;
      level_thing_pair_temperature_handle(g, v, l, a, b);
    }

    for (auto *t : things) {
      t->tick_temperature = v->tick;
    }
  }

  l->is_handling_temperature_changes = false;
}
