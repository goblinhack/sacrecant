//
// Copyright goblinhack@gmail.com
//

#include "../my_game.hpp"
#include "../my_level.hpp"
#include "../my_main.hpp"
#include "../my_test.hpp"
#include "../my_thing_inlines.hpp"
#include "../my_wids.hpp"

[[nodiscard]] static auto test_spell_enthrall_monst(Gamep g, Testp t) -> bool
{
  TEST_LOG(t, "begin");
  TRACE();

  LevelArrIdx const level_num = 0;
  auto              w         = 22;
  auto              h         = 7;

  //
  // How the dungeon starts out, and how we expect it to change
  //
  std::string const start
      = "xxxxxxxxxxxxxxxxxxxxxx"
        "x....................x"
        "x......3...2.........x"
        "x.....@3...2.........x"
        "x......3...2.........x"
        "x....................x"
        "xxxxxxxxxxxxxxxxxxxxxx";
  std::string const expect
      = "xxxxxxxxxxxxxxxxxxxxxx"
        "x..........m.........x"
        "x............m.......x"
        "x.....@.mm...m.......x"
        "x................m...x"
        "x....................x"
        "xxxxxxxxxxxxxxxxxxxxxx";

  LevelGenOverrides overrides;
  overrides.o[ '1' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("phantom"); };
  overrides.o[ '2' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("mantisman"); };
  overrides.o[ '3' ].get_tp = [](char c, bpoint p) -> Tpp { return tp_find_mand("spider_giant"); };
  Levelp     l              = nullptr;
  Levelsp    v              = game_test_init(g, &l, level_num, w, h, start.c_str(), overrides);
  bool       result         = true;
  bpoint     target_at;
  Thingp     spell = nullptr;
  ThingEvent e     = {};

  int dead_mantisman     = 0;
  int spider_count       = 0;
  int spider_giant_count = 0;
  int spider_baby_count  = 0;

  auto *player = thing_player(g);
  if (player == nullptr) [[unlikely]] {
    TEST_FAILED(t, "no player");
    goto exit;
  }

  (void) thing_mana_set(g, v, l, player, 100);

  target_at = thing_at(g, v, l, player) + bpoint(0, 0);

  spell = thing_spawn(g, v, l, tp_find_mand("spell_enthrall_monst"), thing_at(g, v, l, player));
  TEST_ASSERT(t, spell, "failed to spawn spell");

  TEST_ASSERT(t, thing_spellbook_add(g, v, l, spell, player), "failed to add spell");
  e.reason                 = "test_spell_enthrall_monst";
  e.event_type             = THING_EVENT_SPELL_DAMAGE;
  e.source                 = player;
  e.spell_info.spell       = spell;
  e.spell_info.target_set  = true;
  e.spell_info.target      = target_at;
  e.spell_info.option_name = "targeted";

  //
  // Enthrall the monsters
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 20; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
    if (! thing_spell_cast_target(g, v, l, &e)) {
      break;
    }

    TEST_ASSERT(t, game_event_wait(g), "failed to wait");
    if (! game_wait_for_tick_to_finish(g, v, l)) {
      TEST_FAILED(t, "wait loop failed");
      goto exit;
    }
    level_dump(g, v, l, w, h);
  }

  //
  // Wait a bit
  //
  level_dump(g, v, l, w, h);
  TEST_PROGRESS(t);
  for (auto tries = 0; tries < 20; tries++) {
    TEST_LOOP_PROGRESS(t, g, v, l, tries, w, h);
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

  {
    FOR_ALL_THINGS_ON_LEVEL_NO_BREAK(g, v, l, it)
    {
      if (thing_is_dead(it) && thing_is_mantisman(it)) {
        dead_mantisman++;
      }
      if (thing_is_spider(it)) {
        spider_count++;
      }
      if (thing_is_spider_giant(it)) {
        spider_giant_count++;
      }
      if (thing_is_spider_baby(it)) {
        spider_baby_count++;
      }
    }
  }

  result = true;

  TEST_LOG(t, "dead_mantisman: %d", dead_mantisman);
  TEST_LOG(t, "spider_count: %d", spider_count);
  TEST_LOG(t, "spider_giant_count: %d", spider_giant_count);
  TEST_LOG(t, "spider_baby_count: %d", spider_baby_count);

  TEST_ASSERT(t, dead_mantisman == 3, "missing dead mantisman");

  TEST_ASSERT(t, game_tick_get(g, v) == 25, "final tick counter value");

  level_dump(g, v, l, w, h);
  TEST_PASSED(t);
exit:
  TRACE();
  game_cleanup(g);

  return result;
}

[[nodiscard]] auto test_load_spell_enthrall_monst() -> bool // NOLINT
{
  TRACE();

  Testp test = test_load("spell_enthrall_monst");

  test_callback_set(test, test_spell_enthrall_monst);

  return true;
}
