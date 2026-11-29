#include "sh2_common.h"
#include "SH2_common/mem_share.h"

#include "Chacter/chara_list.h"
#include "Chacter/character.h"

#include "Event/event.h"
#include "Event/demoview.h"
#include "Event/chara_data_load.h"

#include "data/daily.thu/data_chr_jms.h"
#include "data/daily.thu/data_chr_item.h"
#include "data/daily.thu/data_demo_kitanai.h"

/* static */ float stg_apart_w2f_LinearTrim(float Yen, float Yst, float Xen, float Xst, float Parm);
/* static */ void stg_apart_w2f_Parallel_Trim(void* sp, sceVu0FVECTOR ambient);
/* static */ int stg_apart_w2f_EvProgReadDearTim(void);
/* static */ int stg_apart_w2f_EvProgUseLyneKey(void);
/* static */ int stg_apart_w2f_EvProgGetApartStairKey(void);
/* static */ int stg_apart_w2f_EvProgUseApartStairKey(void);
/* static */ int stg_apart_w2f_EvProgWalletInToilet(void);
/* static */ int stg_apart_w2f_EvProgWalletOutToilet(void);
/* static */ void stg_apart_w2f_EvProgSubWalletMemo(int x);
/* static */ int stg_apart_w2f_EvProgOpenSafe(void);
/* static */ void stg_apart_w2f_EvProgSubSafaLockDraw(void);
/* static */ void stg_apart_w2f_EvProgSubSafeLockRotate(void);
/* static */ void stg_apart_w2f_EvAllTimeFunc(void);

