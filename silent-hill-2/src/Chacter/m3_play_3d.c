#include "Chacter/m3_play_3d.h"
#include "Chacter/m3_sc.h"
#include "SH2_common/playing_info.h"
#include "SH2_common/pad.h"
#include "Chacter/m3_play.h"
#include "Chacter/m3_play_common.h"
#include "SH2_common/sh2dt.h"
#include "SH2_common/sh_vu0.h"
#include "Event/item.h"
#include "candles.h"

static int PlayerCheckLturn180(void);

static int PlayerCheckRturn180(void);

static int PlayerCheckTurn180(void);

static void lower_lround_3d_nata(SubCharacter* p, float* spd);

static void lower_rround_3d_nata(SubCharacter* p, float* spd);

static void lower_walk_3d_nata(SubCharacter* p);

static void lower_back_3d_nata(SubCharacter* p);

static void lower_lswalk_3d_nata(SubCharacter* p);

static void lower_rswalk_3d_nata(SubCharacter* p);

static void lower_stand_3d(SubCharacter* p);

static void upper_stand_3d(SubCharacter* p);

static void lower_relax_3d(SubCharacter* p);

static void upper_relax_3d(SubCharacter* p);

static void lower_alert_3d(SubCharacter* p);

static void upper_alert_3d(SubCharacter* p);

static void lower_tired_3d(SubCharacter* p);

static void upper_tired_3d(SubCharacter* p);

static void lower_ready_3d(SubCharacter* p);

static void upper_ready_3d(SubCharacter* p);

static void lower_readyoff_3d(SubCharacter* p);

static void upper_readyoff_3d(SubCharacter* p);

static void lower_lround_3d(SubCharacter* p);

static void upper_lround_3d(void);

static void lower_rround_3d(SubCharacter* p);

static void upper_rround_3d(void);

static void lower_walk_3d(SubCharacter* p);

static void upper_walk_3d(SubCharacter* p);

static void lower_back_3d(SubCharacter* p);

static void upper_back_3d(SubCharacter* p);

static void lower_lswalk_3d(SubCharacter* p);

static void upper_lswalk_3d(void);

static void lower_rswalk_3d(SubCharacter* p);

static void upper_rswalk_3d(void);

static void lower_run1_3d(SubCharacter* p);

static void upper_run1_3d(SubCharacter* p);

static void lower_run2_3d(SubCharacter* p);

static void upper_run2_3d(SubCharacter* p);

static void lower_run3_3d(SubCharacter* p);

static void upper_run3_3d(SubCharacter* p);

static void lower_lsrun_3d(SubCharacter* p);

static void upper_lsrun_3d(void);

static void lower_rsrun_3d(SubCharacter* p);

static void upper_rsrun_3d(void);

static void lower_lturn180_3d(SubCharacter* p);

static void upper_lturn180_3d(void);

static void lower_rturn180_3d(SubCharacter* p);

static void upper_rturn180_3d(void);

static void lower_jump_3d(void);

static void upper_jump_3d(void);

static void lower_guard_3d(SubCharacter* p);

static void upper_guard_3d(void);

static void lower_lstep_3d(void);

static void upper_lstep_3d(void);

static void lower_rstep_3d(void);

static void upper_rstep_3d(void);

static void lower_hold_3d(SubCharacter* p);

static void upper_hold_3d(SubCharacter* p);

static void lower_release_3d(SubCharacter* p);

static void upper_release_3d(SubCharacter* p);

static void lower_attack_3d(SubCharacter* p);

static void upper_attack_3d(SubCharacter* p);

static void lower_kick_3d(SubCharacter* p);

static void upper_kick_3d(SubCharacter* p);

static void lower_fall_3d(SubCharacter* p);

static void upper_fall_3d(SubCharacter* p);

static void lower_damage_3d(SubCharacter* p);

static void upper_damage_3d(SubCharacter* p);

static void lower_to_stand_3d(SubCharacter* p);

static void upper_to_stand_3d(SubCharacter* p);

static void lower_wall_f_3d(SubCharacter* p);

static void upper_wall_f_3d(SubCharacter* p);

static void lower_event_3d(SubCharacter* p);

static void upper_event_3d(SubCharacter* p);

static void PlayerUpdateStatus3D(SubCharacter* this);

static void PlayerUpdateStatusStand3D(SubCharacter* this);

static void PlayerUpdateStatusLower3D(SubCharacter* this);

static void PlayerUpdateStatusUpper3D(SubCharacter* this);

static void PlayerUpdateStatusLower2nd3D(SubCharacter* this);

static void PlayerCheckAttack3D(SubCharacter* this);

static int dt;
static float dtf;

static void (*func_list_upper[32])(SubCharacter*);
static void (*func_list_lower[32])(SubCharacter*);

extern void close_to_value(float* now, float tgt, float mov);
#define GET_REFLEX_ANGLE2(x) (((x) > PI) ? (x) - TAU : ((x) < -PI) ? (x) + TAU : (x))
static inline float pad3dRoundWay(float x) {
    return sh2jms.pad[0].pad3d.round_way * x;
}
static inline float pad3dMul(float x, float m) {
    return m * x;
}
static inline void shCharacterLowerAnimeSpeedAdd(SubCharacter* p, short speed) {
    shCharacterAnimeSpeedAdd_(p, 2, speed);
}
static inline void shCharacterUpperAnimeSpeedAdd(SubCharacter* p, short speed) {
    shCharacterAnimeSpeedAdd_(p, 1, speed);
}

static int PlayerCheckLturn180(void) {
    PAD_INFO* pad = &sh2jms.pad[0]; // r2
    PAD_3D* p3d = &pad->pad3d; // r4
    
    if (p3d->lslide != 0) {
        if ((p3d->lturn180 > 0) && (p3d->rturn180 == 2)) {
            return 1;
        }
    } else if ((p3d->lturn180 == 2) && (p3d->rturn180 == 2)) {
        return 2;
    }
    return 0;
}

static int PlayerCheckRturn180(void) {
    PAD_INFO* pad = &sh2jms.pad[0]; // r2
    PAD_3D* p3d = &pad->pad3d; // r4
   
    if (p3d->rslide != 0) {
        if ((p3d->rturn180 > 0) && (p3d->lturn180 == 2)) {
            return 1;
        }
    } else if ((p3d->rturn180 == 2) && (p3d->lturn180 == 2)) {
        return 2;
    }
    return 0;
}

static int PlayerCheckTurn180(void) { // not line matched
    PAD_3D* p3d = &sh2jms.pad[0].pad3d; // r5

    
    int l = PlayerCheckLturn180(); // r6
    int r = PlayerCheckRturn180(); // r2

    if (l == 0 && r == 0) return 0;
    
    switch (p3d->round_way) {
        case -1:
            return -1;
        case 1:
            return 1;
        default:
            if (l < r) {
                break;
            }
        return -1;
    }
    return 1;

}

static void lower_lround_3d_nata(SubCharacter* p, float* spd) {
    
    switch (sh2jms.ctrl_unit) {
        
        case 1:
            *spd = sh2jms.lstick_x;


            
            break;
        case 0:
            *spd = -1.0f;
            break;
    }
    shCharacterLowerAnimeSpeedAdd(p, -384); 
    shCharacterUpperAnimeSpeedAdd(p, -384);
}

static void lower_rround_3d_nata(SubCharacter* p, float* spd) {
    
    switch (sh2jms.ctrl_unit) {
        
        case 1:
            *spd = sh2jms.lstick_x;


            
            break;
        case 0:
            *spd = 1.0f;
            break;
    }
    shCharacterLowerAnimeSpeedAdd(p, -384);
    shCharacterUpperAnimeSpeedAdd(p, -384);
}

#line 187
void lower_walk_3d_nata(SubCharacter* p) {
    /* walking with the great knife with 3d controls on, lower body */
    short frame;

    float move_spd_tbl[24] = {
        0.9f,
        1.05f,
        0.45f,
        0.045f,
        0.3f,
        0.9f,
        1.05f,
        1.2f,
        1.425f,
        1.5f,
        1.425f,
        1.35f,
        0.975f,
        0.6f,
        0.15f,
        0.045f,
        0.3f,
        0.6f,
        0.9f,
        0.975f,
        1.05f,
        1.2f,
        1.35f,
        1.05f 
    }; // r29+0x30

    short motion_spd_tbl[24] = {
        -256,
        -256,
        -512,
        -640,
        -512,
        -256,
        -256,
        -256,
        -256,
        -256,
        -256,
        -256,
        -256,
        -384,
        -512,
        -640,
        -384,
        -256,
        -256,
        -256,
        -256,
        -256,
        -256,
        -256
    }; // r29+0x90

    frame = shCharacterAnimeFrameGet_(p, 2);
    p->spd = move_spd_tbl[frame];

    ASSERT_ON_LINE(frame >= 0 && frame <= 23, 316);

    shCharacterAnimeSpeedAdd_(p, 2, motion_spd_tbl[frame]);
    shCharacterAnimeSpeedAdd_(p, 1, motion_spd_tbl[frame]);
}

