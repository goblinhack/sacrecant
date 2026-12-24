//
// Copyright goblinhack@gmail.com
//

#include "../my_game.hpp"
#include "../my_level.hpp"
#include "../my_level_inlines.hpp"
#include "../my_main.hpp"
#include "../my_test.hpp"
#include "../my_thing_inlines.hpp"
#include "../my_wids.hpp"

[[nodiscard]] static auto test_monst_eat_food(Gamep g, Testp t) -> bool
{
  TEST_LOG(t, "begin");
  TRACE();

  LevelArrIdx const level_num = 0;
  auto              w         = 7;
  auto              h         = 7;

  //
  // How the dungeon starts out, and how we expect it to change
  //
  std::string const start
      = "XXXXXXX"
        "X.....X"
        "X.....X"
        "X@...mX"
        "X.....X"
        "Xf....X"
        "XXXXXXX";
  std::string const expect1
      = "XXXXXXX"
        "X.....X"
        "X.....X"
        "X@....X"
        "Xm....X"
        "X.....X"
        "XXXXXXX";

  //
  // Create the level and start playing
  //
  LevelGenOverrides overrides;
  overrides.o[ 'm' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("mantisman"); };
  overrides.o[ 'f' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("fairy_cake"); };
  Levelp  l                 = nullptr;
  Levelsp v                 = game_test_init(g, &l, level_num, w, h, start.c_str(), overrides);
  Thingp  monst             = {};
  bool    result {};

  auto *player = thing_player(g);

  //
  // Find the monster
  //
  FOR_ALL_THINGS_AT(g, v, l, it, thing_at(g, v, l, player) + bpoint(4, 0))
  {
    if (thing_is_monst(it)) {
      monst = it;
    }
  }

  TEST_ASSERT(t, monst, "expecting monster");

  (void) thing_health_set(g, v, l, monst, thing_health_max(g, v, l, monst) / 4);

  for (auto tries = 0; tries < 10; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }

    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
  }

  //
  // Check the level contents
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  {
    TRACE();
    if (! (result = level_match_contents(g, v, l, t, w, h, expect1.c_str()))) {
      TEST_FAILED(t, "unexpected contents");
      goto exit;
    }
  }

  TEST_ASSERT(t, wid_console_find_text(g, "The fairy cake is eaten by the mantisman."), "did not find console text");

  //
  // Check the tick is as expected
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  TEST_ASSERT(t, game_tick_get(g, v) == 10, "final tick counter value");

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_monst_eat_food() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("monst_eat_food");

  test_callback_set(test, test_monst_eat_food);

  return true;
}
