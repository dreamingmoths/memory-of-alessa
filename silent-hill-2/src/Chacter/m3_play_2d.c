#include "common.h"
#include "Chacter/character.h"
#include "Chacter/m3_sc.h"
#include "Chacter/m3_play.h"
#include "SH2_common/playing_info.h"
#include "SH2_common/pad.h"
#include "SH2_common/sh2dt.h"
#include "SH2_common/sh_vu0.h"
#include "Event/item.h"

static float lstickY_tmp_1026 = 0.0f;
static float lstickY_tmp_1211 = 0.0f;
static float lstickY_tmp_1266 = 0.0f;
static float lstickY_tmp_1337 = 0.0f;

static int dt;
static float dtf;

static float angle;

static void (*func_list_upper[32])(SubCharacter*);
static void (*func_list_lower[32])(SubCharacter*);

#define GET_REFLEX_ANGLE2(x) (((x) > PI) ? (x) - TAU : ((x) < -PI) ? (x) + TAU : (x))

static inline void shCharacterLowerAnimeSpeedAdd(SubCharacter* p, short speed) {
    shCharacterAnimeSpeedAdd_(p, 2, speed);
}
static inline void shCharacterUpperAnimeSpeedAdd(SubCharacter* p, short speed) {
    shCharacterAnimeSpeedAdd_(p, 1, speed);
}

void PlayerChangeAngleToCameraY(SubCharacter* this) {
    float diff;
    float step;

    diff = shAngleRegulate(this->rot.y - this->spd_roty);
    step = (diff / 3.0915927410125734) * (20.0f * dtf);

    if (diff >= 0.0f) {
        if ((diff - step) <= 0.0f) {
            this->rot.y = this->spd_roty;
        } else {
            this->rot.y -= step;
        }
    } else if ((diff - step) >= 0.0f) {
        this->rot.y = this->spd_roty;
    } else {
        this->rot.y -= step;
    }
    this->rot.y = shAngleRegulate(this->rot.y);
}



















































































































/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001114C0 -> 0x001115E0
*/
#line 122
static void lower_walk_2d_nata(SubCharacter* p) {
    short frame; // r3
    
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

























    #line 177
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



























    #line 231
    frame = shCharacterAnimeFrameGet_(p, 2);
    
    
    
    
    
    
    
    
    
    
    
    
    
    #line 246
    p->spd = move_spd_tbl[frame];
    ASSERT_ON_LINE(frame >= 0 && frame <= 23, 247);

    
    shCharacterAnimeSpeedAdd_(p, 2, motion_spd_tbl[frame]);
    shCharacterAnimeSpeedAdd_(p, 1, motion_spd_tbl[frame]);
}


static void lower_stand_2d(SubCharacter* p) {
    lower_stand(p);
}

static void upper_stand_2d(SubCharacter* p) {
    upper_stand(p);
}

static void lower_relax_2d(SubCharacter* p) {
    lower_relax(p);
}

static void upper_relax_2d(SubCharacter* p) {
    upper_relax(p);
}

static void lower_alert_2d(SubCharacter* p) {
    lower_alert(p);
}

static void upper_alert_2d(SubCharacter* p) {
    upper_alert(p);
}

static void lower_tired_2d(SubCharacter* p) {
    lower_tired(p);
}

static void upper_tired_2d(SubCharacter* p) {
    upper_tired(p);
}

static void lower_ready_2d(SubCharacter* p) {
    lower_ready(p);
}

static void upper_ready_2d(SubCharacter* p) {
    upper_ready(p);
}

static void lower_readyoff_2d(SubCharacter* p) {
    lower_readyoff(p);
}

static void upper_readyoff_2d(SubCharacter* p) {
    upper_readyoff(p);
}












