#include "Enemy/en_scu.h"
#include "Enemy/en_common.h"

#include "Chacter/m3_scu.h"
#include "Chacter/sh2_battle_list.h"

#include "Event/event.h"
#include "Event/stg_name.h"

#include "Font/fj_man.h"

#include "SH2_common/sh_vu0.h"

#include "vec.h"

#pragma fast_fptosi on

static void enSCUCtrlAutomatic(EnLOCAL_DATA* dp);
static void enSCUCtrlSleep(EnLOCAL_DATA* dp);
static void enSCUCtrlGoPlayable(EnLOCAL_DATA* dp);
static void enSCUCtrlEvent(EnLOCAL_DATA* dp);
static void enSCUCtrlHand(EnLOCAL_DATA* dp); // @note: arg not present in DWARF
static void enSCUCtrlWander(EnLOCAL_DATA* dp);
static void enSCUCtrlPrecaution(EnLOCAL_DATA* dp);
static void enSCUCtrlChase(EnLOCAL_DATA* dp);
static void enSCUCtrlBackward(EnLOCAL_DATA* dp);
static void enSCUCtrlAmbush(EnLOCAL_DATA* dp);
static void enSCUCtrlWaitCar(EnLOCAL_DATA* dp);
static void enSCUCtrlCrawl(EnLOCAL_DATA* dp);
static void enSCUCtrlAttack(EnLOCAL_DATA* dp);
static void enSCUCtrlDamage(EnLOCAL_DATA* dp);
static void enSCUCtrlConfuse(EnLOCAL_DATA* dp);
static void enSCUCtrlDown(EnLOCAL_DATA* dp);
static int enSCUCanSeePlayer(EnLOCAL_DATA* dp);
static int enSCUCheckAmbush(EnLOCAL_DATA* dp);
static int enSCUCheckUpper(EnLOCAL_DATA* dp);
static void enSCUAnimeSet(EnLOCAL_DATA* dp, int anim);
static void enSCUAnimeReset(EnLOCAL_DATA* dp, int anim);
static void enSCUAnimeExec(EnLOCAL_DATA* dp);
static void enSCUAutoRecovery(EnLOCAL_DATA* dp);
static float enSCUGetWalkSpeed(EnLOCAL_DATA* dp);
static float enSCUGetCrawlSpeed(EnLOCAL_DATA* dp);
static float enSCUGetFeelRange(void);
static float enSCUGetAttackRange(void);
static float enSCUGetAttackAngle(void);
static float enSCUGetAttackProbability(EnLOCAL_DATA* dp);
static float enSCUGetRepertAttackProbability(void);
static float enSCUGetAttackSpeed(EnLOCAL_DATA* dp);
static float enSCUGetRotSpeed(void);
static float enSCUGetAimingSpeed(void);
static void enSCUSetDownTime(EnLOCAL_DATA* dp);
static float enSCUGetCrawlProbability(void);
static void enSCUSetMoveCount(EnLOCAL_DATA* dp);
static void enSCUSetDc(EnLOCAL_DATA* dp);
static void enSCUSoundLife(EnLOCAL_DATA* dp);
static void enSCUSoundCrawlInit(EnLOCAL_DATA* dp);
static void enSCUSoundCrawl(EnLOCAL_DATA* dp);

// @todo: propertly migrate data
extern /* static */ EnAMBUSH_DATA* ambush_data[6]; // size: 0x18, address: 0x2AB030
extern /* static */ int ambush_num[6]; // size: 0x18, address: 0x2AB050
static struct EnANIME_DATA EnSCUAnime[33]; // size: 0x84, address: 0x2AABA0

void enSCUInitData(EnLOCAL_DATA* dp) {
    float vitarity[5] = { 120.0f,
                          400.0f,
                          700.0f,
                          1500.0f,
                          9999.0f };
    

    float endurance[5] = { 10.0f,
                           190.0f,
                           285.0f,
                           380.0f, 
                           450.0f };
    int mode;
    float rate;
    mode = enGetMode();
    
    
    ENEMY_MLV(1);
    ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
    
    enSetBattleTarget(dp, 0);
    shVectorCopy(dp->scu.stpos, &dp->scp->pos);
    
    
    
    
    
    
    
    
    
    
    
    switch (enGetPlace()) {
        case 0:
            dp->type = 3;
            break;
        default:
            dp->type = 6;
            break;
    }
    
    
    enSetSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
    dp->weight = 2;
    enSCUAnimeSet(dp, 1);
    switch (dp->scp->en_first_status) {
        case 1:
            rate = 1.2f;
            break;    
        case 2:
            rate = 0.5f;
            break;
        case 4:
            dp->type = -1;
        case 3:
            rate = 0.3f;
            ENEMY_STEP(ENEMY_SCU_STATE_DOWN);
            enSCUAnimeSet(dp, 26);
            enSetSize(dp, 250.0f, 200.0f, 100.0f, 200.0f);
            break;
        case 5:
            ENEMY_STEP(ENEMY_SCU_STATE_DYING);
            enSCUAnimeSet(dp, dp->lie + 26);
            return;
        case 8:
            rate = 1.0f;
            dp->type |= (1 << 3);
            ENEMY_STEP(ENEMY_SCU_STATE_WAIT_CAR);
            break;
        case 7:
            rate = 1.0f;
            dp->type |= (1 << 4);
            ENEMY_STEP(ENEMY_SCU_STATE_CRAWL);
            break;
        case 13:
            enSCUAnimeSet(dp, 30);
            ENEMY_STEP(ENEMY_SCU_STATE_DYING);
            enSetHP(dp, 0.0f, 0.0f);
            return;
        case 15:
            enSCUAnimeSet(dp, 31);
            ENEMY_MLV(4);
            enFlagSetMoved(dp);
            enSetHP(dp, 1.0f, 1.0f);
            return;
        case 16:
            dp->type = 32;
            rate = 0.8f;
            break;
        case 17:
            dp->type = 33;
            ENEMY_MLV(4);
            return;
        case 14:
            enSCUAnimeSet(dp, 32);
            ENEMY_STEP(ENEMY_SCU_STATE_DYING);
            enSetHP(dp, 0.0f, 0.0f);
            return;
        case 0: case 6: case 9: case 10: case 11: case 12: default:
            rate = 1.0f;
    }
    enSetHP(dp, rate * vitarity[mode], rate * endurance[mode]);
    enSetSeeLightStatus(dp, 1000.0f, 1500.0f);
    enFlagSetMoved(dp);
    if (enCheckSleepIn(dp)) {
        enSleepIn(dp);
    }
}

