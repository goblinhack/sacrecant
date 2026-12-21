//
// Copyright goblinhack@gmail.com
//

#include "../my_game.hpp"
#include "../my_level.hpp"
#include "../my_main.hpp"
#include "../my_test.hpp"
#include "../my_thing_inlines.hpp"
#include "../my_wids.hpp"

[[nodiscard]] static auto test_spell_holding_teleport_blocked(Gamep g, Testp t) -> bool
{
  TEST_LOG(t, "begin");
  TRACE();

  LevelArrIdx const level_num = 0;
  auto              w         = 27;
  auto              h         = 7;

  //
  // How the dungeon starts out, and how we expect it to change
  //
  std::string const start
      = "xxxxxxxxxxxxxxxxxxxxxxxxxxx"
        "x.........................x"
        "x.........................x"
        "x.......@.................x"
        "x.........................x"
        "x.........................x"
        "xxxxxxxxxxxxxxxxxxxxxxxxxxx";
  std::string const expect
      = "xxxxxxxxxxxxxxxxxxxxxxxxxxx"
        "x.........................x"
        "x.........................x"
        "x.......@.................x"
        "x.........................x"
        "x.........................x"
        "xxxxxxxxxxxxxxxxxxxxxxxxxxx";

  LevelGenOverrides overrides;
  Levelp            l      = nullptr;
  Levelsp           v      = game_test_init(g, &l, level_num, w, h, start.c_str(), overrides);
  bool              result = true;
  bpoint            target_at;
  Thingp            spell     = nullptr;
  int               use_count = 0;

  const std::initializer_list< std::string > usable_items = {
      "pot_disloc", //
  };

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    TEST_FAILED(t, "no player");
    goto exit;
  }

  (void) thing_mana_set(g, v, l, player, 100);

  target_at = thing_at(g, v, l, player) + bpoint(0, 0);

  spell = thing_spawn(g, v, l, tp_find_mand("spell_holding"), thing_at(g, v, l, player));
  TEST_ASSERT(t, spell, "failed to spawn spell");

  TEST_ASSERT(t, thing_spellbook_add(g, v, l, spell, player), "failed to add spell");

  {
    ThingEvent e = {};

    e.reason                 = "test_spell_holding_teleport_blocked";
    e.event_type             = THING_EVENT_SPELL_DAMAGE;
    e.source                 = player;
    e.spell_info.spell       = spell;
    e.spell_info.target_set  = true;
    e.spell_info.target      = target_at;
    e.spell_info.option_name = "targeted";

    TEST_ASSERT(t, thing_spell_cast_target(g, v, l, &e), "failed to cast spell");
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
  // Wait a bit
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 10; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    (void) player_fire(g, v, l, 1, 0);
    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
    level_dump(g, v, l, w, h);
  }

  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  if (! (result = level_match_contents(g, v, l, t, w, h, expect.c_str()))) {
    TEST_FAILED(t, "unexpected contents");
    goto exit;
  }

  TEST_ASSERT(t, wid_console_find_text(g, "That potion seemed to have no effect"), "did not find console text");

  TEST_ASSERT(t, game_tick_get(g, v) == 11, "final tick counter value");

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_spell_holding_teleport_blocked() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("spell_holding_teleport_blocked");

  test_callback_set(test, test_spell_holding_teleport_blocked);

  return true;
}