static inline short shCharacterUpperAnimeFrameGet(SubCharacter* this) {
    return shCharacterAnimeFrameGet_(this, 2);
}

#line 325
void lower_back_3d_nata(SubCharacter* p) {
    /* backpedaling with the great knife with 3d controls on, lower body */
    short frame;

    float move_spd_tbl[24] = {
        0.9f,
        1.05f,
        1.2f,
        0.0f,
        0.3f,
        0.9f,
        1.05f,
        1.2f,
        1.35f,
        1.425f,
        1.35f,
        1.2f,
        0.975f,
        0.75f,
        0.525f,
        0.075f,
        0.0f,
        0.3f,
        0.45f,
        0.675f,
        1.35f,
        1.2f,
        1.35f,
        1.05f
    }; // r29+0x30

    short motion_spd_tbl[24] = {
        -320,
        -320,
        -576,
        -704,
        -576,
        -320,
        -320,
        -320,
        -320,
        -320,
        -320,
        -320,
        -320,
        -498,
        -576,
        -704,
        -448,
        -320,
        -320,
        -320,
        -320,
        -320,
        -320,
        -320
    }; // r29+0x90

    frame = shCharacterAnimeFrameGet_(p, 2);
    p->spd = move_spd_tbl[frame];

    ASSERT_ON_LINE(frame >= 0 && frame <= 23, 423);

    shCharacterAnimeSpeedAdd_(p, 2, motion_spd_tbl[frame]);
    shCharacterAnimeSpeedAdd_(p, 1, motion_spd_tbl[frame]);
}

#line 431
void lower_lswalk_3d_nata(SubCharacter* p) {
    /* strafing left with the great knife with 3d controls on, lower body */
    short frame;

    float move_spd_tbl[24] = {
        0.9f,
        1.05f,
        0.45f,
        0.15f,
        0.0f,
        0.9f,
        1.05f,
        1.2f,
        1.425f,
        1.5f,
        1.425f,
        1.35f,
        0.975f,
        0.75f,
        0.525f,
        0.075f,
        0.0f,
        0.0f,
        0.225f,
        0.675f,
        0.9f,
        1.2f,
        1.35f,
        1.05f
    }; // r29+0x30

    short motion_spd_tbl[24] = {
        -384,
        -384,
        -576,
        -704,
        -576,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -498,
        -576,
        -704,
        -448,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384
    }; // r29+0x90

    frame = shCharacterAnimeFrameGet_(p, 2);
    p->spd = move_spd_tbl[frame];

    ASSERT_ON_LINE(frame >= 0 && frame <= 23, 530);

    shCharacterAnimeSpeedAdd_(p, 2, motion_spd_tbl[frame]);
    shCharacterAnimeSpeedAdd_(p, 1, motion_spd_tbl[frame]);
}

#line 541
void lower_rswalk_3d_nata(SubCharacter* p) {
    /* strafing right with the great knife with 3d controls on, lower body */
    short frame;

    float move_spd_tbl[24] = {
        0.9f,
        1.05f,
        0.45f,
        0.15f,
        0.0f,
        0.9f,
        1.05f,
        1.2f,
        1.425f,
        1.5f,
        1.425f,
        1.35f,
        0.975f,
        0.75f,
        0.525f,
        0.075f,
        0.0f,
        0.0f,
        0.225f,
        0.675f,
        0.9f,
        1.2f,
        1.35f,
        1.05f
    }; // r29+0x30

    short motion_spd_tbl[24] = {
        -384,
        -384,
        -576,
        -704,
        -576,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -448,
        -576,
        -704,
        -448,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384,
        -384
    }; // r29+0x90

    frame = shCharacterAnimeFrameGet_(p, 2);
    p->spd = move_spd_tbl[frame];

    ASSERT_ON_LINE(frame >= 0 && frame <= 23, 665);

    shCharacterAnimeSpeedAdd_(p, 2, motion_spd_tbl[frame]);
    shCharacterAnimeSpeedAdd_(p, 1, motion_spd_tbl[frame]);
}

static void lower_stand_3d(SubCharacter* p) {
    lower_stand(p);
}

static void upper_stand_3d(SubCharacter* p) {
    upper_stand(p);
}

static void lower_relax_3d(SubCharacter* p) {
    lower_relax(p);
}

static void upper_relax_3d(SubCharacter* p) {
    upper_relax(p);
}

static void lower_alert_3d(SubCharacter* p) {
    lower_alert(p);
}

static void upper_alert_3d(SubCharacter* p) {
    upper_alert(p);
}

static void lower_tired_3d(SubCharacter* p) {
    lower_tired(p);
}

static void upper_tired_3d(SubCharacter* p) {
    upper_tired(p);
}

static void lower_ready_3d(SubCharacter* p) {
    lower_ready(p);
}

static void upper_ready_3d(SubCharacter* p) {
    upper_ready(p);
}

static void lower_readyoff_3d(SubCharacter* p) {
    lower_readyoff(p);
}

static void upper_readyoff_3d(SubCharacter* p) {
    upper_readyoff(p);
}

#line 735
void lower_lround_3d(SubCharacter* p) {
    float spd; // r29+0x2C

    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_lround_3d_nata(p, &spd);
    } else {
        switch (sh2jms.ctrl_unit) {
            case 1:
                spd = 2.4f * sh2jms.lstick_x;
                break;

            case 0:
                spd = -2.4f;
                break;
        }
        if (sh2jms.pad[0].dash) {
            spd *= 1.5f;
        }
    }
    
    PlayerSpeedDownToStand(p);
    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + spd * dtf);
}

static void upper_lround_3d(void) {
    return;
}

#line 770
static void lower_rround_3d(SubCharacter* p) {
    float spd; // r29+0x2C

    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_rround_3d_nata(p, &spd);
    } else {
        switch (sh2jms.ctrl_unit) {
            case 1:
                spd = 2.4f * sh2jms.lstick_x;
                break;

            case 0:
                spd = 2.4f;
                break;
        }
        if (sh2jms.pad[0].dash) {
            spd *= 1.5f;
        }
    }
    
    PlayerSpeedDownToStand(p);
    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + spd * dtf);
}

static void upper_rround_3d(void) {
    return;
}

CANDLE(lower_walk_3d, CANDLE_TYPE_GPR, *);

#line 805
static void lower_walk_3d(SubCharacter* p) {
    static float lstickY_tmp = 0.0f; // @ 0x003C8460
    short ana_spd; // r16
    float rot_tmp; // r20

    
    ana_spd = 0;
    
    
    
    if (sh2jms.upper_now != JMS_ST_U_ATTACK) {
    
        lstickY_tmp = sh2jms.lstick_y;
    }
    
    
    
    
    
    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_walk_3d_nata(p);
    
    } else {
        switch (sh2jms.ctrl_unit) {
            case 0:
                if (p->spd > 0.0f && sh2jms.lower_prev == JMS_ST_L_BACK) {
    
                    p->spd -= 7.5f * dtf;
                    
                    p->spd = MAX(p->spd, 0.0f);
                } else if (p->spd > 1.5f) {
                    
                    p->spd -= 5.0f * dtf;
                    p->spd = MAX(p->spd, 1.5f);
                } else {

                    p->spd += 2.5f * dtf;
                    p->spd = MIN(p->spd, 1.5f);
                }
                break;
            
            case 1:
                p->spd = 1.5f * shFloatAbs(lstickY_tmp);
                
                
                
                shCharacterLowerAnimeSpeedAdd(p, ana_spd = ((int) (896.0f * -(1.0f - shFloatAbs(lstickY_tmp)))));
                break;
        }
    }
    
    
    
    
    
    
    
    
    
    
    if ((sh2jms.lock_on) && (sh2jms.pad[0].dash)) {
        p->spd_org = 1.5f * p->spd;
        switch (sh2jms.ctrl_unit) {
            case 0: {
                short speed = 512.0f; shCharacterLowerAnimeSpeedAdd(p, speed);
                break;
            }
            
            case 1:
                shCharacterLowerAnimeSpeedAdd(p, (short) (512.0f * (1.0f - shFloatAbs(lstickY_tmp))) + ana_spd);
                break;
        }
        
        
        
        
        
        p->spd_org = MIN(p->spd_org, 2.25f);
    } else {
        p->spd_org = p->spd;
    }
    
    
    if (p->spd_roty != 0.0f) {
        const float mov = 2.0f;
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_LSWALK:
            case JMS_ST_L_RSWALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
            case JMS_ST_L_LSRUN:
            case JMS_ST_L_RSRUN:
                close_to_value(&p->spd_roty, 0.0f, mov * dtf);
                break;
            default:
                p->spd_roty = 0.0f;
                break;
        }
    }
    
    
    
    if (sh2jms.lock_on == 0) {
        if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
            if (p->spd > 0.5f) {
                rot_tmp = sh2jms.pad[0].pad3d.round_way * (0.875f * dtf);
            } else {
                rot_tmp = 0.0f;
            }
        } else {
            switch (sh2jms.ctrl_unit) {
                case 0:
                    rot_tmp = sh2jms.pad[0].pad3d.round_way * (1.9f * dtf);
                    break;
                
                case 1:
                    rot_tmp = pad3dRoundWay(1.9f * shFloatAbs(sh2jms.lstick_x) * dtf);
                    break;
            }
        }
        
        
        
        
        
        
        if (sh2jms.map_mode == 2) {
            rot_tmp *= 1.3f;
        }
        
        p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + rot_tmp);
    }
    
    
    
    PlayerSetAttackWithWalkIsOk();
}

