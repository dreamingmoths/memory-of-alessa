#include "sh2_common.h"
#include "SH2_common/sh2dt.h"
#include "SH2_common/sh_vu0.h"

#include "vec.h"

#include "Chacter/sh2_battle_list.h"
#include "Chacter/bg_obj_stay.h"
#include "Chacter/chara_list.h"
#include "Chacter/m3_edb.h"
#include "Chacter/m3_sc.h"

#include "Enemy/en_common.h"
#include "Enemy/en_edb.h"

#include "Font/fj_man.h"
#include "MC/savedata.h"
#include "Effect/ef_cartridge.h"

#pragma mpwc_relax  on
#pragma fast_fptosi on

#define FRAME_SIZE 2400
#define ANIM_FRAME(_f) ((_f) * FRAME_SIZE)

#define ENEMY_EDB_MODE_DUMMY0     0
#define ENEMY_EDB_MODE_AUTOMATIC  1
#define ENEMY_EDB_MODE_DUMMY2     2
#define ENEMY_EDB_MODE_GOPLAYABLE 3
#define ENEMY_EDB_MODE_DUMMY4     4

#define ENEMY_EDB_STATE_APPROACH  0
#define ENEMY_EDB_STATE_AWAY      1
#define ENEMY_EDB_STATE_HIDDEN    2
#define ENEMY_EDB_STATE_ESCAPE    3
#define ENEMY_EDB_STATE_SEARCH    4
#define ENEMY_EDB_STATE_SHOOT     5
#define ENEMY_EDB_STATE_PUNCH     6
#define ENEMY_EDB_STATE_DAMAGE    7
#define ENEMY_EDB_STATE_ESCAPE2   8
#define ENEMY_EDB_STATE_DEAD      9

static void enEDBCtrlAutomatic(EnLOCAL_DATA* dp);
static void enEDBCtrlGoPlayable(EnLOCAL_DATA* dp);
static void enEDBCtrlHand();
static void enEDBCtrlApproach(EnLOCAL_DATA* dp);
static void enEDBCtrlAway(EnLOCAL_DATA* dp);
static void enEDBCtrlHidden(EnLOCAL_DATA* dp);
static void enEDBCtrlEscape(EnLOCAL_DATA* dp);
static void enEDBCtrlSearch(EnLOCAL_DATA* dp);
static void enEDBCtrlShoot(EnLOCAL_DATA* dp);
static void enEDBCtrlPunch(EnLOCAL_DATA* dp);
static void enEDBCtrlDamage(EnLOCAL_DATA* dp);
static void enEDBCtrlEscape2(EnLOCAL_DATA* dp);
static void enEDBCtrlDead(EnLOCAL_DATA* dp);
static int enEDBCheckArriveCorner(EnLOCAL_DATA* dp);
static int enEDBGetNearMeat(EnLOCAL_DATA* dp);
static void enEDBClearMark(EnLOCAL_DATA* dp);
static void enEDBSetMark(EnLOCAL_DATA* dp, int mark);
static int enEDBCheckMark(EnLOCAL_DATA* dp, int mark);
static int enEDBGetDamageMotion(EnLOCAL_DATA* dp);
static int enEDBSetDamage(EnLOCAL_DATA* dp);
static int enEDBCanSeePlayer(EnLOCAL_DATA* dp, float angle);
static void enEDBAnimeSet(EnLOCAL_DATA* dp, int anim);
static void enEDBAnimeReset(EnLOCAL_DATA* dp, int anim);
static void enEDBAnimeExec(EnLOCAL_DATA* dp);
static void enEDBSetCartridge(EnLOCAL_DATA* dp);
static void enEDBAutoRecovery(EnLOCAL_DATA* dp);
static float enEDBGetSpeed(EnLOCAL_DATA* dp);
static float enEDBGetWalkSpeed(EnLOCAL_DATA* dp);
static float enEDBGetRunSpeed(EnLOCAL_DATA* dp);
static float enEDBGetHoldSpeed(EnLOCAL_DATA* dp);
static float enEDBGetAimingSpeed();
static int enEDBGetDefAfford();
static int enEDBGetPunchLimit();
static void enEDBAddAfford(EnLOCAL_DATA* dp);

static sceVu0FVECTOR door_pos = { 100000.0f, 0.0f, -99100.0f, 0.0f };
static sceVu0FVECTOR room_corner[6] = {
    { 142500.0f, 0.0f, -103750.0f, 0.0f },
    { 142500.0f, 0.0f, -96250.0f,  0.0f },
    { 138250.0f, 0.0f, -103750.0f, 0.0f },
    { 138250.0f, 0.0f, -97500.0f,  0.0f },
    { 139500.0f, 0.0f, -96250.0f,  0.0f },
    { 142500.0f, 0.0f, -97000.0f,  0.0f },
};
static shStayObjectSettingData nik_pos_data[11] = {
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 0,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ 0.378405f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 138900.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -97760.61f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 1,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ 0.442f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 140200.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -97561.61f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 2,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -0.534405f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 141500.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -96916.05f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 3,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -0.389594f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 138900.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -98986.56f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 4,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -0.534405f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 141500.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -98202.31f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 5,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -0.389594f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 138900.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -100236.04f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 6,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -1.073996f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 140200.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -99800.35f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 7,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ 0.80919f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 141500.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -101270.47f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 8,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -0.357592f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 138900.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -102965.664f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 9,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ -0.0404f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 140200.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -102423.51f,
            /* .w = */ 1.0f,
        },
    },
    {
        /* .charaId  = */ ITEM_B_NIK_CHARA_KIND,
        /* .bgNameId = */ 0,
        /* .index    = */ 10,
        /* .scale    = */ {
            /* .x = */ 1.0f,
            /* .y = */ 1.0f,
            /* .z = */ 1.0f,
            /* .w = */ 0.0f,
        },
        /* .rot      = */ {
            /* .x = */ 0.0f,
            /* .y = */ 1.325595f,
            /* .z = */ 0.0f,
            /* .w = */ 1.0f,
        },
        /* .trans    = */ {
            /* .x = */ 141500.0f,
            /* .y = */ -2000.0f,
            /* .z = */ -102587.93f,
            /* .w = */ 1.0f,
        },
    }
};

static EnANIME_DATA EnEDBAnime[22] = {
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_01),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_01),
        /* .loop  = */ TRUE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_02),
        /* .loop  = */ TRUE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_03),
        /* .loop  = */ TRUE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_04),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_05),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_06),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_07),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_08),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_09),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_10),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_11),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_12),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_13),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_14),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_15),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_16),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_17),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_18),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_19),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_20),
        /* .loop  = */ FALSE,
    },
    {
        /* .anime = */ EDB_PLAY_ANIM(EnEDBAnim_21),
        /* .loop  = */ FALSE,
    }
};

#line 195
void enEDBInitData(EnLOCAL_DATA* dp) {
    float vitarity1[5] = { 
        500.0f,
        1800.0f,
        2500.0f,
        4000.0f,
        5000.0f
    };
    float vitarity2[5] = {
        2000.0f,
        4000.0f,
        5000.0f,
        7000.0f,
        10000.0f
    };
    float endurance[5] = { 
        200.0f,
        300.0f,
        350.0f,
        500.0f,
        600.0f
    };
    int mode = enGetMode(); 
    float hp;
    
    ENEMY_MLV(ENEMY_EDB_MODE_AUTOMATIC);
    enSetBattleTarget(dp, 1);
    dp->edb.bullet = 6;

    switch(dp->scp->en_first_status) {
        case 6:
            ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
            dp->type = 1;
            hp = vitarity2[mode];
            dp->flag |= (1 << 8);
            
            
            
            break;
        default:
            ENEMY_STEP(ENEMY_EDB_STATE_APPROACH);
            dp->type = 0;
            dp->edb.bullet--;
            hp = vitarity1[mode];
    }
        
    enSetHP(dp, hp, endurance[mode]);
    
    enSetSize(dp, 200.0f, 850.0f, 750.0f, 750.0f);
    dp->weight = 3;
    
    enEDBClearMark(dp);
    dp->edb.afford = enEDBGetDefAfford();
    dp->edb.speed = 1.0f;
    enEDBAnimeSet(dp, EnEDBAnim_01);
    dp->flag |= (1 << 10);
}

