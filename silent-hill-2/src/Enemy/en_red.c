#include "Enemy/en_red.h"
#include "Enemy/en_common.h"
#include "Font/fj_man.h"
#include "SH2_common/sh_vu0.h"
#include "sce/libvu0.h"
#include "SH2_common/sh2dt.h"
#include "Event/event.h"
#include "Chacter/sh2_battle_list.h"

#include "vec.h"

// @todo: migrate data & massive clean-up

extern /* static */ EnANIME_DATA EnREDAnime[11]; 

static sceVu0FVECTOR ap_boss_point[3]; // size: 0x30, address: 0x2AA9D0
static sceVu0FVECTOR ap_boss_end_point[6]; // size: 0x60, address: 0x2AAA00
static sceVu0FVECTOR hp_roof_pos; // size: 0x10, address: 0x2AAA60

static void enREDCtrlAutomatic(EnLOCAL_DATA* dp);
static void enREDCtrlSleep(EnLOCAL_DATA* dp);
static void enREDCtrlGoPlayable(EnLOCAL_DATA* dp);
static void enREDCtrlEvent(EnLOCAL_DATA* dp);
static void enREDCtrlHand(void);
static void enREDCtrlWander(EnLOCAL_DATA* dp);
static void enREDCtrlChase(EnLOCAL_DATA* dp);
static void enREDCtrlBerserk(EnLOCAL_DATA* dp);
static void enREDCtrlStair(EnLOCAL_DATA* dp);
static void enREDCtrlAttack(EnLOCAL_DATA* dp);
static void enREDCtrlSeize(EnLOCAL_DATA* dp);
static void enREDCtrlConfuse(EnLOCAL_DATA* dp);
static void enREDCtrlBattleEnd(EnLOCAL_DATA* dp);
static void enREDCtrlOnlyWalk(EnLOCAL_DATA* dp);
static void enREDCheckPlayerWeapon(EnLOCAL_DATA* dp);
static int enREDSetDamage(EnLOCAL_DATA* dp);
static int enREDCanSeePlayer(EnLOCAL_DATA* dp);
static int enREDCanSeeCharacter(EnLOCAL_DATA* dp, SubCharacter* scp);
static void enREDAnimeSet(EnLOCAL_DATA* dp, int anim);
static void enREDAnimeReset(EnLOCAL_DATA* dp, int anim);
static void enREDAnimeExec(EnLOCAL_DATA* dp);
static float enREDGetSpeed(EnLOCAL_DATA* dp);
static float enREDGetWalkSpeed(EnLOCAL_DATA* dp);
static float enREDGetAttackSpeed(EnLOCAL_DATA* dp);
static float enREDGetFeelRange(void);
static float enREDGetRotSpeed(void);
static void enREDSetSlowTime(EnLOCAL_DATA* dp);
static void enREDSetMoveCount(EnLOCAL_DATA* dp);
static void enREDSoundLife(EnLOCAL_DATA* dp);

void enREDInitData(EnLOCAL_DATA* dp) {
    float vitarity[5] = { 
        1200.0f, // beginner
        3000.0f, // easy
        4000.0f, // normal
        5000.0f, // hard
        7000.0f, // extra
    };  
    float endurance[5] = {
        500.0f,  // beginner
        700.0f,  // easy
        1000.0f, // normal
        2000.0f, // hard
        5000.0f, // extra
    };
    int mode = enGetMode();
    float hp; 
    float ep;
    enSetSize(dp, 150.0f, 900.0f, 800.0f, 850.0f);
    dp->weight = 3;
    shCharacterSetWeaponRED(dp->scp, TRUE);

    switch (dp->scp->en_first_status) {
        case 6:
            ENEMY_STEP(1);
            dp->type = 2;
            hp = vitarity[mode];
            ep = endurance[mode] * 0.3f;
            if (mode <= SH2_BATTLE_LEVEL_NORMAL) {
                dp->red.boss_timer = 10800;
            } else {
                dp->red.boss_timer = 18000;
            }
            break;
        case 12:
            ENEMY_MLV(4);
            dp->type = 0;
            enSetHP(dp, 1000000.0f, 1000000.0f);
            shCharacterSetWeaponRED(dp->scp, FALSE);
            enFlagSetMoved(dp);
            return;
        case 15:
            ENEMY_MLV(4);
            dp->type = 1;
            enSetHP(dp, 1000000.0f, 1000000.0f);
            return;
        default:
            ENEMY_STEP(0);
            dp->type = 0;
            hp = 1000000.0f;
            ep = endurance[mode];
            enFlagSetMoved(dp);
            dp->red.attack_count = 2;
            break;
    }
    ENEMY_MLV(1);
    enSetHP(
        dp,
        hp,
        ep
    );
    enREDAnimeSet(dp, 1);
    if (enCheckSleepIn(dp)) {
        enSleepIn(dp);
    }
}

