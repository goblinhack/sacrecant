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

[[nodiscard]] static auto test_throw_item_in_lava(Gamep g, Testp t) -> bool
{
  TEST_LOG(t, "begin");
  TRACE();

  LevelArrIdx const level_num = 0;
  auto              w         = 5;
  auto              h         = 5;

  //
  // How the dungeon starts out, and how we expect it to change
  //
  std::string const start
      = "xxxxx"
        "x.LLL"
        "x@LLL"
        "x.LLL"
        "xxxxx";
  std::string const expect1
      = "xxxxx"
        "x.LLL"
        "x@LLL"
        "x.LLL"
        "xxxxx";

  bool up {};
  bool down {};
  bool left {};
  bool right {};
  bool result = true;

  LevelGenOverrides overrides;
  Levelp            l = nullptr;
  Levelsp           v = game_test_init(g, &l, level_num, w, h, start.c_str(), overrides);
  bpoint            throw_to;
  int               threw_count = 0;

  const std::initializer_list< std::string > items = {
      "horseshoe", //
  };

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    TEST_FAILED(t, "no player");
    goto exit;
  }

  if (! thing_carry(g, v, l, player, items)) {
    TEST_FAILED(t, "no item carried");
    goto exit;
  }

  //
  // Throw all items
  //
  throw_to = thing_at(g, v, l, player) + bpoint(1, 0);

  for (;;) {
    bool got_item {};

    FOR_ALL_INVENTORY_ITEMS(g, v, l, player, an_item)
    {
      got_item = true;
      TEST_ASSERT(t, thing_throw_to(g, v, l, player, an_item, throw_to), "failed to throw");

      TRACE();
      level_dump(g, v, l, w, h);
      TEST_ASSERT(t, game_event_wait(g), "failed to wait");

      if (! game_wait_for_tick_to_finish(g, v, l)) {
        TEST_FAILED(t, "wait loop failed");
        goto exit;
      }

      threw_count++;
    }

    if (! got_item) {
      break;
    }
  }

  TEST_ASSERT(t, threw_count == static_cast< int >(items.size()), "did not throw expected item amount");

  //
  // Wait for it to heat up
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 2; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
  }

  //
  // Move right to collect the horseshoe
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  {
    TEST_LOG(t, "move right");
    TRACE();
    up = down = left = right = false;
    right                    = true;

    if (! (result = player_move_request(g, up, down, left, right, false /* fire */))) {
      TEST_FAILED(t, "move failed");
      goto exit;
    }

    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
  }

  //
  // Move back out of the lava
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  {
    TEST_LOG(t, "move left");
    TRACE();
    up = down = left = right = false;
    left                     = true;

    if (! (result = player_move_request(g, up, down, left, right, false /* fire */))) {
      TEST_FAILED(t, "move failed");
      goto exit;
    }

    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
  }

  //
  // Wait for it to heat up
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 150; tries++) {
    (void) thing_health_set(g, v, l, player, 100);

    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
  }

  FOR_ALL_INVENTORY_ITEMS(g, v, l, player, an_item)
  {
    THING_DBG(g, v, l, an_item, "temp %d", thing_temperature(an_item));

    if (thing_is_hot(an_item)) {
      TEST_FAILED(t, "found a hot item, it should have cooled");
      goto exit;
    }
  }

  TEST_ASSERT(t, wid_console_find_regex(g, "(.*)(You suffer)(.*)(fire damage)(.*)(horseshoe)(.*)"), "did not find console text");

  result = true;

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_throw_item_in_lava() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("throw_item_in_lava");

  test_callback_set(test, test_throw_item_in_lava);

  return true;
}