#line 257
void enEDBCtrlMain(EnLOCAL_DATA* dp) {
    void (*enCtrlEDBFunc[6])(EnLOCAL_DATA*) = {
        enDummyCtrl,
        enEDBCtrlAutomatic,
        enDummyCtrl,
        enEDBCtrlGoPlayable,
        enDummyCtrl,
    };

    
    enCtrlEDBFunc[dp->mlv](dp);
}

#line 272
static void enEDBCtrlAutomatic(EnLOCAL_DATA* dp) {
    void (*enCtrlEDBSubFunc[10])(EnLOCAL_DATA*) = {
        enEDBCtrlApproach,
        enEDBCtrlAway,
        enEDBCtrlHidden,
        enEDBCtrlEscape,
        enEDBCtrlSearch,
        enEDBCtrlShoot,
        enEDBCtrlPunch,
        enEDBCtrlDamage,
        enEDBCtrlEscape2,
        enEDBCtrlDead
    };
    
    enSetBattleTarget(dp, 1);

    enCtrlEDBSubFunc[dp->slv](dp);
    
    
    if ((dp->edb.speed += 0.5 * shGetDT()) > 1.0f) dp->edb.speed = 1.0f;
    
    enEDBAnimeExec(dp);
    
    enMoveExec(dp);














}

#line 314
static void enEDBCtrlGoPlayable(EnLOCAL_DATA* dp) {
    ENEMY_MLV(ENEMY_EDB_MODE_AUTOMATIC);
    ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
}

#line 451
static void enEDBCtrlHand() {

}

#line 457
static void enEDBCtrlApproach(EnLOCAL_DATA* dp) {
    int t; int c;
    if (enCheckDamage(dp)) {
        if (enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
    }
    t = enEDBCanSeePlayer(dp, dp->path.angle);
    c = enCheckPlayerCondition(dp);
    if ((t == 2) && (!(c & 1) || (c & 3) == 3) && enCheckPlayerWeapon()) {
    
        ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
        return;
    }
    if (dp->p_dist < 1000.0f) {
        ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
        return;
    }
    if (dp->sslv == 0) {
        enInitPath(&dp->path, dp->scp->rot.y);
        enEDBAnimeSet(dp, EnEDBAnim_02);
        ENEMY_NEXT_SUB_STEP();
    }
    enMoveAngleToPlayer(dp, TO_RAD(3));
    shSinCosV_Scale(dp->vec, dp->scp->rot.y, enEDBGetWalkSpeed(dp));
    enEDBAutoRecovery(dp);
}

#line 488
static void enEDBCtrlAway(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec; float d1; float d2; sceVu0FVECTOR vec2; int dir;
    if (enCheckDamage(dp)) {
        if (enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
        if ((dp->p_dist > 750.0f) && (enGetMode() >= SH2_BATTLE_LEVEL_HARD)) {
            ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            enEDBAnimeSet(dp, EnEDBAnim_02);
            enInitPath(&dp->path, dp->scp->rot.y);
            enSetTimer(dp, 120);
            ENEMY_NEXT_SUB_STEP();
        case 1:
            shSinCosV_Scale(vec, enGetPlayerDirection(dp), 1000.0f);
            shSubVector(vec, ENEMY_POS(), vec);
            enReduceTimer(dp);
            if (enSetPath(dp, vec, ENEMY_POS()) && (dp->timer <= 0)) {
                if (dp->p_dist > 600.0f) {
                    if (enCheckPlayerWeapon() || dp->p_dist > 1500.0f) {
                        if (enCalcAngleDifference(dp->scp->rot.y, enGetPlayerDirection(dp)) < TO_RAD(80)) {
                            
                            ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                        } else {
                            dp->path.dist = 0.0f;
                        }
                    } else {
                        ENEMY_STEP(ENEMY_EDB_STATE_APPROACH);
                    }
                } else {
                    if (enGetPlayerWeapon() != WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
                        ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                    }
                }
            }
            if (dp->path.dist < 500.0f) {
                
                
                
                shSinCosV_Scale(vec2, dp->scp->rot.y - TO_RAD(90), 400.0f);
                shAddVector(vec, ENEMY_POS(), vec2);
                d1 = enCheckPath(dp, vec, ENEMY_POS());
                shSubVector(vec, ENEMY_POS(), vec2);
                d2 = enCheckPath(dp, vec, ENEMY_POS());
                if (d1 < 0.0f) {
                    if (d2 < d1) {
                        dir = 0;
                    } else {
                        dir = 1;
                    }
                } else {
                    if ((d2 < 0.0f )|| (d2 > d1)) {
                        dir = 0;
                    } else {
                        dir = 1;
                    }
                } 
                enEDBAnimeReset(dp, dir + 4);
                ENEMY_SUB_STEP(2);
            } else {
                
                enMoveAngle(&dp->path, TO_RAD(3));
                shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enEDBGetWalkSpeed(dp));
            }
            break;
        case 2:
            if (dp->anim_n == -1) {
                shSinCosV_Scale(vec, dp->scp->rot.y, 500.0f);
                if (enCheckPath(dp, vec, ENEMY_POS()) < 0.0f) {
                    enEDBAnimeSet(dp, EnEDBAnim_02);
                    enInitPath(&dp->path, dp->scp->rot.y);
                    ENEMY_SUB_STEP(1);
                } else {
                    ENEMY_STEP(ENEMY_EDB_STATE_APPROACH);
                }
            }
        break;
    }
    enEDBAutoRecovery(dp);
}

#line 576
static void enEDBCtrlHidden(EnLOCAL_DATA* dp) {
    float a; float* npos;
    if (enCheckDamage(dp)) {
        if (enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            enEDBAnimeSet(dp, EnEDBAnim_03);
            if (enEDBGetNearMeat(dp) == -1) {
                ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE);
                break;
            }
            enSetTimer(dp, 60);
            ENEMY_NEXT_SUB_STEP();
        case 1:
            if (dp->p_dist < 1000.0f) {
                ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                break;
            }
            if (shVectorDistXz(ENEMY_POS(), dp->edb.target) < 150.0f) {
                ENEMY_SUB_STEP(3);
                break;
            }
            enSetPath(dp, dp->edb.target, ENEMY_POS());
            if (enReduceTimer(dp) <= 0) {
                a = shAngleRegulate(dp->path.markangle - dp->scp->rot.y);
                if (a > TO_RAD(50)) {
                    enEDBAnimeSet(dp, EnEDBAnim_04);
                    ENEMY_SUB_STEP(2);
                    break;
                } else if (a < -TO_RAD(50)) {
                    enEDBAnimeSet(dp, EnEDBAnim_05);
                    ENEMY_SUB_STEP(2);
                    break;
                }
                
            }enMoveAngle(&dp->path, TO_RAD(3));
            shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enEDBGetRunSpeed(dp));
            
            break;
        case 2:
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
                enEDBAnimeSet(dp, EnEDBAnim_03);
                enInitPath(&dp->path, dp->scp->rot.y);
                enSetTimer(dp, 60);
                ENEMY_SUB_STEP(1);
            } break;
        
        
        case 3:        
            enEDBAddAfford(dp);
            if (dp->edb.bullet == 0) {
                enEDBAnimeSet(dp, EnEDBAnim_09);
                ENEMY_SUB_STEP(4);
            } else {
                enEDBAnimeSet(dp, EnEDBAnim_01);
                enSetTimer(dp, 60 * 10);
                ENEMY_SUB_STEP(5);
            }
            break;
        case 4:       
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
                if (dp->edb.bullet == 0) {
                    enEDBAnimeSet(dp, EnEDBAnim_09);
                    ENEMY_SUB_STEP(4);
                } else {
                    enEDBAnimeSet(dp, EnEDBAnim_01);
                    enSetTimer(dp, 60 * 10);
                    ENEMY_SUB_STEP(5);
                }
            }
            break;
        case 5:
            enEDBGetSpeed(dp);
            if (enReduceTimer(dp) <= 0) {
                if (enEDBGetNearMeat(dp) == -1) {
                    ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
                } else {
                    enEDBAnimeSet(dp, EnEDBAnim_03);
                    enSetTimer(dp, 60);
                    ENEMY_SUB_STEP(1);
                }
            } else {
    
                switch (enEDBCanSeePlayer(dp, dp->scp->rot.y)) {
                    case 3:
                        ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                        break;
                    case 2:
                        ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                        break;
                    case 0:
                        if (dp->p_dist < 1500.0f) {
                            if (enEDBGetNearMeat(dp) == -1) {
                                ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE);
                            } else {
                                enEDBAnimeSet(dp, EnEDBAnim_03);
                                enSetTimer(dp, 60);
                                ENEMY_SUB_STEP(1);
                            }
                        } else if ((enCheckPlayerCondition(dp) & 3) == 3 && enCheckPath(dp, enGetPlayerPos(dp), ENEMY_POS()) < 0) {
    
                             ENEMY_SUB_STEP(0);
                        } else {
                            npos = &nik_pos_data[dp->edb.mark[dp->edb.mark_n] - 6].trans;
                            
                            a = enCalcAngleDifference(enCalcDirection(ENEMY_POS(), npos), enCalcDirection(enGetPlayerPos(dp), npos));
    
                            if (a < TO_RAD(120)) {
                                ENEMY_SUB_STEP(0);
                            }
                        }
                        break;
                    case 1:
                        dp->path.markangle = enGetPlayerDirection(dp);
                        dp->path.angle = dp->scp->rot.y;
                        enMoveAngle(&dp->path, TO_RAD(3));
                        dp->scp->rot.y = dp->path.angle;
                        break;
                }
            }
    }
    enEDBAutoRecovery(dp);
}

