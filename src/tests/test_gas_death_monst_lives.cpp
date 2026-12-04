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

[[nodiscard]] static auto test_gas_death_monst_lives(Gamep g, Testp t) -> bool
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
        "X&&&&&X"
        "X&&&&&X"
        "X&&@&mX"
        "X&&&&&X"
        "X&&&&&X"
        "XXXXXXX";
  std::string const expect1
      = "XXXXXXX"
        "X&&&&&X"
        "X&&&&&X"
        "X&&@&.X"
        "X&&&&&X"
        "X&&&&&X"
        "XXXXXXX";

  //
  // Create the level and start playing
  //
  LevelGenOverrides overrides;
  overrides.o[ '&' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("gas_death"); };
  overrides.o[ 'm' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("phantom"); };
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

  //
  // Wait
  //
  for (auto tries = 0; tries < 30; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);

    TEST_ASSERT(t, game_event_wait(g), "failed to wait");

    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }

    if (thing_is_dead(player)) {
      break;
    }
  }

  if (! (result = level_match_contents(g, v, l, t, w, h, expect1.c_str()))) {
    TEST_FAILED(t, "unexpected contents");
    goto exit;
  }

  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK(g, v, l, me)
  {
    if (thing_is_monst(me)) {
      TEST_ASSERT(t, ! thing_is_dead(me), "found dead monst, expecting alive");
    }
  }

  TEST_ASSERT(t, wid_console_find_text(g, "You choke in"), "did not find console text");

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_gas_death_monst_lives() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("gas_death_monst_lives");

  test_callback_set(test, test_gas_death_monst_lives);

  return true;
}
