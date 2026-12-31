//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_level.hpp"
#include "my_level_ext.hpp"
#include "my_thing.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

//
// Create all treasure levels
//

void levels_treasure(Gamep g)
{
  TRACE();
  levels_treasure1(g);
  levels_treasure2(g);
  levels_treasure3(g);
  levels_treasure4(g);
}