#line 708
static void enEDBCtrlEscape(EnLOCAL_DATA* dp) {
    int t; float a; sceVu0FVECTOR vec;
    
    
    if (enCheckDamage(dp)) {
        if (enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            a = shAngleRegulate(enGetPlayerDirection(dp) - dp->scp->rot.y);
            if (a >= TO_RAD(0) && a < TO_RAD(90)) {
                enEDBAnimeSet(dp, EnEDBAnim_05);
                ENEMY_SUB_STEP(1);
                break;
            }
            if (a <= TO_RAD(0) && a > -TO_RAD(90)) {
                enEDBAnimeSet(dp, EnEDBAnim_04);
                ENEMY_SUB_STEP(1);
                break;
            }

            enEDBAnimeSet(dp, EnEDBAnim_03);
            enInitPath(&dp->path, dp->scp->rot.y);
            dp->edb.ccount = 0;
            enSetTimer(dp, 60);
            ENEMY_SUB_STEP(2);
            break;

            case 1: 
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
                enEDBAnimeSet(dp, EnEDBAnim_03);
                enInitPath(&dp->path, dp->scp->rot.y);
                dp->edb.ccount = 0;
                enSetTimer(dp, 60);
                ENEMY_SUB_STEP(2);
            }
            break;
        case 2:
            if ((t = enEDBCheckArriveCorner(dp)) != -1 && !enEDBCheckMark(dp, t)) {
                
                
                enEDBSetMark(dp, t);
                enEDBAddAfford(dp);
                if (dp->edb.bullet == 0) {
                    enEDBAnimeSet(dp, EnEDBAnim_09);
                    ENEMY_SUB_STEP(3);
                } else {
                    ENEMY_SUB_STEP(4);
                }
                break;
            }  
            shSinCosV_Scale(vec, dp->scp->rot.y, 1000.0f);
            shAddVector(vec, ENEMY_POS(), vec);
            if (enSetPath(dp, vec, ENEMY_POS())) {
                if (((++dp->timer) > 10) && (dp->path.dist < 500.0f)) {
                    
                    if (shFloatAbs(dp->scp->rot.y) < TO_RAD(90)) {
                        enEDBAnimeSet(dp, EnEDBAnim_05);
                    } else {
                        enEDBAnimeSet(dp, EnEDBAnim_04);
                    }
                    ENEMY_SUB_STEP(1);
                    break;
                }    
                dp->path.timer = 0;
            } else {
                dp->edb.ccount = 0;
            }
            if (dp->p_dist < 1000.0f) {
                if (enReduceTimer(dp) <= 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                    break;
                }
            } else {
                enSetTimer(dp, 60);
            }
            
            enMoveAngle(&dp->path, TO_RAD(3));
            shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enEDBGetRunSpeed(dp));
            
            if (enEDBCanSeePlayer(dp, dp->scp->rot.y) >= 2) {
                ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
            }
            break;
        case 3:
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 4:
            enEDBGetSpeed(dp);
            if (enGetMode() <= SH2_BATTLE_LEVEL_EASY) {
                ENEMY_STEP(ENEMY_EDB_STATE_HIDDEN);
                break;
            }
            a = shAngleRegulate(enGetPlayerDirection(dp) - dp->scp->rot.y);
            if (a > 0) {
                enEDBAnimeSet(dp, EnEDBAnim_04);   
            } else {
                enEDBAnimeSet(dp, EnEDBAnim_05); 
            }
            dp->edb.turn = 0;
            ENEMY_NEXT_SUB_STEP();
            break;
        case 5:
            enEDBGetSpeed(dp);
            if (dp->anim_n != -1) break;
            if ((enCheckPlayerCondition(dp) & 7) == 3) {
                ENEMY_SUB_STEP(0);
                break;
            } else if (++dp->edb.turn < 3) {
                a = shAngleRegulate(enGetPlayerDirection(dp) - dp->scp->rot.y);
                if (a > TO_RAD(50)) {
                    enEDBAnimeReset(dp, 4); 
                    break;
                } else if (a < -TO_RAD(50)) {
                    enEDBAnimeReset(dp, 5);
                    break;
                }
            }
            enEDBAnimeSet(dp, 6);
            enInitPath(&dp->path, dp->scp->rot.y);
            enSetTimer(dp, (60 * 3) + (enGetMode() * 60));
            ENEMY_NEXT_SUB_STEP();
            
            break;
        case 6:
            enEDBGetHoldSpeed(dp);
            t = enEDBCanSeePlayer(dp, dp->scp->rot.y);
            if (t == 3) {
                ENEMY_STEP(6);
                break;
            }
            if ((enReduceTimer(dp) <= 0) || (dp->p_dist < 1500.0f)) {
                
                dp->edb.afford = enEDBGetDefAfford();
                if (t > 0) {
                    ENEMY_STEP(6);
                    break;
                }
                ENEMY_STEP(4);
                break;
            } 
            if (dp->anim_n == -1 && (t >= 2 || (enCheckPlayerCondition(dp) & 3) == 3)) {
                
                ENEMY_STEP(5);
                break;
            }

            dp->path.markangle = enGetPlayerDirection(dp);
            enMoveAngle(&dp->path, enEDBGetAimingSpeed());
            dp->scp->rot.y = dp->path.angle;
            break;
    }
    enEDBAutoRecovery(dp);
}

