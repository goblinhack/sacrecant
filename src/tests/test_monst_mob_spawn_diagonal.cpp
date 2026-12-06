//
// Copyright goblinhack@gmail.com
//

#include "../my_game.hpp"
#include "../my_level.hpp"
#include "../my_main.hpp"
#include "../my_test.hpp"

[[nodiscard]] static auto test_monst_mob_spawn_diagonal(Gamep g, Testp t) -> bool
{
  TEST_LOG(t, "begin");
  TRACE();

  LevelArrIdx const level_num = 0;
  auto              w         = 14;
  auto              h         = 14;

  //
  // How the dungeon starts out, and how we expect it to change
  //
  std::string const start
      = "XXXXXXXXXXXXXX"
        "X............X"
        "X............X"
        "X............X"
        "X............X"
        "X..........x.X"
        "X.@.......xgxX"
        "X..........x.X"
        "X............X"
        "X............X"
        "X............X"
        "X............X"
        "X............X"
        "XXXXXXXXXXXXXX";
  std::string const expect
      = "XXXXXXXXXXXXXX"
        "X............X"
        "X............X"
        "X............X"
        "X............X"
        "X..........xmX"
        "X.@mmm....xgxX"
        "X..........xmX"
        "X............X"
        "X............X"
        "X............X"
        "X............X"
        "X............X"
        "XXXXXXXXXXXXXX";

  //
  // Create the level and start playing
  //
  LevelGenOverrides overrides;
  overrides.o[ 'g' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("haunt_mob"); };
  Levelp  l                 = nullptr;
  Levelsp v                 = game_test_init(g, &l, level_num, w, h, start.c_str(), overrides);

  //
  // The guts of the test
  //
  bool result {};

  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 100; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }

    if ((result = level_match_contents_quiet(g, v, l, t, w, h, expect.c_str()))) {
      break;
    }
  }

  //
  // Check the level contents
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  {
    TRACE();
    if (! (result = level_match_contents(g, v, l, t, w, h, expect.c_str()))) {
      TEST_FAILED(t, "unexpected contents");
      goto exit;
    }
  }

  //
  // Check the tick is as expected
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_monst_mob_spawn_diagonal() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("monst_mob_spawn_diagonal");

  test_callback_set(test, test_monst_mob_spawn_diagonal);

  return true;
}
