//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

[[nodiscard]] auto thing_is_immune_to(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType val) -> bool
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  auto *tp = thing_tp(me);

  FOR_ALL_HOOKS(g, v, l, me, hook)
  {
    if (thing_is_immune_to(g, v, l, hook, val)) {
      return true;
    }
  }

  FOR_ALL_ACTIVE_ITEMS(g, v, l, me, item)
  {
    if (thing_is_transfers_immunity(item)) {
      if (thing_is_immune_to(g, v, l, item, val)) {
        return true;
      }
    }
  }

  return tp_is_immune_to(tp, val);
}

[[nodiscard]] auto thing_is_resistant_to(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEventType val) -> bool
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return false;
  }

  auto *tp = thing_tp(me);

  FOR_ALL_HOOKS(g, v, l, me, hook)
  {
    if (thing_is_resistant_to(g, v, l, hook, val)) {
      return true;
    }
  }

  FOR_ALL_ACTIVE_ITEMS(g, v, l, me, item)
  {
    if (thing_is_transfers_immunity(item)) {
      if (thing_is_resistant_to(g, v, l, item, val)) {
        return true;
      }
    }
  }

  return tp_is_resistant_to(tp, val);
}
