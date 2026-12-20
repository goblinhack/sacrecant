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

  {
    LevelGenOverrides overrides;

    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx    ",
                    /* line */  "xk..........xz...............$Ex    ",
                    /* line */  "x...........x................$$x    ",
                    /* line */  "x.....@.....xpppppppppppppppp..x    ",
                    /* line */  "xx_________xxpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..xxxxx",
                    /* line */  "x...........xpppppppppppppppp..x..Bx",
                    /* line */  "x...........xpppppppppppppppp..s..Zx",
                    /* line */  "x...........xpppppppppppppppp..x..Bx",
                    /* line */  "x.........p.xpppppppppppppppp..xxxxx",
                    /* line */  "x.......p...xpppppppppppppppp..x    ",
                    /* line */  "x.....p.....xpppppppppppppppp..x    ",
                    /* line */  "x...p.......xpppppppppppppppp..x    ",
                    /* line */  "x.p.........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........xpppppppppppppppp..x    ",
                    /* line */  "x...........x..................x    ",
                    /* line */  "x...........x..................x    ",
                    /* line */  "x..........$x..................x    ",
                    /* line */  "x.....xxxxxxx__________________x    ",
                    /* line */  "x.....x....................p..kx    ",
                    /* line */  "x.....x.....$...g.....g...p....x    ",
                    /* line */  "x.....x..................p.....x    ",
                    /* line */  "x.....x.................p......x    ",
                    /* line */  "x.....x.........g.....gp.....$$x    ",
                    /* line */  "xE.k.._.....g.........p......$Ex    ",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx    ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.xxxxx.x.......x.......x",
                    /* line */  "x......x....zx.x...............x",
                    /* line */  "x..@...xxxxxxx.x...............x",
                    /* line */  "x..............x...............x",
                    /* line */  "x..............x......gxg......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x..m...x.......x.......x.......x",
                    /* line */  "x......xg......x......gx.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x....m.xg......xg......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......xg.....gx",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "xm....mx.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x......gx.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x.......x.......x.......x",
                    /* line */  "x......x......gx.......x.......x",
                    /* line */  "xmmmmmmx...............x.......x",
                    /* line */  "xmmmmmmxg.............gx...E...x",
                    /* line */  "x$....$x$g...........g$x$.....$x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$..$xppppppx.....x....$x$....Ex",
                    /* line */  "x...._ppppppx..g.....g..x......x",
                    /* line */  "x...._ppppppx...........x......x",
                    /* line */  "x...._ppppppx...........x......x",
                    /* line */  "xk...xppppppx.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x...CCCCCC...x",
                    /* line */  "x....x......x.....x...CCCCCC...x",
                    /* line */  "x....x......x.....x...CC..CC...x",
                    /* line */  "x....x......x.....x...CC.zCC...x",
                    /* line */  "x....x......x.....x...CC..CC...x",
                    /* line */  "x....x......x.....x...CCxCCC...x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x......x.....x.....x......x",
                    /* line */  "x....x$.....x....$x.....x$.....x",
                    /* line */  "x....x............x............x",
                    /* line */  "x.@..x...g.....g..x........g...x",
                    /* line */  "x....x............x............x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................x",
                    /* line */  "x..@...........................x",
                    /* line */  "x..........................g...x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxx...x",
                    /* line */  "x..........................x...x",
                    /* line */  "x..........................x...x",
                    /* line */  "x.......g..................x...x",
                    /* line */  "x...xxxxxxxxxxxxxxxxxxxx...x...x",
                    /* line */  "x...x............g.....x...x...x",
                    /* line */  "x...x..................xg..x..gx",
                    /* line */  "x..gx......g...........x...x...x",
                    /* line */  "x...x...xxxxxxxxxxxx...x...x...x",
                    /* line */  "x...x...x..........x...x...x...x",
                    /* line */  "x...x..gx..........xg..x...x...x",
                    /* line */  "x...x...x..........x...x...x...x",
                    /* line */  "x...x...x...x______x...x...x...x",
                    /* line */  "x...x...x...x......x...x...x...x",
                    /* line */  "x...x...x...x......x...x...xg..x",
                    /* line */  "x...x...x...xz$...Ex..gx...x...x",
                    /* line */  "x...xg..x...xxxxxxxx...x..gx...x",
                    /* line */  "x...x...xg.............x...x...x",
                    /* line */  "x...x...x$g............x...x...x",
                    /* line */  "xg..x...xxxxxxxxxxxxxxxx...x...x",
                    /* line */  "x...x......................x...x",
                    /* line */  "x...xg.....................x...x",
                    /* line */  "x...x$g....................x...x",
                    /* line */  "x...xxxxxxxxxxxxxxxxxxxxxxxx...x",
                    /* line */  "x..............................x",
                    /* line */  "xg.............................x",
                    /* line */  "xkg............................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x.............................$x",
                    /* line */  "x..@.....................xg....x",
                    /* line */  "x........................xx....x",
                    /* line */  "x......x.........x.............x",
                    /* line */  "x.....xx.......................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x...................gxk........x",
                    /* line */  "x...................xxx........x",
                    /* line */  "x.....g.......x......xg........x",
                    /* line */  "x..........................x...x",
                    /* line */  "x..............................x",
                    /* line */  "x........x.....................x",
                    /* line */  "x$.............................x",
                    /* line */  "x..............................x",
                    /* line */  "x....x..................xg.....x",
                    /* line */  "x.......................xx.....x",
                    /* line */  "x...........xx.................x",
                    /* line */  "x...........x$.................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..g...................x.......x",
                    /* line */  "x..............................x",
                    /* line */  "x................x.............x",
                    /* line */  "x..............................x",
                    /* line */  "x.............................$x",
                    /* line */  "x......x.......x..........xxxxxx",
                    /* line */  "x.............xzx........._....x",
                    /* line */  "x..............x.........._..x.x",
                    /* line */  "x$........................_.gxEx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................x",
                    /* line */  "x..@...........................x",
                    /* line */  "x..........................g...x",
                    /* line */  "x...xxxxxxxxxxxxxxxxxxxxxxxx...x",
                    /* line */  "x...xg.....................x...x",
                    /* line */  "x...x$g....................x...x",
                    /* line */  "x...x$$g...................x...x",
                    /* line */  "x...xxxxxxxxxxxxxxxxxxxx...x...x",
                    /* line */  "x...x............g.....x...x...x",
                    /* line */  "x...x..................xg..x..gx",
                    /* line */  "x..gx......g...........x...x...x",
                    /* line */  "x...x...xxxxxxxxxxxx...x...x...x",
                    /* line */  "x...x...xg........gx...x...x...x",
                    /* line */  "x...x..gx...CCC....xg..x...x...x",
                    /* line */  "x...x...x...CzC....x...x...x...x",
                    /* line */  "x...x...x...CCC....x...x...x...x",
                    /* line */  "x...x...x..........x...x...x...x",
                    /* line */  "x...x...x..........x...x...x...x",
                    /* line */  "x...x...x...g$$...Ex..gx...x...x",
                    /* line */  "x...xg..x___xxxxxxxx...x..gsg..x",
                    /* line */  "x...x...xg.............x...x...x",
                    /* line */  "x...x...x$g............x...x...x",
                    /* line */  "xg..x...xxxxxxxxxxxxxxxx...x...x",
                    /* line */  "x...x...x$g............x...x...x",
                    /* line */  "x...x...x$g............x...x...x",
                    /* line */  "x...x...x$g............sg..x...x",
                    /* line */  "x...x...xxxxxxxxxxxxxxxxxxxx...x",
                    /* line */  "x...x..........................x",
                    /* line */  "x...x..........................x",
                    /* line */  "xE$$x..........................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$....$x........TxT.....x......x",
                    /* line */  "x..@...x.....g...x......x...g..x",
                    /* line */  "x......x.........x.....TxT.....x",
                    /* line */  "x..T...x..T......x......x....T.x",
                    /* line */  "xxxxxxxxxxxxxxxxxx......xxxxxxxx",
                    /* line */  "x..T...x..Tx.....x..T...x....T.x",
                    /* line */  "x......x...x.....xxxxxxxx......x",
                    /* line */  "x.....TxT..x..g..x..T...x...g..x",
                    /* line */  "x.T....x...x.....x......x......x",
                    /* line */  "xxxxxxxxxxxx.....x.....TxT.....x",
                    /* line */  "x.T........x.....x..g...x......x",
                    /* line */  "x.........TxT....x......x......x",
                    /* line */  "x....g.....x.....xxxxxxxx......x",
                    /* line */  "x..........x.....x......x...T..x",
                    /* line */  "xxxxxxxxxxxx....TxT.....xxxxxxxx",
                    /* line */  "x..........x.....x...z..x...T..x",
                    /* line */  "x.....g....xxxxxxx......x......x",
                    /* line */  "x...g...g..x..$$$xT....TxT.....x",
                    /* line */  "x.........TxT.$$$xxxxxxxx......x",
                    /* line */  "x.....T....x..$$$xT.....x...g..x",
                    /* line */  "xxxxxxxxxxxxxxxxxx......x......x",
                    /* line */  "x.....T..........x.....TxT.....x",
                    /* line */  "x...............TxT.....x......x",
                    /* line */  "x..g.............x......x......x",
                    /* line */  "x........T.......x......x...T..x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x....x.......x........x.....T..x",
                    /* line */  "x...TxT......x..g....TxT.......x",
                    /* line */  "x....x...g..TxT.......x...g....x",
                    /* line */  "xE...x.......x........x........x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$......xzg.CCCCCCCC...........x",
                    /* line */  "x..@....xx$.CCCCCCCC....gx.....x",
                    /* line */  "x........xxsxxxxxxxxsxxxxg.....x",
                    /* line */  "x.........xx.......x...x.......x",
                    /* line */  "x...x......xx......x..x........x",
                    /* line */  "x....x......xx.....s.x.........x",
                    /* line */  "x.....x......xx....xx....xxxxx.x",
                    /* line */  "xx.....x......xx...x.....xg....x",
                    /* line */  "x.x.....x......xxgx......x.....x",
                    /* line */  "x..x.....xxxxx..xx.......x.....x",
                    /* line */  "x.......x................x.....x",
                    /* line */  "x.....gx...........xxxxxxx.....x",
                    /* line */  "x....gxg..........xx$....xxxx..x",
                    /* line */  "x....xgx.........x..x..E.x.....x",
                    /* line */  "x...x...x.......x....x...x.....x",
                    /* line */  "x..x.....x.....x......x..x.....x",
                    /* line */  "x..x......x...x....x.....x..xxxx",
                    /* line */  "x..x.......x$x.x....x....x.....x",
                    /* line */  "x..x........x...x....x...x.....x",
                    /* line */  "x..x.............x....x..x.....x",
                    /* line */  "x..x..............x....xxxxxxx.x",
                    /* line */  "x..x.....xg........x...........x",
                    /* line */  "x..xg....gx.........x....x.....x",
                    /* line */  "x..gx......x.........x...x.....x",
                    /* line */  "x....x......x.........x$$x.....x",
                    /* line */  "x.....x......x.........x$x.....x",
                    /* line */  "x......x......x.........xx.....x",
                    /* line */  "x.......x......x.........x.....x",
                    /* line */  "x........x......xg............$x",
                    /* line */  "x$..............gx...........$gx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x.............x......x........Ex",
                    /* line */  "x..@..........x.......x....x...x",
                    /* line */  "x.............x...x....x....x..x",
                    /* line */  "x....xxxxxxx.xx....x....x....x.x",
                    /* line */  "x....xz.s......x....x....x...x.x",
                    /* line */  "x....x..x.......x....x.......xgx",
                    /* line */  "x...xxxxx........x....x...xxxxsx",
                    /* line */  "x...gx............x....x..x$$$$x",
                    /* line */  "x...xx.............xxx.xxxxxxxxx",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x.........................x",
                    /* line */  "x....x.......xx.xxx.......x....x",
                    /* line */  "x....x.......xg..gx.......x....x",
                    /* line */  "x....x............x.......x....x",
                    /* line */  "x............x............x....x",
                    /* line */  "x....x.......xg..gx.......x....x",
                    /* line */  "x....x.......xxxxxx.......x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "xx...x....................x....x",
                    /* line */  "xg...xxx..................x....x",
                    /* line */  "xx...x....................x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....xg..................gx....x",
                    /* line */  "x....gxxxxxxxxxx..xxxxxxxxg....x",
                    /* line */  "x.x........x.........x......x..x",
                    /* line */  "x...x......x.........x....x....x",
                    /* line */  "x.........$x$.......$x$........x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..........................g.xEx",
                    /* line */  "x..........................g.x.x",
                    /* line */  "x.xxxxxxxxxxxxxxxxxxxxxxxxxx.x.x",
                    /* line */  "x.x.g........................x.x",
                    /* line */  "x.x.xxxxxxxxxxxxxxxxxxxxxxxxxx.x",
                    /* line */  "x.x............................x",
                    /* line */  "x.xxxxxxxxxxxxxxxxxxxxxxxxxxxx.x",
                    /* line */  "x.x.........................$x.x",
                    /* line */  "x.g..xxxxxxxxxxx.xxxxxxxxxxxxx.x",
                    /* line */  "x.x..s...z.....x.x.....x.....x.x",
                    /* line */  "xxxxxxxxxxxxxxxx.x.....x.....xgx",
                    /* line */  "x..............x.x..x..x.....x$x",
                    /* line */  "x.x............x.x..x........xxx",
                    /* line */  "x.x............x.x$gx..........x",
                    /* line */  "x.x............xgxxxxgxxxxx.x..x",
                    /* line */  "x.x.......................x.x..x",
                    /* line */  "x.xxx.xxx..x.........x....x.x..x",
                    /* line */  "xgx.....x...g........x....x.x..x",
                    /* line */  "x.x.....x....x.......x$..gx.x..x",
                    /* line */  "x.x.....x.....x.....xxxxxxx.x..x",
                    /* line */  "xgxxx...x......x.....x......x..x",
                    /* line */  "x...x...x.......g....x......x..x",
                    /* line */  "x...x...x........x...x......x..x",
                    /* line */  "x...x...x.........x.........x..x",
                    /* line */  "x...x...x..........x........x..x",
                    /* line */  "x...x...x...........g.......x..x",
                    /* line */  "x...x...x............x.........x",
                    /* line */  "x...x...x$..................x..x",
                    /* line */  "x.@.x....xxxxxxxxxxxxxxxxxxxx..x",
                    /* line */  "x...x..........................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure1.11", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x.............................$x",
                    /* line */  "x..@...........................x",
                    /* line */  "x..............................x",
                    /* line */  "x.......................x......x",
                    /* line */  "x......................xxx.....x",
                    /* line */  "x.....x.................x......x",
                    /* line */  "x....xxx.......................x",
                    /* line */  "x.....x........................x",
                    /* line */  "x.........g.........g..........x",
                    /* line */  "x..........x.......x...........x",
                    /* line */  "x...........x.....x............x",
                    /* line */  "x............x...x.............x",
                    /* line */  "x.............xgx..............x",
                    /* line */  "x.............gzg..............x",
                    /* line */  "x.............xgx..............x",
                    /* line */  "x............x...x.............x",
                    /* line */  "x...........x.....x............x",
                    /* line */  "x..........x.......x...........x",
                    /* line */  "x.........g.........g..........x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x.....x........................x",
                    /* line */  "x....xxx.......................x",
                    /* line */  "x.....x................x.......x",
                    /* line */  "x.....................xxx......x",
                    /* line */  "x......................x.......x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x$...........................$Ex",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.12", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xxz.............xx...........Exx",
                    /* line */  "x$xx...........xxxx..........x$x",
                    /* line */  "x..xx.........xx..xx........xx.x",
                    /* line */  "x...xx.......xx............xx..x",
                    /* line */  "x....xx.....xx......xx....xx...x",
                    /* line */  "x.....xx...xx........xx..xx....x",
                    /* line */  "x......xx.xx....g.....xxxx.....x",
                    /* line */  "x.......xxx............xx......x",
                    /* line */  "x.......xx............xxx......x",
                    /* line */  "x......xxxx.............xx.....x",
                    /* line */  "x.....xx..xx........xx...xx....x",
                    /* line */  "x....xx....xx......xx..........x",
                    /* line */  "x...........xx....xx.......xx..x",
                    /* line */  "x..xx....g...xx..xx.........xx.x",
                    /* line */  "x.xx....gxg...xxxx.....g.....xxx",
                    /* line */  "xxx......g.....xx...........xx.x",
                    /* line */  "x.xx..........xxxx.........xx..x",
                    /* line */  "x..xx............xx.......xx...x",
                    /* line */  "x...........xx....xx...........x",
                    /* line */  "x....xx....xx...........xx.....x",
                    /* line */  "x.....xx..xx........xx.xx......x",
                    /* line */  "x......xxxx....gx....xxx.......x",
                    /* line */  "x.......xx.....xg....xxx.......x",
                    /* line */  "x......xxxx.........xx.xx......x",
                    /* line */  "x.....xx..xx.......xx...xx.....x",
                    /* line */  "x....g.....xx.....xx.....xx....x",
                    /* line */  "x...xx......xx....x.......xx...x",
                    /* line */  "x..xx........xx............xx..x",
                    /* line */  "x.xx..........xxx...........xx$x",
                    /* line */  "xxx...........@x.............$xx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.13", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xz.g........$CCCECCC$.......g.zx",
                    /* line */  "xxxxCCCCCCCCCCCC.CCCCCCCCCCCxxxx",
                    /* line */  "xgxxCCCCCC.CCCCC.CCCCC.CCCCxxxgx",
                    /* line */  "x..xxx........CC.CC.......xxx..x",
                    /* line */  "x...xxx........C.C.......xxx...x",
                    /* line */  "x....xxx.......C.C......xxx....x",
                    /* line */  "x.$...xxx..............xxx.....x",
                    /* line */  "x......xxx.....bTb....xxx......x",
                    /* line */  "x......xxxxxxxxxxxxxxxxxx....$.x",
                    /* line */  "x......x.xxx..gbTbg.xxx.x......x",
                    /* line */  "x......x..xx........xx..x......x",
                    /* line */  "x......x....x......x....x......x",
                    /* line */  "x......xg....b....b....gx......x",
                    /* line */  "x.....bxb..............bxb.....x",
                    /* line */  "x.....TxT......bb......TxT.....x",
                    /* line */  "x.....bxb......bb......bxb.....x",
                    /* line */  "x......xg..............gx......x",
                    /* line */  "x......x.....b....b.....x......x",
                    /* line */  "x......x....x......x....x......x",
                    /* line */  "x......x..xx........xx..x......x",
                    /* line */  "x......x$xxx.gbTbg..xxx.x......x",
                    /* line */  "x......xxxxxxxxxxxxxxxxxx......x",
                    /* line */  "x......xxx....bTb.....xxx......x",
                    /* line */  "x.....xxx..............xxx.....x",
                    /* line */  "x....xxx................xxx....x",
                    /* line */  "x...xxx..................xxx...x",
                    /* line */  "x..xxxxxxx................xxx..x",
                    /* line */  "xgxxx....x.................xxxgx",
                    /* line */  "xxxx..@..x.................gxxxx",
                    /* line */  "xxx........................g$xxx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.14", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$.s.....g............x$.....x$x",
                    /* line */  "xT.s.@...x............x......xsx",
                    /* line */  "x$.s.....x............g........x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx.x",
                    /* line */  "x........x............g........x",
                    /* line */  "x........g............x........x",
                    /* line */  "x.xxxxxxxxxxxxxxsxxxxxxxxxxxxxxx",
                    /* line */  "x........g............x.......$x",
                    /* line */  "x........x............g........x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx.x",
                    /* line */  "x........x............g........x",
                    /* line */  "x........g............x........x",
                    /* line */  "x.xxxxxxxxxxxxxxsxxxxxxxxxxxxxxx",
                    /* line */  "x........x............x........x",
                    /* line */  "x$.......g............g........x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx.x",
                    /* line */  "x........x............g........x",
                    /* line */  "x........g.....z......x........x",
                    /* line */  "x.xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x........x............x........x",
                    /* line */  "x........g............g........x",
                    /* line */  "xxxxxxxxxxxxxxxxsxxxxxxxxxxxxx.x",
                    /* line */  "x........g............x........x",
                    /* line */  "x........x............g........x",
                    /* line */  "x.xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x........x............x.......$x",
                    /* line */  "xT.......g............g........x",
                    /* line */  "xxxxxxxxxxxxxxxxsxxxxxxxxxxxx..x",
                    /* line */  "x........g............g........x",
                    /* line */  "xE.......x............x........x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.15", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x....xT.......................xx",
                    /* line */  "x..@.x.......x...............x$x",
                    /* line */  "x....x......xkx.............x..x",
                    /* line */  "x....x.......x.............x...x",
                    /* line */  "x....x....................x..xsx",
                    /* line */  "x....x...................x...x.x",
                    /* line */  "xx..xxxxx...............x....x.x",
                    /* line */  "x......................x.....x.x",
                    /* line */  "x.x.x.x.x.x.x.x.......x......x.x",
                    /* line */  "x..........................x.x.x",
                    /* line */  "x..x.x.x.x.x.x.x.x........xgxx.x",
                    /* line */  "x..................x.......x.x.x",
                    /* line */  "x.........b......x...........x.x",
                    /* line */  "x..................x.........x.x",
                    /* line */  "x................x...........x.x",
                    /* line */  "x....x.............x.........x.x",
                    /* line */  "x...xgx..........x.......x...x.x",
                    /* line */  "x....x.............x....xgx..x.x",
                    /* line */  "x................x.......x...x.x",
                    /* line */  "x..................x.........x.x",
                    /* line */  "x................x...........x.x",
                    /* line */  "x..b.....x..............xxxxxxsx",
                    /* line */  "x.......xgx.............xg.CCC.x",
                    /* line */  "x........x.......b......xz.CCC.x",
                    /* line */  "x.......................xxxxxxxx",
                    /* line */  "x........b.............._b....gx",
                    /* line */  "x..............x........_b....gx",
                    /* line */  "x.............xgx......._......x",
                    /* line */  "xxxxx..........x........_b....gx",
                    /* line */  "xT.._..................._b....Ex",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.16", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..x$..x$..x$..x$..x$..x$..x$..x",
                    /* line */  "x@.xxggxxggxxggxxggxxggxxggxxTEx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxTxx",
                    /* line */  "x..............................x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xz..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..xx..xx..xx..xx..xx..xx..xx..x",
                    /* line */  "x..x$..x$..x$..x$..x$..x$..x$..x",
                    /* line */  "xE.xxggxxggxxggxxggxxggxxggxxggx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.17", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x....x............x.........x.kx",
                    /* line */  "x..@.x.x........g.x....x....x..x",
                    /* line */  "x....x...x.....x..x.........xxsx",
                    /* line */  "x.xxxx.g........xxxxx.....x....x",
                    /* line */  "x....x...x.x...................x",
                    /* line */  "x...................xxxx....x..x",
                    /* line */  "xxxxxx..xCCx...x.......x.......x",
                    /* line */  "x..........C...........x.......x",
                    /* line */  "x.x..x..x..x..x....x..........xx",
                    /* line */  "x....x...................x....zx",
                    /* line */  "x....x.....x.....g.......x..xxxx",
                    /* line */  "x....x...x..........x....x.....x",
                    /* line */  "x..x...........................x",
                    /* line */  "x....x....xCCx...x...........x.x",
                    /* line */  "xxxxxx...................x.....x",
                    /* line */  "x....x.....x.x.......x...C....xx",
                    /* line */  "xg................x..x...C.....x",
                    /* line */  "x..x..x....x..g......x...x...x.x",
                    /* line */  "x..C...........x.....x.........x",
                    /* line */  "x..C.....xxx......x..xxxx...g..x",
                    /* line */  "x..x.......x......g............x",
                    /* line */  "x.......x..xxx.......x...x...x.x",
                    /* line */  "x....x.........................x",
                    /* line */  "x............x.................x",
                    /* line */  "xxxxxx..g..x.....xCCCx......x..x",
                    /* line */  "x........................x..xxxx",
                    /* line */  "x..x.x.x...x..xxxxx..x.........x",
                    /* line */  "x___...x........x.......x...x..x",
                    /* line */  "x$$_.x.x.....x..x...x..........x",
                    /* line */  "x$$_...x..x.....x.........x..E.x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.18", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x......x$Cg....................x",
                    /* line */  "x..@...x$Cg....................x",
                    /* line */  "x......x$Cg....................x",
                    /* line */  "x....k.x$Cg....................x",
                    /* line */  "x....xxxxxxxxxxxxxxxxxxxxxxxxxsx",
                    /* line */  "x....xg..................gxg...x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x...xxxxxxxxxxxxxx...x....x",
                    /* line */  "x....x...xg...........x...x....x",
                    /* line */  "x...gx...x............x...x....x",
                    /* line */  "x....x...x............x...x....x",
                    /* line */  "x....x...x...xxxxxx...x...x....x",
                    /* line */  "x....x...x.....CCCx...xCCCx....x",
                    /* line */  "x....x...x...x.C.Ex...s.z.s....x",
                    /* line */  "x....x...x...x.C..x...xCCCx....x",
                    /* line */  "x....x...x...xgCCCx...x...x....x",
                    /* line */  "x....x...x...xxxxxx...x...x....x",
                    /* line */  "x....x...x............x...x....x",
                    /* line */  "xg...x...x............x...x....x",
                    /* line */  "x....x...x............C...x....x",
                    /* line */  "x....x...xxxxxxxxxxxxxx...x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....x....................x....x",
                    /* line */  "x....C...................gxg...x",
                    /* line */  "x____xxxxxxxxxxxxxxxxxxxxxxsxxxx",
                    /* line */  "x....x..s..............._......x",
                    /* line */  "x....xk.x...............xxx....x",
                    /* line */  "x....xxxx.................x....x",
                    /* line */  "x$........................xg...x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.19", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x.............................$x",
                    /* line */  "x..@.x.x.x.x.x.x.g.x.x.x.x.x.x.x",
                    /* line */  "x..............................x",
                    /* line */  "x.x.x.x.x.x.x.x.x.x.x.x.x.x.x..x",
                    /* line */  "x..............................x",
                    /* line */  "x..x.x.x.x.g.x.x.x.x.x.x.x.x.x.x",
                    /* line */  "x..............................x",
                    /* line */  "xxx.x.x.x.x.CCCCCCC.x.x.x.x.x..x",
                    /* line */  "x...........CCCCCCC............x",
                    /* line */  "x...........CCCCCCC............x",
                    /* line */  "x...........CCCCCCC............x",
                    /* line */  "x..x.x.x.x..CC$.CCC..x.g.x.x.xxx",
                    /* line */  "x...........CCg................x",
                    /* line */  "x.x.x.x.x.x.CC$.CCC.x.x.x.x.x.zx",
                    /* line */  "x...........CCCCCCC............x",
                    /* line */  "x...........CCCCCCC............x",
                    /* line */  "x...........CCCCCCC............x",
                    /* line */  "x..x.x.x.x..CCCCCCC..x.g.x.x.x.x",
                    /* line */  "x..............................x",
                    /* line */  "xxx.x.x.x.x.x.x.x.x.x.x.x.x.x..x",
                    /* line */  "x..............................x",
                    /* line */  "x..x.x.x.x.g.x.x.x.x.x.x.x.x.x.x",
                    /* line */  "x..............................x",
                    /* line */  "x.x.g.x.x.x.x.x.x.x.x.x.x.x.x..x",
                    /* line */  "x..............................x",
                    /* line */  "x..x.x.x.x.x.x.x.x.x.x.g.x.x.x.x",
                    /* line */  "x$............................Ex",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.20", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$g.........x......v.........gkx",
                    /* line */  "xg........v....@.....v........gx",
                    /* line */  "x...........v......v...........x",
                    /* line */  "x.........v..........v.........x",
                    /* line */  "x...........v......v...........x",
                    /* line */  "x.........v..........v.........x",
                    /* line */  "x...........v......v...........x",
                    /* line */  "x.........v..........v.........x",
                    /* line */  "x..............................x",
                    /* line */  "x.x.x.x.x.x.x.x.x.x.x.x.x.x.x.xx",
                    /* line */  "x______________________________x",
                    /* line */  "x..x.x.x.x.x.x.x.x.x.x.x.x.x.x.x",
                    /* line */  "x..............................x",
                    /* line */  "x............................xxx",
                    /* line */  "x....v.........................x",
                    /* line */  "x...vgv........................x",
                    /* line */  "x....v.........................x",
                    /* line */  "x......................v.......x",
                    /* line */  "xxx...................vgv......x",
                    /* line */  "x......................v.......x",
                    /* line */  "x..............................x",
                    /* line */  "x........v...................xxx",
                    /* line */  "x.......vgv..................xzx",
                    /* line */  "x........v.....................x",
                    /* line */  "x..............................x",
                    /* line */  "xCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCx",
                    /* line */  "x............xx.xx.............x",
                    /* line */  "x...........x.....x............x",
                    /* line */  "xCC........x...E...x.........CCx",
                    /* line */  "x$C........x.......x.........C$x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.21", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "                            ",
                    /* line */  " xxxxx  xxxxxxxxxxxx  xxxxx ",
                    /* line */  " x@.$x  x$.........x  xE.$x ",
                    /* line */  " xxx.x  xxx.xxxxxx.x  xxx.x ",
                    /* line */  "   x.x    x.x    x.x    x.x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  " x..gx  x..gx  x..gx  x..gx ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x.x    x.x    x.x    x.x   ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x...x  x...x  x...x  x...x ",
                    /* line */  " xxx.x  xxx.x  xxx.xxxxxx.x ",
                    /* line */  "   x.x    x.x    x.s.zz.s.x ",
                    /* line */  " xxx.x  xxx.x  xxx.xxxxxx.x ",
                    /* line */  " x..gx  x..gx  x..gx  x..gx ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x.x    x.x    x.x    x.x   ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x...x  x...x  x...x  x...x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  "   x.x    x.x    x.x    x.x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  " x..gx  x..gx  x..gx  x..gx ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x.x    x.x xxxx.x    x.x   ",
                    /* line */  " x.xxxxxx.xxx$$x.xxxxxx.xxx ",
                    /* line */  " x........gss$$x..........x ",
                    /* line */  " xxxxxxxxxxxxxxxxxxxxxxxxxx ",
                    /* line */  "                            ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.22", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "                            ",
                    /* line */  " xxxxx  xxxxxxxxxxxx  xxxxx ",
                    /* line */  " x@.$x  x$.........x  xE.$x ",
                    /* line */  " xxx.x  xxx.xxxxxx.x  xxx.x ",
                    /* line */  "   x.x    x.x    x.x    x.x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  " x..gx  x..gx  x..gx  x..gx ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x.x    x.x    x.x    x.x   ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x...x  x...x  x...x  x...x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  "   x.x    x.x    x.x    x.x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  " x..gx  x..gx  x..gx  x..gx ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x.x    x.x    x.x    x.x   ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x...x  x...x  x...x  x...x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  "   x.x    x.x    x.x    x.x ",
                    /* line */  " xxx.x  xxx.x  xxx.x  xxx.x ",
                    /* line */  " x..gx  x..gx  x..gx  x..gx ",
                    /* line */  " x.xxx  x.xxx  x.xxx  x.xxx ",
                    /* line */  " x.x    x.x xxxx.x    x.x   ",
                    /* line */  " x.xxxxxx.xxx$$x.xxxxxx.xxx ",
                    /* line */  " x........gss$$x........szx ",
                    /* line */  " xxxxxxxxxxxxxxxxxxxxxxxxxx ",
                    /* line */  "                            ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "R$,WWWWWWRWWRWWWWWWRWWWWRWWWW,zR",
                    /* line */  "R,,WWWWWWWWWWWWWWWWRWWWWWWWWW,,R",
                    /* line */  "RWWWWWeRWWWWRWWeWWRWWWWRWWWWWWWR",
                    /* line */  "RRWWWWWWRWWWWRWWWWWWeWWRWWWWWWWR",
                    /* line */  "RWWWRWWWWWWRWWWWWRWWWWWWRWWeWWRR",
                    /* line */  "RWWeWWWWWWWRWWWWWWWWWWWWWRWWWWWR",
                    /* line */  "RRWWWWWWWWRWWWWWWWWWWeWWWWWWWWRR",
                    /* line */  "RWWWWWWWWRWWWWWRWWWRWWWWWWeWWRWR",
                    /* line */  "RWWWWRWWRWWWRWWWWWWWWWWWRWWRWW.R",
                    /* line */  "RWWWWWWRWWWWWRWWWRWWWWWRWWWWW..R",
                    /* line */  "RWWWWWWWWWWWWWWWWWWWWWRWWWWR...R",
                    /* line */  "R$WWWWRWWWWWWWWWWWWRWWWWWWR....R",
                    /* line */  "RWW@WWWRWWWWWWRWWWWWReWWWR...E.R",
                    /* line */  "R$WWWWWWRWWWRWWWWWWWWRWWWWR....R",
                    /* line */  "RWWWWWWWWRWWRWeWWWRWWWRWeWWR...R",
                    /* line */  "RWWWRRWWWWRRRWWWWRWWWWWRWWWWR..R",
                    /* line */  "RWWWWWRWeWWWWWWWWRWWWWWRWWeWWR.R",
                    /* line */  "RWWWWWRWWWWRWWRWWWRWWWWWWWRWWRWR",
                    /* line */  "RRWeWRWRWWWWRRRRRRWWWWWWWReWWWWR",
                    /* line */  "RWWWWRWWRWWWRWWWWWRWWWWWRWWWWWRR",
                    /* line */  "RWWWWWWWWWWWRWRWWWWWWeWRWWeWWWWR",
                    /* line */  "RWWWWWWWWeWRWWWWWWWWWWWWWWRWeWWR",
                    /* line */  "RWWWRWWWWWWWWWWWWWWWRWWWWWWWWWRR",
                    /* line */  "RWWRWWRWWeWWWWWWWWRRWWWWRWWWeWWR",
                    /* line */  "RWRWWWWRWWWRWWWWWRWWWWWRWWWWWeWR",
                    /* line */  "RRWWeWWWWWRWRWWWWWWWWWRWRWWWWWWR",
                    /* line */  "RWWWWWWWWWWWWRWWWeRWWRWWRWeWWWWR",
                    /* line */  "RWWWWWWWRWWWWWRWWWWWWWWWWWWWWWWR",
                    /* line */  "R,,WWWRWWWWWWWWRWWWWWWWeWWRWW,,R",
                    /* line */  "R,,WWWWWWWWWWWRWWWWWWWWRWWWWW,$R",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "vvvvRRRRRRRRRRRRRRRRRRRRRRRRvvvv",
                    /* line */  "v$,vWWWWW,WWRWWWWWWRWWWWRWWWv,$R",
                    /* line */  "v,,vWWWWW,WWWWWWWWWRWWWWWWWWv,,R",
                    /* line */  "vv+vWWeRW,WWRWWeWWRWWWWRWWWWv+vv",
                    /* line */  "RR,,,,W,,,,,,,,,,,,,,,,,,,,,,,WR",
                    /* line */  "RWWWRWWWW,WRWWWWWRWWWWWWRWWeWWRR",
                    /* line */  "RWWeWWvvv+vvvWWWWWWWWWWWWRWWWWWR",
                    /* line */  "RRWWWWvg,,,,vWWWWWWWWeWWWWWWWWRR",
                    /* line */  "RWWWWWv,,,,,vWWRWWWRWWWWWWeWWRWR",
                    /* line */  "RWWWWRv$,,,$vWWWWWWWWWWWRW_____R",
                    /* line */  "RWWWWWvvvvvvvRWWWRWWWWWRWW_,,,gR",
                    /* line */  "R,WWWWWWWWWWWWWWWWWWWWRWWW_,,,,R",
                    /* line */  "R,,,WWRWWWWWWWWWWWWRWWWWWW_,,,,R",
                    /* line */  "R,,@WWWRWWWWWWRWWWWWReWWWR_,,E,R",
                    /* line */  "R,,,WWWWRWWWRWWWWWWWWRWWWW_,,,,R",
                    /* line */  "R,WWWWWWWRWWRWeWWvvvvvRWeW_,,,,R",
                    /* line */  "RWWWRRWWWWRRRWWWWv$,gvWRWW_,,,gR",
                    /* line */  "RWWWWWRWeWRWWWWWWv,,,vWRWW____,R",
                    /* line */  "RWWWWWRWWWWRWWRWWv,,,+,,,,,RRRWR",
                    /* line */  "RRWeWRWRWWWWRRRRRv,,,vWWWReWWRWR",
                    /* line */  "RWWWWRWWRWWWRWWWWv$,gvWWRWWWWRWR",
                    /* line */  "RWWWWWWWWWWWRWRWWvvvvvWRWWeWWRzR",
                    /* line */  "RWWWWWWWWeWRWWWWWWWWWWWWWWRWeRWR",
                    /* line */  "RWWWRWWWWWWWWWWWWWWWRWWWWWWRRWWR",
                    /* line */  "RWWRWWRWWeWWWWWWWWRRWWWWRWWWeWWR",
                    /* line */  "RWRWWWWRvvvvvvvWWRWWWWWRWWWWWeWR",
                    /* line */  "RRWWeWWWv$g,g$vWWWWWWWRWRWWWWWWR",
                    /* line */  "RWWWWWWWv,,,,,vWWeRWWRWWRWeWWWWR",
                    /* line */  "vvvvWWWWv,,,,,vWWWWWWWWWWWWWvvvv",
                    /* line */  "v,,vWWRWvvv+vvvRWWWWWWWeWWRWv,,v",
                    /* line */  "v,,+,,,,,,,,,,,,,,,,,,,,,,,,+,$v",
                    /* line */  "vvvvRRRRRRRRRRRRRRRRRRRRRRRRvvvv",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$..$_ppppppC.....C....$C$....Ex",
                    /* line */  "x...._ppppppC..g..C..g..C......x",
                    /* line */  "x...._ppppppC.....C.....C......x",
                    /* line */  "x...._ppppppC.....C.....C......x",
                    /* line */  "x.xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C..g...C.....C.....C......x",
                    /* line */  "x....C......C.....C..g..C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C..g..C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxgx",
                    /* line */  "xg...C......C.....C.....s......x",
                    /* line */  "xz...C......C.....C.....s......x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxx......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C......C.....C.....C......x",
                    /* line */  "x....C$.....C....$C.....C$.....x",
                    /* line */  "x....C............C.....C......x",
                    /* line */  "x.@..C...g.....g..C.....C..g...x",
                    /* line */  "x....x............C.....C......x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$....k....................g...x",
                    /* line */  "x..........................g...x",
                    /* line */  "x$....@....................g...x",
                    /* line */  "x___________________________...x",
                    /* line */  "x.........................._...x",
                    /* line */  "x.........................._...x",
                    /* line */  "x.......g.................._...x",
                    /* line */  "x...____________________..._...x",
                    /* line */  "x..._............g....._..._...x",
                    /* line */  "x..._.................._g.._..gx",
                    /* line */  "x..g_......g..........._..._...x",
                    /* line */  "x..._...____________..._..._...x",
                    /* line */  "x..._..._pppppppppp_..._..._...x",
                    /* line */  "x..._..g_pppppppppp_g.._..._...x",
                    /* line */  "x..._..._pppppppppp_..._..._...x",
                    /* line */  "x..._..._ppp________..._..._...x",
                    /* line */  "x..._..._ppp_CCCCCC_..._..._...x",
                    /* line */  "x..._..._ppp_...CCC_..._..._g..x",
                    /* line */  "x..._..._ppp_z$.CCE_..g_..._...x",
                    /* line */  "x..._g..____________..._..g_...x",
                    /* line */  "x..._...xg............._..._...x",
                    /* line */  "x..._..._$g...........k_..._...x",
                    /* line */  "xg.._...________________..._...x",
                    /* line */  "x..._......................_...x",
                    /* line */  "x..._g....................._...x",
                    /* line */  "x..._$g...................._...x",
                    /* line */  "x...________________________...x",
                    /* line */  "x..............................x",
                    /* line */  "xg.............................x",
                    /* line */  "x$g...........................$x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xE,WWWWWWWWWWWWWWWWWWWWWWWWWWW$x",
                    /* line */  "x,,WWWWWWWWWWWxzWWWWWWWWWxeWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWxWWWWWWWWWxxWWWWx",
                    /* line */  "xWWWWWWxWWWWWWWWWxWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWxxWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWW$WWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWexkWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWeWWeWWxxxWWWWWWWWx",
                    /* line */  "xWWWWWeWWWWWWWxWWWWWWxeWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWeWWWWWWWeWWWWWWxWWWx",
                    /* line */  "xWWWWWWWWWWWWWWW,,WWWeWWeWWWWWWx",
                    /* line */  "xWWWWWWWWxWeWWW,,,,WWWeWWWWWWWWx",
                    /* line */  "x$WWWWWWWWWWWW,,@,,,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWeWWWW,,,,,WWeWWWWWWWWx",
                    /* line */  "xWWWWxWWWWWWWWWW,,,WWWWWxeWWWWWx",
                    /* line */  "xWWWeWWWWWeWWWWWWWWWWeWWxxWWWWWx",
                    /* line */  "xWWWWWWWWWWWxxWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWex$WWeWWeWWWWWWWW$WWx",
                    /* line */  "xWWWWWWWWWWWWeWWWWWWWWWWeWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWeWWWWWWWWWWWx",
                    /* line */  "xWWeWWWWWWWWWeWWWWWWWWWxWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWxWWWWWWWWeWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWeWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWeWWWWWWWWWWWWWW$x",
                    /* line */  "xWWWWWWxWWWWWWWWWWWWWWWWWWvvvvvv",
                    /* line */  "xWWWWW,WWWWWWWWWWWWWWWWWWW_WWWWv",
                    /* line */  "xWWW,,,,WWWWWWWWWWWWWWWWWW_WWxWv",
                    /* line */  "x$WWW,,WWWWWWWWWWWWWWWWWWW_WexEv",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxvvvvvv",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xeW,,,WWxWWWWWWWWeWeWxWWeWWWeWWWWWWWWWWWxWWW,,$x",
                    /* line */  "xWW,@,WWWWWWWWeWWWWWWeWWWeWWexWWWWWeWWWWWWWW,Ezx",
                    /* line */  "xeW,,,WWWWWWWWWexeWWWWWeWWWeWWWWWWWxWWWWWWWW,,$x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x,,,,WxWWWWWWWWeeeeeWWWW,,,,,,gx",
                    /* line */  "x,@,WWWWWWWWWxWWWWWWWWW,,,,,,g,x",
                    /* line */  "x,,,WWxxxxxxxxxxxxxxxxxxxxxxg,,x",
                    /* line */  "x,,WWWWWWWWWWx,,WWWWWWWWWWWx,,,x",
                    /* line */  "xWWWWWxxxxWWWx,WeeeeeWWWWWWx,,,x",
                    /* line */  "xxxxxxx$,xWWxxWWWWWWWWWWWW,x,,,x",
                    /* line */  "xg,,,,,,,xWeWxWWWxWWWWWWW,,x,,Wx",
                    /* line */  "x,,,WWWWWxWeWxWWWxWWWWWW,,$x,WWx",
                    /* line */  "x,,WWWWWWxxeWxWWWxxxxxxxxxxxWWWx",
                    /* line */  "x,WWWWWWWWWeWxWWWxWWWWWWWWWWWW,x",
                    /* line */  "xxxxxxxxxxWeWx,WWWWeeeeeWWWW,,,x",
                    /* line */  "x,,WWWWWWWWeWx,,WxWWWWWWWWW,,,,x",
                    /* line */  "x,WWxxxxxxWWWxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xWWWx$gg$xWWWxWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWx,,,,xWWWWWWWWWWWWWWWeeWeeWx",
                    /* line */  "xWWWx,,,,xWWWWWWWWWxWxWxWWWWWWWx",
                    /* line */  "xWWWxx__xxxxxxxxxxxxWxWxWxxxxxxx",
                    /* line */  "xWWWWWeWWeWWWWWWWWWxWxWxWx$,,,gx",
                    /* line */  "xWWWeWWWWWWeWWWWWWWxWxWxWx,E,,,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxWxWxWx,,,,Wx",
                    /* line */  "x$,,,WWWWWWWWWWWWWWWWxWxWx,,,WWx",
                    /* line */  "x,,,WWWWWWWWWeWWWWWWWxWxWx,WWWWx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxWxWxWWWWzx",
                    /* line */  "x$$,g,,WWWWWWWWWeWWWWWWxWxWxxxxx",
                    /* line */  "x$,g,,,WWWWeWWWeeWeWWWWxWxWWWWWx",
                    /* line */  "x,g,,,,WWWWWWWWWWWWWWWWxWxWWWeWx",
                    /* line */  "xg,,,,WWWxxxxxxxxxxxxxxxWxWeWWWx",
                    /* line */  "x,,,,WWWWx$,,WWWWWWWWeWWWxWWWWWx",
                    /* line */  "x,,,WWWWWx,,WWWWWWeWeWWWWxxxxxWx",
                    /* line */  "xWWWWWWWWx,WWWWWWWWWWWeWWWWWWWWx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWW,,gx",
                    /* line */  "xW@WWWWWWWWWWWWWWWWWWWWWWWWW,$,x",
                    /* line */  "xWWWWWWW,WWWWWWWWWWWWWWWWWWWW,,x",
                    /* line */  "xWWWWWW,$,WWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWW,g,,,WWWWWWWWWW,WWWWWWWWx",
                    /* line */  "xWWWWWWW,,,,,WWWWWWWW,,,WWWWWWWx",
                    /* line */  "xWWWWWWWWW,WWWWWWWWW,,$,,WWWWWWx",
                    /* line */  "xWWWWWWWWW,WWWWWWWWWW,g,,,WWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWW,,,,WWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWW,,WWWWWWWx",
                    /* line */  "xWWW,WWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xW,,,,WWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xW,g,,,WWWWWWWWWWWWWWWWWWWWWWW,x",
                    /* line */  "xW$,,,WWWWWWWWWWWWWWWWWWWWWWW,$x",
                    /* line */  "xWW,,WWWWWWWWWWWWWWWWWWWWWWWW,zx",
                    /* line */  "xWWWWWWWWWWWWWWWWWW,,WWWWWWWW,,x",
                    /* line */  "xWWWWWWWWWWWWWWWWW,,,,,WWWWWWW,x",
                    /* line */  "xWWWWWWWWWWWWWWWW,,g$,,WWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWW,,,,W,WWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWW,,,WWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWW,WWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWW,,WWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWW,,,,WWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWW,,g,,,WWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWW,,$WW,WWWWWWWWWWWWWWWW,,x",
                    /* line */  "xWWWWWWWW,,,,WWWWWWWWWWWWWWW,,,x",
                    /* line */  "x,,WWWWWWW,,WWWWWWWWWWWWWWW,,E,x",
                    /* line */  "x$,WWWWWWWWWWWWWWWWWWWWWWWW,,,$x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x,,,@,,,,WWWWWWWWWWWWWWWWW,,,,gx",
                    /* line */  "xsxxxxxxxxxxxxxxxxxxxxxxxxxxxx,x",
                    /* line */  "xWWWW,,,_,,,,,,,,g,,,,,,,,x,zx,x",
                    /* line */  "xWWWW,,,_,,,,,,,,,g,,,,,,,x,,xkx",
                    /* line */  "xWWW,,,,_,,,,,,,,,,g,,,,,,x,,x,x",
                    /* line */  "xWW,,,,,_,,,,,,,,,,,g,,,,,xxsx,x",
                    /* line */  "xWW,,,,,_,,,,,,,,,,,,g,,,,,,,xWx",
                    /* line */  "xWxxxxxxx____________________xWx",
                    /* line */  "xWx$,,,$x,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWx,gEg,x,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWx,,,,,x,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWx,,,,,x,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,x,x",
                    /* line */  "x,xWWWWWx,,,,,,,,,,,,,,,,,,,,x$x",
                    /* line */  "x$xWWWWWx,,,,,,,,,,,,,,,,,,,,x,x",
                    /* line */  "x,xWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,xWx",
                    /* line */  "xWxWWWWWx,,,,,,,,,,,,,,,,,,,,x,x",
                    /* line */  "x,xWWWWWWWWW,,,,,,,,,,,,,,,,gx,x",
                    /* line */  "x,xWWWWWWWWWWWWW,,,,,,,,,,,g$x,x",
                    /* line */  "x,xWWWWWWWWWWWWWWWWWWWW,,,g$$x,x",
                    /* line */  "xkxxxxxxxxxxxxxxxxxxxxxxxxxxxx,x",
                    /* line */  "xg,,,,WWWWWWWW,$,WWWWWWW,,,,,,gx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x@,$x,,,,x,,,,+,,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,x,k,,x,,,,x,,g,,,,,,,,g,,,,x",
                    /* line */  "x,,,x,,,,x,,,,x,,,,,,,,,,,,,,,,x",
                    /* line */  "xx,xxxxx,xxx,xxxxxxxxxxxxxx____x",
                    /* line */  "x,,,,,,,,,,,,,,,x,,,,,,,$$x,,,,x",
                    /* line */  "xWxxxx,,,,,,,,,,,x,,,g,,,$x,,,,x",
                    /* line */  "xWxk,$x,,,,,,,,,,,x,,,,,,,x,g,,x",
                    /* line */  "xWx,,,,x,,,,,,,,,,,x,,,,,,x,,,,x",
                    /* line */  "xWx,,,,,x,,,,,,,,,,,x,,,,,x,,,,x",
                    /* line */  "xWWx,,,,,x,,,,x,,,,,,x,,,,x,,,,x",
                    /* line */  "xWWWx,,,,x,,,xzx,,,,,,x,,,_,,,,x",
                    /* line */  "xWWWWx,,,x,,,,x,,,,,,,,x,,_,,,,x",
                    /* line */  "xeWWWWx,,x,,,,,,,,,,,,x,x,_,,,,x",
                    /* line */  "xeWeWWWx,x,,,,,,,,,,,x,,,x_,,,,x",
                    /* line */  "xWWeWeWx+xxxxxxxxxxxx,,,,,x,,,,x",
                    /* line */  "xWWeWWWx,,,,,,,,,,,,x,,$,,x,,,,x",
                    /* line */  "xWWWWW,x,,,x,x,x,x,,x,,,,,x,,,,x",
                    /* line */  "xWWWW,,x,,,,,,,,,,,,x,,$,,x,,,,x",
                    /* line */  "xWWWW,,xxx,x,x,x,x,xx,,,,,x,,g,x",
                    /* line */  "xWWW,,,gx,,,,,,,,,,,,x,,,x,,,,,x",
                    /* line */  "xWW,,,g,,x,,,,,x,,,,,,x,x,,,,,,x",
                    /* line */  "xWW,,x,,,,x,,,,,,,,,,,,x,,,,,,,x",
                    /* line */  "xWWWxW,,,WWxWW,,,,,WWWWWxWW,,,Wx",
                    /* line */  "xWWxWW,,,WWWxWWWWWWWWWWWWxWWWWWx",
                    /* line */  "xWxWW,,,WWWxWWWWWWWxWWWWWWxggggx",
                    /* line */  "xgWWWW,WWWxWWWWWWWWWxWWWWWWxWWWx",
                    /* line */  "xWWWWWWWWxWWWWxWWWWWWxWWWWWWxWWx",
                    /* line */  "xWWWWWWWxWWWWWWxWWWWWWxWWWWWWxEx",
                    /* line */  "xWWWWWWxWWWW,WWWxWWWWWWgWWWWW$xx",
                    /* line */  "xWWWWWgWWWW,,,WWWxWWWWWWWWWWW$$x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.11", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x,,,,,WWWWWxWWWWWWWWW,,,WWWW,,$x",
                    /* line */  "x,,@,WWWWWxWWWWWxWWWWWWWWWWWW,,x",
                    /* line */  "x,,,,WWWWxWWWWWWWxWWWWWWWWWWWWWx",
                    /* line */  "x,WWWWWWxWW,WWWWWWxWWWWWxWWWWWWx",
                    /* line */  "xWWWWWWxWWWWWWWWWWWxWWWxgxWWWWWx",
                    /* line */  "xWWWWWxWWWWWWWWWWWWWxWxWxWxWWWWx",
                    /* line */  "xWWWWxgxWWWWWWW,WWWWWxWWWWWxWWWx",
                    /* line */  "xWWWWWxWWWWWWWWWWWWWWWWWWWWWxWWx",
                    /* line */  "x,WWWWWWWWgWWWWWWWWWgWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWxxxxxxxWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWxWWWWWWWWWxWWx",
                    /* line */  "xWWxxxxxxxxxxxWWWxWWWWWWWWWWWx$x",
                    /* line */  "xWWWWWWWWWWWWWxgxWWWWWWWWWWWWWxx",
                    /* line */  "xxWWWWWWWWWWWWgzgWWWWWWWWWWWWWWx",
                    /* line */  "xWxWWWWW,WWWWWxgxWWWWWxWWWWWWWxx",
                    /* line */  "xWWxWWWWWWWWWxWWWxWWWxWWWWWWWxWx",
                    /* line */  "xWWWxWWWWWWWxWWWWWxWxWWWWWWWxWWx",
                    /* line */  "xWWWWxWWWWWxWWWWWWWxWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWgWxWWWWWWWgWWW,WWWWWWx",
                    /* line */  "xWWWWWWWWWWWWxWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWxWWWWWxWWWWWWWWWWx",
                    /* line */  "xWWWWWxWWWWWWWxWWWWWWxWWWWWxWWWx",
                    /* line */  "xWWWWxgxWWWWWWxWWWWWWWxWWWxWWWWx",
                    /* line */  "x,WWWWxWWWWWWWxWWWWWWWWxWxWWWW,x",
                    /* line */  "xWWWWWWxWWWWWWxWWWWWWWxgxWWWWWWx",
                    /* line */  "xWWWWWWWxWWWWWxWWWWWWxWxWWWWWWWx",
                    /* line */  "xxWWWWWWWxWWWWxWWWWWxWWWWWWggggx",
                    /* line */  "x,xWWWWWWWxWWWWWWWWxWWWWWWWg,,,x",
                    /* line */  "x$,xWWWWWWWxWWWWWWxWWWWWWWWg,,$x",
                    /* line */  "x$,,xWWWWWWWWW,,,WWWWWWWWWWg,$Ex",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.12", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xzxWWWWWWWWW,,,WWWWWWWWWWWx",
                    /* line */  "xWxWWWWWWWWW,@,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWW,,,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWW,,,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWW,,,WWWeWWWWWWWx",
                    /* line */  "xWWWWWeWWWWW,,,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWW,,,WWWWeWWWWWWx",
                    /* line */  "x,,WWeWWWWWW,,,WWWWWWWWW,,x",
                    /* line */  "x$,WWWWWWWWW,,,WWWWWeWWW,kx",
                    /* line */  "x,,WWWWWWWWW,,,WWWWWWWWW,,x",
                    /* line */  "xWWWWWWWWWWW,,,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWW,,,WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWeWWW,,,WWeWWWWWWWWx",
                    /* line */  "xWWeWWWWWWWW,,,WWWWWWWeWWWx",
                    /* line */  "xWWWWWWWWxxx___xxxWWWWWWWWx",
                    /* line */  "x,,,,,,,xx,,,,,,,xx,,,,,,,x",
                    /* line */  "x,,,,,,,x,,,,,,,,,x,,,,,,,x",
                    /* line */  "x,,,,,,xx,,,,,,,,,xx,,,,,,x",
                    /* line */  "x,,,,,,x,,,,,,,,,,,x,,,,,,x",
                    /* line */  "x,,,,,,xx,,,,,,,,,xx,,,,,,x",
                    /* line */  "x,,,,,,,xxgggggggxx,,,,,,,x",
                    /* line */  "x,,,,,,,,xxxxExxxx,,,,,,,,x",
                    /* line */  "x,,,,,,,,,xxxxxxx,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,gg$$$gg,,,,,,,,,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.13", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x,,,,k,,,,_,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,@,,,,,,,_,,,,g,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,_,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "xxxxxx,,,,_,,,,g,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,szxxxxx,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,xxx,,,,xxxxx,,,,,,,,,,,,,,,x",
                    /* line */  "xWWWWWWWWWWWWWWWxxxxx,,,,,,,,,gx",
                    /* line */  "xWWWWWeWWWWWWWWWWWWWWxxxxx,,,g,x",
                    /* line */  "xWWWWWWWWWWeWWWWWWWWWWWWWWxxxx.x",
                    /* line */  "x.xxxxWWWWWWWWeWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWxxxxxWWWWWWWWWeWWWWWWWWWWx",
                    /* line */  "xWWWWeWWWWWxxxxxWWWWWWWeWWWWWWWx",
                    /* line */  "xWWWeWeWWWWWWWWWxxxxxWWWWWWWWW,x",
                    /* line */  "x,WWWWWWWWWeWWWWWWWWWxxxxxWWW,$x",
                    /* line */  "x$,WWWWWWWWWWWWWeWWWWWWWWWxxxxxx",
                    /* line */  "xxxxxxWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "x$$,,,xxxxx,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x$,,,,,,,,,xxxxx,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,xxxxx,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,xxxxx,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,xxxx.x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,g,,,,x",
                    /* line */  "xE,,,,,,,,,,,,,,,,,,,,,,,,g,,,,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.14", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x,,,,,xWeWWWWWWWWeWWeWWWeWe,,,gx",
                    /* line */  "x,@,,,xWWeWWxxxxxxxWxxxxxxxxxx,x",
                    /* line */  "x,,,,,WWWWeWx$,,,$xWx$$$,,,,gx,x",
                    /* line */  "x$,,,,xWWWWex,,,,,xTx$$$,,,,gx,x",
                    /* line */  "xxxxxxxxxxxxxxxxxsxxxxxxxxxsxx,x",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,x$,,,,,,x,,x",
                    /* line */  "x,T,,,x,,,,,,,,,,,,,x,,,,,,x,,Wx",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,x,,,,,x,WWWx",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,x,,,,xWWWWWx",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,x,,,xWWWWWWx",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,x,,xWWWWWWWx",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,s,xWWWWWWWWx",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,xxWWWWWWWW,x",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,xWWWWWWWW,,x",
                    /* line */  "x,,,,,x,,,,,,,,,,,,xWWWWWWWW,,,x",
                    /* line */  "x,,,,,x,,,,,,,,,,,xWWWWWWWW,,,,x",
                    /* line */  "x,,,,,x,,,,,,,,,,,,,WWWWW,,,,,,x",
                    /* line */  "x,,,,,x+xxxxxxxxxxx,,WW,,,,,,,gx",
                    /* line */  "x,,,,,x,,,,,,,,,,,x,,,,,,,xx+xxx",
                    /* line */  "x,,,,,x,,,,,,,,,,,x,,,,,,,x,,,,x",
                    /* line */  "x,,,,,x,,,,,,,,,,gx,,,,,,,x,,,,x",
                    /* line */  "x,,,,,x,,,,,,,,,g$x,,,,,,,x,,,,x",
                    /* line */  "x,,,,,xx+xxxxxxxxxx,,,,,,,x,,,,x",
                    /* line */  "x,,,,,,,,x,,,,,,,,,,,,,,,,x,,,,x",
                    /* line */  "x,,,,,,,,x,,,,,,,,,,,,,,,gx,,,,x",
                    /* line */  "x,,,,,,,,x,,,,,,,,xxxxxxxxx,,,,x",
                    /* line */  "x,,,,,,,,x,,,,,,,,x$$,,,,,,,,,gx",
                    /* line */  "xg,,,,,,,x,,,,,,,,x$,,,,,,,,,g,x",
                    /* line */  "x$g,,,,,,x,,,,,,,,x,,,,,,,,,g,,x",
                    /* line */  "xz$g,,,,,+,,,,,,,,+,,,,,,,,g,,Ex",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.15", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,@,,,,,,,,,,,,,,,,,,,,,,,,,,k,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x______________________________x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "xCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCx",
                    /* line */  "xzgxgxgxgxgxgxgxgxgxgxgxgxgxgxgx",
                    /* line */  "xCCCCCCCCCCCCCCC,CCCCCCCCCCCCCCx",
                    /* line */  "x,,,,,,,,,,,,,CC,CC,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,CC,CC,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,CC,CC,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,CC,CC,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,CCkCC,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,CC,CC,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,CCCCC,,,,,,,,,,,,x",
                    /* line */  "x_____________xxxxx____________x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,E,x",
                    /* line */  "x,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,x",
                    /* line */  "xxgx$xgxgx$xgxgxgxgx$xgxgxgxgxgx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.16", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "RWWWWWeWWWWWWWeWWWWWWWeWWWWWWWWR",
                    /* line */  "RWWRRRRRRWWRRRRRRWeRRRRRReWRRWWR",
                    /* line */  "RWWRReWRRWWRRWWRRWWRRWWRRWWRRWeR",
                    /* line */  "RWWRRWeRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRRWWRReWRRWWRRWWRRWWRRWWRRWeR",
                    /* line */  "RWWRRWWRRWeRRWWRRWWRRWWRRWWRRWeR",
                    /* line */  "RWWRRWWRRWeRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRRWWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRRWWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "R,,R$WWR$WWR$WWR$WWR$WWR$WWR$WWR",
                    /* line */  "R@,RRggRRggRRggRRggRRggRRggRRWER",
                    /* line */  "R,,RRWWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRRWWRRWeRRWWRRWWRRWWRRWWRReWR",
                    /* line */  "RWWRRWWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRReWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRRWWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWRRWWRRWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWR$WWR$WWR$WWR$WWR$WWR$WWRzWWR",
                    /* line */  "RWWRRggRRRRRRggRRRRRRggRRRRRRggR",
                    /* line */  "RWWWWWeWWWWWWWeWWWWWWWeWWWWWWWWR",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.17", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "RWWWWWeWWWWWWWeWWWWWWWeWWWWWWWWR",
                    /* line */  "RWWRRRRRRRRRRRRRRRRRRRRRRRRRRWWR",
                    /* line */  "RWWRReWWWWWWWWWRRWWRRWWRR$$RRWeR",
                    /* line */  "RWWRRWeWWWWWWWWRRWWRRWWRReWRRWWR",
                    /* line */  "RWWRRWWWWeWWWWWRRWWRWWWRRWeRRWeR",
                    /* line */  "RWWRRWWWWWeRWWWRRWWWWWWRReWRRWeR",
                    /* line */  "RWWRRWWWWWeRRWWRRWWWWWWRReeRRWWR",
                    /* line */  "RWWRRWWWWWWRRWWRRWWRWWWRRWRRRWWR",
                    /* line */  "RWWRRRWWWWWRRWWRRWWRRWWRRWWRRWWR",
                    /* line */  "R,,R$WWWWWWR$WWR$WWR$WWRRRWRzWWR",
                    /* line */  "R@,RRRWWWWWRRRRRRggRRggRRggRRWWR",
                    /* line */  "R,,RRWWWWWWRRWWWWWWRRWWWRWWRRWWR",
                    /* line */  "RWWRRWWWWWeRRWWWWWWRRWWWRRWRReWR",
                    /* line */  "RWWRRWWWWWWRRWWWRRWRRWWWWWWRRWWR",
                    /* line */  "RWWRReWWWWWRWWWWRWWRRWWWRRWRRWWR",
                    /* line */  "RWWRRWWWWWWWWWWRRWWRRWWWRWWRRWWR",
                    /* line */  "RWWRRWWWWWWWWWWRRWWRRWWRRWWRRWWR",
                    /* line */  "RWWR$WWWWWWWWWWR$WWR$WWR$WER$WWR",
                    /* line */  "RWWRRggRRRRRRRRRRRRRRRRRRRRRRggR",
                    /* line */  "RWWWWWeWWWWWWWeWWWWWWWeWWWWWWWWR",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.18", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRR",
                    /* line */  "RWWWW,,@,,WWWWR",
                    /* line */  "RWWWWW,,,WWWWWR",
                    /* line */  "ReWWRR,,,RRWWeR",
                    /* line */  "RWWRRRR,RRRRWWR",
                    /* line */  "RWRRRRRCRRRRRWR",
                    /* line */  "RWRRR,ggg,RRReR",
                    /* line */  "RWWRR,,,,,RRWWR",
                    /* line */  "RWWWWWW,WWWWWWR",
                    /* line */  "ReWWRRW,WRRWWWR",
                    /* line */  "RWWRRRR,RRRRWeR",
                    /* line */  "ReRRRRRCRRRRRWR",
                    /* line */  "RWRRR,ggg,RRRWR",
                    /* line */  "RWWRR,,,,,RRWWR",
                    /* line */  "RWWWWWW,WWWWWeR",
                    /* line */  "ReWWRRW,WRRWWeR",
                    /* line */  "RWWRRRR,RRRRWeR",
                    /* line */  "RWRRRRRCRRRRRWR",
                    /* line */  "ReRRR,ggg,RRReR",
                    /* line */  "ReWRR,,,,,RRWWR",
                    /* line */  "RWWWWWW,WWWWWWR",
                    /* line */  "ReWWRRW,WRRWWWR",
                    /* line */  "RWWRRRR,RRRRWWR",
                    /* line */  "RWRRRRRCRRRRRWR",
                    /* line */  "ReRRR,ggg,RRReR",
                    /* line */  "RWWRR,,,,,RRWeR",
                    /* line */  "ReWWWWW,WWWWWeR",
                    /* line */  "ReRWWW,,,WWWWWR",
                    /* line */  "RzRWW,,E,,WWWWR",
                    /* line */  "RRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'e' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_random(is_water_dweller), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.19", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,@,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "R$$,gsCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCsg,$$R",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "R$$,gsCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCsg,$$R",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "Rz$,gsCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCsg,$$R",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "R$$,gsCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCsg,$$R",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "R$$,gsCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCsg,$zR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "RRRRRR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RRRRRR",
                    /* line */  "R$$,gsCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCsg,$$R",
                    /* line */  "RRR,RR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RR,RRR",
                    /* line */  "RRR,RR,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,RR,RRR",
                    /* line */  "RRR,,s,,,,,,,,,,,,,,E,,,,,,,,,,,,,,,s,,RRR",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE2, "treasure2.20", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "R$g,,,,,,,,,R,,,,,,R,,,,,,,,,gkR",
                    /* line */  "Rg,,,,,,,,R,,,,@,,,,,R,,,,,,,,gR",
                    /* line */  "R,,,,,,,,,,,R,,,,,,R,,,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,R,,,R,,R,,,R,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,,,R,,,,,,R,,,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,R,,,R,,R,,,R,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,,,R,,,,,,R,,,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,R,,,R,,R,,,R,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCCCCCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCg,gCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCg$$$gCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCg$$$gCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCg,gCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCC,CCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCC,CCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCC,CCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCC,CCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCC,CCCCCCCCCCCCCC,R",
                    /* line */  "R,CCCCCCCCCCCCC,CCCCCCCCCCCCCC,R",
                    /* line */  "R,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,,,,RR,RR,,,,,,,,,,,,,R",
                    /* line */  "R,,,,,,,,,,,R,,,,,R,,,,,,,,,,,,R",
                    /* line */  "RCC,,,,,,,,R,,,E,,,R,,,,,,,,,CCR",
                    /* line */  "R$C,,,,,,,,R,,,,,,,R,,,,,,,,,CzR",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCg.gCCCCCCCCCCCCCCg..CCCCCCCCC",
                    /* line */  "CCC.T.CCCCCCCCCCCCCC.T.C_....$.C",
                    /* line */  "CCCg.gCCCCCCCCCCCCCC...C_......C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCC_......C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC____......C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCkCCCCCCCCCC.........gC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCC_....CCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCC._...CC....zC",
                    /* line */  "C.@...............g._...CC..E..C",
                    /* line */  "CCCCCCCCCC.CCCCCCCC._...CC....zC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCC_....CCCCCCC",
                    /* line */  "CCCCCCCCCCkCCCCCCCCCC.........gC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCC____......C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCC_......C",
                    /* line */  "CCC$$$CCCCCCCCCCCCCC...C_......C",
                    /* line */  "CCC$T$CCCCCCCCCCCCCC.T.C_.....$C",
                    /* line */  "CC$$$$CCCCCCCCCCCCCCg..CCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCg.gCCCCCCCCCCCCCCg..CCCCCCCCC",
                    /* line */  "CCC.T.CCCC...........T.C_....$.C",
                    /* line */  "CCCg.gCCCC.CCCCCCCCC...C_......C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCC_......C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC____......C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCCkCCCCCCCCCC.........gC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCC_....CCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCC._...CC.....C",
                    /* line */  "C.@...............g._...CC..E.zC",
                    /* line */  "CCCCCCCCCC.CCCCCCCC._...CC.....C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCC_....CCCCCCC",
                    /* line */  "CCCCCCCCCCkCCCCCCCCCC.........gC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCC____......C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCC_......C",
                    /* line */  "CCC$$$CCCC.CCCCCCCCC...C_......C",
                    /* line */  "CCC$T$CCCC...........T.C_.....$C",
                    /* line */  "CCC$$$CCCCCCCCCCCCCCg..CCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCzCCC....C....C..@...C......C",
                    /* line */  "CC.CCC.....C....C....C.......C",
                    /* line */  "CC.CC.......C....C..C........C",
                    /* line */  "CC.C.........C.C...C.........C",
                    /* line */  "CC.C.x.x......C..CC..........C",
                    /* line */  "CCCC..g........C=C...x.x.....C",
                    /* line */  "Csxx.x.x.......C=C....g......C",
                    /* line */  "C$$xCCCCCCCCCCCC=C...x.x.....C",
                    /* line */  "C$$xCCCCCCCCCCCC=C...........C",
                    /* line */  "C$$xCCCCCCCCCCCC=CCCCCCCCCCCCC",
                    /* line */  "Csxx....=======C=C=======CCCCC",
                    /* line */  "Cb....CCCCCCCCCC=CCCCCCCCCCCCC",
                    /* line */  "Cb....CC......bC=Cb......CCCCC",
                    /* line */  "Cb....CC....g..C=C..g....CCCCC",
                    /* line */  "CCCCCCCC.......C=C.......CCCCC",
                    /* line */  "C..g...C.......C=C.......C...C",
                    /* line */  "C...g..C.......C=C.......C.$.C",
                    /* line */  "C....g.C.$.....C=C.....$.C...C",
                    /* line */  "C.C....C$.$....C=C....$.$C...C",
                    /* line */  "C.C=CCCCCCCCCCCC=CCCCCCCCC...C",
                    /* line */  "C.C....CCCCCCCCC=CCCCCCCCCCC=C",
                    /* line */  "C.Cg...C........=........C...C",
                    /* line */  "C.C.G..C......C..........C...C",
                    /* line */  "C.C..g.C......C..........C...C",
                    /* line */  "C.C....C.....CCC.........C..EC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxCCCCCCCCCCCCCCCCCCxxxxxxxx",
                    /* line */  "x$..gxxCCCCCCCCCCCCCCCCCx$.T..$x",
                    /* line */  "x.....xCCCCCCxxxxxCCCCCCx......x",
                    /* line */  "x....TxCCCCCCxE.bxCCCCCCx......x",
                    /* line */  "xb...xxCCCCCCx.T.xCCCCCCxg....gx",
                    /* line */  "xxxx.xCCCCCCCxb.$xCCCCCCxxxxxxxx",
                    /* line */  "CCCC=CCCCCCCCxxxxxCCCCCCCCCCCCCC",
                    /* line */  "CCCC=CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCC=CCCCCCCCCCCCCCCCCxxxxxCCCCC",
                    /* line */  "CCCC=CCCCCCCCCCCCCCCCCx...xCCCCC",
                    /* line */  "CCCC==================..T.xCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCC=CCCx...xCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCC=CCCxxxxxCCCCC",
                    /* line */  "CCxxxxxCCCxxxxCCCC=CCCCCCCCCCCCC",
                    /* line */  "CCxg..xCCCxT.xCCxx=xxxxxxCCCCCCC",
                    /* line */  "CCx.T.xCCCx.zxCCx.......xCCCCCCC",
                    /* line */  "CCx..gxCCCxxxxCCx..@.T..xCCCCCCC",
                    /* line */  "CCxxxxxCCCCCCCCCxb......xCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCxbb.....xCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCxxxxxx=xxCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */  "xxxxxCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */  "xbbbxCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */  "xbTb===================CCCCCCCCC",
                    /* line */  "xbbbxCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */  "xxxxxCCCCCxxxxxxCCCCCC=CCCCCCCCC",
                    /* line */  "CCCCCCCCCCxg..gxCCCCCC=CCCCCCCCC",
                    /* line */  "CCCCCCCCCCx....xCCCCCC=CCCCCCCCC",
                    /* line */  "CCCCCCCCCCx.T..xCCCCCC=CCCCxxxxx",
                    /* line */  "xxxxxxxxxxx....xCCCCCC======...x",
                    /* line */  "x$$$......sg..gxCCCCCCCCCCCx.T.x",
                    /* line */  "xxxxxxxxxxxxxxxxCCCCCCCCCCCx...x",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC...............CCCCCCCC",
                    /* line */  "CCCCCC..........@..........CCCCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCC.............R.............CC",
                    /* line */  "CCC............RRR............CC",
                    /* line */  "CC............RRzRR............C",
                    /* line */  "CC...........RR...RR...........C",
                    /* line */  "CC..........RR.....RR..........C",
                    /* line */  "CCC........RR.......RR........CC",
                    /* line */  "CCC........R.........R........CC",
                    /* line */  "CCCC........................CCCC",
                    /* line */  "CCCCCC.....................CCCCC",
                    /* line */  "CCCCCCCCCg.............gCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC...CCC=CCC..gCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.$.CCC=CCC.k.CCCCCCCCC",
                    /* line */  "CCCCCCCCCCg..CCC=CCC...CCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC...CCC=CCC..gCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.$.CCC=CCC.k.CCCCCCCCC",
                    /* line */  "CCCCCCCCCCg..CCC=CCC...CCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC......ggg......CCCCCCCC",
                    /* line */  "CCCCCC.....................CCCCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCC...........................CC",
                    /* line */  "CCCR........R_______R........RCC",
                    /* line */  "CC$.R.......R.......R.......R.$C",
                    /* line */  "CC$..R.......R.....R.......R..$C",
                    /* line */  "CC$...R.......R...R.......R...$C",
                    /* line */  "CCC....R.......RgR.......R....CC",
                    /* line */  "CCC.....R.......R.......R.....CC",
                    /* line */  "CCCC.....R.....CCC.....R....CCCC",
                    /* line */  "CCCCCC....R....CEC....R....CCCCC",
                    /* line */  "CCCCCCCCC..R..gCCCg..R..CCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC.z.CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC.@.CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC...............CCCCCCCC",
                    /* line */  "CCCCCC.....................CCCCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCC...........................CC",
                    /* line */  "CCC.............R.............CC",
                    /* line */  "CC.............RgR.............C",
                    /* line */  "CC............R...R............C",
                    /* line */  "CC...........R.....R...........C",
                    /* line */  "CCC.........R.......R.........CC",
                    /* line */  "CCC.........R.......R.........CC",
                    /* line */  "CCC.........R.......R.........CC",
                    /* line */  "CCCR........R.......R........RCC",
                    /* line */  "CC$.R.......R.......R.......R.$C",
                    /* line */  "CC$..R.......R.....R.......R..$C",
                    /* line */  "CC$...R.......R...R.......R...$C",
                    /* line */  "CCC....R.......RzR.......R....CC",
                    /* line */  "CCC.....R.......R.......R.....CC",
                    /* line */  "CCCC.....R.....CCC.....R....CCCC",
                    /* line */  "CCCCCC....R....CEC....R....CCCCC",
                    /* line */  "CCCCCCCCC..R..gCCCg..R..CCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC...............CCCCCCCC",
                    /* line */  "CCCCCC..........@..........CCCCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCC...........................CC",
                    /* line */  "CCC........CCC.....CCC........CC",
                    /* line */  "CC........CCzCC...CCzCC........C",
                    /* line */  "CC.........C.CC...CC.C.........C",
                    /* line */  "CC.........CCCC...CCCC.........C",
                    /* line */  "CCC.........CC.....CC.........CC",
                    /* line */  "CCC...........................CC",
                    /* line */  "CCC...........................CC",
                    /* line */  "CCC...........................CC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCCC.........................CCC",
                    /* line */  "CCCCC....CgCgCgCgCgCgCgC....CCCC",
                    /* line */  "CCCCC......C$C$C$C$C$C......CCCC",
                    /* line */  "CCCCCC.....................CCCCC",
                    /* line */  "CCCCCCC.........E.........CCCCCC",
                    /* line */  "CCCCCCCCCC.............CCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC.$.CCCC.....CCCC",
                    /* line */  "CCCCCCCCCCCCCCCaCCCCC......CCCC...CCCC.T.....CC",
                    /* line */  "CCCC@.......CCCCCCCCC.$....CCCCCCCCCCC....g..CC",
                    /* line */  "CCCC........CC...CCCC......CC......CCC.......CC",
                    /* line */  "CCCC........CC.g..CCC......CC...$..CC........CC",
                    /* line */  "CCCC......T.CC.....CC......CC......CC........CC",
                    /* line */  "CCCC........CC.....CCC.....CC......CC........CC",
                    /* line */  "CCCCCCCCCCCCCC......CCCC...CC......CC.....CCCCC",
                    /* line */  "CCCCCCCCCCCCCC...T..CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "C..........CCCCC....CCCC...CCCCCCCCCCCCCCCC.zCC",
                    /* line */  "C........g.CCCCCCCCCCCCC...CCCCCC.....CCCCa..CC",
                    /* line */  "C..........CCCCCCCCCCCC.....CCCCC...T.CCCCCCCCC",
                    /* line */  "CCCC....CCCCC......CCC........CCC.....CCCCCCCCC",
                    /* line */  "C..........CC....$.CCC........CCC.............C",
                    /* line */  "C.T........CC.......CC.........CC.............C",
                    /* line */  "C..........CC.......CC..g......CC.............C",
                    /* line */  "CCCCCCCCCCCCCC......CC.........CC.............C",
                    /* line */  "CCCCCCCCCCCCCCC.....CCCCCCCCCCCCC..........g..C",
                    /* line */  "CaCCCCCC......CC....CCCCCCCCCCCCC.............C",
                    /* line */  "CCCCCCCC...T..CCCCCCCCC....CCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCC...C.g....CCCCCCCCC.....CCCCCCCCCCCC......C",
                    /* line */  "CCCC...C......CC.....CC......CC.......CC.g....C",
                    /* line */  "CCCC...C.....CC...g..CC.T....CC.g.....CC......C",
                    /* line */  "CCCCCCCC...CCCC......CC......CC.......CC....E.C",
                    /* line */  "C$...CCCCCCCCCC......CC...CCCCC.....T.CC......C",
                    /* line */  "C.$..CCCCCCCCCCC....CCCCCCCCCCC.......CCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CC$$CCC......CCCC...CCCC...CCCC..C",
                    /* line */  "CC..===......====.g.====...====..C",
                    /* line */  "CC$$CCC......CCCC...CCCC...CCCC..C",
                    /* line */  "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */  "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */  "CCCCCCCCC=CCCCCCCCCCCCCCC...==...C",
                    /* line */  "CC...CCC...CC..CC.....CCC...CCCCCC",
                    /* line */  "CC...===...CC..==...g.===...CC.zCC",
                    /* line */  "CC...CCC...CCCCCC.....CCCCCCCC..CC",
                    /* line */  "CCCCCCCCC=CCCCCCCCC...CCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC=CCC...CCC...CCC...CCC..C",
                    /* line */  "CCCCCCCCC=CCC.g.CCC...CCC.g.===..C",
                    /* line */  "C...CCCC...CC...CCCC.CCCC...CCC..C",
                    /* line */  "C.@.====.g.CCC=CCCCC.CCCCCCCCCC.EC",
                    /* line */  "C...CCCC...CCC=CCCCC.CCCCCCCCCC..C",
                    /* line */  "CCCCCCCCC=CCCC=CCCC...CCC....CC..C",
                    /* line */  "CCCCCCCCC=CCC..====.g.===..g.CC..C",
                    /* line */  "CCCCCCCCC=CCC..CCCC...CCC....CCCCC",
                    /* line */  "CCCCCCCCC=CCCC=CCCCC=CCCCCCCCCCCCC",
                    /* line */  "CC...CCC...CCC...CCC=CCCCCCCCCCCCC",
                    /* line */  "CC...===...CCC.g.==...CCCCC.....CC",
                    /* line */  "CC...CCC...CCC...CC.g.=====..g..CC",
                    /* line */  "CCC=CCCCC=CCCCCCCCC...CCCCC.....CC",
                    /* line */  "CCC=CCCCC=CCCCCCCCCC=CCCCCCCCC=CCC",
                    /* line */  "CCC=CCCC....CCCCCCC....CCCCCCC=CCC",
                    /* line */  "CCC=CCCC....=======....CCCCCCC=CCC",
                    /* line */  "CCC=CCCCCC..CCCCCCCCCCCCCCCCCC=CCC",
                    /* line */  "CC......CCCCCCCCC...CCCCCCCC....CC",
                    /* line */  "CC...g..=========...========.g$$CC",
                    /* line */  "CC......CCCCCCCCC...CCCCCCCC..$$CC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CC..CCC......CCCC...CCCC...CCCC..C",
                    /* line */  "CCg.===......====.g.====...====..C",
                    /* line */  "CC..CCC......CCCC...CCCC...CCCC..C",
                    /* line */  "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */  "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */  "CCCCCCCCC=CCCCCCCCCCCCCCC...==...C",
                    /* line */  "CC...CCC...CC$$CC.....CCC...CCCCCC",
                    /* line */  "CC...===...CC$$CC...g.CCC...CCz.CC",
                    /* line */  "CC...CCC...CCCCCC.....CCCC=CCC..CC",
                    /* line */  "CCC=CCCCC=CCCCCCCCC...CCCC=CCCCCCC",
                    /* line */  "CCC=CCCCC=CCC...CCC...CCC...CCC..C",
                    /* line */  "CCC=CCCCC=CCC.g.CCC...CCC.g.===..C",
                    /* line */  "C...CCCC...CC...CCCC.CCCC...CCC..C",
                    /* line */  "C.@.====.g.CCC=CCCCC.CCCCCCCCCC.EC",
                    /* line */  "C...CCCC...CCC=CCCCC.CCCCCCCCCC..C",
                    /* line */  "CCC=CCCCC=CCCC=CCCC...CCC....CC..C",
                    /* line */  "CCC=CCCCC=CCC..====.g.===..g.CC..C",
                    /* line */  "CCC=CCCCC=CCC..CCCC...CCC....CCCCC",
                    /* line */  "CCC=CCCCC=CCCC=CCCCC=CCCCCCC=CCCCC",
                    /* line */  "CC...CCC...CCC...CCC=CCCCCCC=CCCCC",
                    /* line */  "CC...===...CCC.g.==...CCCCC.....CC",
                    /* line */  "CC...CCC...CCC...CC.g.=====..g..CC",
                    /* line */  "CCC=CCCCC=CCCCCCCCC...CCCCC.....CC",
                    /* line */  "CCC=CCCCC=CCCCCCCCCC=CCCCCCCCC=CCC",
                    /* line */  "CCC=CCCC....CCCCCCC....CCCCCCC=CCC",
                    /* line */  "CCC=CCCC....=======....CCCCCCC=CCC",
                    /* line */  "CCC=CCCCCC..CCCCCCCCCCCCCCCCCC=CCC",
                    /* line */  "CC......CCCCCCCCC...CCCCCCCC....CC",
                    /* line */  "CC...g..=========...========.g..CC",
                    /* line */  "CC......CCCCCCCCC...CCCCCCCC....CC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'k' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.11", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CC@.$CCCC$.........CCCCEk$CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC...CCCC...CCCC...CCCC...CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC...CCCC...CCCC...CCCC...CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC........CCCCCC..........CC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCC.z.CCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.12", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCRCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CC@.$CCCC$.........CCCzE.$CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CCRCCC.CCCCCC.CCCRCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCRCCC.CCRCCC.CCRCCC.CRCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC...CCCC...CCCC...CCCC...CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CCCC.CRCCCC.CRCCCC.CCRCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCRCCC.CCRC",
                    /* line */  "CC.CCCRCC.CCCCCC.CCCCRC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC...CCCC...CCCC...CCCC...CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CRCC.CCRCCC.CCRCCC.CCRCCC.CC",
                    /* line */  "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */  "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCRCC.CCRCCC.CCCC",
                    /* line */  "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */  "CC$......$CCCCCC.........$CC",
                    /* line */  "CCCCCCCCCCCRCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.13", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCC",
                    /* line */  "C.CCC$===$CCCEC",
                    /* line */  "C.CCC.CCC.===.C",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.===.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.===.C",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgC",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgC",
                    /* line */  "C.CCC.===.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgC",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgC",
                    /* line */  "C.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC$C",
                    /* line */  "C@CCC.===.CCCzC",
                    /* line */  "CCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.14", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "C.CCC$===$CCCCCC.CRC$===$CCCEC",
                    /* line */  "C.CCC.CCC.===fCC.CCC.CCC.===fC",
                    /* line */  "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */  "C.===.CCC.CCC.CC.===.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.===.CC.CCC.CCC.===.C",
                    /* line */  "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */  "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */  "C.CCC.===.CCC.CC.CCC.===.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */  "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */  "C.CCC.CCC.CCC.CC.===.CCC.CCC.C",
                    /* line */  "C.CCC.CCC.CCC$CC$CRC.CCC.CCC$C",
                    /* line */  "C@CCC.===.CCC$CC$CCC.===.CCCzC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.15", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCC$$$$CCCCCCCC",
                    /* line */  "CCCCC.....===========.......CCCCCCCC",
                    /* line */  "CCCCC.CCCCCCCCCCCCCCCCCC....CCCCCCCC",
                    /* line */  "CCCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCC...CCCCCCCCCCCCCCCCCfCCCCCCCCCCC",
                    /* line */  "CCCC.g......................CCCCCCCC",
                    /* line */  "CCCC...CCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCCCC=CCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCCCC=CCCCCCCCC....CCCCCCCC=CCCCCCCC",
                    /* line */  "CCCCC=CCCCCCCCC.zz.CCCCCCCC=CCCCCCCC",
                    /* line */  "CCCC...CCCCCCCC....CCCCCCCC=CCCCCCCC",
                    /* line */  "CCCC...CCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */  "CCCC$$$CCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCCCCCfCCCCCCCCCC...fCCCCCC.CCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCC...CCCCCCC.CCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCCCCCC...CCCCCCC...CCCCCCC.CCCCCCCC",
                    /* line */  "C@......C....C....C....C......====.E",
                    /* line */  "CCC.CCCCCCCC...CCCCCCC...CC.CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCC.CCfCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCfCC.CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCfCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCC=CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */  "CCC=CCCCCCCCC...CCCCCCCCCC...CCCCCCC",
                    /* line */  "CCC=CCCCCCCCC.z..CCCCCCCCC.g.CCCCCCC",
                    /* line */  "CCC.CCCCCCCCC..z.CCCCCCCCC...CCCCCCC",
                    /* line */  "CCC.CCCCCCCCCC...CCCCCCCCCC=CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCfCC=CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */  "CCC.CCCCCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */  "CCC....CCCCCCCCCCCCCCCCCCC...CCCCCCC",
                    /* line */  "CCC..$$CCCCCCCCCCCCCCCCCCC...CCCCCCC",
                    /* line */  "CCC..$$CCCCCCCCCCCCCCCCCCC$$$CCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,``..``.`.`.`~.`.`.`..`.`..`,x",
                    /* line */  "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */  "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */  "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */  "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */  "xCCCCCCCCC`.``.`.`.`.`CC``,,,,,x",
                    /* line */  "x,,@,,,,,CC,,CCCCCC,,CC,,,,,E,,x",
                    /* line */  "x,,,,,,``CCCCCC.`zCCCC`.`.`,,,,x",
                    /* line */  "x,,,,`````,,``CCCCC``C,,``,,,,sx",
                    /* line */  "x,,``..`~.`.`.`..`.`.`C.`.`..`,x",
                    /* line */  "x,``.`.`~`.g.`.`.`.`..C.`..``,,x",
                    /* line */  "x,,````~``,,``,`,,,```,C``,g,,,x",
                    /* line */  "x,,,,`.~..`.`.`..g.````.C`.`,,sx",
                    /* line */  "x,,,``~`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */  "x,,,,,~``.`.`.`..`.`.`C``C,,,,,x",
                    /* line */  "x,,,,g~,,$,,,`````$`.C.`..C`.$,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xz,,,,,,,,,`,,,,C,,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,CC,,```,,``,,,,sx",
                    /* line */  "x,,``..``.`.`.`C.`.`.`..`.`..`,x",
                    /* line */  "x,``.`.`.`.`.CC`.`.`..g.`..``,,x",
                    /* line */  "x,,```````,CCC,`,,,```,,``,,C,,x",
                    /* line */  "x,,,,`.`..CCC.`..g.````..CCC,,sx",
                    /* line */  "xCCCCCCCCCCC.`..`.`.`.`.C``,,,,x",
                    /* line */  "xCCCCCCCCCC.``.`.`.`.`CC``,,,,,x",
                    /* line */  "x,,@,,,CCCC,,`,`,,,,,CC,,,,,E,,x",
                    /* line */  "x,,,,,,`CCCCCCC.`.CCCC`.`.`,,,,x",
                    /* line */  "x,,,,```CC,,``CCCCC``C,,``,,,,sx",
                    /* line */  "x,,``..`CC`.`.`..`.`.`C.`.`..`,x",
                    /* line */  "x,``.`.`C`.g.`.`.`.`..C.`..``,,x",
                    /* line */  "x,,````C``,,``,`,,,```,C``,g,,,x",
                    /* line */  "x,,,,`.C..`.`.`..g.````.C`.`,,sx",
                    /* line */  "x,,,``C`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */  "x,,,,,C``.`.`.`..`.`.`C``C,,,,,x",
                    /* line */  "x,,,,gC,,$,,,`````$`.C.`..C`.$,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,zx",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,``..``.`.`.`~.`.`.`..`.`..`,x",
                    /* line */  "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */  "x,,```````,,~`,`,,,```,,``,,~,,x",
                    /* line */  "x,,,,`.`..`.~.`..g.````..~~~,,sx",
                    /* line */  "x,,,````.`.~.`..`.`.`.`.~``,,,,x",
                    /* line */  "x~~~~~~~~~`.``.`.`.`.`~~``,,,,,x",
                    /* line */  "x,,@,,,,,~~,,`,`,,,,,~~,,,,,E,,x",
                    /* line */  "x,,,,,,``~~~~~~.`.~~~~`.`.`,,,,x",
                    /* line */  "x,,,,`````,,``~~~~~``~,,``,,,,sx",
                    /* line */  "x,,``..`~.`.`.`..`.`.`~.`.`..`,x",
                    /* line */  "x,``.`.`~`.g.`.`.`.`..~.`..``,,x",
                    /* line */  "x,,````~``,,``,`,,,```,~``,g,,,x",
                    /* line */  "x,,,,`.~..`.`.`..g.````.~`.`,,sx",
                    /* line */  "x,,,``~`.`.`.`..`.`.`.`~.~`,,,,x",
                    /* line */  "x,,,,,~``.`.`.`..`.`.`~``~,,,,,x",
                    /* line */  "x,,,,g~,,$,,,`````$`.~.`..~`.$,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "            xxxxxxxx            ",
                    /* line */  "            x$,gg`Ex            ",
                    /* line */  "    xxxx    x`,```,x            ",
                    /* line */  "    x.zx    x`````,x            ",
                    /* line */  "    xxxx    x`,`,`,x            ",
                    /* line */  "            x`,```,x      xxx   ",
                    /* line */  "            xCCCCCCx      xzx   ",
                    /* line */  "xxxxxxxxxxxxx`,`,`,xxxxxxxxsxxxx",
                    /* line */  "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,,,,~``.`.`.`..`.`.`````,,,,,x",
                    /* line */  "x,,,,g~,,$,,,`````$`.`.`..``.$,x",
                    /* line */  "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */  "            xCCCCCCx            ",
                    /* line */  "            x`````,x            ",
                    /* line */  "            x`````,x            ",
                    /* line */  "            x```,`,x            ",
                    /* line */  "            x`````,x            ",
                    /* line */  "            x`,```,x            ",
                    /* line */  "            x```,`,x            ",
                    /* line */  "            x`````,x            ",
                    /* line */  "            x`,```,x            ",
                    /* line */  "            x`````,x            ",
                    /* line */  "            x`,@,`,x            ",
                    /* line */  "            x`,`,`,x            ",
                    /* line */  "            xxxxxxxx            ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "            xxxxxxxx            ",
                    /* line */  "            x$,gg`Ex            ",
                    /* line */  "            x`,```,x            ",
                    /* line */  "            x`,```,x            ",
                    /* line */  "            xCCCCCCx            ",
                    /* line */  "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */  "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,,,,~``.`.`.`..`.`.`````,,,,,x",
                    /* line */  "x,,,,g~,,$,,,`````$`.`.`..``.$,x",
                    /* line */  "xsxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */  "xzx         xCCCCCCx            ",
                    /* line */  "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */  "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,,,,~``.`.`.`..`.`.`````,,,,,x",
                    /* line */  "x,,,,g~,,$,,,`````$`.`.`..``.$,x",
                    /* line */  "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */  "            xCCCCCCx            ",
                    /* line */  "            x`````,x            ",
                    /* line */  "            x`,@,`,x            ",
                    /* line */  "            x`,`,`,x            ",
                    /* line */  "            xxxxxxxx            ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xz,C,,,,,,,`,,,gEg,$,,,,,,,C,,$`x",
                    /* line */  "x,C,,`````,,``,``,,```,,``,,C,``x",
                    /* line */  "xC,``..``.`.`.``.`.`.`..`.`..C,`x",
                    /* line */  "x,``.`.`.`.`.```.`.`..`.`..``,C`x",
                    /* line */  "x,,```````,,``,`,,,```,,``,,`,,`x",
                    /* line */  "x,,,,`.`..`.`.`..`.````..```,,``x",
                    /* line */  "x,,,````.`.`.`..`.`.`.`.```,,,,`x",
                    /* line */  "x````````s,s,s,s,s,s,s,s````````x",
                    /* line */  "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */  "x```,,,,,,,,,,,,,,,,,,,,,,,,,```x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x```,,,,,,,,,,,,,,,,,,,,,,,,````x",
                    /* line */  "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */  "x````````,,,,,`````,,,,,`````C``x",
                    /* line */  "x``C``,````,`R,`,`,R,```,`,,,,,`x",
                    /* line */  "x``,`,`,`,`,,`,`,`,`,`,```C,,,,`x",
                    /* line */  "x`````C`,`,`,R,`,`,R,```,`,`,`,`x",
                    /* line */  "x``,```````,`,`,`,`,`,````,,,C,`x",
                    /* line */  "x$``````C`,`,R,`@`,R,`````C,,,,`x",
                    /* line */  "x``C```````,``,`,`,`,`,`,`,,,,$`x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$,C,,,,,,,`,,,gEg,$,,,,,,,C,,z`x",
                    /* line */  "x,C,,`````,,``,``,,```,,``,,C,``x",
                    /* line */  "xC,``..``.`.`.``.`.`.`..`.`..C,`x",
                    /* line */  "x,``.`.`.`.`.```.`.`..`.`..``,C`x",
                    /* line */  "x,,```````,,``,`,,,```,,``,,`,,`x",
                    /* line */  "x,,,,`.`..`.`.`..`.````..```,,``x",
                    /* line */  "x,,,````.`.`.`..`.`.`.`.```,,,,`x",
                    /* line */  "x````````s,s,s,s,s,s,s,s````````x",
                    /* line */  "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */  "x```,,,,,,,,,,,,,,,,,,,,,,,,,```x",
                    /* line */  "x``,,,,,,,,,```,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,```,,,,,```,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,```,,,,,,,``x",
                    /* line */  "x``CCCCCC,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,CCCCCC,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,CCCCCC,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,CCCCCC,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,CCCCCC,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,CCCCCC,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,CCC``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */  "x```,,,,,,,,,,,,,,,,,,,,,,,,````x",
                    /* line */  "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */  "x````````,,,,,`````,,,,,`````C``x",
                    /* line */  "x``C```````,`R,`,`,R,``,``,,,,,`x",
                    /* line */  "x``,`,`,`,`,,`,`,`,`,`````C,,,,`x",
                    /* line */  "x`````C`,`,`,R,`,`,R,`,`,`,`,`,`x",
                    /* line */  "x``````````,`,`,`,`,`,````,,,C,`x",
                    /* line */  "x$``````C`,`,R,`@`,R,`````C,,,,`x",
                    /* line */  "x``C```````,``,`,`,`,`,`,`,,,,$`x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$,,,,,,,,,`,,,z~,,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,``..``.`.`.`~.`.`.`..`.`E.`,x",
                    /* line */  "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */  "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */  "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */  "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */  "xCCCCCCCCC`.``.`.`.`.`CC``,,,,,x",
                    /* line */  "x,,,,,,,,CC,,`,`,,,,,CC,,,,,,,,x",
                    /* line */  "x,,,,,,``CCCCCC.`.CCCC`.`.`,,,,x",
                    /* line */  "x,,,,`````,,``CCCCC``C,,``,,,,sx",
                    /* line */  "x,,``..`~.`.`.`..`.`.`C.`.`..`,x",
                    /* line */  "x,``.`.`~`.g.`.`.`.`..C.`..``,,x",
                    /* line */  "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */  "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */  "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */  "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */  "x,,,,,,,,CC,,`,`,,,,,CC,,,,,E,,x",
                    /* line */  "x,,``..`~.`.`.`.C`.`.`C.`.`..`,x",
                    /* line */  "x,``.`.`~`.g.`.`CCC`..C.`..``,,x",
                    /* line */  "x,,````~``,,``CCCCCC``,C``,g,,,x",
                    /* line */  "x,,,,`.~..`.`.CC.`.C```.C`.`,,sx",
                    /* line */  "x,,,``~`.`.`.CC.`.`CC.`C.C`,,,,x",
                    /* line */  "x,,,,,~``.`.CCC.@`.CC`C``C,,,,,x",
                    /* line */  "x,,,,g~,,$,CCCC```$CCCC`..C`.$,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$,,,,,,,,,`,,,,~E,$,,,,,,,,,,~x",
                    /* line */  "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */  "x,,``..``.`.`.`~.`.`.`..`.`..`,x",
                    /* line */  "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */  "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */  "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */  "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */  "x,,$`..`~.`.`.`..`.`.`C.`.`.$`,x",
                    /* line */  "x,``.`.`~`.g.`.`.`.`..C.`z.``,,x",
                    /* line */  "x,,````~``,,``,`,,,```,C``,g,,,x",
                    /* line */  "x,,,,`.~..`.`.`..g.````.C`.`,,sx",
                    /* line */  "x,,,``~`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */  "x,$,,,~``.`.`.`.@`.`.`C``C,,,,,x",
                    /* line */  "x,,,,g~,,$,,,`````$`.C.`..C`.$,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x$$,g`````,,``,C,C,```,,``,,,$sx",
                    /* line */  "x$,,,,,,,,,`,,,CEC,$,,,,,,,,,,$x",
                    /* line */  "x,,,g`````,,``,C,C,```,,``,,,,sx",
                    /* line */  "x,,``..``.`.`.`C.C.`.`..`.`..`,x",
                    /* line */  "x,``.`.`.`.`.,,C.C.`..g.`..``,,x",
                    /* line */  "x,,```````,,,`CC,CC```,,``,,C,,x",
                    /* line */  "x,,z,`.$..`.,.CC.CC````..CCC,,sx",
                    /* line */  "x,,```````,,,`CC,CC```,,``,,C,,x",
                    /* line */  "x,,,````.`.,.`CCCCC.`.`.C``,,,,x",
                    /* line */  "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */  "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */  "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */  "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */  "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */  "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */  "x,,,,`````,,``CCCCC``C,,``,,,,sx",
                    /* line */  "x,,``..`,.`.`.`..`.`.`C.`.`..`,x",
                    /* line */  "x,``.$.`,`.g.`.`.`.`..C.`..``,,x",
                    /* line */  "x,,````,``,,``,`,,,```,C``,g,,,x",
                    /* line */  "x,,,,`.,..`.`.`..`.````.C`.`,,sx",
                    /* line */  "x,,,``,`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */  "x,,,,,,``.`.`.`.@`.`.`C``C,,,,,x",
                    /* line */  "x,,,,g,,,$,,,`````$`.C.`..C`.$,x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "RRRLLLLLRRLLLLLLLLLRRRRRLLLLLLLLLRRRLLRR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLzLLLRLLLLLLRR",
                    /* line */  "RLLLLLLLzLRLLLLLLLLLLLLLRLLLLLLLLLLLRLLR",
                    /* line */  "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRRR",
                    /* line */  "RRLLL$....$L........BLB....LLL.....LLLLR",
                    /* line */  "RRLLL..@...L.....g...L......L...g..LLLLR",
                    /* line */  "RLLLL.....LL........LL.....BLB.....LLLLR",
                    /* line */  "RLLRL..B.LLLL.B....LLL......LL...B.LRLLR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLLL......LLLLLLLLLLLR",
                    /* line */  "RLLLL..B...LL.BLL...LL..B..LLL...BLLLLLR",
                    /* line */  "RLRLL......L...L.....LLLLLLLL......LLLLR",
                    /* line */  "RLLLL.....BLB..L..g..LL.B..LL...g..LLRRR",
                    /* line */  "RLLRL.B....L...L.....L......L......LLLRR",
                    /* line */  "RLLLLLLLLLLLLLLL..o..L.....BLB..o..LLLLR",
                    /* line */  "RRLRL.B...LLL..L.....L..g...L......LLRLR",
                    /* line */  "RRLLL.........BLB....L.....LL......LRLLR",
                    /* line */  "RLLLLL...g.....L.....LLLLLLLLL.....LLLLR",
                    /* line */  "RLLLLL........LL.....LL....LLL..B..LRLRR",
                    /* line */  "RLRLLLLLLLLLLLLLL...BLB.....LLLLLLLLLLRR",
                    /* line */  "RLLLLLL.......LLLL...L......LL..B.LLLLRR",
                    /* line */  "RLLLLL....g....LLLLLLL......L......LLLLR",
                    /* line */  "RLLLL...g...g..L..$$$LB....BLB.....LRRLR",
                    /* line */  "RRLLL.........BLB.$$$LLLLLLLL......LLLLR",
                    /* line */  "RRLRL.....B....L..$$$LB....LLL..g..LLRRR",
                    /* line */  "RRLLLLLLLLLLLLLLLLLLLL......L......LLLRR",
                    /* line */  "RLLLLL....B...LLL...LL.....BLB.....LLLRR",
                    /* line */  "RLLLL...............BLB.....L......LRLLR",
                    /* line */  "RLLLL..g.............L......L.....LLLLLR",
                    /* line */  "RLRLLL.......B..LL..LL....LLLL..B.LLLLLR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLRR",
                    /* line */  "RLLLLL...L......LLL......LLL....B.LLLLLR",
                    /* line */  "RRLRL.o.BLB......L..g....BLB.......LLLLR",
                    /* line */  "RRLLL....L...g..BLB.......L...g....LLRRR",
                    /* line */  "RLLLLE..LLL.....LLL......LLL......LLLLLR",
                    /* line */  "RRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLR",
                    /* line */  "RRLRLLLLLLLRLLLRLLLLLLLLLLLLLLLLLLLLRLLR",
                    /* line */  "RRLLRLLLLRLLLLLLLLLLLLRLLLRLLLLLRLLLRLLR",
                    /* line */  "RLLLLLLLLLRRLLLRLLLLLRLLzLLLLRLLLLLRR$$R",
                    /* line */  "RRLRRLLLLLLLLLLRRLLLLLLLLLLLRRRLLLLR$$$R",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "RRRLLLLLRRLLLLLLLLLRRRRRRRRRRRRRLLLLLLLRRRLLRR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLRR",
                    /* line */  "RLLLLLLLLLRLLLLLLLLLLLLLzLLLLLRLLLLLLLLLLLRLLR",
                    /* line */  "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRRR",
                    /* line */  "RRLLL$,,,,,R,,,,,,,,,R,,,,,,,,,,,,,,,,o,BLLLLR",
                    /* line */  "RRLLL,@,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,o,ELLL,R",
                    /* line */  "RLLLL$,,,,,,,,,,R,,,,,,,,,,,,,,,,,,,,,o,BLLL,R",
                    /* line */  "RRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLR,R",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLR,R",
                    /* line */  "RLLLLLLLLLRLLLLLLLLzLLLLLLLLLLRLLLLLLLLLLLRR,R",
                    /* line */  "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLR$,R",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLR$$R",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };
    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "RRRLLLLLRRLLLLLLLLLRRRRRRRRRRRRRLLLLLLLRRRLLRR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLRR",
                    /* line */  "RLLLLLLLLLRLLLLLLLLLLLLLLLLLLLRLLLLLLLLLLLRLLR",
                    /* line */  "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */  "RLLLLLLLLLLLLzLLLLLL$,,,,,$LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,R,,,,,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,,,,R,,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,,,,,,,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,,,,,R,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RRLLLB,,,,,R,,,,,,,,,R,,,,,,,,,,,,,,,,o,,LLLLR",
                    /* line */  "RRLLL,@,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,o,,LLLLR",
                    /* line */  "RLLLL$,,,,,,,,,,R,,,,,,,,,,,,,,R,,,,,,o,,LLLLR",
                    /* line */  "RLLLLB,,,,,,,,,,,,,,,,B,B,,,,,,,,,,,,,o,,LLLLR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLzLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLzLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLoRRoRRoLLLLLLLLLLLLLLLLRRR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLLoRRoRRoLLLLLLLLLLLLLLLLRRR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLLR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLLR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLL,LLLLLLLzLLL,,,LLLLLLLR",
                    /* line */  "RRRLRLL,,,,LLLLLRLLLLLLLLLLLLLLLLL,,$RLLLLLLLR",
                    /* line */  "RRRLRLLL,$$,LLLLRLLLLLLLLLLLLLLLLL,$,,LLLLLLLR",
                    /* line */  "RRRLRLLLL,,,,LLLRLLLLLLLLLLLLLLLLLL,,,LLLLLLLR",
                    /* line */  "RRLLLLLLLLLLLLLLLLLLB,,,,,BLLLLLLLLLLLLLLLLRLR",
                    /* line */  "RLLLLLLLLLLLLLLLLLLL,,,E,,,LLLLLLLLLLLLLLLLRRR",
                    /* line */  "RRLLLLLLLLLLLLLLLLLLB,,,,,BLLLLLLLLLLLLLLLLRLR",
                    /* line */  "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLLR",
                    /* line */  "RLLLLLLLLLRLLLLLLLLLLLLLLLLLLLRLLLLLLLLLLLRLLR",
                    /* line */  "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */  "RfLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRfR",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };
    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "LLRLLLLLLLLLRLRLLLLLRLLLLLLL",
                    /* line */  "LRLLLLLLLLLLLLLLRLLLRLLLLLLL",
                    /* line */  "LL@,$LLLL$,,,,,,,,,LLLLEf$LL",
                    /* line */  "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */  "LLLL,LLRLLL,LLLLLL,LLLRLLoLL",
                    /* line */  "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */  "LL,,LLLLL,,gLLLL,,LLLLL,,LLL",
                    /* line */  "LL,LLLLLL,LLLLLL,LLLzLL,LLLL",
                    /* line */  "LL,LLRLLL,LLRLLL,LLRLLL,LRLL",
                    /* line */  "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */  "LL,,,LLLL,,,LLLL,,,LLLL,,,LL",
                    /* line */  "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */  "LLLL,LRLLLL,LRLLLL,LLRLLL,LL",
                    /* line */  "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */  "LL,,LLLLL,,gLLLL,,LLLLL,,LLL",
                    /* line */  "LL,LLLLLL,LLLLLL,LLRLLL,LLRL",
                    /* line */  "LL,LLLRLL,LLLLLL,LLLzRL,LLLL",
                    /* line */  "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */  "LL,,oLLLL,,,LLLL,,,LLLL,,,LL",
                    /* line */  "LLLL,LLLLLLoLLLLLL,LLLLLL,LL",
                    /* line */  "LRLL,LLRLLL,LLRLLL,LLRLLL,LL",
                    /* line */  "LLLL,LLLLLL,LLLLLLoLLLLLL,LL",
                    /* line */  "LL,,LLLLL,,gLLLL,,LLLLL,,LLL",
                    /* line */  "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */  "LL,LLLLLL,LLLRLL,LLRLLL,LLLL",
                    /* line */  "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */  "LL$,,,,,,$LLLLLL,,,,,,,,,$LL",
                    /* line */  "LLLLLLLLLLLRLLLLLLLLLLLLLLLL",
                    /* line */  "LLLLLLLLLLLLLLLLLLLLLLLLLLLL",
                    /* end */ nullptr);
  }
}
