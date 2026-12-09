//
// Copyright goblinhack@gmail.com
//

#ifndef MY_BOSS_COMMON_HPP
#define MY_BOSS_COMMON_HPP

#include "../../my_callstack.hpp"
#include "../../my_color_defs.hpp"
#include "../../my_cpp_template.hpp"
#include "../../my_font.hpp"
#include "../../my_random.hpp"
#include "../../my_thing.hpp"
#include "../../my_thing_callbacks.hpp"
#include "../../my_thing_inlines.hpp"
#include "../../my_tile.hpp"
#include "../../my_tp.hpp"
#include "../../my_tps.hpp"
#include "../../my_types.hpp"
#include "../../my_ui.hpp"

void tp_boss_on_death(Gamep g, Levelsp v, Levelp l, Thingp me, ThingEvent &e);
void tp_boss_on_tick_begin(Gamep g, Levelsp v, Levelp l, Thingp me);

#endif // MY_BOSS_COMMON_HPP
