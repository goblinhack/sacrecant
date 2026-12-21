//
// Copyright goblinhack@gmail.com
//

#include "../my_game.hpp"
#include "../my_level.hpp"
#include "../my_level_inlines.hpp"
#include "../my_main.hpp"
#include "../my_test.hpp"
#include "../my_thing_inlines.hpp"

[[nodiscard]] static auto test_pot_invis_player_monst_cannot_see_but_made_sound(Gamep g, Testp t) -> bool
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
      = "xxxxxxx"
        "x....mx"
        "x...xxx"
        "x.....x"
        "x.....x"
        "x@''..x"
        "xxxxxxx";
  std::string const expect1
      = "xxxxxxx"
        "x.....x"
        "x...xxx"
        "x..m..x"
        "x.....x"
        "x..@..x"
        "xxxxxxx";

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
  bool up {};
  bool down {};
  bool left {};
  bool right {};

  int use_count = 0;

  const std::initializer_list< std::string > usable_items = {
      "pot_invis", //
  };

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    TEST_FAILED(t, "no player");
    goto exit;
  }

  if (! thing_carry(g, v, l, player, usable_items)) {
    TEST_FAILED(t, "no item carried");
    goto exit;
  }

  for (;;) {
    bool got_item {};

    FOR_ALL_INVENTORY_ITEMS(g, v, l, player, an_item)
    {
      got_item = true;

      ThingEvent e {
          .reason     = "user used item",           //
          .event_type = THING_EVENT_USER_INITIATED, //
          .source     = player,                     //
      };

      TEST_ASSERT(t, thing_use(g, v, l, player, an_item, e), "failed to use");

      TRACE();
      level_dump(g, v, l, w, h);
      TEST_ASSERT(t, game_event_wait(g), "failed to wait");

      if (! game_wait_for_tick_to_finish(g, v, l)) {
        TEST_FAILED(t, "wait loop failed");
        goto exit;
      }

      use_count++;
    }

    if (! got_item) {
      break;
    }
  }

  TEST_ASSERT(t, use_count == static_cast< int >(usable_items.size()), "did not use expected item amount");

  //
  // Move over the grass.
  //
  {
    TEST_LOG(t, "move player into grass right");
    TRACE();
    up = down = left = right = false;
    right                    = true;

    //
    // Find the player
    //
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    {
      TRACE();
      player = thing_player(g);
      if (player == nullptr) [[unlikely]] {
        TEST_FAILED(t, "no player");
        goto exit;
      }
    }
  }

  //
  // Move right
  //
  {
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    {
      TRACE();
      if (! (result = player_move_request(g, up, down, left, right, false /* fire */))) {
        TEST_FAILED(t, "move failed");
        goto exit;
      }
    }
  }

  //
  // Wait for the end of tick
  //
  {
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    {
      TRACE();
      if (! game_wait_for_tick_to_finish(g, v, l)) {
        TEST_FAILED(t, "wait loop failed");
        goto exit;
      }
    }
  }

  //
  // Move right
  //
  {
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    {
      TRACE();
      if (! (result = player_move_request(g, up, down, left, right, false /* fire */))) {
        TEST_FAILED(t, "move failed");
        goto exit;
      }
    }
  }

  //
  // Wait for the end of tick
  //
  {
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    {
      TRACE();
      if (! game_wait_for_tick_to_finish(g, v, l)) {
        TEST_FAILED(t, "wait loop failed");
        goto exit;
      }
    }
  }

  {
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    for (auto tries = 0; tries < 15; tries++) {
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
  }

  //
  // Check the level contents
  //
  {
    level_dump(g, v, l, w, h);
    TEST_PROGRESS(t);
    {
      TRACE();
      if (! (result = level_match_contents(g, v, l, t, w, h, expect1.c_str()))) {
        TEST_FAILED(t, "unexpected contents");
        goto exit;
      }
    }
  }

  //
  // Check the tick is as expected
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  TEST_ASSERT(t, game_tick_get(g, v) == 18, "final tick counter value");

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_pot_invis_player_monst_cannot_see_but_made_sound() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("pot_invis_player_monst_cannot_see_but_made_sound");

  test_callback_set(test, test_pot_invis_player_monst_cannot_see_but_made_sound);

  return true;
}