/* static */ AnimeInfo stg_apart_w2f_pjames_stage_anim[21] = {
    {
        /* .name  = */ 20001,
        /* .frame = */ 20,
        /* .speed = */ 1024,
        /* .start = */ 1024,
        /* .end   = */ 1043,
        /* .loop  = */ 0,
        /* .pad   = */ 10,
    },
    {
        /* .name  = */ 20007,
        /* .frame = */ 30,
        /* .speed = */ 1024,
        /* .start = */ 1044,
        /* .end   = */ 1073,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20008,
        /* .frame = */ 15,
        /* .speed = */ 768,
        /* .start = */ 1074,
        /* .end   = */ 1088,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20009,
        /* .frame = */ 15,
        /* .speed = */ 768,
        /* .start = */ 1089,
        /* .end   = */ 1103,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20010,
        /* .frame = */ 30,
        /* .speed = */ 768,
        /* .start = */ 1104,
        /* .end   = */ 1133,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20011,
        /* .frame = */ 30,
        /* .speed = */ 768,
        /* .start = */ 1134,
        /* .end   = */ 1163,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20012,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1168,
        /* .end   = */ 1178,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20013,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1183,
        /* .end   = */ 1193,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20014,
        /* .frame = */ 30,
        /* .speed = */ 640,
        /* .start = */ 1194,
        /* .end   = */ 1223,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20015,
        /* .frame = */ 30,
        /* .speed = */ 640,
        /* .start = */ 1224,
        /* .end   = */ 1253,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20016,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1258,
        /* .end   = */ 1268,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20017,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1273,
        /* .end   = */ 1283,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20018,
        /* .frame = */ 30,
        /* .speed = */ 1024,
        /* .start = */ 1284,
        /* .end   = */ 1313,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20019,
        /* .frame = */ 30,
        /* .speed = */ 1024,
        /* .start = */ 1314,
        /* .end   = */ 1343,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20020,
        /* .frame = */ 30,
        /* .speed = */ 1024,
        /* .start = */ 1344,
        /* .end   = */ 1373,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20025,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1378,
        /* .end   = */ 1388,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20026,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1393,
        /* .end   = */ 1403,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20027,
        /* .frame = */ 30,
        /* .speed = */ 1024,
        /* .start = */ 1404,
        /* .end   = */ 1433,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20028,
        /* .frame = */ 30,
        /* .speed = */ 1024,
        /* .start = */ 1434,
        /* .end   = */ 1463,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ 20037,
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 1464,
        /* .end   = */ 1478,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {0}
}; // address: 01F03780

/* static */ u_int stg_apart_w2f_ev_pos[94] = { 
    0x46AEEC00, 0xC0008000, 0x6240C6A8, 0x479CE57A, 0x6720E784, 0x8800C7A3,
    0x80004690, 0xC6ACA800, 0x468E68DC, 0xFFFC8000, 0x0000C6AD, 0x527F59CB,
    0x59015B8D, 0x5A6D5B8D, 0x5A6D59CB, 0x00338000, 0x800046A3, 0xC69A1823,
    0x58D9599E, 0x47C28080, 0xA9C88000, 0x5FD0C63E, 0x46AD501A, 0x41548000,
    0x5FD0C7C2, 0x4699A02C, 0xC7B58000, 0xD22BC7BF, 0x8000DC49, 0x80004699, 
    0xC7BC7500, 0xA5D95AFF, 0x8000469D, 0xC7BC758E, 0xD2ED5E6D, 0x800046A1, 
    0xC7BE1008, 0x9F9A5E99, 0x8000468C, 0xC7C60C00, 0x69786C1A, 0x468CA000, 
    0x5D008000, 0x694BC7C0, 0xD8EC67D0, 0x80004693, 0xC7C6094A, 0xE3FE5FDB,
    0x80004698, 0xC7C6091A, 0xE38D5F2D, 0x800047C4, 0xC5C489CA, 0x30725F5D, 
    0xE6A447C0, 0xC7C0E5DE, 0x80805F5D, 0x800047C2, 0xC6BD14E3, 0x80805FD0, 
    0x800047C2, 0xC6EF14E5, 0xE77D5FD0, 0x800047C4, 0xC6D9F2F4, 0xB44A5FD0,
    0x80004689, 0xC68DBCFE, 0x80005FD0, 0x80004689, 0xC69C4000, 0x68B06C1A, 
    0x47C4E77D, 0x72F58000, 0x5FD0C6B4, 0x47C4E77D, 0xF2F58000, 0x5FD0C68E,
    0x47C28802, 0x88058000, 0x64B0C65B, 0xE77D6640, 0x800047C4, 0xC61466B7, 
    0x80805FD0, 0x800047C2, 0xC5B5538E, 0x8D5A5FD0, 0x800047C2, 0xC68D8231, 
    0x46405FDF, 0xE6A4480A, 0xC694DCF8, 0x00005FDF
}; // address: 01F03880
/* static */ Event_List stg_apart_w2f_ev_list[33] = {
    {
        /* .flag  = */ 0,
        /* .cond  = */ 536887296,
        /* .rslt0 = */ 1074528672,
        /* .rslt1 = */ 101,
    },
    {
        /* .flag  = */ -2140798976,
        /* .cond  = */ 538312708,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 98304,
    },
    {
        /* .flag  = */ -2140798976,
        /* .cond  = */ 539004932,
        /* .rslt0 = */ 1610612736,
        /* .rslt1 = */ 81920,
    },
    {
        /* .flag  = */ 6684672,
        /* .cond  = */ 539004932,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 81920,
    },
    {
        /* .flag  = */ 7077888,
        /* .cond  = */ 540954628,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 115295,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ -1605619252,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 32881,
    },
    {
        /* .flag  = */ -2140078080,
        /* .cond  = */ 541863936,
        /* .rslt0 = */ 1079525376,
        /* .rslt1 = */ 4195760,
    },
    {
        /* .flag  = */ -2140078080,
        /* .cond  = */ 542654464,
        /* .rslt0 = */ 1078734848,
        /* .rslt1 = */ 4195760,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 541863940,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 16495,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 541863936,
        /* .rslt0 = */ -2147483648,
        /* .rslt1 = */ 4195761,
    },
    {
        /* .flag  = */ 7471104,
        /* .cond  = */ 543444996,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 49266,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 544350208,
        /* .rslt0 = */ -1610612736,
        /* .rslt1 = */ 132539,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 545136640,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8372224,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 545931264,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8372224,
    },
    {
        /* .flag  = */ 96075776,
        /* .cond  = */ 1083617284,
        /* .rslt0 = */ 268435456,
        /* .rslt1 = */ 1466,
    },
    {
        /* .flag  = */ 96010240,
        /* .cond  = */ 1084534788,
        /* .rslt0 = */ 268435456,
        /* .rslt1 = */ 1465,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 548540416,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8355840,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 549326848,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8355840,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ -1597357604,
        /* .rslt0 = */ 805306368,
        /* .rslt1 = */ 65651,
    },
    {
        /* .flag  = */ -2139947008,
        /* .cond  = */ 550125568,
        /* .rslt0 = */ 1087779200,
        /* .rslt1 = */ 16778674,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 550125568,
        /* .rslt0 = */ -2147483648,
        /* .rslt1 = */ 16778675,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 551694336,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8357288,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 552480768,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8373673,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 553271296,
        /* .rslt0 = */ 1090924544,
        /* .rslt1 = */ 4195754,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 554053632,
        /* .rslt0 = */ 1090142208,
        /* .rslt1 = */ 4195754,
    },
    {
        /* .flag  = */ 95944704,
        /* .cond  = */ 1091743748,
        /* .rslt0 = */ 268435456,
        /* .rslt1 = */ 1464,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 555761664,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8373675,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 556548096,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8373676,
    },
    {
        /* .flag  = */ 95223808,
        /* .cond  = */ 1094234116,
        /* .rslt0 = */ 268435456,
        /* .rslt1 = */ 1453,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 558252032,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8373678,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 559034368,
        /* .rslt0 = */ -1879048192,
        /* .rslt1 = */ 8373679,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 559820800,
        /* .rslt0 = */ 1097482624,
        /* .rslt1 = */ 16778676,
    },
    {
        /* .flag  = */ 0,
        /* .cond  = */ 0,
        /* .rslt0 = */ 0,
        /* .rslt1 = */ 0,
    }
}; // address: 01F03A00
/* static */ Item_List stg_apart_w2f_gi_list[7] = {
    {
        /* .posX = */ 21052.99f,
        /* .posZ = */ -19645.0f,
        /* .posY = */ 56640,
        /* .rotY = */ 14564,
        /* .st   = */ 538968723,
    },
    {
        /* .posX = */ 20922.0f,
        /* .posZ = */ -19718.0f,
        /* .posY = */ 56640,
        /* .rotY = */ 15298,
        /* .st   = */ 538968725,
    },
    {
        /* .posX = */ 21003.99f,
        /* .posZ = */ -19674.0f,
        /* .posY = */ 56640,
        /* .rotY = */ 14397,
        /* .st   = */ 538968727,
    },
    {
        /* .posX = */ 20967.99f,
        /* .posZ = */ -19724.0f,
        /* .posY = */ 56640,
        /* .rotY = */ 32768,
        /* .st   = */ 538968729,
    },
    {
        /* .posX = */ 17902.0f,
        /* .posZ = */ -20178.99f,
        /* .posY = */ 57304,
        /* .rotY = */ 32768,
        /* .st   = */ 3221226277,
    },
    {
        /* .posX = */ 18516.5f,
        /* .posZ = */ -96834.01f,
        /* .posY = */ 56444,
        /* .rotY = */ 32768,
        /* .st   = */ 2684355367,
    },
    {
        /* .posX = */ 0.0f,
        /* .posZ = */ 0.0f,
        /* .posY = */ 0,
        /* .rotY = */ 0,
        /* .st   = */ 3758096384,
    }
}; // address: 01F03C10
/* static */ int (*stg_apart_w2f_ev_prog[8])() = { 
    NULL,
    stg_apart_w2f_EvProgReadDearTim,
    stg_apart_w2f_EvProgUseLyneKey,
    stg_apart_w2f_EvProgGetApartStairKey,
    stg_apart_w2f_EvProgUseApartStairKey,
    stg_apart_w2f_EvProgWalletInToilet,
    stg_apart_w2f_EvProgWalletOutToilet,
    stg_apart_w2f_EvProgOpenSafe 
}; // address: 01F03C80
/* static */ Model_List stg_apart_w2f_mdl_list[2] = {
    {
        /* .kind    = */ ITEM_X_KEYNORTH_CHARA_KIND,
        /* .id      = */ 0,
        /* .flagOff = */ 114,
        /* .flagOn  = */ 0,
        /* .pos     = */ {19400.0f, -260.47495f, -98336.04f, 0.0f},
        /* .rot     = */ {-1.570796f, 0.0f, -0.650159f, 0.0f},
    },
    {
        /* .kind    = */ 0,
        /* .id      = */ 0,
        /* .flagOff = */ 0,
        /* .flagOn  = */ 0,
        /* .pos     = */ {0.0f, 0.0f, 0.0f, 1.0f},
        /* .rot     = */ {0.0f, 0.0f, 0.0f, 1.0f},
    }
}; // address: 01F03CA0
/* static */ Enemy_List stg_apart_w2f_en_list[5] = {
    {
        /* .kind      = */ EN_SCU_CHARA_KIND,
        /* .id        = */ 74,
        /* .posX      = */ 100200,
        /* .posZ      = */ -31300,
        /* .posY      = */ 0,
        /* .rotY      = */ 0,
        /* .status    = */ 0,
        /* .condition = */ 0,
    },
    {
        /* .kind      = */ EN_MKN_CHARA_KIND,
        /* .id        = */ 75,
        /* .posX      = */ 100000,
        /* .posZ      = */ -25700,
        /* .posY      = */ 0,
        /* .rotY      = */ 0,
        /* .status    = */ 0,
        /* .condition = */ 3,
    },
    {
        /* .kind      = */ EN_MKN_CHARA_KIND,
        /* .id        = */ 76,
        /* .posX      = */ 100000,
        /* .posZ      = */ -7300,
        /* .posY      = */ 0,
        /* .rotY      = */ 6433,
        /* .status    = */ 0,
        /* .condition = */ 1,
    },
    {
        /* .kind      = */ EN_MKN_CHARA_KIND,
        /* .id        = */ 77,
        /* .posX      = */ 100500,
        /* .posZ      = */ -8300,
        /* .posY      = */ 0,
        /* .rotY      = */ -6433,
        /* .status    = */ 0,
        /* .condition = */ 3,
    },
    {
        /* .kind      = */ 0,
        /* .id        = */ 0,
        /* .posX      = */ 0,
        /* .posZ      = */ 0,
        /* .posY      = */ 0,
        /* .rotY      = */ 0,
        /* .status    = */ 0,
        /* .condition = */ 0,
    }
}; // address: 01F03D00
/* static */ GfwFunc stg_apart_w2f_SpecialDrawFunctions = {
    /* .specDraw      = */ NULL,
    /* .preDraw       = */ NULL,
    /* .postDraw      = */ NULL,
    /* .charaDrawHook = */ stg_apart_w2f_Parallel_Trim,
}; // address: 01F03D70
Stage_Data stage_apart_w2f = {
    /* .evList             = */ stg_apart_w2f_ev_list,
    /* .evPos              = */ stg_apart_w2f_ev_pos,
    /* .evProg             = */ stg_apart_w2f_ev_prog,
    /* .giList             = */ stg_apart_w2f_gi_list,
    /* .mdlList            = */ stg_apart_w2f_mdl_list,
    /* .enList             = */ stg_apart_w2f_en_list,
    /* .stageInit          = */ NULL,
    /* .roomInit           = */ NULL,
    /* .alltimeFunc        = */ stg_apart_w2f_EvAllTimeFunc,
    /* .glbCrd             = */ 9,
    /* .pcModel            = */ 1,
    /* .stgAnimInfo        = */ stg_apart_w2f_pjames_stage_anim,
    /* .bgmControl         = */ NULL,
    /* .gfwFunc            = */ &stg_apart_w2f_SpecialDrawFunctions,
    /* .charaDataClear     = */ NULL,
    /* .soundCallAfterLoad = */ NULL,
    /* .reserve11          = */ 0,
}; // address: 01F03D80

/* == owned by functions == */
/* static */ sceVu0FVECTOR stg_apart_w2f_door_pos_01F03DD0 = { 99584.99f, -500.0f, -12452.445f, 1.0f }; // address: 01F03DD0
sceVu0FVECTOR D_01F03DE0_awy = { 99585.0f, -500.0f, -12452.445f,  0.0f };
sceVu0FVECTOR D_01F03DF0_awy = { 100807.1f, -500.0f, -6053.4854f, 0.0f };
/* static */ short stg_apart_w2f_dirty_anim[] = { 1170, 10096 };
/* static */ DramaDemo_PlayInfo stg_apart_w2f_dirty = {
    /* .demoNo      = */ 17,
    /* .adrDdsTop   = */ MemShare_gp_data_buf,
    /* .adrAnim     = */ stg_apart_w2f_dirty_anim,
    /* .adrMsgTime  = */ NULL,
    /* .msgStart    = */ 0,
    /* .voiceSdNo   = */ 0,
    /* .adrVoice    = */ NULL,
    /* .streamNo    = */ 60042,
    /* .streamStart = */ 44.0f,
    /* .addPosX     = */ 0.0f,
    /* .addPosZ     = */ 0.0f,
}; // address: 01F03E10
/* static */ CharaData_DemoList stg_apart_w2f_chara_data_01F03E40[3] = {
    {
        /* .kind      = */ HHL_JMS_CHARA_KIND,
        /* .model     = */ data_chr_jms_hhl_jms_mdl,
        /* .animation = */ data_demo_kitanai_hhl_jms_anm,
        /* .shadow    = */ NULL,
        /* .cluster   = */ NULL,
    },
    {
        /* .kind      = */ ITEM_I_PURSE_CHARA_KIND,
        /* .model     = */ data_chr_item_i_purse_mdl,
        /* .animation = */ data_demo_kitanai_i_purse_anm,
        /* .shadow    = */ NULL,
        /* .cluster   = */ NULL,
    },
    {0}
}; // address: 01F03E40
/* static */ sceVu0FVECTOR D_01F03E80_awy = { 20878.2f, -410.0f, -19711.13f, 0.0f };

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_LinearTrim);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_Parallel_Trim);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgReadDearTim);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgUseLyneKey);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgGetApartStairKey);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgUseApartStairKey);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgWalletInToilet);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgWalletOutToilet);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgSubWalletMemo);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgOpenSafe);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgSubSafaLockDraw);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvProgSubSafeLockRotate);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_apart_w2f", stg_apart_w2f_EvAllTimeFunc);