void enREDCtrlMain(EnLOCAL_DATA* dp) {
    void (*enCtrlREDFunc[6])(EnLOCAL_DATA*) = {
        enDummyCtrl,
        enREDCtrlAutomatic,
        enREDCtrlSleep,
        enREDCtrlGoPlayable,
        enREDCtrlEvent,
        enREDCtrlHand
    };
    
    enCtrlREDFunc[dp->mlv](dp);
}

static void enREDCtrlAutomatic(EnLOCAL_DATA* dp) {
    void (*enCtrlREDSubFunc[9])(EnLOCAL_DATA*) = {
        enREDCtrlWander,
        enREDCtrlChase,
        enREDCtrlBerserk,
        enREDCtrlStair,
        enREDCtrlAttack,
        enREDCtrlSeize,
        enREDCtrlConfuse,
        enREDCtrlBattleEnd,
        enREDCtrlOnlyWalk        
    };
    
    
    enSetBattleTarget(dp, 0);
    
    
    enREDCheckPlayerWeapon(dp);
    
    enCtrlREDSubFunc[dp->slv](dp);
    
    if (enReduceTimer(dp) <= 0) {
        if ((dp->endurance += 200.0f * shGetDT()) > dp->endurance_max) {
            dp->endurance = dp->endurance_max;
        }
    }
    if ((dp->type == 2) && (dp->slv != 7)) {
        if ((dp->red.boss_timer -= shGetDF()) <= 0) {
            ENEMY_STEP(7);
            dp->endurance_max *= 1.5f;
        }
    }
    
    enREDAnimeExec(dp);
    
    enMoveExec(dp);
    if ((dp->type != 2) && enCheckSleepIn(dp)) {
        
        enSleepIn(dp);
    }
}

static void enREDCtrlSleep(EnLOCAL_DATA* dp) {
    if (enCheckSleepOut(dp)) {
        enSleepOut(dp);
        ENEMY_STEP(0);
        dp->type = 0;
    }
}

static void enREDCtrlGoPlayable(EnLOCAL_DATA* dp) {
    ENEMY_MLV(1);
    ENEMY_STEP(1);
}

/* static */ void enREDCtrlEvent(EnLOCAL_DATA* dp) {
        
    
    
    
    
    
    
    switch (dp->type) {
        case 0:
            if (dp->sslv == 0) {
                enREDAnimeSet(dp, 10);
                dp->sslv++;
            }
            break;
        case 1:
            if (dp->sslv == 0) {
                enREDAnimeSet(dp, 1);
                enInitPath(&dp->path, -QUARTER_TURN);
                dp->sslv++;
            }
            dp->path.markangle = enCalcDirection(&hp_roof_pos, &dp->scp->pos);
            enMoveAngle(&dp->path, enREDGetRotSpeed());
            dp->scp->rot.y = dp->path.angle;            
            if (shVectorDistXz_reverse(&hp_roof_pos, &dp->scp->pos) < 50.0f) {
                SET_GAME_FLAG(202); // @todo: add define
            }
    }
    
    
    enREDAnimeExec(dp);
    
    enMoveExec(dp);
}

static void enREDCtrlHand(void) {
    return;
}

