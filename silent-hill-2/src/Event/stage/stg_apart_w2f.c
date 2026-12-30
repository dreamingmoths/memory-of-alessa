#include "sh2_common.h"
#include "SH2_common/mem_share.h"
#include "SH2_common/playing_info.h"
#include "SH2_common/pad.h"
#include "SH2_common/sh_vu0.h"
#include "SH2_common/sh2dt.h"

#include "candles.h"

#include "Chacter/chara_list.h"
#include "Chacter/character.h"
#include "Chacter/sh2_battle_list.h"

#include "Event/event.h"
#include "Event/picture.h"
#include "Event/memo.h"
#include "Event/demoview.h"
#include "Event/chara_data_load.h"

#include "Font/font.h"
#include "Font/dic.h"

#include "data/daily.thu/data_chr_jms.h"
#include "data/daily.thu/data_chr_item.h"
#include "data/daily.thu/data_pic_apt.h"
#include "data/daily.thu/data_demo_kitanai.h"

#include "Chacter_Draw/light_n.h"
#include "GFW/sh2_DrawEnvData.h"
#include "Effect/screen_effect.h"
#include "Multi_thr/filesys/fcread.h"
#include "sound/sh_sound.h"

static float stg_apart_w2f_LinearTrim(float Yen, float Yst, float Xen, float Xst, float Parm);
static void stg_apart_w2f_Parallel_Trim(void* sp, sceVu0FVECTOR ambient);
static int stg_apart_w2f_EvProgReadDearTim(void);
static int stg_apart_w2f_EvProgUseLyneKey(void);
static int stg_apart_w2f_EvProgGetApartStairKey(void);
static int stg_apart_w2f_EvProgUseApartStairKey(void);
static int stg_apart_w2f_EvProgWalletInToilet(void);
static int stg_apart_w2f_EvProgWalletOutToilet(void);
static void stg_apart_w2f_EvProgSubWalletMemo(int x);
static int stg_apart_w2f_EvProgOpenSafe(void);
static void stg_apart_w2f_EvProgSubSafaLockDraw(void);
static void stg_apart_w2f_EvProgSubSafeLockRotate(void);
static void stg_apart_w2f_EvAllTimeFunc(void);

