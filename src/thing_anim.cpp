//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game_defs.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_random.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_tile.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"
#include <cstdint>

//
// Assign an initial tile
//
// Or reset back to the first frame
//
void thing_anim_init(Gamep g, Levelsp v, Levelp l, Thingp t, ThingAnimType anim_type)
{
  TRACE();

  Tpp tp = thing_tp(t);

  if (compiler_unused) {
    THING_DBG(g, v, l, t, "thing_anim_init: anim class %s/%d", ThingAnimType_to_string(anim_type).c_str(), anim_type);
  }

  t->anim_index        = 0;
  t->anim_ms_remaining = 0;
  t->anim_type         = anim_type;

  auto ntiles = tp_tiles_size(tp, t->anim_type);
  if (ntiles != 0) {
    uint32_t index = 0;
    if (g_opt_tests) {
      //
      // Tests need to be predictable
      //
      index = PCG_RAND() % static_cast< uint32_t >(ntiles);
    } else {
      //
      // But gameplay needs to be predictable when playing and animation is time based
      //
      index = static_cast< uint32_t >(OS_RAND() % ntiles);
    }
    auto *tile = tp_tiles_get(tp, t->anim_type, static_cast< AnimIndex >(index));
    if (tile != nullptr) {
      t->anim_ms_remaining = static_cast< int16_t >(tile_delay_ms(tile));

      switch (t->anim_type) {
        case THING_ANIM_TYPE_JOIN_BL :
        case THING_ANIM_TYPE_JOIN_BL2 :
        case THING_ANIM_TYPE_JOIN_BLOCK :
        case THING_ANIM_TYPE_JOIN_BOT :
        case THING_ANIM_TYPE_JOIN_BR :
        case THING_ANIM_TYPE_JOIN_BR2 :
        case THING_ANIM_TYPE_JOIN_HORIZ :
        case THING_ANIM_TYPE_JOIN_HORIZ2 :
        case THING_ANIM_TYPE_JOIN_LEFT :
        case THING_ANIM_TYPE_JOIN_NODE :
        case THING_ANIM_TYPE_JOIN_RIGHT :
        case THING_ANIM_TYPE_JOIN_T_1 :
        case THING_ANIM_TYPE_JOIN_T_2 :
        case THING_ANIM_TYPE_JOIN_T_3 :
        case THING_ANIM_TYPE_JOIN_T :
        case THING_ANIM_TYPE_JOIN_T180_1 :
        case THING_ANIM_TYPE_JOIN_T180_2 :
        case THING_ANIM_TYPE_JOIN_T180_3 :
        case THING_ANIM_TYPE_JOIN_T180 :
        case THING_ANIM_TYPE_JOIN_T270_1 :
        case THING_ANIM_TYPE_JOIN_T270_2 :
        case THING_ANIM_TYPE_JOIN_T270_3 :
        case THING_ANIM_TYPE_JOIN_T270 :
        case THING_ANIM_TYPE_JOIN_T90_1 :
        case THING_ANIM_TYPE_JOIN_T90_2 :
        case THING_ANIM_TYPE_JOIN_T90_3 :
        case THING_ANIM_TYPE_JOIN_T90 :
        case THING_ANIM_TYPE_JOIN_TL :
        case THING_ANIM_TYPE_JOIN_TL2 :
        case THING_ANIM_TYPE_JOIN_TOP :
        case THING_ANIM_TYPE_JOIN_TR :
        case THING_ANIM_TYPE_JOIN_TR2 :
        case THING_ANIM_TYPE_JOIN_VERT :
        case THING_ANIM_TYPE_JOIN_VERT2 :
        case THING_ANIM_TYPE_JOIN_X :
        case THING_ANIM_TYPE_JOIN_X1_180 :
        case THING_ANIM_TYPE_JOIN_X1_270 :
        case THING_ANIM_TYPE_JOIN_X1_90 :
        case THING_ANIM_TYPE_JOIN_X1 :
        case THING_ANIM_TYPE_JOIN_X2_180 :
        case THING_ANIM_TYPE_JOIN_X2_270 :
        case THING_ANIM_TYPE_JOIN_X2_90 :
        case THING_ANIM_TYPE_JOIN_X2 :
        case THING_ANIM_TYPE_JOIN_X3_180 :
        case THING_ANIM_TYPE_JOIN_X3 :
        case THING_ANIM_TYPE_JOIN_X4_180 :
        case THING_ANIM_TYPE_JOIN_X4_270 :
        case THING_ANIM_TYPE_JOIN_X4_90 :
        case THING_ANIM_TYPE_JOIN_X4 :
        case THING_ANIM_TYPE_IDLE :
        case THING_ANIM_TYPE_DORMANT :
        case THING_ANIM_TYPE_MOUSE_OVER :
          if (tp_is_animated_sync_first(tp)) {
            //
            // Same first tile e.g. level select tiles, we want to flash in sync and not out of order
            //
            t->anim_index = 0;
          } else {
            //
            // Choose a random first tile. Cannot use animated check here, as things like grass
            // want different tiles, but are not animated.
            //
            uint32_t index_new = 0;
            if (g_opt_tests) {
              //
              // Tests need to be predictable
              //
              index_new = PCG_RANDOM_RANGE_INCLUSIVE(0, ntiles - 1);
            } else {
              //
              // But gameplay needs to be predictable when playing and animation is time based
              //
              index_new = OS_RANDOM_RANGE_INCLUSIVE(0, ntiles - 1);
            }
            t->anim_index = static_cast< AnimIndex >(index_new);
          }
          break;
        case THING_ANIM_TYPE_CURSOR_NORMAL :
        case THING_ANIM_TYPE_CURSOR_NOPATH :
        case THING_ANIM_TYPE_CURSOR_HAZARD :
        case THING_ANIM_TYPE_CURSOR_TARGET :
        case THING_ANIM_TYPE_CURSOR_TARGET_CANNOT_SEE :
        case THING_ANIM_TYPE_CURSOR_TARGET_OUT_OF_RANGE :
        case THING_ANIM_TYPE_CURSOR_WARNING :
        case THING_ANIM_TYPE_OPEN :
        case THING_ANIM_TYPE_DEAD :
        case THING_ANIM_TYPE_BURNT :
          //
          // If changing to a non idle state, we want to usually start at tile 0, e.g. for dead animations
          //
          t->anim_index = 0;
          break;
        case THING_ANIM_TYPE_ENUM_MAX : ERR("unexpected enum"); break;
      }

      tile = tp_tiles_get(tp, t->anim_type, t->anim_index);
      if (tile != nullptr) {
        t->tile_index = tile_global_index(tile);
      }
    }
  }
}