CANDLE(upper_walk_3d, CANDLE_TYPE_GPR, *);

static void upper_walk_3d(SubCharacter* p) {
    short ana_spd; // r2
    if (sh2jms.weapon != WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        switch (sh2jms.ctrl_unit) {
            default: return;
            case 1:
                shCharacterUpperAnimeSpeedAdd(p, (int) (896.0f * -(1.0f - shFloatAbs(sh2jms.lstick_y))));
        }
    }
}

#line 967
static void lower_back_3d(SubCharacter* p) {
    static float lstickY_tmp = 0.0f; // @ 0x003C8468
    short ana_spd; // r16
    float rot_tmp; // r20
    int turn_way; // r4

    

    
    p->spd_roty = -PI;
    
    if (sh2jms.upper_now != JMS_ST_U_ATTACK) {
    
        lstickY_tmp = sh2jms.lstick_y;
    }
    
    
    
    
    
    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_back_3d_nata(p);
    
    } else {
        switch (sh2jms.ctrl_unit) {
            case 0:
                if (p->spd > 0.0f && sh2jms.lower_prev != JMS_ST_L_BACK) {
    
                    p->spd -= 10.0f * dtf;
                    
                    p->spd = MAX(p->spd, 0.0f);

                    if (p->spd == 0.0f) {
                        sh2jms.lower_prev = JMS_ST_L_BACK;
                    }
                } else if (p->spd > 1.2f) {
                    
                    p->spd -= 5.0f * dtf;
                    p->spd = MAX(p->spd, 1.2f);
                } else {

                    p->spd += 5.0f * dtf;
                    p->spd = MIN(p->spd, 1.2f);
                }
                break;
            
            case 1:
                p->spd = 1.2f * shFloatAbs(sh2jms.lstick_y);
                
                
                
                shCharacterLowerAnimeSpeedAdd(p, ana_spd = ((int) (1024.0f * -(1.0f - shFloatAbs(sh2jms.lstick_y)))));
                break;
        }
    }
    
    
    
    p->spd_org = p->spd;
    
    
    
    
    if (sh2jms.pad[0].dash) {
        
        switch (sh2jms.ctrl_unit) {
            case 0: {
                shCharacterLowerAnimeSpeedAdd(p, 512.0f);
                break;
            }
            
            case 1:
                shCharacterLowerAnimeSpeedAdd(p, (short) (512.0f * shFloatAbs(sh2jms.lstick_y)) + ana_spd);
                break;
        }
        
        
        
        p->spd_org = 1.5f * p->spd;
        
        p->spd_org = MIN(p->spd_org, 1.8000001f);
    }
    
    
    if (sh2jms.lock_on == 0) {
        if (playing.retreat_turn == 0) {
            turn_way = sh2jms.pad[0].pad3d.round_way;
        } else {
            turn_way = -sh2jms.pad[0].pad3d.round_way;
        }
        if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
            if (p->spd > 0.5f) {
                rot_tmp = turn_way * (0.65f * dtf);
            } else {
                rot_tmp = 0.0f;
            }
        } else {
            switch (sh2jms.ctrl_unit) {
                case 0:
                    rot_tmp = turn_way * (1.3f * dtf);
                    break;
                
                case 1:
                    rot_tmp = pad3dMul(1.3f * shFloatAbs(sh2jms.lstick_x) * dtf, turn_way);
                    break;
            }
        }
        
        
        
        
        
        
        if (sh2jms.map_mode == 2) {
            rot_tmp *= 1.3f;
        }
        
        p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + rot_tmp);
    }
    
    
    
    PlayerSetAttackWithWalkIsOk();
}


#line 1104
static void upper_back_3d(SubCharacter* p) {
    short ana_spd; // r17
    p->spd_roty = -PI;

    if (sh2jms.weapon !=  WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {

        
        switch (sh2jms.ctrl_unit) {
            case 0:
                if (sh2jms.pad[0].dash) {
                    shCharacterUpperAnimeSpeedAdd(p, 512);
                    return;
                }
                break;

            case 1:
                ana_spd = ((int) (1024.0f * -(1.0f - shFloatAbs(sh2jms.lstick_y))));
                shCharacterUpperAnimeSpeedAdd(p, (int) ana_spd);
                shCharacterUpperAnimeSpeedAdd(p, (short) ((512.0f * shFloatAbs(sh2jms.lstick_y)) * sh2jms.pad[0].dash) + ana_spd);
                break;
        }
    }
}


#line 1143
void lower_lswalk_3d(SubCharacter* p) {
    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_lswalk_3d_nata(p);
    } else {
        if (p->spd > 0.0f && (sh2jms.lower_prev == 8)) {
            p->spd -= 5.1000004f * dtf;
            p->spd = MAX(p->spd, 0.0f);
        } else {
            if (p->spd > 1.3f) {
                p->spd -= 3.4f * dtf;
                p->spd = MAX(p->spd, 1.3f);
            } else {
                p->spd += 1.7f * dtf;
                p->spd = MIN(p->spd, 1.3f);
            }
        }
    }
    if ((sh2jms.lock_on * sh2jms.pad[0].dash) != 0) {
        p->spd_org = 1.5f * p->spd;
        shCharacterLowerAnimeSpeedAdd(p, 512);
        p->spd_org = MIN(p->spd_org, 1.8000001f);
    } else {
        p->spd_org = p->spd;
    }
    if (p->spd_roty != -QUARTER_TURN) {
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
                p->spd_roty -= 2.0f * dtf;
                if (p->spd_roty < -QUARTER_TURN) {
                    p->spd_roty = -QUARTER_TURN;
                }
                break;
            default:
                p->spd_roty = -QUARTER_TURN;
        }
    }
    if (sh2jms.lock_on == 0) {
        if (sh2jms.weapon == 8) {
            if (!(p->spd <= 0.5f)) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (0.875f * dtf)));
            }
        } else {
            switch (sh2jms.ctrl_unit) {
                case 0:
                    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.9f * dtf)));
                    break;
                case 1:
                    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.9f * shFloatAbs(sh2jms.lstick_x)))));
                    break;
            }
        }
    }
    PlayerSetAttackWithWalkIsOk();
}


static void upper_lswalk_3d(void) {
    return;
}

#line 1241
void lower_rswalk_3d(SubCharacter* p) {
    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_rswalk_3d_nata(p);
    } else {
        if (p->spd > 0.0f && (sh2jms.lower_prev == 8)) {
            p->spd -= 5.1000004f * dtf;
            p->spd = MAX(p->spd, 0.0f);
        } else {
            if (p->spd > 1.3f) {
                p->spd -= 3.4f * dtf;
                p->spd = MAX(p->spd, 1.3f);
            } else {
                p->spd += 1.7f * dtf;
                p->spd = MIN(p->spd, 1.3f);
            }
        }
    }
    if (sh2jms.lock_on && sh2jms.pad[0].dash) {
        p->spd_org = 1.5f * p->spd;
        shCharacterLowerAnimeSpeedAdd(p, 512);
        p->spd_org = MIN(p->spd_org, 1.8000001f);
    } else {
        p->spd_org = p->spd;
    }
    if (p->spd_roty != QUARTER_TURN) {
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
                p->spd_roty += 2.0f * dtf;
                if (p->spd_roty > QUARTER_TURN) {
                    p->spd_roty = QUARTER_TURN;
                }
                break;
            default:
            p->spd_roty = QUARTER_TURN;
        }
    }
    if (sh2jms.lock_on == 0) {
        if (sh2jms.weapon == 8) {
            if (!(p->spd <= 0.5f)) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (0.875f * dtf)));
            }
        } else {
            switch (sh2jms.ctrl_unit) {
                case 0:
                    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.9f * dtf)));
                    break;
                case 1:
                    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.9f * shFloatAbs(sh2jms.lstick_x)))));
                    break;
            }
        }
    }
    PlayerSetAttackWithWalkIsOk();
}


static void upper_rswalk_3d(void) {
    return;
}


