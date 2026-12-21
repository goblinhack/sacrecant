//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_fpoint.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_spoint.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_types.hpp"

[[nodiscard]] auto thing_at(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return bpoint(0, 0);
  }

  if (! thing_is_thrown(me)) {
    if (thing_is_carried(me)) {
      auto *owner = thing_owner(g, v, l, me);
      if (owner != nullptr) {
        return thing_at(g, v, l, owner);
      }
    }
  }

  return make_bpoint(me->_at);
}

[[nodiscard]] auto thing_at_no_owner(Gamep g, Levelsp v, Levelp l, Thingp me) -> bpoint
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return bpoint(0, 0);
  }

  return make_bpoint(me->_at);
}

void thing_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &val)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  auto valf = make_fpoint(val);

  //
  // We need this post teleport, so we update per tile level visibility, else we cannot hear teleport noises
  //
  //
  if (thing_is_player(me)) {
    if (compiler_unused) {
      THING_DBG(g, v, l, me, "tile at %f,%f -> %f,%f", static_cast< double >(me->_at.x), static_cast< double >(me->_at.y), static_cast< double >(valf.x), static_cast< double >(valf.y));
    }

    if (me->_at != valf) {
      l->request_to_update_per_tile_visibility = true;
    }
  }

  me->_at = valf;
}

[[nodiscard]] auto thing_real_at(Gamep g, Levelsp v, Levelp l, Thingp me) -> fpoint
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return fpoint(0, 0);
  }
  return me->_at;
}

void thing_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const fpoint &val)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  //
  // Not sure we need this, it ends up doing updates twice per tick as we do one at the tick end anyway
  //
  if (compiler_unused) {
    if (thing_is_player(me)) {
      if (compiler_unused) {
        THING_DBG(g, v, l, me, "tile at %f,%f -> %f,%f", static_cast< double >(me->_at.x), static_cast< double >(me->_at.y), static_cast< double >(val.x), static_cast< double >(val.y));
      }

      if (me->_at != val) {
        l->request_to_update_per_tile_visibility = true;
      }
    }
  }

  me->_at = val;
}

void thing_pix_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, const spoint &val)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  if (thing_is_light_source(g, v, me) != 0) {
    if (compiler_unused) {
      THING_DBG(g, v, l, me, "pix %d,%d -> %d,%d", me->_curr_pix_at.x, me->_curr_pix_at.y, val.x, val.y);
    }

    if (me->_curr_pix_at != val) {
      l->request_to_update_per_pixel_visibility = true;
    }
  }

  me->_curr_pix_at = val;
}

void thing_pix_at_set(Gamep g, Levelsp v, Levelp l, Thingp me, short x, short y)
{
  TRACE_DEBUG();

  if (me == nullptr) {
    no_thing_pointer();
    return;
  }

  spoint const val(x, y);

  if (thing_is_light_source(g, v, me) != 0) {
    if (compiler_unused) {
      THING_DBG(g, v, l, me, "pix %d,%d -> %d,%d", me->_curr_pix_at.x, me->_curr_pix_at.y, val.x, val.y);
    }

    if (me->_curr_pix_at != val) {
      l->request_to_update_per_pixel_visibility = true;
    }
  }

  me->_curr_pix_at = val;
}
