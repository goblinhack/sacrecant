//
// Copyright goblinhack@gmail.com
//

#include "my_bpoint.hpp"
#include "my_callstack.hpp"
#include "my_level.hpp"
#include "my_level_ext.hpp"
#include "my_tp.hpp"
#include "my_types.hpp"

//
// Create all fixed levels
//
void levels_fixed(Gamep g)
{
  TRACE();

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ 'B' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss1"); };
    overrides.o[ 'E' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("exit_closed"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_BOSS1, "boss1.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCC.......................CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CaCCCCCCCC.CCCCC.CCaC.CCC",
                    /* line */  "CCCCCC.CCC...........CC.CCCC.CCC",
                    /* line */  "CCCCCC.CCC..CCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCC..CCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.......................CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCC...CCCCCCC.....CCC.CCCC.CCC",
                    /* line */  "CCCC.....CCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCC.......CCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCC..@......................BCEC",
                    /* line */  "CCC.......CCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCC.....CCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCC...CCCCCCC.....CCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.......................CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCC..CCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCC..CCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.CCC...........CC.CCCC.CCC",
                    /* line */  "CCCCCC.CaCCCCCCCC.CCCCC.CCaC.CCC",
                    /* line */  "CCCCCC.CCCCCCCCCC.CCCCC.CCCC.CCC",
                    /* line */  "CCCCCC.......................CCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCC....C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCC.$$.C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCC....C",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCCC.CCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC...CCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC...CCCCCCCCCCCCCCCCCCCC",
                    /* line */  "CCCCCCCCC$$$CCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'B' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss2"); };
    overrides.o[ 'E' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("exit_closed"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_BOSS2, "boss2.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "R~~~~~~~~~WWWWWW~~~~~~~~~~~~~~~R",
                    /* line */  "R~~WWWWWWWWWWWWWW~WWWWWWWWWWWW~R",
                    /* line */  "R~WWWWWWWWWWWWWW~~WWWWWWWWWWWWWR",
                    /* line */  "R~WWWWWWW,WWWW~~~~WWWWWWWWWWWWWR",
                    /* line */  "R~WWWWWWWWWWW~~~~WWWW,WWWWWWWWWR",
                    /* line */  "RWWWWWWWWWWW~~~~WWWWWWWWWWWWWWWR",
                    /* line */  "RWWWWWWWWWWW~WWWWWWWWWWWWWWWWWWR",
                    /* line */  "RWWW~WWWWWWWWWWWWWWWWWWWWWWWWWWR",
                    /* line */  "RWW~~~WWWWWWWWWWWWWWWWWWWWWWWWWR",
                    /* line */  "RRRRRR~WWWWWWWWWWWWWWWWWWWWWWWWR",
                    /* line */  "R~~~~RR~WWWWBW,WWWWWWWWWWW~~~WWR",
                    /* line */  "R~RR~RR~WWWWWWWWWWWWWWWWW~~RR~WR",
                    /* line */  "R~~R~RRR~~WWWWWWWW~~~~WWW~~RRR~R",
                    /* line */  "R~RR~RRRRRWWWWWWWWWWWWW~~~RRER~R",
                    /* line */  "R@RR~~~~~~WWWWWWWW~~~WWWW~RRRR~R",
                    /* line */  "RR~RRRRRRRWWWWWWWWWWWWWWWW~~R~~R",
                    /* line */  "RWW~~RRR~~WWW,WWWWWWWWWWWW~~R~WR",
                    /* line */  "RWWWW~R~~WWWWWWWWWWWWWWWWWW~~WWR",
                    /* line */  "RWWWWW~~WWWWWWWWWWWWWWWWWWWWWWWR",
                    /* line */  "RWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWR",
                    /* line */  "RWWWWWWWWWWWWWWWWW~WWWWWWWWWWWWR",
                    /* line */  "RWWWWWWWWWWWWWWWW~~~WWWWWWWWWWWR",
                    /* line */  "RWWWWWWWWWWWWWWWW~~~WWW,WWWWWWWR",
                    /* line */  "R~WWWWWWWWWWWWWWWWWWWWW,WWWWWW~R",
                    /* line */  "R~~WWWWWWWWWWWWWW,WWWWWWWWWWWW~R",
                    /* line */  "R~~WWWWWWWWWWWWWWWWWWWWWWWWWW~~R",
                    /* line */  "R~~WWWWWWWWWWWWWWWWWWWWWWWW~~~~R",
                    /* line */  "R~~~WWWWWWWWWWWWWWWWWWW~~~~~R~~R",
                    /* line */  "R~~~~WWWWWWWWWWWWWW~~~~~~~~RR~~R",
                    /* line */  "R~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~R",
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };
    overrides.o[ 'B' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss3"); };
    overrides.o[ 'E' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("exit_closed"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_BOSS3, "boss3.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,R,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,RRR,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,R,,,,,,,,R,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,RRR,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,R,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,@,,,,,,,,,,,,,,,,,,B,,,,,EC",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,R,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,RRR,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,R,,,,,C",
                    /* line */  "C,,,,,,,,,,,,R,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,RRR,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,R,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,m,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'B' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss4"); };
    overrides.o[ 'E' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("exit_closed"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_BOSS4, "boss4.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */  "C```,,,,,,,,,,,,,,,,,,,,,,`````C",
                    /* line */  "C``,,,,,,,,,,,,,,,,,,,,,,,,w```C",
                    /* line */  "C`,,,,,,,,,,,,,,,,,,,,,,,,,,`w`C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,`,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,``,`,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,w``,|`,,,,,,,,,,,,,,`C",
                    /* line */  "C,````,,,,,``w``,,,,,,,,,,,,,,`C",
                    /* line */  "C,`,`,``,,,`w,,,,,,,,,,,,,,`,``C",
                    /* line */  "C,,,,,,```,,,,,,,,,,,,,,,,````|C",
                    /* line */  "C,,,,@,,``,,,,,,,,,,,,,,B,````EC",
                    /* line */  "C,,,,,,```,,,,,,,`,,,,,,,,`,``|C",
                    /* line */  "C,,,,,,`,`,,,,,,`,,,,,,,,,,,w``C",
                    /* line */  "C,,,,,`w`,,,,,,````,,,,,,,,,w``C",
                    /* line */  "C`,,`,```,,,,,,,`|w,,,,,,,,`,,`C",
                    /* line */  "C,`,``,,,,,,,,,,`,`,,,,,,,,`,,`C",
                    /* line */  "C``w,,,,,,,,,,,,,,`,,,,`,,,`,,,C",
                    /* line */  "C`,,,,,,,,w,,,,,,,,,,,,w,,,,,,,C",
                    /* line */  "C,,,,,,,,`,ww,,,,,,,,,`,,,,,,,,C",
                    /* line */  "C,,,,,,,,`,,,w,`,,,,,```,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,,,`,,,,,C",
                    /* line */  "C,,,,,,,,,,,,,,,,,,,,,,`,`,,,,,C",
                    /* line */  "C,,,,,,,``,,,,,,,,,,,,w`,`,,,,,C",
                    /* line */  "C,,,,,,,`,,,,,,,,,,,,,``,,,,,,,C",
                    /* line */  "C`,,,,,,,,,,,,,,,,,,,,,,,,,,,,`C",
                    /* line */  "C```,,,,,,,,,,,,,,,,,,,,,,,w,``C",
                    /* line */  "C```,,,,,,,,,,,,,,,,,,,,,,`````C",
                    /* line */  "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'B' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("boss5"); };
    overrides.o[ 'E' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("exit_closed"); };
    overrides.o[ 'm' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_BOSS5, "boss5.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */  "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */  "R,,m,,,,,,,,,,,,,,,,,,,,,,,,,,,R",
                    /* line */  "R,RRRRRRRRRRRRRRRRRRRRRRRRRRRR,R",
                    /* line */  "R,R,,,,,,,,,,,,,,,,,,,,,,,,,,R,R",
                    /* line */  "R,R,RRRRRRRRRRRRRRRRRRRRRRRR,R,R",
                    /* line */  "R,R,R,,,,,,,,,,,,,,,,,,,,,,R,R,R",
                    /* line */  "R,,,R,,RRRRR,,RRRRRRRRRRRR,R,R,R",
                    /* line */  "R,R,R,RRLLLL..LLLLLLLLLLLR,R,R,R",
                    /* line */  "R,R,R,RRLLLL..LLLLLLLLLLLR,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLLLLLLLLLLLR,,,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLL,LR,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLLLLLLLLLRR,,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLRR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,,...LLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLEBLLLLL..,,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLLLLLLLLLRR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLLLLRR,,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLLLLLLLLLLLRLLLR,,R,R,R",
                    /* line */  "R,R,R,RLLLRLLLLLLLLLLLLLR,,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLLR.RLLLLLLLR,R,R,R",
                    /* line */  "R,R,R,RRLLLLLLRR.RRLLLLLLR,R,R,R",
                    /* line */  "R,R,R,RLLLLLLRR,,,RRRRRRRR,R,R,R",
                    /* line */  "R,R,R,RRLLLLLRR,,,RRL$$$RR,R,R,R",
                    /* line */  "R,R,R,,RLLLLLRR,,,RRL$$$$R,R,R,R",
                    /* line */  "R,R,R,,RRRRRRR,,,,,RRRRRRR,R,R,R",
                    /* line */  "R,R,R,,,,,,,,,,,,,,,,,,,,,,R,R,R",
                    /* line */  "R,R,RRRRRRRRRR,,,,,RRRRRRRRR,R,R",
                    /* line */  "R,R,,,,,,,,,,R,,,,,R,,,,,,,,,RmR",
                    /* line */  "R,RRRRRRRRRRRR,,,,,RRRRRRRRR,R,R",
                    /* line */  "R,,,,,,,,,,,,R,,,,,R,,,,,,,,,,,R",
                    /* line */  "RRRRRRRRRRRRRR,,,,,RRRRRRRRRRRRR",
                    /* line */  "             R,,,,,R            ",
                    /* line */  "             R,,,,,R            ",
                    /* line */  "             R,,,,,R            ",
                    /* line */  "             R,,@,,R            ",
                    /* line */  "             R,,,,,R            ",
                    /* line */  "             RRRRRRR            ",
                    /* end */ nullptr);
  }
}
