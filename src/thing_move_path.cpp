//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_types.hpp"

#include <cstdint>
#include <utility>
#include <vector>

//
// Remove the move path
//
void thing_move_path_reset(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  ext->move_path.size      = 0;
  ext->move_path.confirmed = 0;
}

//
// Confirm the move path
//
void thing_move_path_confirm(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  if (ext->move_path.size == 0U) {
    return;
  }

  ext->move_path.confirmed = true;
}

//
// Get the move path size
//
[[nodiscard]] auto thing_move_path_size(Gamep g, Levelsp v, Levelp l, Thingp me) -> int
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return 0;
  }

  return ext->move_path.size;
}

//
// Return true if there is a move to pop (and pop it)
//
[[nodiscard]] auto thing_move_path_pop(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint &out) -> bool
{
  bool move_confirmed = {};
  return thing_move_path_pop(g, v, l, me, move_confirmed, out);
}

//
// Return true if there is a move to pop (and pop it)
//
[[nodiscard]] auto thing_move_path_pop(Gamep g, Levelsp v, Levelp l, Thingp me, bool &move_confirmed, bpoint &out) -> bool
{
  TRACE();

  move_confirmed = false;

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (ext->move_path.size == 0) {
    return false;
  }

  out = ext->move_path.points[ 0 ];

  for (int index = 0; index < ext->move_path.size - 1; index++) {
    ext->move_path.points[ index ] = ext->move_path.points[ index + 1 ];
  }
  ext->move_path.size--;

  move_confirmed           = ext->move_path.confirmed;
  ext->move_path.confirmed = false;

  return true;
}

//
// Return true if there is a move to pop (and peek at it)
//
[[nodiscard]] auto thing_move_path_peek(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint &out) -> bool
{
  bool move_confirmed = {};
  return thing_move_path_peek(g, v, l, me, move_confirmed, out);
}

//
// Return true if there is a move to pop (and peek at it)
//
[[nodiscard]] auto thing_move_path_peek(Gamep g, Levelsp v, Levelp l, Thingp me, bool &move_confirmed, bpoint &out) -> bool
{
  TRACE();

  move_confirmed = false;

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (ext->move_path.size == 0) {
    return false;
  }

  //
  // Peek must not modify the path. It used to shift the points down without shrinking the size, which dropped
  // the first step of the path and duplicated the last.
  //
  out = ext->move_path.points[ 0 ];

  move_confirmed = ext->move_path.confirmed;

  return true;
}

//
// Dump the current move path
//
void thing_move_path_dump(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  THING_DBG(g, v, l, me, "move path:");
  TRACE_INDENT();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  for (auto index = 0; std::cmp_less(index, ext->move_path.size); index++) {
    auto p = ext->move_path.points[ index ];
    THING_DBG(g, v, l, me, " - move path [%d] @%d,%d", index, p.x, p.y);
  }
}

//
// Return true if the move path is unchanged
//
auto thing_move_path_identical(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path) -> bool
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (move_path.size() != ext->move_path.size) {
    return false;
  }

  int index {};
  for (auto p : move_path) {
    if (p != ext->move_path.points[ index ]) {
      return false;
    }
    index++;
  }

  return true; // same
}

//
// Copy the given path to the thing
//
static auto thing_move_path_confirmed(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path, const bool confirmed)
    -> bool
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  int index           = 0;
  ext->move_path.size = 0;

  IF_DEBUG2
  {
    THING_DBG(g, v, l, me, "apply path size: %d", (int) (move_path.size()));
    for (auto p : move_path) {
      THING_DBG(g, v, l, me, " - path: (%d,%d)", p.x, p.y);
    }
  }

  for (auto p : move_path) {
    ext->move_path.points[ index ].x = p.x;
    ext->move_path.points[ index ].y = p.y;
#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#endif
    ext->move_path.size = (uint8_t) (++index);
#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif
    if (index >= ARRAY_SIZE(ext->move_path.points)) {
      break;
    }
  }

  ext->move_path.confirmed = confirmed ? 1 : 0;

  return true;
}

//
// Copy the confirmed path to the thing
//
[[nodiscard]] auto thing_move_path_confirmed(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path) -> bool
{
  TRACE();

  return thing_move_path_confirmed(g, v, l, me, move_path, true);
}

//
// Copy the non confirmed path to the thing
//
[[nodiscard]] auto thing_move_path_apply(Gamep g, Levelsp v, Levelp l, Thingp me, const std::vector< bpoint > &move_path) -> bool
{
  TRACE();

  return thing_move_path_confirmed(g, v, l, me, move_path, false);
}

//
// Return true if there is a move to pop.
//
[[nodiscard]] auto thing_move_path_target(Gamep g, Levelsp v, Levelp l, Thingp me, bpoint &out) -> bool
{
  TRACE();

  auto *ext = thing_ext_struct(g, v, me);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (ext->move_path.size == 0) {
    return false;
  }

  out = ext->move_path.points[ ext->move_path.size - 1 ];

  return true;
}
