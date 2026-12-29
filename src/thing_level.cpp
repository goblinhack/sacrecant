//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_game_inlines.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_types.hpp"
#include "my_ui.hpp"

#include <cinttypes>

//
// Return the level of the thing
//
[[nodiscard]] auto thing_level(Gamep g, Levelsp v, Thingp t) -> Levelp
{
  TRACE();

  if (t == nullptr) [[unlikely]] {
    no_thing_pointer();
    return nullptr;
  }

  auto *o = thing_find(g, v, t->id);
  if (t != o) {
    //
    // May not be an error if called from optional find functions
    //
    thing_log(g, v, t, "thing_level: thing mismatch found for id, %p %08" PRIX32 "", (void *) (t), t->id);
    if (o != nullptr) {
      thing_log(g, v, o, "thing_level: thing mismatch found for id, %p %08" PRIX32 " (other)", (void *) (o), o->id);
    }
    return nullptr;
  }

  return game_level_get(g, v, t->level_arr_idx);
}

[[nodiscard]] auto thing_on_same_level_as_player(Gamep g, Levelsp v, Thingp t) -> bool
{
  TRACE();

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return false;
  }

  Levelp player_level = thing_player_level(g);
  if (player_level == nullptr) {
    return false;
  }

  auto *t_level = game_level_get(g, v, t->level_arr_idx);
  return t_level == player_level;
}

//
// Move the thing immediately to the new level entrance
//
void thing_level_warp_to_entrance(Gamep g, Levelsp v, Levelp new_level, Thingp t)
{
  if (t == nullptr) [[unlikely]] {
    return;
  }

  THING_DBG(g, v, new_level, t, "warp to entrance at @%d,%d", new_level->entrance.x, new_level->entrance.y);
  TRACE();

  //
  // Now move to the correct location
  //
  if (! thing_warp_to(g, v, new_level, t, new_level->entrance)) {
    if (thing_is_player(t)) {
      topcon(UI_IMPORTANT_FMT_STR "You seem lost and unable to find the entrance!" UI_RESET_FMT);
    }
  }
}

//
// Move the thing immediately to the new level exit
//
void thing_level_warp_to_exit(Gamep g, Levelsp v, Levelp new_level, Thingp t)
{
  TRACE();

  if (t == nullptr) [[unlikely]] {
    return;
  }

  //
  // Now move to the correct location
  //
  if (! thing_warp_to(g, v, new_level, t, new_level->exit)) {
    if (thing_is_player(t)) {
      topcon(UI_IMPORTANT_FMT_STR "You seem lost and unable to find the exit!" UI_RESET_FMT);
    }
  }
}