#line 870
static void enEDBCtrlSearch(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec;
    if (enCheckDamage(dp)){
        if( enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
    }
    if (dp->sslv == 0) {
        enEDBAnimeSet(dp, EnEDBAnim_02);
        enInitPath(&dp->path, dp->scp->rot.y);
        enEDBClearMark(dp);
        dp->edb.rot = dp->edb.arot = 0.0f;
        ENEMY_NEXT_SUB_STEP();
    }
    dp->edb.arot = 0.9f * (dp->edb.arot + shSway1f(TO_RAD(-1), 0.02f) - 0.0001f * dp->edb.rot);
    
    dp->edb.rot += dp->edb.arot;
    switch (enEDBCanSeePlayer(dp, dp->scp->rot.y)) {
        case 3:
            ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
            return;
        case 2:
            ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
            return;
        case 1:
            if (dp->edb.pcount < enEDBGetPunchLimit()) {
                ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                return;
            }
            break;
        default:
            if (shRandF() < 0.001f) {
                ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                return;
            }
            if (dp->p_dist < 1500.0f) {
                ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                return;
            }
    }
    
    shSinCosV_Scale(vec, dp->scp->rot.y + dp->edb.rot, 1000.0f);
    shAddVector(vec, ENEMY_POS(), vec);
    if (enSetPath(dp, vec, ENEMY_POS())) {
        dp->path.timer = 0;
        dp->edb.rot = dp->edb.arot = 0;
    }
    
    enMoveAngle(&dp->path, TO_RAD(3));
    shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, 1000.0f);
    enEDBAutoRecovery(dp);
}

#line 926
static void enEDBCtrlShoot(EnLOCAL_DATA* dp) {
    int t; float d;
    if (enCheckDamage(dp)) {
        if (enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            if (dp->edb.bullet == 0) {
                enEDBAnimeSet(dp, 9);
                ENEMY_SUB_STEP(5);
                break;
            }
            if (!enCheckIntoScreen(dp)) {
                enEDBAnimeSet(dp, 1);
                enSetTimer(dp, 150);
                ENEMY_SUB_STEP(6);
                break;
            }
            if (enCalcAngleDifference(dp->scp->rot.y, enGetPlayerDirection(dp)) > TO_RAD(90) && dp->type == 1) {
            
                ENEMY_STEP(4);
                break;
            }
                
            ENEMY_NEXT_SUB_STEP();
            
        case 1:
            d = shAngleRegulate(enGetPlayerDirection(dp) - dp->scp->rot.y);
            if (d < -TO_RAD(90)) {
                enEDBAnimeSet(dp, 5);
                ENEMY_SUB_STEP(7);
                break;
            } else if (d > TO_RAD(90)) {
                enEDBAnimeSet(dp, 4);
                ENEMY_SUB_STEP(7);
                break;
            }
                
            enEDBAddAfford(dp);
            enEDBAnimeSet(dp, 6);
            enInitPath(&dp->path, dp->scp->rot.y);
            enFlagSetCritical(dp);
            ENEMY_NEXT_SUB_STEP();
            break;

        case 2:
            enEDBGetHoldSpeed(dp);
            enMoveAngleToPlayer(dp, enEDBGetAimingSpeed(dp)); // @note i guess they added dp to enEDBGetAimingSpeed by mistake(?)
            if (enEDBCanSeePlayer(dp, dp->scp->rot.y) != 2 && dp->type) {
                
                enFlagResetCritical(dp);
                if (dp->edb.pcount < 3) {
                    ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                } else {
                    ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
                }
                return;
            }
            if (dp->anim_n == -1) {
                enEDBAnimeSet(dp, EnEDBAnim_07);
                enAttackStart(dp);
                
                dp->edb.pcount = 0;
                dp->edb.bullet--;
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 3:
            enEDBGetSpeed(dp);
            enAttackCheck(dp, 52);
            if (dp->anim_n == -1) {
                enEDBAddAfford(dp);
                enFlagResetCritical(dp);
                if (dp->type == 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_APPROACH);
                    break;
                } else if (dp->edb.afford > 0 && dp->edb.bullet > 0 
               && enCheckIntoScreen(dp) 
               && enEDBCanSeePlayer(dp, dp->scp->rot.y) >= 2 
               && !(enCheckPlayerCondition(dp) & 1)) {
                    enEDBAnimeSet(dp, EnEDBAnim_06);
                    enFlagSetCritical(dp);
                    enSetTimer(dp, 300);
                    ENEMY_NEXT_SUB_STEP();
                    break;
                } else if (dp->scp->battle.hp_rate < 20.0f) {
                    ENEMY_STEP(ENEMY_EDB_STATE_HIDDEN);
                } else {
                    ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
                }
            }
            
            
            break;
        case 4:
            enEDBGetHoldSpeed(dp);
            enMoveAngleToPlayer(dp, enEDBGetAimingSpeed(dp)); // @note same thing here
            enReduceTimer(dp);
            t = enEDBCanSeePlayer(dp, dp->scp->rot.y);
            if (dp->anim_n == -1) {
                if (dp->timer <= 0 || enCheckPlayerCondition(dp) & 2 || t == 3) {
                    if (!enCheckIntoScreen(dp)) {
                        ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                        break;
                    }
                    enEDBAnimeSet(dp, EnEDBAnim_07);
                    enAttackStart(dp);

                    dp->edb.pcount = 0;
                    dp->edb.bullet--;
                    ENEMY_SUB_STEP(3);
                }
                break;
            } else if (!t) {
                if (dp->scp->battle.hp_rate < 20.0f) {
                    ENEMY_STEP(ENEMY_EDB_STATE_HIDDEN);
                } else {
                    ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
                }
                enFlagResetCritical(dp);
            } else if (t == 3) {
                enFlagResetCritical(dp);
                ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
            
            }
            break;
        case 5:
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
               ENEMY_SUB_STEP(1);
            }
            break;
        case 6:
            enMoveAngleToPlayer(dp, TO_RAD(3));
            switch (enEDBCanSeePlayer(dp, dp->scp->rot.y)) {
                case 2:
                    ENEMY_SUB_STEP(1);
                    break;
                case 3:
                    ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                    break;
                default:
                    if (enCheckIntoScreen(dp)) {
                        if (!dp->type) {
                            ENEMY_SUB_STEP(1);
                        } else {
                            ENEMY_STEP(ENEMY_EDB_STATE_SEARCH);
                        }
                    } else if (enReduceTimer(dp) <= 0) {
                        ENEMY_SUB_STEP(1);
                    }
                    break;
            }
            break;
        case 7:
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
                ENEMY_SUB_STEP(1);
            }
    }

    enEDBAutoRecovery(dp);
}


