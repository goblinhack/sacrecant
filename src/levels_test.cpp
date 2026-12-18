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
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.@x.R..xx",
                  /* line */ (const char *) "xx.xL....xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss2"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "boss", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxxxxx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "x@WWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWxxxWWWWxxxx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWx",
                    /* line */ (const char *) "xxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("phantom_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "mob", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxxxxx",
                    /* line */ (const char *) "x............x",
                    /* line */ (const char *) "x............x",
                    /* line */ (const char *) "x....x.......x",
                    /* line */ (const char *) "x....x....x..x",
                    /* line */ (const char *) "x@...x....x.gx",
                    /* line */ (const char *) "x....x....x..x",
                    /* line */ (const char *) "x....x.......x",
                    /* line */ (const char *) "x............x",
                    /* line */ (const char *) "x............x",
                    /* line */ (const char *) "xxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_incin"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chain_reaction", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "x$$$$$$$$$x",
                    /* line */ (const char *) "x$........x",
                    /* line */ (const char *) "x$........x",
                    /* line */ (const char *) "x$........x",
                    /* line */ (const char *) "x$.@$$$$$$x",
                    /* line */ (const char *) "x$.......$x",
                    /* line */ (const char *) "x$.......$x",
                    /* line */ (const char *) "x$.......$x",
                    /* line */ (const char *) "x$$$$$$$$$x",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_invis"); };
    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "invisibility", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxx",
                    /* line */ (const char *) "x.......x",
                    /* line */ (const char *) "x......mx",
                    /* line */ (const char *) "x.......x",
                    /* line */ (const char *) "x.......x",
                    /* line */ (const char *) "x@$....mx",
                    /* line */ (const char *) "x.......x",
                    /* line */ (const char *) "x.......x",
                    /* line */ (const char *) "x..x....x",
                    /* line */ (const char *) "x..x....x",
                    /* line */ (const char *) "x..x....x",
                    /* line */ (const char *) "x..x....x",
                    /* line */ (const char *) "xxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "treasure", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "x.....a...x",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "x.$$$$$$$$x",
                    /* line */ (const char *) "x.$$$$$$$$x",
                    /* line */ (const char *) "x@$$$$$$$$x",
                    /* line */ (const char *) "x.$$$$$$$$x",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "x.....a...x",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("trap_chasm"); };
    overrides.o[ 'b' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("trap_gas_death"); };
    overrides.o[ 'c' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("trap_gas_explosive"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "traps", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "x..a......x",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "x@..b.....x",
                    /* line */ (const char *) "x.....c...x",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "xxxxxxxxxxx",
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
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "x.........x",
                    /* line */ (const char *) "x..a......x",
                    /* line */ (const char *) "x......e..x",
                    /* line */ (const char *) "x@..b.....x",
                    /* line */ (const char *) "x.....c...x",
                    /* line */ (const char *) "x..d......x",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides const overrides;

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "generator", __FUNCTION__, __LINE__, no_overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X.@..g.......X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("cleaner"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "cleaner", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X......@...M.X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("voider"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "rubble", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* line */ (const char *) "X..r.....r...X",
                    /* line */ (const char *) "XxxxxxxxxxxxxX",
                    /* line */ (const char *) "X@.r``...r...X",
                    /* line */ (const char *) "XxxxxxxxxxxxxX",
                    /* line */ (const char *) "X..r.....r...X",
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spiderweb"); };
    //    overrides.o[ '$' ].get_tp =  [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boots_spider"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "spiderweb", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* line */ (const char *) "XxxxxxxxxxxxxX",
                    /* line */ (const char *) "X.@$wwwwwww..X",
                    /* line */ (const char *) "XxxxxxxxxxxxxX",
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };
    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '1' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_baby"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "spider", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X.....x.mmmmmX",
                    /* line */ (const char *) "X.@...x.mmmmmX",
                    /* line */ (const char *) "X.....xxxxxxxX",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X............X",
                    /* line */ (const char *) "X.......M.M..X",
                    /* line */ (const char *) "X.....x......X",
                    /* line */ (const char *) "X.....x......X",
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "ogrik", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* line */ (const char *) "X..~WWW~.....X",
                    /* line */ (const char *) "X..~WWW~.....X",
                    /* line */ (const char *) "X.@~WWW~..m..X",
                    /* line */ (const char *) "X..~WWW~.....X",
                    /* line */ (const char *) "X..~WWW~.....X",
                    /* line */ (const char *) "X..~WWW~.....X",
                    /* line */ (const char *) "XXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_levit"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXXXXXXXXXXXXXX",
                    /* line */ (const char *) "X.......CCC.bBb.LLL......X",
                    /* line */ (const char *) "X.......CCC.....LLL......X",
                    /* line */ (const char *) "X.......CCC.$...LLL......X",
                    /* line */ (const char *) "X.......CCC.@.b.LLL......X",
                    /* line */ (const char *) "X.......CCC.....LLL......X",
                    /* line */ (const char *) "X.......CCC.WWW.LLL......X",
                    /* line */ (const char *) "X.......CCC.WWW.LLL......X",
                    /* line */ (const char *) "XXXXXXXXXXXXXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_stealth"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "foliage", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxx",
                    /* line */ (const char *) "x`.@.`x",
                    /* line */ (const char *) "x`...`x",
                    /* line */ (const char *) "x`````x",
                    /* line */ (const char *) "x.~~~.x",
                    /* line */ (const char *) "x.~~~.x",
                    /* line */ (const char *) "x..~..x",
                    /* line */ (const char *) "x.....x",
                    /* line */ (const char *) "x....mx",
                    /* line */ (const char *) "xxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "wall-walker", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXX",
                    /* line */ (const char *) "X..x..X",
                    /* line */ (const char *) "X..+..X",
                    /* line */ (const char *) "X@.v..X",
                    /* line */ (const char *) "X..v..X",
                    /* line */ (const char *) "X..x..X",
                    /* line */ (const char *) "XXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_disloc"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXX",
                    /* line */ (const char *) "X......CX",
                    /* line */ (const char *) "X......CX",
                    /* line */ (const char *) "X@$...mTX",
                    /* line */ (const char *) "X......CX",
                    /* line */ (const char *) "X......CX",
                    /* line */ (const char *) "XXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test2b", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXX",
                    /* line */ (const char *) "X.===.X",
                    /* line */ (const char *) "X.CCC.X",
                    /* line */ (const char *) "X.CCC.X",
                    /* line */ (const char *) "X@CCCmX",
                    /* line */ (const char *) "XXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };
    overrides.o[ 'k' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "avoid-water", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXXX",
                    /* line */ (const char *) "X..~~.xkk.k.kkX",
                    /* line */ (const char *) "X..==.x.k..kk.X",
                    /* line */ (const char *) "X..~~.xk.k.kk.X",
                    /* line */ (const char *) "X..~~.xkk.k.k.X",
                    /* line */ (const char *) "X@.~~.xk.k.kkmX",
                    /* line */ (const char *) "XXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "avoid-chasm", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXXX",
                    /* line */ (const char *) "X.CCC.CCC.CCC.X",
                    /* line */ (const char *) "X.===.CCC.===.X",
                    /* line */ (const char *) "X.CCC.CCC.CCC.X",
                    /* line */ (const char *) "X.CCC.===.CCC.X",
                    /* line */ (const char *) "X@CCC.CCC.CCCmX",
                    /* line */ (const char *) "XXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "avoid-lava", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXXXXXXXXXX",
                    /* line */ (const char *) "X.LLL.LLL.LLL.X",
                    /* line */ (const char *) "X.===.LLL.===.X",
                    /* line */ (const char *) "X.LLL.LLL.LLL.X",
                    /* line */ (const char *) "X.LLL.===.LLL.X",
                    /* line */ (const char *) "X@LLL.LLL.LLLmX",
                    /* line */ (const char *) "XXXXXXXXXXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXX",
                    /* line */ (const char *) "X...x.X",
                    /* line */ (const char *) "X.x.x.X",
                    /* line */ (const char *) "X.x.xmX",
                    /* line */ (const char *) "X.x.x.X",
                    /* line */ (const char *) "X@x...X",
                    /* line */ (const char *) "XXXXXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "test5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXX",
                    /* line */ (const char *) "X.C...X",
                    /* line */ (const char *) "X.CC..X",
                    /* line */ (const char *) "X.CCC.X",
                    /* line */ (const char *) "X.CCC.X",
                    /* line */ (const char *) "X@CCCmX",
                    /* line */ (const char *) "XxxxXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "argusul", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "XXXXXXX",
                    /* line */ (const char *) "X.C...X",
                    /* line */ (const char *) "X.CC..X",
                    /* line */ (const char *) "X.CCC.X",
                    /* line */ (const char *) "X.CCC.X",
                    /* line */ (const char *) "X@CCCmX",
                    /* line */ (const char *) "XxxxXXX",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "monst.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x........C.....................x",
                    /* line */ (const char *) "x..m.....C...m.................x",
                    /* line */ (const char *) "x.mmm....C..mm.................x",
                    /* line */ (const char *) "x.m@m....C..mm.................x",
                    /* line */ (const char *) "x.mmm....C..mm.................x",
                    /* line */ (const char *) "x..m.....C...m.................x",
                    /* line */ (const char *) "x........C.....................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..CCCCCCCCCCCCCCCCCCCCCCC.....x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "monst", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x...xxxxxxx....................x",
                    /* line */ (const char *) "x...x..........................x",
                    /* line */ (const char *) "x...x..........................x",
                    /* line */ (const char *) "x...x..........................x",
                    /* line */ (const char *) "x...x..........................x",
                    /* line */ (const char *) "x...x..........................x",
                    /* line */ (const char *) "x...@...E......................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("horseshoe"); };
    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("pot_invis"); };
    overrides.o[ 'b' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boots_fire"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "lava", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "xx.....LL.x",
                    /* line */ (const char *) "xx....LLL.x",
                    /* line */ (const char *) "xxb..LLLL.x",
                    /* line */ (const char *) "xx@$LLLLL.x",
                    /* line */ (const char *) "xx..LLLLL.x",
                    /* line */ (const char *) "xx..LLLLL.x",
                    /* line */ (const char *) "xx..LLL.L.x",
                    /* line */ (const char *) "xx..LL....x",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "rock", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx...R...xx",
                  /* line */ (const char *) "xx...R...xx",
                  /* line */ (const char *) "xx.@.R...xx",
                  /* line */ (const char *) "xx...R...xx",
                  /* line */ (const char *) "xx...R...xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "border", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx...X...xx",
                  /* line */ (const char *) "xx...X...xx",
                  /* line */ (const char *) "xx.@.X...xx",
                  /* line */ (const char *) "xx...X...xx",
                  /* line */ (const char *) "xx...X...xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton"); };
    overrides.o[ 'M' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mummy"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chasm.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "x....xCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "x..LLxCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "xxxxxxCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCxxxxxxxxxxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx....@....xCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx......R,.xCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx....gR.,.xCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx~~~.C.W,.xCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx$.~.C.W..xCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx...CCCLLxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx...CCCLLxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx..CCCCLLxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx.``CCCLLxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCx.``CCCCLxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCxxxxxxxxxxxCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chasm.2", __FUNCTION__, __LINE__, no_overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxx", // next level down
                    /* line */ (const char *) "xmmmmxxxxxx",
                    /* line */ (const char *) "xx$$$$$LLLx",
                    /* line */ (const char *) "xx$$$$$LLLx",
                    /* line */ (const char *) "xxL..$$LLLx",
                    /* line */ (const char *) "xxL..$$.LLx",
                    /* line */ (const char *) "xxL..$$..Lx",
                    /* line */ (const char *) "xxL......xx",
                    /* line */ (const char *) "xxL...@..xx",
                    /* line */ (const char *) "xxLELLLLLxx",
                    /* line */ (const char *) "xxL.LLLLLxx",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "chasm", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "xxxxxxxxxxx", // all other chasm levels
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx....@..xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xx.E.....xx",
                  /* line */ (const char *) "xx.......xx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* line */ (const char *) "xxxxxxxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("mantisman"); };
    overrides.o[ 'k' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };
    overrides.o[ '!' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("fire"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "fire", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "xx...!!!sxx",
                    /* line */ (const char *) "xx...!!!!xx",
                    /* line */ (const char *) "xx...!!!.xx",
                    /* line */ (const char *) "xx.@.!!!mxx",
                    /* line */ (const char *) "xx...!!!!xx",
                    /* line */ (const char *) "xx.E.!!!kxx",
                    /* line */ (const char *) "xx...!!!!xx",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* line */ (const char *) "xxxxxxxxxxx",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "firemaze", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) "  xxxxxxx  ",
                  /* line */ (const char *) "  xxxbbbx  ",
                  /* line */ (const char *) "  xxxbxbx  ",
                  /* line */ (const char *) "  x@!bxbx  ",
                  /* line */ (const char *) "  xxxxxbx  ",
                  /* line */ (const char *) "  xbbbbbx  ",
                  /* line */ (const char *) "  xxxxxxx  ",
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "bridge1", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x..CCC..x ",
                  /* line */ (const char *) " x.@====.x ",
                  /* line */ (const char *) " x..CCC..x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "bridge2", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x..LLL..x ",
                  /* line */ (const char *) " x.@====.x ",
                  /* line */ (const char *) " x..LLL..x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "shove", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x....C..x ",
                  /* line */ (const char *) " x@..gC..x ",
                  /* line */ (const char *) " x....C..x ",
                  /* line */ (const char *) " x...gL..x ",
                  /* line */ (const char *) " x....L..x ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "shove.9", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x..E....x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x@......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "barrel", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " xbbbbbb.x ",
                  /* line */ (const char *) " xb....b.x ",
                  /* line */ (const char *) " xb.@..b.x ",
                  /* line */ (const char *) " xb....b.x ",
                  /* line */ (const char *) " xbbbbbb.x ",
                  /* line */ (const char *) " x.......x ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "door_secret", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x...x...x ",
                  /* line */ (const char *) " x..@s..mx ",
                  /* line */ (const char *) " x...x...x ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "door_unlocked", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " xmmmxxxxx ",
                  /* line */ (const char *) " x...x...x ",
                  /* line */ (const char *) " x@..D...x ",
                  /* line */ (const char *) " x...x...x ",
                  /* line */ (const char *) " xk..+...x ",
                  /* line */ (const char *) " x...x...x ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "door_locked", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x...x..mx ",
                  /* line */ (const char *) " x@.k+...x ",
                  /* line */ (const char *) " x...x...x ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "magic_wall", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x..._..mx ",
                  /* line */ (const char *) " x@.k_...x ",
                  /* line */ (const char *) " x..._...x ",
                  /* line */ (const char *) " x...xxxxx ",
                  /* line */ (const char *) " x...x     ",
                  /* line */ (const char *) " xxxxx     ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;

    overrides.o[ '$' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spell_stone"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "spell_stone", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "           ",
                    /* line */ (const char *) " xxxxx     ",
                    /* line */ (const char *) " x...x     ",
                    /* line */ (const char *) " x...xxxxx ",
                    /* line */ (const char *) " x.......x ",
                    /* line */ (const char *) " x@..$...x ",
                    /* line */ (const char *) " x.......x ",
                    /* line */ (const char *) " x...xxxxx ",
                    /* line */ (const char *) " x...x     ",
                    /* line */ (const char *) " xxxxx     ",
                    /* line */ (const char *) "           ",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "item", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "           ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) " x...$$$$x ",
                  /* line */ (const char *) " x...$$$$x ",
                  /* line */ (const char *) " x...$$$$x ",
                  /* line */ (const char *) " x..@$$$$x ",
                  /* line */ (const char *) " x...$$$$x ",
                  /* line */ (const char *) " x...$$$$x ",
                  /* line */ (const char *) " x...$$$$x ",
                  /* line */ (const char *) " xxxxxxxxx ",
                  /* line */ (const char *) "           ",
                  /* end */ nullptr);

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "web", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "       ",
                  /* line */ (const char *) " xxxxx ",
                  /* line */ (const char *) " x@..x ",
                  /* line */ (const char *) " xxx.x ",
                  /* line */ (const char *) "   x.x ",
                  /* line */ (const char *) " xxx.x ",
                  /* line */ (const char *) " x...x ",
                  /* line */ (const char *) " x.xxx ",
                  /* line */ (const char *) " x.x   ",
                  /* line */ (const char *) " x.xxx ",
                  /* line */ (const char *) " x...x ",
                  /* line */ (const char *) " xxx.x ",
                  /* line */ (const char *) "   x.x ",
                  /* line */ (const char *) " xxx.x ",
                  /* line */ (const char *) " x...x ",
                  /* line */ (const char *) " x.xxx ",
                  /* line */ (const char *) " x.x   ",
                  /* line */ (const char *) " x.xxx ",
                  /* line */ (const char *) " x...x ",
                  /* line */ (const char *) " xxx.x ",
                  /* line */ (const char *) "   x.x ",
                  /* line */ (const char *) " xxx.x ",
                  /* line */ (const char *) " x..Mx ",
                  /* line */ (const char *) " x.xxx ",
                  /* line */ (const char *) " x.x   ",
                  /* line */ (const char *) " x.xxx ",
                  /* line */ (const char *) " x..Ex ",
                  /* line */ (const char *) " xxxxx ",
                  /* line */ (const char *) "       ",
                  /* end */ nullptr);

  {
    LevelGenOverrides const overrides;

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "teleport", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "                   ",
                    /* line */ (const char *) "xxxxxx             ",
                    /* line */ (const char *) "x....x             ",
                    /* line */ (const char *) "x....xxxxxxxxxxxxxx",
                    /* line */ (const char *) "x............x....x",
                    /* line */ (const char *) "x...........TxT...x",
                    /* line */ (const char *) "x............x....x",
                    /* line */ (const char *) "x............x....x",
                    /* line */ (const char *) "x............x....x",
                    /* line */ (const char *) "x......T.....x....x",
                    /* line */ (const char *) "xxxxxxxxxxxxxx....x",
                    /* line */ (const char *) "x......T.....x....x",
                    /* line */ (const char *) "x............x....x",
                    /* line */ (const char *) "x............x..T.x",
                    /* line */ (const char *) "x.......@.xxxxxxxxx",
                    /* line */ (const char *) "x.........x.....T.x",
                    /* line */ (const char *) "x........TxT......x",
                    /* line */ (const char *) "x.........x.......x",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "                   ",
                    /* end */ nullptr);
  }

  level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "teleport_large", __FUNCTION__, __LINE__, no_overrides, 0,
                  /* line */ (const char *) "xxxxxxCCCCCCCCCCCCCCCCCCxxxxxxxx",
                  /* line */ (const char *) "x....xCCCCCCCCCCCCCCCCCCx..T...x",
                  /* line */ (const char *) "x...TxCCCCCCCCCCCCCCCCCCx......x",
                  /* line */ (const char *) "xxxx.xCCCCCCCCCCCCCCCCCCxxxxxxxx",
                  /* line */ (const char *) "CCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "CCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "CCCC.CCCCCCCCCCCCCCCCCxxxxxCCCCC",
                  /* line */ (const char *) "CCCC.CCCCCCCCCCCCCCCCCx...xCCCCC",
                  /* line */ (const char *) "CCCC....................T.xCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCx...xCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCxxxxxCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCxxxxxxxxxCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCx.......xCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCx.@..T..xCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCx.......xCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCx.......xCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCxxxxxxxxxCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "xxxxxCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "x...xCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "x.T.xCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "x...xCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "xxxxxCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCxxxxx",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCx...x",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCx.T.x",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCx...x",
                  /* line */ (const char *) "CCCCCCCCCCCCCCCCCCCCCCCCCCCxxxxx",
                  /* end */ nullptr);

  {
    LevelGenOverrides overrides;
    overrides.o[ '1' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("spider_giant"); };
    overrides.o[ '2' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("kobalos"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "empty", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............1....@...2......................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "x..............................................x",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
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
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWRWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWmWWWRW~~~WWWWWWWWWWRWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWW~~~~~WWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWW~~~~~~~~~~WWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWW~~~~,,,W~RRRWWWWWmWWWx",
                    /* line */ (const char *) "xWWWWWW...WWW~,@,WW...WWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWW.B.WWW~,,,WW.B.WWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWW...WWW~WWWWW...RWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWRWWWWWWWWWW,,,WWWWWWWWWx",
                    /* line */ (const char *) "xWWWmWWWWWWWWWWRWWW,B,WWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWWW,,,WWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWW,,,WWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWW,B,WWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWW,,,WWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWWWWmWWWWWWWWWWx",
                    /* line */ (const char *) "xWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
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
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "xLLL,````,,!!!!!!!!..x",
                    /* line */ (const char *) "xLL.,,,``,,,,!!!@!!!!x",
                    /* line */ (const char *) "x...~~,,,,,,,.!!!!!!!!",
                    /* line */ (const char *) "x~~WW~~~~,,,.........x",
                    /* line */ (const char *) "x~~~WWWW~~W~,,,,,,,,,x",
                    /* line */ (const char *) "x~~~~~~~~~W~~~~~~~~~~x",
                    /* line */ (const char *) "x~~~,,,W~~~~~WWWWmWW~x",
                    /* line */ (const char *) "x~W~,.,WW...~WWWWWWW~x",
                    /* line */ (const char *) "xW~~,,,WW.B.~WWWWWWW~x",
                    /* line */ (const char *) "xWW~~~~~~...~WWWW~~~~x",
                    /* line */ (const char *) "xWWWWWWW~~~~~WWW~,,,,x",
                    /* line */ (const char *) "x,,,WWWWWW~~~~~~~,CCCx",
                    /* line */ (const char *) "x,B,~WW~~~,,,,,,,CCCCx",
                    /* line */ (const char *) "x,,,~~~~,,,CCCCCCCCCCx",
                    /* line */ (const char *) "xW~~~,,,,CCCCCCCCCCCCx",
                    /* line */ (const char *) "x~~,,,CCCCCCCCCCCCCCCx",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ '&' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("gas_explosive"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "gas_explosive", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxx",
                    /* line */ (const char *) "x&&&&&x",
                    /* line */ (const char *) "x&&&&&x",
                    /* line */ (const char *) "x&&@&Bx",
                    /* line */ (const char *) "x&&&&&x",
                    /* line */ (const char *) "x&&&&&x",
                    /* line */ (const char *) "xxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides const overrides;

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TEST, "temple", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "x.....m........................x",
                    /* line */ (const char *) "x...z...B......................x",
                    /* line */ (const char *) "x...@...Z......................x",
                    /* line */ (const char *) "x......mB......................x",
                    /* line */ (const char *) "x..xxx.xxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ (const char *) "x..............................x",
                    /* line */ (const char *) "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }
}