#line 1343
void lower_run1_3d(SubCharacter* p) {
    static float lstickY_tmp = 0.0f; // @ 0x003C8470
    float target_speed; // r29+0x20
    
    lstickY_tmp = sh2jms.lstick_y;
    
    switch (sh2jms.ctrl_unit) {
        case 0:
            if (p->spd > 3.5f) {
                p->spd -= 3.0f * dtf;
                p->spd = MAX(p->spd, 3.5f);
            } else {
                p->spd += 3.0f * dtf;
                p->spd = MIN(p->spd, 3.5f);
            }
            if (!sh2jms.lock_on) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.7f * dtf)));
            }
            break;

        case 1:
            target_speed = 3.5f * shFloatAbs(lstickY_tmp);
            if (p->spd < target_speed) {
                p->spd += (3.0f * dtf);
            } else {
                p->spd -= (3.0f * dtf);
            }

            p->spd = MAX(p->spd, 2.0f);
            p->spd = MIN(p->spd, target_speed);

            if (sh2jms.lock_on == 0) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.7f * shFloatAbs(sh2jms.lstick_x)))));
            }
            break;
    }

    p->spd_org = p->spd;

    if (p->spd_roty != 0.0f) {
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_LSWALK:
            case JMS_ST_L_RSWALK:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
            case JMS_ST_L_LSRUN:
            case JMS_ST_L_RSRUN:
                close_to_value(&p->spd_roty, 0.0f, 4.0f * dtf);
                break;
            default:
                p->spd_roty = 0.0f;
                break;
        }
    }

    if (p->spd >= 3.5f && sh2jms.l_anime_st_flg == 0) {
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
        player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN1);
    }

    PlayerSetAttackWithRunIsOk();
}

static void upper_run1_3d(SubCharacter* p) {
    upper_run1(p);
}

#line 1459
static void lower_run2_3d(SubCharacter* p) {
    static float lstickY_tmp = 0.0f; // @ 0x003C8478
    float target_speed; // r29+0x20
    
    lstickY_tmp = sh2jms.lstick_y;

    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }
    
    switch (sh2jms.ctrl_unit) {
        case 0:
            if (p->spd > 4.0f) {
                p->spd -= 3.0f * dtf;
                p->spd = MAX(p->spd, 4.0f);
            } else {
                p->spd += 3.0f * dtf;
                p->spd = MIN(p->spd, 4.0f);
            }
            if (!sh2jms.lock_on) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.7f * dtf)));
            }
            if ((p->spd == 4.0f) && (sh2jms.l_anime_st_flg == 0) && (sh2jms.tired < sh2jms.tired_max) && (sh2jms.map_mode == 0)) {
                player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN3);
                player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
            }
            break;

        case 1:
            target_speed = 4.0f * shFloatAbs(sh2jms.lstick_y);
            if (p->spd < target_speed) {
                p->spd += (3.0f * dtf);
                p->spd = MIN(p->spd, target_speed);
            } else {
                p->spd -= (3.0f * dtf);
                p->spd = MAX(p->spd, target_speed);
            }

            if (sh2jms.lock_on == 0) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.7f * shFloatAbs(sh2jms.lstick_x)))));
            }

            if ((p->spd <= 3.5f) && (sh2jms.l_anime_st_flg == 0)) {
                player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN1);
                player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
            }
            if (!(p->spd < 4.0f) && (sh2jms.l_anime_st_flg == 0) && (sh2jms.tired < sh2jms.tired_max) && (sh2jms.map_mode == 0)) {
                player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN3);
                player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
            }
            break;
    }

    p->spd_org = p->spd;

    if (p->spd_roty != 0.0f) {
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_LSWALK:
            case JMS_ST_L_RSWALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN3:
            case JMS_ST_L_LSRUN:
            case JMS_ST_L_RSRUN:
                close_to_value(&p->spd_roty, 0.0f, 4.0f * dtf);
                break;
            case JMS_ST_L_RUN2:
            default:
                p->spd_roty = 0.0f;
                break;
        }
    }

    PlayerSetAttackWithRunIsOk();

    if (!sh2jms.cannot_run) {
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_WALL_F);
    }
}

static void upper_run2_3d(SubCharacter* p) {
    upper_run2(p);
}

#line 1603
static void lower_run3_3d(SubCharacter* p) {
    static float lstickY_tmp = 0.0f; // @ 0x003C8480
    float target_speed; // r29+0x20
    
    lstickY_tmp = sh2jms.lstick_y;

    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }
    
    switch (sh2jms.ctrl_unit) {
        case 0:
            p->spd += 3.0f * dtf;
            p->spd = MIN(p->spd, 4.8f);

            if (!sh2jms.lock_on) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.7f * dtf)));
            }

            if ((sh2jms.tired >= sh2jms.tired_max) && (sh2jms.l_anime_st_flg == 0)) {
                player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
                player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN3);
            }
            break;

        case 1:
            target_speed = 4.8f * shFloatAbs(sh2jms.lstick_y);

            if (sh2jms.lower_prev == 4) {
                p->spd = 4.0f;
                target_speed = 4.8f;
            }
            
            if (p->spd <= target_speed) {
                p->spd += (3.0f * dtf);
            } else {
                p->spd -= (3.0f * dtf);
            }

            p->spd = MIN(p->spd, target_speed);

            if (sh2jms.lock_on == 0) {
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.7f * shFloatAbs(sh2jms.lstick_x)))));
            }

            if (((p->spd <= 4.0f) || (sh2jms.tired >= sh2jms.tired_max)) && (sh2jms.l_anime_st_flg == 0)) {
                player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
                player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN3);
            }
            break;
    }

    p->spd_org = p->spd;

    if (p->spd_roty != 0) {
        static const float mov = 4.0f;
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_LSWALK:
            case JMS_ST_L_RSWALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_LSRUN:
            case JMS_ST_L_RSRUN:
                close_to_value(&p->spd_roty, 0.0f, mov * dtf);
                break;
            case JMS_ST_L_RUN3:
            default:
                p->spd_roty = 0.0f;
                break;
        }
    }

    PlayerSetAttackWithRunIsOk();

    if (!sh2jms.cannot_run) {
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_WALL_F);
    }
}

static void upper_run3_3d(SubCharacter* p) {
    upper_run3(p);
}

#line 1729
void lower_lsrun_3d(SubCharacter* p) {
    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }

    p->spd += 6.0f * dtf;
    p->spd = MIN(p->spd, 3.8f);
    p->spd_org = p->spd;

    if (p->spd_roty != -QUARTER_TURN) {
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
                p->spd_roty -= 2.0f * dtf;
                if (p->spd_roty < -QUARTER_TURN) {
                    p->spd_roty = -QUARTER_TURN;
                }
                break;
            default:
                p->spd_roty = -QUARTER_TURN;
        }
    }

    if (!sh2jms.lock_on) {
        switch (sh2jms.ctrl_unit) {
            case 0:
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.7f * dtf)));
                break;
            case 1:
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.7f * shFloatAbs(sh2jms.lstick_x)))));
                break;
        }
    }

    PlayerSetAttackWithRunIsOk();

    if (!sh2jms.cannot_run) {
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_WALL_F);
    }
}

static void upper_lsrun_3d(void) {
    return;
}

#line 1803
void lower_rsrun_3d(SubCharacter* p) {
    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }

    p->spd += 6.0f * dtf;
    p->spd = MIN(p->spd, 3.8f);
    p->spd_org = p->spd;

    if (p->spd_roty != QUARTER_TURN) {
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_WALK:
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
                p->spd_roty += 2.0f * dtf;
                if (p->spd_roty > QUARTER_TURN) {
                    p->spd_roty = QUARTER_TURN;
                }
                break;
            default:
                p->spd_roty = QUARTER_TURN;
        }
    }

    if (!sh2jms.lock_on) {
        switch (sh2jms.ctrl_unit) {
            case 0:
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (sh2jms.pad[0].pad3d.round_way * (1.7f * dtf)));
                break;
            case 1:
                p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (pad3dRoundWay(dtf * (1.7f * shFloatAbs(sh2jms.lstick_x)))));
                break;
        }
    }

    PlayerSetAttackWithRunIsOk();

    if (!sh2jms.cannot_run) {
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_WALL_F);
    }
}

static void upper_rsrun_3d(void) {
    return;
}

#line 1876
static void lower_lturn180_3d(SubCharacter* p) {
    float mov_angle;

    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        mov_angle = 4.712389f * dtf;
        shCharacterLowerAnimeSpeedAdd(p, -1024);
        shCharacterUpperAnimeSpeedAdd(p, -1024);
    } else {
        mov_angle = 5.4977875f * dtf;
    }

    p->spd = 0.0f;
    p->spd_org = 0.0f;
    sh2jms.dist_rot.w += mov_angle;
    p->rot.y -= mov_angle;

    if (sh2jms.dist_rot.w >= PI) {
        PlayerUpdateStatusStand3D(p);
        p->rot.y = sh2jms.dist_rot.y;
    }

    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y);
}



static void upper_lturn180_3d(void) {
    return;
}

#line 1909
static void lower_rturn180_3d(SubCharacter* p) {
    float mov_angle;

    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        mov_angle = 4.712389f * dtf;
        shCharacterLowerAnimeSpeedAdd(p, -1024);
        shCharacterUpperAnimeSpeedAdd(p, -1024);
    } else {
        mov_angle = 5.4977875f * dtf;
    }

    p->spd = 0.0f;
    p->spd_org = 0.0f;
    sh2jms.dist_rot.w += mov_angle;
    p->rot.y += mov_angle;

    if (sh2jms.dist_rot.w >= PI) {
        PlayerUpdateStatusStand3D(p);
        p->rot.y = sh2jms.dist_rot.y;
    }

    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y);
}

static void upper_rturn180_3d(void) {
    return;
}

static void lower_jump_3d(void) {
    return;
}

static void upper_jump_3d(void) {
    return;
}

