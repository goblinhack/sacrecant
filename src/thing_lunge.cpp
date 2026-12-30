//
// Copyright goblinhack@gmail.com
//

#include <algorithm>
#include <cstdint>
#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_game_defs.hpp"
#include "my_main.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_types.hpp"

#include <cstdint>
#include <cstdlib>

static float lunge_amount[ 48 ];

void level_lunge_precalculate(Gamep g)
{
  static const char lunge_map[ (48 * 48) + 1 ]
      // lunge distance -------------------------------->
      = "x                                               " //
        "       x                                        " //
        "              x                                 " //
        "                     x                          " //
        "                            x                   " //
        "                                   x            " //
        "                                          x     " //
        "                                               x" //
        "                                               x" //
        "                                               x" //
        "                                              x " //
        "                                            x   " //
        "                                          x     " //
        "                                        x       " //
        "                                      x         " //
        "                                    x           " //
        "                                  x             " //
        "                                x               " //
        "                              x                 " //
        "                            x                   " //
        "                          x                     " //
        "                        x                       " //
        "                      x                         " //
        "                    x                           " //
        "                  x                             " //
        "                x                               " //
        "              x                                 " //
        "            x                                   " //
        "          x                                     " //
        "        x                                       " //
        "      x                                         " //
        "    x                                           " //
        "   x                                            " //
        "  x                                             " //
        " x                                              " //
        "x                                               " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
        "                                                " //
      ;

  for (auto x = 0; x < 48; x++) {
    for (auto y = 0; y < 48; y++) {
      auto c = lunge_map[ (48 * y) + x ];
      if (c == 'x') {
        if (lunge_amount[ y ] == 0) {
          lunge_amount[ y ] = 0.5F * ((float) (x) / (float) (48));
        }
      }
    }
  }
}

void thing_is_lunging_set(Gamep g, Levelsp v, Levelp l, Thingp me, bool val)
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

  //
  // Once lunge, it is treated as a counter
  //
  if (val) {
    //
    // Start lunge if not doing do
    //
    if ((bool) (ext->_lunge_ms)) {
      return;
    }
  } else {
    //
    // Stop lunge
    //
    if (! (bool) (ext->_lunge_ms)) {
      return;
    }
  }
  ext->_lunge_ms = (uint8_t) ((uint16_t) (val));
}

static auto thing_is_lunging_incr(Gamep g, Levelsp v, Thingp me, int val) -> int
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

  //
  // The step is however long the last frame took, so clamp rather than wrap after a slow frame or a stall
  //
  return (ext->_lunge_ms = (uint8_t) std::min(ext->_lunge_ms + val, (int) UINT8_MAX));
}

//
// Lunging time step
//
void thing_lunge_time_step(Gamep g, Levelsp v, Levelp l, Thingp me, int time_step)
{
  TRACE();

  (void) thing_is_lunging_incr(g, v, me, time_step);

  if (compiler_unused) {
    THING_DBG(g, v, l, me, "lunge incr %u", thing_is_lunging(g, v, me));
  }

  thing_lunge_end_check(g, v, l, me);
}

[[nodiscard]] auto thing_lunge(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &to) -> bool
{
  TRACE();

  if (thing_is_dead(me)) {
    return false;
  }

  if (thing_is_sleeping(me)) {
    return false;
  }

  if (thing_is_moving(me)) {
    return false;
  }

  if (! thing_is_able_to_lunge(me)) {
    return false;
  }

  if (thing_is_lunging(g, v, me) != 0) {
    return false;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (compiler_unused) {
    THING_DBG(g, v, l, me, "lunge to (%d,%d)", to.x, to.y);
  }

  //
  // Set the direction from lunge
  //
  auto at    = thing_at(g, v, l, me);
  auto delta = unit(to - at);
  auto dest  = at + delta;

  thing_set_dir_from_delta(g, v, l, me, delta);

  //
  // Looks odd when a distant argusul lunges
  //
  if (! adjacent(to, at)) {
    return false;
  }

  thing_is_lunging_set(g, v, l, me, true);

  ext->lunge_dir = thing_dir_from_delta(g, v, l, me, dest);

  return true;
}

//
// Check if we're done lunging
//
void thing_lunge_end_check(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  if (thing_is_lunging(g, v, me) >= THING_LUNGE_ANIM_MS) {
    if (compiler_unused) {
      THING_DBG(g, v, l, me, "lunge done");
    }

    thing_is_lunging_set(g, v, l, me, false);
  }
}

void thing_lunge_modify_position(Gamep g, Levelsp v, Levelp l, Thingp me, spoint &tl, spoint &br)
{
  TRACE();

  if (thing_is_lunging(g, v, me) == 0) {
    return;
  }

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  auto dir  = thing_get_direction(ext->lunge_dir);
  auto pct  = (float) (ext->_lunge_ms) / (float) (THING_LUNGE_ANIM_MS);
  auto idxs = ARRAY_SIZE(lunge_amount);
  auto idx  = (int) ((float) (idxs) *pct);

  if (idx >= idxs) {
    return;
  }

  auto const w = (float) (abs(br.x - tl.x));

  float const amount = lunge_amount[ idx ];

  auto off_x = (float) (dir.x) * w * amount;
  auto off_y = (float) (dir.y) * w * amount;

  tl.x += (short) (off_x);
  tl.y += (short) (off_y);
  br.x += (short) (off_x);
  br.y += (short) (off_y);
}
