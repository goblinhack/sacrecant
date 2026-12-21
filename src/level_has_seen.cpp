//
// Copyright goblinhack@gmail.com
//

#include "my_age_map_inlines.hpp"
#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_game_defs.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_types.hpp"

#include <cstdint>

[[nodiscard]] auto level_has_seen(Gamep g, Levelsp v, Levelp l, const bpoint &p) -> bool
{
  TRACE_DEBUG();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  auto *ext = thing_ext_struct(g, v, player);
  if (ext == nullptr) [[unlikely]] {
    return false;
  }

  if (is_oob(p)) [[unlikely]] {
    return false;
  }

  return static_cast< uint32_t >(age_map_get(&ext->has_seen, static_cast< uint8_t >(p.x), static_cast< uint8_t >(p.y))) != 0U;
}

//
// Update all tiles the player has seen.
//
void level_has_seen_update(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  auto *ext = thing_ext_struct(g, v, player);
  if (ext == nullptr) [[unlikely]] {
    return;
  }

  for (auto x = 0; x < MAP_WIDTH; x++) {
    for (auto y = 0; y < MAP_HEIGHT; y++) {
      if (static_cast< uint32_t >(age_map_get(&ext->has_seen, static_cast< uint8_t >(x), static_cast< uint8_t >(y))) != 0U) {
        l->player_has_seen_tile_cache[ x ][ y ] = 1U;
      } else {
        //
        // Not sure about this, as age map will wrap. And do we want to forget about tiles we've seen?
        //
        // l->player_has_seen_tile_cache[ x ][ y ] = 0U;
      }
    }
  }
}