static void lower_guard_3d(SubCharacter* p) {
    u_short frame; // r2

    frame = shCharacterAnimeFrameGet_(p, 2U);
    if (sh2jms.lower_prev != 21) {
        sh2jms.lower_prev = 21;
        p->spd_y = 0.0f;
        p->spd = 0.0f;
        p->spd_org = 0.0f;
        p->spd_roty = -PI;
        return;
    }
    if (frame < 10) {
        p->spd_org = p->spd = sh2jms.shock * dtf;
    } else {        
        p->spd_org = p->spd = 0.0f;
    }
    
    if (sh2jms.anime_pause & 1) {
        sh2jms.no_damage = 0;
        player_flg_on(&sh2jms.lower_st_flg, 1);
        player_flg_off(&sh2jms.lower_st_flg, 0x200000U);
        player_flg_off(&sh2jms.l_anime_st_flg, 1);
    }
    
}

static void upper_guard_3d(void) {
    if (sh2jms.anime_pause & 2) {
        player_flg_on(&sh2jms.upper_st_flg, 1);
        player_flg_off(&sh2jms.upper_st_flg, 0x200000);
        player_flg_off(&sh2jms.u_anime_st_flg, 1);
    }
}

static void lower_lstep_3d(void) {
    return;
}

static void upper_lstep_3d(void) {
    return;
}

static void lower_rstep_3d(void) {
    return;
}

static void upper_rstep_3d(void) {
    return;
}

#line 2000
void lower_hold_3d(SubCharacter* p) {
    float spd; // r20

    lower_hold(p);
    if (!sh2jms.lock_on) {
        switch (sh2jms.ctrl_unit) {
            case 0:
                if (sh2jms.pad[0].dash) {
                    spd = 2.4f * (1.5f * sh2jms.pad[0].pad3d.round_way);
                } else {
                    spd = 2.4f * sh2jms.pad[0].pad3d.round_way;
                }
                break;
            case 1:
                if (sh2jms.pad[0].dash) {
                    spd = 1.5f * sh2jms.pad[0].pad3d.round_way * (2.4f * shFloatAbs(sh2jms.lstick_x));
                } else {
                    spd = sh2jms.pad[0].pad3d.round_way * (2.4f * shFloatAbs(sh2jms.lstick_x));
                }
                break;
        }
        p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (spd * dtf));
    }
}

static void upper_hold_3d(SubCharacter* p)  {
    upper_hold(p);
}

#line 2045
static void lower_release_3d(SubCharacter* p) {
    float spd; // r20

    lower_release(p);
    switch (sh2jms.ctrl_unit) {
        case 0:
            if (sh2jms.pad[0].dash) {
                spd = 2.4f * (1.5f *  sh2jms.pad[0].pad3d.round_way);
            } else {
                spd = 2.4f *  sh2jms.pad[0].pad3d.round_way;
            }
            break;
        case 1:
            if (sh2jms.pad[0].dash) {
                spd = 1.5f *  sh2jms.pad[0].pad3d.round_way * (2.4f * shFloatAbs(sh2jms.lstick_x));
            } else {
                spd =  sh2jms.pad[0].pad3d.round_way * (2.4f * shFloatAbs(sh2jms.lstick_x));
            }
            break;
    }

    p->rot.y = GET_REFLEX_ANGLE2(p->rot.y + (spd * dtf));
}

static void upper_release_3d(SubCharacter* p) {
    upper_release(p);
}

static void lower_attack_3d(SubCharacter* p) {
    lower_attack(p);
}

static void upper_attack_3d(SubCharacter* p) {
    upper_attack(p);
}

static void lower_kick_3d(SubCharacter* p) {
    lower_kick(p);
}

static void upper_kick_3d(SubCharacter* p) {
    upper_kick(p);
}

static void lower_fall_3d(SubCharacter* p) {
    lower_fall(p);
}

static void upper_fall_3d(SubCharacter* p) {
    upper_fall(p);
}

static void lower_damage_3d(SubCharacter* p) {
    lower_damage(p);
}

static void upper_damage_3d(SubCharacter* p) {
    upper_damage(p);
}

static void lower_to_stand_3d(SubCharacter* p) {
    lower_to_stand(p);
}

static void upper_to_stand_3d(SubCharacter* p) {
    upper_to_stand(p);
}

static void lower_wall_f_3d(SubCharacter* p) {
    u_short frame; // r2
    
    frame = shCharacterAnimeFrameGet_(p, 2);
    
    if ((frame == 4) || (9 < frame)) {
        p->spd = 0.0f;
    } else if ((4 < frame) && (frame < 10)) {
        
        switch (sh2jms.lower_prev) {
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
                p->spd_roty = -PI;
                break;
            case JMS_ST_L_RSRUN:
                p->spd_roty = -QUARTER_TURN;
                break;
            case JMS_ST_L_LSRUN:
                p->spd_roty = QUARTER_TURN;
                break;
        }
        
        p->spd += (5.0f * dtf);
        p->spd = (p->spd > 1.2f) ? 1.2f : p->spd;
    }
    p->spd_org = p->spd;
    
    if (sh2jms.anime_pause & 1) {
        player_flg_on(&sh2jms.lower_st_flg, 1);
    }
}

static void upper_wall_f_3d(SubCharacter* p) {
    upper_wall_f(p);
}

static void lower_event_3d(SubCharacter* p) {
    lower_event(p);
}

static void upper_event_3d(SubCharacter* p) {
    upper_event(p);
}

static void PlayerUpdateStatus3D(SubCharacter* this) {
    dt = shGetDF();
    dtf = shGetDT();
    
    PlayerSetDT();
    
    PlayerUpdateStatus(this);
}

static void PlayerUpdateStatusStand3D(SubCharacter* this) {
    shPlayerWork* w = &sh2jms;  // r2
    
    lower_st_set(0, w);
    lower_flg_set(0, w);
    upper_st_set(0, w);
    upper_flg_set(0, w);
    player_flg_on(&w->lower_st_flg, 1);
    player_flg_on(&w->upper_st_flg, 1);
}


