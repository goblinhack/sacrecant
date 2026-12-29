//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game_defs.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

[[nodiscard]] auto level_to_biome(Gamep g, LevelArrIdx level_arr_idx) -> BiomeType
{
  TRACE();

  if (level_arr_idx <= LEVEL_ARR_IDX_BOSS_1) {
    return BIOME_DUNGEON;
  }
  if (level_arr_idx <= LEVEL_ARR_IDX_BOSS_2) {
    return BIOME_BOGLAND;
  }
  if (level_arr_idx <= LEVEL_ARR_IDX_BOSS_3) {
    return BIOME_NETHERVOID;
  }
  if (level_arr_idx <= LEVEL_ARR_IDX_BOSS_4) {
    return BIOME_GRAVEYARD;
  }
  if (level_arr_idx <= LEVEL_ARR_IDX_BOSS_5) {
    return BIOME_UNDERHELL;
  }
  return BIOME_DUNGEON;
}

[[nodiscard]] auto level_to_biome(Gamep g, Levelsp v, Levelp l) -> BiomeType
{
  TRACE();

  if (l->biome != 0U) {
    return l->biome;
  }
  return level_to_biome(g, l->level_arr_idx);
}