#line 1094
static void enEDBCtrlPunch(EnLOCAL_DATA* dp) {
    int t; float d1; float d2; float vec[4];

    
    if (enCheckDamage(dp)) {
        if (enEDBSetDamage(dp)) {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
        if (dp->sslv == 6 && dp->p_dist > 750.0f && enGetPlayerWeapon()) {
            
            ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            if (dp->edb.pcount >= enEDBGetPunchLimit()) {
                ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                return;
            }
            t = enEDBCanSeePlayer(dp, dp->scp->rot.y);
            if (t == 3) {
                enEDBAnimeSet(dp, EnEDBAnim_08);
                enAttackStart(dp);
                ENEMY_SUB_STEP(3);
            } else {
                enInitPath(&dp->path, dp->scp->rot.y);
                enSetTimer(dp, 60 + 30);
                if (enGetPlayerWeapon() != 8) {
                    enEDBAnimeSet(dp, EnEDBAnim_03);
                    ENEMY_NEXT_SUB_STEP();
                } else {
                    enEDBAnimeSet(dp, EnEDBAnim_02);
                    ENEMY_SUB_STEP(2);
                }
            }
            break;
    
        case 1: case 2:
            t = enEDBCanSeePlayer(dp, dp->scp->rot.y);
            if (t == 3) {
                if (enGetPlayerWeapon() == 8 && (shRandF() > enGetMode() * 0.2f)) {
                    
                    ENEMY_STEP(ENEMY_EDB_STATE_AWAY);
                    break;
                }
                enEDBAnimeSet(dp, EnEDBAnim_08);
                enAttackStart(dp);
                enFlagSetCritical(dp);
                ENEMY_SUB_STEP(3);
            } else {
                enSetPath(dp, enGetPlayerPos(dp), ENEMY_POS());
                enMoveAngle(&dp->path, TO_RAD(3));
                if (dp->sslv == 1) {
                    shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enEDBGetRunSpeed(dp));
    
                } else {
                    shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enEDBGetWalkSpeed(dp));
                }
            }
            
            if ((enCalcAngleDifference(dp->scp->rot.y, enGetPlayerAngle(dp)) < 0.5235988f) 
                && (dp->p_dist < 1000.0f)) {
            
                if (dp->type == 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_APPROACH);
                }
                else if (dp->scp->battle.hp_rate < 20.0f) {
                    ENEMY_STEP(ENEMY_EDB_STATE_HIDDEN);
                }
            }
            
            if ((dp->type == 0) && (enReduceTimer(dp) < 1)) {
                ENEMY_STEP(ENEMY_EDB_STATE_AWAY);
            }
            break;
        case 3:
            enEDBGetSpeed(dp);
            enMoveAngleToPlayer(dp, TO_RAD(3));
            enAttackCheck(dp, 53);
            if (dp->anim_n == -1) {
                dp->edb.pcount++;
                enEDBAddAfford(dp);
                enFlagResetCritical(dp);
                if (dp->edb.bullet == 0) {
                    enEDBAnimeSet(dp, EnEDBAnim_09);
                    enFlagSetCritical(dp);
                    ENEMY_SUB_STEP(4);
                }
                else if (dp->type == 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_AWAY);
                }
                else if (dp->edb.afford < 1) {
                    ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE);
                } else {
                    ENEMY_SUB_STEP(5);
                }
            }
            
                
            break;  
        case 4:
            enEDBGetSpeed(dp);
            if (dp->anim_n == -1) {
                enFlagResetCritical(dp);
                if (dp->type == 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_AWAY);
                }
                else if (dp->edb.afford < 1) {
                    ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE);
                } else {
                    ENEMY_SUB_STEP(5);
                    if (enEDBCanSeePlayer(dp,dp->scp->rot.y) >= 2) {
                        ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                    }
                }
            }
    
            break;  
        case 5:
            enEDBGetSpeed(dp);
            shSinCosV_Scale(vec, dp->scp->rot.y + TO_RAD(50), 1000.0f);
            shAddVector(vec, ENEMY_POS(), vec);
            d1 = enCheckPath(dp, vec, ENEMY_POS());
            shSinCosV_Scale(vec, dp->scp->rot.y - TO_RAD(50), 1000.0f);
            d2 = enCheckPath(dp, vec, ENEMY_POS());
            if ((d1 < 0.0f) && (d2 < 0.0f)) {
                if (shAngleRegulate(enGetPlayerDirection(dp) - dp->scp->rot.y) < 0.0f) {
                    enEDBAnimeSet(dp,4);
                } else {
                    enEDBAnimeSet(dp,5);
                }
            } else if (d1 < 0.0f) {
                enEDBAnimeSet(dp, EnEDBAnim_04);
            } else if (d2 < 0.0f || d2 > d1) {
                enEDBAnimeSet(dp, EnEDBAnim_05);
            } else {
                enEDBAnimeSet(dp, EnEDBAnim_04);
            }
            ENEMY_NEXT_SUB_STEP();
            break;
        case 6:
            enEDBGetSpeed(dp);
            if (dp->anim_n != -1) break;
            enInitPath(&dp->path, dp->scp->rot.y);
            enEDBAnimeSet(dp, EnEDBAnim_03);
            enSetTimer(dp, 300);
            ENEMY_NEXT_SUB_STEP();
    
            break;
        case 7:
            shSinCosV_Scale(vec, dp->scp->rot.y, 1000.0f);
            shAddVector(vec, ENEMY_POS(), vec);
            enSetPath(dp, vec, ENEMY_POS());
            enMoveAngle(&dp->path, TO_RAD(3));
            shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enEDBGetRunSpeed(dp));
    
            if (dp->scp->battle.hp_rate < 20.0f) {
                if (dp->p_dist > 1500.0f) {
                    ENEMY_STEP(ENEMY_EDB_STATE_HIDDEN);
                } else if (enReduceTimer(dp) <= 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE);
                }
            } else {
                ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
            }
            break;
    }
    enEDBAutoRecovery(dp);
}   

#line 1268
static void enEDBCtrlDamage(EnLOCAL_DATA* dp) {
    switch (dp->sslv) { 
        case 0:
            if (dp->type == 0 && enCheckSpray(dp) && enGetSprayPower() >= 2) {
                
                ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE2);
                break;
            }
            enEDBAnimeReset(dp, enEDBGetDamageMotion(dp));
            if (dp->endurance <= 0.0f) {
                dp->endurance = dp->endurance_max;
            }
            enFlagResetCritical(dp);
            dp->edb.speed = 1.0f;
            ENEMY_NEXT_SUB_STEP();
            break;
        case 1:
            if (enCheckDamage(dp)) {
                enReduceHP(dp);
            }
            if ((dp->type == 1) && (enCheckDeath(dp))) {
                
                
                enSoundStop(Sh2Sound_EnEDBGroan);
                enSoundStop(Sh2Sound_EnEDBSmackAndLaugh);
                enSoundStop(Sh2Sound_EnEDBDamaged);
                enSoundStop(Sh2Sound_EnEDBGunFire2);
                
                enSoundCall(Sh2Sound_EnEDBDeath, 1.0f, ENEMY_POS());
                
                enKillCountUp(dp);
                ENEMY_STEP(ENEMY_EDB_STATE_DEAD);
            }
            
            else if (dp->anim_n == -1) {
                if (dp->type == 0) {
                    if (enCheckDeath(dp)) {
                        ENEMY_STEP(ENEMY_EDB_STATE_ESCAPE2);
                    } else {
                        int w = enGetPlayerWeapon();
                        if (w == 2 && enGetMode() > SH2_BATTLE_LEVEL_EASY) {
                            ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                        } else if (w == 6 && enGetMode() > SH2_BATTLE_LEVEL_EASY) {
                            ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                        } else {  
                            ENEMY_STEP(ENEMY_EDB_STATE_AWAY);
                        }
                    }
                }
                else if (dp->edb.afford <= 0) {
                    ENEMY_STEP(ENEMY_EDB_STATE_HIDDEN);
                } else if (dp->p_dist < 1500.0f) {
                    ENEMY_STEP(ENEMY_EDB_STATE_PUNCH);
                } else {
                    ENEMY_STEP(ENEMY_EDB_STATE_SHOOT);
                }
            }
    
            break;
        }
}