void PlayerUpdateStatusLower3D(SubCharacter* this) {
    
    shPlayerWork* w = &sh2jms;                // r16
    PAD_INFO* p = &sh2jms.pad;                // r17
    PAD_3D* p3d = &sh2jms.pad[0].pad3d;       // r18
    SubCharacterDisp* scp_d = &sh2jms.player; // r2

    
    
    
    
    
    
    
    
    
    
    
    if (lower_flg_on(1 << JMS_ST_L_FALL)) {
        if (w->lower_now != JMS_ST_L_FALL) {
            lower_st_set(JMS_ST_L_FALL, w);
            lower_flg_set(JMS_ST_L_FALL, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    
    
    
    
    
    if (lower_flg_on(1 << JMS_ST_L_GUARD)) {
        if (w->lower_now != JMS_ST_L_GUARD) {
            lower_st_set(21, w);
            lower_flg_set(21, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    
    
    
    
    if (lower_flg_on(1 << JMS_ST_L_DAMAGE)) {
        if (w->lower_now != JMS_ST_L_DAMAGE) {
            lower_st_set(JMS_ST_L_DAMAGE, w);
            lower_flg_set(JMS_ST_L_DAMAGE, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    
    
    
    
    
    
    if (lower_flg_on(1 << JMS_ST_L_EVENT)) {
        if (w->lower_now != JMS_ST_L_EVENT) {
            lower_st_set(JMS_ST_L_EVENT, w);
            lower_flg_set(JMS_ST_L_EVENT, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    
    
    
    
    
    
    if (w->upper_now == 0x1C) {
        switch (w->lower_now) { /* switch 1; irregular */
            case JMS_ST_L_WALK:
            case JMS_ST_L_BACK:
            case JMS_ST_L_LSWALK:
            case JMS_ST_L_RSWALK:
    
                
                
                
                
                
                if ((sh2jms.weapon == 1) || (sh2jms.weapon == 4)) {
                    if ((actwithwep_flg_on(1 << JMS_ST_L_LROUND)) && (u_anime_flg_on(1 << JMS_ST_L_LROUND) == 0)) {
                
                        return;
                    }
                    break;
                }
                
                
                
                
                
                
                if ((actwithwep_flg_on(1 << JMS_ST_L_LROUND)) && ((u_anime_flg_on(1 << JMS_ST_L_LROUND) == 0) || (sh2jms.strike_splash_flg))) {
                
                    return;
                }
                break;
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            case JMS_ST_L_RUN1:
            case JMS_ST_L_RUN2:
            case JMS_ST_L_RUN3:
            case JMS_ST_L_LSRUN:
            case JMS_ST_L_RSRUN:
                if ((sh2jms.weapon == 1) || (sh2jms.weapon == 4)) {
                    if ((actwithwep_flg_on(0x80)) && (u_anime_flg_on(1 << JMS_ST_L_LROUND) == 0)) {
                
                        return;
                    }
                }
                else if (sh2jms.map_mode == 0) {
                    
                    
                    
                    
                    
                    
                    
                    if ((actwithwep_flg_on(0x80)) && ((u_anime_flg_on(1 << JMS_ST_L_LROUND) == 0) || (sh2jms.strike_splash_flg))) {
                        
                        return;
                    }
                }
                break;
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            
            case JMS_ST_L_HOLD:
            case JMS_ST_L_ATTACK:
                if ((sh2jms.weapon == 1) || (sh2jms.weapon == 4)) {
                    if (l_anime_flg_on(1 << JMS_ST_L_LROUND) == 0) {
            
                        return;
                    }
                    break;
                }
                
                
                
                
                if ((l_anime_flg_on(1 << JMS_ST_L_LROUND) == 0) || (sh2jms.strike_splash_flg)) {
                
                    return;
                }
        }
    }
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    if ((this->eye.kind == 1) && (sh2jms.inner_to_wall <= -0.85f) && !(sh2jms.running_time < 3.0f)) {
        
        if (lower_flg_on(1 << JMS_ST_L_WALL_F)) {
            lower_st_set(17, w);
            lower_flg_set(17, w);
        }
    }
    
    
    
    
    switch (PlayerCheckTurn180()) { /* switch 2; irregular */
        case -1:
            if ((lower_flg_on(1 << JMS_ST_L_LTURN)) && (w->hold_type == -1)) {
                if (w->lower_now != JMS_ST_L_LTURN) {
                    lower_st_set(JMS_ST_L_LTURN, w);
                    lower_flg_set(JMS_ST_L_LTURN, w);
                    player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
                }
                ;
                REFLEX_ANGLE(w->dist_rot.y, this->rot.y - PI);
                
                w->dist_rot.w = 0.0f;
                return;
            }
            break;
        case 1:
            if ((lower_flg_on(1 << JMS_ST_L_RTURN)) && (w->hold_type == -1)) {
                if (w->lower_now != JMS_ST_L_RTURN) {
                    lower_st_set(19, w);
                    lower_flg_set(19, w);
                    player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
                }
                
                REFLEX_ANGLE(w->dist_rot.y, this->rot.y - PI);
                
                w->dist_rot.w = 0.0f;
                return;
            }
    }
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    if ((p->forward) || (p->lstickY < 0)) {
    
        
        
        
        PlayerCheckStraightLine(this, this->spd_roty);
        
        
        
        
        
        if ((p->dash) && !sh2jms.cannot_run) {
        
            
            
            
            
            
            if ((lower_flg_on(1 << JMS_ST_L_RUN3)) && (sh2jms.map_mode == 0) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(0x80))))) {
            
                
                
                
                
                
                
                if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND)))) {
                        
                    if (w->lower_now != JMS_ST_L_RUN3) {
                        lower_st_set(JMS_ST_L_RUN3, w);
                        lower_flg_set(JMS_ST_L_RUN3, w);
                        
                        if (this->spd < 3.0f)
                            this->spd = 3.0f;
                    }
                }
                return;
            }
            if ((lower_flg_on(1 << JMS_ST_L_RUN2)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(0x80))))) {
                
                
                
                
                if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND)))) {

                    if (w->lower_now != JMS_ST_L_RUN2) {
                        lower_st_set(JMS_ST_L_RUN2, w);
                        lower_flg_set(JMS_ST_L_RUN2, w);
                        
                        if (this->spd < 2.5f)
                            this->spd = 2.5f;
                    }
                }
                return;
            }
            if ((lower_flg_on(1 << JMS_ST_L_RUN1)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(0x80))))) {
                if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_RUN1)) {
                    lower_st_set(JMS_ST_L_RUN1, w);
                    lower_flg_set(JMS_ST_L_RUN1, w);
                    if (this->spd < 1.5f) {
                        this->spd = 1.5f;
                    }
                }
                return;
            }
        }
        if (((p->dash == 0) || (w->hold_type != -1) || (sh2jms.cannot_run)) && (lower_flg_on(1 << JMS_ST_L_WALK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(1 << JMS_ST_L_LROUND))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_WALK)) {
                lower_st_set(9, w);
                lower_flg_set(9, w);
                if (this->spd < 0.6f) {
                    this->spd = 0.6f;
                }
            }
            return;
        }
    }
    if (((p->backward) || (p->lstickY > 0)) && (lower_flg_on(1 << JMS_ST_L_BACK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(1 << JMS_ST_L_LROUND))))) {
        if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_BACK)) {
            lower_st_set(8, w);
            lower_flg_set(8, w);
            this->spd = 0.6f;
        }
        return;
    }
    if ((p3d->lslide) && ((p3d->rslide == 0) || (w->lower_now == JMS_ST_L_LSRUN))) {
        float roty;
        switch (w->lower_prev) {
            case 9:
            case 0xC:
            case 0xD:
            case 0xE:
                roty = this->spd_roty;
                break;
            default:
                roty = -QUARTER_TURN;
                break;
        }
        PlayerCheckStraightLine(this, roty);
        if ((p->dash) && !sh2jms.cannot_run && (lower_flg_on(1 << JMS_ST_L_LSRUN)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(0x80))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_LSRUN)) {
                lower_st_set(JMS_ST_L_LSRUN, w);
                lower_flg_set(JMS_ST_L_LSRUN, w);
                this->spd = 2.0f;
            }
            return;
        }
        if (((p->dash == 0) || (w->hold_type != -1) || (sh2jms.cannot_run)) && (lower_flg_on(1 << JMS_ST_L_LSWALK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(1 << JMS_ST_L_LROUND))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_LSWALK)) {
                lower_st_set(JMS_ST_L_LSWALK, w);
                lower_flg_set(JMS_ST_L_LSWALK, w);
                if (this->spd < 0.6f) {
                    this->spd = 0.6f;
                }
            }
            return;
        }
    }
    if ((p3d->rslide) && ((p3d->lslide == 0) || (w->lower_now == JMS_ST_L_RSRUN))) {
        float roty;
        switch (w->lower_prev) {
            case 9:
            case 0xC:
            case 0xD:
            case 0xE:
                roty = this->spd_roty;
                break;
            default:
                roty = QUARTER_TURN;
                break;
        }
        PlayerCheckStraightLine(this, roty);
        if ((p->dash) && !sh2jms.cannot_run && (lower_flg_on(1 << JMS_ST_L_RSRUN)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(0x80))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_RSRUN)) {
                lower_st_set(16, w);
                lower_flg_set(16, w);
                this->spd = 2.0f;
            }
            return;
        }
        if (((p->dash == 0) || (w->hold_type != -1) || (sh2jms.cannot_run)) && (lower_flg_on(1 << JMS_ST_L_RSWALK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == 0x1C) && (actwithwep_flg_on(1 << JMS_ST_L_LROUND))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(1 << JMS_ST_L_LROUND))) && (w->lower_now != JMS_ST_L_RSWALK)) {
                lower_st_set(11, w);
                lower_flg_set(11, w);
                if (this->spd < 0.6f) {
                    this->spd = 0.6f;
                }
            }
            return;
        }
    }
    if (((p->lround) || (p->lstickX < 0)) && (lower_flg_on(1 << JMS_ST_L_LROUND))) {
        if (w->lower_now != JMS_ST_L_LROUND) {
            lower_st_set(6, w);
            lower_flg_set(6, w);
        }
        return;
    }
    if (((p->rround) || (p->lstickX > 0)) && (lower_flg_on(1 << JMS_ST_L_RROUND))) {
        if (w->lower_now != JMS_ST_L_RROUND) {
            lower_st_set(7, w);
            lower_flg_set(7, w);
        }
        return;
    }
    if ((w->l_anime_st_flg == 0) && (shPadPress(0, key_config.dash)) && (sh2jms.weapon != 8) && (lower_flg_on(16))) {
        if (w->lower_now != JMS_ST_L_READY) {
            lower_st_set(4, w);
            lower_flg_set(4, w);
        }
        return;
    }
    if (lower_flg_on(1 << JMS_ST_L_READYOFF)) {
        if (w->lower_now != JMS_ST_L_READYOFF) {
            lower_st_set(5, w);
            lower_flg_set(5, w);
        }
        return;
    }
    if ((lower_flg_on(1 << JMS_ST_L_TIRED)) && (PlayerSearchVIewButtonCheck() == 0)) {
        if (w->lower_now != JMS_ST_L_TIRED) {
            lower_st_set(3, w);
            lower_flg_set(3, w);
        }
        return;
    }
    if (lower_flg_on(1)) {
        if (w->lower_now != JMS_ST_L_STAND) {
            lower_st_set(0, w);
            lower_flg_set(0, w);
            sh2jms.no_damage = 0;
            sh2jms.player->battle.id = 0;
            if (sh2jms.lower_prev == 0x19) {
                sh2jms.muteki_time = 2.0f;
            }
        }
        return;
    }
    if (shPadPress(0, key_config.ready) == 0) {
        w->non_input += dtf;
    }
    if (!(w->non_input < 10.0f) && (PlayerSearchVIewButtonCheck() == 0)) {
        if (w->enemy_around) {
            if (lower_flg_on(4)) {
                if (w->lower_now != JMS_ST_L_ALERT) {
                    lower_st_set(2, w);
                    lower_flg_set(2, w);
                }
                return;
            }
        } else if ((lower_flg_on(2)) && (w->lower_now != JMS_ST_L_RELAX)) {
            lower_st_set(1, w);
            lower_flg_set(1, w);
        }
    }
}