void enSCUCtrlMain(EnLOCAL_DATA* dp) {
    void (*enCtrlSCUFunc[7])(EnLOCAL_DATA*) = {
        enDummyCtrl,
        enSCUCtrlAutomatic,
        enSCUCtrlSleep,
        enSCUCtrlGoPlayable,
        enSCUCtrlEvent,
        enSCUCtrlHand,
        enWaitRegenerate
    };

    enCtrlSCUFunc[dp->mlv](dp);
}

static void enSCUCtrlAutomatic(EnLOCAL_DATA* dp) {
    void (*enCtrlSCUSubFunc[12])(EnLOCAL_DATA*) = {
        enSCUCtrlWander,
        enSCUCtrlPrecaution,
        enSCUCtrlChase,
        enSCUCtrlBackward,
        enSCUCtrlAmbush,
        enSCUCtrlWaitCar,
        enSCUCtrlCrawl,
        enSCUCtrlAttack,
        enSCUCtrlDamage,
        enSCUCtrlConfuse,
        enSCUCtrlDown,
        enDyingExec,
    };

    enSetBattleTarget(dp, 0);
    
    enCtrlSCUSubFunc[dp->slv](dp);
    
    
    enSCUAnimeExec(dp);
    
    enMoveExec(dp);
    if ((dp->slv < 11) && (enCheckSleepIn(dp))) {
    
        enSleepIn(dp);
    }
}

static void enSCUCtrlSleep(EnLOCAL_DATA* dp) {
    if (enCheckSleepOut(dp)) {
        enSleepOut(dp);
        enFlagResetLieDown(dp);
        ENEMY_MLV(3);
        if (dp->type & (1 << 3)) {
            enFlagResetMoved(dp);
        }
    }
}

static void enSCUCtrlGoPlayable(EnLOCAL_DATA* dp) {
    ENEMY_MLV(1);
    if (dp->type != -1) {
        if (dp->type & (1 << 4)) {
            ENEMY_STEP(ENEMY_SCU_STATE_CRAWL); 
        } else if (dp->type & (1 << 3)) {
            ENEMY_STEP(ENEMY_SCU_STATE_WAIT_CAR);
        } else {
            ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
        }
    } else {
        ENEMY_STEP(ENEMY_SCU_STATE_DYING);
    } 
}

static void enSCUCtrlEvent(EnLOCAL_DATA* dp) {
    enSCUAnimeExec(dp);
    enMoveExec(dp);
}

static void enSCUCtrlHand(EnLOCAL_DATA* dp) {

}

