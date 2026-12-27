//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_globals.hpp"
#include "my_level.hpp"
#include "my_level_inlines.hpp" // NOLINT
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp" // NOLINT
#include "my_types.hpp"

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <thread>
#include <vector>

//
// What can monsters see?
//
void level_vision_calculate_all(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  if (((g == nullptr) || (v == nullptr) || (l == nullptr))) [[unlikely]] {
    return;
  }

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    return;
  }

  //
  // If the player is not on the level being lit, then nothing to do
  //
  if (l->level_arr_idx != player->level_arr_idx) {
    return;
  }

  bool use_threads = true;

  std::vector< Thingp > things_to_process;

#if defined(WEB_BUILD) && ! defined(__EMSCRIPTEN_PTHREADS__)
  use_threads = false;
#endif

  //
  // Need the tests to be consistent
  //
  if (g_opt_tests) {
    use_threads = false;
  }

  IF_DEBUG { use_threads = false; }

  //
  // Calculate all lit tiles for non player things
  //
  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK_UNSAFE(g, v, l, t)
  {
    auto max_radius = thing_distance_vision(g, v, l, t);
    if (max_radius == 0) {
      continue;
    }

    if (! g_opt_ascii) {
      if ((thing_is_player(t))) [[unlikely]] {
        continue;
      }
    }

    things_to_process.push_back(t);
  }

  //
  // Share the things out over at most one thread per core; starting a thread for each thing costs
  // more than many of the field of view calculations themselves.
  //
  size_t workers = 1;
  if (use_threads) {
    workers = std::min(things_to_process.size(), (size_t) (std::max(1U, std::thread::hardware_concurrency())));
  }

  std::atomic< size_t > next {0};

  auto thing_thread_function = [ & ]() -> void {
    //
    // 'next' is shared between all the threads. When one thread finishes, it gets the next
    // thing to look at and increases the counter.
    //
    for (size_t i = next++; i < things_to_process.size(); i = next++) {
      thing_vision_calculate(g, v, l, things_to_process[ i ]);
    }
  };

  //
  // Run one per thread, maxxed out by the number of hardware CPUs
  //
  // If threads are not supported, this is a no-op
  //
  std::vector< std::thread > threads;
  for (size_t n = 1; n < workers; n++) {
    threads.emplace_back(thing_thread_function);
  }

  //
  // Run one on the main thread; also handle the non thread case
  //
  thing_thread_function();

  for (auto &t : threads) {
    t.join();
  }
}

//
// Something blocking the fov?
//
[[nodiscard]] auto level_vision_blocker_at(Gamep g, Levelsp v, Levelp l, Thingp me, const bpoint &at) -> bool
{
  FOR_ALL_TPS_AT(g, v, l, it, at)
  {
    if (tp_vision_blocker(g, v, l, me, it)) {
      return true;
    }
  }

  FOR_ALL_THINGS_AT_UNSAFE(g, v, l, it, at)
  {
    if (thing_vision_blocker(g, v, l, me, it)) {
      return true;
    }
  }
  return false;
}
