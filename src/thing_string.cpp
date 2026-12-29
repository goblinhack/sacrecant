//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game.hpp"
#include "my_level.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

#include <format>
#include <string>

[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return "<no thing>";
  }

  //  log("to_string: thing id %08" PRIX32 "", me->id);

  auto *tp = thing_tp(me);
  if (tp == nullptr) [[unlikely]] {
    no_tp_pointer();
    return "<no tp>";
  }

  auto name = tp_name(tp);
  if ((g != nullptr) && thing_is_player(me)) {
    name = game_player_name_get(g);
  }

  auto at = thing_at(g, v, l, me);

  std::string out
      = /* keep ( */ (std::format("{:08X}"
                                  /* level num                     */ " l{}"
                                  /* tick                          */ " t{:<3}"
                                  /* thing_health                  */ " h{:<3}"
                                  /* at                            */ " @{:2},{:2}"
                                  /* name                          */ "{}"
                                  /* on map                        */ " {}"
                                  /* is_dormant                    */ "{}"
                                  /* is_moving                     */ "{}"
                                  /* is_worn                       */ "{}"
                                  /* is_jumping                    */ "{}"
                                  /* is_levitating                 */ "{}"
                                  /* is_follower                   */ "{}"
                                  /* is_thrown                     */ "{}"
                                  /* is_engulfed                   */ "{}"
                                  /* is_ensnared                   */ "{}"
                                  /* is_carried                    */ "{}"
                                  /* is_dead                       */ "{}"
                                  /* is_sleeping                   */ "{}"
                                  /* is_falling                    */ "{}"
                                  /* is_open                       */ "{}"
                                  /* is_burning                    */ "{}"
                                  /* is_scheduled_for_cleanup      */ "{}",
                                  /* newline */ me->id,
                                  /* newline */ me->level_arr_idx + 1,
                                  /* newline */ me->tick,
                                  /* newline */ thing_health(g, v, l, me),
                                  /* newline */ at.x, at.y,
                                  /* newline */ me->_is_on_map ? "" : "(nomap)",
                                  /* newline */ name,
                                  /* newline */ thing_is_moving(me) ? "/move" : "",
                                  /* newline */ thing_is_worn(me) ? "/worn" : "",
                                  /* newline */ thing_is_jumping(me) ? "/jump" : "",
                                  /* newline */ thing_is_levitating(g, v, l, me) ? "/lev" : "",
                                  /* newline */ thing_is_follower(g, v, l, me) ? "/flwr" : "",
                                  /* newline */ thing_is_thrown(me) ? "/thrw" : "",
                                  /* newline */ thing_is_engulfed(me) ? "/gulf" : "",
                                  /* newline */ thing_is_ensnared(me) ? "/snrd" : "",
                                  /* newline */ thing_is_carried(me) ? "/carr" : "",
                                  /* newline */ thing_is_dead(me) ? "/dead" : "",
                                  /* newline */ (thing_dormant(g, v, l, me) != 0) ? "/dorm" : "",
                                  /* newline */ thing_is_sleeping(me) ? "/zzz" : "",
                                  /* newline */ (thing_is_falling(me) != 0) ? "/fall" : "",
                                  /* newline */ thing_is_open(me) ? "/open" : "",
                                  /* newline */ thing_is_burning(me) ? "/burn" : "",
                                  /* newline */ thing_is_scheduled_for_cleanup(me) ? "/fre" : ""));

  return out;
}

[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, ThingId me) -> std::string
{
  TRACE();

  if (me == 0U) {
    return "";
  }

  auto *it = thing_find_optional(g, v, me);
  if (it == nullptr) {
    return "";
  }

  return to_string(g, v, l, it);
}

//
// This is mainly for error conditions
//
[[nodiscard]] auto to_string(Gamep g, Levelsp v, Thingp me) -> std::string
{
  TRACE();

  if (me == nullptr) {
    no_thing_pointer();
    return "<no thing>";
  }

  //  log("to_string: thing id %08" PRIX32 "", me->id);

  auto at = me->_at;

  std::string out
      = /* keep ( */ (std::format("{:08X}"
                                  /* level num                     */ " l{}"
                                  /* tick                          */ " t{:<3}"
                                  /* thing_health                  */ " h{:<3}"
                                  /* at                            */ " @{:2},{:2}"
                                  /* on map                        */ " {}"
                                  /* is_moving                     */ "{}"
                                  /* is_worn                       */ "{}"
                                  /* is_jumping                    */ "{}"
                                  /* is_thrown                     */ "{}"
                                  /* is_engulfed                   */ "{}"
                                  /* is_ensnared                   */ "{}"
                                  /* is_carried                    */ "{}"
                                  /* is_dead                       */ "{}"
                                  /* is_sleeping                   */ "{}"
                                  /* is_falling                    */ "{}"
                                  /* is_open                       */ "{}"
                                  /* is_burning                    */ "{}"
                                  /* is_scheduled_for_cleanup      */ "{}",
                                  /* newline */ me->id,
                                  /* newline */ me->level_arr_idx + 1,
                                  /* newline */ me->tick,
                                  /* newline */ me->_health,
                                  /* newline */ at.x, at.y,
                                  /* newline */ me->_is_on_map ? "" : "(nomap)",
                                  /* newline */ thing_is_moving(me) ? "/move" : "",
                                  /* newline */ thing_is_worn(me) ? "/worn" : "",
                                  /* newline */ thing_is_jumping(me) ? "/jump" : "",
                                  /* newline */ thing_is_thrown(me) ? "/thrw" : "",
                                  /* newline */ thing_is_engulfed(me) ? "/gulf" : "",
                                  /* newline */ thing_is_ensnared(me) ? "/snrd" : "",
                                  /* newline */ thing_is_carried(me) ? "/carr" : "",
                                  /* newline */ thing_is_dead(me) ? "/dead" : "",
                                  /* newline */ thing_is_sleeping(me) ? "/zzz" : "",
                                  /* newline */ (thing_is_falling(me) != 0) ? "/fall" : "",
                                  /* newline */ thing_is_open(me) ? "/open" : "",
                                  /* newline */ thing_is_burning(me) ? "/burn" : "",
                                  /* newline */ thing_is_scheduled_for_cleanup(me) ? "/fre" : ""));

  return out;
}

