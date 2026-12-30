//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_random.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp" // NOLINT
#include "my_tp.hpp"
#include "my_types.hpp"

#include <cstring>

//
// How many attackers?
//
[[nodiscard]] auto thing_attacker_count_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE();

  if (me == nullptr) {
    return 0;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return ext->attackers.count;
}

//
// Add a new attacker. If we run out of space, we just reuse a random slot
//
[[nodiscard]] auto thing_attacker_add(Gamep g, Levelsp v, Levelp l, Thingp me, Thingp new_attacker) -> bool
{
  TRACE();

  if (me == nullptr) {
    return false;
  }

  if (! thing_is_able_to_flee(me)) {
    //
    // No point in keeping track of attackers if we can do nothing about it
    //
    return false;
  }

  if (new_attacker == nullptr) {
    thing_err(g, v, l, me, "no attacker to add");
    return false;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    THING_DBG(g, v, l, me, "failed to add %s (no memory)", to_string(g, v, l, new_attacker).c_str());
    no_thing_ext_pointer();
    return false;
  }

  //
  // Look for a free slot
  //
  FOR_ALL_ATTACKER_SLOTS_NO_BREAK(g, v, l, me, slot, existing_attacker)
  {
    //
    // Already known to us?
    //
    if (existing_attacker == new_attacker) {
      return true;
    }

    //
    // If something is at this slot, can we reuse it?
    //
    if (existing_attacker != nullptr) {
      if (thing_level(g, v, existing_attacker) == l) {
        //
        // Same level. Stay vigilant.
        //
        continue;
      }

      //
      // Different level. Replace/forget this monst.
      //
    }

    *slot = {};
    slot->attacker_id = new_attacker->id;
    ext->attackers.count++;

    THING_DBG(g, v, l, me, "add attacker %s", to_string(g, v, l, new_attacker).c_str());
    THING_DBG(g, v, l, new_attacker, "added attacker");

    return true;
  }

  //
  // Look again for a free slot, but for something that is dead
  //
  FOR_ALL_ATTACKER_SLOTS_NO_BREAK(g, v, l, me, slot, existing_attacker)
  {
    if (existing_attacker != nullptr) {
      continue;
    }

    if (! thing_is_dead(existing_attacker)) {
      continue;
    }

    *slot = {};
    slot->attacker_id = new_attacker->id;
    ext->attackers.count++;

    THING_DBG(g, v, l, me, "add attacker %s", to_string(g, v, l, new_attacker).c_str());
    THING_DBG(g, v, l, new_attacker, "added attacker");

    return true;
  }

  //
  // Choose a random slot
  //
  auto slot_index = PCG_RANDOM_RANGE(0, THING_ATTACKER_MAX);
  auto slot       = &ext->attackers.attacker[ slot_index ];
  *slot = {};
  slot->attacker_id = new_attacker->id;

  return false;
}