static void enREDCtrlWander(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec;
    int t;
    if (enCheckDamage(dp)) {
        if (enREDSetDamage(dp)) {
            ENEMY_STEP(7);
            return;
        }
        if (enCheckSpray(dp)) {
            ENEMY_STEP(6);
            return;
        }
    }
    if (dp->sslv == 0) {
        enREDAnimeSet(dp, 1);
        enInitPath(&dp->path, dp->scp->rot.y);
        ENEMY_NEXT_SUB_STEP();
    }
    enREDGetWalkSpeed(dp);
    
    shSinCosV_Scale(&vec, dp->scp->rot.y, 1500.0f);
    shAddVector(&vec, &dp->scp->pos, &vec);
    enSetPath(dp, &vec, &dp->scp->pos);
    enMoveAngle(&dp->path, enREDGetRotSpeed());
    dp->scp->rot.y = dp->path.angle;
    
    t = enREDCanSeePlayer(dp);
    if (t >= 2) {
        ENEMY_STEP(4);
    } else if (t == 1) {
        ENEMY_STEP(1);
    }
    enREDSoundLife(dp);
}

/* static */ void enREDCtrlChase(EnLOCAL_DATA* dp) {
    int t;
    if (enCheckDamage(dp)) {
        if (enREDSetDamage(dp)) {
            ENEMY_STEP(7);
            return;
        }
        if (enCheckSpray(dp)) {
            ENEMY_STEP(6);
            return;
        }
    }
    if (dp->sslv == 0) {
        enREDAnimeSet(dp, 1);
        enInitPath(&dp->path, dp->scp->rot.y);
        ENEMY_NEXT_SUB_STEP();
    }
    enSetPath(dp, enGetPlayerPos(dp), &dp->scp->pos);
    enMoveAngle(&dp->path, enREDGetRotSpeed());
    dp->scp->rot.y = dp->path.angle;
    dp->anim_s = shFloatToInt(4096.0f * enREDGetWalkSpeed(dp) * enCalcSpeedRate(dp->scp->rot.y, &dp->scp->pos, enGetPlayerPos(dp)));    

    
    t = enREDCanSeePlayer(dp);
    if (t == 5) {
        ENEMY_STEP(5);
    } else if (t >= 2) {
        ENEMY_STEP(4);
    } else if ((t == 0) && (dp->type != 2)) {
        ENEMY_STEP(0);
    } else if ((dp->type == 2) && (enGetPlayerPos(dp)[2] > -99300.0f)) {
    
        ENEMY_STEP(3);
    } else if ((dp->type == 2) &&
               (dp->scp->pos.z > -99300.0f) &&
               (enGetPlayerPos(dp)[2] < -99300.0f)) {        
        ENEMY_STEP(3);
        if (dp->scp->pos.x > 99200.0f) {
            dp->sslv = 5;
        } else {
            dp->sslv = 6;
        }
    }
    enREDSoundLife(dp);
}

/* static */ void enREDCtrlBerserk(EnLOCAL_DATA* dp) {
    sceVu0FVECTOR vec;
    float d;
    int t;
    SubCharacter* scp;
    float* pos;
    if (enCheckDamage(dp)) {
        if (enREDSetDamage(dp)) {
            ENEMY_STEP(7);
            return;
        }
        if (enCheckSpray(dp)) {
            ENEMY_STEP(6);
            return;
        }
    }
    if (dp->sslv == 0) {
        enREDAnimeSet(dp, 1);
        enInitPath(&dp->path, dp->scp->rot.y);
        ENEMY_NEXT_SUB_STEP();
    }
    enREDGetWalkSpeed(dp);
    scp = enGetNearCharacter(dp);
    
    pos = &scp->pos;
    shSubVector(vec, &dp->scp->pos, pos);
    d = shVectorLengthXyz(vec);
    if (d < 250.0f) {
        shVectorCopy(vec, pos);
    } else {
        shScaleVector(vec, vec, 250.0f / d);
        shAddVector(vec, pos, vec);
    }
    enSetPath(dp, vec, &dp->scp->pos);
    enMoveAngle(&dp->path, enREDGetRotSpeed());
    dp->scp->rot.y = dp->path.angle;
    
    t = enREDCanSeeCharacter(dp, scp);
    if (t >= 2) {
        ENEMY_STEP(4);
    }
    enREDSoundLife(dp);
}

