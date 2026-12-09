//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game_defs.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_types.hpp"
#include <cinttypes>
#include <cstdint>

//
// Slower version, packed with extra warnings
//
[[nodiscard]] auto thing_find_non_inline(Gamep g, Levelsp v, ThingId id) -> Thingp
{
  TRACE_DEBUG(); // expensive

  ThingIdPacked id_packed = {};
  id_packed.a.val         = id;
  auto arr_index          = id_packed.c.arr_index;

  if (arr_index >= THING_ID_MAX) [[unlikely]] {
    CROAK("thing id %08" PRIX32 " has an out of range array index %" PRIu32, static_cast< uint32_t >(id), static_cast< uint32_t >(arr_index));
  }

  auto *t = &v->thing_body[ arr_index ];

  if ((t->id != id)) [[unlikely]] {
    ThingIdPacked id_found = {};
    id_found.a.val         = t->id;

    CROAK("thing %p found as id %08" PRIX32                      //
          " (level: %" PRIu32                                    //
          " id: %08" PRIX32                                      //
          " entropy: %08" PRIX32                                 //
          "), but entropy mismatch with expected id, %08" PRIX32 //
          " (level: %" PRIu32                                    //
          " id: %08" PRIX32                                      //
          " entropy: %08" PRIX32                                 //
          ")",                                                   //
          (void *) t,
          t->id,                          //
          id_found.b.level_arr_idx,       //
          id_found.b.per_level_thing_id,  //
          id_found.b.entropy,             //
          id,                             //
          id_packed.b.level_arr_idx,      //
          id_packed.b.per_level_thing_id, //
          id_packed.b.entropy);
  }

  return t;
}