static AnimeInfo stg_apart_w2f_pjames_stage_anim[21] = {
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

static u_int stg_apart_w2f_ev_pos[94] = { 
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
static Event_List stg_apart_w2f_ev_list[33] = {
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
static Item_List stg_apart_w2f_gi_list[7] = {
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
static int (*stg_apart_w2f_ev_prog[8])() = { 
    NULL,
    stg_apart_w2f_EvProgReadDearTim,
    stg_apart_w2f_EvProgUseLyneKey,
    stg_apart_w2f_EvProgGetApartStairKey,
    stg_apart_w2f_EvProgUseApartStairKey,
    stg_apart_w2f_EvProgWalletInToilet,
    stg_apart_w2f_EvProgWalletOutToilet,
    stg_apart_w2f_EvProgOpenSafe 
}; // address: 01F03C80
static Model_List stg_apart_w2f_mdl_list[2] = {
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
static Enemy_List stg_apart_w2f_en_list[5] = {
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
static GfwFunc stg_apart_w2f_SpecialDrawFunctions = {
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

static float stg_apart_w2f_LinearTrim(float Yen /* r29 */, float Yst /* r29 */, float Xen /* r29 */, float Xst /* r29 */, float Parm /* r29 */) {
    return Yst + (((Yen - Yst) * (Parm - Xst)) / (Xen - Xst));
}

static void stg_apart_w2f_Parallel_Trim(void* sp /* r17 */, sceVu0FVECTOR ambient /* r16 */) {
    int i; 
    int* mp = Get_NowMapId(); 
    
    switch (*mp) {
        case 0x90048: {
            float fac;
            SubCharacter* scp = (SubCharacter*) sp;
            sceVu0FVECTOR* lcm = light_work.lcms[0];
            for (i = 0; i < 4; i++) {
                if (lcm[i][0] == 2.0f) break;
            }
    
            if (i == 4) break;
            if (scp->pos.x >= 18000.0f) {
                if (scp->pos.z <= -98500.0f) {
                    fac = stg_apart_w2f_LinearTrim(2.0f, 0.1f, 18000.0f, 22000.0f, scp->pos.x);
                } else {
                    fac = stg_apart_w2f_LinearTrim(2.0f, 0.1f, 18000.0f, 20600.0f, scp->pos.x);
                }
                lcm[i][0] = lcm[i][1] = lcm[i][2] = fac;
            }
        }

        default: {
            SubCharacter* scp = (SubCharacter*) sp; // r2
            float fac; // r29+0x40
            float ftmp; // r20
            if (DramaDemoNumber() == 6) {
                if (scp->pos.z >= 49000.0f) {
                    fac = stg_apart_w2f_LinearTrim(0.2f, 1.0f, 53000.0f, 49000.0f, scp->pos.z);
                    ftmp = ambient[3];
                    sceVu0ScaleVector(ambient, ambient, fac);
                    ambient[3] = ftmp;
                }
            }
        }
    }
}

static int stg_apart_w2f_EvProgReadDearTim(void) {
    static sceVu0FVECTOR door_pos = { 99584.99f, -500.0f, -12452.445f, 1.0f }; // @ 0x01F03DD0
    switch (ev_p_step) {                            /* irregular */
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, TRUE);
            SET_GAME_FLAG(GAME_FLAG_1457);
            SeCallPos(19004, 1.0f, door_pos, 0);
            fontMessageNum(msg_station, 4U);
            EV_PROG_STEP(30);
            break;
        case 30:
            if (fontGetStatus() == -2 || ev_cancel) {
                fontClear();
                if (ev_cancel == 0) {
                    EV_PROG_STEP(31);
                } else {
                    ev_prog_flag_set = 0;
                    EV_PROG_STEP(13);
                }
            }
            break;
        case 31:
            if (EvSubMessage(0)) {
                EV_PROG_STEP(32);
            }
            break;
        case 32:
            if (EvSubMessage(1)) {
                EV_PROG_STEP(13);
            }
            break;
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, 0);
            return TRUE;
    }

    return FALSE;
}

static int stg_apart_w2f_EvProgUseLyneKey(void) {
    // Range: 0x1F02280 -> 0x1F022C8
     return EvSubItemUse0(Sh2Item_LyneHouseKey, 9, 19025, 0, (sceVu0FVECTOR) { 99585.0f, -500.0f, -12452.445f,  0.0f }, 1);
}

static int stg_apart_w2f_EvProgGetApartStairKey(void) {
    return EvSubItemGetAndAnim(Sh2Item_NorthsideStairwayKey, 8);
}

static int stg_apart_w2f_EvProgUseApartStairKey(void) {
     return EvSubItemUse0(Sh2Item_NorthsideStairwayKey, 10, 19025, 0, (sceVu0FVECTOR) { 100807.1f, -500.0f, -6053.4854f, 0.0f }, 1);
}

static int stg_apart_w2f_EvProgWalletInToilet(void) {
    // Range: 0x1F02350 -> 0x1F026D0
    static short stg_apart_w2f_dirty_anim[] = { 1170, 10096 };
    static DramaDemo_PlayInfo stg_apart_w2f_dirty = {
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
    static CharaData_DemoList stg_apart_w2f_chara_data_01F03E40[3] = {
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
   switch (ev_p_step) {                            /* irregular */
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, 1);
            PlayerEventAnimeSet(101);
            FcRead(data_demo_kitanai_kitanai_dds, MemShare_gp_data_buf);
            CharaDataLoadDemo(stg_apart_w2f_chara_data_01F03E40, 1);
            EV_PROG_STEP(30);
            /* fallthrough */
        case 30:
            if (EvSubQuestion(2)) {
                if (fontGetStatus() == 0) {
                    EV_PROG_STEP(2);
                } else {
                    CharaDataLoadCancel(stg_apart_w2f_chara_data_01F03E40);
                    EV_PROG_STEP(13);
                }
            }
           break;
    
        case 2:
            if (fsSync(1, -1) >= 0) {
                CharaDataLoadDemo(stg_apart_w2f_chara_data_01F03E40, 0);
                CharaAdminPlayableDisplay(0);
                SCNowDemoEventSwitch(sh2jms.player, 1);
                EV_PROG_STEP(22);
        case 22:
                DramaDemoMain(&stg_apart_w2f_dirty);
                if (!(demo_frame <= (total_demo_frame - 30.0f))) {
                    ScreenEffectFadeStart(2, 1.0f);
                    if (ScreenEffectFadeCheck()) {
                        EV_PROG_STEP(31);
                    }
                }
                if (shPadTrigger(0, key_config.skip)) {
                    ScreenEffectFadeStart(3, 0.5f);
                    EV_PROG_STEP(31);
                }
            }
            break;
        case 31:
            stg_apart_w2f_EvProgSubWalletMemo(0);
            CharaDataDeleteOne(HHL_JMS_CHARA_KIND);
            CharaDataDeleteOne(ITEM_I_PURSE_CHARA_KIND);
            SCNowDemoEventSwitch(sh2jms.player, 0);
            shCharacterPlayerModelToPlayable();
            CharaAdminPlayableDisplay(1);
            ScreenEffectFadeStart(5, 0.0f);
            EV_PROG_STEP(32);
            /* fallthrough */
        case 32:
            EvSubPictureStart();
            if (fontGetStatus() != -1) {
                fontClear();
                SET_GAME_FLAG(GAME_FLAG_102);
                vcReturnPreAutoCamWork(1);
                ScreenEffectFadeStart(3, 0.0f);
                ScreenEffectFadeStart(4, 0.0f);
                EV_PROG_STEP(13);
            }
            break;
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, 0);
            return 1;
    }

    return 0;
}

static int stg_apart_w2f_EvProgWalletOutToilet(void) {
    switch (ev_p_step) {
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, 1);
            PlayerEventAnimeSet(20001);
            EV_PROG_STEP(27);
            break;
        case 27:
            if (PlayerEventAnimeSuccessFrame()) {
                shCharacterAnimePause(sh2jms.player);
                EV_PROG_STEP(10);
            }
            break;
        case 10:
            stg_apart_w2f_EvProgSubWalletMemo(1);
            EV_PROG_STEP(16);
            /* fallthrough */
        case 16:
            if ((fontGetStatus() == -2) || (ev_cancel)) {
                fontClear();
                shCharacterAnimeRestart(sh2jms.player);
                EV_PROG_STEP(28);
            }
            break;
        case 28:
            if ((shCharacterAnimeIsEnd(sh2jms.player)) || (ev_cancel)) {
                EV_PROG_STEP(13);
            }
            break;
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, 0);
            return 1;
    }    
    return 0;
}

#line 330
static void stg_apart_w2f_EvProgSubWalletMemo(int x) {
    u_char c_work[4]; // r29+0x3C
    int work; // r4
    int i; // r16

    switch (playing.riddle_level) {
        case SH2_RIDDLE_LEVEL_EASY:
           for (i = 0; i < 4; i++) {
                if (i == 0) work = game_flag.safe[0] + 1;
                else if (i == 2) work = ((game_flag.safe[i] - game_flag.safe[i - 1]) + 20) % 20;
                
                else work = ((game_flag.safe[i - 1] - game_flag.safe[i]) + 20) % 20;

                c_work[0] = (work / 10) + 48;
                c_work[1] = (work % 10) + 48;
                c_work[2] = 0;
                fontSetMes(i, dicSetStr(c_work));
            }
            break;

        case SH2_RIDDLE_LEVEL_NORMAL:
            for (i = 0; i < 4; i++) {
                c_work[0] = ((game_flag.safe[i] + 1) / 10) + 48;
                c_work[1] = ((game_flag.safe[i] + 1) % 10) + 48;
                c_work[2] = 0;
                fontSetMes(i, dicSetStr(c_work));
            }
            break;

        case SH2_RIDDLE_LEVEL_HARD:
            for (i = 0; i < 4; i++) {
                if (game_flag.safe[i] + 1 >= 20) {
                    c_work[0] = 88;
                    c_work[1] = 88;
                    c_work[2] = 0;
                } else if (game_flag.safe[i] + 1 >= 10) {
                    if (i & 1) {
                        c_work[0] = 88;
                        c_work[1] = ((game_flag.safe[i] + 1) % 10) + 48;
                        c_work[2] = 0;
                    } else {
                        c_work[0] = 86;
                        c_work[1] = 86;
                        c_work[2] = ((game_flag.safe[i] + 1) % 10) + 48;
                        c_work[3] = 0;
                    }
                } else {
                    c_work[0] = game_flag.safe[i] + 49;
                    c_work[1] = 0;
                }
                fontSetMes(i, dicSetStr(c_work));
            }
            break;

        default:
            for (i = 0; i < 4; i++) {
                if (game_flag.safe[i] + 1 >= 10) {
                    c_work[0] = game_flag.safe[i] + 88;
                    c_work[2] = 0;
                } else {
                    c_work[0] = game_flag.safe[i] + 49;
                    c_work[1] = 0;
                }
                fontSetMes(i, dicSetStr(c_work));
            }
            break;
    }

    if (x) fontMessageNum(msg_buffer, 4);
    else fontMessageNum(msg_buffer, 3);
}

static int stg_apart_w2f_EvProgOpenSafe(void) {
    switch (ev_p_step) {
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, 1);
            PlayerEventAnimeSet(101);
            EV_PROG_STEP(2);
            /* fallthrough */
        case 2:
            if (EvSubFileLoadAndFadeOut(0, data_pic_apt_p_safe_close_tex, data_pic_apt_p_safe_close2_tex)) {
                ScreenEffectFadeStart(4, 0.0f);
                ev_timer = 0.0f;
                EV_PROG_STEP(3);
            case 3:
                EvSubPictureStart();
                EvSubPictureDisplayOnly();
                stg_apart_w2f_EvProgSubSafaLockDraw();
                EvSubPictureEnd();
                if (ScreenEffectFadeCheck()) {
                    EV_PROG_STEP(8);
                }
            }
            break;
            
        case 8:
            stg_apart_w2f_EvProgSubSafeLockRotate();
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            stg_apart_w2f_EvProgSubSafaLockDraw();
            EvSubPictureEnd();
            if (GET_GAME_FLAG(GAME_FLAG_108)) {
                ev_timer += shGetDT();
                if (ev_timer > 0.2f) {
                    ScreenEffectFadeStart(1, 0.0f);
                    EV_PROG_STEP(4);
                }
            } else if (shPadTrigger(0, key_config.cancel)) {
                ScreenEffectFadeStart(1, 0.0f);
                EV_PROG_STEP(4);
            }
            break;
        case 4:
            if (ScreenEffectFadeCheck()) {
                EV_PROG_STEP(13);
            }
            break;
        case 13:
            if (GET_GAME_FLAG(GAME_FLAG_108)) {
                SeCallPos(16008, 1.0f, (sceVu0FVECTOR) { 20878.2f, -410.0f, -19711.13f, 0.0f }, 0);
            }
            SCNowPlayableEventSwitch(sh2jms.player, 0);
            ScreenEffectFadeStart(4, 0.0f);
            return 1;
    }

    return 0;
}

CANDLE(stg_apart_w2f_EvProgSubSafaLockDraw, CANDLE_TYPE_GPR, *);

#line 472
static void stg_apart_w2f_EvProgSubSafaLockDraw(void) {
    PicDraw_Data pic; // r29+0x20
    float cosrot; // r29+0x90
    float sinrot; // r20
    float pos[4][2]; // r29+0x70
    float rot; // r21
    int lock; // r6
    int i; // r7

    PictureLoadImage((sh2gfw_AREA_HEAD* ) layer_adr, 2, -1, -1);

    shQzero(&pic, sizeof(pic));

    picture_set_ap(&pic, layer_adr);

    picture_set_alpha(&pic, 128);

    lock = 0;
    for (i = 0; i < 5; i++) {
        if (GET_GAME_FLAG(SAFE_PUZZLE_FLAG(i))) {
            lock += 1 << i;
        }
    }
    
    rot = ((lock + 1) * 2.0 * PI) / 20.0;
    
    sinrot = shSinF(-rot);
    cosrot = shCosF(-rot);

    pos[0][0] = (cosrot * -80.0f  - sinrot * -64.0f) * 0.8f;
    pos[0][1] = (sinrot * -80.0f  + cosrot * -64.0f);
    pos[1][0] = (cosrot *  80.0f  - sinrot * -64.0f) * 0.8f;
    pos[1][1] = (sinrot *  80.0f  + cosrot * -64.0f);
    pos[2][0] = (cosrot * -80.0f  - sinrot *  64.0f) * 0.8f;
    pos[2][1] = (sinrot * -80.0f  + cosrot *  64.0f);
    pos[3][0] = (cosrot *  80.0f  - sinrot *  64.0f) * 0.8f;
    pos[3][1] = (sinrot *  80.0f  + cosrot *  64.0f);

    pic.x0 = shVu0FloatToInt(pos[0][0] - 14.5f);
    pic.y0 = shVu0FloatToInt(pos[0][1] - 4.75f);
    pic.x1 = shVu0FloatToInt(pos[1][0] - 14.5f);
    pic.y1 = shVu0FloatToInt(pos[1][1] - 4.75f);
    pic.status |= (1 << 1);

    pic.x2 = shVu0FloatToInt(pos[2][0] - 14.5f);
    pic.y2 = shVu0FloatToInt(pos[2][1] - 4.75f);
    pic.x3 = shVu0FloatToInt(pos[3][0] - 14.5f);
    pic.y3 = shVu0FloatToInt(pos[3][1] - 4.75f);
    pic.status |= (1 << 7);
    
    pic.us0 = 0;
    pic.vt0 = 0;
    pic.us1 = 127 * 16;
    pic.vt1 = 127 * 16;
    pic.status |= (1 << 2);
    pic.otp = 3;
    PictureDraw(&pic);
}

#line 523
static void stg_apart_w2f_EvProgSubSafeLockRotate(void) {
    int lock; // r16
    int i; // r3

    if (GET_GAME_FLAG(GAME_FLAG_108)) return;

    lock = 0;
    for (i = 0; i < 5; i++) {
        if (GET_GAME_FLAG(SAFE_PUZZLE_FLAG(i)))
            lock += 1 << i;
    }
    
    if (shPadRepeat(0, PAD_KEY_DPAD_RIGHT | PAD_KEY_DPAD_UP)) {
        SeCall(16007, 1.0f, 0);
        if (--lock < 0)
            lock = 19;

        if (game_flag.rotate[2] >= 0) {
            if (lock == game_flag.safe[3])
                SET_GAME_FLAG(GAME_FLAG_108);
        } else if (game_flag.rotate[1] >= 0) {
            for (i = 0; i < 4; i++)
                game_flag.rotate[i] = -1;
        } else if (game_flag.rotate[0] >= 0) {
            if (lock == game_flag.safe[1])
                game_flag.rotate[1] = lock;
        } else if (lock == game_flag.safe[0])
            game_flag.rotate[0] = lock;
    } else if (shPadRepeat(0, PAD_KEY_DPAD_LEFT | PAD_KEY_DPAD_DOWN)) {
        SeCall(16007, 1.0f, 0);
        if (++lock >= 20)
            lock = 0;
        if (game_flag.rotate[2] >= 0) {
            for (i = 0; i < 4; i++)
                game_flag.rotate[i] = -1;
        } else if (game_flag.rotate[1] >= 0) {
            if (lock == game_flag.safe[2])
                game_flag.rotate[2] = lock;
        } else if (game_flag.rotate[0] >= 0) {
            for (i = 0; i < 4; i++)
                game_flag.rotate[i] = -1;
        } else if (lock == game_flag.safe[0]) {
            game_flag.rotate[0] = lock;
        }
    }

    for (i = 0; i < 5; i++) {
        if (lock & (1 << i)) {
            SET_GAME_FLAG(SAFE_PUZZLE_FLAG(i));
        } else {
            UNSET_GAME_FLAG(SAFE_PUZZLE_FLAG(i));
        }
    }
}

static void stg_apart_w2f_EvAllTimeFunc(void) {
    int disp_ctrl_list[5]; // r29+0x10
    int room; // r2

    disp_ctrl_list[0] = 0;
    room = RoomNameJms();

    if (room == 0x27) {
        EvDispControlModelEntry(disp_ctrl_list, 65, -1);
        if (GET_GAME_FLAG(GAME_FLAG_102)) {
            EvDispControlModelEntry(disp_ctrl_list, 65, 0);
        }
        if (GET_GAME_FLAG(GAME_FLAG_108)) {
            EvDispControlModelEntry(disp_ctrl_list, 67, 0);
        } else {
            EvDispControlModelEntry(disp_ctrl_list, 67, 1);
        }
    }

    EvDispControlModelExec(disp_ctrl_list);
}