static void enSCUCtrlWander(EnLOCAL_DATA* dp) {
    float d; 
    int t;
    sceVu0FVECTOR vec;
    if (enCheckDamage(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
        return;
    }
    if (enSCUCheckAmbush(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_AMBUSH);
        return;
    }
    
    if ((enCommunicateTribe(1, &dp->scp->pos) != NULL) || (enCheckPlayerSound(dp))) {
        
        ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
        return;
    }
    
    t = enSCUCanSeePlayer(dp);
    
    if ((dp->p_dist < enSCUGetFeelRange()) && (enGetMode() >= SH2_BATTLE_LEVEL_EASY) && !(enLocalWork.Status & 1)) {
    
        ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
        return;
    }
    switch (dp->sslv) {
        case 0:
            shVectorCopy(dp->scu.stpos, &dp->scp->pos);
            enSCUAnimeSet(dp, 1);
            enSCUGetWalkSpeed(dp);
            enInitPath(&dp->path, dp->scp->rot.y);
            shSinCosV_Scale(vec, dp->scp->rot.y, 1000.0f);
            shAddVector(dp->scu.target, &dp->scp->pos, vec);
            ENEMY_NEXT_SUB_STEP();    
        case 1:
            d = shVectorDistXz(&dp->scp->pos, dp->scu.stpos);
            if ((dp->type & 1) && (d > 3500.0f)) {
               
                shVectorCopy(dp->scu.target, dp->scu.stpos);
                ENEMY_SUB_STEP(2);
                enSetTimer(dp, 300);
            } else {
                if ((shVectorDistXz(&dp->scp->pos, dp->scu.target) < 400.0f) || (shRandF() < 0.002f)) {
                    
                    d = dp->scp->rot.y + ((PI * (shRandF() - 0.5f)) / 2.0f);
                    shSinCosV_Scale(vec, d, 1000.0f);
                    shAddVector(dp->scu.target, &dp->scp->pos, vec);
                    if ((dp->type & 1) && (shVectorDistXz(dp->scu.stpos, dp->scu.target) > 3500.0f)) {

                        
                        d = dp->scp->rot.y + PI * ((shRandI() & (1 << 15)) ? 1 : -1) / 2.0f;
                        shSinCosV_Scale(vec, d, 1000.0f);
                        shAddVector(dp->scu.target, &dp->scp->pos, vec);                        
                    }
                } else if (shRandF() < 0.0001f) {
                    enSCUAnimeSet(dp, 2);
                    ENEMY_SUB_STEP(3);
                }
            }
            break;
        case 2:
            d = shVectorDistXz(&dp->scp->pos, dp->scu.stpos);
            if (d < 3500.0f) {
                ENEMY_SUB_STEP(1);
            } else if (enReduceTimer(dp) <= 0) {
                shVectorCopy(dp->scu.stpos, &dp->scp->pos);
                ENEMY_SUB_STEP(1);
            }
            break;
        case 3:
            if (dp->anim_n == -1) {
                enSCUAnimeSet(dp, 1);
                enSCUGetWalkSpeed(dp);
                ENEMY_SUB_STEP(1);
            }
            break;
    }
    
    if (enSetPath(dp, &dp->scu.target, &dp->scp->pos)) {
        shSinCosV_Scale(vec, dp->path.markangle, 1000.0f);
        shAddVector(dp->scu.target, &dp->scp->pos, vec);
    }
    enMoveAngle(&dp->path, enSCUGetRotSpeed());
    dp->scp->rot.y = dp->path.angle;
    enSCUAutoRecovery(dp);
    if ((t == 2) && (dp->anim_loop != 0)) {
        ENEMY_STEP(ENEMY_SCU_STATE_ATTACK);
    } else if (t == 1) {
        ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
    }
    enSCUSoundLife(dp);
}

static void enSCUCtrlPrecaution(EnLOCAL_DATA* dp) {
    int t;
    if (enCheckDamage(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
        return;
    }
    if (dp->sslv == 0) {
        enSCUAnimeReset(dp, 2);
        enInitPath(&dp->path, dp->scp->rot.y);
        ENEMY_NEXT_SUB_STEP();
    }
    if (enSCUCheckAmbush(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_AMBUSH);
        return;
    }
    if (dp->anim_n == -1) {
        
        t = enSCUCanSeePlayer(dp);
        if (t == 2) {
            ENEMY_STEP(ENEMY_SCU_STATE_ATTACK);
        } else if ((t == 1) && (dp->p_dist > 500.0f)) {
            
            ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
        } else if (enCommunicateTribe(1, &dp->scp->pos) == NULL) {
            
            if (dp->p_dist > enSCUGetAttackRange()) {
                ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
            }
        } else {
            enSCUAnimeReset(dp, 2);
        }
    }
    
    enMoveAngleToPlayer(dp, enSCUGetRotSpeed());
    enSCUAutoRecovery(dp);
    enSCUSoundLife(dp);
}

static void enSCUCtrlChase(EnLOCAL_DATA* dp) {
    int t;
    if (enCheckDamage(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
        return;
    }
    if (dp->sslv == 0) {
        enSCUAnimeSet(dp, 1);
        enInitPath(&dp->path, dp->scp->rot.y);
        if (enGetMode() >= SH2_BATTLE_LEVEL_EASY) {
            enSetCommunication(1, 1, enGetPlayerPos(dp), 4000.0f, 120);
        }
        
        ENEMY_NEXT_SUB_STEP();
    }
    
    enSetPath(dp, enGetPlayerPos(dp), &dp->scp->pos);
    
    enMoveAngle(&dp->path, enSCUGetRotSpeed());
    dp->scp->rot.y = dp->path.angle;
    
    dp->anim_s = shFloatToInt(4096.0f * enSCUGetWalkSpeed(dp) * enCalcSpeedRate(dp->scp->rot.y, &dp->scp->pos, enGetPlayerPos(dp)));
    
    enSCUAutoRecovery(dp);
    
    t = enSCUCanSeePlayer(dp);
    if ((t == 2) && (dp->anim_loop != 0)) {
        ENEMY_STEP(ENEMY_SCU_STATE_ATTACK);
    } else if ((t == 0) && ((dp->p_dist > enSCUGetFeelRange()) || (enLocalWork.Status & 1))) {
        
        if (enCommunicateTribe(1, &dp->scp->pos) == NULL) {
            
            ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
        } else {
            ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
        }
    } else if ((dp->type & 2) && (dp->p_dist < 750.0f) && (dp->anim_loop != 0) && (enGetMode() >= SH2_BATTLE_LEVEL_EASY)) {
        
        ENEMY_STEP(ENEMY_SCU_STATE_BACKWARD);
    }
    enSCUSoundLife(dp);
}

static void enSCUCtrlBackward(EnLOCAL_DATA* dp) {
    int t;
    if (enCheckDamage(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
        return;
    }
    if (dp->sslv == 0) {
        enSCUAnimeSet(dp, 1);
        enSCUGetWalkSpeed(dp);
        enAnimeReverse(dp);
        enInitPath(&dp->path, dp->scp->rot.y);
        ENEMY_NEXT_SUB_STEP();
    }
    
    enMoveAngleToPlayer(dp, enSCUGetRotSpeed());
    enSCUAutoRecovery(dp);
    
    t = enSCUCanSeePlayer(dp);
    if ((t == 2) && ((dp->anim_loop >= 2) || (enGetMode() >= 4))) {
       
        ENEMY_STEP(ENEMY_SCU_STATE_ATTACK);
    } else if ((t == 0) && (dp->anim_loop >= 2) && (dp->p_dist > enSCUGetFeelRange())) {
        
        if (enCommunicateTribe(1, &dp->scp->pos) == NULL) {
        
            ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
        } else {
            ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
        }
    } else if ((dp->anim_loop >= 3) && (dp->p_dist > 750.0f)) {
        
        ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
    }
    enSCUSoundLife(dp);
}

static void enSCUCtrlAmbush(EnLOCAL_DATA* dp) {
    int t;
    sceVu0FVECTOR vec; 
    short px; short pz; 
    float a; float d; 
    EnAMBUSH_DATA* pa = dp->scu.ambush; 
    if (enCheckDamage(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
        return;
    }
    switch (dp->sslv) {
        case 0:
            enSCUAnimeSet(dp, 1);
            enInitPath(&dp->path, dp->scp->rot.y);
            ENEMY_NEXT_SUB_STEP();
            break;
        case 1:
        case 2:
            vec[0] = pa->pos_x;
            vec[2] = pa->pos_z;
            vec[1] = dp->scp->pos.y;
            enSetPath(dp, vec, &dp->scp->pos);
            if (dp->type & 2) {
                if ((dp->sslv == 1) && (enCalcAngleDifference(dp->path.markangle, dp->scp->rot.y) > QUARTER_TURN)) {
                    
                    enInitPath(&dp->path, PI + dp->scp->rot.y);
                    ENEMY_SUB_STEP(2);
                    return;
                }
                if ((dp->sslv == 2) && (enCalcAngleDifference(dp->path.markangle, dp->scp->rot.y) < QUARTER_TURN)) {
                    
                    enInitPath(&dp->path, dp->scp->rot.y);
                    ENEMY_SUB_STEP(1);
                    return;
                }
            }

            enMoveAngle(&dp->path, enSCUGetRotSpeed());
            a = dp->path.angle;
            if (dp->sslv == 1) {
                dp->scp->rot.y = a;
            } else {
                dp->scp->rot.y = shAngleRegulate(PI + a);
            }
            enSCUGetWalkSpeed(dp);
            if (dp->sslv == 2) dp->anim_s = -dp->anim_s;
            d = shVectorDistXz_reverse(vec, &dp->scp->pos);
            if (d < 50.0f) {
                enSCUAnimeSet(dp, 2);
                shVectorCopyXyz(&dp->scp->pos, vec);
                enInitPath(&dp->path, dp->scp->rot.y);
                dp->sslv = 3;
            } else if (d > 1250.0f) {
                ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
            }
            break;
        
        case 3:
            dp->path.markangle = shAngleRegulate(pa->dir + (0.5f * shAngleRegulate(enGetPlayerDirection(dp) - pa->dir)));
            
            enMoveAngle(&dp->path, enSCUGetRotSpeed());
            dp->scp->rot.y = dp->path.angle;
            
            shScaleVector(vec, enGetPlayerPos(dp), 0.02f);
            px = shFloatToInt(vec[0]);
            pz = shFloatToInt(vec[2]);
            if ((px < pa->pl_x_min) || (pz < pa->pl_z_min) ||
                (px > pa->pl_x_max) || (pz > pa->pl_z_max)) {
                
                ENEMY_STEP(ENEMY_SCU_STATE_WANDER);
                return;
            }
            if (dp->anim_n == -1) {
                enSCUAnimeReset(dp, 2);
                enAddHP(dp, 10.0f);
                dp->anim_loop++;
            }
            break;
    }
    enSCUAutoRecovery(dp);
    
    t = enSCUCanSeePlayer(dp);
    if ((t == 2) && dp->anim_loop) {
        ENEMY_STEP(ENEMY_SCU_STATE_ATTACK);
    } else if ((t == 1) && (dp->sslv <= 2)) {
       
        ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
    }
}

static void enSCUCtrlWaitCar(EnLOCAL_DATA* dp) {
    if (dp->sslv == 0) {
        enSetSize(dp, 250.0f, 200.0f, 100.0f, 200.0f);
        enSCUAnimeSet(dp, 24);
        enFlagSetRotFloor(dp);
        enFlagResetMoved(dp);
        dp->flag |= (1 << 3);
        dp->lie = 0;
        ENEMY_NEXT_SUB_STEP();
    }
    if (dp->p_dist < 2000.0f) {
        dp->scp->rot.y = enGetPlayerDirection(dp);
        enFlagSetMoved(dp);
        dp->flag &= ~(1 << 3);
        dp->type &= ~(1 << 3);
        ENEMY_STEP(ENEMY_SCU_STATE_CRAWL);
    }
}

#line 898
static void enSCUCtrlCrawl(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec; // r29+48
    int t; // r17
    if (enCheckDamage(dp)) {
        if (dp->sslv == 2 || dp->sslv <= 0) {
            enResetDamage(dp);
        } else if (enCheckSpray(dp)) {
            enReduceHP(dp);
            enSCUAnimeSet(dp, 24);
            enSetTimer(dp, 180);
            dp->sslv = 6;
        } else {
            enReduceHP(dp);
            enSCUAnimeSet(dp, 26);
            enSetHitBack(dp);
            if (enCheckInstantDeath(dp)) {
                enKillCountUp(dp);
                ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                return;
            }
            dp->sslv = 5;
            enSetTimer(dp, 10);
        }
    }
    switch (dp->sslv) {
        case -1:
            enFlagSetNoDamage(dp);
            enSCUAnimeSet(dp, 29);
            enSetNewSize(dp, 250.0f, 200.0f, 100.0f, 200.0f);
            dp->sslv--;
            break;
        case -2:
            if (dp->anim_n == -1) {
                dp->sslv = 0;
            }
            break;
        case 0:
            enSCUAnimeSet(dp, 28);
            if (!(dp->type & (1 << 4)) && (dp->endurance < dp->endurance_max)) {
                
                enFlagSetLieDown(dp);
            } else {
                enFlagResetLieDown(dp);
            }
            enFlagResetNoDamage(dp);
            enFlagSetRotFloor(dp);
            enInitPath(&dp->path, dp->scp->rot.y);
            shSinCosV_Scale(vec, dp->scp->rot.y + shSway1f(-QUARTER_TURN, 0.5f), 1000.0f);
            
            shAddVector(dp->scu.target, (float*) &dp->scp->pos, vec);
            dp->lie = 0;
            enSCUSoundCrawlInit(dp);
            enSetTimer(dp, (int) (180.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
            dp->flag |= (1 << 9);
            dp->sslv++;
        case 1: /* fallthrough */
            enSCUSoundCrawl(dp);
            if (shVectorDistXz((float*) &dp->scp->pos, dp->scu.target) < 400.0f || shRandF() < 0.002f) {
            
                shSinCosV_Scale(vec, dp->scp->rot.y + shSway1f(-QUARTER_TURN, 0.5f), 1000.0f);
                
                shAddVector(dp->scu.target, (float*) &dp->scp->pos, vec);
            }
            t = enSCUCanSeePlayer(dp);
            if ((enCheckFinishedByHuman(dp)) &&
                (dp->p_dist < 1000.0f)) {
                dp->anim_loop = 0;
                enAnimePause(dp);
                enSetTimer(dp, (int) (180.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
                dp->sslv = 3;
            } else {
                if (enReduceTimer(dp) <= 0) {
                    if (((t == 2 || shRandF() < 0.02f || enSCUCheckAmbush(dp))) && (((dp->type & (1 << 4)) == 0)) && (dp->type != -1) && (enSCUCheckUpper(dp) == 0)) {
                        
                        

                        if (enGetMode() == SH2_BATTLE_LEVEL_BEGINNER) {
                        
                            dp->scp->battle.hp = dp->scp->battle.hp_rate = 0.0f;
                            enKillCountUp(dp);
                            ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                            break;
                        }
                        enSCUAnimeSet(dp, 22);
                        enFlagResetRotFloor(dp);
                        enFlagResetLieDown(dp);
                        enFlagSetNoDamage(dp);
                        enSetNewSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
                        enAddHP(dp, 10.0f);
                        dp->sslv = 2;
                    } else if (shRandF() < 0.1f) {
                        enSCUAnimeSet(dp, 24);
                        enSetTimer(dp, (int) (180.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
                        dp->sslv = 4;
                    } else {
                        dp->anim_loop = 0;
                        enAnimePause(dp);
                        enSetTimer(dp, (int) (180.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
                        dp->sslv = 3;
                        enAddHP(dp, 10.0f);
                    }
                    break;
                }
                if ((dp->type & (1 << 4)) && (dp->p_dist < 2000.0f) &&
                    !enSCUCheckUpper(dp)) {
                    enSCUAnimeSet(dp, 22);
                    dp->type &= ~(1 << 4);
                    enFlagResetRotFloor(dp);
                    enFlagResetLieDown(dp);
                    enFlagSetNoDamage(dp);
                    enSetNewSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
                    dp->sslv = 2;
                    break;
                }
                    
                if (enSetPath(dp, dp->ins.rot_add, &dp->scp->pos)) {
                    shSinCosV_Scale(vec, dp->path.markangle, 1000.0f);
                    shAddVector(dp->scu.target, (float*) &dp->scp->pos, vec);
                    dp->path.timer = 0;
                }
                
                enMoveAngle(&dp->path, enSCUGetRotSpeed());
                shSinCosV_Scale(dp->vec, dp->scp->rot.y = dp->path.angle, enSCUGetCrawlSpeed(dp));
            }
            break;
        case 2:
            if (dp->anim_n == -1) {
                enResetDamage(dp);
                enFlagResetNoDamage(dp);
                if (enSCUCanSeePlayer(dp) <= 0) {
                    ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
                } else {
                    ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
                }
                dp->flag &= ~(1 << 9);
            }
            break;
        case 3:
            if ((enReduceTimer(dp) <= 0) && (enCheckFinishedByHuman(dp) == 0)) {
                t = enSCUCanSeePlayer(dp);
                if (((t == 2 || dp->p_dist < 1000.0f || dp->scp->battle.hp == dp->scp->battle.hp_max)) && 
                    ((dp->type != -1))                               && 
                    !(dp->type & (1 << 4))                           && 
                    (enSCUCheckUpper(dp) == 0)) {
                    #line 1042
                    if (enCheckFinishedByHuman(dp)) break;


                    #line 1046
                    if (enGetMode() == SH2_BATTLE_LEVEL_BEGINNER) {
                    
                        enSCUAnimeSet(dp, 26);
                        dp->scp->battle.hp = dp->scp->battle.hp_rate = 0.0f;
                        enKillCountUp(dp);
                        ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                        break;
                    }
                        
                    enSCUAnimeSet(dp, 22);
                    enFlagResetRotFloor(dp);
                    enFlagSetNoDamage(dp);
                    enFlagResetLieDown(dp);
                    enSetNewSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
                    enAddHP(dp, 10.0f);
                    dp->sslv = 2;
                } else if (shRandF() < 0.1f) {
                    enSCUAnimeSet(dp, 24);
                    enSetTimer(dp, (int) (120.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
                    dp->sslv = 4;
                } else {
                    dp->sslv = 0;
                }
            }
            break;
        case 4:
            if (enReduceTimer(dp) <= 0) {
                enAddHP(dp, 10.0f);
                if (((100.0f * shRandF()) < dp->scp->battle.hp_rate) && 
                    (enCheckFinishedByHuman(dp) == 0)) {
                    dp->sslv = 0;
                } else {
                    enSCUAnimeSet(dp, 26);
                    enSetTimer(dp, (int) (180.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
                    dp->sslv = 3;
                }
            }
            break;
        case 5:
            if (dp->hb_s == 0.0f && enReduceTimer(dp) <= 0) {
                ENEMY_STEP(ENEMY_SCU_STATE_DOWN);
                dp->flag &= ~(1 << 9);
            }
            break;
        case 6:
            if (enReduceTimer(dp) <= 0) {
                enSCUAnimeSet(dp, 26);
                enSetTimer(dp, (int) (180.0f * (1.0f + shSway1f(-0.5f, 0.5f))));
                dp->sslv = 3;
            }
            break;
    }
    enSCUAutoRecovery(dp);
}

static void enSCUCtrlAttack(EnLOCAL_DATA* dp) {
    if (enCheckDamage(dp)) {
        ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
        return;
    }
    switch (dp->sslv) {
        case 0:
            if (shRandF() < enSCUGetAttackProbability(dp)) {
                enSCUAnimeReset(dp, 3);
                enSCUGetAttackSpeed(dp);
                enFlagSetCritical(dp);
                enAttackStart(dp);
                ENEMY_NEXT_SUB_STEP();
            } else {
                if (dp->anim == 2) {
                    enSCUSetMoveCount(dp);
                    dp->anim_n = 0;
                } else {
                    enSCUAnimeReset(dp, 2);
                }
                ENEMY_SUB_STEP(2);
            }
            break;
        case 1:
            enMoveAngleToPlayer(dp, enSCUGetAimingSpeed());
            
            enAttackCheck(dp, 36);
            if (dp->anim_n == -1) {
                enFlagResetCritical(dp);
                if ((shRandF() < enSCUGetRepertAttackProbability()) && (enSCUCanSeePlayer(dp) == 2)) {
                    
                   
                    ENEMY_SUB_STEP(0);
                } else
                    if (dp->type & 2) {
                        if ((enGetPlayerDistance(dp) < 750.0f) && (enGetMode() >= SH2_BATTLE_LEVEL_EASY)) {
                            
                            ENEMY_STEP(ENEMY_SCU_STATE_BACKWARD);
                        } else {
                            ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
                        }
                } else {
                    ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
                }
            }
            
            break;
        case 2:
            enSCUSoundLife(dp);
            if (dp->anim_n == -1) {
                if (dp->type & 2) {
                    if (enGetPlayerDistance(dp) < 750.0f) {
                        ENEMY_SUB_STEP(0);
                    } else {
                        ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
                    }
                } else {
                    ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
                }
            }
            break;
    }
    enSCUAutoRecovery(dp);
}

static void enSCUCtrlDamage(EnLOCAL_DATA* dp) { // @note: missing a nop at the end
    float d;
    switch (dp->sslv) {
        case 0:
            d = enReduceHP(dp);
            if (enCheckSpray(dp)) {
                if (enGetSprayPower()) {
                    ENEMY_STEP(ENEMY_SCU_STATE_CRAWL);
                    dp->sslv = -1; // ???
                } else {
                    ENEMY_STEP(ENEMY_SCU_STATE_CONFUSE);
                }                
                break;
            }
            if ((d <= 0.0f) || ((d < 100.0f) && (shRandF() > (0.8f + (0.002f * d))))) {
                
                enSCUAnimeReset(dp, enGetDownMotion(dp));
            } else {
                enSCUAnimeReset(dp, enGetDamageMotion(dp));
            }
            if ((dp->anim >= 14) && (dp->anim < 22)) {
                dp->lie = enGetLieDirection(dp->anim);
                enSetNewSize(dp, 250.0f, 200.0f, 100.0f, 200.0f);
                ENEMY_SUB_STEP(2);
            } else {
                ENEMY_SUB_STEP(1);
            }
            enSetHitBack(dp);
            break;
        case 1:
            if ((dp->anim_n == -1) && (dp->hb_s == 0.0f)) {
                ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
            } else if (enCheckDamage(dp)) {
                ENEMY_SUB_STEP(0);
            }
            break;
        case 2:
            if (enCheckDamage(dp)) {
                enReduceHP(dp);
            }
            if (dp->anim_n == -1) {
                if (dp->type == 32) {
                    dp->scp->battle.hp = 0.0f;
                    dp->scp->battle.hp_rate = 0.0f;
                    dp->endurance = 0.0f;
                    enKillCountUp(dp);
                    SET_GAME_FLAG(GAME_FLAG_41);
                    enSCUAnimeSet(dp, 32);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                } else {
                    ENEMY_STEP(ENEMY_SCU_STATE_DOWN);
                }
                
            }
            break;
    }
}

static void enSCUCtrlConfuse(EnLOCAL_DATA* dp) {
    if (enCheckDamage(dp)) {
        if (enCheckSpray(dp)) {
            ENEMY_SUB_STEP(0);
        } else {
            ENEMY_STEP(ENEMY_SCU_STATE_DAMAGE);
            return;
        }
    }
    if (dp->sslv == 0) {
        enReduceHP(dp);
        enSCUAnimeSet(dp, 2);
        ENEMY_NEXT_SUB_STEP();
    }
    if ((dp->sslv == 1) && (dp->anim_n == -1)) {
        ENEMY_NEXT_SUB_STEP();
        enSetTimer(dp, 600 - (enGetMode() * 90));
    } else if ((dp->sslv == 2) && (enReduceTimer(dp) <= 0)) {
        ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
    } 
}

static void enSCUCtrlDown(EnLOCAL_DATA* dp) {
    switch (dp->sslv) {
        case 0:
            enFlagSetRotFloor(dp);
            enFlagSetLieDown(dp);
            enSetNewSize(dp, 250.0f, 200.0f, 100.0f, 200.0f);
            if (enCheckDeath(dp)) {
                enFlagResetMoved(dp);
                if (!(enCheckAimedByHuman(dp)) || (enCheckInstantDeath(dp))) {
                    enKillCountUp(dp);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                } else {
                    enSCUSetDc(dp);
                    ENEMY_SUB_STEP(4);
                }
                break;
            }
            enSCUSetDownTime(dp);
            if ((dp->scp->en_first_status == 3) || (dp->scp->en_first_status == 4)) {
                
                
                dp->timer += enCalcTimer(600);
            }
            ENEMY_NEXT_SUB_STEP();
            break;
        case 1:
            if (enCheckDamage(dp)) {
                enSCUAnimeReset(dp, dp->lie + 26);
                enReduceHP(dp);
                enSetHitBack(dp);
                if (enCheckDeath(dp)) {
                    enFlagResetMoved(dp);
                    if (!(enCheckAimedByHuman(dp)) || (enCheckInstantDeath(dp))) {
                        enKillCountUp(dp);
                        ENEMY_STEP(ENEMY_SCU_STATE_DYING);                       
                    } else {
                        enSCUSetDc(dp);
                        ENEMY_SUB_STEP(4);
                    }
                    break;
                }
                ENEMY_SUB_STEP(3);
                enSetTimer(dp, 90);
            } else if ((enReduceTimer(dp) <= 0) && !(enCheckFinishedByHuman(dp))) {
                if (enGetMode() == SH2_BATTLE_LEVEL_BEGINNER) {
                    
                    dp->scp->battle.hp = dp->scp->battle.hp_rate = 0.0f;
                    enKillCountUp(dp);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                    break;
                }
                
                enAddHP(dp, 50.0f);
                if (((dp->lie == 0) && (((shRandF() < enSCUGetCrawlProbability())) || (dp->type == -1))) || (enSCUCheckUpper(dp))) {
                    
                    
                    ENEMY_STEP(ENEMY_SCU_STATE_CRAWL);
                    break;
                }
                enSCUAnimeSet(dp, dp->lie + 22);
                enFlagResetRotFloor(dp);
                enFlagResetLieDown(dp);
                enFlagSetNoDamage(dp);
                enSetNewSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
                ENEMY_SUB_STEP(2);
            } else if ((dp->flag & (1 << 13)) && !(enCheckFinishedByHuman(dp))) {
                if (dp->lie == 0 && (shRandF() < enSCUGetCrawlProbability())) {
                    if (dp->anim == 24) {
                        enSCUAnimeReset(dp, 26);
                        enSetTimer(dp, 60);
                        ENEMY_SUB_STEP(5);
                    } else {
                        ENEMY_STEP(ENEMY_SCU_STATE_CRAWL);
                    }                
                    break;                    
                }
                if ((dp->anim >= 24) && (dp->anim < 26)) {
                    if (((100.0f * shRandF()) > dp->scp->battle.hp_rate)) {
                        
                        enSCUAnimeReset(dp, dp->lie + 26);
                        enAddHP(dp, 10.0f);                        

                    }
                } else if ((200.0f * shRandF()) < (100.0f + dp->scp->battle.hp_rate)) {                     
                    
                    enSCUAnimeSet(dp, dp->lie + 24);
                } else {
                    enAddHP(dp, 10.0f);
                }                    
            } 
            
            break;
        case 2:
            if (dp->anim_n == -1) {
                enResetDamage(dp);
                enFlagResetNoDamage(dp);
                if (enSCUCanSeePlayer(dp) <= 0) {
                    ENEMY_STEP(ENEMY_SCU_STATE_PRECAUTION);
                } else {
                    ENEMY_STEP(ENEMY_SCU_STATE_CHASE);
                }
            }
            break;
        case 3:
            if (enCheckDamage(dp)) {
                enReduceHP(dp);
                enSetHitBack(dp);
                if (enCheckDeath(dp)) {
                    enFlagResetMoved(dp);
                    if (!(enCheckAimedByHuman(dp)) || (enCheckInstantDeath(dp))) {
                        enKillCountUp(dp);
                        ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                    } else {
                        enSCUSetDc(dp);
                        ENEMY_SUB_STEP(4);
                    }
                    break;
                }
                if (enCheckInstantDeath(dp)) {
                    enKillCountUp(dp);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                } else {                    
                    enSetTimer(dp, 90);
                }
            } else if ((dp->hb_s == 0.0f) && (enReduceTimer(dp) <= 0)) {
                if (enGetMode() == SH2_BATTLE_LEVEL_BEGINNER) {
                    
                    dp->scp->battle.hp = dp->scp->battle.hp_rate = 0.0f;
                    enKillCountUp(dp);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                    break;
                }
                
                if (dp->type == -1) {
                    ENEMY_SUB_STEP(1);
                    break;
                }
                if (enCheckFinishedByHuman(dp)) {
                    ENEMY_SUB_STEP(6);
                    break;
                }
                if (enSCUCheckUpper(dp)) {
                    enKillCountUp(dp);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                    break;
                }
                enSCUAnimeSet(dp, dp->lie + 22);
                enAddHP(dp, 50.0f);
                enFlagResetRotFloor(dp);
                enFlagResetLieDown(dp);
                enFlagSetNoDamage(dp);
                enSetNewSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
                ENEMY_SUB_STEP(2);
            }
            break;
        case 4:
            if (enCheckDamage(dp)) {
                enReduceHP(dp);
                enSetHitBack(dp);
                dp->hb_s *= shIntToFloat(dp->scu.dcm - dp->scu.dc) / (dp->scu.dcm + 1);
                if ((++dp->scu.dc >= dp->scu.dcm) || enCheckInstantDeath(dp)) {
                    enKillCountUp(dp);
                    ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                } else 
                    
                    enSetTimer(dp, 200);                
            } else if (enReduceTimer(dp) <= 0) {
                enKillCountUp(dp);
                ENEMY_STEP(ENEMY_SCU_STATE_DYING);
            }
            break;
        case 5:
            if (enCheckDamage(dp)) {
                enReduceHP(dp);
                enSetHitBack(dp);
                if (enCheckDeath(dp)) {
                    enFlagResetMoved(dp);
                    if (!(enCheckAimedByHuman(dp)) || (enCheckInstantDeath(dp))) {
                        enKillCountUp(dp);
                        ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                        break;
                    }
                    enSCUSetDc(dp);
                    ENEMY_SUB_STEP(4);
                    break;
                }
                enSetTimer(dp, 90);
                ENEMY_SUB_STEP(3);
            } else if (enReduceTimer(dp) <= 0) {
                ENEMY_STEP(ENEMY_SCU_STATE_CRAWL);
            }
            break;
        case 6:
            if (enCheckDamage(dp)) {
                enReduceHP(dp);
                enSetHitBack(dp);
                if (enCheckDeath(dp)) {
                    enFlagResetMoved(dp);
                    if (!enCheckAimedByHuman(dp) || enCheckInstantDeath(dp)) {
                        enKillCountUp(dp);
                        ENEMY_STEP(ENEMY_SCU_STATE_DYING);
                    } else {
                        enSCUSetDc(dp);
                        ENEMY_SUB_STEP(4);
                    }
                    break;
                }
                enSetTimer(dp, 90);
                ENEMY_SUB_STEP(3);
            } else if (!enCheckFinishedByHuman(dp)) {
                enSCUAnimeSet(dp, dp->lie + 22);
                enAddHP(dp, 50.0f);
                enFlagResetRotFloor(dp);
                enFlagResetLieDown(dp);
                enFlagSetNoDamage(dp);
                enSetNewSize(dp, 150.0f, 800.0f, 750.0f, 750.0f);
                ENEMY_SUB_STEP(2);
            }
            break;
    }
}

static int enSCUCanSeePlayer(EnLOCAL_DATA* dp) {
    float* ppos = enGetPlayerPos(dp);
    float dist; float a;
    int wcd = enGetWorldCondition();
    dist = enCheckPath2(dp, ppos, &dp->scp->pos);
    if (dist >= 0.0f) {
        if ((enGetMode() >= SH2_BATTLE_LEVEL_NORMAL) && (dp->p_dist < enSCUGetAttackRange())) {
            
            
            a = enCalcDirection(ppos, &dp->scp->pos);
            a = enCalcAngleDifference(a, dp->scp->rot.y);
            if (a < enSCUGetAttackAngle()) return 2;            
        }
        if ((wcd >= 2) && (enCheckSeeLight(dp)) && !(enLocalWork.Status & 1)) {
            
            return 1;
        }
        return 0;
    }
    dist = dp->p_dist;
    switch (wcd) {
        case 0:
            if (dist > 5000.0f) return 0;           
            break;
        case 1:
            if (dist > 3000.0f) return 0;            
            break;
        case 2:
        case 3:
            if (dist > 4000.0f) return 0;
            break;
        case 4:
            if (dist > 1000.0f) return 0;            
            break;
    }
    a = enCalcDirection(ppos, &dp->scp->pos);
    a = enCalcAngleDifference(a, dp->scp->rot.y);
    if ((a < enSCUGetAttackAngle()) && (dist < enSCUGetAttackRange()) && !(enCheckNoDamageHuman(dp))) 
        return 2;
    if ((wcd >= 2) && (enCheckSeeLight(dp))) return 1;
    
    if (a > TO_RAD(70)) return 0;
    return !(enLocalWork.Status & 1);

}

static int enSCUCheckAmbush(EnLOCAL_DATA* dp) { // @note: not line matched
    EnAMBUSH_DATA* pa = ambush_data[enGetPlace()]; 
    int num_max = ambush_num[enGetPlace()];
    int i; 
    float px; float pz; 
    float* ppos; 
    sceVu0FVECTOR pos; 
    if (!(dp->type & 4) || (enGetMode() < SH2_BATTLE_LEVEL_HARD) || (num_max == 0) || (pa == NULL)) 
        return 0;
    ppos = enGetPlayerPos(dp);
    px = ppos[0];
    pz = ppos[2];
    for (i = 0; i < num_max; i++, pa++) {
        if ((px >= pa->pl_x_min) && (pz >= pa->pl_z_min) && (px <= pa->pl_x_max) && (pz <= pa->pl_z_max)) {
    
            pos[0] = pa->pos_x;
            pos[2] = pa->pos_z;
            if (shVectorDistXz_reverse(pos, &dp->scp->pos) <= 1250.0f) {
                dp->scu.ambush = pa;
                return 1;   
            }
        }
    }
    return 0;
}

static int enSCUCheckUpper(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR pos1; sceVu0FVECTOR pos2;
    shVectorCopy(pos1, &dp->scp->pos);
    shVectorCopy(pos2, &dp->scp->pos);
    pos1[1] -= 1300.0f;
    pos2[1] -= 50.0f;
    if (enCheckHitEyes(dp, pos1, pos2) >= 0.0f) {
        return 1;
    }
    return 0;
}

static void enSCUAnimeSet(EnLOCAL_DATA* dp, int anim) {
    if (anim == dp->anim) {
        if (anim == 26) return;
        enAnimeRestart(dp);
        dp->anim_s = 4096;
        dp->anim_loop = 0;
        if (anim == 2) {
            enSCUSetMoveCount(dp);
        }        
        return;
    } 
   
    FJ_ASSERT_ON_LINE(anim >= 0 && anim < sizeof(EnSCUAnime) / sizeof(EnANIME_DATA), 1580);
    if (anim == 28) {
        dp->flag |= (1 << 15);
    }
    enAnimeSet(dp, anim, EnSCUAnime[anim].Anime);
    if (anim == 28) {
        dp->flag &= ~(1 << 15);
    }
    if (anim == 2) {
        enSCUSetMoveCount(dp);
    }    
}

static void enSCUAnimeReset(EnLOCAL_DATA* dp, int anim) {    
    
    FJ_ASSERT_ON_LINE(anim >= 0 && anim < sizeof(EnSCUAnime) / sizeof(EnANIME_DATA), 1597);
    enAnimeSet(dp, anim, EnSCUAnime[anim].Anime);
    if (anim == 2) {
        enSCUSetMoveCount(dp);
    }
}

static void enSCUAnimeExec(EnLOCAL_DATA* dp) {
    int of = dp->anim_n; sceVu0FVECTOR pos; sceVu0FVECTOR vec;
    enAnimeExec(dp, EnSCUAnime, 5002);
    if ((dp->anim_n == -1) || (dp->flag & 1)) return;
    if ((dp->anim >= 14 && dp->anim <= 21) ||
        (dp->anim == 29)) {
        
        enSetTrans(dp);
    } else if ((dp->anim >= 11) &&
               (dp->anim < 13)) {
        enSetTransWalk(dp);
    } else if (dp->anim == 3) {                  
        
        if ((dp->anim_step <= 1) && (dp->anim_n > 24000)) {
            
            shVectorCopy(pos, &dp->scp->pos);
            pos[1] -= 700.0f;
            shSinCosV_Scale(vec, dp->scp->rot.y, BgIsOut(0) ? 2500.0f : 1250.0f);
            
            vec[1] += (0.5f * (enGetPlayerPos(dp)[1] - dp->scp->pos.y));
            enEfctPoisonFog(pos, vec);
            if (dp->anim_n > 48000) {
                dp->anim_step = 2;
            }
        } 
    } else if (dp->anim == 1) {
        
        enSetTransWalk(dp);
        
        if (((dp->anim_s > 0) && (((of < 4800) && (dp->anim_n >= 4800)) || ((of < 43200) && (dp->anim_n >= 43200)))) ||
            ((dp->anim_s < 0) && (((of > 2400) && (dp->anim_n <= 2400)) || ((of > 38400) && (dp->anim_n <= 38400))))) {
            
            
            
            
            
            
            
            
            
            if (enCheckWater(dp)) {
                enSoundCall(18808, 1.0f, &dp->scp->pos);
            } else if (dp->flag & (1 << 12)) {
                enSoundCall3D(12019, 1.0f, &dp->scp->pos);
            } else {
                enSoundCall(12019, 1.0f, &dp->scp->pos);
            }
            shEnemySCU_EffectFoot(dp->scp, (dp->anim_n < 38400) ? 0 : 1);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUAutoRecovery);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUGetWalkSpeed);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUGetCrawlSpeed);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUGetFeelRange);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUGetAttackRange);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUGetAttackAngle);

static float enSCUGetAttackProbability(EnLOCAL_DATA* dp) {
    float attack_rate[5] = { 0.2f, 0.5f, 0.7f, 0.8f, 1.0f };
    int m;
    
    
    
    
    
    m = enGetMode();
    if (BgIsOut(0) && (dp->type != 32)) return 1.0f;
    if ((m <= SH2_BATTLE_LEVEL_NORMAL) && (enCheckPlayerBulletEmpty())) {
        return 0.2f * attack_rate[m];
    }
    return attack_rate[m];
}

static float enSCUGetRepertAttackProbability(void) {
    float attack_rate[5] = { 0.0f, 0.0f, 0.2f, 0.5f, 0.99f };

    
    
    
    
    
    return attack_rate[enGetMode()];
}

static float enSCUGetAttackSpeed(EnLOCAL_DATA* dp) {
    float speed_rate[5] = { 0.5f,
                            0.5f,
                            0.6f,
                            0.8f,
                            1.0f };
    float r;

    r = speed_rate[enGetMode()];
    r *= (0.75f + (dp->scp->battle.hp_rate / 400.0f));
    dp->anim_s = shFloatToInt(4096.0f * r);
    return r;
}

static float enSCUGetRotSpeed(void) {
    float rot_rate[5] = { 0.5f,
                          0.7f,
                          1.0f,
                          1.2f,
                          1.5f };


    return TO_RAD(3) * rot_rate[enGetMode()];
}

static float enSCUGetAimingSpeed(void) {
    float speed_rate[5] = { 0.0f,
                            0.1f,
                            0.3f,
                            0.7f,
                            1.0f };
    
    
    float speed_rate2[5] = { 0.0f,
                             0.0f,
                             0.1f,
                             0.5f,
                             1.0f };

    
    if (BgIsOut(0)) {
        return TO_RAD(3) * speed_rate[enGetMode()];
    }
    return TO_RAD(3) * speed_rate2[enGetMode()];

}

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUSetDownTime);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUGetCrawlProbability);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUSetMoveCount);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUSetDc);

INCLUDE_ASM("asm/nonmatchings/Enemy/en_scu", enSCUSoundLife);

static void enSCUSoundCrawlInit(EnLOCAL_DATA* dp) {
    dp->scu.count = 0;
}

static void enSCUSoundCrawl(EnLOCAL_DATA* dp) {
    if ((dp->scu.count -= shGetDF()) <= 0) {
        dp->scu.count = enCalcTimer(20);
        
        if (dp->flag & (1 << 12)) {
            s_char r = shFloatToInt(8.0f * shRandF()); // r3
            if (r >= 6) {
                enSoundCall3D(0, 1.0f, &dp->scp->pos);
            } else {
                enSoundCall(r + 12009, 1.0f, &dp->scp->pos);
            }
        } else {
            
            enSoundCall(shFloatToInt(6.0f * shRandF()) + 12009, 1.0f, &dp->scp->pos);
        }
        
    }
}