//
// Animation time step
//
void thing_anim_time_step(Gamep g, Levelsp v, Levelp l, Thingp t, Tpp tp, int time_step)
{
  TRACE_DEBUG();

  auto tile_index = t->tile_index;
  if (! static_cast< bool >(tile_index)) {
    return;
  }

  auto *tile = tile_index_to_tile(tile_index);
  if (tile == nullptr) {
    return;
  }

  if (g_opt_tests) {
    if (thing_is_explosion(t)) {
      THING_DBG(g, v, l, t, "anim %s index %d [%s] anim_ms_remaining %u", tile_name(tile).c_str(), t->anim_index,
                ThingAnimType_to_string(t->anim_type).c_str(), t->anim_ms_remaining);
    }
  }

  if (! static_cast< bool >(tile_delay_ms(tile))) {
    return;
  }

  //
  // Decrement the remaining time
  //
  if (t->anim_ms_remaining > 0) {
    t->anim_ms_remaining -= time_step;
    if (t->anim_ms_remaining > 0) {
      return;
    }
  }

  //
  // If this is the final tile in an animation, we may want to remove the thing
  //
  if (tile_is_cleanup_on_end_of_anim(tile)) {
    //
    // Schedule for removal from the map and freeing
    //
    // Could be dead already. Brazier.
    //
    thing_is_scheduled_for_cleanup_set(g, v, l, t);

    //
    // If not dead (beam weapon weapon), make sure it is.
    //
    ThingEvent e {
        .reason     = "by cleanup on end of anim",  //
        .event_type = THING_EVENT_LIFESPAN_EXPIRED, //
    };

    thing_dead(g, v, l, t, e);
    return;
  }

  //
  // Last tile?
  //
  if (tile_is_end_of_anim(tile)) {
    return;
  }

  if (thing_is_beam_weapon(t)) {
    t->anim_index += THING_BEAM_WEAPON_TILES_MAX;
  } else {
    t->anim_index++;
  }

  if (t->anim_index >= tp_tiles_size(tp, t->anim_type)) {
    t->anim_index = 0;
  }

  tile = tp_tiles_get(tp, t->anim_type, t->anim_index);
  if (tile != nullptr) {
    t->tile_index = tile_global_index(tile);

    t->anim_ms_remaining += tile_delay_ms(tile);
    if (t->anim_ms_remaining < 0) {
      t->anim_ms_remaining = static_cast< int16_t >(tile_delay_ms(tile));
    }
  }
}