#line 1332
static void enEDBCtrlEscape2(EnLOCAL_DATA* dp) {
    int t;
    if (enCheckDamage(dp)) {
        if (enCheckSpray(dp)) {
            enReduceHP(dp);
        } else {
            ENEMY_STEP(ENEMY_EDB_STATE_DAMAGE);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            enEDBAnimeSet(dp, EnEDBAnim_03);
            enInitPath(&dp->path, dp->scp->rot.y);
            enSetTimer(dp, 60);
            ENEMY_NEXT_SUB_STEP();
            break;
        case 1:
            if (enReduceTimer(dp) <= 0) {
                t = enEDBCanSeePlayer(dp, dp->scp->rot.y); 
                if (t == 3) {
                    enEDBAnimeSet(dp, EnEDBAnim_08);
                    enAttackStart(dp);
                    ENEMY_SUB_STEP(2);
                    break;
                }
            }
            dp->path.markangle = enCalcDirection(&door_pos, ENEMY_POS());
            if (shVectorDistXz(ENEMY_POS(), door_pos) < 500.0f && 
                shFloatAbs(enCalcAngleDifference(dp->scp->rot.y, dp->path.markangle)) < TO_RAD(90)) {
                
                
                SET_GAME_FLAG(GAME_FLAG_373);
            }
            
            enMoveAngle(&dp->path, TO_RAD(3));
            shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, 1400.0f);
            break;
        case 2:
            enEDBGetSpeed(dp);
            enMoveAngleToPlayer(dp, TO_RAD(3));
            enAttackCheck(dp, 53);
            if (dp->anim_n == -1) {
                t = enEDBCanSeePlayer(dp, dp->scp->rot.y);
                if (t == 3) {
                    ENEMY_SUB_STEP(0);
                } else if (t == 2) {
                    if (dp->edb.bullet) {
                        enEDBAnimeSet(dp, EnEDBAnim_06);
                        ENEMY_SUB_STEP(4);
                    } else {
                        enEDBAnimeSet(dp, EnEDBAnim_09);
                        ENEMY_SUB_STEP(3);
                    }
                } else {
                    enEDBAnimeSet(dp, EnEDBAnim_03);
                    ENEMY_SUB_STEP(1);
                }
            }
            break;
        case 3:
            if (dp->anim_n == -1) {
                enEDBAnimeSet(dp, EnEDBAnim_03);
                ENEMY_SUB_STEP(1);
            }
            break;
        case 4:
            enEDBGetHoldSpeed(dp);
            enMoveAngleToPlayer(dp, enEDBGetAimingSpeed(dp));
            if (dp->anim_n == -1) {
                enSetTimer(dp, 60);
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 5:
            if (enCheckPath(dp, &door_pos, ENEMY_POS()) < 0) {
                enEDBAnimeSet(dp, EnEDBAnim_03);
                ENEMY_SUB_STEP(1);
            } else if (enReduceTimer(dp) <= 0) {
                enEDBAnimeSet(dp, EnEDBAnim_07);
                enAttackStart(dp);
                dp->edb.bullet--;
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 6:
            enEDBGetSpeed(dp);
            enAttackCheck(dp, 52);
            if (dp->anim_n == -1) {
                enEDBAnimeSet(dp, EnEDBAnim_03);
                ENEMY_SUB_STEP(1);
            }            
    }
    
    enEDBAutoRecovery(dp);
}

#line 1431
static void enEDBCtrlDead(EnLOCAL_DATA* dp) {
    if (dp->sslv == 0) {
        dp->anim_s = 512;
        enSetTimer(dp, 60 + 30);
        enSetBlur();
        dp->flag |= (1 << 3);
        ENEMY_NEXT_SUB_STEP();
    }
    if (enReduceTimer(dp) <= 0) {
        enResetFilter();
        SET_GAME_FLAG(GAME_FLAG_374);
    }
}

#line 1450
static int enEDBCheckArriveCorner(EnLOCAL_DATA* dp) {
    u_int i;
    
    for (i = 0; i < 6; i++) { // @todo: add a define?
        float d = shVectorDistXz_reverse(room_corner[i], ENEMY_POS());
        if (d < 150.0f) return i;
    }
    return -1;
}

#line 1489
static int enEDBGetNearMeat(EnLOCAL_DATA* dp) {
    int i; int j; int m; float a; float d; float dm; float* ppos;
    float pos[4]; float tpos[4]; float vec[4];
    ppos = enGetPlayerPos(dp);
    
    dm = MAX_FLOAT;
    m = -1;
    for (i = 0; i < 11; i++) {
        j = i + 6;
        if (enEDBCheckMark(dp, j) == 0) {
            shVectorCopy(pos, &nik_pos_data[i].trans);
            a = enCalcDirection(pos, ppos);
            shSinCosV_Scale(vec, a, 500.0f);
            shAddVector(pos, pos, vec);
            d = enCheckPath(dp, pos, ENEMY_POS());
            if (d < 0.0f) {
                if (shVectorDistXz(ppos, pos) >= 2000.0f) {
                    d = -d;
                    if (d < dm) {
                        dm = d;
                        m = j;
                        shVectorCopy(tpos, pos);
                    }
    }}}}
    if (m != -1) {
        shVectorCopy(dp->edb.target, tpos);
        enEDBSetMark(dp, m);
    }
    return m;
}

#line 1521
static void enEDBClearMark(EnLOCAL_DATA* dp) {
    int i;
    
    for (i = 0; i < 3; i++) {
        dp->edb.mark[i] = -1;
    }
    dp->edb.mark_n = 0;
}

#line 1532  
static void enEDBSetMark(EnLOCAL_DATA* dp, int mark) {
    if (++dp->edb.mark_n >= 3) dp->edb.mark_n = 0;
    dp->edb.mark[dp->edb.mark_n] = mark;
}

#line 1539  
static int enEDBCheckMark(EnLOCAL_DATA* dp, int mark) {
    int i;
    
    for(i = 0; i < 3; i++) {
        if(dp->edb.mark[i] == mark) return 1;
    }
    return 0;
}

#line 1553
static int enEDBGetDamageMotion(EnLOCAL_DATA* dp) {
    int m, id , dd;
    float a;
    
    a = shAngleRegulate(shAtanV(&dp->scp->battle.vec) - dp->scp->rot.y);
    if (shFloatAbs(a) > TO_RAD(120)) dd = 0;
    else dd = 1; 
    
    if ((dp->scp->battle.damage <= 120.0f) && (dp->scp->battle.hp > 0.0f)) {
        dd += 2;
    }
    id = dp->last_atk;
    switch (id) {
        case 1:
        case 2:
        case 4:
        case 6:
            m = dd + 10;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 23:
            m = dd + 14;
            break;
        case 19:
        case 20:
        case 21:
        case 22:
            m = (dd & 1) + 14;
            break;
        case 18:
        case 24:
            m = dd + 18;
            dp->scp->battle.shock = 0.0f;
            dp->hb_s = 0;
            break;
        default:
            m = 10;
            printf("Illegal damage type!(%d)\n", id);
    }
    return m;
}

#line 1603
static int enEDBSetDamage(EnLOCAL_DATA* dp) {
    if (enCheckSpray(dp)) {
        enReduceHP(dp);
        dp->edb.speed = 0.5f;
        if ((dp->type == 0) && (enGetSprayPower() >= 2)) {
            return 1;
        }
        return 0;
    }
    dp->edb.afford--;
    enSetHitBack(dp);
    if ((dp->last_atk >= 19) && (dp->last_atk < 23)) {
        
        dp->scp->battle.damage *= 2.0f;
    } else if (dp->last_atk == 23) {
        
        dp->scp->battle.damage *= 5.0f;
    } else if (enCheckCritical(dp) && (((dp->last_atk <= 0)) || (dp->last_atk > 6))) {
        
        dp->scp->battle.damage *= 2.0f;
    }
    if ((enReduceHP(dp) <= 0.0f) || (dp->type == 0)) {
        return 1;
    }
    if (dp->anim == 9) return 1;
    switch (dp->last_atk) {
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            return 1;
        default:
            dp->edb.speed = 0.5f;
            return 0;}
}

#line 1644
static int enEDBCanSeePlayer(EnLOCAL_DATA* dp, float angle) {
    float* ppos = enGetPlayerPos(dp);
    
    float dist = enCheckPath2(dp, ppos, ENEMY_POS()); float a;
    if (dist >= 0.0f) {
        sceVu0FVECTOR vec;
        shSinCosV_Scale(vec, enCalcDirection(ppos, ENEMY_POS()), dist);
        shAddVector(vec, ENEMY_POS(), vec);
        return 0;
    }
    dist = shVectorDistXz(ENEMY_POS(), ppos);
    if (dist > 5000.0f) return 0;
    a = enCalcDirection(ppos, ENEMY_POS());
    a = enCalcAngleDifference(a, angle);
    if (dist < 550.0f && a < TO_RAD(30)) return 3;
    if (dist < 4000.0f && a < TO_RAD(30) && enCheckIntoScreen(dp))
        return 2;
    if (a > TO_RAD(80)) return 0;
    return 1;
}

#line 1667
static void enEDBAnimeSet(EnLOCAL_DATA* dp, int anim) {
    if (anim == dp->anim) {
        enAnimeRestart(dp);
        return;
    }
    
    FJ_ASSERT_ON_LINE(anim >= 0 && anim < sizeof(EnEDBAnime) / sizeof(EnANIME_DATA), 1673);
    enAnimeSet(dp, anim, EnEDBAnime[anim].Anime);
}

#line 1679
static void enEDBAnimeReset(EnLOCAL_DATA* dp, int anim) {
    
    FJ_ASSERT_ON_LINE(anim >= 0 && anim < sizeof(EnEDBAnime) / sizeof(EnANIME_DATA), 1681);
    enAnimeSet(dp, anim, EnEDBAnime[anim].Anime);
}

#line 1687
static void enEDBAnimeExec(EnLOCAL_DATA* dp) {
    int of = dp->anim_n;
    int d;
    enAnimeExec(dp, EnEDBAnime, EDB_PLAY_ANIM(EnEDBAnim_01));
    if (dp->anim_n == -1 || dp->flag & (1 << 0)) return;
    d = -1;
    switch (dp->anim) {
        case EnEDBAnim_04:
            d = 1;
        case EnEDBAnim_05:
            if (dp->anim_n >= ANIM_FRAME(7)) {
                dp->scp->rot.y = shAngleRegulate(dp->scp->rot.y + (d * (TO_RAD(240) * shGetDT())));
            }
            
            if (dp->anim_n >= ANIM_FRAME(16)) {
                enSetTrans(dp);
                if (dp->anim_step == 0) {
                    dp->tx2       = dp->tx;
                    dp->tz2       = dp->tz;
                    dp->anim_step = 1;
                }
            }
            break;
        case EnEDBAnim_19:
            d++;
        case EnEDBAnim_18:
            d++;
        case EnEDBAnim_15:
            d++;
        case EnEDBAnim_14:
            d++;
        case EnEDBAnim_11:
            d++;
        case EnEDBAnim_10: 
        {
            
            EDB_ANM_DATA1 edb_anm_data1[6] = {
                { /* .start1 = */ 3, /* .end1 = */ 6, /* .rate1 = */ -2250.0f, /* .end2 = */ 3,  /* .rate2 = */ -1000.0f },
                { /* .start1 = */ 3, /* .end1 = */ 6, /* .rate1 = */  1750.0f, /* .end2 = */ 9,  /* .rate2 = */  1250.0f },
                { /* .start1 = */ 3, /* .end1 = */ 6, /* .rate1 = */ -4000.0f, /* .end2 = */ 3,  /* .rate2 = */ -1250.0f },
                { /* .start1 = */ 2, /* .end1 = */ 5, /* .rate1 = */  2250.0f, /* .end2 = */ 9,  /* .rate2 = */  1000.0f },
                { /* .start1 = */ 2, /* .end1 = */ 6, /* .rate1 = */ -2250.0f, /* .end2 = */ 9,  /* .rate2 = */ -1000.0f },
                { /* .start1 = */ 3, /* .end1 = */ 6, /* .rate1 = */  2250.0f, /* .end2 = */ 11, /* .rate2 = */  1250.0f }
            };
            
            
            
            
            d++;
            if ((dp->anim_n >= ANIM_FRAME(edb_anm_data1[d].start1)) && (dp->anim_n <= ANIM_FRAME(edb_anm_data1[d].end1))) {
               
                enSetTransForward(dp, edb_anm_data1[d].rate1);
            } else if (dp->anim_n <= ANIM_FRAME(edb_anm_data1[d].end2)) {
                enSetTransForward(dp, edb_anm_data1[d].rate2);
            }
        }
            break;
        case EnEDBAnim_21:
            d++;
        case EnEDBAnim_20:
            d++;
        case EnEDBAnim_17:
            d++;
        case EnEDBAnim_16:
            d++;
        case EnEDBAnim_13:
            d++;
        case EnEDBAnim_12: 
        {
            
            EDB_ANM_DATA2 edb_anm_data2[6] = {
                { /* .end = */ 7, /* .rate = */ -750.0f  },
                { /* .end = */ 7, /* .rate = */  750.0f  },
                { /* .end = */ 7, /* .rate = */ -1250.0f },
                { /* .end = */ 7, /* .rate = */  1250.0f },
                { /* .end = */ 7, /* .rate = */ -1250.0f },
                { /* .end = */ 7, /* .rate = */  750.0f  }
            };
            
            
            d++;
            if (dp->anim_n <= ANIM_FRAME(edb_anm_data2[d].end)) {
                enSetTransForward(dp, edb_anm_data2[d].rate);
            }
        }
            break;
        case EnEDBAnim_09: // reloading anim
            if (((of < ANIM_FRAME(21)) && (dp->anim_n >= ANIM_FRAME(21))) ||
                ((of < ANIM_FRAME(27)) && (dp->anim_n >= ANIM_FRAME(27))) ||
                ((of < ANIM_FRAME(33)) && (dp->anim_n >= ANIM_FRAME(33))) ||
                ((of < ANIM_FRAME(39)) && (dp->anim_n >= ANIM_FRAME(39))) ||
                ((of < ANIM_FRAME(45)) && (dp->anim_n >= ANIM_FRAME(45))) ||
                ((of < ANIM_FRAME(51)) && (dp->anim_n >= ANIM_FRAME(51)))) {
                
                
                
                
                
                
                if (dp->edb.bullet < 6) {
                    dp->edb.bullet++;
                    
                    enSoundCall(Sh2Sound_EnEDBReload, 0.5f, ENEMY_POS());
                }
            }
            
            if ((of < ANIM_FRAME(8)) && (dp->anim_n >= ANIM_FRAME(8))) {
            
                enEDBSetCartridge(dp);
            }
            break;
        case EnEDBAnim_02:
            
            if (((dp->anim_s > 0) && (((of < ANIM_FRAME(7)) && (dp->anim_n >= ANIM_FRAME(7))) ||
                ((of < ANIM_FRAME(19)) && (dp->anim_n >= ANIM_FRAME(19))))) ||
                ((dp->anim_s < 0) && (((of > ANIM_FRAME(5)) && (dp->anim_n <= ANIM_FRAME(5))) ||
                ((of > ANIM_FRAME(17)) && (dp->anim_n <= ANIM_FRAME(17)))))) {
                
                
                
                
                
                if (dp->flag & (1 << 12)) {
                    enSoundCall3D(Sh2Sound_EnEDBStep, 1.0f, ENEMY_POS());
                } else { 
                    enSoundCall(Sh2Sound_EnEDBStep, 1.0f, ENEMY_POS());
                }
            }
            
            break;
        case EnEDBAnim_03:
           
            if (((dp->anim_s > 0) && (((of < ANIM_FRAME(8)) && (dp->anim_n >= ANIM_FRAME(8))) ||
                ((of < ANIM_FRAME(20)) && (dp->anim_n >= ANIM_FRAME(20))))) ||
                ((dp->anim_s < 0) && (((of > ANIM_FRAME(3)) && (dp->anim_n <= ANIM_FRAME(3))) ||
                ((of > ANIM_FRAME(15)) && (dp->anim_n <= ANIM_FRAME(15)))))) {
              
                
                
                
                
                if (dp->flag & (1 << 12)) {
                    enSoundCall3D(Sh2Sound_EnEDBStep, 1.0f, ENEMY_POS());
                } else {
                    enSoundCall(Sh2Sound_EnEDBStep, 1.0f, ENEMY_POS());
                }
            }
            break;

    }
}

#line 1845
void enEDBSetGunFire(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec1, vec2;
    enGetSkeletonVector(vec1, dp, 30);
    enGetSkeletonVector(vec2, dp, 31);
    shAddVector(vec1, vec1, vec2);
    vec_scale(0.5f, vec1, vec1);
    vec1[2] += 225.0f;
    vec1[1] -= 75.0f;
    shRotVectorY(vec1, vec1, dp->scp->rot.y);
    shVectorCopy(vec2, vec1);
    shAddVectorXyz(ENEMY_POS(), vec1, vec1);
    vec2[1] = 0;
    shNormalizeVector(vec2, vec2);
    EFCTSetGunFireEddie(vec1, vec2);
}

#line 1863
static void enEDBSetCartridge(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec;
    enGetSkeletonVector(vec, dp, 31);
    vec[2] += 60.0f;
    vec[1] -= 40.0f;
    shRotVectorY(vec, vec, dp->scp->rot.y);
    shAddVectorXyz(ENEMY_POS(), vec, vec);
    EFCTSetDischargeCartridgeEddie(vec);
}

#line 1888
static void enEDBAutoRecovery(EnLOCAL_DATA* dp) {
    short recover_rate[5] = { 0, 10, 50, 70, 100 };

    
    
    
    
    
    enAddEnduranceDT(dp, shIntToFloat(recover_rate[enGetMode()]));
}

#line 1901
static float enEDBGetSpeed(EnLOCAL_DATA* dp) {
    dp->anim_s = (4096.0f * dp->edb.speed);
    return dp->edb.speed;
}

#line 1908
static float enEDBGetWalkSpeed(EnLOCAL_DATA* dp) {
    float speed_rate[5] = { 0.7f, 0.8f, 1.0f, 1.2f, 1.4f };
    float r;

    
    
    
    
    r = dp->edb.speed * speed_rate[enGetMode()];
    dp->anim_s = 4096.0f * r;
    return 1000.0f * r;
}

#line 1923
static float enEDBGetRunSpeed(EnLOCAL_DATA* dp) {
    float speed_rate[5] = { 0.7f, 0.8f, 1.0f, 1.2f, 1.4f };
    float r;


    
    
    
    r = dp->edb.speed * speed_rate[enGetMode()];
    dp->anim_s =  (4096.0f * r);
    return 1400.0f * r;
}

#line 1938
static float enEDBGetHoldSpeed(EnLOCAL_DATA* dp) {
    float r;
    if (dp->type == 0) {
        r = 1.0f;
    } else {
        float speed_rate[5] = { 0.5f, 0.6f, 0.7f, 1.0f, 1.2f };
        
        
        
        
        
        
        r = speed_rate[enGetMode()];
        if ((enGetPlayerWeapon() == 2) && (r < 1.0f)) r = 1.0f;
        r *= dp->edb.speed;
    }
    dp->anim_s = 4096.0f * r;
    return r;
}

#line 1960
static float enEDBGetAimingSpeed() {
    float speed_rate[5] = { 0.6f, 0.7f, 0.9f, 1.2f, 1.5f };


    
    
    
    
    return TO_RAD(3) * speed_rate[enGetMode()];
}

#line 1973
static int enEDBGetDefAfford() {
    short afford[5] = { 7, 10, 15, 20, 30 };
    
    
    
    
    
    
    return afford[enGetMode()];
}

#line 1986
static int enEDBGetPunchLimit() {
    signed char limit[5] = { 2, 3, 3, 4, 5 };
    
    
    
    
    
    
    return limit[enGetMode()];
}

#line 1999
static void enEDBAddAfford(EnLOCAL_DATA* dp) {
    int max = enEDBGetDefAfford();
    if (max < (dp->edb.afford += 3)) {
        dp->edb.afford = max;
    }
}

#line 2012
void enNIKInitData(EnLOCAL_DATA* dp) {
    enSetHP(dp, 0.0f, 0.0f);
    enSetSize(dp, 200.0f, 2000.0f, 1250.0f, 1250.0f);
    dp->weight = 4;
    enFlagSetRotFloor(dp);
    dp->flag = (1 << 6);
    enFlagSetDead(dp);
}

#line 2025
void enNIKCtrlMain(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec;
    if (enCheckDamage(dp)) {
        shNormalizeVector(&dp->scp->battle.vec, vec);
        shScaleVector(vec, vec, dp->scp->battle.shock);
        vec[1] = 0.0f;
        shAddVector(dp->nik.acc, dp->nik.acc, vec);
        enResetDamage(dp);
    }
    shScaleVector(vec, dp->nik.swing, 2.0f * shGetDT());
    shSubVector(dp->nik.acc, dp->nik.acc, vec);
    shScaleVector(dp->nik.acc, dp->nik.acc, 1.0f - 3.0f * shGetDT());
    shAddVector(dp->nik.swing, dp->nik.swing, dp->nik.acc);
    shRotVectorY(vec, dp->nik.swing, -dp->scp->rot.y);
    dp->scp->rot.x = dp->trx = shAtan2(2000.0f, vec[2]);
    dp->scp->rot.z = dp->trz = shAtan2(2000.0f, -vec[0]);
    shSubVector(dp->vec, &nik_pos_data[dp->scp->id].trans, ENEMY_POS());
    
    
    
    enMoveExec(dp);
    #line 2060 
    vwGetViewPosition(vec);
    if (shVectorDistXz_reverse(vec, ENEMY_POS()) < 300.0f) {
        dp->scp->status &= ~(1 << SCP_STATUS_BIT_4);
    } else {
        dp->scp->status |= 1 << SCP_STATUS_BIT_4;
    }
}