[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, ThingEvent &e) -> std::string
{
  TRACE();

  std::string s = "ev:";

  if (! e.reason.empty()) {
    s += " r:'";
    s += e.reason;
    s += "'";
  }

  if (e.event_type != THING_EVENT_NONE) {
    s += " e:";
    s += ThingEventType_to_string(e.event_type);
  }

  if (e.damage != 0) {
    s += " d:";
    s += std::to_string(e.damage);
  }

  if (e.source != nullptr) {
    s += " src:(";
    s += to_string(g, v, l, e.source);
    s += ")";
  }

  return s;
}

[[nodiscard]] auto to_death_reason_string(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e) -> std::string
{
  TRACE();

  std::string s;
  auto       *source = e.source;

  switch (e.event_type) {
    case THING_EVENT_NONE : break;
    case THING_EVENT_FALL : //
      s += "fell to their death";
      break;
    case THING_EVENT_LIFESPAN_EXPIRED : //
      s += "ran out of life";
      break;
    case THING_EVENT_SHOVED : //
      s += "shoved and died";
      break;
    case THING_EVENT_CRUSH_DAMAGE : //
      s += "crushed";
      break;
    case THING_EVENT_THROWN_DAMAGE : //
      s += "pelted";
      break;
    case THING_EVENT_ENGULF_DAMAGE : //
      s += "digested";
      break;
    case THING_EVENT_SPELL_DAMAGE : //
      s += "blasted to bits";
      break;
    case THING_EVENT_POISON_DAMAGE : //
      s += "poisoned";
      break;
    case THING_EVENT_MELEE_DAMAGE : //
      s += "hacked to bits";
      break;
    case THING_EVENT_WATER_DAMAGE : //
      s += "drowned";
      break;
    case THING_EVENT_GAS_DAMAGE : //
      s += "gassed";
      break;
    case THING_EVENT_EXPLOSION_DAMAGE : //
      s += "blown up";
      break;
    case THING_EVENT_FIRE_DAMAGE : //
      s += "burned";
      break;
    case THING_EVENT_ENERGY_DAMAGE : //
      s += "blasted";
      break;
    case THING_EVENT_OPEN : //
      s += "opened";
      break;
    case THING_EVENT_CARRIED : //
      s += "carried";
      break;
    case THING_EVENT_MELT : //
      s += "melted";
      break;
    case THING_EVENT_CARRIED_MERGED : //
      s += "carried-merged";
      break;
    case THING_EVENT_GAME_OVER : //
      s += "became the new even darker dark lord";
      break;
    case THING_EVENT_USER_INITIATED : //
      s += "user initiated";
      break;
    case THING_EVENT_SPAWNED : //
      s += "spawned";
      break;
    case THING_EVENT_LEVITATED : //
      s += "levitated";
      break;
    case THING_EVENT_EATEN : //
      s += "eaten";
      break;
    case THING_EVENT_USED : //
      s += "used";
      break;
    case THING_EVENT_THROWN : //
      s += "thrown";
      break;
    case THING_EVENT_FINI :     [[fallthrough]];
    case THING_EVENT_ENUM_MAX : break;
  }

  //
  // Add some more spice to the message
  //
  if (level_is_lava_bool(g, v, l, thing_at(g, v, l, me)) || ((source != nullptr) && thing_is_lava(source))) {
    s += " in lava";
  } else if (level_is_water_deep_bool(g, v, l, thing_at(g, v, l, me)) || ((source != nullptr) && thing_is_water_deep(source))) {
    s += " in the depths";
  } else if (level_is_water_shallow_bool(g, v, l, thing_at(g, v, l, me)) || ((source != nullptr) && thing_is_water_shallow(source))) {
    s += " in a puddle";
  } else if (level_is_steam_bool(g, v, l, thing_at(g, v, l, me)) || ((source != nullptr) && thing_is_steam(source))) {
    s += " in the steam";
  } else if (level_is_smoke_bool(g, v, l, thing_at(g, v, l, me)) || ((source != nullptr) && thing_is_smoke(source))) {
    s += " in the smoke";
  }

  if (source != nullptr) {
    if ((g != nullptr) && thing_is_player(source)) {
      std::string const name = game_player_name_get(g);
      s += " by " + name;
    } else {
      s += " by " + tp_name_a_or_an(thing_tp(source));
    }
  }

  return s;
}

[[nodiscard]] auto to_string(Gamep g, Levelsp v, Levelp l, const ThingScore &s) -> std::string
{
  TRACE();

  if (s.is_set == 0U) {
    return "";
  }

  if (s.id == 0U) {
    return std::format("target(@{:2},{:2} score {})", s.target_at.x, s.target_at.y, s.score);
  }

  auto it_s = to_string(g, v, l, s.id);
  if (it_s.empty()) {
    return std::format("target(@{:2},{:2} score {})", s.target_at.x, s.target_at.y, s.score);
  }

  return std::format("target({} was at @{:2},{:2} score {})", it_s, s.target_at.x, s.target_at.y, s.score);
}