static void enREDCtrlStair(EnLOCAL_DATA* dp) { // @note: ENEMY_SUB_STEP generate extra nops
    float* target = NULL;
    if (enCheckDamage(dp)) {
        if (enREDSetDamage(dp)) {
            ENEMY_STEP(7);
            return;
        }
        if (enCheckSpray(dp)) {
            ENEMY_STEP(6);
            return;
        }
    }
    if (enGetPlayerPos(dp)[2] < -99400.0f) {
        ENEMY_STEP(1);
        return;
    }
    switch (dp->sslv) {
        case 0:
            enREDAnimeSet(dp, 1);
            enInitPath(&dp->path, dp->scp->rot.y);
            ENEMY_NEXT_SUB_STEP();        
        case 1:
            target = ap_boss_point[1];
            if (shVectorDistXz(target, &dp->scp->pos) < 50.0f) {
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 2:
            target = ap_boss_point[2];
            if (shVectorDistXz(target, &dp->scp->pos) < 50.0f) {
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 3:
            target = enGetPlayerPos(dp);
            break;
        case 4:
            enAttackCheck(dp, (dp->anim == 3) ? (u_char) 44 : (u_char) 45);
            
            if (dp->anim_n == -1) {
                enREDAnimeSet(dp, 1);
                enREDGetWalkSpeed(dp);
                enInitPath(&dp->path, dp->scp->rot.y);
                if (dp->scp->pos.z < -99300.0f) {
                    ENEMY_SUB_STEP(6);
                } else {
                    ENEMY_SUB_STEP(5);
                }
            }
            return;
        case 5:
            target = ap_boss_point[1];
            if (shVectorDistXz(target, &dp->scp->pos) < 50.0f) {
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 6:
            target = ap_boss_point[0];
            if (shVectorDistXz(target, &dp->scp->pos) < 50.0f) {
                ENEMY_STEP(1);
            }
            break;
    }
    if ((dp->sslv < 4) && (dp->p_dist < 1500.0f) &&
        (enCalcAngleDifference(dp->scp->rot.y, enGetPlayerDirection(dp)) < TO_RAD(7)) &&
        (dp->anim_n >= 48000)) {
        if (dp->red.attack_count < 3) {
            enREDAnimeSet(dp, 3);
        } else {
            enREDAnimeSet(dp, 4);
        }
        enAttackStart(dp);
        dp->red.attack_count++;
        ENEMY_SUB_STEP(4);
    }
    enREDGetWalkSpeed(dp);
    dp->path.markangle = enCalcDirection(target, &dp->scp->pos);
    enMoveAngle(&dp->path, enREDGetRotSpeed());
    dp->scp->rot.y = dp->path.angle;
    if ((dp->sslv >= 5) && (dp->p_dist < 500.0f)) {
        ENEMY_STEP(1);
    }
    enREDSoundLife(dp);
}

/* static */ void enREDCtrlAttack(EnLOCAL_DATA* dp) { // not line matched
    int t; // r2
    if (enCheckDamage(dp)) {
        enREDSetDamage(dp);
    }
    switch (dp->sslv) {
        case 0:
            t = enREDCanSeePlayer(dp);
            if (t == 3) {
                enREDAnimeReset(dp, 4);
            } else if (t == 4) {
                enREDAnimeReset(dp, 5);
            } else {
                enREDAnimeReset(dp, 3);
            }
            enFlagSetCritical(dp);
            enAttackStart(dp);
            dp->red.attack_count++;
            dp->sslv++;
            break;
        
        case 1:
            if (dp->anim != 4) {
                enMoveAngleToPlayer(dp, enREDGetRotSpeed());
            }

            enAttackCheck(dp, dp->anim + 0x29);
            if (dp->anim_n == -1) {
                enFlagResetCritical(dp);
                if ((dp->type == 2) && enCheckDeath(dp)) {
                    SET_DP_STATE_LV(dp, 7, 0);
                } else if (enREDCanSeePlayer(dp) >= 2) {
                    dp->sslv = 0;
                } else {
                    if (dp->type == 2) {
                        SET_DP_STATE_LV(dp, 1, 0);
                    } else if (dp->type == 1) {
                        if ((dp->anim == 4) && (enREDCanSeePlayer(dp) < 2)) {
                            dp->type = 0;
                            SET_DP_STATE_LV(dp, 0, 0);
                        } else {
                            SET_DP_STATE_LV(dp, 2, 0);
                        }
                    } else {
                        SET_DP_STATE_LV(dp, 0, 0);
                    }
                }
            }
            break;
    }
    enREDGetAttackSpeed(dp);
}

static void enREDCtrlSeize(EnLOCAL_DATA* dp) {
    int t;
    if (enCheckDamage(dp)) {
        if (enCheckHuggedPlayer()) {
            
            enResetDamage(dp);
        } else if (enREDSetDamage(dp)) {
            ENEMY_STEP(7);
            return;
        }
    }
    switch (dp->sslv) {
        case 0:
            enREDCanSeePlayer(dp);
            enREDAnimeSet(dp, 6);
            enSetNewSize(dp, 250.0f, 900.0f, 800.0f, 850.0f);
            enFlagSetCritical(dp);
            enAttackStart(dp);
            dp->red.attack_count++;
            enInitPath(&dp->path, dp->scp->rot.y);
            ENEMY_NEXT_SUB_STEP();
            break;
        
        case 1:
            dp->path.markangle = enGetPlayerDirection(dp);
            enMoveAngle(&dp->path, TO_RAD(10));
            dp->scp->rot.y = dp->path.angle;
            
            enAttackCheck(dp, 47);
            if (!(dp->flag & (1 << 2))) {
                dp->flag |= (1 << 3);
            }
            if (dp->anim_n == -1) {
                enSetNewSize(dp, 150.0f, 900.0f, 800.0f, 850.0f);
                enFlagResetCritical(dp);
                dp->flag |= (1 << 15);
                if (dp->flag & (1 << 2)) {
                    enREDAnimeSet(dp, 9);
                    ENEMY_SUB_STEP(4);
                } else {
                    enREDAnimeSet(dp, 7);
                    enAttackStart(dp);
                    ENEMY_SUB_STEP(2);
                }
                dp->flag &= ~(1 << 15);
            }
            break;
        
        case 2:
            if (dp->anim_n == -1) {
                enREDAnimeSet(dp, 8);
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 3:
            enAttackCheckHug(dp, 48);
            if (!enCheckHuggedPlayer()) {
                enREDAnimeSet(dp, 9);
                ENEMY_NEXT_SUB_STEP();
            }
            break;
        case 4:
            if (dp->anim_n == -1) {
                dp->flag &= ~(1 << 3);
                if (dp->type == 2) {
                    ENEMY_STEP(1);
                } else if (dp->type == 1) {
                    dp->type = 0;
                    ENEMY_STEP(0);
                } else 
                    ENEMY_STEP(0);
            }
            break;
    }

}

static void enREDCtrlConfuse(EnLOCAL_DATA* dp) {
    EnLOCAL_DATA* tp;
    if (enCheckDamage(dp)) {
        if (enCheckSpray(dp)) {
            if (dp->sslv != 4) {
                ENEMY_SUB_STEP(0);
            }
        } else  {
            if (enREDSetDamage(dp)) {
                ENEMY_STEP(7);
            } else {
                ENEMY_STEP(0);
            }
            return;
        }        
    }
    if (dp->sslv == 0) {
        enReduceHP(dp);
        enREDAnimeSet(dp, 2);
        ENEMY_NEXT_SUB_STEP();
    }
    if (dp->sslv >= 4) {
        tp = dp->red.tp;
        dp->path.markangle = enCalcDirection(&tp->scp->pos, &dp->scp->pos);
        enMoveAngle(&dp->path, enREDGetRotSpeed());
        dp->scp->rot.y = dp->path.angle;
        enAttackCheck(dp, 44);
        if (dp->anim_n == -1) {
            if ((++dp->sslv <= 5) && (shVectorDistXz(&tp->scp->pos, &dp->scp->pos) < 900.0f)) {
                
                enAttackStart(dp);
                enREDAnimeReset(dp, 3);
            } else {
                ENEMY_STEP(0);
            }
        }
        return;
    }
    if ((dp->sslv == 1) && (dp->anim_n == -1)) {
        tp = enGetNearOtherEnemy(dp);
        if ((tp != NULL) && (enGetSprayPower()) && (shFloatAbs(tp->scp->pos.y - dp->scp->pos.y) < 250.0f) && (shVectorDistXz(&tp->scp->pos, &dp->scp->pos) < 900.0f)) {
            
            
            dp->red.tp = tp;
            enAttackStart(dp);
            enREDAnimeSet(dp, 3);
            enInitPath(&dp->path, dp->scp->rot.y);
            ENEMY_SUB_STEP(4);
        } else {
            ENEMY_NEXT_SUB_STEP();
            enSetTimer(dp, 600 - (enGetMode() * 90));
        }
    } else if ((dp->sslv == 2) && (enReduceTimer(dp) <= 0)) {
        ENEMY_STEP(0);
    }
    enREDSoundLife(dp);
}

static void enREDCtrlBattleEnd(EnLOCAL_DATA* dp) {
    float* target;
    if (enCheckDamage(dp)) {
        enResetDamage(dp);
    }
    switch (dp->sslv) {
        case 0:
            enREDAnimeSet(dp, 1);
            enInitPath(&dp->path, dp->scp->rot.y);
            SET_GAME_FLAG(GAME_FLAG_144);
            enSetTimer(dp, 300);
            ENEMY_NEXT_SUB_STEP();
            break;
        case 1:
            enMoveAngleToPlayer(dp, enREDGetRotSpeed());
            if ((enGetPlayerPos(dp)[2] > -99400.0f) && (enREDCanSeePlayer(dp) >= 2)) {
                enREDAnimeSet(dp, 3);
                enAttackStart(dp);
                ENEMY_SUB_STEP(2);
            } else if ((enReduceTimer(dp) <= 0) && (enGetPlayerPos(dp)[2] < -99400.0f)) {
                if (dp->scp->pos.z < -99400.0f) {
                    ENEMY_SUB_STEP(4);
                } else if (dp->scp->pos.z < -99150.0f) {
                    ENEMY_SUB_STEP(5);
                } else {
                    ENEMY_SUB_STEP(6);
                    dp->flag |= (1 << 4);
                }                
            }
            break;
        case 2:
            enReduceTimer(dp);
            enMoveAngleToPlayer(dp, enREDGetRotSpeed());
            enAttackCheck(dp, 44);
            if (dp->anim_n == -1) {
                if ((enGetPlayerPos(dp)[2] > -99400.0f) && (enREDCanSeePlayer(dp) >= 2)) {
                    enREDAnimeSet(dp, 4);
                    enAttackStart(dp);
                    ENEMY_SUB_STEP(3);
                } else {
                    enREDAnimeSet(dp, 1);
                    ENEMY_SUB_STEP(1);
                }
            }
            break;
        case 3:
            enReduceTimer(dp);
            enMoveAngleToPlayer(dp, enREDGetRotSpeed());
            enAttackCheck(dp, 45);
            if (dp->anim_n == -1) {
                if ((enGetPlayerPos(dp)[2] > -99400.0f) && (enREDCanSeePlayer(dp) >= 2)) {
                    enREDAnimeReset(dp, 4);
                    enAttackStart(dp);
                } else {
                    enREDAnimeSet(dp, 1);
                    ENEMY_SUB_STEP(1);
                }
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            enREDGetWalkSpeed(dp); // ok bro
            target = ap_boss_end_point[dp->sslv - 4];
            dp->path.markangle = enCalcDirection(target, &dp->scp->pos);
            enMoveAngle(&dp->path, enREDGetRotSpeed());
            dp->scp->rot.y = dp->path.angle;
            if (dp->sslv >= 9) {
                dp->vec[1] = 500.0f;
            }
            if (shVectorDistXz(target, &dp->scp->pos) < 50.0f) {
                if (dp->sslv <= 8) {
                    if (++dp->sslv == 6) {
                        dp->flag |= (1 << 4);
                    }
                    if (dp->sslv == 9) {
                        dp->flag |= (1 << 1);
                    }
                } else {
                    SET_GAME_FLAG(GAME_FLAG_146);
                }
            }
            break;
    }
}


/* static */ void enREDCtrlOnlyWalk(EnLOCAL_DATA* dp /* r16 */) {
    if (dp->sslv == 0) {
        enREDAnimeSet(dp, true);
        enREDGetWalkSpeed(dp);
    }
}

/* static */ void enREDCheckPlayerWeapon(EnLOCAL_DATA* dp) {
    if (dp->type != 2) {
        switch (enGetPlayerWeapon()) {
            case 0:
            case 1:
            case 5:
            case 4:
                enFlagSetNoDamage(dp);
                break;            
            default:
                enFlagResetNoDamage(dp);
        }
    }
}

/* static */ int enREDSetDamage(EnLOCAL_DATA* dp) {
    enREDSetSlowTime(dp);
    if (dp->type != 2) {
        if ((dp->endurance -= dp->scp->battle.damage, dp->endurance < 0.0f)) dp->endurance = 0.0f;
        dp->scp->battle.damage = 0.0f;        
    } else {
        enReduceHP(dp);
        if (enCheckDeath(dp))
            return 1;
        
    }
    return 0;
}

static int enREDCanSeePlayer(EnLOCAL_DATA* dp) {
    float* ppos = enGetPlayerPos(dp);
    float dist; float a; float a1;  
    int wcd = enGetWorldCondition();
    dist = enCheckPath2(dp, ppos, &dp->scp->pos);
    if (dist >= 0.0f) {
        if ((wcd >= 2) && (enCheckSeeLight(dp))) {
            return 1;
        }
        return 0;
    }
    if (dp->p_dist > enREDGetFeelRange()) return 0;
    if (enCheckNoDamageHuman(dp)) return 1;
    if (!enCheckIntoScreen(dp)) return 1;
    if ((dp->anim == 1) &&
        (dp->anim_n < 48000)) {
        return 1;
    }
    
    dist = shVectorDistXz(&dp->scp->pos, ppos);
    a = enCalcDirection(ppos, &dp->scp->pos);
    a1 = a = shAngleRegulate(a - dp->scp->rot.y);
    a = shFloatAbs(a);
    if ((dp->type == 2) && (dist < 500.0f) && (a < TO_RAD(30))) 
        return 5;    
    if ((dp->red.attack_count >= 3) && (dist < 1500.0f) && (a < TO_RAD(7))) 
        return 3;
    if ((dist < 900.0f) && (a < TO_RAD(10))) return 2;
    if ((dist < 500.0f) && (a1 < TO_RAD(30)) && (a1 > -TO_RAD(40)) && (shRandF() < 0.05f)) 
        return 4;    
    if (enLocalWork.Status & 1) return 0;
    return 1;
}

static int enREDCanSeeCharacter(EnLOCAL_DATA* dp, SubCharacter* scp) {
    float* ppos = &scp->pos;
    float dist; float a; float a1; int wcd; int i; EnFORBIDDENAREA* fa;  
    wcd = enGetWorldCondition();
    dist = enCheckPath2(dp, ppos, &dp->scp->pos);
    if (dist >= 0.0f) return 0;
    dist = shVectorDistXz(&dp->scp->pos, ppos);
    if (dist > enREDGetFeelRange()) return 0;
    
    a = enCalcDirection(ppos, &dp->scp->pos);
    a1 = a = shAngleRegulate(a - dp->scp->rot.y);
    a = shFloatAbs(a);
    if ((dist < 900.0f) && (a < TO_RAD(10))) return 2;
    if ((dist < 1500.0f) && (a < TO_RAD(7))) return 3;
    if ((dist < 500.0f) && (a1 < TO_RAD(30)) && (a1 > -TO_RAD(40)) && (shRandF() < 0.05f)) {
        return 4;
    }
    
    fa = enLocalWork.ForbiddenArea;
    for (i = 0; i < enLocalWork.ForbiddenNum; i++, fa++) {
        if ((ppos[0] >= fa->x0) && (ppos[0] <= fa->x1) &&
            (ppos[2] >= fa->z0) && (ppos[2] <= fa->z1)) {
            return 0;
        }
    }
    
    return 1;
}

static void enREDAnimeSet(EnLOCAL_DATA* dp, int anim) {
    if (anim == dp->anim) {
        enAnimeRestart(dp);
        if (anim == 2) {
            enREDSetMoveCount(dp);
        }
        return;
    } 
    
    FJ_ASSERT_ON_LINE(anim >= 0 && anim < sizeof(EnREDAnime) / sizeof(EnANIME_DATA), 1003);
    enAnimeSet(dp, anim, EnREDAnime[anim].Anime);
    if (anim == 2) {
        enREDSetMoveCount(dp);
    }
}

/* static */ void enREDAnimeReset(EnLOCAL_DATA* dp, int anim) {

    FJ_ASSERT_ON_LINE(anim >= 0 && anim < sizeof(EnREDAnime) / sizeof(EnANIME_DATA), 1014);
    enAnimeSet(dp, anim, EnREDAnime[anim].Anime);
    if (anim == 2) {
        enREDSetMoveCount(dp);
    }
}

/* static */ void enREDAnimeExec(EnLOCAL_DATA* dp) {
    int of = dp->anim_n; // r16    
    enAnimeExec(dp, EnREDAnime, 0x14B5);
    if ((dp->anim_n == -1) || (dp->flag & 1)) return;
    if (dp->anim == 1) {         
            enSetTransWalk(dp);
            
        if (((dp->anim_s > 0) && (of < 0x12C0) && (dp->anim_n >= 0x12C0)) ||
            ((dp->anim_s < 0) && (of >= 0x12C0) && (dp->anim_n < 0x12C0))) {
            
            
            
                        
            if ((dp->type == 2) && (dp->scp->pos.z > -1600.0f)) {
                enSoundCall(0x3E94, 1.0f, &dp->scp->pos);
            } else
            
                if (enCheckWater(dp))
                    enSoundCall(0x4978, 1.0f, &dp->scp->pos);
            
            
            
            if (dp->p_dist > 5000.0f) {
                enSoundCall3D(0x3EE4 + (shFloatToInt(3.0f * shRandF()) * 2), 1.0f, &dp->scp->pos);
            
            } else 
                enSoundCall(0x3EE4 + shFloatToInt(6.0f * shRandF()), 1.0f, &dp->scp->pos);
        }
    
    
    
    } else if (dp->anim == 3 || dp->anim == 4) {
            if ((dp->scp->battle.atk_result == 2) && (dp->anim_step == 0)){
                dp->anim_step++;
                
                enSoundCall(0x3EEB, 1.0f, &dp->scp->pos);                
            }
    }

}

static float enREDGetSpeed(EnLOCAL_DATA* dp) {
    return 0.25f + (0.75f * (dp->endurance / dp->endurance_max));
}

static float enREDGetWalkSpeed(EnLOCAL_DATA* dp) {
    float speed_rate[5] = { 0.3f,
                            0.5f,
                            0.8f,
                            1.0f,
                            1.2f };
    float r;

    r = enREDGetSpeed(dp) * speed_rate[enGetMode()];
    if (dp->type == 1) {
        r *= 1.2f;
    }
    dp->anim_s = shFloatToInt(4096.0f * r);
    return r;
}

static float enREDGetAttackSpeed(EnLOCAL_DATA* dp) {
    float speed_rate[5] = { 0.75f,
                            0.8f,
                            1.0f,
                            1.1f,
                            1.2f };
    float r;

    r = enREDGetSpeed(dp) * speed_rate[enGetMode()];
    dp->anim_s = shFloatToInt(4096.0f * r);
    return r;
}

static float enREDGetFeelRange(void) {
    float feel_range[5] = { 1000.0f,
                            1500.0f,
                            2000.0f,
                            2500.0f,
                            4000.0f };
    float r;

    r = feel_range[enGetMode()];
    if (enGetWorldCondition() == 4) {
        r *= 0.75f;
    }
    return r;
}

static float enREDGetRotSpeed(void) {
    float rot_rate[5] = { 0.5f,
                          0.7f,
                          1.0f,
                          1.5f,
                          2.0f };

    
    return TO_RAD(3) * rot_rate[enGetMode()];
}

static void enREDSetSlowTime(EnLOCAL_DATA* dp) {
    int timer[5] = { 180, 90, 60, 30, 1 };





    
    enSetTimer(dp, timer[enGetMode()] * 2);
}

#pragma fast_fptosi on

/* static */ void enREDSetMoveCount(EnLOCAL_DATA* dp) {
    int n;
    n = 6.0f - (enGetMode() * 0.2f) + shSway1f(-2.0f, 0.5f);    
    enSetAnimeCount(dp, n << 11);
}

/* static */ void enREDSoundLife(EnLOCAL_DATA* dp /* r16 */) {
    if (dp->sound_wait < 0x12C) {
        dp->sound_wait++;
        return;
    }
    if ((dp->anim == 2) || (shRandF() < (0.2f * shGetDT()))) {
        enSoundCall(0x3EF6 + shFloatToInt(2.0f * shRandF()), 1.0f, &dp->scp->pos);
        dp->sound_wait = 0;
    }
}

#pragma fast_fptosi off
