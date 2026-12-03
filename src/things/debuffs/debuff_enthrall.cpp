//
// Copyright goblinhack@gmail.com
//

#include "../../my_callstack.hpp"
#include "../../my_main.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_ui.hpp"

static auto tp_debuff_enthrall_detail_get(Gamep g, Levelsp v, Levelp l, Thingp me) -> std::string
{
  TRACE();

  return UI_INFO1_FMT_STR "You are held tight!";
}

void tp_buff_enthrall_on_hook_attached(Gamep g, Levelsp v, Levelp l, Thingp me)
{
  TRACE();

  THING_DBG(g, v, l, me, "enthrall debuff attached");

  (void) thing_leader_spawn_a_follower_at(g, v, l, me, tp_find_random(g, v, l, is_effect_enthrall), thing_at(g, v, l, me));
}

static void tp_buff_enthrall_on_death(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e)
{
  TRACE();

  auto owner = thing_hook_owner_get(g, v, l, me);
  if (! owner) {
    return;
  }

  auto *leader = thing_follower_leader_get(g, v, l, me);
  if (! leader) {
    return;
  }

  if (thing_follower_detach_me_from_leader(g, v, l, owner)) {
    if (thing_is_player(leader)) {
      auto the_thing = thing_name_long_the(g, v, l, me);
      topcon(UI_GOOD_FMT_STR "You lose control of the %s." UI_RESET_FMT, the_thing.c_str());
    }
  }
}

[[nodiscard]] auto tp_load_debuff_enthrall() -> bool
{
  TRACE();

  auto *tp   = tp_load("debuff_enthrall"); // keep as string for scripts
  auto  name = tp_name(tp);

  // begin sort marker1 {
  thing_detail_set(tp, tp_debuff_enthrall_detail_get);
  thing_on_death_set(tp, tp_buff_enthrall_on_death);
  thing_on_hook_attached_set(tp, tp_buff_enthrall_on_hook_attached);
  tp_flag_set(tp, is_able_to_be_a_leader);
  tp_flag_set(tp, is_debuff);
  tp_flag_set(tp, is_enthralled);
  tp_flag_set(tp, is_hook);
  tp_flag_set(tp, is_leader_kill_all_on_death);
  tp_flag_set(tp, is_loggable);
  tp_flag_set(tp, is_memory_ext);
  tp_flag_set(tp, is_tick_on_use);
  tp_flag_set(tp, is_tickable);
  tp_follower_count_max_set(tp, 1);
  tp_lifespan_set(tp, "1d100+100");
  tp_name_short_set(tp, "enthrall");
  tp_stat_set(tp, THING_STAT_DEF, "12");
  // end sort marker1 }

  return true;
}
