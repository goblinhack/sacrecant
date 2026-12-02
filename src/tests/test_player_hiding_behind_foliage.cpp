//
// Copyright goblinhack@gmail.com
//

#include "../my_game.hpp"
#include "../my_level.hpp"
#include "../my_main.hpp"
#include "../my_test.hpp"

[[nodiscard]] static auto test_player_hiding_behind_foliage(Gamep g, Testp t) -> bool
{
  TEST_LOG(t, "begin");
  TRACE();

  LevelArrIdx const level_num = 0;
  auto              w         = 11;
  auto              h         = 11;

  //
  // How the dungeon starts out, and how we expect it to change
  //
  std::string const start
      = "XXXXXXXXXXX"
        "X@``......X"
        "X```......X"
        "X```......X"
        "X.........X"
        "X.........X"
        "X.........X"
        "X.........X"
        "X.........X"
        "X.m.......X"
        "XXXXXXXXXXX";

  //
  // Create the level and start playing
  //
  LevelGenOverrides overrides;
  overrides.o[ 'm' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("kobalos"); };
  Levelp  l                 = nullptr;
  Levelsp v                 = game_test_init(g, &l, level_num, w, h, start.c_str(), overrides);

  //
  // The guts of the test
  //
  bool result {};

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    TEST_FAILED(t, "no player");
    goto exit;
  }

  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 15; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
  }

  TEST_ASSERT(t, thing_health(g, v, l, player) == 100, "expecting specific player health");

  result = true;

  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_player_hiding_behind_foliage() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("player_hiding_behind_foliage");

  test_callback_set(test, test_player_hiding_behind_foliage);

  return true;
}
