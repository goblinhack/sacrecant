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

void levels_treasure2(Gamep g)
{
  TRACE();

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCg.gCCCCCCCCCCCCCCg..CCCCCCCCC",
                    /* line */ "CCC.T.CCCC...........T.C_....$.C",
                    /* line */ "CCCg.gCCCC.CCCCCCCCC...C_......C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCCCCC_......C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC____......C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */ "CCCCCCCCCCkCCCCCCCCCC.........gC",
                    /* line */ "CCCCCCCCCC.CCCCCCCCC_....CCCCCCC",
                    /* line */ "CCCCCCCCCC.CCCCCCCC._...CC.....C",
                    /* line */ "C.@...............g._...CC..E.zC",
                    /* line */ "CCCCCCCCCC.CCCCCCCC._...CC.....C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCC_....CCCCCCC",
                    /* line */ "CCCCCCCCCCkCCCCCCCCCC.........gC",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC..........C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCC____......C",
                    /* line */ "CCCCCCCCCC.CCCCCCCCCCCCC_......C",
                    /* line */ "CCC$$$CCCC.CCCCCCCCC...C_......C",
                    /* line */ "CCC$T$CCCC...........T.C_.....$C",
                    /* line */ "CCC$$$CCCCCCCCCCCCCCg..CCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCzCCC....C....C..@...C......C",
                    /* line */ "CC.CCC.....C....C....C.......C",
                    /* line */ "CC.CC.......C....C..C........C",
                    /* line */ "CC.C.........C.C...C.........C",
                    /* line */ "CC.C.x.x......C..CC..........C",
                    /* line */ "CCCC..g........C=C...x.x.....C",
                    /* line */ "Csxx.x.x.......C=C....g......C",
                    /* line */ "C$$xCCCCCCCCCCCC=C...x.x.....C",
                    /* line */ "C$$xCCCCCCCCCCCC=C...........C",
                    /* line */ "C$$xCCCCCCCCCCCC=CCCCCCCCCCCCC",
                    /* line */ "Csxx....=======C=C=======CCCCC",
                    /* line */ "Cb....CCCCCCCCCC=CCCCCCCCCCCCC",
                    /* line */ "Cb....CC......bC=Cb......CCCCC",
                    /* line */ "Cb....CC....g..C=C..g....CCCCC",
                    /* line */ "CCCCCCCC.......C=C.......CCCCC",
                    /* line */ "C..g...C.......C=C.......C...C",
                    /* line */ "C...g..C.......C=C.......C.$.C",
                    /* line */ "C....g.C.$.....C=C.....$.C...C",
                    /* line */ "C.C....C$.$....C=C....$.$C...C",
                    /* line */ "C.C=CCCCCCCCCCCC=CCCCCCCCC...C",
                    /* line */ "C.C....CCCCCCCCC=CCCCCCCCCCC=C",
                    /* line */ "C.Cg...C........=........C...C",
                    /* line */ "C.C.G..C......C..........C...C",
                    /* line */ "C.C..g.C......C..........C...C",
                    /* line */ "C.C....C.....CCC.........C..EC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxCCCCCCCCCCCCCCCCCCxxxxxxxx",
                    /* line */ "x$..gxxCCCCCCCCCCCCCCCCCx$.T..$x",
                    /* line */ "x.....xCCCCCCxxxxxCCCCCCx......x",
                    /* line */ "x....TxCCCCCCxE.bxCCCCCCx......x",
                    /* line */ "xb...xxCCCCCCx.T.xCCCCCCxg....gx",
                    /* line */ "xxxx.xCCCCCCCxb.$xCCCCCCxxxxxxxx",
                    /* line */ "CCCC=CCCCCCCCxxxxxCCCCCCCCCCCCCC",
                    /* line */ "CCCC=CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCC=CCCCCCCCCCCCCCCCCxxxxxCCCCC",
                    /* line */ "CCCC=CCCCCCCCCCCCCCCCCx...xCCCCC",
                    /* line */ "CCCC==================..T.xCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCC=CCCx...xCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCC=CCCxxxxxCCCCC",
                    /* line */ "CCxxxxxCCCxxxxCCCC=CCCCCCCCCCCCC",
                    /* line */ "CCxg..xCCCxT.xCCxx=xxxxxxCCCCCCC",
                    /* line */ "CCx.T.xCCCx.zxCCx.......xCCCCCCC",
                    /* line */ "CCx..gxCCCxxxxCCx..@.T..xCCCCCCC",
                    /* line */ "CCxxxxxCCCCCCCCCxb......xCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCxbb.....xCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCxxxxxx=xxCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */ "xxxxxCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */ "xbbbxCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */ "xbTb===================CCCCCCCCC",
                    /* line */ "xbbbxCCCCCCCCCCCCCCCCC=CCCCCCCCC",
                    /* line */ "xxxxxCCCCCxxxxxxCCCCCC=CCCCCCCCC",
                    /* line */ "CCCCCCCCCCxg..gxCCCCCC=CCCCCCCCC",
                    /* line */ "CCCCCCCCCCx....xCCCCCC=CCCCCCCCC",
                    /* line */ "CCCCCCCCCCx.T..xCCCCCC=CCCCxxxxx",
                    /* line */ "xxxxxxxxxxx....xCCCCCC======...x",
                    /* line */ "x$$$......sg..gxCCCCCCCCCCCx.T.x",
                    /* line */ "xxxxxxxxxxxxxxxxCCCCCCCCCCCx...x",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCC...............CCCCCCCC",
                    /* line */ "CCCCCC..........@..........CCCCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCC.............R.............CC",
                    /* line */ "CCC............RRR............CC",
                    /* line */ "CC............RRzRR............C",
                    /* line */ "CC...........RR...RR...........C",
                    /* line */ "CC..........RR.....RR..........C",
                    /* line */ "CCC........RR.......RR........CC",
                    /* line */ "CCC........R.........R........CC",
                    /* line */ "CCCC........................CCCC",
                    /* line */ "CCCCCC.....................CCCCC",
                    /* line */ "CCCCCCCCCg.............gCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCC...CCC=CCC..gCCCCCCCCC",
                    /* line */ "CCCCCCCCCC.$.CCC=CCC.k.CCCCCCCCC",
                    /* line */ "CCCCCCCCCCg..CCC=CCC...CCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCC...CCC=CCC..gCCCCCCCCC",
                    /* line */ "CCCCCCCCCC.$.CCC=CCC.k.CCCCCCCCC",
                    /* line */ "CCCCCCCCCCg..CCC=CCC...CCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCC=CCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCC......ggg......CCCCCCCC",
                    /* line */ "CCCCCC.....................CCCCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCC...........................CC",
                    /* line */ "CCCR........R_______R........RCC",
                    /* line */ "CC$.R.......R.......R.......R.$C",
                    /* line */ "CC$..R.......R.....R.......R..$C",
                    /* line */ "CC$...R.......R...R.......R...$C",
                    /* line */ "CCC....R.......RgR.......R....CC",
                    /* line */ "CCC.....R.......R.......R.....CC",
                    /* line */ "CCCC.....R.....CCC.....R....CCCC",
                    /* line */ "CCCCCC....R....CEC....R....CCCCC",
                    /* line */ "CCCCCCCCC..R..gCCCg..R..CCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC.z.CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC.@.CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCC...............CCCCCCCC",
                    /* line */ "CCCCCC.....................CCCCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCC...........................CC",
                    /* line */ "CCC.............R.............CC",
                    /* line */ "CC.............RgR.............C",
                    /* line */ "CC............R...R............C",
                    /* line */ "CC...........R.....R...........C",
                    /* line */ "CCC.........R.......R.........CC",
                    /* line */ "CCC.........R.......R.........CC",
                    /* line */ "CCC.........R.......R.........CC",
                    /* line */ "CCCR........R.......R........RCC",
                    /* line */ "CC$.R.......R.......R.......R.$C",
                    /* line */ "CC$..R.......R.....R.......R..$C",
                    /* line */ "CC$...R.......R...R.......R...$C",
                    /* line */ "CCC....R.......RzR.......R....CC",
                    /* line */ "CCC.....R.......R.......R.....CC",
                    /* line */ "CCCC.....R.....CCC.....R....CCCC",
                    /* line */ "CCCCCC....R....CEC....R....CCCCC",
                    /* line */ "CCCCCCCCC..R..gCCCg..R..CCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCC...............CCCCCCCC",
                    /* line */ "CCCCCC..........@..........CCCCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCC...........................CC",
                    /* line */ "CCC........CCC.....CCC........CC",
                    /* line */ "CC........CCzCC...CCzCC........C",
                    /* line */ "CC.........C.CC...CC.C.........C",
                    /* line */ "CC.........CCCC...CCCC.........C",
                    /* line */ "CCC.........CC.....CC.........CC",
                    /* line */ "CCC...........................CC",
                    /* line */ "CCC...........................CC",
                    /* line */ "CCC...........................CC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCCC.........................CCC",
                    /* line */ "CCCCC....CgCgCgCgCgCgCgC....CCCC",
                    /* line */ "CCCCC......C$C$C$C$C$C......CCCC",
                    /* line */ "CCCCCC.....................CCCCC",
                    /* line */ "CCCCCCC.........E.........CCCCCC",
                    /* line */ "CCCCCCCCCC.............CCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC.$.CCCC.....CCCC",
                    /* line */ "CCCCCCCCCCCCCCCaCCCCC......CCCC...CCCC.T.....CC",
                    /* line */ "CCCC@.......CCCCCCCCC.$....CCCCCCCCCCC....g..CC",
                    /* line */ "CCCC........CC...CCCC......CC......CCC.......CC",
                    /* line */ "CCCC........CC.g..CCC......CC...$..CC........CC",
                    /* line */ "CCCC......T.CC.....CC......CC......CC........CC",
                    /* line */ "CCCC........CC.....CCC.....CC......CC........CC",
                    /* line */ "CCCCCCCCCCCCCC......CCCC...CC......CC.....CCCCC",
                    /* line */ "CCCCCCCCCCCCCC...T..CCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "C..........CCCCC....CCCC...CCCCCCCCCCCCCCCC.zCC",
                    /* line */ "C........g.CCCCCCCCCCCCC...CCCCCC.....CCCCa..CC",
                    /* line */ "C..........CCCCCCCCCCCC.....CCCCC...T.CCCCCCCCC",
                    /* line */ "CCCC....CCCCC......CCC........CCC.....CCCCCCCCC",
                    /* line */ "C..........CC....$.CCC........CCC.............C",
                    /* line */ "C.T........CC.......CC.........CC.............C",
                    /* line */ "C..........CC.......CC..g......CC.............C",
                    /* line */ "CCCCCCCCCCCCCC......CC.........CC.............C",
                    /* line */ "CCCCCCCCCCCCCCC.....CCCCCCCCCCCCC..........g..C",
                    /* line */ "CaCCCCCC......CC....CCCCCCCCCCCCC.............C",
                    /* line */ "CCCCCCCC...T..CCCCCCCCC....CCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCC...C.g....CCCCCCCCC.....CCCCCCCCCCCC......C",
                    /* line */ "CCCC...C......CC.....CC......CC.......CC.g....C",
                    /* line */ "CCCC...C.....CC...g..CC.T....CC.g.....CC......C",
                    /* line */ "CCCCCCCC...CCCC......CC......CC.......CC....E.C",
                    /* line */ "C$...CCCCCCCCCC......CC...CCCCC.....T.CC......C",
                    /* line */ "C.$..CCCCCCCCCCC....CCCCCCCCCCC.......CCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'a' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CC$$CCC......CCCC...CCCC...CCCC..C",
                    /* line */ "CC..===......====.g.====...====..C",
                    /* line */ "CC$$CCC......CCCC...CCCC...CCCC..C",
                    /* line */ "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */ "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */ "CCCCCCCCC=CCCCCCCCCCCCCCC...==...C",
                    /* line */ "CC...CCC...CC..CC.....CCC...CCCCCC",
                    /* line */ "CC...===...CC..==...g.===...CC.zCC",
                    /* line */ "CC...CCC...CCCCCC.....CCCCCCCC..CC",
                    /* line */ "CCCCCCCCC=CCCCCCCCC...CCCCCCCCCCCC",
                    /* line */ "CCCCCCCCC=CCC...CCC...CCC...CCC..C",
                    /* line */ "CCCCCCCCC=CCC.g.CCC...CCC.g.===..C",
                    /* line */ "C...CCCC...CC...CCCC.CCCC...CCC..C",
                    /* line */ "C.@.====.g.CCC=CCCCC.CCCCCCCCCC.EC",
                    /* line */ "C...CCCC...CCC=CCCCC.CCCCCCCCCC..C",
                    /* line */ "CCCCCCCCC=CCCC=CCCC...CCC....CC..C",
                    /* line */ "CCCCCCCCC=CCC..====.g.===..g.CC..C",
                    /* line */ "CCCCCCCCC=CCC..CCCC...CCC....CCCCC",
                    /* line */ "CCCCCCCCC=CCCC=CCCCC=CCCCCCCCCCCCC",
                    /* line */ "CC...CCC...CCC...CCC=CCCCCCCCCCCCC",
                    /* line */ "CC...===...CCC.g.==...CCCCC.....CC",
                    /* line */ "CC...CCC...CCC...CC.g.=====..g..CC",
                    /* line */ "CCC=CCCCC=CCCCCCCCC...CCCCC.....CC",
                    /* line */ "CCC=CCCCC=CCCCCCCCCC=CCCCCCCCC=CCC",
                    /* line */ "CCC=CCCC....CCCCCCC....CCCCCCC=CCC",
                    /* line */ "CCC=CCCC....=======....CCCCCCC=CCC",
                    /* line */ "CCC=CCCCCC..CCCCCCCCCCCCCCCCCC=CCC",
                    /* line */ "CC......CCCCCCCCC...CCCCCCCC....CC",
                    /* line */ "CC...g..=========...========.g$$CC",
                    /* line */ "CC......CCCCCCCCC...CCCCCCCC..$$CC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CC..CCC......CCCC...CCCC...CCCC..C",
                    /* line */ "CCg.===......====.g.====...====..C",
                    /* line */ "CC..CCC......CCCC...CCCC...CCCC..C",
                    /* line */ "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */ "CCCCCCCCC=CCCCCCCCCCCCCCCCCCCC...C",
                    /* line */ "CCCCCCCCC=CCCCCCCCCCCCCCC...==...C",
                    /* line */ "CC...CCC...CC$$CC.....CCC...CCCCCC",
                    /* line */ "CC...===...CC$$CC...g.CCC...CCz.CC",
                    /* line */ "CC...CCC...CCCCCC.....CCCC=CCC..CC",
                    /* line */ "CCC=CCCCC=CCCCCCCCC...CCCC=CCCCCCC",
                    /* line */ "CCC=CCCCC=CCC...CCC...CCC...CCC..C",
                    /* line */ "CCC=CCCCC=CCC.g.CCC...CCC.g.===..C",
                    /* line */ "C...CCCC...CC...CCCC.CCCC...CCC..C",
                    /* line */ "C.@.====.g.CCC=CCCCC.CCCCCCCCCC.EC",
                    /* line */ "C...CCCC...CCC=CCCCC.CCCCCCCCCC..C",
                    /* line */ "CCC=CCCCC=CCCC=CCCC...CCC....CC..C",
                    /* line */ "CCC=CCCCC=CCC..====.g.===..g.CC..C",
                    /* line */ "CCC=CCCCC=CCC..CCCC...CCC....CCCCC",
                    /* line */ "CCC=CCCCC=CCCC=CCCCC=CCCCCCC=CCCCC",
                    /* line */ "CC...CCC...CCC...CCC=CCCCCCC=CCCCC",
                    /* line */ "CC...===...CCC.g.==...CCCCC.....CC",
                    /* line */ "CC...CCC...CCC...CC.g.=====..g..CC",
                    /* line */ "CCC=CCCCC=CCCCCCCCC...CCCCC.....CC",
                    /* line */ "CCC=CCCCC=CCCCCCCCCC=CCCCCCCCC=CCC",
                    /* line */ "CCC=CCCC....CCCCCCC....CCCCCCC=CCC",
                    /* line */ "CCC=CCCC....=======....CCCCCCC=CCC",
                    /* line */ "CCC=CCCCCC..CCCCCCCCCCCCCCCCCC=CCC",
                    /* line */ "CC......CCCCCCCCC...CCCCCCCC....CC",
                    /* line */ "CC...g..=========...========.g..CC",
                    /* line */ "CC......CCCCCCCCC...CCCCCCCC....CC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'k' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.11", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CC@.$CCCC$.........CCCCEk$CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC...CCCC...CCCC...CCCC...CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC...CCCC...CCCC...CCCC...CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC........CCCCCC..........CC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCC.z.CCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCC...CCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.12", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCRCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CC@.$CCCC$.........CCCzE.$CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CCRCCC.CCCCCC.CCCRCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCRCCC.CCRCCC.CCRCCC.CRCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC...CCCC...CCCC...CCCC...CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CCCC.CRCCCC.CRCCCC.CCRCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCRCCC.CCRC",
                    /* line */ "CC.CCCRCC.CCCCCC.CCCCRC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC...CCCC...CCCC...CCCC...CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CRCC.CCRCCC.CCRCCC.CCRCCC.CC",
                    /* line */ "CCCC.CCCCCC.CCCCCC.CCCCCC.CC",
                    /* line */ "CC..gCCCC..gCCCC..gCCCC..gCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCRCC.CCRCCC.CCCC",
                    /* line */ "CC.CCCCCC.CCCCCC.CCCCCC.CCCC",
                    /* line */ "CC$......$CCCCCC.........$CC",
                    /* line */ "CCCCCCCCCCCRCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.13", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCC",
                    /* line */ "C.CCC$===$CCCEC",
                    /* line */ "C.CCC.CCC.===.C",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.===.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.===.C",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgC",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgC",
                    /* line */ "C.CCC.===.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgC",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgC",
                    /* line */ "C.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC$C",
                    /* line */ "C@CCC.===.CCCzC",
                    /* line */ "CCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("argusul"); };
    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.14", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "C.CCC$===$CCCCCC.CRC$===$CCCEC",
                    /* line */ "C.CCC.CCC.===fCC.CCC.CCC.===fC",
                    /* line */ "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */ "C.===.CCC.CCC.CC.===.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.===.CC.CCC.CCC.===.C",
                    /* line */ "C.CCC.CCC.CCC.CC.CRC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */ "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */ "C.CCC.===.CCC.CC.CCC.===.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */ "C.CCC.CCC.CCC.CC.CCC.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCCgCC.CRC.CCC.CCCgC",
                    /* line */ "C.CCC.CCC.CCC.CC.===.CCC.CCC.C",
                    /* line */ "C.CCC.CCC.CCC$CC$CRC.CCC.CCC$C",
                    /* line */ "C@CCC.===.CCC$CC$CCC.===.CCCzC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE3, "treasure3.15", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCC$$$$CCCCCCCC",
                    /* line */ "CCCCC.....===========.......CCCCCCCC",
                    /* line */ "CCCCC.CCCCCCCCCCCCCCCCCC....CCCCCCCC",
                    /* line */ "CCCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* line */ "CCCC...CCCCCCCCCCCCCCCCCfCCCCCCCCCCC",
                    /* line */ "CCCC.g......................CCCCCCCC",
                    /* line */ "CCCC...CCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCCCC=CCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCCCC=CCCCCCCCC....CCCCCCCC=CCCCCCCC",
                    /* line */ "CCCCC=CCCCCCCCC.zz.CCCCCCCC=CCCCCCCC",
                    /* line */ "CCCC...CCCCCCCC....CCCCCCCC=CCCCCCCC",
                    /* line */ "CCCC...CCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */ "CCCC$$$CCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCCCCCfCCCCCCCCCC...fCCCCCC.CCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCC...CCCCCCC.CCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCCCCCC...CCCCCCC...CCCCCCC.CCCCCCCC",
                    /* line */ "C@......C....C....C....C......====.E",
                    /* line */ "CCC.CCCCCCCC...CCCCCCC...CC.CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCC.CCfCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCfCC.CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCfCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCC=CCCCCCCCCCCCCCCCCCCCCCC.CCCCCCCC",
                    /* line */ "CCC=CCCCCCCCC...CCCCCCCCCC...CCCCCCC",
                    /* line */ "CCC=CCCCCCCCC.z..CCCCCCCCC.g.CCCCCCC",
                    /* line */ "CCC.CCCCCCCCC..z.CCCCCCCCC...CCCCCCC",
                    /* line */ "CCC.CCCCCCCCCC...CCCCCCCCCC=CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCfCC=CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */ "CCC.CCCCCCCCCCCCCCCCCCCCCCC=CCCCCCCC",
                    /* line */ "CCC....CCCCCCCCCCCCCCCCCCC...CCCCCCC",
                    /* line */ "CCC..$$CCCCCCCCCCCCCCCCCCC...CCCCCCC",
                    /* line */ "CCC..$$CCCCCCCCCCCCCCCCCCC$$$CCCCCCC",
                    /* line */ "CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,``..``.`.`.`~.`.`.`..`.`..`,x",
                    /* line */ "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */ "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */ "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */ "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */ "xCCCCCCCCC`.``.`.`.`.`CC``,,,,,x",
                    /* line */ "x,,@,,,,,CC,,CCCCCC,,CC,,,,,E,,x",
                    /* line */ "x,,,,,,``CCCCCC.`zCCCC`.`.`,,,,x",
                    /* line */ "x,,,,`````,,``CCCCC``C,,``,,,,sx",
                    /* line */ "x,,``..`~.`.`.`..`.`.`C.`.`..`,x",
                    /* line */ "x,``.`.`~`.g.`.`.`.`..C.`..``,,x",
                    /* line */ "x,,````~``,,``,`,,,```,C``,g,,,x",
                    /* line */ "x,,,,`.~..`.`.`..g.````.C`.`,,sx",
                    /* line */ "x,,,``~`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */ "x,,,,,~``.`.`.`..`.`.`C``C,,,,,x",
                    /* line */ "x,,,,g~,,$,,,`````$`.C.`..C`.$,x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "xz,,,,,,,,,`,,,,C,,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,CC,,```,,``,,,,sx",
                    /* line */ "x,,``..``.`.`.`C.`.`.`..`.`..`,x",
                    /* line */ "x,``.`.`.`.`.CC`.`.`..g.`..``,,x",
                    /* line */ "x,,```````,CCC,`,,,```,,``,,C,,x",
                    /* line */ "x,,,,`.`..CCC.`..g.````..CCC,,sx",
                    /* line */ "xCCCCCCCCCCC.`..`.`.`.`.C``,,,,x",
                    /* line */ "xCCCCCCCCCC.``.`.`.`.`CC``,,,,,x",
                    /* line */ "x,,@,,,CCCC,,`,`,,,,,CC,,,,,E,,x",
                    /* line */ "x,,,,,,`CCCCCCC.`.CCCC`.`.`,,,,x",
                    /* line */ "x,,,,```CC,,``CCCCC``C,,``,,,,sx",
                    /* line */ "x,,``..`CC`.`.`..`.`.`C.`.`..`,x",
                    /* line */ "x,``.`.`C`.g.`.`.`.`..C.`..``,,x",
                    /* line */ "x,,````C``,,``,`,,,```,C``,g,,,x",
                    /* line */ "x,,,,`.C..`.`.`..g.````.C`.`,,sx",
                    /* line */ "x,,,``C`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */ "x,,,,,C``.`.`.`..`.`.`C``C,,,,,x",
                    /* line */ "x,,,,gC,,$,,,`````$`.C.`..C`.$,x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,zx",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,``..``.`.`.`~.`.`.`..`.`..`,x",
                    /* line */ "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */ "x,,```````,,~`,`,,,```,,``,,~,,x",
                    /* line */ "x,,,,`.`..`.~.`..g.````..~~~,,sx",
                    /* line */ "x,,,````.`.~.`..`.`.`.`.~``,,,,x",
                    /* line */ "x~~~~~~~~~`.``.`.`.`.`~~``,,,,,x",
                    /* line */ "x,,@,,,,,~~,,`,`,,,,,~~,,,,,E,,x",
                    /* line */ "x,,,,,,``~~~~~~.`.~~~~`.`.`,,,,x",
                    /* line */ "x,,,,`````,,``~~~~~``~,,``,,,,sx",
                    /* line */ "x,,``..`~.`.`.`..`.`.`~.`.`..`,x",
                    /* line */ "x,``.`.`~`.g.`.`.`.`..~.`..``,,x",
                    /* line */ "x,,````~``,,``,`,,,```,~``,g,,,x",
                    /* line */ "x,,,,`.~..`.`.`..g.````.~`.`,,sx",
                    /* line */ "x,,,``~`.`.`.`..`.`.`.`~.~`,,,,x",
                    /* line */ "x,,,,,~``.`.`.`..`.`.`~``~,,,,,x",
                    /* line */ "x,,,,g~,,$,,,`````$`.~.`..~`.$,x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "            xxxxxxxx            ",
                    /* line */ "            x$,gg`Ex            ",
                    /* line */ "    xxxx    x`,```,x            ",
                    /* line */ "    x.zx    x`````,x            ",
                    /* line */ "    xxxx    x`,`,`,x            ",
                    /* line */ "            x`,```,x      xxx   ",
                    /* line */ "            xCCCCCCx      xzx   ",
                    /* line */ "xxxxxxxxxxxxx`,`,`,xxxxxxxxsxxxx",
                    /* line */ "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,,,,~``.`.`.`..`.`.`````,,,,,x",
                    /* line */ "x,,,,g~,,$,,,`````$`.`.`..``.$,x",
                    /* line */ "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */ "            xCCCCCCx            ",
                    /* line */ "            x`````,x            ",
                    /* line */ "            x`````,x            ",
                    /* line */ "            x```,`,x            ",
                    /* line */ "            x`````,x            ",
                    /* line */ "            x`,```,x            ",
                    /* line */ "            x```,`,x            ",
                    /* line */ "            x`````,x            ",
                    /* line */ "            x`,```,x            ",
                    /* line */ "            x`````,x            ",
                    /* line */ "            x`,@,`,x            ",
                    /* line */ "            x`,`,`,x            ",
                    /* line */ "            xxxxxxxx            ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "            xxxxxxxx            ",
                    /* line */ "            x$,gg`Ex            ",
                    /* line */ "            x`,```,x            ",
                    /* line */ "            x`,```,x            ",
                    /* line */ "            xCCCCCCx            ",
                    /* line */ "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */ "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,,,,~``.`.`.`..`.`.`````,,,,,x",
                    /* line */ "x,,,,g~,,$,,,`````$`.`.`..``.$,x",
                    /* line */ "xsxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */ "xzx         xCCCCCCx            ",
                    /* line */ "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */ "x$,,,,,,,,,`,,,,~,,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,,,,~``.`.`.`..`.`.`````,,,,,x",
                    /* line */ "x,,,,g~,,$,,,`````$`.`.`..``.$,x",
                    /* line */ "xxxxxxxxxxxxx`,`,`,xxxxxxxxxxxxx",
                    /* line */ "            xCCCCCCx            ",
                    /* line */ "            x`````,x            ",
                    /* line */ "            x`,@,`,x            ",
                    /* line */ "            x`,`,`,x            ",
                    /* line */ "            xxxxxxxx            ",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "xz,C,,,,,,,`,,,gEg,$,,,,,,,C,,$`x",
                    /* line */ "x,C,,`````,,``,``,,```,,``,,C,``x",
                    /* line */ "xC,``..``.`.`.``.`.`.`..`.`..C,`x",
                    /* line */ "x,``.`.`.`.`.```.`.`..`.`..``,C`x",
                    /* line */ "x,,```````,,``,`,,,```,,``,,`,,`x",
                    /* line */ "x,,,,`.`..`.`.`..`.````..```,,``x",
                    /* line */ "x,,,````.`.`.`..`.`.`.`.```,,,,`x",
                    /* line */ "x````````s,s,s,s,s,s,s,s````````x",
                    /* line */ "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */ "x```,,,,,,,,,,,,,,,,,,,,,,,,,```x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x```,,,,,,,,,,,,,,,,,,,,,,,,````x",
                    /* line */ "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */ "x````````,,,,,`````,,,,,`````C``x",
                    /* line */ "x``C``,````,`R,`,`,R,```,`,,,,,`x",
                    /* line */ "x``,`,`,`,`,,`,`,`,`,`,```C,,,,`x",
                    /* line */ "x`````C`,`,`,R,`,`,R,```,`,`,`,`x",
                    /* line */ "x``,```````,`,`,`,`,`,````,,,C,`x",
                    /* line */ "x$``````C`,`,R,`@`,R,`````C,,,,`x",
                    /* line */ "x``C```````,``,`,`,`,`,`,`,,,,$`x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x$,C,,,,,,,`,,,gEg,$,,,,,,,C,,z`x",
                    /* line */ "x,C,,`````,,``,``,,```,,``,,C,``x",
                    /* line */ "xC,``..``.`.`.``.`.`.`..`.`..C,`x",
                    /* line */ "x,``.`.`.`.`.```.`.`..`.`..``,C`x",
                    /* line */ "x,,```````,,``,`,,,```,,``,,`,,`x",
                    /* line */ "x,,,,`.`..`.`.`..`.````..```,,``x",
                    /* line */ "x,,,````.`.`.`..`.`.`.`.```,,,,`x",
                    /* line */ "x````````s,s,s,s,s,s,s,s````````x",
                    /* line */ "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */ "x```,,,,,,,,,,,,,,,,,,,,,,,,,```x",
                    /* line */ "x``,,,,,,,,,```,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,```,,,,,```,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,```,,,,,,,``x",
                    /* line */ "x``CCCCCC,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,CCCCCC,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,CCCCCC,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,CCCCCC,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,CCCCCC,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,CCCCCC,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,CCC``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x``,,,,,,,,,,,,,,,,,,,,,,,,,,,``x",
                    /* line */ "x```,,,,,,,,,,,,,,,,,,,,,,,,````x",
                    /* line */ "x`````,,,,,,,,,,,,,,,,,,,,,`````x",
                    /* line */ "x````````,,,,,`````,,,,,`````C``x",
                    /* line */ "x``C```````,`R,`,`,R,``,``,,,,,`x",
                    /* line */ "x``,`,`,`,`,,`,`,`,`,`````C,,,,`x",
                    /* line */ "x`````C`,`,`,R,`,`,R,`,`,`,`,`,`x",
                    /* line */ "x``````````,`,`,`,`,`,````,,,C,`x",
                    /* line */ "x$``````C`,`,R,`@`,R,`````C,,,,`x",
                    /* line */ "x``C```````,``,`,`,`,`,`,`,,,,$`x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x$,,,,,,,,,`,,,z~,,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,``..``.`.`.`~.`.`.`..`.`E.`,x",
                    /* line */ "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */ "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */ "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */ "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */ "xCCCCCCCCC`.``.`.`.`.`CC``,,,,,x",
                    /* line */ "x,,,,,,,,CC,,`,`,,,,,CC,,,,,,,,x",
                    /* line */ "x,,,,,,``CCCCCC.`.CCCC`.`.`,,,,x",
                    /* line */ "x,,,,`````,,``CCCCC``C,,``,,,,sx",
                    /* line */ "x,,``..`~.`.`.`..`.`.`C.`.`..`,x",
                    /* line */ "x,``.`.`~`.g.`.`.`.`..C.`..``,,x",
                    /* line */ "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */ "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */ "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */ "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */ "x,,,,,,,,CC,,`,`,,,,,CC,,,,,E,,x",
                    /* line */ "x,,``..`~.`.`.`.C`.`.`C.`.`..`,x",
                    /* line */ "x,``.`.`~`.g.`.`CCC`..C.`..``,,x",
                    /* line */ "x,,````~``,,``CCCCCC``,C``,g,,,x",
                    /* line */ "x,,,,`.~..`.`.CC.`.C```.C`.`,,sx",
                    /* line */ "x,,,``~`.`.`.CC.`.`CC.`C.C`,,,,x",
                    /* line */ "x,,,,,~``.`.CCC.@`.CC`C``C,,,,,x",
                    /* line */ "x,,,,g~,,$,CCCC```$CCCC`..C`.$,x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x$,,,,,,,,,`,,,,~E,$,,,,,,,,,,~x",
                    /* line */ "x,,,g`````,,``,~~,,```,,``,,,,sx",
                    /* line */ "x,,``..``.`.`.`~.`.`.`..`.`..`,x",
                    /* line */ "x,``.`.`.`.`.~~`.`.`..g.`..``,,x",
                    /* line */ "x,,```````,,~`,`,,,```,,``,,C,,x",
                    /* line */ "x,,,,`.`..`.~.`..g.````..CCC,,sx",
                    /* line */ "x,,,````.`.~.`..`.`.`.`.C``,,,,x",
                    /* line */ "x,,$`..`~.`.`.`..`.`.`C.`.`.$`,x",
                    /* line */ "x,``.`.`~`.g.`.`.`.`..C.`z.``,,x",
                    /* line */ "x,,````~``,,``,`,,,```,C``,g,,,x",
                    /* line */ "x,,,,`.~..`.`.`..g.````.C`.`,,sx",
                    /* line */ "x,,,``~`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */ "x,$,,,~``.`.`.`.@`.`.`C``C,,,,,x",
                    /* line */ "x,,,,g~,,$,,,`````$`.C.`..C`.$,x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE4, "treasure4.10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x$$,g`````,,``,C,C,```,,``,,,$sx",
                    /* line */ "x$,,,,,,,,,`,,,CEC,$,,,,,,,,,,$x",
                    /* line */ "x,,,g`````,,``,C,C,```,,``,,,,sx",
                    /* line */ "x,,``..``.`.`.`C.C.`.`..`.`..`,x",
                    /* line */ "x,``.`.`.`.`.,,C.C.`..g.`..``,,x",
                    /* line */ "x,,```````,,,`CC,CC```,,``,,C,,x",
                    /* line */ "x,,z,`.$..`.,.CC.CC````..CCC,,sx",
                    /* line */ "x,,```````,,,`CC,CC```,,``,,C,,x",
                    /* line */ "x,,,````.`.,.`CCCCC.`.`.C``,,,,x",
                    /* line */ "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */ "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */ "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */ "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */ "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */ "xCCCCCCCCCCCCCCC.CCCCCCCCCCCCCCx",
                    /* line */ "x,,,,`````,,``CCCCC``C,,``,,,,sx",
                    /* line */ "x,,``..`,.`.`.`..`.`.`C.`.`..`,x",
                    /* line */ "x,``.$.`,`.g.`.`.`.`..C.`..``,,x",
                    /* line */ "x,,````,``,,``,`,,,```,C``,g,,,x",
                    /* line */ "x,,,,`.,..`.`.`..`.````.C`.`,,sx",
                    /* line */ "x,,,``,`.`.`.`..`.`.`.`C.C`,,,,x",
                    /* line */ "x,,,,,,``.`.`.`.@`.`.`C``C,,,,,x",
                    /* line */ "x,,,,g,,,$,,,`````$`.C.`..C`.$,x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */ "RRRLLLLLRRLLLLLLLLLRRRRRLLLLLLLLLRRRLLRR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLzLLLRLLLLLLRR",
                    /* line */ "RLLLLLLLzLRLLLLLLLLLLLLLRLLLLLLLLLLLRLLR",
                    /* line */ "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRRR",
                    /* line */ "RRLLL$....$L........BLB....LLL.....LLLLR",
                    /* line */ "RRLLL..@...L.....g...L......L...g..LLLLR",
                    /* line */ "RLLLL.....LL........LL.....BLB.....LLLLR",
                    /* line */ "RLLRL..B.LLLL.B....LLL......LL...B.LRLLR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLLL......LLLLLLLLLLLR",
                    /* line */ "RLLLL..B...LL.BLL...LL..B..LLL...BLLLLLR",
                    /* line */ "RLRLL......L...L.....LLLLLLLL......LLLLR",
                    /* line */ "RLLLL.....BLB..L..g..LL.B..LL...g..LLRRR",
                    /* line */ "RLLRL.B....L...L.....L......L......LLLRR",
                    /* line */ "RLLLLLLLLLLLLLLL..o..L.....BLB..o..LLLLR",
                    /* line */ "RRLRL.B...LLL..L.....L..g...L......LLRLR",
                    /* line */ "RRLLL.........BLB....L.....LL......LRLLR",
                    /* line */ "RLLLLL...g.....L.....LLLLLLLLL.....LLLLR",
                    /* line */ "RLLLLL........LL.....LL....LLL..B..LRLRR",
                    /* line */ "RLRLLLLLLLLLLLLLL...BLB.....LLLLLLLLLLRR",
                    /* line */ "RLLLLLL.......LLLL...L......LL..B.LLLLRR",
                    /* line */ "RLLLLL....g....LLLLLLL......L......LLLLR",
                    /* line */ "RLLLL...g...g..L..$$$LB....BLB.....LRRLR",
                    /* line */ "RRLLL.........BLB.$$$LLLLLLLL......LLLLR",
                    /* line */ "RRLRL.....B....L..$$$LB....LLL..g..LLRRR",
                    /* line */ "RRLLLLLLLLLLLLLLLLLLLL......L......LLLRR",
                    /* line */ "RLLLLL....B...LLL...LL.....BLB.....LLLRR",
                    /* line */ "RLLLL...............BLB.....L......LRLLR",
                    /* line */ "RLLLL..g.............L......L.....LLLLLR",
                    /* line */ "RLRLLL.......B..LL..LL....LLLL..B.LLLLLR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLRR",
                    /* line */ "RLLLLL...L......LLL......LLL....B.LLLLLR",
                    /* line */ "RRLRL.o.BLB......L..g....BLB.......LLLLR",
                    /* line */ "RRLLL....L...g..BLB.......L...g....LLRRR",
                    /* line */ "RLLLLE..LLL.....LLL......LLL......LLLLLR",
                    /* line */ "RRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLR",
                    /* line */ "RRLRLLLLLLLRLLLRLLLLLLLLLLLLLLLLLLLLRLLR",
                    /* line */ "RRLLRLLLLRLLLLLLLLLLLLRLLLRLLLLLRLLLRLLR",
                    /* line */ "RLLLLLLLLLRRLLLRLLLLLRLLzLLLLRLLLLLRR$$R",
                    /* line */ "RRLRRLLLLLLLLLLRRLLLLLLLLLLLRRRLLLLR$$$R",
                    /* line */ "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */ "RRRLLLLLRRLLLLLLLLLRRRRRRRRRRRRRLLLLLLLRRRLLRR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLRR",
                    /* line */ "RLLLLLLLLLRLLLLLLLLLLLLLzLLLLLRLLLLLLLLLLLRLLR",
                    /* line */ "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRRR",
                    /* line */ "RRLLL$,,,,,R,,,,,,,,,R,,,,,,,,,,,,,,,,o,BLLLLR",
                    /* line */ "RRLLL,@,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,o,ELLL,R",
                    /* line */ "RLLLL$,,,,,,,,,,R,,,,,,,,,,,,,,,,,,,,,o,BLLL,R",
                    /* line */ "RRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLR,R",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLR,R",
                    /* line */ "RLLLLLLLLLRLLLLLLLLzLLLLLLLLLLRLLLLLLLLLLLRR,R",
                    /* line */ "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLR$,R",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLR$$R",
                    /* line */ "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };
    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* line */ "RRRLLLLLRRLLLLLLLLLRRRRRRRRRRRRRLLLLLLLRRRLLRR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLRR",
                    /* line */ "RLLLLLLLLLRLLLLLLLLLLLLLLLLLLLRLLLLLLLLLLLRLLR",
                    /* line */ "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */ "RLLLLLLLLLLLLzLLLLLL$,,,,,$LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,R,,,,,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,,,,R,,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,,,,,,,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,,,,,R,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RRLLLB,,,,,R,,,,,,,,,R,,,,,,,,,,,,,,,,o,,LLLLR",
                    /* line */ "RRLLL,@,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,o,,LLLLR",
                    /* line */ "RLLLL$,,,,,,,,,,R,,,,,,,,,,,,,,R,,,,,,o,,LLLLR",
                    /* line */ "RLLLLB,,,,,,,,,,,,,,,,B,B,,,,,,,,,,,,,o,,LLLLR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLzLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLzLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,RR,RR,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLoRRoRRoLLLLLLLLLLLLLLLLRRR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLLoRRoRRoLLLLLLLLLLLLLLLLRRR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLLR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLLR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLL,LLLLLLLzLLL,,,LLLLLLLR",
                    /* line */ "RRRLRLL,,,,LLLLLRLLLLLLLLLLLLLLLLL,,$RLLLLLLLR",
                    /* line */ "RRRLRLLL,$$,LLLLRLLLLLLLLLLLLLLLLL,$,,LLLLLLLR",
                    /* line */ "RRRLRLLLL,,,,LLLRLLLLLLLLLLLLLLLLLL,,,LLLLLLLR",
                    /* line */ "RRLLLLLLLLLLLLLLLLLLB,,,,,BLLLLLLLLLLLLLLLLRLR",
                    /* line */ "RLLLLLLLLLLLLLLLLLLL,,,E,,,LLLLLLLLLLLLLLLLRRR",
                    /* line */ "RRLLLLLLLLLLLLLLLLLLB,,,,,BLLLLLLLLLLLLLLLLRLR",
                    /* line */ "RRRLRLLLLLLLLLLLRLLLLLLLLLLLLLLLLLLLLRLLLLLLLR",
                    /* line */ "RLLLLLLLLLRLLLLLLLLLLLLLLLLLLLRLLLLLLLLLLLRLLR",
                    /* line */ "RLLRLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRLLLLLLLLLR",
                    /* line */ "RfLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLRfR",
                    /* line */ "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR",
                    /* end */ nullptr);
  }

  {
    LevelGenOverrides overrides;

    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("bat_mob"); };
    overrides.o[ 's' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skeleton_mob"); };
    overrides.o[ 'o' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("ogrik"); };
    overrides.o[ 'f' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("skullferno"); };

    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE5, "treasure5.4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "LLRLLLLLLLLLRLRLLLLLRLLLLLLL",
                    /* line */ "LRLLLLLLLLLLLLLLRLLLRLLLLLLL",
                    /* line */ "LL@,$LLLL$,,,,,,,,,LLLLEf$LL",
                    /* line */ "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */ "LLLL,LLRLLL,LLLLLL,LLLRLLoLL",
                    /* line */ "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */ "LL,,LLLLL,,gLLLL,,LLLLL,,LLL",
                    /* line */ "LL,LLLLLL,LLLLLL,LLLzLL,LLLL",
                    /* line */ "LL,LLRLLL,LLRLLL,LLRLLL,LRLL",
                    /* line */ "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */ "LL,,,LLLL,,,LLLL,,,LLLL,,,LL",
                    /* line */ "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */ "LLLL,LRLLLL,LRLLLL,LLRLLL,LL",
                    /* line */ "LLLL,LLLLLL,LLLLLL,LLLLLL,LL",
                    /* line */ "LL,,LLLLL,,gLLLL,,LLLLL,,LLL",
                    /* line */ "LL,LLLLLL,LLLLLL,LLRLLL,LLRL",
                    /* line */ "LL,LLLRLL,LLLLLL,LLLzRL,LLLL",
                    /* line */ "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */ "LL,,oLLLL,,,LLLL,,,LLLL,,,LL",
                    /* line */ "LLLL,LLLLLLoLLLLLL,LLLLLL,LL",
                    /* line */ "LRLL,LLRLLL,LLRLLL,LLRLLL,LL",
                    /* line */ "LLLL,LLLLLL,LLLLLLoLLLLLL,LL",
                    /* line */ "LL,,LLLLL,,gLLLL,,LLLLL,,LLL",
                    /* line */ "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */ "LL,LLLLLL,LLLRLL,LLRLLL,LLLL",
                    /* line */ "LL,LLLLLL,LLLLLL,LLLLLL,LLLL",
                    /* line */ "LL$,,,,,,$LLLLLL,,,,,,,,,$LL",
                    /* line */ "LLLLLLLLLLLRLLLLLLLLLLLLLLLL",
                    /* line */ "LLLLLLLLLLLLLLLLLLLLLLLLLLLL",
                    /* end */ nullptr);
  }

  {
    // caves
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g1", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "        xxxx          xxxxx        ",
                    /* line */ "  xxxxxxx..xxxxxx    xx...xxxxxxx  ",
                    /* line */ " xx.............xxx  x..........x  ",
                    /* line */ " x...............$xxxx..........x  ",
                    /* line */ "xx.........$.......xx..........$x  ",
                    /* line */ "x`@.............................x  ",
                    /* line */ "x``......x.................$....x  ",
                    /* line */ "x```....xxx.....................xx ",
                    /* line */ "x```..xxx x..............t.......x ",
                    /* line */ "x```xxx  xx..$...................x ",
                    /* line */ "x``xx   xx.......................x ",
                    /* line */ "x`xx xxxx.......................xx ",
                    /* line */ "xxx xx...........xx.............x  ",
                    /* line */ "   xx...........xxxx.......xx...xx ",
                    /* line */ "  xx............xx.........xx....x ",
                    /* line */ "  x.............x.x..............x ",
                    /* line */ "  x.........$...xxx...........C=Cx ",
                    /* line */ "  x..............xx...........C=Cx ",
                    /* line */ "  x.............xxxx..........CCCx ",
                    /* line */ " xx........$....xx xx..........$xx ",
                    /* line */ " x...$...........xxxx...........xx ",
                    /* line */ " x...............................xx",
                    /* line */ " x.........$.........$............x",
                    /* line */ " x.............$$$..g.............x",
                    /* line */ " xx...........$$$$$..............xx",
                    /* line */ "  xg......xxxg$$$$$xx....$.xx....x ",
                    /* line */ "xxxgx.....x xx$$$$xxxx....xxxx..xx ",
                    /* line */ "x..xx.....x  xx$$$.x xx...xxx...x  ",
                    /* line */ "xp..x.....xx  x....x xx.......$.x  ",
                    /* line */ "xxxx..g....x  xxp.xx x..........xx ",
                    /* line */ "  x..CCC...x xxCCCxx x...........x ",
                    /* line */ "  x..CCC..xx xCCCCCx xx...xxx....x ",
                    /* line */ "  xE.CCCxxx  xCCCCCx  xxxxx xx..xx ",
                    /* line */ "  xxxxxxx    xxxxxxx         xxxx  ",
                    /* end */ nullptr);
  }

  {
    // dungeon
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g2", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "                                    ",
                    /* line */ "          xxxxxxx   xxxxxxxxxxx     ",
                    /* line */ "          x.....x   x.........x     ",
                    /* line */ "          x...$.x   x.|.|.|.|$x     ",
                    /* line */ "    xxxxx x.....xxx x.........x     ",
                    /* line */ "    x.@.x x.......x x........$x     ",
                    /* line */ "    x...x x.....x.xxx.|.|...|.x     ",
                    /* line */ "    x...x x.....x.............x     ",
                    /* line */ "    x...x xxx..xxxxxx......xxxx     ",
                    /* line */ "    x...x   x..x    xx.....xxxx     ",
                    /* line */ "    xx..x   x..x    xx.xx.....x     ",
                    /* line */ "    xx..xxxxx..xx   x..xx.....x     ",
                    /* line */ "    x.$.........x xxx.xxx.x..$x     ",
                    /* line */ "    x...........x x.....x.x$..x     ",
                    /* line */ "    x..=CC=.=C..xxx.....x.x...x     ",
                    /* line */ "    x............xx$......x...x     ",
                    /* line */ "    x........$...xx$x.xx..xxx.x     ",
                    /* line */ "    xx..xx.xxx.x.xx$x.xx..x x.x     ",
                    /* line */ "     x..xx.xxx......x$xx..xxx.xxxxx ",
                    /* line */ "     x..xx.......xxxx......xx.x...x ",
                    /* line */ " xxxxx..xx.......x  x......xx.x...x ",
                    /* line */ " x.....$.x.......x  x..$...xx$x...x ",
                    /* line */ " x...$...........x  x......xxgx...x ",
                    /* line */ " x.........xxxxx.xxxx.xxxxxxxgxE..x ",
                    /* line */ " xxxxxx..x.xxxxx.xx...x     xgxpxxx ",
                    /* line */ "      x..x............x  xxxx.xpxx  ",
                    /* line */ "      xt....|.|.....|.x  x.g..|..x  ",
                    /* line */ "     xx...x....$$$....x  x..$...$x  ",
                    /* line */ "     x...xx.|.|$|$|$|.x  x..gg...x  ",
                    /* line */ "     x...xx...$$$$$...x  xp.r...rx  ",
                    /* line */ "     x...xxxxxxxxxxxxxx  xB......x  ",
                    /* line */ "     xxxxx               x.g...`.x  ",
                    /* line */ "                         xxxxxxxxx  ",
                    /* line */ "                                    ",
                    /* end */ nullptr);
  }

  {
    // islands
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g3", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "xWWWWWWWWWWWWWWWWW$$$$...WWWWWWWWx",
                    /* line */ "xWWWWWWWWWWWWWWWWW$$$$$..WWWWWWWWx",
                    /* line */ "xWW...WWWWWWWWWWWW$$$=...WWWWWWWWx",
                    /* line */ "xWW.=====WWWWWWWWW...=...WWWWWWWWx",
                    /* line */ "xWW...WW=WWWWWWWWW...=...WWWWWWWWx",
                    /* line */ "xWWWWWWW==g.WWWWWWW.$=..WWWWWWWWWx",
                    /* line */ "xWWWWWWW.=...WWWWWWWW=WWWWWWWWWWWx",
                    /* line */ "xWWWWWW..=....WWWWWWW=WWWWWWWW.WWx",
                    /* line */ "xWWWWW...==....WWWWWW=WWWWWW$....x",
                    /* line */ "xWWWWW..===....WWWWWW=...WWW..B..x",
                    /* line */ "xWWWWW===g=....WWWWWW=...======B.x",
                    /* line */ "xWWWW==...==..WWWW========WW.=B.$x",
                    /* line */ "xW..==WW..$=.WWWW==WW.....WW.=...x",
                    /* line */ "x..==.WWW$.===W.==WWWW$..WWWW=.WWx",
                    /* line */ "x..=$.WWWWWWW====.WWWWWWWWWWW=WWWx",
                    /* line */ "x..=..WWWWWWWWW...WWWWWWWWWWW=WWWx",
                    /* line */ "xW.=.WWWWWWWWWWWWWWWWWWWWWW..=..Wx",
                    /* line */ "xWW=WWWWWWWWWWWWWWWWWWWWWW...=...x",
                    /* line */ "xWW=WWWWWWWWWWWWWWWWWWWWWW...=...x",
                    /* line */ "xWW==.WWWW...ggWWWWWWWWWW....=...x",
                    /* line */ "xWW.==WWW.$.....WWWWWWWWWW.......x",
                    /* line */ "xWW.==WWW...B$..WWWWWWWWWW...@...x",
                    /* line */ "xWWW=========B..WW...ggWWWW.....Wx",
                    /* line */ "xWWW=WWWW...B...WW....gWWWWWW.WWWx",
                    /* line */ "xWWW=WWWW.......WW..=..WWWWWWWWWWx",
                    /* line */ "xWWW=WWWWW.....WWW.$===WWWWWWWWWWx",
                    /* line */ "xW..=WWWWWWWWWWWWW$...=WWW.WWWWWWx",
                    /* line */ "xW.=======WWWWWWWWWWWW=====.WWWWWx",
                    /* line */ "xW...WWWW=WWWWWWWWWWWWWW===..WWWWx",
                    /* line */ "xWWWWWWWW=WWWWWWWWWWWWW==...WWWWWx",
                    /* line */ "xWWWWWWW.=.WWWWWWWWWWWW=WW.WWWWWWx",
                    /* line */ "xWWWWWWW==.WWWWWWWWWW..=WWWWWWWWWx",
                    /* line */ "xWWWWWWW==.WWWWWWWWW...=.WWWWWWWWx",
                    /* line */ "xWWWWW====WWW...$=======.WWWWWWWWx",
                    /* line */ "xWWWWW=WW===W..===WW...=$WWWWWWWWx",
                    /* line */ "xWWWWW=WWWW====.$.WWW..=WWWW...WWx",
                    /* line */ "xWWWWW=WWWWWW.....WWWWW=======.WWx",
                    /* line */ "xWWWW.=.WWWWWgg...WWWWWWWWWWE..WWx",
                    /* line */ "xWWW..=..WWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ "xWWWW...WWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ "xWWWWW.WWWWWWWWWWWWWWWWWWWWWWWWWWx",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    // fortress
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g4", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x........gggp..................x",
                    /* line */ "x...r....g...$$$........gg.....x",
                    /* line */ "x...xxxxxxx.$$xxx..$xxxxxxxxx..x",
                    /* line */ "x...xr..`...$$$$$...........x..x",
                    /* line */ "x...x......|$$$$$...........x..x",
                    /* line */ "x...x......$.$$$............x..x",
                    /* line */ "x...x...................`...x..x",
                    /* line */ "x...x.......................x..x",
                    /* line */ "x...x.....CCCCCCCCCCCCC.....x..x",
                    /* line */ "xB..xr....CCCCCCCCCCCCC.....x..x",
                    /* line */ "x...x.....CC.........CC.....x..x",
                    /* line */ "x...x.....CC....$...BCC.....x..x",
                    /* line */ "x...x.....CC....$....CC.....x..x",
                    /* line */ "x...x.B...CC.$.$$$..BCC.....x..x",
                    /* line */ "x...x.....CC..$$Z$$..CCt....x..x",
                    /* line */ "x...x.....CC...$$$$..CC.....x..x",
                    /* line */ "x...x.....CC.`..$....CCB$...x..x",
                    /* line */ "x...x.....CC.........CC.....x..x",
                    /* line */ "x..px.....CC.....|.r.CC..`..x`.x",
                    /* line */ "x...xr....CCCCCCCC======....x..x",
                    /* line */ "x...x.....CCCCCCCC======....x..x",
                    /* line */ "xg..x.............======....x..x",
                    /* line */ "x...x......t................x..x",
                    /* line */ "x.r.x.........t.............x..x",
                    /* line */ "xg..x..................r....x..x",
                    /* line */ "x...x...B..................@x..x",
                    /* line */ "x...xxxxxxxxxxxxxxxxxxxxxxxxx..x",
                    /* line */ "x.........E......B....|........x",
                    /* line */ "x......`....r..................x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    // maze
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g5", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx ",
                    /* line */ "x.$..x..................gxgp..x ",
                    /* line */ "xE`..x..................px....x ",
                    /* line */ "x....x...............$..$x.g..x ",
                    /* line */ "x....x..............$....x....x ",
                    /* line */ "xCCCCx....xxxxxxxxxxx....xpg..x ",
                    /* line */ "x....C$$..x$........x.....gg..x ",
                    /* line */ "x.|.$C$$$.x..$......x.....g...x ",
                    /* line */ "x...BC$$$.x.........x.....$...x ",
                    /* line */ "x...$C$$$tx.........x.....g...x ",
                    /* line */ "xxxxxxxxxxxxxxxx....xxxxxx....x ",
                    /* line */ "x....D$..................x....x ",
                    /* line */ "x....D................$..x....x ",
                    /* line */ "x...$D...................x....x ",
                    /* line */ "x....D...................x....x ",
                    /* line */ "xDDDDx....xxxxxx....xxxxxx....x ",
                    /* line */ "x....x..............x..$.D....x ",
                    /* line */ "x....x..$..........|x....D....x ",
                    /* line */ "x...`x..............x....D....x ",
                    /* line */ "x....x..|...........xt..rD....x ",
                    /* line */ "x....xxxxxx....xxxxxx....xxxxxx ",
                    /* line */ "x....C...`x..............D....x ",
                    /* line */ "x....C....x..............D....x ",
                    /* line */ "x....C....x..............D....x ",
                    /* line */ "x.@..C....x..............D....x ",
                    /* line */ "xxxxxxxxxxxrxxxxxxxxxxxxxxxxxxx ",
                    /* line */ "          xxx      x|x          ",
                    /* line */ "                   xxx          ",
                    /* line */ "                                ",
                    /* line */ "                                ",
                    /* end */ nullptr);
  }

  {
    // hub
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g6", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                       xxxxxxxxx       ",
                    /* line */ "                       x..@....x       ",
                    /* line */ "                       x.......x       ",
                    /* line */ "      xxxxxxx          x.......x       ",
                    /* line */ "      x..B$.x          x.......x       ",
                    /* line */ "      x.BBB.x          x.......x       ",
                    /* line */ "      x..B$.x         xx.xxxxxxx       ",
                    /* line */ "      xxx.$xxxx      xx..x             ",
                    /* line */ "        x.....xx     x..xx             ",
                    /* line */ "        x$.$...xxxx  x.xx              ",
                    /* line */ "        xxxx$.....xxxx.x               ",
                    /* line */ "           xx......x...x               ",
                    /* line */ "            xxxx...$.xxx               ",
                    /* line */ "               x......$x               ",
                    /* line */ "              xx.......xx              ",
                    /* line */ "              x..=...C..x              ",
                    /* line */ "              x..C...C..x              ",
                    /* line */ "              x..C..$C..x              ",
                    /* line */ "              xx..==C..xx              ",
                    /* line */ "               x.......xx              ",
                    /* line */ "               x.....$..x              ",
                    /* line */ "             xxx.xxxxxx.xxxxxxx        ",
                    /* line */ "           xxx...x    x...x...xxx      ",
                    /* line */ "        xxxx...xxx    xxx...$$$$x      ",
                    /* line */ "       xx....xxx       xx.$..$$$xx     ",
                    /* line */ "      xx.....xx        x....B$$$$x     ",
                    /* line */ "     xx.......xx       x...BBB$$$x     ",
                    /* line */ "     x..g.C....x       x...$B..$.x     ",
                    /* line */ "     xE$.CCCgg$x       xx.....$.xx     ",
                    /* line */ "     x....C$gg.x        x...t$..x      ",
                    /* line */ "     xx....g..xx        xxx...xxx      ",
                    /* line */ "      xx.g.g.xx           xxxxx        ",
                    /* line */ "       xx...xx                         ",
                    /* line */ "        xxxxx                          ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* line */ "                                       ",
                    /* end */ nullptr);
  }

  {
    // serpent
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g7", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx    ",
                    /* line */ "x.p......x.....$$$x$.......x........x    ",
                    /* line */ "x........x.....$$$D$.......x........x    ",
                    /* line */ "x.Eg.....x$.....$$D........x........x    ",
                    /* line */ "x........x........D........x..@.....x    ",
                    /* line */ "x.g$.....x........x........x.|.|.|..x    ",
                    /* line */ "xCCCCCCCCx........x........x........x    ",
                    /* line */ "x..g.....x........x.|.|.|..x........x    ",
                    /* line */ "x........xxxxxxx..x........x........x    ",
                    /* line */ "x..g.....x........x........x........x    ",
                    /* line */ "x........xt.......x........x....$...x    ",
                    /* line */ "x.$......x........x........x..|.....x    ",
                    /* line */ "x.|.|.|..x..$.....x........x.r..Br..x    ",
                    /* line */ "x........x........x........x..r.....x    ",
                    /* line */ "x........x.....$..x........x...|....x    ",
                    /* line */ "x........x........x......$.x........x    ",
                    /* line */ "x........xxxxxxx..x$...t...x........x    ",
                    /* line */ "x........x........x.|.|.|..x.|.|.|..x    ",
                    /* line */ "xCCCCCCCCx.......$x........x$..t....x    ",
                    /* line */ "x........x........x........x.....$..x    ",
                    /* line */ "x........x........x...$....x$.......x    ",
                    /* line */ "x.......px........x........x........x    ",
                    /* line */ "x$......gx........x........x........x    ",
                    /* line */ "x.................x........D.$......x    ",
                    /* line */ "x.................x........D........x    ",
                    /* line */ "x.................x........D........x    ",
                    /* line */ "x........x.......$x........x........x    ",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx    ",
                    /* end */ nullptr);
  }

  {
    // rivers
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g8", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.....................$...............@`x",
                    /* line */ "x.......$...............................x",
                    /* line */ "x....................```................x",
                    /* line */ "x....................```................x",
                    /* line */ "x....................```................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x....C.....................$............x",
                    /* line */ "xCCCCCCC..$.............`...............x",
                    /* line */ "xCCCCCCCCC.....................C......CCx",
                    /* line */ "xCCCC.CCCCC..xxx==.....C=CCCCCCCCC...=CCx",
                    /* line */ "x.......CCCC.x x==C.CCCC=CCCCCCCCCC.C=CCx",
                    /* line */ "x....```..CCCxxx==CCCCCC=CCCCCC.CCCCC=..x",
                    /* line */ "x....```...CCC=...CCCCC...........CCC...x",
                    /* line */ "x....```....CC.....C...............C....x",
                    /* line */ "x.....................$.................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x.......................................x",
                    /* line */ "x..............................BBB...=..x",
                    /* line */ "x..............................BBB..C=C.x",
                    /* line */ "x..........BBB.................BBB.CC=CCx",
                    /* line */ "x.........WBBBW.......CCC........$CCC=CCx",
                    /* line */ "x......CWWxBBBWW....CCCCCCCCCC...CCCC.CCx",
                    /* line */ "x.WWWWCCCCCxWWWWW=CCCCCCCCCCCCCCCCCCWW.Cx",
                    /* line */ "xCCCCCCCCCCCCCWWC=CCCCCCCCCCCCCCCCCWWWWWx",
                    /* line */ "xCCCCCCCCCCCCC=CC=CCCCWW=CCCCCCCCCWWWWWWx",
                    /* line */ "xCCCCCCWCCCCCC=CC=CCWWWW=WWWWWCCCWWWWWWWx",
                    /* line */ "xCCCxC......CC=CC..WWWW....WWW.WWWWW..WWx",
                    /* line */ "x$..........gg=C............W...WWW$....x",
                    /* line */ "x............g...................W......x",
                    /* line */ "xB........................g...$.........x",
                    /* line */ "x.........................g.............x",
                    /* line */ "x..........................$............x",
                    /* line */ "x............................$$$........x",
                    /* line */ "x.....|||...................$$$$$....E..x",
                    /* line */ "x.....|||.........$.........$$$$$$......x",
                    /* line */ "x.....|||.................$.$$$$$p......x",
                    /* line */ "x...........|||..............$$$........x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    // colonnade
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g9", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "   xxxxxxxxxxxxxxxxxxxxxxxxxx   ",
                    /* line */ "  xx........................xx  ",
                    /* line */ " xx...$..........@...........xx ",
                    /* line */ "xx.......CC................RR.xx",
                    /* line */ "x..............................x",
                    /* line */ "x...........................$..x",
                    /* line */ "x......................$.......x",
                    /* line */ "x...........RR....RR....RR.....x",
                    /* line */ "x...................$..........x",
                    /* line */ "x..............................x",
                    /* line */ "x..............................x",
                    /* line */ "x..RR....CC..........CC....RR..x",
                    /* line */ "x......$.......................x",
                    /* line */ "x..............................x",
                    /* line */ "x..............................x",
                    /* line */ "x...........RR..........RR.....x",
                    /* line */ "x...................$..........x",
                    /* line */ "x...............$..............x",
                    /* line */ "x..............................x",
                    /* line */ "x..RR$...RR..$.RR....RR....RR..x",
                    /* line */ "x................$.........$...x",
                    /* line */ "x....................$.........x",
                    /* line */ "x..............................x",
                    /* line */ "x.....RR..........RR....CC.....x",
                    /* line */ "x..............................x",
                    /* line */ "x..............................x",
                    /* line */ "x..............................x",
                    /* line */ "x........RR....RR..........RR..x",
                    /* line */ "x..............................x",
                    /* line */ "x..............................x",
                    /* line */ "x.................ggggg........x",
                    /* line */ "x.....RR....CC......g...RR.....x",
                    /* line */ "x..............................x",
                    /* line */ "x...........$..................x",
                    /* line */ "x..............................x",
                    /* line */ "x..RR$...RR....RR....RR....RR..x",
                    /* line */ "x..............$..$$$..........x",
                    /* line */ "x................$$$$$.g.......x",
                    /* line */ "x................$$$$$.........x",
                    /* line */ "x.....RR....RRg..$RR$$..RR.....x",
                    /* line */ "xx................$$$.........xx",
                    /* line */ " xx..$.......................xx ",
                    /* line */ "  xx...........E............xx  ",
                    /* line */ "   xxxxxxxxxxxxxxxxxxxxxxxxxx   ",
                    /* end */ nullptr);
  }

  {
    // catacombs
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g10", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "                                ",
                    /* line */ "                                ",
                    /* line */ "                                ",
                    /* line */ "            xxxxxxxxxx          ",
                    /* line */ " xxxxxxxxxxxx.$.x....xxxxx      ",
                    /* line */ " x..$..x..$.x...x....x.B.x      ",
                    /* line */ " x.....x.B..x...x....x...x      ",
                    /* line */ " x...@.x....x...x....x...x      ",
                    /* line */ " x.....x....x...x....x...x      ",
                    /* line */ "xxxxDxxxxxsxxxDxxxxsxxx.xxxxxxxx",
                    /* line */ "x.........................g....x",
                    /* line */ "x..........$...................x",
                    /* line */ "x..............................x",
                    /* line */ "xxx..xxxxxDxxxsxxxxsxxxsxxx.$xxx",
                    /* line */ " x.....x....x...x....x...xx..x  ",
                    /* line */ " x.....x......B.x....x...xx..x  ",
                    /* line */ " x.....x.......$x....x.......x  ",
                    /* line */ " x..............x............x  ",
                    /* line */ " x...x.....x....x......x.....x  ",
                    /* line */ " x...x.....x....x......x.....x  ",
                    /* line */ "xxx..xxx.xxxxx.xxxxxDxxxxDx..xxx",
                    /* line */ "x.........g......g.............x",
                    /* line */ "x........gg....tgg.............x",
                    /* line */ "x..........$..$$$.......$.....gx",
                    /* line */ "xxxsxxxx.xxxxxsxxxxxDxxxxDxxxxxx",
                    /* line */ " x...x.....x.$$$x$.....x...x    ",
                    /* line */ " x...x.....x.$$$x$.....x...x    ",
                    /* line */ " x.B.x..$..x..B$x$...E.x...x    ",
                    /* line */ " xxxxxxxxxxxxxxxx...$..x...x    ",
                    /* line */ "                xxxxxxxx$ggx    ",
                    /* line */ "                       xxxxx    ",
                    /* line */ "                                ",
                    /* line */ "                                ",
                    /* line */ "                                ",
                    /* end */ nullptr);
  }

  {
    // caves
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g11", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "      xxxxxxxxxxxxxxxx              ",
                    /* line */ " xxxxxxCCC.g......E..xxx            ",
                    /* line */ "xx....CCCCCg........p..xx           ",
                    /* line */ "x....CCCCCCC.$g..g......xx    xxxx  ",
                    /* line */ "x....CCCCCCC....xx.......xx  xx..xx ",
                    /* line */ "x....CCCCCCC...xxxxxg.xx..xxxx....xx",
                    /* line */ "xx....CCCCC.....xx xxxxxx..xx......x",
                    /* line */ " x.....CCC.......xx     x..........x",
                    /* line */ " x...$g.........ggx    xx..........x",
                    /* line */ " xx...g.........$gx   xxp..p...g...x",
                    /* line */ "  x.............$.xx xx............x",
                    /* line */ "  xx........xxx....xxx.............x",
                    /* line */ "   xx......xx x....................x",
                    /* line */ "    x......xx x....................x",
                    /* line */ "    x.......xxx....................x",
                    /* line */ "   xx........xx...............t...xx",
                    /* line */ "  xx......t...x..........$........xx",
                    /* line */ "  x...........xx..........$$$......x",
                    /* line */ " xx...........x..........$$$$$.....x",
                    /* line */ " x.......................$$$$$$....x",
                    /* line */ " x.......................$xxxxx....x",
                    /* line */ " x..............$.........xxxxx$..xx",
                    /* line */ " x........................xx......x ",
                    /* line */ "xx.................|||............x ",
                    /* line */ "x........$..........||x...........xx",
                    /* line */ "x.......$..........|||x............x",
                    /* line */ "xxrrr...............xx.............x",
                    /* line */ " xrrr.............................xx",
                    /* line */ " xrrr................$...........xx ",
                    /* line */ "xx................................xx",
                    /* line */ "x................t.................x",
                    /* line */ "x.................$.............$..x",
                    /* line */ "xx................................xx",
                    /* line */ " x...........$..................t.x ",
                    /* line */ " x...............................xx ",
                    /* line */ " x..............................xx  ",
                    /* line */ " x..........xxxx................x   ",
                    /* line */ " xx.......xxx  xx..........@...xx   ",
                    /* line */ "  xxxxxxxxx     xx.......xx...xx    ",
                    /* line */ "                 xxxxxxxxxxxxxx     ",
                    /* end */ nullptr);
  }

  {
    // dungeon
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g12", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "                               xxxxx xxxxx ",
                    /* line */ "                     xxxxxxxxxxx...x x...x ",
                    /* line */ "         xxxxxxxxxxx x........xx.$.x x...x ",
                    /* line */ "         x.........x x........xx...x x...x ",
                    /* line */ "         x.........x x........xx...xxx...x ",
                    /* line */ "         x..CCCCC..x x........xx....xxx.xx ",
                    /* line */ "         x..CCCCC..x xxxxx.xxxxx....xxx.x  ",
                    /* line */ "         x..CC=CC..x     x.x   xx.x..xx.x  ",
                    /* line */ "xxxxxx   x..CC.CC..x     x.x    x.xx.xx.x  ",
                    /* line */ "x....x   x.....$...x xxxxx.x    x.xx.xx.x  ",
                    /* line */ "x....x   x.........x x...x.x    x.xx.xx.x  ",
                    /* line */ "x....x   xxxxx.x.xxx x...x.x    x.xx$xx.x  ",
                    /* line */ "x....x       x.x..xx x...x.x  xxx.xx$xx$xx ",
                    /* line */ "x....xx      x.xx..x x...x.x  x....$$$$$.x ",
                    /* line */ "x.....xxxx   x.xxx.x x...x.x  x.|.|$$$$$.x ",
                    /* line */ "x........xxxxx.x x.x x..xx.x  x....p$$$..x ",
                    /* line */ "x.....xx..$.xx.x x.x x..xx.xxxx..........x ",
                    /* line */ "xxxxx.xxxxx....x x.xxx.......xx..........x ",
                    /* line */ "    x.xx  xxxx.xxx.xx........xxt|.|.|$|..x ",
                    /* line */ "    x..x    xx..x............xx..........x ",
                    /* line */ "    xx.x   xx.........$.......xxx.xxxxx.xx ",
                    /* line */ "     x.x   x...xx....xx........xx.x   x.x  ",
                    /* line */ "     x.x   x...xx....xx......x.xx.x   x.x  ",
                    /* line */ "  xxxx.xxxxx...xx...xxx......x.xxgx   x.x  ",
                    /* line */ "  x.......xxx.xxx...x x.xx.xxx.xx.x  xx.xx ",
                    /* line */ "  x.|...|.x.t.x x...x x.xx.xxx.xx.x  x...x ",
                    /* line */ "  x.......x.x.xxx...x x.xxg..$....x  x...x ",
                    /* line */ "  x$....$.........xxx x.xx........x  xg..x ",
                    /* line */ "  x........xx.xxxxx   x$xx.......gx  x..px ",
                    /* line */ "  x.|.|.|..xx.x       x.xx..p.....x  x...x ",
                    /* line */ "  x........xx.x       x.xx....$...x  x...x ",
                    /* line */ "  xxxxx....xx.x       x.xx.xxxtxx.x  x.E.x ",
                    /* line */ "      xxx..xx.x       x.xx.xxx....xxxxxxxx ",
                    /* line */ "        xx.xx.x    xxxx.xx.x.......gx      ",
                    /* line */ "        xx.xx.x    x.......xt.......x      ",
                    /* line */ "        x.....x    x.......x........x      ",
                    /* line */ "        x.@..xx    x.......x........x      ",
                    /* line */ "        x...xx     x......xxxxxxxxxxx      ",
                    /* line */ "        x...x      xxxxxxxx                ",
                    /* line */ "        x...x                              ",
                    /* line */ "        xxxxx                              ",
                    /* line */ "                                           ",
                    /* line */ "                                           ",
                    /* line */ "                                           ",
                    /* line */ "                                           ",
                    /* end */ nullptr);
  }

  {
    // islands
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g13", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "xCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCx",
                    /* line */ "xCCC.CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCx",
                    /* line */ "xC...$.CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCx",
                    /* line */ "xC..`..CCCCCCCCCCCCC...CCCCCCCCCCC...CCCCCCCx",
                    /* line */ "x..`==..CCCCCCCCCCC.....CCCCCCCCCE..p.CCCCCCx",
                    /* line */ "xC..`=.CCCCCCCCCCCC..==tCCCCCCCCC..=t.CCCCCCx",
                    /* line */ "xC.$.=.CCCCCCCCCCCC...==CCCCCCCCC..=.gCCCCCCx",
                    /* line */ "xCCC.=CCCCCCCCCCCCCC$..==CCCCCCCCCg=$CCCCCCCx",
                    /* line */ "xCCCC=CCCCCCCCCCCCCCCCCC==CCCCCCCCC==CCC...Cx",
                    /* line */ "xCCCC===ggp.CCCCCCCCCCCCC=CCCCCCCCCC======$.x",
                    /* line */ "xCCCCCC==$ggCCCCCCCCCCCC.=.CCCCCCCCCCCCg$=..x",
                    /* line */ "xCCCCCC$===.CCCCCCCCCCC..=..CCCCCCCCCCCg.=..x",
                    /* line */ "xCCCCCC$$$=.CCCCCCCCCCC..=====CCCCCCCCCC.=.Cx",
                    /* line */ "xCCCCCC$$$=.CCCCCCCCCCC..=..C=C...CCCCCCC=CCx",
                    /* line */ "xCCCCCCCCC=CCCCCCCCCCCCC.=.CC====ggCCCCCC=CCx",
                    /* line */ "xCC...CCCC==.CCCCCCCCCCCC=CCCC..=..CCCCCC=CCx",
                    /* line */ "x.......CCC==.CCCCCCCCCCC=CCCC..=..CCCCC.=CCx",
                    /* line */ "x.......C====..CCCCCCCCCC=CCCCC.=======..=.Cx",
                    /* line */ "x...`=====C.===CCCCCCCt.t=CCCCCCCCCCCC=$.=.Cx",
                    /* line */ "x..``=...CCC.C===CCCC....=CCCCCCCCCCC.====..x",
                    /* line */ "x...=....CCCCCCC==========CCCCCCCCCCCC..=..Cx",
                    /* line */ "x...=...CCCCCCCCCCCCC...===CC...CCCCCC..=..Cx",
                    /* line */ "x...=...CCCCCCCCCCCCCC...C===....CCCCCCC==CCx",
                    /* line */ "xCC.=.CCCCCCCCCCCCCCCCCCCCCC===..CCCCCCCC=CCx",
                    /* line */ "xCCC=CCCCCCCCCCCCCCCCCCCCCCC.==..CCCCCCCC=CCx",
                    /* line */ "xCCC=CCCCCCCCCCCCCCCCCCCCCCCC=..CCCCCCCC.=.Cx",
                    /* line */ "xCCC=CCCCCC...CCCCCCCCCCCCC===CCCCCCCCC===.Cx",
                    /* line */ "xCCC=CCCCC.....CCCCCCCCCC..=CCCCCCCCCCC=...Cx",
                    /* line */ "xCC.=.CCC......@CCCCCCCC..==.CCCCCCCCCC=CCCCx",
                    /* line */ "xC..=$$======...CCCCCCC...=...CCCCCCCCC=CCCCx",
                    /* line */ "xC..====C.......CCCCCCC.$.=...CCCCCCC===CCCCx",
                    /* line */ "xC.....CCC.....CCCCCCCC...$...CCCCCC.=$CCCCCx",
                    /* line */ "xCC.$.CCCCC...CCCCCCCCCC..$..CCCCCC..=..CCCCx",
                    /* line */ "xCCCCCCCCCCCCCCCCCCCCCCCC...CCCCCCCC...CCCCCx",
                    /* line */ "xCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC$CCCCCCx",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    // fortress
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g14", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x.............B.....$............ggBBx",
                    /* line */ "x.$..................$.....|.....ggg.x",
                    /* line */ "x....xxxxxxxxxxxxxxxxxxxxxx...xxxx...x",
                    /* line */ "x...rx.......t...................x...x",
                    /* line */ "x....x...........................xg..x",
                    /* line */ "x....x........|...........t......x...x",
                    /* line */ "x....x.........r.................xg..x",
                    /* line */ "x....x....WWWWWWWWWWWWWWWWW===..$x..Bx",
                    /* line */ "x....x..===WWWWWWWWWWWWWWWW===...xg..x",
                    /* line */ "x....x..===W...............===...x...x",
                    /* line */ "x..t.x..===W..............rWW....x...x",
                    /* line */ "x`...x|...WW...............WW.|..x...x",
                    /* line */ "x....x....WW..$$$..........WW....x..rx",
                    /* line */ "x....x....WWB$$$$$.$....|..WW....x...x",
                    /* line */ "x....x....WW.$$$$$$$$......WW....xpg.x",
                    /* line */ "x...Ex....WW.$$$$$$Z$$.....WW....xp..x",
                    /* line */ "x....x....WW..$$$.$$$....$.WW....x...x",
                    /* line */ "x....x....WW.......$.....B.WW....xr..x",
                    /* line */ "x....x....WW...............WW....x...x",
                    /* line */ "x$...x..@.WW.B.............WW....x...x",
                    /* line */ "x....x....WW.......|.......WW....x...x",
                    /* line */ "x....x....WW...............WWr...xg..x",
                    /* line */ "xr...x....WWWWWWWWWWWWWWWWWWW....x...x",
                    /* line */ "x....x...`WWWWWWWWWWWWWWWWWWW....x...x",
                    /* line */ "x....x..B........................x...x",
                    /* line */ "x....x.............|.............x...x",
                    /* line */ "x....x.....................$..|..x...x",
                    /* line */ "x..`.x....r.................`....x...x",
                    /* line */ "x....xxxxxxxxxxxxxxxxxxxxxxx..|xxx...x",
                    /* line */ "x.................$.|.........t......x",
                    /* line */ "x....B.......$....B.......|.......$..x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* end */ nullptr);
  }

  {
    // maze
    LevelGenOverrides overrides;
    overrides.o[ 'g' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt_mob"); };
    overrides.o[ 'p' ].get_tp = [](char /*c*/, bpoint /*p*/) -> Tpp { return tp_find_mand("haunt"); };
    level_fixed_add(g, CHANCE_NORMAL, LEVEL_TYPE_TREASURE1, "treasure1.g15", __FUNCTION__, __LINE__, overrides, 0,
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                    /* line */ "x@...x....W....x...................x....x",
                    /* line */ "x....x.r..W....x..|................x....x",
                    /* line */ "x....x....W....x...................x....x",
                    /* line */ "x....x....W....x.........`.........x....x",
                    /* line */ "xB...x....x....x....xxxxxxxxxxxWWWWx....x",
                    /* line */ "x.........x..............D..|.x.p.......x",
                    /* line */ "x.........x..............D.B..x.g.......x",
                    /* line */ "x.........x..............D....x..r......x",
                    /* line */ "x.........x..............D....x..`......x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxx....x....xxxxxx....x",
                    /* line */ "x....D....x....x........................x",
                    /* line */ "x....D....x....x........................x",
                    /* line */ "x....D....x....x........................x",
                    /* line */ "x....D...$x....x........................x",
                    /* line */ "x....xDDDDx....x....xxxxxx....x....xxxxxx",
                    /* line */ "x....x.........x|...D....x.........x...Ex",
                    /* line */ "x....x.........x....D....x.........xp...x",
                    /* line */ "x....x.........x....D....x.........xp...x",
                    /* line */ "x....x..|......x....D....x.........x....x",
                    /* line */ "x....xxxxxx....xxxxxx....xxxxxxxxxxx....x",
                    /* line */ "x.....$...x....x........$x$$$...........x",
                    /* line */ "x..r......x....x........$x$`$..gg......rx",
                    /* line */ "x..$......x....x........$x$$$..gg$......x",
                    /* line */ "x.........x....x.........x$$....g.......x",
                    /* line */ "xxxxxx....x....x....xxxxxxxxxxxxxxxx.$..x",
                    /* line */ "x.......`.x....x....x.........D.........x",
                    /* line */ "x.........x...$x....x.........D.........x",
                    /* line */ "x.....r...x....|....xB........D...$.....x",
                    /* line */ "x.........x....x....x.........D.........x",
                    /* line */ "x....`xxxxxxxxxx...$x....x....xxxxxxxxxxx",
                    /* line */ "x..............x..`.x....W..............x",
                    /* line */ "x..............x....x....W..............x",
                    /* line */ "x..............x....x....W..............x",
                    /* line */ "x..............x....x....W..............x",
                    /* line */ "x....xxxxxx....x....xxxxxxxxxxxxxxxxDDDDx",
                    /* line */ "x....D....x........................D....x",
                    /* line */ "x....D....x........................D....x",
                    /* line */ "x....D..|.x..$.....................D....x",
                    /* line */ "x....D....x........................D....x",
                    /* line */ "xxxxxxxxxxxxxxxxxxxxxxxxxxrxxxxxxxxxxxxxx",
                    /* line */ "                         xxx             ",
                    /* end */ nullptr);
  }
}
