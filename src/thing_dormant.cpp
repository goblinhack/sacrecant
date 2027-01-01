//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

[[nodiscard]] auto thing_dormant(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  return ext->_ticks_to_stay_dormant;
}

[[nodiscard]] auto thing_dormant_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if (thing_is_dead(me)) {
    return ext->_ticks_to_stay_dormant = 0;
  }

  //
  // Setting dormant to zero means no longer dormant, so use the idle animation, as thing_dormant_decr does.
  //
  thing_anim_init(g, v, l, me, (val > 0) ? THING_ANIM_TYPE_DORMANT : THING_ANIM_TYPE_IDLE);

  return ext->_ticks_to_stay_dormant = static_cast<Tick>(val);
}

[[nodiscard]] auto thing_dormant_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  return (ext->_ticks_to_stay_dormant = static_cast<Tick>(ext->_ticks_to_stay_dormant + val));
}

[[nodiscard]] auto thing_dormant_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if ((int) (ext->_ticks_to_stay_dormant) - val <= 0) {
    ext->_ticks_to_stay_dormant = 0;
  } else {
    ext->_ticks_to_stay_dormant -= static_cast<Tick>(val);
  }

  if (ext->_ticks_to_stay_dormant == 0) {
    thing_anim_init(g, v, l, me, THING_ANIM_TYPE_IDLE);
  }

  return ext->_ticks_to_stay_dormant;
}

[[nodiscard]] auto thing_dormant_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  return ext->_ticks_to_stay_dormant_max;
}

[[nodiscard]] auto thing_dormant_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  return ext->_ticks_to_stay_dormant_max = static_cast<Tick>(val);
}

[[nodiscard]] auto thing_dormant_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  return (ext->_ticks_to_stay_dormant_max = static_cast<Tick>(ext->_ticks_to_stay_dormant_max + val));
}

[[nodiscard]] auto thing_dormant_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if ((int) (ext->_ticks_to_stay_dormant_max) - val <= 0) {
    return ext->_ticks_to_stay_dormant_max = 0;
  }
  return ext->_ticks_to_stay_dormant_max -= static_cast<Tick>(val);
}