#line 315
static void lower_walk_2d(SubCharacter* p) {
    short ana_spd; // r16

    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        lower_walk_2d_nata(p);
    } else {
        switch (sh2jms.ctrl_unit) {                 /* switch 1; irregular */
            case 0:                                     /* switch 1 */
                if (p->spd > 0.0f && (sh2jms.lower_prev == JMS_ST_L_BACK)) {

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
                p->spd = 1.5f * sh2jms.lstick_p;
                shCharacterLowerAnimeSpeedAdd(p, ana_spd = ((int) (896.0f * -(1.0f - (sh2jms.lstick_p)))));
                break;
        }
    }
    if ((sh2jms.lock_on != 0) && (sh2jms.pad[0].dash != 0)) {
        p->spd_org = 1.5f * p->spd;
        switch (sh2jms.ctrl_unit) {                 /* switch 2; irregular */
            case 0:                                     /* switch 2 */
                shCharacterAnimeSpeedAdd_(p, 2U, 0x200);
                break;
            case 1:                                     /* switch 2 */
                shCharacterAnimeSpeedAdd_(p, 2U, (short) ((f32) ana_spd + (512.0f * sh2jms.lstick_p)));
                break;
        }
        p->spd_org = MIN(p->spd_org, 2.25f);
    } else {
        p->spd_org = p->spd;
    }
    PlayerSetAttackWithWalkIsOk();
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00111A40 -> 0x00111AD8
*/
// Range: 0x111A40 -> 0x111AD8
static void upper_walk_2d(SubCharacter* p) {
    if (sh2jms.weapon != WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        switch (sh2jms.ctrl_unit) {
            default: return;
            case 1:
                shCharacterAnimeSpeedAdd_(p, 1U, (short)(896.0f * -(1.0f - sh2jms.lstick_p)));
        }
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00111AE0 -> 0x00111DE8
*/
// Range: 0x111AE0 -> 0x111DE8
static void lower_back_2d(SubCharacter* p) {
    static float lstickY_tmp = 0.0f; // @ 0x003C8428
    short ana_spd; // r2

    f32 temp_f3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 target_speed;

    if (sh2jms.upper_now != JMS_ST_U_ATTACK) {
    
        lstickY_tmp = sh2jms.lstick_y;
    }
    switch (sh2jms.ctrl_unit) {                     /* switch 1; irregular */
    case 0:                                         /* switch 1 */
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
    case 1:                                         /* switch 1 */
        p->spd = 1.2f * sh2jms.lstick_p;
        if (sh2jms.pad[0].dash != 0) {
            p->spd *= 1.5f;
        }
        shCharacterAnimeSpeedAdd_(p, 2U, (short) ((int)(512.0f * -(1.0f - sh2jms.lstick_p))));
        break;
    }
    if (sh2jms.pad[0].dash != 0) {
        p->spd_org = 1.5f * p->spd;
        switch (sh2jms.ctrl_unit) {                 /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            shCharacterAnimeSpeedAdd_(p, 2U, 0x200);
            break;
        case 1:                                     /* switch 2 */
            shCharacterAnimeSpeedAdd_(p, 2U, sh2jms.pad[0].pad2d.pow * 0xA);
            break;
        }
        p->spd_org = MIN(p->spd_org, 1.8000001f);
    } else {
        p->spd_org = p->spd;
    }
    PlayerSetAttackWithWalkIsOk();
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00111DF0 -> 0x001120B0
*/
// Range: 0x111DF0 -> 0x1120B0
static void lower_lswalk_2d(SubCharacter* p) {
    short ana_spd; // r16

    switch (sh2jms.ctrl_unit) {                     /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        if (!( p->spd <= 0.0f) && (sh2jms.lower_prev == 8)) {
            p->spd -= 5.1000004f * dtf;
            p->spd = MAX(p->spd, 0.0f);
        } else {
            if (p->spd > 1.3f) {
                p->spd -= 3.4f * p->spd; // @bug?
                p->spd = MAX(p->spd, 1.3f);
            } else {
                p->spd += 1.7f * dtf;
                p->spd = MIN(p->spd, 1.3f);
            }
        }
        break;
    case 1:                                         /* switch 1 */
        p->spd = 1.3f * sh2jms.lstick_p;
        shCharacterLowerAnimeSpeedAdd(p,  ana_spd = (short) (1001.0f * -(1.0f - sh2jms.lstick_p)));
        break;
    }
    p->spd_org = p->spd;
    if (sh2jms.pad[0].dash != 0) {
        p->spd_org = 1.5f * p->spd;
        switch (sh2jms.ctrl_unit) {                 /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            shCharacterAnimeSpeedAdd_(p, 2U, 0x200);
            break;
        case 1:                                     /* switch 2 */
            shCharacterAnimeSpeedAdd_(p, 2U, (short)(ana_spd + (512.0f * sh2jms.lstick_p)));
            break;
        }
        p->spd_org = MIN(p->spd_org, 1.9499999f);
    }
    PlayerSetAttackWithWalkIsOk();
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001120B0 -> 0x00112368
*/
// Range: 0x1120B0 -> 0x112368
static void lower_rswalk_2d(SubCharacter* p) {
    short ana_spd; // r16


    switch (sh2jms.ctrl_unit) {                     /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        if (!( p->spd <= 0.0f) && (sh2jms.lower_prev == 8)) {
            p->spd -= 5.1000004f * dtf;
            p->spd = MAX(p->spd, 0.0f);
        } else {
            if (p->spd > 1.3f) {
                p->spd -= 5.0f * p->spd; // @bug?
                p->spd = MAX(p->spd, 1.3f);
            } else {
                p->spd += 1.7f * dtf;
                p->spd = MIN(p->spd, 1.3f);
            }
        }
        break;
    case 1:                                         /* switch 1 */
        p->spd = 1.3f * sh2jms.lstick_p;
        shCharacterAnimeSpeedAdd_(p, 2U, ana_spd = ((short)(1024.0f * -(1.0f - sh2jms.lstick_p))));
        break;
    }
    p->spd_org = p->spd;
    if (sh2jms.pad[0].dash != 0) {
        p->spd_org = 1.5f * p->spd;
        switch (sh2jms.ctrl_unit) {                 /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            shCharacterAnimeSpeedAdd_(p, 2U, 0x200);
            break;
        case 1:                                     /* switch 2 */
            shCharacterAnimeSpeedAdd_(p, 2U, (short)((f32) ana_spd + (512.0f * sh2jms.lstick_p)));
            break;
        }
        p->spd_org = MIN(p->spd_org, 1.9499999f);
    }
    PlayerSetAttackWithWalkIsOk();
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112370 -> 0x0011257C
*/
// Range: 0x112370 -> 0x11257C
static void lower_run1_2d(SubCharacter* p) {
    static char lstickY_tmp = 0.0f; // @ 0x003C8430
    float target_speed; // r3


    lstickY_tmp = sh2jms.pad[0].lstickY;
    switch (sh2jms.ctrl_unit) {                     /* irregular */
    case 0:
        if (p->spd > 3.5f) {
            p->spd -= 3.0f * dtf;
            p->spd = MAX(p->spd, 3.5f);
        } else {
            p->spd += 3.0f * dtf;
            p->spd = MIN(p->spd, 3.5f);
        }
        break;
    case 1:
        target_speed = 3.5f * sh2jms.lstick_p;
        if (p->spd < target_speed) {
            p->spd += (3.0f * dtf);
        } else {
            p->spd -= (3.0f * dtf);
        }
        p->spd = MAX(p->spd, 2.0f);
        p->spd = MIN(p->spd, target_speed);
        break;
    }
    p->spd_org = p->spd;

    if (p->spd >= 3.5f && sh2jms.l_anime_st_flg == 0) {
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
        player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN1);
    }

    PlayerSetAttackWithRunIsOk();
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112580 -> 0x001125A0
*/
// Range: 0x112580 -> 0x1125A0
static void upper_run1_2d(SubCharacter* p) {
    upper_run1(p);
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001125A0 -> 0x00112910
*/
// Range: 0x1125A0 -> 0x112910
static void lower_run2_2d(SubCharacter* p) {
    static char lstickY_tmp = 0.0f; // @ 0x003C8438
    float target_speed; // r3

    lstickY_tmp = sh2jms.pad[0].lstickY;
    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }
    switch (sh2jms.ctrl_unit) {                     /* irregular */
    case 0:
        if (p->spd > 4.0f) {
            p->spd -= 3.0f * dtf;
            p->spd = MAX(p->spd, 4.0f);
        } else {
            p->spd += 3.0f * dtf;
            p->spd = MIN(p->spd, 4.0f);
        }
        if ((p->spd == 4.0f) && (sh2jms.l_anime_st_flg == 0) && (sh2jms.tired < sh2jms.tired_max) && (sh2jms.map_mode == 0)) {
            player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN3);
            player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
        }
        break;
    case 1:
        target_speed = 4.0f * sh2jms.lstick_p;
        if (p->spd < target_speed) {
            p->spd += (3.0f * dtf);
            p->spd = MIN(p->spd, target_speed);
        } else {
            p->spd -= (3.0f * dtf);
            p->spd = MAX(p->spd, target_speed);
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
    PlayerSetAttackWithRunIsOk();
    if (sh2jms.cannot_run == 0) {
        player_flg_on(&sh2jms.lower_st_flg, 0x20000U);
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112910 -> 0x00112930
*/
// Range: 0x112910 -> 0x112930
static void upper_run2_2d(SubCharacter* p) {
    upper_run2(p);
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112930 -> 0x00112BBC
*/
// Range: 0x112930 -> 0x112BBC
static void lower_run3_2d(SubCharacter* p) {
    static char lstickY_tmp = 0.0f; // @ 0x003C8440
    float target_speed; // r3

    lstickY_tmp = sh2jms.pad[0].lstickY;
   if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }
    switch (sh2jms.ctrl_unit) {                     /* irregular */
    case 0:
            p->spd += 3.0f * dtf;
            p->spd = MIN(p->spd, 4.8f);
        if ((sh2jms.tired >= sh2jms.tired_max) && (sh2jms.l_anime_st_flg == 0)) {
            player_flg_on(&sh2jms.lower_st_flg, 0x2000U);
            player_flg_off(&sh2jms.lower_st_flg, 0x4000U);
        }
        break;
    case 1:
            target_speed = 4.8f * (sh2jms.lstick_p);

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
        

            if (((p->spd <= 4.0f) || (sh2jms.tired >= sh2jms.tired_max)) && (sh2jms.l_anime_st_flg == 0)) {
                player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN2);
                player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_L_RUN3);
            }
        break;
    }
    p->spd_org = p->spd;
    PlayerSetAttackWithRunIsOk();
    if (sh2jms.cannot_run == 0) {
        player_flg_on(&sh2jms.lower_st_flg, 0x20000U);
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112BC0 -> 0x00112BE0
*/
// Range: 0x112BC0 -> 0x112BE0
static void upper_run3_2d(SubCharacter* p) {
    upper_run3(p);
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112BE0 -> 0x00112D7C
*/
// Range: 0x112BE0 -> 0x112D7C
static void lower_lsrun_2d(SubCharacter* p) {
    float target_speed; // r1

    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }
    switch (sh2jms.ctrl_unit) {                     /* switch 1; irregular */
    case 0:              
    p->spd += 6.0f * dtf;
    p->spd = MIN(p->spd, 3.8f);
        break;
    case 1:                                         /* switch 1 */
        target_speed = 3.8f * sh2jms.lstick_p;
        switch (sh2jms.map_mode) {                  /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            break;
        case 1:                                     /* switch 2 */
            target_speed *= 0.9f;
            break;
        }
        p->spd = target_speed;
        shCharacterAnimeSpeedAdd_(p, 2U, (short) (1536.0f * -(1.0f - sh2jms.lstick_p)));
        break;
    }
    p->spd_org = p->spd;
    PlayerSetAttackWithRunIsOk();
    if (sh2jms.cannot_run == 0) {
        player_flg_on(&sh2jms.lower_st_flg, 0x20000U);
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112D80 -> 0x00112F1C
*/
// Range: 0x112D80 -> 0x112F1C
static void lower_rsrun_2d(SubCharacter* p) {
    float target_speed; // r1
    f32 var_f1;

    if (ItemAmpolueEfficacy() == 0.0f) {
        sh2jms.tired += dt;
    }
    switch (sh2jms.ctrl_unit) {                     /* switch 1; irregular */
    case 0:                  
    p->spd += 6.0f * dtf;
    p->spd = MIN(p->spd, 3.8f);
        break;
    case 1:                                         /* switch 1 */
        target_speed = 3.8f * sh2jms.lstick_p;
        switch (sh2jms.map_mode) {                  /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            break;
        case 1:                                     /* switch 2 */
            target_speed *= 0.9f;
            break;
        }
        p->spd = target_speed;
        shCharacterAnimeSpeedAdd_(p, 2U, (short) (1536.0f * -(1.0f - sh2jms.lstick_p)));
        break;
    }
    p->spd_org = p->spd;
    PlayerSetAttackWithRunIsOk();
    if (sh2jms.cannot_run == 0) {
        player_flg_on(&sh2jms.lower_st_flg, 0x20000U);
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112F20 -> 0x00112F28
*/
// Range: 0x112F20 -> 0x112F28
static void lower_jump_2d(void) {

}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112F30 -> 0x00112F38
*/
// Range: 0x112F30 -> 0x112F38
static void upper_jump_2d(void) {

}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00112F40 -> 0x00113058
*/
// Range: 0x112F40 -> 0x113058
static void lower_guard_2d(SubCharacter* p) {
    u_short frame; // r2

    frame = shCharacterAnimeFrameGet_(p, 2U);
    if (sh2jms.lower_prev != 0x15) {
        sh2jms.lower_prev = 0x15;
        p->spd_y = 0.0f;
        p->spd = 0.0f;
        p->spd_roty = -PI;
        player_flg_off(&sh2jms.lower_st_flg, 0x400000U);
        player_flg_off(&sh2jms.lower_st_flg, 0x800000U);
        return;
    }
    if ((frame) < 8) {
        p->spd = 1.75f;
    } else {
        PlayerSpeedDownToStand(p);
    }
    if (sh2jms.anime_pause & 1) {
        sh2jms.no_damage = 0;
        player_flg_on(&sh2jms.lower_st_flg, 1U);
        player_flg_on(&sh2jms.lower_st_flg, 0x100000U);
        player_flg_off(&sh2jms.l_anime_st_flg, 1U);
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x00113060 -> 0x001130B4
*/
// Range: 0x113060 -> 0x1130B4
static void upper_guard_2d(void) {
    if (sh2jms.anime_pause & 2) {
        player_flg_on(&sh2jms.upper_st_flg, 1U);
        player_flg_off(&sh2jms.u_anime_st_flg, 1U);
    }
}

static void lower_lstep_2d(void) {

}

static void upper_lstep_2d(void) {

}

static void lower_rstep_2d(void) {

}

static void upper_rstep_2d(void) {

}

static void lower_hold_2d(SubCharacter* p) {
    lower_hold(p);
}

static void upper_hold_2d(SubCharacter* p) {
    upper_hold(p);
}

static void lower_release_2d(SubCharacter* p) {
    lower_release(p);
}

static void upper_release_2d(SubCharacter* p) {
    upper_release(p);
}

static void lower_attack_2d(SubCharacter* p) {
    lower_attack(p);
}

static void upper_attack_2d(SubCharacter* p) {
    upper_attack(p);
}

static void lower_kick_2d(SubCharacter* p) {
    lower_kick(p);
}

static void upper_kick_2d(SubCharacter* p) {
    upper_kick(p);
}

static void lower_fall_2d(SubCharacter* p) {
    lower_fall(p);
}

static void upper_fall_2d(SubCharacter* p) {
    upper_fall(p);
}

static void lower_damage_2d(SubCharacter* p) {
    lower_damage(p);
}

static void upper_damage_2d(SubCharacter* p) {
    upper_damage(p);
}

static void lower_to_stand_2d(SubCharacter* p) {
    lower_to_stand(p);
}

static void upper_to_stand_2d(SubCharacter* p) {
    upper_to_stand(p);
}

/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001132C0 -> 0x001133A8
*/
// Range: 0x1132C0 -> 0x1133A8
static void lower_wall_f_2d(SubCharacter* p) {
    u_short frame; // r2

    frame = shCharacterAnimeFrameGet_(p, 2U);
    if ((frame == 4) || (9 < frame)) {
        p->spd = 0.0f;
    } else if ((4 < frame) && (frame < 10)) {
        p->spd += (5.0f * dtf);
        p->spd = (p->spd > 1.2f) ? 1.2f : p->spd;
    }
    p->spd_org = p->spd;
    if (sh2jms.anime_pause & 1) {
        player_flg_on(&sh2jms.lower_st_flg, 1U);
    }
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001133B0 -> 0x001133D0
*/
// Range: 0x1133B0 -> 0x1133D0
static void upper_wall_f_2d(SubCharacter* p) {
    upper_wall_f(p);
}




/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001133D0 -> 0x001133F0
*/
// Range: 0x1133D0 -> 0x1133F0
static void lower_event_2d(SubCharacter* p) {
    lower_event(p);
}


/*
    Compile unit: E:\work\sh2(CVS全取得)\src\Chacter\m3_play_2d.c
    Producer: MW MIPS C Compiler
    Language: C
    Code range: 0x001133F0 -> 0x00113410
*/
// Range: 0x1133F0 -> 0x113410
static void upper_event_2d(SubCharacter* p) {
    upper_event(p);
}


void PlayerUpdateStatus2D(SubCharacter* this) {
    dt = shGetDF();
    dtf = shGetDT();
    PlayerSetDT();
    PlayerUpdateStatus(this);
}

void PlayerUpdateStatusLower2D(SubCharacter* this) {
    shPlayerWork* w = &sh2jms; // r16
    PAD_INFO* p = &sh2jms.pad; // r17
    PAD_2D* p2d = &sh2jms.pad->pad2d; // r18
    Vector4 cam_pos; // r29+0x50
    Vector4 watch_pos; // r29+0x60
    float lower_motion_angle; // r29+0x70
    int cam; // not part of dwarf
    
    vcGetNowCamPos(&cam_pos);
    vcGetNowWatchPos(&watch_pos);
    if ((vcRetCamMvSmoothF() == 0) && (sh2jms.cam_chg_flg == 0)) {
        sh2jms.cam_chg_flg = 1;
        sh2jms.now_cam_no = !sh2jms.now_cam_no;
    }
    sh2jms.cam_rot_y[sh2jms.now_cam_no] = shAtan2(watch_pos.z - cam_pos.z, watch_pos.x - cam_pos.x);
    switch (sh2jms.upper_now) {
       case JMS_ST_U_EVENT:
            angle = this->spd_roty;
            break;

        case JMS_ST_U_DAMAGE: 
        case JMS_ST_U_FALL:
        case JMS_ST_U_WALL_F:
            angle = this->spd_roty = this->rot.y;
            break;

        default: {
            float roty;
            if (sh2jms.lock_on) {
                if (sh2jms.lstick_p) {
                    if (sh2jms.cam_chg_flg) {
                        cam = 1 - sh2jms.now_cam_no;
                    } else {
                        cam = sh2jms.now_cam_no;
                    }
                    this->spd_roty = shAngleRegulate(sh2jms.cam_rot_y[cam] + p2d->dir);
                } else {
                    this->spd_roty = 0.0f;
                    sh2jms.cam_chg_flg = 0;
                }
                angle = this->rot.y;
                roty = shAngleRegulate(this->spd_roty - this->rot.y);
                if (roty >= 2.3561945f || (roty < -2.3561945f)) {
                    p2d->lower_motion = 2;
                } else if (roty >= 0.7853982f) {
                    p2d->lower_motion = 3;
                } else if (roty >= -0.7853982f) {
                    p2d->lower_motion = 1;
                } else {
                    p2d->lower_motion = 4;
                }
            } else {
                if (sh2jms.lstick_p) {
                    if (sh2jms.cam_chg_flg) {
                        cam = 1 - sh2jms.now_cam_no;
                    } else {
                        cam = sh2jms.now_cam_no;
                    }
                    angle = shAngleRegulate(sh2jms.cam_rot_y[cam] + p2d->dir);
                } else {
                    angle = this->rot.y;
                    sh2jms.cam_chg_flg = 0;
                }
                this->spd_roty = angle;
                p2d->lower_motion = 0;
            }
            break;
        }
    }
    if (lower_flg_on(1 << JMS_ST_L_FALL)) {
        if (w->lower_now != 0x18) {
            lower_st_set(JMS_ST_L_FALL, w);
            lower_flg_set(JMS_ST_L_FALL, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    if (lower_flg_on(1 << JMS_ST_L_GUARD)) {
        if (w->lower_now != 0x15) {
            lower_st_set(JMS_ST_L_GUARD, w);
            lower_flg_set(JMS_ST_L_GUARD, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    if (lower_flg_on(1 << JMS_ST_L_DAMAGE)) {
        if (w->lower_now != 0x19) {
            lower_st_set(JMS_ST_L_DAMAGE, w);
            lower_flg_set(JMS_ST_L_DAMAGE, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    if (lower_flg_on(1 << JMS_ST_L_EVENT)) {
        if (w->lower_now != 0x1F) {
            lower_st_set(JMS_ST_L_EVENT, w);
            lower_flg_set(JMS_ST_L_EVENT, w);
            player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
        }
        return;
    }
    if (w->upper_now == JMS_ST_U_ATTACK) {
        switch (w->lower_now) {
            case JMS_ST_U_WALK:
            case JMS_ST_U_BACK:
            case JMS_ST_U_LSWALK:
            case JMS_ST_U_RSWALK:
                if ((sh2jms.weapon == 1) || (sh2jms.weapon == 4)) {
                    if ((actwithwep_flg_on(0x40)) && (u_anime_flg_on(0x40) == 0)) {
                        return;
                    }
                    break;
                }
                if ((actwithwep_flg_on(0x40)) && (u_anime_flg_on(0x40) == 0)) {
                    return;
                }
                break;
            case JMS_ST_U_RUN1:
            case JMS_ST_U_RUN2:
            case JMS_ST_U_RUN3:
            case JMS_ST_U_LSRUN:
            case JMS_ST_U_RSRUN:
                if ((sh2jms.weapon == 1) || (sh2jms.weapon == 4)) {
                    if ((actwithwep_flg_on(0x80)) && (u_anime_flg_on(0x40) == 0)) {
                        return;
                    }
                    break;
                }
                if ((actwithwep_flg_on(0x80)) && (u_anime_flg_on(0x40) == 0)) {
                    return;
                }
                break;
            case JMS_ST_U_HOLD:
            case JMS_ST_U_ATTACK:
                if ((sh2jms.weapon == 1) || (sh2jms.weapon == 4)) {
                    if (l_anime_flg_on(0x40) == 0) {
                        return;
                    }
                    break;
                }
                if (l_anime_flg_on(0x40)) {
                    break;
                }
                return;
            }
    }

    if ((this->eye.kind == 1) && (sh2jms.inner_to_wall <= -0.85f) && sh2jms.running_time >= 3.0f && (lower_flg_on(1 << JMS_ST_L_WALL_F))) {
        lower_st_set(JMS_ST_L_WALL_F, w);
        lower_flg_set(JMS_ST_L_WALL_F, w);
    }
    if ((sh2jms.lstick_p) && (p2d->lower_motion < 2)) {
        PlayerCheckStraightLine(this, this->spd_roty);
        if ((p->dash) && (sh2jms.cannot_run == 0)) {
            if ((lower_flg_on(1 << JMS_ST_L_RUN3)) && !sh2jms.map_mode && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x80))))) {
                if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0xE)) {
                    lower_st_set(JMS_ST_L_RUN3, w);
                    lower_flg_set(JMS_ST_L_RUN3, w);
                    if (this->spd < 3.0f) {
                        this->spd = 3.0f;
                    }
                }
                return;
            }
            if ((lower_flg_on(1 << JMS_ST_L_RUN2)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x80))))) {
                if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0xD)) {
                    lower_st_set(JMS_ST_L_RUN2, w);
                    lower_flg_set(JMS_ST_L_RUN2, w);
                    if (this->spd < 2.5f) {
                        this->spd = 2.5f;
                    }
                }
                return;
            }
            if ((lower_flg_on(1 << JMS_ST_L_RUN1)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x80))))) {
                if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0xC)) {
                    lower_st_set(JMS_ST_L_RUN1, w);
                    lower_flg_set(JMS_ST_L_RUN1, w);
                    if (this->spd < 1.5f) {
                        this->spd = 1.5f;
                    }
                }
                return;
            }
        }
        if (((p->dash == 0) || (w->hold_type != -1) || sh2jms.cannot_run) && (lower_flg_on(1 << JMS_ST_L_WALK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x40))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 9)) {
                lower_st_set(JMS_ST_L_WALK, w);
                lower_flg_set(JMS_ST_L_WALK, w);
                if (this->spd < 0.6f) {
                    this->spd = 0.6f;
                }
            }
            return;
        }
    }
    if ((sh2jms.lstick_p) && (p2d->lower_motion == 2) && (lower_flg_on(1 << JMS_ST_L_BACK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x40))))) {
        if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 8)) {
            lower_st_set(JMS_ST_L_BACK, w);
            lower_flg_set(JMS_ST_L_BACK, w);
            this->spd = 0.6f;
        }
        return;
    }
    if ((sh2jms.lstick_p) && (p2d->lower_motion == 4)) {
        float roty;
        switch (w->lower_prev) {
            case 9:
            case 12:
            case 13:
            case 14:
                roty = this->spd_roty;
                break;
            default:
                roty = -QUARTER_TURN;
        }
        PlayerCheckStraightLine(this, roty);
        if ((p->dash) && (sh2jms.cannot_run == 0) && (lower_flg_on(1 << JMS_ST_L_LSRUN)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x80))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0xF)) {
                lower_st_set(JMS_ST_L_LSRUN, w);
                lower_flg_set(JMS_ST_L_LSRUN, w);
                this->spd = 2.0f;
            }
            return;
        }
        if (((p->dash == 0) || (w->hold_type != -1) || sh2jms.cannot_run) && (lower_flg_on(1 << JMS_ST_L_LSWALK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x40))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0xA)) {
                lower_st_set(JMS_ST_L_LSWALK, w);
                lower_flg_set(JMS_ST_L_LSWALK, w);
                if (this->spd < 0.6f) {
                    this->spd = 0.6f;
                }
            }
            return;
        }
    }
    if ((sh2jms.lstick_p) && (p2d->lower_motion == 3)) {
        float roty;
        switch (w->lower_prev) {
            case 9:
            case 12:
            case 13:
            case 14:
                roty = this->spd_roty;
                break;
            default:
                roty = QUARTER_TURN;
        }
        PlayerCheckStraightLine(this, roty);
        if ((p->dash) && (sh2jms.cannot_run == 0) && (lower_flg_on(1 << JMS_ST_L_RSRUN)) && ((w->hold_type == -1) || ((w->upper_now != 0x1C) && (actwithwep_flg_on(8))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x80))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0x10)) {
                lower_st_set(JMS_ST_L_RSRUN, w);
                lower_flg_set(JMS_ST_L_RSRUN, w);
                this->spd = 2.0f;
            }
            return;
        }
        if (((p->dash == 0) || (w->hold_type != -1) || sh2jms.cannot_run) && (lower_flg_on(1 << JMS_ST_L_RSWALK)) && (((w->upper_now != 0x1C) && (actwithwep_flg_on(4))) || ((w->upper_now == JMS_ST_U_ATTACK) && (actwithwep_flg_on(0x40))))) {
            if (((sh2jms.l_anime_st_flg == 0) || (l_anime_flg_on(0x40))) && (w->lower_now != 0xB)) {
                lower_st_set(JMS_ST_L_RSWALK, w);
                lower_flg_set(JMS_ST_L_RSWALK, w);
                if (this->spd < 0.6f) {
                    this->spd = 0.6f;
                }
            }
            return;
        }
    }
    if ((w->l_anime_st_flg == 0) && (shPadPress(0, key_config.dash)) && (sh2jms.weapon != 8) && (lower_flg_on(1 << JMS_ST_L_READY)) && (PlayerSearchVIewButtonCheck() == 0)) {
        if (w->lower_now != 4) {
            lower_st_set(JMS_ST_L_READY, w);
            lower_flg_set(JMS_ST_L_READY, w);
        }
        return;
    }
    if ((lower_flg_on(1 << JMS_ST_L_READYOFF)) && (PlayerSearchVIewButtonCheck() == 0)) {
        if (w->lower_now != 5) {
            lower_st_set(JMS_ST_L_READYOFF, w);
            lower_flg_set(JMS_ST_L_READYOFF, w);
        }
        return;
    }
    if ((lower_flg_on(1 << JMS_ST_L_TIRED)) && (PlayerSearchVIewButtonCheck() == 0)) {
        if (w->lower_now != 3) {
            lower_st_set(JMS_ST_L_TIRED, w);
            lower_flg_set(JMS_ST_L_TIRED, w);
        }
        return;
    }
    if (lower_flg_on(1 << JMS_ST_L_STAND)) {
        if (w->lower_now) {
            lower_st_set(JMS_ST_L_STAND, w);
            lower_flg_set(JMS_ST_L_STAND, w);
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
    if (w->non_input >= 10.0f && (PlayerSearchVIewButtonCheck() == 0)) {
        if (w->enemy_around) {
            if (lower_flg_on(1 << JMS_ST_L_ALERT)) {
                if (w->lower_now != 2) {
                    lower_st_set(JMS_ST_L_ALERT, w);
                    lower_flg_set(JMS_ST_L_ALERT, w);
                }
                return;
            }
        } else {
            if ((lower_flg_on(1 << JMS_ST_L_RELAX)) && (w->lower_now != 1)) {
                lower_st_set(JMS_ST_L_RELAX, w);
                lower_flg_set(JMS_ST_L_RELAX, w);
            }
        }
    
    }
    
}

void PlayerUpdateStatusUpper2D(SubCharacter* this) {
    shPlayerWork* w = &sh2jms; // r16
    PAD_INFO* p = &w->pad; // r17
    PAD_INFO* p_pre = &w->pad[1]; // r18
    PAD_2D* p2d = &w->pad->pad2d; // r18
    
    switch (w->lower_now) {
        case JMS_ST_U_GUARD:
            if (w->upper_now != ((1 << JMS_ST_U_STAND) | (1 << JMS_ST_U_ALERT) | (1 << JMS_ST_U_READY))) {
                upper_st_set(JMS_ST_U_GUARD, w);
                upper_flg_set(JMS_ST_U_GUARD, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
            }
            return;
        case JMS_ST_U_DAMAGE:
            if (w->upper_now != ((1 << JMS_ST_U_STAND) | (1 << JMS_ST_U_TIRED) | (1 << JMS_ST_U_READY))) {
                upper_st_set(JMS_ST_U_DAMAGE, w);
                upper_flg_set(JMS_ST_U_DAMAGE, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
            }
            return;
        case JMS_ST_U_FALL:
            if (w->upper_now != ((1 << JMS_ST_U_TIRED) | (1 << JMS_ST_U_READY))) {
                upper_st_set(JMS_ST_U_FALL, w);
                upper_flg_set(JMS_ST_U_FALL, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
            }
            return;
        case JMS_ST_U_WALL_F:
            if (w->upper_now != ((1 << JMS_ST_U_STAND) | (1 << JMS_ST_U_READY))) {
                upper_st_set(JMS_ST_U_WALL_F, w);
                upper_flg_set(JMS_ST_U_WALL_F, w);
            }
            return;
        case JMS_ST_U_EVENT:
            if (w->upper_now != ((1 << JMS_ST_U_STAND) | (1 << JMS_ST_U_RELAX) | (1 << JMS_ST_U_ALERT) | (1 << JMS_ST_U_TIRED) | (1 << JMS_ST_U_READY))) {
                upper_st_set(JMS_ST_U_EVENT, w);
                upper_flg_set(JMS_ST_U_EVENT, w);
            }
            return;
    }

    if ((w->weapon != 0) && (u_anime_flg_on(2) == 0)) {
        if (p->hold != 0) {
            if (upper_flg_on(1 << JMS_ST_U_HOLD) != 0) {
                if (w->upper_now != ((1 << JMS_ST_U_RELAX) | (1 << JMS_ST_U_TIRED) | (1 << JMS_ST_U_READY))) {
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
                    if (shPadTrigger(0, key_config.right_move) != 0) {
                        PlayerChangeTarget(1);
                    }
                    if (shPadTrigger(0, key_config.left_move) != 0) {
                        PlayerChangeTarget(-1);
                    }
                    PlayerCheckBothArmsAngle(this);
                }
                if ((w->weapon == 1) && (w->target == NULL) && (w->lock_on != 0)) {
                    player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_LROUND);
                    if (w->lower_now == JMS_ST_L_HOLD) {
                        player_flg_on(&w->l_anime_st_flg, 1 << JMS_ST_L_LROUND);
                    }
                }
                if (w->target != NULL) {
                    w->lock_on = 1;
                } else {
                    w->lock_on = 0;
                }
                return;
            }
        } 
        else 
            if (upper_flg_on(1 << JMS_ST_U_RELEASE) != 0) {
                if (w->upper_now != ((1 << JMS_ST_U_STAND) | (1 << JMS_ST_U_RELAX) | (1 << JMS_ST_U_TIRED) | (1 << JMS_ST_U_READY))) {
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
        case JMS_ST_U_STAND:
            if ((upper_flg_on(1 << JMS_ST_U_STAND) != 0) && (w->upper_now != 0)) {
                upper_st_set(JMS_ST_U_STAND, w);
                upper_flg_set(JMS_ST_U_STAND, w);
                break;
            }
            break;
        case JMS_ST_U_RELAX:
            if ((upper_flg_on(1 << JMS_ST_U_RELAX) != 0) && (w->upper_now != 1)) {
                upper_st_set(JMS_ST_U_RELAX, w);
                upper_flg_set(JMS_ST_U_RELAX, w);
                break;
            }
            break;
        case JMS_ST_U_ALERT:
            if ((upper_flg_on(1 << JMS_ST_U_ALERT) != 0) && (w->upper_now != 2)) {
                upper_st_set(JMS_ST_U_ALERT, w);
                upper_flg_set(JMS_ST_U_ALERT, w);
                break;
            }
            break;
        case JMS_ST_U_TIRED:
            if ((upper_flg_on(1 << JMS_ST_U_TIRED) != 0) && (w->upper_now != 3)) {
                upper_st_set(JMS_ST_U_TIRED, w);
                upper_flg_set(JMS_ST_U_TIRED, w);
                break;
            }
            break;
        case JMS_ST_U_READY:
            if ((w->u_anime_st_flg == 0) && (upper_flg_on(1 << JMS_ST_U_READY) != 0) && (w->upper_now != 4)) {
                upper_st_set(JMS_ST_U_READY, w);
                upper_flg_set(JMS_ST_U_READY, w);
                break;
            }
            break;
        case JMS_ST_U_READYOFF:
            if ((upper_flg_on(1 << JMS_ST_U_READYOFF) != 0) && (w->upper_now != 5)) {
                upper_st_set(JMS_ST_U_READYOFF, w);
                upper_flg_set(JMS_ST_U_READYOFF, w);
                player_flg_on(&w->u_anime_st_flg, 1 << JMS_ST_U_RELAX);
                player_flg_off(&w->upper_st_flg, 0x4000);
                break;
            }
            break;
        case JMS_ST_U_BACK:
            if ((upper_flg_on(1 << JMS_ST_U_BACK) != 0) && (w->upper_now != 8)) {
                upper_st_set(JMS_ST_U_BACK, w);
                upper_flg_set(JMS_ST_U_BACK, w);
                if (sh2jms.act_with_wep & 1) {
                    player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                    break;
                }
            }
            break;
        case JMS_ST_U_WALK:
            if ((upper_flg_on(1 << JMS_ST_U_WALK) != 0) && (w->upper_now != 9)) {
                upper_st_set(JMS_ST_U_WALK, w);
                upper_flg_set(JMS_ST_U_WALK, w);
                if (sh2jms.act_with_wep & 1) {
                    player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                    break;
                }
            }
            break;
        case JMS_ST_U_RUN1:
            if ((upper_flg_on(1 << JMS_ST_U_RUN1) != 0) && (w->upper_now != ((1 << JMS_ST_U_ALERT) | (1 << JMS_ST_U_TIRED)))) {
                upper_st_set(JMS_ST_U_RUN1, w);
                upper_flg_set(JMS_ST_U_RUN1, w);
                if (sh2jms.act_with_wep & 2) {
                    player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                    break;
                }
            }
            break;
        case JMS_ST_U_RUN2:
            if ((upper_flg_on(1 << JMS_ST_U_RUN2) != 0) && (w->upper_now != ((1 << JMS_ST_U_STAND) | (1 << JMS_ST_U_ALERT) | (1 << JMS_ST_U_TIRED)))) {
                upper_st_set(JMS_ST_U_RUN2, w);
                upper_flg_set(JMS_ST_U_RUN2, w);
                if (sh2jms.act_with_wep & 2) {
                    player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                    break;
                }
            }
            break;
        case JMS_ST_U_RUN3:
            if ((upper_flg_on(1 << JMS_ST_U_RUN3) != 0) && (w->upper_now != ((1 << JMS_ST_U_RELAX) | (1 << JMS_ST_U_ALERT) | (1 << JMS_ST_U_TIRED)))) {
                upper_st_set(JMS_ST_U_RUN3, w);
                upper_flg_set(JMS_ST_U_RUN3, w);
                if (sh2jms.act_with_wep & 2) {
                    player_flg_on(&w->upper_st_flg, 1 << JMS_ST_U_HOLD);
                }
            }
            break;
        case JMS_ST_U_ATTACK:
        case JMS_ST_U_KICK:
        case JMS_ST_U_FALL:
        case JMS_ST_U_TO_STAND:
            break;
    }
}

void PlayerUpdateStatusLower2nd2D(SubCharacter* this) {
    shPlayerWork* w = &sh2jms;

    switch (w->upper_now) {
        case JMS_ST_U_HOLD:
            if ((lower_flg_on(1 << JMS_ST_L_HOLD)) && (w->lower_now != JMS_ST_L_HOLD)) {
                lower_st_set(JMS_ST_L_HOLD, w);
                lower_flg_set(JMS_ST_L_HOLD, w);
            }
            break;
        case JMS_ST_U_RELEASE:
            if ((lower_flg_on(1 << JMS_ST_L_RELEASE) != 0) && (w->lower_now != JMS_ST_L_RELEASE)) {
                lower_st_set(JMS_ST_L_RELEASE, w);
                lower_flg_set(JMS_ST_L_RELEASE, w);
                player_flg_on(&w->l_anime_st_flg, 0x40);
            }
            break;
        case JMS_ST_U_ATTACK:
            if (lower_flg_on(1 << JMS_ST_L_ATTACK)) {
                if ((w->lower_now != JMS_ST_L_ATTACK) || (w->lower_prev == JMS_ST_L_ATTACK)) {
                    lower_st_set(JMS_ST_L_ATTACK, w);
                    lower_flg_set(JMS_ST_L_ATTACK, w);
                }
            } else if ((lower_flg_on(1 << JMS_ST_U_HOLD) != 0) && (w->lower_now != JMS_ST_L_HOLD)) {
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

void PlayerUpdatePosition2D(SubCharacter* this) {
    void (*lower_func)(SubCharacter*); // r2
    void (*upper_func)(SubCharacter*); // r2

    float cos_x; // r20
    float cos_z; // r29+0x30

    ASSERT_ON_LINE(sh2jms.lower_now >= 0 && sh2jms.lower_now < 32, 2616);
    ASSERT_ON_LINE(sh2jms.upper_now >= 0 && sh2jms.upper_now < 32, 2617);

    lower_func = func_list_lower[sh2jms.lower_now];
    lower_func(this);

    upper_func = func_list_upper[sh2jms.upper_now];
    upper_func(this);

    if (PlayerWaterRoadIsOn()) {
        this->spd_org *= 0.65f;
    }

    switch (sh2jms.upper_now) {
        case JMS_ST_L_DAMAGE:
        case JMS_ST_L_FALL:
            this->pos_spd.x = this->spd_org * dtf * shSinF(GET_REFLEX_ANGLE2(this->rot.y + this->spd_roty));
            this->pos_spd.z = this->spd_org * dtf * shCosF(GET_REFLEX_ANGLE2(this->rot.y + this->spd_roty));
            break;

        default:
            if (sh2jms.lock_on != 0) {
                this->pos_spd.x = this->spd_org * dtf * shSinF(GET_REFLEX_ANGLE2(this->spd_roty));
                this->pos_spd.z = this->spd_org * dtf * shCosF(GET_REFLEX_ANGLE2(this->spd_roty));
            } else {
                PlayerChangeAngleToCameraY(this);
                this->pos_spd.x = this->spd_org * dtf * shSinF(GET_REFLEX_ANGLE2(this->rot.y));
                this->pos_spd.z = this->spd_org * dtf * shCosF(GET_REFLEX_ANGLE2(this->rot.y));
            }
    }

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


void PlayerCheckAttack2D(SubCharacter* this) {
    PlayerCheckAttack(this);
}

void PlayerCheckControl2D(SubCharacter* this) {
    PlayerUpdateStatus2D(this);
    PlayerUpdateStatusLower2D(this);
    PlayerUpdateStatusUpper2D(this);
    PlayerCheckAttack2D(this);
    PlayerUpdateStatusLower2nd2D(this);
}

static void (*func_list_lower[32])(SubCharacter*) = {
    lower_stand_2d,
    lower_relax_2d,
    lower_alert_2d,
    lower_tired_2d,
    lower_ready_2d,
    lower_readyoff_2d,
    NULL,
    NULL,
    lower_back_2d,
    lower_walk_2d,
    lower_lswalk_2d,
    lower_rswalk_2d,
    lower_run1_2d,
    lower_run2_2d,
    lower_run3_2d,
    lower_lsrun_2d,
    lower_rsrun_2d,
    lower_wall_f_2d,
    NULL,
    NULL,
    lower_jump_2d,
    lower_guard_2d,
    lower_lstep_2d,
    lower_rstep_2d,
    lower_fall_2d,
    lower_damage_2d,
    lower_hold_2d,
    lower_release_2d,
    lower_attack_2d,
    lower_kick_2d,
    lower_to_stand_2d,
    lower_event_2d
};

static void (*func_list_upper[32])(SubCharacter*) = {
    upper_stand_2d,
    upper_relax_2d,
    upper_alert_2d,
    upper_tired_2d,
    upper_ready_2d,
    upper_readyoff_2d,
    NULL,
    NULL,
    NULL,
    upper_walk_2d,
    NULL,
    NULL,
    upper_run1_2d,
    upper_run2_2d,
    upper_run3_2d,
    NULL,
    NULL,
    upper_wall_f_2d,
    NULL,
    NULL,
    upper_jump_2d,
    upper_guard_2d,
    upper_lstep_2d,
    upper_rstep_2d,
    upper_fall_2d,
    upper_damage_2d,
    upper_hold_2d,
    upper_release_2d,
    upper_attack_2d,
    upper_kick_2d,
    upper_to_stand_2d,
    upper_event_2d
};