void PlayerUpdateStatusUpper3D(SubCharacter* this) {
    shPlayerWork* w = &sh2jms;      // r16
    PAD_INFO* p = &w->pad;          // r17
    PAD_INFO* p_pre = &w->pad[1];   // r18
    PAD_3D* p3d = &w->pad[0].pad3d; // r2

    switch (w->lower_now) {
        case JMS_ST_L_GUARD:
            if (w->upper_now != JMS_ST_L_GUARD) {
                upper_st_set(JMS_ST_U_GUARD, w);
                upper_flg_set(JMS_ST_U_GUARD, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
            }
            return;
        case JMS_ST_L_DAMAGE:
            if (w->upper_now != JMS_ST_L_DAMAGE) {
                upper_st_set(JMS_ST_U_DAMAGE, w);
                upper_flg_set(JMS_ST_U_DAMAGE, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
            }
            return;
        case JMS_ST_L_FALL:
            if (w->upper_now != JMS_ST_L_FALL) {
                upper_st_set(JMS_ST_U_FALL, w);
                upper_flg_set(JMS_ST_U_FALL, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
            }
            return;
        case JMS_ST_L_WALL_F:
            if (w->upper_now != JMS_ST_L_WALL_F) {
                upper_st_set(JMS_ST_U_WALL_F, w);
                upper_flg_set(JMS_ST_U_WALL_F, w);
            }
            return;
        case JMS_ST_L_EVENT:
            if (w->upper_now != JMS_ST_L_EVENT) {
                upper_st_set(JMS_ST_U_EVENT, w);
                upper_flg_set(JMS_ST_U_EVENT, w);
            }
            return;
        default:
            if ((w->weapon != 0) && (u_anime_flg_on(2) == 0)) {
                if (p->hold != 0) {
                    if (upper_flg_on(1 << JMS_ST_U_HOLD) != 0) {
                        if (w->upper_now != JMS_ST_L_HOLD) {
                            upper_st_set(JMS_ST_U_HOLD, w);
                            upper_flg_set(JMS_ST_U_HOLD, w);
                            actwithwep_flg_set(w->weapon, w);
                            if (sh2jms.upper_prev != 0x1C) {
                                if ((playing.battle_level != 1) && (playing.battle_level != 0)) {
                                    int unknown = 0;
                                } else {
                                    ItemWeaponReload(PlayerNowItemName(sh2jms.weapon), 1);
                                }
                            }
                            PlayerGetTarget();
                            PlayerCheckBothArmsAngle(this);
                        } else if (w->target != NULL) {
                            if (((p_pre->lstickX == 0) && (p->lstickX > 0)) || (shPadTrigger(0, key_config.right_turn) != 0)) {
                                PlayerChangeTarget(1);
                            }
                            if (((p_pre->lstickX == 0) && (p->lstickX < 0)) || (shPadTrigger(0, key_config.left_turn) != 0)) {
                                PlayerChangeTarget(-1);
                            }
                            PlayerCheckBothArmsAngle(this);
                        }
                        if ((w->weapon == 1) && (w->target == NULL) && (w->lock_on != 0)) {
                            player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
                            if (w->lower_now == 0x1A) {
                                player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_U_LROUND);
                            }
                        }
                        if (w->target != NULL) {
                            w->lock_on = 1;
                        } else {
                            w->lock_on = 0;
                        }
                        return;
                    }
                } else if (upper_flg_on(1 << JMS_ST_U_RELEASE) != 0) {
                    if (w->upper_now != JMS_ST_L_RELEASE) {
                        upper_st_set(JMS_ST_U_RELEASE, w);
                        upper_flg_set(JMS_ST_U_RELEASE, w);
                        player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
                        actwithwep_flg_set(0U, w);
                        sh2jms.target = NULL;
                    }
                    return;
                }
            }
            switch (w->lower_now) {
                case JMS_ST_L_STAND:
                    if (!upper_flg_on(1 << JMS_ST_U_STAND))
                        break;
                    if (!w->upper_now)
                        break;
                    upper_st_set(JMS_ST_U_STAND, w);
                    upper_flg_set(JMS_ST_U_STAND, w);
                    return;
                case JMS_ST_L_RELAX:
                    if ((upper_flg_on(1 << JMS_ST_U_RELAX) != 0) && (w->upper_now != JMS_ST_L_RELAX)) {
                        upper_st_set(JMS_ST_U_RELAX, w);
                        upper_flg_set(JMS_ST_U_RELAX, w);
                        return;
                    }
                    break;
                case JMS_ST_L_ALERT:
                    if ((upper_flg_on(1 << JMS_ST_U_ALERT) != 0) && (w->upper_now != JMS_ST_L_ALERT)) {
                        upper_st_set(JMS_ST_U_ALERT, w);
                        upper_flg_set(JMS_ST_U_ALERT, w);
                        return;
                    }
                    break;
                case JMS_ST_L_TIRED:
                    if ((upper_flg_on(1 << JMS_ST_U_TIRED) != 0) && (w->upper_now != JMS_ST_L_TIRED)) {
                        upper_st_set(JMS_ST_U_TIRED, w);
                        upper_flg_set(JMS_ST_U_TIRED, w);
                        return;
                    }
                    break;
                case JMS_ST_L_READY:
                    if ((w->u_anime_st_flg == 0) && (upper_flg_on(1 << JMS_ST_U_READY) != 0) && (w->upper_now != JMS_ST_L_READY)) {
                        upper_st_set(JMS_ST_U_READY, w);
                        upper_flg_set(JMS_ST_U_READY, w);
                        return;
                    }
                    break;
                case JMS_ST_L_READYOFF:
                    if ((upper_flg_on(1 << JMS_ST_U_READYOFF) != 0) && (w->upper_now != JMS_ST_L_READYOFF)) {
                        upper_st_set(JMS_ST_U_READYOFF, w);
                        upper_flg_set(JMS_ST_U_READYOFF, w);
                        player_flg_on(&w->u_anime_st_flg, 2);
                        player_flg_off(&w->upper_st_flg, 1 << JMS_ST_U_RUN3);
                        return;
                    }
                    break;
                case JMS_ST_L_LROUND:
                    if ((upper_flg_on(1 << JMS_ST_U_LROUND) != 0) && (w->upper_now != JMS_ST_L_LROUND)) {
                        upper_st_set(JMS_ST_U_LROUND, w);
                        upper_flg_set(JMS_ST_U_LROUND, w);
                        return;
                    }
                    break;
                case JMS_ST_L_RROUND:
                    if ((upper_flg_on(1 << JMS_ST_U_RROUND) != 0) && (w->upper_now != JMS_ST_L_RROUND)) {
                        upper_st_set(JMS_ST_U_RROUND, w);
                        upper_flg_set(JMS_ST_U_RROUND, w);
                        return;
                    }
                    break;
                case JMS_ST_L_BACK:
                    if ((upper_flg_on(1 << JMS_ST_U_BACK) != 0) && (w->upper_now != JMS_ST_L_BACK)) {
                        upper_st_set(JMS_ST_U_BACK, w);
                        upper_flg_set(JMS_ST_U_BACK, w);
                        if (sh2jms.act_with_wep & 1) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_WALK:
                    if ((upper_flg_on(1 << JMS_ST_U_WALK) != 0) && (w->upper_now != JMS_ST_L_WALK)) {
                        upper_st_set(JMS_ST_U_WALK, w);
                        upper_flg_set(JMS_ST_U_WALK, w);
                        if (sh2jms.act_with_wep & 1) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_LSWALK:
                    if ((upper_flg_on(1 << JMS_ST_U_LSWALK) != 0) && (w->upper_now != JMS_ST_L_LSWALK)) {
                        upper_st_set(JMS_ST_U_LSWALK, w);
                        upper_flg_set(JMS_ST_U_LSWALK, w);
                        if (sh2jms.act_with_wep & 1) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_RSWALK:
                    if ((upper_flg_on(1 << JMS_ST_U_RSWALK) != 0) && (w->upper_now != JMS_ST_L_RSWALK)) {
                        upper_st_set(JMS_ST_U_RSWALK, w);
                        upper_flg_set(JMS_ST_U_RSWALK, w);
                        if (sh2jms.act_with_wep & 1) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_RUN1:
                    if ((upper_flg_on(1 << JMS_ST_U_RUN1) != 0) && (w->upper_now != JMS_ST_L_RUN1)) {
                        upper_st_set(JMS_ST_U_RUN1, w);
                        upper_flg_set(JMS_ST_U_RUN1, w);
                        if (sh2jms.act_with_wep & 2) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_RUN2:
                    if ((upper_flg_on(1 << JMS_ST_U_RUN2) != 0) && (w->upper_now != JMS_ST_L_RUN2)) {
                        upper_st_set(JMS_ST_U_RUN2, w);
                        upper_flg_set(JMS_ST_U_RUN2, w);
                        if (sh2jms.act_with_wep & 2) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_RUN3:
                    if ((upper_flg_on(1 << JMS_ST_U_RUN3) != 0) && (w->upper_now != JMS_ST_L_RUN3)) {
                        upper_st_set(JMS_ST_U_RUN3, w);
                        upper_flg_set(JMS_ST_U_RUN3, w);
                        if (sh2jms.act_with_wep & 2) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_LSRUN:
                    if ((upper_flg_on(1 << JMS_ST_U_LSRUN) != 0) && (w->upper_now != JMS_ST_L_LSRUN)) {
                        upper_st_set(JMS_ST_U_LSRUN, w);
                        upper_flg_set(JMS_ST_U_LSRUN, w);
                        if (sh2jms.act_with_wep & 2) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_RSRUN:
                    if ((upper_flg_on(1 << JMS_ST_U_RSRUN) != 0) && (w->upper_now != JMS_ST_L_RSRUN)) {
                        upper_st_set(JMS_ST_U_RSRUN, w);
                        upper_flg_set(JMS_ST_U_RSRUN, w);
                        if (sh2jms.act_with_wep & 2) {
                            player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                            return;
                        }
                    }
                    break;
                case JMS_ST_L_LTURN:
                    if (w->upper_now != JMS_ST_L_LTURN) {
                        upper_st_set(JMS_ST_U_LTURN, w);
                        upper_flg_set(JMS_ST_U_LTURN, w);
                        player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
                        return;
                    }
                    break;
                case JMS_ST_L_RTURN:
                    if (w->upper_now != JMS_ST_L_RTURN) {
                        upper_st_set(JMS_ST_U_RTURN, w);
                        upper_flg_set(JMS_ST_U_RTURN, w);
                        player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
                        return;
                    }
                    break;
                case JMS_ST_L_JUMP:
                    if (w->upper_now != JMS_ST_L_JUMP) {
                        upper_st_set(JMS_ST_U_JUMP, w);
                        upper_flg_set(JMS_ST_U_JUMP, w);
                    }
                    break;
                case JMS_ST_L_GUARD:
                case JMS_ST_L_LSTEP:
                case JMS_ST_L_RSTEP:
                case JMS_ST_L_FALL:
                case JMS_ST_L_DAMAGE:
                case JMS_ST_L_HOLD:
                case JMS_ST_L_RELEASE:
                case JMS_ST_L_ATTACK:
                case JMS_ST_L_KICK:
                case JMS_ST_L_TO_STAND:
                    break;
            }
            break;
    }
} 


#line 3527
void PlayerUpdatePosition3D(SubCharacter* this) {
    void (*lower_func)(SubCharacter*); // r2
    void (*upper_func)(SubCharacter*); // r2

    float cos_x; // r20
    float cos_z; // r29+0x30

    ASSERT_ON_LINE(sh2jms.lower_now >= 0 && sh2jms.lower_now < 32, 3579);
    ASSERT_ON_LINE(sh2jms.upper_now >= 0 && sh2jms.upper_now < 32, 3580);

    lower_func = func_list_lower[sh2jms.lower_now];
    lower_func(this);

    upper_func = func_list_upper[sh2jms.upper_now];
    upper_func(this);

    if (PlayerWaterRoadIsOn()) {
        this->spd_org *= 0.65f;
    }

    this->pos_spd.x = this->spd_org * dtf * shSinF(GET_REFLEX_ANGLE2(this->rot.y + this->spd_roty));
    this->pos_spd.z = this->spd_org * dtf * shCosF(GET_REFLEX_ANGLE2(this->rot.y + this->spd_roty));
    this->pos_spd.y = this->spd_y;
    
    cos_x = shCosF(sh2jms.r_foot.hobj.wall.nl[0]);
    cos_z = shCosF(sh2jms.r_foot.hobj.wall.nl[2]);
    
    this->pos_spd.x = cos_x * (this->pos_spd.x * cos_x);
    this->pos_spd.z = cos_z * (this->pos_spd.z * cos_z);
    
    sh2jms.pos.x = this->pos_spd.x;
    sh2jms.pos.y = this->pos_spd.y;
    sh2jms.pos.z = this->pos_spd.z;
    
    sh2jms.pos.x = sh2jms.pos.x * 500.0f;
    sh2jms.pos.y = sh2jms.pos.y * 500.0f;
    sh2jms.pos.z = sh2jms.pos.z * 500.0f;
}

static void PlayerUpdateStatusLower2nd3D(SubCharacter* this) { // not line matched
    shPlayerWork* w = &sh2jms; // r16

    
    switch (w->upper_now) {
        case JMS_ST_U_HOLD:
            if (lower_flg_on(0x4000000)) {
                if (w->lower_now != JMS_ST_L_HOLD) {
                    lower_st_set(JMS_ST_L_HOLD, w);
                    lower_flg_set(JMS_ST_L_HOLD, w);
                }
            }
            break;
        case JMS_ST_U_RELEASE:
            if (lower_flg_on(0x8000000)) {
                if (w->lower_now != JMS_ST_L_RELEASE) {
                    lower_st_set(JMS_ST_L_RELEASE, w);
                    lower_flg_set(JMS_ST_L_RELEASE, w);
                    player_flg_on(&w->l_anime_st_flg, 0x40);
                }
            }
            break;
        case JMS_ST_U_ATTACK:
            if (lower_flg_on(0x10000000)) {
                if (w->lower_now != JMS_ST_L_ATTACK || w->lower_prev == JMS_ST_L_ATTACK) {
                    lower_st_set(JMS_ST_L_ATTACK, w);
                    lower_flg_set(JMS_ST_L_ATTACK, w);
                }
            } else {
                if (lower_flg_on(0x4000000)) {
                    if (w->lower_now != JMS_ST_L_HOLD) {
                        lower_st_set(JMS_ST_L_HOLD, w);
                        lower_flg_set(JMS_ST_L_HOLD, w);
                        player_flg_off(&w->lower_st_flg, 0x1000);
                        player_flg_off(&w->lower_st_flg, 0x2000);
                        player_flg_off(&w->lower_st_flg, 0x4000);
                        player_flg_off(&w->lower_st_flg, 0x10000);
                        player_flg_off(&w->lower_st_flg, 0x8000);
                        player_flg_off(&w->lower_st_flg, 0x100);
                        player_flg_off(&w->lower_st_flg, 0x200);
                        player_flg_off(&w->lower_st_flg, 0x800);
                        player_flg_off(&w->lower_st_flg, 0x400);
                    }
                }
            }
            break;        
        case JMS_ST_U_KICK:
            break;
    }
    
    switch (w->lower_now) {
        case JMS_ST_L_RUN1:
        case JMS_ST_L_RUN2:
        case JMS_ST_L_RUN3:
        case JMS_ST_L_RSRUN:
        case JMS_ST_L_LSRUN:
            w->running = 1;
            break;
        default:
            w->running = 0;
            break;
    }
}

static void PlayerCheckAttack3D(SubCharacter* this) {
    PlayerCheckAttack(this);
}

void PlayerCheckControl3D(SubCharacter* this) {
    PlayerUpdateStatus3D(this);
    PlayerUpdateStatusLower3D(this);
    PlayerUpdateStatusUpper3D(this);
    PlayerCheckAttack3D(this);
    PlayerUpdateStatusLower2nd3D(this);
}


static void (*func_list_lower[32])(SubCharacter*) = {
    lower_stand_3d,
    lower_relax_3d,
    lower_alert_3d,
    lower_tired_3d,
    lower_ready_3d,
    lower_readyoff_3d,
    lower_lround_3d,
    lower_rround_3d,
    lower_back_3d,
    lower_walk_3d,
    lower_lswalk_3d,
    lower_rswalk_3d,
    lower_run1_3d,
    lower_run2_3d,
    lower_run3_3d,
    lower_lsrun_3d,
    lower_rsrun_3d,
    lower_wall_f_3d,
    lower_lturn180_3d,
    lower_rturn180_3d,
    lower_jump_3d,
    lower_guard_3d,
    lower_lstep_3d,
    lower_rstep_3d,
    lower_fall_3d,
    lower_damage_3d,
    lower_hold_3d,
    lower_release_3d,
    lower_attack_3d,
    lower_kick_3d,
    lower_to_stand_3d,
    lower_event_3d
};

static void (*func_list_upper[32])(SubCharacter*) = {
    upper_stand_3d,
    upper_relax_3d,
    upper_alert_3d,
    upper_tired_3d,
    upper_ready_3d,
    upper_readyoff_3d,
    upper_lround_3d,
    upper_rround_3d,
    upper_back_3d,
    upper_walk_3d,
    upper_lswalk_3d,
    upper_rswalk_3d,
    upper_run1_3d,
    upper_run2_3d,
    upper_run3_3d,
    upper_lsrun_3d,
    upper_rsrun_3d,
    upper_wall_f_3d,
    upper_lturn180_3d,
    upper_rturn180_3d,
    upper_jump_3d,
    upper_guard_3d,
    upper_lstep_3d,
    upper_rstep_3d,
    upper_fall_3d,
    upper_damage_3d,
    upper_hold_3d,
    upper_release_3d,
    upper_attack_3d,
    upper_kick_3d,
    upper_to_stand_3d,
    upper_event_3d
};
