//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_level.hpp"
#include "my_main.hpp"
#include "my_thing.hpp"
#include "my_thing_inlines.hpp"
#include "my_time.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

void level_anim(Gamep g, Levelsp v, Levelp l)
{
  TRACE();

  l->ts = static_cast< uint32_t >(game_time_ms());
  if (! static_cast< bool >(l->last_ts)) {
    l->last_ts = l->ts;
    return;
  }

  auto time_step = l->ts - l->last_ts;
  l->last_ts     = l->ts;

  //
  // Do not use _UNSAFE here - boss animations go wild
  //
  FOR_ALL_THINGS_ON_LEVEL_NO_BREAK(g, v, l, t)
  {
    Tpp tp = thing_tp(t);

    if (compiler_unused) {
      if (thing_is_level_curr_icon(t)) {
        THING_DBG(g, v, l, t, "anim");
      }
    }

    thing_hot_time_step(g, v, l, t, static_cast< int >(time_step));

    if (tp_is_animated(tp)) {
      thing_anim_time_step(g, v, l, t, tp, static_cast< int >(time_step));
    }

    if (thing_is_hit(t) != 0) {
      thing_hit_time_step(g, v, l, t, static_cast< int >(time_step));
    }

    if (thing_is_hidden(t) != 0) {
      thing_hidden_time_step(g, v, l, t, static_cast< int >(time_step));
    }

    if (thing_is_falling(t) != 0) {
      thing_fall_time_step(g, v, l, t, static_cast< int >(time_step));
    }

    if (thing_is_lunging(g, v, t) != 0) {
      thing_lunge_time_step(g, v, l, t, static_cast< int >(time_step));
    }

    if (thing_is_recoiling(g, v, t) != 0) {
      thing_recoil_time_step(g, v, l, t, static_cast< int >(time_step));
    }
  }
}
