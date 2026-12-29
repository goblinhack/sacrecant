//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>

[[nodiscard]] auto thing_mana(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  return ext->_mana;
}

[[nodiscard]] auto thing_mana_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if (val > std::numeric_limits< decltype(ext->_mana) >::max()) {
    thing_err(g, v, l, me, "value overflow: %d", val);
    return 0;
  }

  game_request_to_remake_ui_set(g);
  ext->_mana = (int16_t) (val);
  if (ext->_mana_max != 0) {
    ext->_mana = std::min(ext->_mana_max, ext->_mana);
  }

  if (thing_is_player(me)) {
    THING_DBG(g, v, l, me, "mana set to %d", ext->_mana);
  }

  return ext->_mana;
}

[[nodiscard]] auto thing_mana_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  game_request_to_remake_ui_set(g);
  ext->_mana = (int16_t) (ext->_mana + val);
  if (ext->_mana_max != 0) {
    ext->_mana = std::min(ext->_mana_max, ext->_mana);
  }
  return ext->_mana;
}

[[nodiscard]] auto thing_mana_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  game_request_to_remake_ui_set(g);

  if ((int) (ext->_mana) - val <= 0) {
    return ext->_mana = 0;
  }

  return (ext->_mana = (int16_t) (ext->_mana - val));
}

[[nodiscard]] auto thing_mana_max(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  return ext->_mana_max;
}

[[nodiscard]] auto thing_mana_max_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if (val > std::numeric_limits< decltype(ext->_mana_max) >::max()) {
    thing_err(g, v, l, me, "value overflow: %d", val);
    return 0;
  }

  game_request_to_remake_ui_set(g);
  ext->_mana_max = (int16_t) (val);

  //
  // As for health and stamina, a lower max must also bring the current value down. A max of zero means no limit.
  //
  if ((ext->_mana_max != 0) && (ext->_mana > ext->_mana_max)) {
    ext->_mana = ext->_mana_max;
  }

  return ext->_mana_max;
}

[[nodiscard]] auto thing_mana_max_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  game_request_to_remake_ui_set(g);
  return (ext->_mana_max = (int16_t) (ext->_mana_max + val));
}

[[nodiscard]] auto thing_mana_max_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  game_request_to_remake_ui_set(g);

  if ((int) (ext->_mana_max) - val <= 0) {
    return ext->_mana_max = 0;
  }

  ext->_mana_max = (int16_t) (ext->_mana_max - val);
  ext->_mana     = std::min(ext->_mana, ext->_mana_max);

  return ext->_mana_max;
}

auto thing_spell_mana_cost_for(Gamep g, Levelsp v, Levelp l, Thingp spell, Thingp user) -> int
{
  TRACE_DEBUG();

  if (spell == nullptr) {
    no_thing_pointer();
    return 0;
  }

  if (user == nullptr) {
    no_thing_pointer();
    return 0;
  }

  auto cost   = thing_spell_mana_cost(g, v, l, spell);
  auto arcana = thing_spell_arcana(g, v, l, spell);

  //
  // A stat of 20 or more has a modifier over +9, which the table below does not list. Treat it as +9.
  //
  switch (std::clamp(thing_stat_mod(g, v, l, user, arcana), THING_STAT_MOD_MIN, THING_STAT_MOD_MAX)) {
    case THING_STAT_MOD_MIN :
    case -8 :                 cost *= 2; break; // Double the cost
    case -7 :                 cost *= 2; break; // Double the cost
    case -6 :                 cost *= 2; break; // Double the cost
    case -5 :                 cost *= 2; break; // Double the cost
    case -4 :                 break;            // No change in cost
    case -3 :                 break;            // No change in cost
    case -2 :                 break;            // No change in cost
    case -1 :                 break;            // No change in cost
    case 0 :                  break;            // No change in cost
    case 1 :                  break;            // No change in cost
    case 2 :                  break;            // No change in cost
    case 3 :                  break;            // No change in cost
    case 4 :                  break;            // No change in cost
    case 5 :                  cost /= 2; break; // Halve the cost
    case 6 :                  cost /= 2; break; // Halve the cost
    case 7 :                  cost /= 2; break; // Halve the cost
    case 8 :                  cost /= 2; break; // Halve the cost
    case THING_STAT_MOD_MAX : cost /= 2; break; // Halve the cost
  }

  if (cost <= 0) {
    cost = 1;
  }

  return cost;
}

[[nodiscard]] auto thing_spell_mana_cost(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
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

  return ext->_spell_mana_cost;
}

[[nodiscard]] auto thing_spell_mana_cost_set(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  return ext->_spell_mana_cost = (uint8_t) (val);
}

[[nodiscard]] auto thing_spell_mana_cost_incr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  return (ext->_spell_mana_cost = (uint8_t) (ext->_spell_mana_cost + val));
}

[[nodiscard]] auto thing_spell_mana_cost_decr(Gamep g, Levelsp v, Levelp l, Thingp me, int val) -> int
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

  if ((int) (ext->_spell_mana_cost) - val <= 0) {
    return ext->_spell_mana_cost = 0;
  }
  return ext->_spell_mana_cost -= (uint8_t) (val);
}
