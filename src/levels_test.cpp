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

LevelGenOverrides no_overrides;

//
// Create all test levels
//
void levels_test(Gamep g)
{
  TRACE();

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "simple", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.@x.R..xx",
                  /* line */  "xx.xL....xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss2"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "boss", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "x@WWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWxxxWWWWxxxx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWx",
                    /* line */  "xxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("phantom_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "mob", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxx",
                    /* line */  "x............x",
                    /* line */  "x............x",
                    /* line */  "x....x.......x",
                    /* line */  "x....x....x..x",
                    /* line */  "x@...x....x.gx",
                    /* line */  "x....x....x..x",
                    /* line */  "x....x.......x",
                    /* line */  "x............x",
                    /* line */  "x............x",
                    /* line */  "xxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_incin"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chain_reaction", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "x$$$$$$$$$x",
                    /* line */  "x$........x",
                    /* line */  "x$........x",
                    /* line */  "x$........x",
                    /* line */  "x$.@$$$$$$x",
                    /* line */  "x$.......$x",
                    /* line */  "x$.......$x",
                    /* line */  "x$.......$x",
                    /* line */  "x$$$$$$$$$x",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_invis"); };
    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "invisibility", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxx",
                    /* line */  "x.......x",
                    /* line */  "x......mx",
                    /* line */  "x.......x",
                    /* line */  "x.......x",
                    /* line */  "x@$....mx",
                    /* line */  "x.......x",
                    /* line */  "x.......x",
                    /* line */  "x..x....x",
                    /* line */  "x..x....x",
                    /* line */  "x..x....x",
                    /* line */  "x..x....x",
                    /* line */  "xxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "treasure", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "x.....a...x",
                    /* line */  "x.........x",
                    /* line */  "x.$$$$$$$$x",
                    /* line */  "x.$$$$$$$$x",
                    /* line */  "x@$$$$$$$$x",
                    /* line */  "x.$$$$$$$$x",
                    /* line */  "x.........x",
                    /* line */  "x.........x",
                    /* line */  "x.....a...x",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("trap_chasm"); };
    overrides.o[ 'b' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("trap_gas_death"); };
    overrides.o[ 'c' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("trap_gas_explosive"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "traps", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "x.........x",
                    /* line */  "x..a......x",
                    /* line */  "x.........x",
                    /* line */  "x@..b.....x",
                    /* line */  "x.....c...x",
                    /* line */  "x.........x",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("chocolate_frog"); };
    overrides.o[ 'b' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("clown_meat"); };
    overrides.o[ 'c' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("minotorte"); };
    overrides.o[ 'd' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("eyes_in_a_jar"); };
    overrides.o[ 'e' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("fairy_cake"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "food", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "x.........x",
                    /* line */  "x..a......x",
                    /* line */  "x......e..x",
                    /* line */  "x@..b.....x",
                    /* line */  "x.....c...x",
                    /* line */  "x..d......x",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides const overrides;

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "generator", __FUNCTION__, __LINE__, no_overrides, 0,
                    /* line */  "XXXXXXXXXXXXXX",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X.@..g.......X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("cleaner"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "cleaner", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXX",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X......@...M.X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("voider"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "rubble", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXX",
                    /* line */  "X..r.....r...X",
                    /* line */  "XxxxxxxxxxxxxX",
                    /* line */  "X@.r``...r...X",
                    /* line */  "XxxxxxxxxxxxxX",
                    /* line */  "X..r.....r...X",
                    /* line */  "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spiderweb"); };
    //    overrides.o[ '$' ].get_tp =  [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boots_spider"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "spiderweb", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXX",
                    /* line */  "XxxxxxxxxxxxxX",
                    /* line */  "X.@$wwwwwww..X",
                    /* line */  "XxxxxxxxxxxxxX",
                    /* line */  "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };
    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '1' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_baby"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "spider", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXX",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X.....x.mmmmmX",
                    /* line */  "X.@...x.mmmmmX",
                    /* line */  "X.....xxxxxxxX",
                    /* line */  "X............X",
                    /* line */  "X............X",
                    /* line */  "X.......M.M..X",
                    /* line */  "X.....x......X",
                    /* line */  "X.....x......X",
                    /* line */  "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "ogrik", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXX",
                    /* line */  "X..~WWW~.....X",
                    /* line */  "X..~WWW~.....X",
                    /* line */  "X.@~WWW~..m..X",
                    /* line */  "X..~WWW~.....X",
                    /* line */  "X..~WWW~.....X",
                    /* line */  "X..~WWW~.....X",
                    /* line */  "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_levit"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXXXXXXXXXXXXXX",
                    /* line */  "X.......CCC.bBb.LLL......X",
                    /* line */  "X.......CCC.....LLL......X",
                    /* line */  "X.......CCC.$...LLL......X",
                    /* line */  "X.......CCC.@.b.LLL......X",
                    /* line */  "X.......CCC.....LLL......X",
                    /* line */  "X.......CCC.WWW.LLL......X",
                    /* line */  "X.......CCC.WWW.LLL......X",
                    /* line */  "XXXXXXXXXXXXXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_stealth"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "foliage", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxx",
                    /* line */  "x`.@.`x",
                    /* line */  "x`...`x",
                    /* line */  "x`````x",
                    /* line */  "x.~~~.x",
                    /* line */  "x.~~~.x",
                    /* line */  "x..~..x",
                    /* line */  "x.....x",
                    /* line */  "x....mx",
                    /* line */  "xxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "wall-walker", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXX",
                    /* line */  "X..x..X",
                    /* line */  "X..+..X",
                    /* line */  "X@.v..X",
                    /* line */  "X..v..X",
                    /* line */  "X..x..X",
                    /* line */  "XXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_disloc"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXX",
                    /* line */  "X......CX",
                    /* line */  "X......CX",
                    /* line */  "X@$...mTX",
                    /* line */  "X......CX",
                    /* line */  "X......CX",
                    /* line */  "XXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test2b", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXX",
                    /* line */  "X.===.X",
                    /* line */  "X.CCC.X",
                    /* line */  "X.CCC.X",
                    /* line */  "X@CCCmX",
                    /* line */  "XXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };
    overrides.o[ 'k' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "avoid-water", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXXX",
                    /* line */  "X..~~.xkk.k.kkX",
                    /* line */  "X..==.x.k..kk.X",
                    /* line */  "X..~~.xk.k.kk.X",
                    /* line */  "X..~~.xkk.k.k.X",
                    /* line */  "X@.~~.xk.k.kkmX",
                    /* line */  "XXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "avoid-chasm", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXXX",
                    /* line */  "X.CCC.CCC.CCC.X",
                    /* line */  "X.===.CCC.===.X",
                    /* line */  "X.CCC.CCC.CCC.X",
                    /* line */  "X.CCC.===.CCC.X",
                    /* line */  "X@CCC.CCC.CCCmX",
                    /* line */  "XXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "avoid-lava", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXXXXXXXXXX",
                    /* line */  "X.LLL.LLL.LLL.X",
                    /* line */  "X.===.LLL.===.X",
                    /* line */  "X.LLL.LLL.LLL.X",
                    /* line */  "X.LLL.===.LLL.X",
                    /* line */  "X@LLL.LLL.LLLmX",
                    /* line */  "XXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXX",
                    /* line */  "X...x.X",
                    /* line */  "X.x.x.X",
                    /* line */  "X.x.xmX",
                    /* line */  "X.x.x.X",
                    /* line */  "X@x...X",
                    /* line */  "XXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXX",
                    /* line */  "X.C...X",
                    /* line */  "X.CC..X",
                    /* line */  "X.CCC.X",
                    /* line */  "X.CCC.X",
                    /* line */  "X@CCCmX",
                    /* line */  "XxxxXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "argusul", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "XXXXXXX",
                    /* line */  "X.C...X",
                    /* line */  "X.CC..X",
                    /* line */  "X.CCC.X",
                    /* line */  "X.CCC.X",
                    /* line */  "X@CCCmX",
                    /* line */  "XxxxXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "monst.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................x",
                    /* line */  "x........C.....................x",
                    /* line */  "x..m.....C...m.................x",
                    /* line */  "x.mmm....C..mm.................x",
                    /* line */  "x.m@m....C..mm.................x",
                    /* line */  "x.mmm....C..mm.................x",
                    /* line */  "x..m.....C...m.................x",
                    /* line */  "x........C.....................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..CCCCCCCCCCCCCCCCCCCCCCC.....x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "monst", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................x",
                    /* line */  "x...xxxxxxx....................x",
                    /* line */  "x...x..........................x",
                    /* line */  "x...x..........................x",
                    /* line */  "x...x..........................x",
                    /* line */  "x...x..........................x",
                    /* line */  "x...x..........................x",
                    /* line */  "x...@...E......................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "x..............................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("horseshoe"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_invis"); };
    overrides.o[ 'b' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boots_fire"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "lava", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "xx.....LL.x",
                    /* line */  "xx....LLL.x",
                    /* line */  "xxb..LLLL.x",
                    /* line */  "xx@$LLLLL.x",
                    /* line */  "xx..LLLLL.x",
                    /* line */  "xx..LLLLL.x",
                    /* line */  "xx..LLL.L.x",
                    /* line */  "xx..LL....x",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "rock", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xx.......xx",
                  /* line */  "xx...R...xx",
                  /* line */  "xx...R...xx",
                  /* line */  "xx.@.R...xx",
                  /* line */  "xx...R...xx",
                  /* line */  "xx...R...xx",
                  /* line */  "xx.......xx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "border", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xx.......xx",
                  /* line */  "xx...X...xx",
                  /* line */  "xx...X...xx",
                  /* line */  "xx.@.X...xx",
                  /* line */  "xx...X...xx",
                  /* line */  "xx...X...xx",
                  /* line */  "xx.......xx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton"); };
    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mummy"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chasm.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "x....xCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "x..LLxCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "xxxxxxCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCxxxxxxxxxxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx....@....xCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx......R,.xCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx....gR.,.xCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx~~~.C.W,.xCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx$.~.C.W..xCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx...CCCLLxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx...CCCLLxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx..CCCCLLxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx.``CCCLLxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCx.``CCCCLxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCxxxxxxxxxxxCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chasm.2", __FUNCTION__, __LINE__, no_overrides, 0,
                    /* line */  "xxxxxxxxxxx", // next level down
                    /* line */  "xmmmmxxxxxx",
                    /* line */  "xx$$$$$LLLx",
                    /* line */  "xx$$$$$LLLx",
                    /* line */  "xxL..$$LLLx",
                    /* line */  "xxL..$$.LLx",
                    /* line */  "xxL..$$..Lx",
                    /* line */  "xxL......xx",
                    /* line */  "xxL...@..xx",
                    /* line */  "xxLELLLLLxx",
                    /* line */  "xxL.LLLLLxx",
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chasm", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "xxxxxxxxxxx", // all other chasm levels
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx....@..xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.......xx",
                  /* line */  "xx.E.....xx",
                  /* line */  "xx.......xx",
                  /* line */  "xxxxxxxxxxx",
                  /* line */  "xxxxxxxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };
    overrides.o[ 'k' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '!' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("fire"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "fire", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "xx...!!!sxx",
                    /* line */  "xx...!!!!xx",
                    /* line */  "xx...!!!.xx",
                    /* line */  "xx.@.!!!mxx",
                    /* line */  "xx...!!!!xx",
                    /* line */  "xx.E.!!!kxx",
                    /* line */  "xx...!!!!xx",
                    /* line */  "xxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "firemaze", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  "           ",
                  /* line */  "  xxxxxxx  ",
                  /* line */  "  xxxbbbx  ",
                  /* line */  "  xxxbxbx  ",
                  /* line */  "  x@!bxbx  ",
                  /* line */  "  xxxxxbx  ",
                  /* line */  "  xbbbbbx  ",
                  /* line */  "  xxxxxxx  ",
                  /* line */  "           ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "bridge1", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " x..CCC..x ",
                  /* line */  " x.@====.x ",
                  /* line */  " x..CCC..x ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "bridge2", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " x..LLL..x ",
                  /* line */  " x.@====.x ",
                  /* line */  " x..LLL..x ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "shove", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " x....C..x ",
                  /* line */  " x@..gC..x ",
                  /* line */  " x....C..x ",
                  /* line */  " x...gL..x ",
                  /* line */  " x....L..x ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "shove.9", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  " x.......x ",
                  /* line */  " x..E....x ",
                  /* line */  " x.......x ",
                  /* line */  " x@......x ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " x.......x ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "barrel", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  " x.......x ",
                  /* line */  " xbbbbbb.x ",
                  /* line */  " xb....b.x ",
                  /* line */  " xb.@..b.x ",
                  /* line */  " xb....b.x ",
                  /* line */  " xbbbbbb.x ",
                  /* line */  " x.......x ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "door_secret", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxx     ",
                  /* line */  " x...x     ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x...x...x ",
                  /* line */  " x..@s..mx ",
                  /* line */  " x...x...x ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x...x     ",
                  /* line */  " xxxxx     ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "door_unlocked", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxx     ",
                  /* line */  " x...x     ",
                  /* line */  " xmmmxxxxx ",
                  /* line */  " x...x...x ",
                  /* line */  " x@..D...x ",
                  /* line */  " x...x...x ",
                  /* line */  " xk..+...x ",
                  /* line */  " x...x...x ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x...x     ",
                  /* line */  " xxxxx     ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "door_locked", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxx     ",
                  /* line */  " x...x     ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x...x..mx ",
                  /* line */  " x@.k+...x ",
                  /* line */  " x...x...x ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x...x     ",
                  /* line */  " xxxxx     ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "magic_wall", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxx     ",
                  /* line */  " x...x     ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x..._..mx ",
                  /* line */  " x@.k_...x ",
                  /* line */  " x..._...x ",
                  /* line */  " x...xxxxx ",
                  /* line */  " x...x     ",
                  /* line */  " xxxxx     ",
                  /* line */  "           ",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spell_stone"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "spell_stone", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "           ",
                    /* line */  " xxxxx     ",
                    /* line */  " x...x     ",
                    /* line */  " x...xxxxx ",
                    /* line */  " x.......x ",
                    /* line */  " x@..$...x ",
                    /* line */  " x.......x ",
                    /* line */  " x...xxxxx ",
                    /* line */  " x...x     ",
                    /* line */  " xxxxx     ",
                    /* line */  "           ",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "item", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "           ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  " x...$$$$x ",
                  /* line */  " x...$$$$x ",
                  /* line */  " x...$$$$x ",
                  /* line */  " x..@$$$$x ",
                  /* line */  " x...$$$$x ",
                  /* line */  " x...$$$$x ",
                  /* line */  " x...$$$$x ",
                  /* line */  " xxxxxxxxx ",
                  /* line */  "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "web", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "       ",
                  /* line */  " xxxxx ",
                  /* line */  " x@..x ",
                  /* line */  " xxx.x ",
                  /* line */  "   x.x ",
                  /* line */  " xxx.x ",
                  /* line */  " x...x ",
                  /* line */  " x.xxx ",
                  /* line */  " x.x   ",
                  /* line */  " x.xxx ",
                  /* line */  " x...x ",
                  /* line */  " xxx.x ",
                  /* line */  "   x.x ",
                  /* line */  " xxx.x ",
                  /* line */  " x...x ",
                  /* line */  " x.xxx ",
                  /* line */  " x.x   ",
                  /* line */  " x.xxx ",
                  /* line */  " x...x ",
                  /* line */  " xxx.x ",
                  /* line */  "   x.x ",
                  /* line */  " xxx.x ",
                  /* line */  " x..Mx ",
                  /* line */  " x.xxx ",
                  /* line */  " x.x   ",
                  /* line */  " x.xxx ",
                  /* line */  " x..Ex ",
                  /* line */  " xxxxx ",
                  /* line */  "       ",
                  /* end */ nullptr);

  {
    LevelGenOverrides const overrides;

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "teleport", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "                   ",
                    /* line */  "xxxxxx             ",
                    /* line */  "x....x             ",
                    /* line */  "x....xxxxxxxxxxxxxx",
                    /* line */  "x............x....x",
                    /* line */  "x...........TxT...x",
                    /* line */  "x............x....x",
                    /* line */  "x............x....x",
                    /* line */  "x............x....x",
                    /* line */  "x......T.....x....x",
                    /* line */  "xxxxxxxxxxxxxx....x",
                    /* line */  "x......T.....x....x",
                    /* line */  "x............x....x",
                    /* line */  "x............x..T.x",
                    /* line */  "x.......@.xxxxxxxxx",
                    /* line */  "x.........x.....T.x",
                    /* line */  "x........TxT......x",
                    /* line */  "x.........x.......x",
                    /* line */  "xxxxxxxxxxxxxxxxxxx",
                    /* line */  "                   ",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "teleport_large", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */  "xxxxxxCCCCCCCCCCCCCCCCCCxxxxxxxx",
                  /* line */  "x....xCCCCCCCCCCCCCCCCCCx..T...x",
                  /* line */  "x...TxCCCCCCCCCCCCCCCCCCx......x",
                  /* line */  "xxxx.xCCCCCCCCCCCCCCCCCCxxxxxxxx",
                  /* line */  "CCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "CCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "CCCC.CCCCCCCCCCCCCCCCCxxxxxCCCCC",
                  /* line */  "CCCC.CCCCCCCCCCCCCCCCCx...xCCCCC",
                  /* line */  "CCCC....................T.xCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCx...xCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCxxxxxCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCxxxxxxxxxCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCx.......xCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCx.@..T..xCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCx.......xCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCx.......xCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCxxxxxxxxxCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "xxxxxCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "x...xCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "x.T.xCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "x...xCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "xxxxxCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCxxxxx",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCx...x",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCx.T.x",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCx...x",
                  /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;
    overrides.o[ '1' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };
    overrides.o[ '2' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "empty", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............1....@...2......................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "x..............................................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_mand("ogrik"), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "water", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWRWWWWWWWWWWWWWx",
                    /* line */  "xWWWmWWWRW~~~WWWWWWWWWWRWWWWWWWx",
                    /* line */  "xWWWWWWWW~~~~~WWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWW~~~~~~~~~~WWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWW~~~~,,,W~RRRWWWWWmWWWx",
                    /* line */  "xWWWWWW...WWW~,@,WW...WWWWWWWWWx",
                    /* line */  "xWWWWWW.B.WWW~,,,WW.B.WWWWWWWWWx",
                    /* line */  "xWWWWWW...WWW~WWWWW...RWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWRWWWWWWWWWW,,,WWWWWWWWWx",
                    /* line */  "xWWWmWWWWWWWWWWRWWW,B,WWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWW,,,WWWWWWWWWx",
                    /* line */  "xWWWWWWWWWW,,,WWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWW,B,WWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWW,,,WWWWWWWWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWmWWWWWWWWWWx",
                    /* line */  "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].do_thing_spawn = [](Gamep g_in, Levelsp v, Levelp l, const bpoint &at, ThingEvent *e) -> Thingp {
      (void) thing_spawn(g_in, v, l, tp_find_mand("ogrik"), at, e);
      (void) thing_spawn(g_in, v, l, tp_first(is_water_deep), at, e);
      (void) tp_push(g_in, v, l, tp_first(is_dirt), at);
      return thing_spawn(g_in, v, l, tp_first(is_water_shallow), at, e);
    };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "environ", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xLLL,````,,!!!!!!!!..x",
                    /* line */  "xLL.,,,``,,,,!!!@!!!!x",
                    /* line */  "x...~~,,,,,,,.!!!!!!!!",
                    /* line */  "x~~WW~~~~,,,.........x",
                    /* line */  "x~~~WWWW~~W~,,,,,,,,,x",
                    /* line */  "x~~~~~~~~~W~~~~~~~~~~x",
                    /* line */  "x~~~,,,W~~~~~WWWWmWW~x",
                    /* line */  "x~W~,.,WW...~WWWWWWW~x",
                    /* line */  "xW~~,,,WW.B.~WWWWWWW~x",
                    /* line */  "xWW~~~~~~...~WWWW~~~~x",
                    /* line */  "xWWWWWWW~~~~~WWW~,,,,x",
                    /* line */  "x,,,WWWWWW~~~~~~~,CCCx",
                    /* line */  "x,B,~WW~~~,,,,,,,CCCCx",
                    /* line */  "x,,,~~~~,,,CCCCCCCCCCx",
                    /* line */  "xW~~~,,,,CCCCCCCCCCCCx",
                    /* line */  "x~~,,,CCCCCCCCCCCCCCCx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '&' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("gas_explosive"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "gas_explosive", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxx",
                    /* line */  "x&&&&&x",
                    /* line */  "x&&&&&x",
                    /* line */  "x&&@&Bx",
                    /* line */  "x&&&&&x",
                    /* line */  "x&&&&&x",
                    /* line */  "xxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides const overrides;

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "temple", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x.....m........................x",
                    /* line */  "x...z...B......................x",
                    /* line */  "x...@...Z......................x",
                    /* line */  "x......mB......................x",
                    /* line */  "x..xxx.xxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */  "x..............................x",
                    /* line */  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }
}
