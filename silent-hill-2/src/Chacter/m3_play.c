#include "sh2_common.h"

#include "SH2_common/pad.h"
#include "SH2_common/playing_info.h"
#include "SH2_common/sh2dt.h"
#include "SH2_common/sh_vu0.h"

#include "vec.h"
#include "candles.h"

#include "sce/libvu0.h"

#include "Chacter/m3_play.h"
#include "Chacter/m3_rpjames.h"
#include "Chacter/m3_sc.h"
#include "Chacter/m3_play_common.h"
#include "Chacter/m3_boat.h"
#include "Chacter/sh_character_status.h"
#include "Chacter/sh2_battle_list.h"
#include "Chacter/player_result.h"
#include "Chacter/james_skeleton.h"

#include "Collision/cl_main.h"

#include "Event/event.h"
#include "Event/item.h"
#include "Event/stg_name.h"

#include "Multi_thr/pad/keydata.h"

#include "shPad/lib_sh_pad.h"

#include "sound/sh_sound.h"

static s_char PlayerCheckKeyInputRoundWay(void);
static u_char PlayerCheckKeyInputL180(void);
static u_char PlayerCheckKeyInputR180(void);
static u_char PlayerCheckKeyInputPrsAttack(void);
static u_char PlayerCheckKeyInputTrgAttack(void);
static u_char PlayerCheckKeyInputTrgLight(void);
static float PlayerCheckKeyInputStickDir(void);
static float PlayerCheckKeyStickClamp(float stick_val, float min, float max);
static float PlayerCheckKeyInputStickPow(void);
static u_char PlayerCheckKeyInputHold(u_char hold_prev, u_char hold);
static u_char PlayerCheckKeyInputDash(u_char dash);
static void PlayerCheckKeyInput(void);
static u_short PlayerDamageMotionNo(SubCharacter* this);
static void PlayerCheckSideLine(SubCharacter* this);
static void PlayerCheckFootLine(SubCharacter* this);
static void PlayerSetColumn_SetTarget(CL_HITPOLY_COLUMN* mov, CL_HITPOLY_COLUMN* atk, float* mov_z, float* atk_z);
static void PlayerSetColumn_CloseToTarget(CL_HITPOLY_COLUMN* mov, CL_HITPOLY_COLUMN* atk, float* mov_z, float* atk_z);
static void PlayerSetHitColumn(SubCharacter* this);
static void PlayerSetSearchArea(SubCharacter* this);
static void PlayerCheckDamage(SubCharacter* this);
static void PlayerCheckNeckAngle(SubCharacter* this);
static void PlayerCheckBodyAngle(SubCharacter* this);
static void PlayerCheckSetParameterPhase1(SubCharacter* this);
static void PlayerCheckSetParameterPhase2(SubCharacter* this);
static void PlayerCheckModelParts(void);
static void james_anim_set_all(AnimeInfo* aip, int comp_type);
static void james_anim_set(AnimeInfo* aip, int body_type, int comp_type);
static AnimeInfo* PlayerGetStageAnime(int anime);
static void PlayerCheckAnimeUpper(void);
static void PlayerCheckAnimeLower(void);
static void PlayerCheckAnime(void);
static void PlayerFunction(SubCharacter* this);
static void shGetJamesLightPos_Calc_Chest(void);
static void shGetJamesLightPos_Calc_Hand(void);
static void shGetJamesFootPos(float* pos, float* vec, int kind);

/**
 * @note this is not a static function, but the one in `m3_boat` is, and it has
 * a different signature.
 */
void close_to_value(float* now, float tgt, float mov);

extern /* static */ int anime_change_check_upper; // @ 0x002A8DD0
extern /* static */ int anime_change_check_lower; // @ 0x002A8DD8

#include "Chacter/m3_play_anim_info.inc"
#include "Chacter/pjames_demo_anim_info.inc"

const static u_int pjames_act_with_wep_flag[9] = {
    0xFF, 0x55, 0x05, 0x00, 
    0xFF, 0xFF, 0x55, 0x05, 
    0x00
}; // size: 0x24, address: 0x0

const static u_int pjames_upper_flag[32] = {
    /* JMS_ST_U_STAND    */ (1 << JMS_ST_U_RELAX)    | (1 << JMS_ST_U_ALERT)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_RELAX    */ (1 << JMS_ST_U_READY)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_ALERT    */ (1 << JMS_ST_U_READY)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_TIRED    */ (1 << JMS_ST_U_READY)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_READY    */ (1 << JMS_ST_U_READY)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_READYOFF */ (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_LROUND   */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_RROUND   */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_BACK     */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP),
    /* JMS_ST_U_WALK     */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_RUN2)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN),
    /* JMS_ST_U_LSWALK   */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN),
    /* JMS_ST_U_RSWALK   */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN),
    /* JMS_ST_U_RUN1     */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN),
    /* JMS_ST_U_RUN2     */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN2)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN),
    /* JMS_ST_U_RUN3     */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN3)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN),
    /* JMS_ST_U_LSRUN    */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN),
    /* JMS_ST_U_RSRUN    */ (1 << JMS_ST_U_STAND)    | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_RSRUN),
    /* JMS_ST_U_WALL_F   */ NULL,
    /* JMS_ST_U_LTURN    */ NULL,
    /* JMS_ST_U_RTURN    */ NULL,
    /* JMS_ST_U_JUMP     */ NULL,
    /* JMS_ST_U_GUARD    */ NULL,
    /* JMS_ST_U_LSTEP    */ NULL,
    /* JMS_ST_U_RSTEP    */ NULL,
    /* JMS_ST_U_FALL     */ NULL,
    /* JMS_ST_U_DAMAGE   */ NULL,
    /* JMS_ST_U_HOLD     */ (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_RELEASE  */ (1 << JMS_ST_U_READY)    | (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_RUN2)     | (1 << JMS_ST_U_RUN3)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_RELEASE),
    /* JMS_ST_U_ATTACK   */ (1 << JMS_ST_U_ATTACK),
    /* JMS_ST_U_KICK     */ NULL,
    /* JMS_ST_U_TO_STAND */ (1 << JMS_ST_U_LROUND)   | (1 << JMS_ST_U_RROUND)   | (1 << JMS_ST_U_BACK)     | (1 << JMS_ST_U_WALK)     | (1 << JMS_ST_U_LSWALK)   | (1 << JMS_ST_U_RSWALK)   | (1 << JMS_ST_U_RUN1)     | (1 << JMS_ST_U_LSRUN)    | (1 << JMS_ST_U_RSRUN)    | (1 << JMS_ST_U_LTURN)    | (1 << JMS_ST_U_RTURN)    | (1 << JMS_ST_U_JUMP)     | (1 << JMS_ST_U_HOLD),
    /* JMS_ST_U_EVENT    */ NULL
}; // size: 0x80, address: 0x0

const static u_int pjames_lower_flag[32] = {
    /* JMS_ST_L_STAND    */ (1 << JMS_ST_L_RELAX)    | (1 << JMS_ST_L_ALERT)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_RELAX    */ (1 << JMS_ST_L_READY)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_ALERT    */ (1 << JMS_ST_L_READY)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_TIRED    */ (1 << JMS_ST_L_READY)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_READY    */ (1 << JMS_ST_L_READY)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_READYOFF */ (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_LROUND   */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD)     | (1 << JMS_ST_L_RELEASE),
    /* JMS_ST_L_RROUND   */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD)     | (1 << JMS_ST_L_RELEASE),
    /* JMS_ST_L_BACK     */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP),
    /* JMS_ST_L_WALK     */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_RUN2)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN),
    /* JMS_ST_L_LSWALK   */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN),
    /* JMS_ST_L_RSWALK   */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN),
    /* JMS_ST_L_RUN1     */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN),
    /* JMS_ST_L_RUN2     */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN2)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN),
    /* JMS_ST_L_RUN3     */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN3)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN),
    /* JMS_ST_L_LSRUN    */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN),
    /* JMS_ST_L_RSRUN    */ (1 << JMS_ST_L_STAND)    | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_RSRUN),
    /* JMS_ST_L_WALL_F   */ NULL,
    /* JMS_ST_L_LTURN    */ NULL,
    /* JMS_ST_L_RTURN    */ NULL,
    /* JMS_ST_L_JUMP     */ NULL,
    /* JMS_ST_L_GUARD    */ NULL,
    /* JMS_ST_L_LSTEP    */ NULL,
    /* JMS_ST_L_RSTEP    */ NULL,
    /* JMS_ST_L_FALL     */ NULL,
    /* JMS_ST_L_DAMAGE   */ NULL,
    /* JMS_ST_L_HOLD     */ (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_HOLD)     | (1 << JMS_ST_L_RELEASE),
    /* JMS_ST_L_RELEASE  */ (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP),
    /* JMS_ST_L_ATTACK   */ (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_ATTACK),
    /* JMS_ST_L_KICK     */ NULL,
    /* JMS_ST_L_TO_STAND */ (1 << JMS_ST_L_LROUND)   | (1 << JMS_ST_L_RROUND)   | (1 << JMS_ST_L_BACK)     | (1 << JMS_ST_L_WALK)     | (1 << JMS_ST_L_LSWALK)   | (1 << JMS_ST_L_RSWALK)   | (1 << JMS_ST_L_RUN1)     | (1 << JMS_ST_L_LSRUN)    | (1 << JMS_ST_L_RSRUN)    | (1 << JMS_ST_L_LTURN)    | (1 << JMS_ST_L_RTURN)    | (1 << JMS_ST_L_JUMP)     | (1 << JMS_ST_L_HOLD),
    /* JMS_ST_L_EVENT    */ (1 << JMS_ST_L_EVENT),
}; // size: 0x80, address: 0x0

void player_flg_on(u_int* type, u_int status) {
    *type |= status;
}

void player_flg_off(u_int* type, u_int status) {
    *type &= ~status;
}

int upper_flg_on(u_int status) {
    return sh2jms.upper_st_flg & status;
}

int lower_flg_on(u_int status) {
    return sh2jms.lower_st_flg & status;
}

int u_anime_flg_on(u_int status) {
    return sh2jms.u_anime_st_flg & status;
}

int l_anime_flg_on(u_int status) {
    return sh2jms.l_anime_st_flg & status;
}

int actwithwep_flg_on(u_int status) {
    return sh2jms.act_with_wep & status;
}

void lower_st_set(int status, shPlayerWork* w) {
    w->lower_prev = w->lower_now;
    w->lower_now = status;
    sh2jms.non_input = 0.0f;
}

void upper_st_set(int status, shPlayerWork* w) {
    w->upper_prev = w->upper_now;
    w->upper_now = status;
}

void lower_flg_set(int status, shPlayerWork* w) {
    w->lower_st_flg = pjames_lower_flag[status];
}

void upper_flg_set(int status, shPlayerWork* w) {
    w->upper_st_flg = pjames_upper_flag[status];
}

void actwithwep_flg_set(u_char status, shPlayerWork* w) {
    w->act_with_wep = pjames_act_with_wep_flag[status];

    
    
    
    
    if ((status == 4) || (status == 5)) {
        if (sh2jms.map_mode) {
            player_flg_off(&w->act_with_wep, 1 << JMS_ST_U_RELAX);
            player_flg_off(&w->act_with_wep, 1 << JMS_ST_U_TIRED);
            player_flg_off(&w->act_with_wep, 1 << JMS_ST_U_READYOFF);
            player_flg_off(&w->act_with_wep, 1 << JMS_ST_U_RROUND);
        }
    }
}

void PlayerCheckInit(SubCharacter* this) {
    
        
    SCAnimeTypeSwitch(this, 1);
    
    
    this->battle.status |= 0x400;
    
    this->work[0] = sh2jms.weapon;
    
    sh2jms.hold_type = -1;
    sh2jms.lock_on = 0;
    actwithwep_flg_set(0, &sh2jms);
    
    sh2jms.now_cam_no = 0;
    sh2jms.cam_chg_flg = 0;
    
    
    sh2jms.allbody_now = 0;
    sh2jms.upper_now = 0xFF; // ~JMS_ST_U_STAND; ?
    sh2jms.lower_now = 0xFF; // ~JMS_ST_L_STAND; ?
    sh2jms.allbody_prev = 0xFF;
    sh2jms.upper_prev = 0xFF; // ~JMS_ST_U_STAND; ?
    sh2jms.lower_prev = 0xFF; // ~JMS_ST_L_STAND; ?
    sh2jms.event_status_now = 0xFF;
    sh2jms.event_status_prev = 0xFF;
    
    sh2jms.lower_st_flg = 0;
    sh2jms.upper_st_flg = JMS_ST_L_STAND;
    
    player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_STAND);
    player_flg_on(&sh2jms.upper_st_flg, 1 << JMS_ST_U_STAND);
    
    
    shQzero(sh2jms.pad, sizeof(PAD_INFO));
}

static s_char PlayerCheckKeyInputRoundWay(void) {
    PAD_INFO* pad = sh2jms.pad; // r4
    
    if ((pad[0].lround != 0) || (pad[0].lstickX < 0)) 
        return -1;    
    if ((pad[0].rround != 0) || (pad[0].lstickX > 0)) 
        return 1;    
    return 0;
}

static u_char PlayerCheckKeyInputL180(void) {
    int i; // r3
    int tmp; // r2 is it really needed?
    PAD_INFO* pad = sh2jms.pad; // r4

    if (pad[0].pad3d.lslide != 0) {
        if (pad[1].pad3d.lslide == 0) {
            return 2;
        }
        for (i = 2; i < 2; i++) {
            if (pad[i].pad3d.lslide == 0) {
                return 2;
            }
        }
        return 1;
    }

    return 0;
}

static u_char PlayerCheckKeyInputR180(void) {
    int i; // r3
    int tmp; // r2 is it really needed?
    PAD_INFO* pad = sh2jms.pad; // r4
    
    if (pad[0].pad3d.rslide != 0) {
        if (pad[1].pad3d.rslide == 0) {
            return 2;
        }
        for (i = 2; i < 2; i++) {
            if (pad[i].pad3d.rslide == 0) {
                return 2;
            }
        }
        return 1;
    }
    
    return 0;
}

static u_char PlayerCheckKeyInputPrsAttack(void) {
    int i; // r3
    u_char result; // r2
    u_char value; // r4
    PAD_INFO* pad; // r5
    
    value = 0;
    pad = sh2jms.pad;


    
    
    
    
    
    for (i = 0; i < 10; i++) {
        if (pad[i].attack0 == 0) {
            return 0;
        }
        value += pad[i].attack0;
    
    }
    result = ((value * 2) + 10) / 20;

    
    
    return result;
}

static u_char PlayerCheckKeyInputTrgAttack(void) {
    PAD_INFO* pad = sh2jms.pad; // r3
    
    if (pad[0].attack1 != 0) {
        return 0;
    }
    if (pad[0].attack0 != 0) {        
        if (pad[1].attack0 == 0) {
            return pad[0].attack0;
        }
    }
    
    return 0;
}

static u_char PlayerCheckKeyInputTrgLight(void) {
    PAD_INFO* pad = sh2jms.pad; // r3

    if (pad[0].light_ && !pad[1].light_) {
        return pad[0].light_;
    }    
    return 0;
}

static float PlayerCheckKeyInputStickDir(void) {
    PAD_INFO* pad = sh2jms.pad; // r4
    float y; // r1
    float x; // r29+0x10
    
    if (sh2jms.ctrl_unit == 1) {
        y = pad[0].lstickY;
        x = pad[0].lstickX;
    } else {
        if (pad[0].forward != 0) y = -127.0f;        
        if (pad[0].backward != 0) y = 127.0f;        
        if (pad[0].lround != 0) x = -127.0f;        
        if (pad[0].rround != 0) x = 127.0f;
    }
    
    
    
    
    
    
    
    
    
    
    
    
    return shAtan2(-y, x);
}

#ifdef HOLY_CANDLE
static float PlayerCheckKeyStickClamp(float stick_val, float min, float max) {
    stick_val = (stick_val < min) ? min : ((stick_val > max) ? max : stick_val);
    return (stick_val - min) / (max - min);

}
#else
INCLUDE_ASM("asm/nonmatchings/Chacter/m3_play", PlayerCheckKeyStickClamp);
#endif

static float PlayerCheckKeyInputStickPow(void) {
    float x, y, p; 
    PAD_INFO* pad = sh2jms.pad; // r4
   
    switch (sh2jms.ctrl_unit) {
        
        case 1:
            x = sh2jms.lstick_x;
            y = sh2jms.lstick_y;            
            break;
        case 0:
            x = y = 0.0f;
            
            
            
            
            
            
            if (pad[0].forward != 0) y = -1.0f;            
            if (pad[0].backward != 0) y = 1.0f;
            if (pad[0].lround != 0) x = -1.0f;
            if (pad[0].rround != 0) x = 1.0f;
        
            x = x * shSinF(pad[0].pad2d.dir);
            y = -y * shCosF(pad[0].pad2d.dir);
            break;
        default:
            x = y = 0.0f;
            break;
    }
    p = SQRT(x * x + y * y);
    return (p < 0.0f) ? 0.0f : ((p > 1.0f) ? 1.0f : p);
    
       
}

static u_char PlayerCheckKeyInputHold(u_char hold_prev, u_char hold) {
    if (playing.weapon_control == 0) {
        return hold;
    }
    if (shPadTrigger(0, key_config.ready) != 0) {
        return !hold_prev;
    }

        
    return hold_prev;
}

static u_char PlayerCheckKeyInputDash(u_char dash) {
    if (playing.walk_run_control == 0) {
        return dash;  
    } else {
        return !dash;
    }            
}

// float memes
#ifdef NON_MATCHING
void PlayerCheckKeyInput(void) {
    s_char pad_local_org[4]; // r29+0x4C
    u_char pad_local[32]; // r29+0x20
    s_char asobi_x; // r3
    s_char asobi_y; // r2
    int i; // r5
    PAD_INFO* pad = sh2jms.pad; // r16
    shGameKeyData key; // r29+0x40


    
    
    
    
    
    
    
    
    
    
    for (i = 9; i > 0; i--) {
        sh2jms.pad[i] = sh2jms.pad[i - 1];
    }

    
    libShPadRead(0, 0, pad_local);
    shSysKeyNormalize(pad_local);

    for (i = 0; i < 4; i++) {
        pad_local_org[i] = pad_local[i + 4] - 0x80;
    }
    shSysKeyAdjust(pad_local);
    shGameKeyConvert(&key, pad_local);

    
    
    
    pad[0].skip  = pad_local[22];
    pad[0].pause = pad_local[22];
    pad[0].action = shPadTrigger(0, key_config.action);
    pad[0].attack0 = key.f.ACTION;

    if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
        pad[0].dash = 0;
    } else {
        pad[0].dash = PlayerCheckKeyInputDash((key.f.DASH != 0) ? 1 : 0);
    }

    pad[0].hold = PlayerCheckKeyInputHold(sh2jms.pad[1].hold, key.f.READY);
    pad[0].menu = shPadTrigger(0, key_config.item);
    pad[0].search = key.f.VIEW;
    pad[0].map = shPadTrigger(0, key_config.map);
    pad[0].light_ = key.f.LIGHT;
    pad[0].light = PlayerCheckKeyInputTrgLight();
    
    
    pad[0].rstickY = pad_local_org[1];
    pad[0].rstickX = pad_local_org[0];
    pad[0].lstickY = pad_local_org[3];
    pad[0].lstickX = pad_local_org[2];

    
    
    if (shAbs(pad[0].lstickY) < 0x26) pad[0].lstickY = 0;
    if (shAbs(pad[0].lstickX) < 0x26) pad[0].lstickX = 0;
    if (shAbs(pad[0].rstickY) < 0x26) pad[0].rstickY = 0;
    if (shAbs(pad[0].rstickX) < 0x26) pad[0].rstickX = 0;

    if (playing.control_type == 0) {
        asobi_x = shAbs(pad[0].lstickY) / 2;
        asobi_x = (asobi_x < 0) ? 0 : (asobi_x > 0x40) ? 0x40 : asobi_x;        
        asobi_y = shAbs(pad[0].lstickX) / 2;
        asobi_y = (asobi_y < 0) ? 0 : (asobi_y > 0x40) ? 0x40 : asobi_y;
            
        if (shAbs(pad[0].lstickY) < asobi_y) pad[0].lstickY = 0;        
        if (shAbs(pad[0].lstickX) < asobi_x) pad[0].lstickX = 0;
    } else {
        asobi_x = asobi_y = 0;
    }

    if (pad[0].lstickX >= 0) {
        
        sh2jms.lstick_x = PlayerCheckKeyStickClamp(pad[0].lstickX,
                                                   (asobi_x < 0x13) ? 0.0f : asobi_x,
                                                   104.0f);
    
    
    
    } else {
        
        sh2jms.lstick_x = -PlayerCheckKeyStickClamp(-pad[0].lstickX,
                                                    (asobi_x < 0x13) ? 0.0f : asobi_x,
                                                    104.0f);
    }

    
    if (pad[0].lstickY >= 0) {
        sh2jms.lstick_y = PlayerCheckKeyStickClamp(pad[0].lstickY,
                                                   0.0f,
                                                   104.0f);
    } else {
        sh2jms.lstick_y = -PlayerCheckKeyStickClamp(-pad[0].lstickY,
                                                    0.0f,
                                                    104.0f);
    }
    if (pad[0].rstickX >= 0) {
        sh2jms.rstick_x = PlayerCheckKeyStickClamp(pad[0].rstickX, 38.0f, 104.0f);
    } else {
        sh2jms.rstick_x = -PlayerCheckKeyStickClamp(-pad[0].rstickX, 38.0f, 104.0f);
    }
    if (pad[0].rstickY >= 0) {
        sh2jms.rstick_y = PlayerCheckKeyStickClamp(pad[0].rstickY, 38.0f, 104.0f);
    } else {
        sh2jms.rstick_y = -PlayerCheckKeyStickClamp(-pad[0].rstickY, 38.0f, 104.0f);
    }


    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    pad[0].forward = pad_local[10];
    pad[0].backward = pad_local[11];
    pad[0].lround = pad_local[9];
    pad[0].rround = pad_local[8];

    
    
    
    if ((pad[0].forward == 0) && (pad[0].backward == 0) && (pad[0].lround == 0) && (pad[0].rround == 0) && ((pad[0].lstickX != 0) || (pad[0].lstickY != 0)))  {
        
        sh2jms.ctrl_unit = 1;
    } else {
        sh2jms.ctrl_unit = 0;
    }

    
    pad[0].attack1 = PlayerCheckKeyInputPrsAttack();
    pad[0].attack2 = PlayerCheckKeyInputTrgAttack();

    
    switch (playing.control_type) {

        case 0:
            pad[0].pad3d.lslide = key.f.LSLIDE;
            pad[0].pad3d.rslide = key.f.RSLIDE;
            
            pad[0].pad3d.lturn180 = PlayerCheckKeyInputL180();
            pad[0].pad3d.rturn180 = PlayerCheckKeyInputR180();
            pad[0].pad3d.round_way = PlayerCheckKeyInputRoundWay();
            break;

        case 1:            
            pad[0].pad2d.dir = PlayerCheckKeyInputStickDir();
        
            sh2jms.lstick_p = PlayerCheckKeyInputStickPow();
            break;
    }


    
    
    
    
    
    
    
    
    if ((sh2jms.player->status & 0x4000) != 0) {

        shQzero(pad, sizeof(PAD_INFO));

        if (sh2jms.event_anime == 0) {
            if (shPadTrigger(0, key_config.front_move) ||
                shPadTrigger(0, key_config.back_move) ||
                shPadTrigger(0, key_config.right_move) ||
                shPadTrigger(0, key_config.left_move) ||
                shPadTrigger(0, key_config.right_turn) ||
                shPadTrigger(0, key_config.left_turn) ||
                shPadTrigger(0, key_config.ready) ||
                key.f.AY != 0 ||
                key.f.AX != 0)
            {
                
                sh2jms.event_anime = 0;
                EventCancel();
            }
        }
    }






















}
#else
INCLUDE_ASM("asm/nonmatchings/Chacter/m3_play", PlayerCheckKeyInput);
#endif

static inline float reflexAngle(float value) {
    float ret;
    if (value > PI) ret = value - TAU;
    else if (value < -PI) ret = value + TAU;
    else return value;
    return ret;
}

#line 904
static u_short PlayerDamageMotionNo(SubCharacter* this) {
    // gets player damage animation IDs.
    // damage_no is a map of battle kind -> james death state -> hug_dir -> animation ID.
    u_short damage_no[30][2][2] = {
        {{20008, 20009}, {20010, 20011}},
        {{20008, 20009}, {20010, 20011}},
        {{20012, 20013}, {20014, 20015}},
        {{20012, 20013}, {20014, 20015}},
        {{20012, 20013}, {20014, 20015}},
        {{20016, 20017}, {20018, 20019}},
        {{20012, 20013}, {20014, 20015}},
        {{20016, 20017}, {20018, 20019}},
        {{20016, 20017}, {20018, 20019}},
        {{20020, 20020}, {20020, 20020}},
        {{20025, 20026}, {20027, 20028}},
        {{20029, 20029}, {20010, 20011}},
        {{20030, 20030}, {20031, 20031}},
        {{20021, 20022}, {20023, 20024}},
        {{20021, 20022}, {20023, 20024}},
        {{20037, 20037}, {20007, 20007}},
        {{20033, 20034}, {20035, 20036}},
        {{20025, 20026}, {20027, 20028}},
        {{20038, 20038}, {20010, 20011}},
        {{20039, 20039}, {20040, 20040}},
        {{20033, 20034}, {20035, 20036}},
        {{20042, 20046}, {20007, 20007}},
        {{20043, 20047}, {20045, 20049}},
        {{20056, 20056}, {20007, 20007}},
        {{20054, 20054}, {20055, 20055}},
        {{20008, 20009}, {20010, 20011}},
        {{20050, 20050}, {20007, 20007}},
        {{20052, 20052}, {20007, 20007}},
        {{20037, 20037}, {20007, 20007}},
        {{20037, 20037}, {20007, 20007}}
    };
    sceVu0FVECTOR direction; // r29+0x130
    float roty, roty2; // r29+0x140
    int kind, dead; // r16, r17

    #line 1064
    kind = this->battle.id - 36;
    dead = sh2jms.dead;
    
    if (sh2jms.player->battle.target && sh2jms.player->battle.target->kind == EN_PAP_CHARA_KIND) {
        roty = sh2jms.player->battle.target->rot.y;
    } else {
        shNormalizeVector(this->battle.vec, direction);
        roty = shAtan2(direction[2], direction[0]);
    }
    
    roty2 = roty - this->rot.y;
    roty2 = reflexAngle(roty2);

    if (roty2 >= -QUARTER_TURN && roty2 < QUARTER_TURN)
        sh2jms.hug_dir = TRUE;
    else
        sh2jms.hug_dir = FALSE;
    
    ASSERT(kind >= 0 && kind < BTL_ID_ENEMY_END - BTL_ID_ENEMY_START);
    
    
    return damage_no[kind][dead][sh2jms.hug_dir];
}

static void PlayerCheckSideLine(SubCharacter* this) {
    sceVu0FVECTOR sp; // r29+0x40
    sceVu0FVECTOR ep; // r29+0x50

    sp[0] = this->pos.x;
    sp[2] = this->pos.z;
    sp[1] = ep[1] = this->pos.y + -750.0; // mistake? 
    
    
    ep[0] = sp[0] + (600.0f * shSinF(QUARTER_TURN + this->rot.y));
    ep[2] = sp[2] + (600.0f * shCosF(QUARTER_TURN + this->rot.y));
    clCheckHitEyes(&sh2jms.r_side, (u_int) this, sp, ep, 0);
    
    
    ep[0] = sp[0] + (600.0f * shSinF(this->rot.y - QUARTER_TURN));
    ep[2] = sp[2] + (600.0f * shCosF(this->rot.y - QUARTER_TURN));
    clCheckHitEyes(&sh2jms.l_side, (u_int) this, sp, ep, 0);

}

static void PlayerCheckFootLine(SubCharacter* this) {
    sceVu0FMATRIX mat; // r29+0x20
    sceVu0FVECTOR sp; // r29+0x60
    sceVu0FVECTOR ep; // r29+0x70


    GetPlayerPartsWorldMatrix(mat, 14);
    shVectorCopy(sp, mat[3]);
    shVectorCopy(ep, sp);
    sp[1] -= 250.0f;
    ep[1] += 750.0f;
    clCheckHitEyesOnlyFloor(&sh2jms.r_foot, (int) this, sp, ep);
    if (sh2jms.r_foot.kind == 1) {
         
        shNormalizeVector(sh2jms.r_foot.hobj.chara.cp, sh2jms.r_foot.hobj.chara.cp);
        // shNormalizeVector(sh2jms.r_foot.hobj.wall.nl, sh2jms.r_foot.hobj.wall.nl); // which one is correct?
    
    
    }
    GetPlayerPartsWorldMatrix(mat, 13);
    shVectorCopy(sp, mat[3]);
    shVectorCopy(ep, sp);
    sp[1] -= 250.0f;
    ep[1] += 750.0f;
    clCheckHitEyesOnlyFloor(&sh2jms.l_foot, (int) this, sp, ep);
    if (sh2jms.l_foot.kind == 1) {
        
        shNormalizeVector(sh2jms.l_foot.hobj.chara.cp, sh2jms.l_foot.hobj.chara.cp);
        // shNormalizeVector(sh2jms.l_foot.hobj.wall.nl, sh2jms.l_foot.hobj.wall.nl); // ???
    }
}

void PlayerSetHeightDummy(void) {
    return;
}

void PlayerSetHeight(SubCharacter* this) {
    float rot_tmp; // r29+0x50
    sceVu0FVECTOR sp; // r29+0x30
    sceVu0FVECTOR ep; // r29+0x40




    shVectorCopy(sp, &this->pos);
    shVectorCopy(ep, sp);
    sp[1] -= 250.0f;
    ep[1] += 1500.0f;
    clCheckHitEyesOnlyFloor(&sh2jms.ft_floor, (int) this, sp, ep);
    
    if (sh2jms.ft_floor.kind == 1) {
        this->grnd_height = sh2jms.ft_floor.hobj.wall.cp[1];
        this->grnd_normal = sh2jms.ft_floor.hobj.wall.nl;
    }
    
    
    
    
    
    
    
    
    
    sh2jms.dist_pos.y = this->grnd_height;
    SCFreefallSwitch(this, 0);
    
    if (sh2jms.dist_pos.y <= this->pos.y) {
        this->spd_y = 0.0f;
        this->pos.y = sh2jms.dist_pos.y;
    } else {    
        this->spd_y += 9.8f * shGetDT() * shGetDT();
        if (sh2jms.dist_pos.y > (100.0f + this->pos.y)) {
            SCFreefallSwitch(this, 1);
            if (sh2jms.dist_pos.y > (250.0f + this->pos.y)) {
                
                if (sh2jms.lower_now != JMS_ST_L_FALL) {     
                    player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_FALL);
                    
                    rot_tmp = shAtan2(this->pos.z - this->b_pos.z, this->pos.x - this->b_pos.x);
                    rot_tmp = shAngleRegulate(this->rot.y - rot_tmp);
                    if (shFloatAbs(rot_tmp) < QUARTER_TURN) {
                        sh2jms.fall_type = 0;
                    } else {
                        sh2jms.fall_type = 1;
                    }                    
                }
            }
        
        
        } else {
            
            this->spd_y = 0.0f;
            this->pos.y = sh2jms.dist_pos.y;
        }
    }



}

void PlayerSetHeightConnectWait(void) {
    PlayerSetHeight(sh2jms.player);
}

#line 1247
void PlayerSetColumn_SetTarget(CL_HITPOLY_COLUMN* mov, CL_HITPOLY_COLUMN* atk, sceVu0FVECTOR mov_z, sceVu0FVECTOR atk_z) {
    /* sets hitpoly_column positions based on the equipped weapon ID. */
    int wep_local = sh2jms.weapon - 1;
    
    float mov_column_tbl[8][2][4] = {
        /* handgun */ {{0.35f, 0.05f, 0.3f,  0.05f},  {0.55f, 0.23f, 0.45f, 0.23f}},
        /* shotgun */ {{0.45f, 0.05f, 0.4f,  0.05f},  {0.55f, 0.05f, 0.45f, 0.05f}},
        /* riflgun */ {{0.65f, 0.2f,  0.5f,  0.2f},   {0.65f, 0.2f,  0.5f, 0.2f}},
        /* sp      */ {{0.4f,  0.15f, 0.35f, 0.15f},  {0.45f, 0.17f, 0.4f, 0.17f}},
        /* kakuzai */ {{0.4f,  0.2f,  0.35f, 0.2f},   {0.45f, 0.2f,  0.4f, 0.2f}},
        /* pipe    */ {{0.4f,  0.1f,  0.35f, 0.1f},   {0.5f,  0.1f,  0.4f, 0.1f}},
        /* csaw    */ {{0.45f, 0.12f, 0.4f,  0.12f},  {0.45f, 0.12f, 0.4f, 0.12f}},
        /* nata    */ {{0.45f, 0.18f, 0.4f,  0.18f},  {0.5f,  0.18f, 0.4f, 0.18f}},
    };

    atk->p[0][3] = 1.0f;
    mov->p[0][3] = 1.0f;
    atk->p[0][0] = 0.0f;
    mov->p[1][0] = 0.0f;
    atk->p[0][2] = 0.0f;
    mov->p[1][2] = 0.0f;
    mov->p[0][0] = atk->p[0][0] = sh2jms.player->pos.x;
    mov->p[0][1] = -50.0f + sh2jms.player->pos.y;
    atk->p[0][1] = sh2jms.player->pos.y;
    mov->p[0][2] = atk->p[0][2] = sh2jms.player->pos.z;
    mov->p[1][1] = -850.0f + sh2jms.player->pos.y;
    atk->p[1][1] = -900.0f + sh2jms.player->pos.y;
    mov->p[1][3] = 175.0f;
    atk->p[1][3] = 149.99998f;
    *mov_z = 25.0f;
    *atk_z = 25.0f;

    switch (sh2jms.upper_now) {
        case JMS_ST_U_DAMAGE:
            if (sh2jms.dead) {
                mov->p[1][3] = 375.0f;
            }
            break;

        case JMS_ST_U_HOLD:
            mov->p[1][3] = 500.0f * mov_column_tbl[wep_local][0][0];
            *mov_z = 500.0f * mov_column_tbl[wep_local][0][1];
            atk->p[1][3] = 500.0f * mov_column_tbl[wep_local][0][2];
            *atk_z = 500.0f * mov_column_tbl[wep_local][0][3];

            if (sh2jms.weapon == WEAPON_ID(WEAPON_HANDGUN_CHARA_KIND) && sh2jms.hold_type == TRUE) {
                *mov_z = 115.0f;
                mov->p[1][3] = 275.0f;
            }

            if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) {
                if (sh2jms.hold_type == 0) {
                    *mov_z = 50.0f;
                    *atk_z = 0.0f;
                    mov->p[1][3] = 265.0f;
                } else {
                    *mov_z = -50.0f;
                    *atk_z = -75.0f;
                    mov->p[1][3] = 265.0f;
                }
            }
            break;

        case JMS_ST_U_ATTACK:
            mov->p[1][3] = 500.0f * mov_column_tbl[wep_local][1][0];
            *mov_z = 500.0f * mov_column_tbl[wep_local][1][1];
            atk->p[1][3] = 500.0f * mov_column_tbl[wep_local][1][2];
            *atk_z = 500.0f * mov_column_tbl[wep_local][1][3];
            break;
    }

    if (sh2jms.map_mode == 2) {
        mov->p[1][3] = 175.0f;
        atk->p[1][3] = 149.99998f;
    }
}

static void PlayerSetColumn_CloseToTarget(CL_HITPOLY_COLUMN* mov, CL_HITPOLY_COLUMN* atk, float* mov_z, float* atk_z) {


    
    sh2jms.column_mov.p[0][0] = sh2jms.column_atk.p[0][0] = sh2jms.player->pos.x;
    sh2jms.column_mov.p[0][1] = sh2jms.column_atk.p[0][1] = -50.0f + sh2jms.player->pos.y;
    sh2jms.column_mov.p[0][2] = sh2jms.column_atk.p[0][2] = sh2jms.player->pos.z;    
    sh2jms.column_mov.p[0][3] = sh2jms.column_atk.p[0][3] = 1.0f;    
    sh2jms.column_mov.p[1][0] = sh2jms.column_atk.p[1][0] = 0.0f;    
    sh2jms.column_mov.p[1][1] = sh2jms.column_atk.p[1][1] = -850.0f + sh2jms.player->pos.y;;    
    sh2jms.column_mov.p[1][2] = sh2jms.column_atk.p[1][2] = 0.0f;
    
    close_to_value(&sh2jms.column_mov.p[1][3], mov->p[1][3], 5.0f);
    close_to_value(&sh2jms.column_atk.p[1][3], atk->p[1][3], 5.0f);
    close_to_value(&sh2jms.col_mov_z_hosei, *mov_z, 5.0f);
    close_to_value(&sh2jms.col_atk_z_hosei, *atk_z, 5.0f);
    
    
    sh2jms.column_mov.p[0][0] += sh2jms.col_mov_z_hosei * shSinF(sh2jms.player->rot.y);
    sh2jms.column_mov.p[0][2] += sh2jms.col_mov_z_hosei * shCosF(sh2jms.player->rot.y);
    sh2jms.column_atk.p[0][0] += sh2jms.col_atk_z_hosei * shSinF(sh2jms.player->rot.y);
    sh2jms.column_atk.p[0][2] += sh2jms.col_atk_z_hosei * shCosF(sh2jms.player->rot.y);

}

#line 1404
void PlayerSetHitColumn(SubCharacter* this) {
    sceVu0FMATRIX mat;
    float mov_z = 0.0f;
    float atk_z = 0.0f;
    CL_HITPOLY_COLUMN col_mov;
    CL_HITPOLY_COLUMN col_atk;

    if (!sh2jms.hug_status || sh2jms.hug_status == 3) {
        PlayerSetHeight(this);
    }

    PlayerSetColumn_SetTarget(&col_mov, &col_atk, &mov_z, &atk_z);
    PlayerSetColumn_CloseToTarget(&col_mov, &col_atk, &mov_z, &atk_z);
    
    if (sh2jms.dead < 2) {
        if (sh2jms.ft_floor.kind == 1) {
            clSetCharaHitColumn(&sh2jms.column_mov, &sh2jms.column_atk, this, PlayerSetHeightDummy);
        } else {
            clSetCharaHitColumn(&sh2jms.column_mov, &sh2jms.column_atk, this, NULL);
        }
    }

    this->center_y = 0.5f * (sh2jms.column_mov.p[0][1] + sh2jms.column_mov.p[1][1]);
    GetPlayerPartsWorldMatrix(mat, 20);
    this->eye_y = mat[3][1];
}

#line 1452
void PlayerSetSearchArea(SubCharacter* this) {
    int env; // r17
    float look_forward[3][5] = {
        { 7.0f, 7.0f, 6.0f, 4.5f, 4.0f },
        { 5.0f, 5.0f, 3.8f, 3.0f, 2.8f },
        { 3.0f, 3.0f, 1.8f, 1.5f, 1.3f },
    }; // r29+0x30
    float look_radius[3][5] = {
        { 7.0f, 7.0f, 6.0f, 4.5f, 4.0f },
        { 5.0f, 5.0f, 3.8f, 3.0f, 2.8f },
        { 3.0f, 3.0f, 1.8f, 1.5f, 1.3f },
    }; // r29+0x70
    float feel_forward[3][5] = {
        { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f },
        { 0.3f, 0.3f, 0.3f, 0.3f, 0.3f },
        { 0.1f, 0.1f, 0.1f, 0.1f, 0.1f },
    }; // r29+0xB0
    float feel_radius[3][5] = {
        { 6.5f, 6.5f, 5.0f, 3.0f, 2.5f },
        { 4.5f, 4.5f, 3.8f, 3.3f, 2.8f },
        { 3.0f, 3.0f, 2.3f, 2.0f, 1.5f },
    }; // r29+0xF0


    if (!sh2gfw_Get_NightOrDay()) {
        env = 0;
        SCLightOnNowSwitch(this, TRUE);
    } else if (LightSpotOnOffCheck()) {
        env = 1;
        SCLightOnNowSwitch(this, TRUE);
    } else {
        env = 2;
        SCLightOnNowSwitch(this, FALSE);
    }

    shBattleSetLookArea(this, look_forward[env][playing.battle_level], look_radius[env][playing.battle_level]);
    shBattleSetFeelArea(this, feel_forward[env][playing.battle_level], feel_radius[env][playing.battle_level]);
}

static void PlayerCheckDamage(SubCharacter* this) {
    AnimeInfo* a_info;
    int se;

    sh2jms.pos.z = sh2jms.pos.y = sh2jms.pos.x = 0.0f;
    sh2jms.rot.z = sh2jms.rot.y = sh2jms.rot.x = 0.0f;

    GameMoveDistanceCountUp(this, sh2jms.lower_now);

    this->rot_spd.y = shAngleRegulate(this->rot.y - this->b_rot.y) * shGetFPS();

    shVectorCopy(&this->b_pos, &this->pos);
    shVectorCopy(&this->b_rot, &this->rot);

    shBattleGetResult(this);

    if (this->battle.atk_result) {

        switch (playing.battle_level) {
            case SH2_BATTLE_LEVEL_NORMAL:
            case SH2_BATTLE_LEVEL_HARD:

                a_info = shCharacterAnimeGetInfo_(this, 2);
                switch (sh2jms.weapon) {
                    // light weapons, one-handed
                    case WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND):
                    case WEAPON_ID(WEAPON_PIPE_CHARA_KIND): {
                        int hanekaeri = FALSE; // 跳ね返す ?

                        switch (this->battle.atk_result) {
                            case 1:
                                if ((sh2jms.lower_now == JMS_ST_L_ATTACK && a_info->speed > 0) && !(sh2jms.player->battle.target->battle.status & (1 << 2))) {

                                    hanekaeri = TRUE;
                                }
                                break;
                            default:
                                if (playing.battle_level != SH2_BATTLE_LEVEL_NORMAL) {
                                    if (sh2jms.lower_now == JMS_ST_L_ATTACK && a_info->speed > 0) {
                                        hanekaeri = TRUE;
                                    }
                                }
                        }
                        if (hanekaeri) {
                            player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_ATTACK);
                            player_flg_on(&sh2jms.l_anime_st_flg, 1 << 6);
                        }
                        break;
                    }
                    case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
                    case WEAPON_ID(WEAPON_NATA_CHARA_KIND):
                        if (this->battle.atk_result != 1 && playing.battle_level != 2 && sh2jms.lower_now == JMS_ST_L_ATTACK && a_info->speed > 0) {
                            player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_ATTACK);
                            player_flg_on(&sh2jms.l_anime_st_flg, 1 << 6);
                        }
                        break;
                }
                a_info = shCharacterAnimeGetInfo_(this, 1);
                switch (sh2jms.weapon) {
                    case WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND):
                    case WEAPON_ID(WEAPON_PIPE_CHARA_KIND): {
                        int hanekaeri = FALSE;
                        switch (this->battle.atk_result) {
                            case 1:
                                if ((sh2jms.upper_now == JMS_ST_U_ATTACK && a_info->speed > 0) && !(sh2jms.player->battle.target->battle.status & (1 << 2))) {

                                    hanekaeri = TRUE;
                                }
                                break;
                            default:
                                if (playing.battle_level != SH2_BATTLE_LEVEL_NORMAL) {
                                    if (sh2jms.upper_now == JMS_ST_U_ATTACK && a_info->speed > 0) {
                                        hanekaeri = TRUE;
                                    }
                                }
                        }
                        if (hanekaeri) {
                            sh2jms.strike_splash_flg = 1;
                            if (this->battle.atk_result != 1) {
                                switch (sh2jms.weapon) {
                                    case WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND):
                                        se = SH2_SOUND_11032;
                                        break;
                                    case WEAPON_ID(WEAPON_PIPE_CHARA_KIND):
                                        se = SH2_SOUND_11040;
                                        break;
                                }
                                SeCallPos(se, 0.8f, (float*) &this->pos, 0);
                            }
                            player_flg_on(&sh2jms.upper_st_flg, 1 << JMS_ST_U_ATTACK);
                            player_flg_on(&sh2jms.u_anime_st_flg, 1 << 6);
                        }
                        break;
                    }
                    case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
                    case WEAPON_ID(WEAPON_NATA_CHARA_KIND):
                        switch (this->battle.atk_result) {
                            case 1:
                                if (sh2jms.upper_now == JMS_ST_U_ATTACK && a_info->speed > 0) {
                                    switch (sh2jms.weapon) {
                                        case WEAPON_ID(WEAPON_NATA_CHARA_KIND):
                                            se = SH2_SOUND_11038;
                                            break;
                                        case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
                                            se = SH2_SOUND_11046;
                                            break;
                                    }
                                    SeCallPos(se, 0.8f, (float*) &this->pos, 0);
                                }
                                break;
                            case 2:
                            case 3:
                                if (sh2jms.upper_now == JMS_ST_U_ATTACK && a_info->speed > 0 && playing.battle_level != 2) {
                                    sh2jms.strike_splash_flg = 1;
                                    player_flg_on(&sh2jms.upper_st_flg, 1 << JMS_ST_U_ATTACK);
                                    player_flg_on(&sh2jms.u_anime_st_flg, 1 << 6);
                                    switch (sh2jms.weapon) {
                                        case WEAPON_ID(WEAPON_NATA_CHARA_KIND):
                                            se = SH2_SOUND_11037;
                                            break;
                                        case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
                                            se = SH2_SOUND_11056;
                                            shSdSeStop(SH2_SOUND_11045);
                                            break;
                                    }
                                    SeCallPos(se, 0.8f, (float*) &this->pos, 0);
                                }
                                break;
                        }
                        break;
                }
        }
    }
    if (sh2jms.hp_recover) {
        this->battle.hp += sh2jms.hp_recover;
        sh2jms.hp_recover = 0.0f;
        this->battle.hp   = CLAMP(this->battle.hp, 0.0f, this->battle.hp_max);
    }
    if (PlayerChectGuardSuccess() && this->battle.damage && !sh2jms.no_damage) {
        sh2jms.no_damage = 1;
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_U_GUARD);
        this->battle.hp -= 0.1f * this->battle.damage;
        GameJamesDamagedCountUp(0.1f * this->battle.damage);
        this->battle.damage = 0.0f;
        sh2jms.shock        = this->battle.shock;
    }
    if (this->battle.damage && !sh2jms.no_damage) {
        EventCancel();
        sh2jms.no_damage = TRUE;
        player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_U_DAMAGE);
        if (this->battle.hp <= 0.0f) {
            sh2jms.dead = TRUE;
        }
        sh2jms.damage_no = PlayerDamageMotionNo(this);
        this->battle.hp -= this->battle.damage;
        GameJamesDamagedCountUp(this->battle.damage);
        PlayerCheckHuggingAttack();
        if (sh2jms.dead) {
            sh2jms.d_shock = 3;
        } else {
            sh2jms.d_shock = 2;
        }
        this->battle.damage = 0.0f;
    }
    if (this->battle.damage) {
        this->battle.hp -= this->battle.damage;
        GameJamesDamagedCountUp(this->battle.damage);
    }
    this->battle.hp      = CLAMP(this->battle.hp, 0.0f, this->battle.hp_max);
    this->battle.damage  = 0.0f;
    this->battle.shock   = 0.0f;
    this->battle.hp_rate = (100.0f * this->battle.hp) / this->battle.hp_max;
    sh2jms.hp            = this->battle.hp;
    sh2jms.hp_max        = this->battle.hp_max;
    sh2jms.tired_max     = (int) (600.0f * this->battle.hp_rate / 100.0f);
    sh2jms.tired         = CLAMP(sh2jms.tired, 0, sh2jms.tired_max);
}

#line 1926
void PlayerCheckNeckAngle(SubCharacter* this) {
    SubCharacterDisp* this_d = (SubCharacterDisp*) this; // r2
    sceVu0FVECTOR pos; // r29+0x20
    sceVu0FVECTOR tmp; // r29+0x30




    



    #line 1939
    switch (sh2jms.upper_now) {
        case 1:
        
        case 2:
        
        case 0x18:
        
        case 0x19:
        
        case 0x1D:
        
        case 0x15:
            
            sh2jms.tgt_neck_angle.y = 0.0f;
            sh2jms.tgt_neck_angle.x = 0.0f;
            break;
        default:
            if (!PlayerSearchVIewButtonCheck()) {
                
                
                
                if (sh2jms.look_tgt != NULL) {
                
                    
                    
                    
                    if (sh2jms.target != NULL) {
                        shVectorCopy(pos, (float*) &sh2jms.target->pos);
                        pos[1] = sh2jms.target->eye_y;
                    } else {
                        if (sh2jms.hold_type == -1) {
                            
                            
                            
                            
                            
                            
                            
                            #line 1978
                            shVectorCopy(pos, (float*) &sh2jms.look_tgt->pos);
                            pos[1] = sh2jms.look_tgt->eye_y;
                        
                        } else {
                            sh2jms.tgt_neck_angle.y = 0.0f;
                            sh2jms.tgt_neck_angle.x = 0.0f;
                            break;
                        }
                    }
                    
                    tmp[0] = pos[0] - this->pos.x;
                    tmp[1] = pos[1] - this->eye_y;
                    tmp[2] = pos[2] - this->pos.z;
                    
                    
                    sh2jms.tgt_neck_angle.y = shAtan2(tmp[2], tmp[0]) - this->rot.y;
                    sh2jms.tgt_neck_angle.x = -shAtan2(shVectorLength(tmp), tmp[1]);
                    
                    REFLEX_ANGLE(sh2jms.tgt_neck_angle.x, sh2jms.tgt_neck_angle.x);
                    REFLEX_ANGLE(sh2jms.tgt_neck_angle.y, sh2jms.tgt_neck_angle.y);
                } else {
                    sh2jms.tgt_neck_angle.y = 0.0f;
                    sh2jms.tgt_neck_angle.x = 0.0f;
                }
                break;
            }
            switch (sh2jms.upper_now) {
                case 0x1A:
                case 0x1C:
                
                    sh2jms.tgt_neck_angle.y = 0.0f;
                    sh2jms.tgt_neck_angle.x = 0.0f;
                    break;
    
                default:
                    sh2jms.tgt_neck_angle.y = 0.8f * sh2jms.rstick_x;
                    if ((0.8f * sh2jms.rstick_x) < 0.0f) {
                        sh2jms.tgt_neck_angle.x = -0.5f * sh2jms.rstick_y;
                    } else {
                        sh2jms.tgt_neck_angle.x = -0.4f * sh2jms.rstick_y;
                    } 
                        
            }
            break;
    }
    
    
    close_to_angle_target(&this_d->anime2.rot_neck.x, sh2jms.tgt_neck_angle.x, -0.4f, 0.5f, 20.0f);
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    #line 2042
    close_to_angle_target(&this_d->anime2.rot_neck.y, sh2jms.tgt_neck_angle.y, -0.8f, 0.8f, 20.0f);
    
    
    
    
    
    
    
    #line 2051
    this_d->anime2.rot_body_neck.x = 0.2f * this_d->anime2.rot_neck.x;
    this_d->anime2.rot_body_neck.y = 0.2f * this_d->anime2.rot_neck.y;
}

CANDLE(PlayerCheckBothArmsAngle, CANDLE_TYPE_GPR, *);

#line 2066
void PlayerCheckBothArmsAngle(SubCharacter* this) {
    SubCharacterDisp* this_d = (SubCharacterDisp*) this; // r2
    sceVu0FVECTOR pos; // r29+0x30
    sceVu0FVECTOR tmp; // r29+0x40

    if ((sh2jms.target != NULL) && (sh2jms.upper_now >= 0x1A) && (sh2jms.upper_now < 0x1D)) {
        if (sh2jms.weapon >= WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND)) { // melee weapon
            sh2jms.tgt_arms_angle.x = 0.0f;
        } else {
            pos[0] = sh2jms.target->pos.x;
            pos[2] = sh2jms.target->pos.z;
            pos[1] = sh2jms.target->center_y;
            tmp[0] = pos[0] - this->pos.x;
            tmp[1] = pos[1] - (-800.0 + this->pos.y);
            tmp[2] = pos[2] - this->pos.z;
            sh2jms.tgt_arms_angle.x = -shAtan2(shVectorLength(tmp), tmp[1]);
            REFLEX_ANGLE(sh2jms.tgt_arms_angle.x, sh2jms.tgt_arms_angle.x);
        }
    } else {
        sh2jms.tgt_arms_angle.x = 0.0f;
    }
    if (sh2jms.weapon == WEAPON_ID(WEAPON_RIFLGUN_CHARA_KIND)) {
        if ((sh2jms.upper_now == 0x1A) && (this_d->anime2.cur_frame.x < 0xA)) {
            sh2jms.tgt_arms_angle.x = 0.0f;
        } else {
            close_to_angle_target(&this_d->anime2.rot_arms.x, sh2jms.tgt_arms_angle.x, -0.8f, 0.8f, 20.0f);
        }
    } else {
        close_to_angle_target(&this_d->anime2.rot_arms.x, sh2jms.tgt_arms_angle.x, -1.0f, 2.0f - 1.0f, 20.0f); // @candle
    }
    if (sh2jms.weapon == WEAPON_ID(WEAPON_SHOTGUN_CHARA_KIND)) {
        if (sh2jms.tgt_arms_angle.x > 0.2f) {
            sh2jms.shotgun_dir = 2;
            return;
        }
        if (sh2jms.tgt_arms_angle.x < -0.5f) {
            sh2jms.shotgun_dir = 0;
            return;
        }
        sh2jms.shotgun_dir = 1;
    }
}

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_play", @1248);

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_play", @1249);

#line 2164
void PlayerCheckBodyAngle(SubCharacter* this) {
    SubCharacterDisp* this_d = (SubCharacterDisp*) this; // r2
    int wep; // r2

    #line 2190
    int hold = 0, move; // r3, r7
    float angle_table[4][2][3] = {
        { 0.0f, 0.4f, -0.6f, 0.0f, 0.8f, -0.2f },
        { 0.0f, 0.4f, -0.6f, 0.0f, 0.6f, -0.4f },
        { 0.0f, 0.3f, -1.0f, 0.0f, 1.0f, -0.3f },
        { 0.0f, 0.7f, -0.7f, 0.0f, 0.7f, -0.7f },
    }; // r29+0x10

    #line 2219
    switch (sh2jms.weapon) {
        case WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND):
            wep = 0;
            break;
        case WEAPON_ID(WEAPON_PIPE_CHARA_KIND):
            wep = 1;
            break;
        case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
            wep = 2;
            break;
        case WEAPON_ID(WEAPON_SP_CHARA_KIND):
            wep = 3;
            break;
    }

    switch (sh2jms.lower_now) {
        case JMS_ST_L_RSWALK:
        case JMS_ST_L_RSRUN:
            move = 1;
            break;
        case JMS_ST_L_LSWALK:
        case JMS_ST_L_LSRUN:
            move = 2;
            break;
        default:
            move = 0;
            break;
    }
    
    switch (sh2jms.hold_type) {
        case 0:
            hold = 0;
            break;
        case 1:
            hold = 1;
            break;
        default:
            move = 0;
            break;
    }
    
    
    switch (sh2jms.weapon) {
        case WEAPON_ID(WEAPON_SP_CHARA_KIND):
        case WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND):
        case WEAPON_ID(WEAPON_PIPE_CHARA_KIND):
        case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
            sh2jms.tgt_body_angle.y = angle_table[wep][hold][move];
            break;
        case WEAPON_ID(WEAPON_SHOTGUN_CHARA_KIND):
        case WEAPON_ID(WEAPON_RIFLGUN_CHARA_KIND):
            sh2jms.tgt_body_angle.y = -0.1f;
            break;
        default:
            sh2jms.tgt_body_angle.y = 0.0f;
            break;
    }

    if (sh2jms.tgt_body_angle.y) {
        close_to_angle_target(&this_d->anime2.rot_body.y, sh2jms.tgt_body_angle.y, -1.0f, sh2jms.tgt_body_angle.y, 10.0f);
        return;
    }

    close_to_angle_target(&this_d->anime2.rot_body.y, sh2jms.tgt_body_angle.y, sh2jms.tgt_body_angle.y, 1.0f, 10.0f);
}

static void PlayerCheckSetParameterPhase1(SubCharacter* this) {
    int wep;

    
    PlayerCheckSideLine(this);
    
    PlayerSetSearchArea(this);
    
    wep = PlayerNowItemName(sh2jms.weapon);
    if (wep != -1) {
        sh2jms.shoot_val = ItemWeaponShoot(wep, 0);
        sh2jms.reload_val = ItemWeaponReload(wep, 0);
    }
    
    
    PlayerGetTargetInfo();
    
    
    PlayerCheckBothArmsAngle(this);

}

static void PlayerCheckSetParameterPhase2(SubCharacter* this) {
    
    PlayerCheckFootLine(this);
    
    PlayerSetHitColumn(this);
    
    PlayerCheckNeckAngle(this);
    
    
    
    PlayerCheckBodyAngle(this);
}

#line 2400
static void PlayerCheckModelParts(void) {
    AnimeInfo* a_info; // r16
    short frame; // r17
    
    int status; // r18

    a_info = shCharacterAnimeGetInfo_(sh2jms.player, 1);
    frame = shCharacterAnimeFrameGet_(sh2jms.player, 1);

    
    
    
    
    if ((sh2jms.player->status & (1 << SCP_STATUS_BIT_15)) || !GET_ITEM_FLAG(Sh2Item_JamesLight)) {
        sh2jms.parts_light = 0;
    } else {
        sh2jms.parts_light = 21;
    }

    
    switch (sh2jms.upper_now) {
        case 12:
        case 13:
        case 14:
        case 16:
        case 15:
        case 4:
        case 5:
            status = 1;
            break;
        case 25:
        case 24:
        case 17:
        case 30:
            status = 2;
            break;
        case 31:
            if (a_info->name == 101)
                status = 0;
            else
                status = 2;
            break;
        case 1:
            if (sh2jms.weapon == WEAPON_ID(WEAPON_NATA_CHARA_KIND)) 
                status = 1;
            
            else status = 2;
            break;
        case 26:
        case 28:
        case 27:
            status = 3;
            break;
        default: status = 1;
        case 29:
            status = 0;
            break;
    }


    
    if (shCharacterGetSubCharacter(BOAT_CHARA_KIND, -1) && 
        sh2jms.player->status & (1 << SCP_STATUS_BIT_17)) {
        sh2jms.parts_rhand = 5;
        sh2jms.parts_lhand = 16;
    } else {
        switch (sh2jms.weapon) {
            case 0:
            case 1:
            case 4:
                switch (status) {
                    case 0:
                    case 2:
                    case 3:
                        sh2jms.parts_rhand = 3;
                        sh2jms.parts_lhand = 14;
                        break;
                    case 1:
                        sh2jms.parts_rhand = 4;
                        sh2jms.parts_lhand = 15;
                        break;
                }
                switch (sh2jms.weapon) {
                    case 1:
                        sh2jms.parts_rhand = 7;
                        break;
                    case 4:
                        sh2jms.parts_rhand = 11;
                        break;
                }
                break;
            case 2:
            case 3:
                switch (status) {
                    case 2:
                        sh2jms.parts_lhand = 14;
                        break;
                    default:
                        sh2jms.parts_lhand = 17;
                        break;
                }
                sh2jms.parts_rhand = 8;
                break;
            case 5:
                switch (status) {
                    case 0:
                    case 1:
                        sh2jms.parts_lhand = 19;
                        break;
                    case 3:
                    case 2:
                        sh2jms.parts_lhand = 14;
                        break;
                }


                if (status == 3) {
                    if (sh2jms.atk_type == 4) {
                        if ((frame >= 8) && (frame < 22)) {
                            sh2jms.parts_lhand = 19;
                        } else {
                            sh2jms.parts_lhand = 14;
                        }
                    }
                }

                sh2jms.parts_rhand = 10;
                break;

            case 6:
                switch (status) {
                    case 0:
                    case 1:
                        sh2jms.parts_lhand = 19;
                        break;
                    case 3:
                        sh2jms.parts_lhand = 18;
                        break;
                    case 2:
                        sh2jms.parts_lhand = 14;
                        break;
                }
                sh2jms.parts_rhand = 9;
                break;
            case 8:
                switch (status) {
                    case 2:
                        sh2jms.parts_lhand = 14;
                        break;
                    default:
                        sh2jms.parts_lhand = 20;
                        break;
                }
                sh2jms.parts_rhand = 12;
                break;
            case 7:
                sh2jms.parts_rhand = 13;
                sh2jms.parts_lhand = 14;
                break;
        }
    }
    sh2gfw_Set_JMSequip(sh2jms.player, sh2jms.parts_lhand, sh2jms.parts_rhand, sh2jms.parts_light);
}

static void james_anim_set_all(AnimeInfo* aip, int comp_type) {    
    shCharacterAnimeSet(sh2jms.player, 2, comp_type, aip, (int)shCharacterGetAnimeAdrForPlay(sh2jms.player));

    shCharacterAnimeSet(sh2jms.player, 1, comp_type, aip, (int)shCharacterGetAnimeAdrForPlay(sh2jms.player));

}

static void james_anim_set(AnimeInfo* aip, int body_type, int comp_type) {
    shCharacterAnimeSet(sh2jms.player, body_type, comp_type, aip, (int)shCharacterGetAnimeAdrForPlay(sh2jms.player));

}

static AnimeInfo* PlayerGetStageAnime(int anime) {
    int i; // r5
    
    i = 0;
    
    while (jms_stage_anim[i].name != 0LL) {
        if (anime == jms_stage_anim[i].name) {
            return &jms_stage_anim[i];
        }
        i++;
    }
    return 0;
}

const char rodata_2356_0x0038BEB0[] = "m3_play.c:3888> assert:(%s)\n";
const char rodata_assertion[] = "0";

/*
@todo: add lots of macros & clean this up!
*/
void PlayerCheckAnimeUpper(void) {
    SubCharacterDisp* scp_d = sh2jms.player; // r16
    AnimeInfo* aip;                          // r17

    if (!u_anime_flg_on(2) && (sh2jms.upper_now != anime_change_check_upper || u_anime_flg_on(0x40))) {
        switch (sh2jms.upper_now) {
            case JMS_ST_U_STAND: {
                aip = (AnimeInfo*) &pjames_anim[1];
                james_anim_set(aip, 1, 8);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            }
            
            case JMS_ST_U_LTURN:
                aip = (AnimeInfo*) &pjames_anim[10];
                james_anim_set(aip, 1, 2);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_RTURN:
                aip = (AnimeInfo*) &pjames_anim[9];
                james_anim_set(aip, 1, 2);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_LROUND:
                aip = (AnimeInfo*) &pjames_anim[3];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_RROUND:
                aip = (AnimeInfo*) &pjames_anim[2];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_WALK: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[4];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_LSWALK: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x19];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_RSWALK: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 0xA;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x18];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_BACK:
                aip = (AnimeInfo*) &pjames_anim[5];
                james_anim_set(aip, 1, 8);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_JUMP:
                aip = (AnimeInfo*) &pjames_anim[0x15];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_RUN1: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 0xA;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[6];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_RUN2: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 0xA;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[7];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_RUN3: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 0xA;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[8];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_LSRUN: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 0xA;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x1B];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_RSRUN: {
                int comp_type;
                if ((sh2jms.upper_prev >= 9) && (sh2jms.upper_prev < 0x11)) {
                    comp_type = 0xA;
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                } else {
                    comp_type = 8;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x1A];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            
            case JMS_ST_U_GUARD:
                aip = (AnimeInfo*) &pjames_anim[23];
                james_anim_set(aip, 1, 2);
                break;
            
            case JMS_ST_U_READY:
                aip = (AnimeInfo*) &pjames_anim[19];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_READYOFF:
                aip = (AnimeInfo*) &pjames_anim[20];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_ALERT: {
                int anime;
                if (sh2jms.weapon == WEAPON_ID(WEAPON_CSAW_CHARA_KIND)) {
                    aip = (AnimeInfo*) &pjames_cs_anim[23];
                } else {
                    aip = (AnimeInfo*) &pjames_anim[18];
                }
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            }
            
            case JMS_ST_U_RELAX:
                aip = (AnimeInfo*) &pjames_anim[shCharacterAnimeGetInfo_(sh2jms.player, 2)->name - 0x64];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            
            case JMS_ST_U_HOLD: {
                int anime;
                int comp_type;
                int anime_on = 1;
                if (sh2jms.upper_prev == 0x1C) {
                    switch (sh2jms.weapon) {
                        case 1:
                            if ((!sh2jms.lock_on) && (!sh2jms.reload)) {
                                comp_type = 4;
                                sh2jms.hold_type = 0;
                                aip = (AnimeInfo*) &pjames_hg_anim[6];
                            } else {
                                if (!sh2jms.reload) {
                                    sh2jms.hold_type = 1;
                                } else {
                                    sh2jms.hold_type = 0;
                                    sh2jms.reload = 0;
                                }
                                anime_on = 0;
                            }
                            break;
                        case 2:
                            if ((sh2jms.hold_chg[0] != 0) && (sh2jms.shotgun_dir != sh2jms.shotgun_prev)) {
                                switch (sh2jms.shotgun_prev) {
                                    case 0:
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x10A;
                                        } else {
                                            anime = 0x108;
                                        }
                                        break;
                                    case 1:
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x105;
                                        } else {
                                            anime = 0x107;
                                        }
                                        break;
                                    case 2:
                                        if (sh2jms.shotgun_dir == 1) {
                                            anime = 0x106;
                                        } else {
                                            anime = 0x109;
                                        }
                                        break;
                                }
                                comp_type = 4;
                                sh2jms.shotgun_prev = sh2jms.shotgun_dir;
                                sh2jms.hold_type = 1;
                                aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                            } else {
                                anime_on = 0;
                            }
                            break;
                        case 3:
                            anime_on = 0;
                            break;
                        case 4:
                            shSdSeStop(0x2B27);
                            sh2jms.csaw_se_vol = 0.0f;
                            comp_type = 4;
                            aip = (AnimeInfo*) &pjames_sp_anim[(sh2jms.hold_loop[0] ? 0x1F9 : 0x1FB) - 0x1F4];
                            break;
                        case 5:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x169;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x16A;
                                    sh2jms.hold_type = 0;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x168;
                                } else {
                                    anime = 0x167;
                                }
                                comp_type = 4;
                            } else if (sh2jms.atk_type == 3) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x16F;
                                } else {
                                    anime = 0x175;
                                }
                                comp_type = 4;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                            break;
                        case 6:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x197;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x198;
                                    sh2jms.hold_type = 0;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x196;
                                } else {
                                    anime = 0x195;
                                }
                                comp_type = 4;
                            } else if (sh2jms.atk_type == 3) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x19D;
                                } else {
                                    anime = 0x1A3;
                                }
                                comp_type = 4;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                            break;
                        case 8:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1C8;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x1C7;
                                    sh2jms.hold_type = 0;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1CA;
                                } else {
                                    anime = 0x1C9;
                                }
                                comp_type = 4;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1C2];
                            break;
                        case 7:
                            shSdSeStop(0x2B25);
                            shSdSeStop(0x2B30);
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x233;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x234;
                                    sh2jms.hold_type = 0;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x230;
                                } else {
                                    anime = 0x22F;
                                }
                                comp_type = 2;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                            break;
                    }
                    if (anime_on != 0) {
                        james_anim_set(aip, 1, comp_type);
                        player_flg_on(&sh2jms.u_anime_st_flg, 2);
                    }
                } else {
                    if (sh2jms.upper_prev == 0x1B) {
                        comp_type = 6;
                    } else {
                        comp_type = 4;
                    }
                    switch (sh2jms.weapon) {
                        case 1:
                            if (u_anime_flg_on(0x40) != 0) {
                                anime = 0xCE;
                                sh2jms.hold_type = 0;
                            } else if (sh2jms.lock_on != 0) {
                                anime = 0xCB;
                                sh2jms.hold_type = 1;
                            } else {
                                anime = 0xC9;
                                sh2jms.hold_type = 0;
                            }
                            aip = (AnimeInfo*) &pjames_hg_anim[anime - 0xC8];
                            break;
                        case 2:
                            if ((sh2jms.hold_chg[0] != 0) && (sh2jms.shotgun_dir != sh2jms.shotgun_prev)) {
                                switch (sh2jms.shotgun_prev) {
                                    case 0:
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x10A;
                                        } else {
                                            anime = 0x108;
                                        }
                                        break;
                                    case 1:
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x105;
                                        } else {
                                            anime = 0x107;
                                        }
                                        break;
                                    case 2:
                                        if (sh2jms.shotgun_dir == 1) {
                                            anime = 0x106;
                                        } else {
                                            anime = 0x109;
                                        }
                                        break;
                                }
                            } else {
                                switch (sh2jms.shotgun_dir) {
                                    case 0:
                                        anime = 0x101;
                                        break;
                                    case 1:
                                        anime = 0xFB;
                                        break;
                                    case 2:
                                        anime = 0xFE;
                                        break;
                                }
                            }
                            sh2jms.shotgun_prev = sh2jms.shotgun_dir;
                            sh2jms.hold_type = 1;
                            aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                            break;
                        case 3:
                            sh2jms.hold_type = 1;
                            aip = (AnimeInfo*) &pjames_rg_anim[1];
                            break;
                        case 4:
                            if (sh2jms.hold_loop[0] != 0) {
                                anime = 0x1F9;
                            } else {
                                anime = 0x1F5;
                                sh2jms.hold_type = 1;
                            }
                            aip = (AnimeInfo*) &pjames_sp_anim[anime - 0x1F4];
                            break;
                        case 5:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x169;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x16A;
                                    sh2jms.hold_type = 0;
                                }
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x168;
                                } else {
                                    anime = 0x167;
                                }
                                comp_type = 4;
                            } else if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                anime = 0x15F;
                                sh2jms.hold_type = 1;
                            } else {
                                anime = 0x161;
                                sh2jms.hold_type = 0;
                            }
                            aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                            break;
                        case 6:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x197;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x198;
                                    sh2jms.hold_type = 0;
                                }
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x196;
                                } else {
                                    anime = 0x195;
                                }
                                comp_type = 4;
                            } else if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                anime = 0x191;
                                sh2jms.hold_type = 1;
                            } else {
                                anime = 0x193;
                                sh2jms.hold_type = 0;
                            }
                            aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                            break;
                        case 8:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1C8;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x1C7;
                                    sh2jms.hold_type = 0;
                                }
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1CA;
                                } else {
                                    anime = 0x1C9;
                                }
                                comp_type = 4;
                            } else if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                anime = 0x1C3;
                                sh2jms.hold_type = 1;
                            } else {
                                anime = 0x1C5;
                                sh2jms.hold_type = 0;
                            }
                            aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1C2];
                            break;
                        case 7:
                            if (sh2jms.hold_chg[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x233;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x234;
                                    sh2jms.hold_type = 0;
                                }
                            } else if (sh2jms.hold_loop[0] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x230;
                                } else {
                                    anime = 0x22F;
                                }
                                comp_type = 2;
                            } else {
                                sh2jms.csaw_se_vol = 0.7f;
                                SeCallPos(0x2B24, sh2jms.csaw_se_vol, &sh2jms.player->pos, 0);
                                if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                    anime = 0x227;
                                    sh2jms.hold_type = 1;
                                } else {
                                    anime = 0x22B;
                                    sh2jms.hold_type = 0;
                                }
                            }
                            aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                            break;
                    }
                    james_anim_set(aip, 1, comp_type);
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                }
                sh2jms.atk_type = 0;
                break;
            }
            
            case JMS_ST_U_RELEASE: {
                int anim;
                int comp_type;

                switch (sh2jms.weapon) {
                    case 1:
                        if ((sh2jms.lock_on != 0) || ((sh2jms.upper_prev == 0x1C) && (!sh2jms.reload))) {
                            anim = 0xCC;
                            sh2jms.reload = 0;
                        } else {
                            anim = 0xCA;
                        }
                        aip = (AnimeInfo*) &pjames_hg_anim[anim - 0xC8];
                        break;
                    case 2:
                        switch (sh2jms.shotgun_dir) {
                            case 0:
                                anim = 0x102;
                                break;
                            case 1:
                                anim = 0xFC;
                                break;
                            case 2:
                                anim = 0xFF;
                                break;
                        }
                        aip = (AnimeInfo*) &pjames_sg_anim[anim - 0xFA];
                        break;
                    case 3:
                        anim = 0x12E;
                        aip = (AnimeInfo*) &pjames_rg_anim[2];
                        break;
                    case 4:
                        shSdSeStop(0x2B27);
                        sh2jms.csaw_se_vol = 0.0f;
                        anim = 0x1F6;
                        aip = (AnimeInfo*) &pjames_sp_anim[2];
                        break;
                    case 5:
                        if (sh2jms.hold_type == 0) {
                            anim = 0x162;
                        } else {
                            anim = 0x160;
                        }
                        aip = (AnimeInfo*) &pjames_ka_anim[anim - 0x15E];
                        break;
                    case 6:
                        if (sh2jms.hold_type == 0) {
                            anim = 0x194;
                        } else {
                            anim = 0x192;
                        }
                        aip = (AnimeInfo*) &pjames_pi_anim[anim - 0x190];
                        break;
                    case 8:
                        if (sh2jms.hold_type == 0) {
                            anim = 0x1C6;
                        } else {
                            anim = 0x1C4;
                        }
                        aip = (AnimeInfo*) &pjames_na_anim[anim - 0x1C2];
                        break;
                    case 7:
                        shSdSeStop(0x2B25);
                        shSdSeStop(0x2B30);
                        if (sh2jms.hold_type == 0) {
                            anim = 0x22E;
                        } else {
                            anim = 0x22A;
                        }
                        aip = (AnimeInfo*) &pjames_cs_anim[anim - 0x226];
                        break;
                }

                sh2jms.hold_type = -1;
                sh2jms.atk_type = 0;
                sh2jms.atk_reserve[1] = 0;

                if (sh2jms.weapon != 7) {
                    if (anim < scp_d->anime2.anim_a->name) {
                        comp_type = 4;
                    } else {
                        comp_type = 6;
                    }
                } else {
                    comp_type = 4;
                }
                james_anim_set(aip, 1, comp_type);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            }

            case JMS_ST_U_ATTACK: {
                int comp_type = 2;
                int anime;
                switch (sh2jms.weapon) {
                    case 1:
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            if (sh2jms.hold_type != 0) {
                                anime = 0xD2;
                            } else {
                                anime = 0xD1;
                            }
                            sh2jms.reload = 1;
                            sh2jms.hold_type = 0;
                        } else if ((sh2jms.hold_type == 1) || (u_anime_flg_on(0x40) != 0)) {
                            anime = 0xCF;
                        } else {
                            anime = 0xD0;
                        }
                        aip = (AnimeInfo*) &pjames_hg_anim[anime - 0xC8];
                        break;
                    case 2:
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            anime = 0x104;
                        } else {
                            switch (sh2jms.shotgun_dir) {
                                case 0:
                                    anime = 0x103;
                                    break;
                                case 1:
                                    anime = 0xFD;
                                    break;
                                case 2:
                                    anime = 0x100;
                                    break;
                            }
                        }
                        aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                        break;
                    case 3: {
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            anime = 0x130;
                        } else {
                            anime = 0x12F;
                        }
                        aip = (AnimeInfo*) &pjames_rg_anim[anime - 0x12C];
                        break;
                    }
                    case 4:
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            if (sh2jms.upper_prev == 0x1C) {
                                anime = 0x1FF;
                            } else {
                                anime = 0x1FE;
                            }
                        } else if (sh2jms.atk_count != 0) {
                            anime = 0x1FD;
                        } else {
                            anime = 0x1FC;
                        }
                        aip = (AnimeInfo*) &pjames_sp_anim[anime - 0x1F4];
                        break;
                    case 5:
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x16D;
                                    } else {
                                        anime = 0x16B;
                                    }
                                    break;
                                case 4:
                                    anime = 0x177;
                                    break;
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x173;
                                    } else {
                                        anime = 0x171;
                                    }
                                    break;
                                case 4:
                                    anime = 0x17B;
                                    break;
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            switch (sh2jms.atk_type) {
                                case 3:
                                    if ((scp_d->anime2.anim_a->name != 0x171) && (scp_d->anime2.anim_a->name != 0x16B)) {
                                        int unknown = 0; // ?
                                    } else {
                                        scp_d->anime2.total_count = (scp_d->anime2.total_count - 0x4000);
                                    }
                                    if (sh2jms.hold_type != 0) {
                                        anime = 0x16E;
                                    } else {
                                        anime = 0x174;
                                    }
                                    break;
                                case 4:
                                    anime++;
                                    break;
                            }
                        }
                        aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                        break;
                    case 6:
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x19B;
                                    } else {
                                        anime = 0x199;
                                    }
                                    break;
                                case 4:
                                    anime = 0x1A5;
                                    break;
                                case 5:
                                    anime = 0x1AD;
                                    break;
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x1A1;
                                    } else {
                                        anime = 0x19F;
                                    }
                                    break;
                                case 4:
                                    anime = 0x1A9;
                                    break;
                                case 5:
                                    anime = 0x1AF;
                                    break;
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            switch (sh2jms.atk_type) {
                                case 3:
                                    anime = scp_d->anime2.anim_a->name;
                                    if ((anime != 0x19F) && (anime != 0x199)) {
                                        int unknown = 0;
                                    } else {
                                        scp_d->anime2.total_count = (scp_d->anime2.total_count - 0x6000);
                                    }
                                    if (sh2jms.hold_type != 0) {
                                        anime = 0x19C;
                                    } else {
                                        anime = 0x1A2;
                                    }
                                    break;
                                case 4:
                                case 5:
                                    anime++;
                                    break;
                            }
                        }
                        aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                        break;
                    case 8:
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    anime = 0x1CB;
                                    break;
                                case 4:
                                    anime = 0x1CF;
                                    break;
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    anime = 0x1CD;
                                    break;
                                case 4:
                                    anime = 0x1D1;
                                    break;
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            anime++;
                        }
                        aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1c2];
                        break;
                    case 7:
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    anime = 0x235;
                                    break;
                                case 5:
                                    anime = 0x239;
                                    break;
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3:
                                    anime = 0x237;
                                    break;
                                case 5:
                                    anime = 0x23B;
                                    break;
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            anime++;
                        } else {
                            SeCallPos(0x2B25, sh2jms.csaw_se_vol, &sh2jms.player->pos, 0);
                        }
                        aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                        break;
                }
                sh2jms.strike_splash_flg = 0;
                james_anim_set(aip, 1, comp_type);
                break;
            }
            case JMS_ST_U_TIRED: {
                int comp_type;
                int anime;
                if (anime_change_check_upper == sh2jms.lower_now) {
                    comp_type = 0xA;
                    anime = 0x71;
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                } else {
                    comp_type = 4;
                    if (sh2jms.tired >= (((sh2jms.tired_max * 2) / 3))) {
                        anime = 0x72;
                    } else {
                        anime = 0x71;
                    }
                    player_flg_on(&sh2jms.u_anime_st_flg, 4);
                }
                aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                james_anim_set(aip, 1, comp_type);
                break;
            }
            case JMS_ST_U_KICK: {
                int anime;
                int comp_type;
                if (sh2jms.atk_type == 7) {
                    anime = 0x85;
                } else {
                    anime = 0x84;
                }
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                james_anim_set(aip, 1, 4);
                break;
                case JMS_ST_U_WALL_F:
                    switch (sh2jms.lower_prev) {
                        case 12:
                        case 13:
                        case 14:
                            anime = 0x80;

                            break;
                        case 16:
                            anime = 0x81;
                            break;
                        case 15:
                            anime = 0x82;
                            break;
                        default:
                            // @todo: un-comment when all rodata migrated
                            // mwcc won't deduplicate the strings here for some reason
                            if (!0) {
                                printf(rodata_2356_0x0038BEB0, rodata_assertion);
                                do { } while (1);
                            }
                            /* ASSERT_ON_LINE(0, 3888); */
                    }
                    player_flg_on(&sh2jms.u_anime_st_flg, 2);
                    aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                    james_anim_set(aip, 1, 4);
                    break;
            }
            case JMS_ST_U_FALL:
                aip = (AnimeInfo*) &pjames_anim[sh2jms.fall_type + 0xB];
                james_anim_set(aip, 1, 4);
                player_flg_on(&sh2jms.u_anime_st_flg, 2);
                break;
            case JMS_ST_U_DAMAGE: {
                int anime;
                switch (sh2jms.hug_status) {
                    case 0:
                    case 1:
                        anime = sh2jms.damage_no;
                        break;
                    case 2:
                        switch (sh2jms.player->battle.id) {
                            case 0x2F:
                            case 0x30:
                                anime = 0x4E3E;
                                break;
                            case 0x36:
                            case 0x37:
                                anime = 0x4E47;
                                break;
                            case 0x39:
                            case 0x3A:
                                if (sh2jms.hug_dir != 0) {
                                    anime = 0x4E4F;
                                } else {
                                    anime = 0x4E4B;
                                }
                                break;
                            case 0x3B:
                            case 0x3C:
                                anime = 0x4E56;
                                break;
                            case 0x3E:
                            case 0x3F:
                                anime = shCharacterAnimeGetInfo_(sh2jms.player, 2)->name;
                                break;
                        }
                        break;
                    case 3:
                    case 4:
                        switch (sh2jms.player->battle.id) {
                            case 0x30:
                            case 0x2F:
                                anime = (short)((sh2jms.dead != 0) ? 0x4E3F : 0x4E40);
                                break;
                            case 0x37:
                            case 0x36:
                                anime = (short)(sh2jms.dead != 0 ? 0x4E48 : 0x4E49);
                                break;
                            case 0x3A:
                            case 0x39:
                                if (sh2jms.dead != 0) {
                                    if (sh2jms.hug_dir != 0) {
                                        anime = 0x4E51;
                                    } else {
                                        anime = 0x4E4D;
                                    }
                                } else if (sh2jms.hug_dir != 0) {
                                    anime = 0x4E50;
                                } else {
                                    anime = 0x4E4C;
                                }
                                break;
                            case 0x3C:
                            case 0x3B:
                                anime = (short)(sh2jms.dead ? 0x4E57 : 0x4E59);
                                break;
                            case 0x3E:
                            case 0x3F:
                                anime = (short)(sh2jms.dead ? 0x4E27 : 0x4E53);
                                break;
                        }
                        break;
                }
                sh2jms.damage_no = anime;
                aip = PlayerGetStageAnime(anime);
                ASSERT_ON_LINE(aip, 3989);
                james_anim_set(aip, 1, 4);
                break;
            }
            case JMS_ST_U_EVENT: {
                int anime;
                int comp_type;
                if (sh2jms.event_move_mode != 0) {
                    switch (sh2jms.event_status_now) {
                        case 0:
                            anime = 0x65;
                            comp_type = 4;
                            break;
                        case 1:
                            anime = 0x68;
                            comp_type = (s_char)((sh2jms.event_status_prev == 2) ? 10 : 4);
                            break;
                        case 2:
                            anime = 0x6B;
                            comp_type = (s_char)((sh2jms.event_status_prev == 1) ? 10 : 4);
                            break;
                    }
                    if (comp_type == 4) {
                        player_flg_on(&sh2jms.u_anime_st_flg, 2);
                    } else {
                        player_flg_on(&sh2jms.u_anime_st_flg, 4);
                    }
                    aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                } else {
                    anime = (u_long)sh2jms.event_anime & 0x7FFFFFFF;

                    if (sh2jms.event_anime & 0x80000000) {
                        comp_type = 2;
                    } else {
                        player_flg_on(&sh2jms.u_anime_st_flg, 2);
                        comp_type = 4;
                    }
                    if (anime == 0x65) {
                        aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                    } else {
                        aip = PlayerGetStageAnime(anime);
                        ASSERT_ON_LINE(aip, 4038);
                    }
                }
                james_anim_set(aip, 1, comp_type);
                break;
            }
        }
        anime_change_check_upper = sh2jms.upper_now;
        player_flg_off(&sh2jms.u_anime_st_flg, 0x40);
    }
    if (scp_d->anime2.comp_type < 3 || 8 < scp_d->anime2.comp_type) {
        player_flg_off(&sh2jms.u_anime_st_flg, 2);
    }
    if (scp_d->anime2.comp_type < 9) {
        player_flg_off(&sh2jms.u_anime_st_flg, 4);
    }
    if (scp_d->anime2.comp_type == -1) {
        if (!(sh2jms.anime_pause & 8)) {
            sh2jms.anime_pause |= 2;
        }
    } else {
        sh2jms.anime_pause &= 5;
    }
    sh2jms.hold_chg[0] = 0;
    sh2jms.hold_loop[0] = 0;
}

void PlayerCheckAnimeLower(void) {
    SubCharacterDisp* scp_d = sh2jms.player; // r16
    AnimeInfo* aip;                          // r17

    if ((l_anime_flg_on(2) == 0) && ((sh2jms.lower_now != anime_change_check_lower) || (l_anime_flg_on(0x40) != 0))) {
        switch (sh2jms.lower_now) {
            case JMS_ST_L_STAND: {
                aip = (AnimeInfo*) &pjames_anim[1];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_LTURN: {
                aip = (AnimeInfo*) &pjames_anim[10];
                james_anim_set(aip, 2, 2);
                break;
            }
            case JMS_ST_L_RTURN: {
                aip = (AnimeInfo*) &pjames_anim[9];
                james_anim_set(aip, 2, 2);
                break;
            }
            case JMS_ST_L_LROUND: {
                aip = (AnimeInfo*) &pjames_anim[3];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_RROUND: {
                aip = (AnimeInfo*) &pjames_anim[2];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_WALK: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[4];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_LSWALK: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x19];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_RSWALK: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x18];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_BACK: {
                aip = (AnimeInfo*) &pjames_anim[5];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_JUMP: {
                aip = (AnimeInfo*) &pjames_anim[0x15];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_RUN1: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[6];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_RUN2: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[7];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_RUN3: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[8];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_LSRUN: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x1B];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_RSRUN: {
                int comp_type;
                if ((sh2jms.lower_prev >= 9) && (sh2jms.lower_prev < 0x11)) {
                    comp_type = 10;
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                } else {
                    comp_type = 4;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                }
                aip = (AnimeInfo*) &pjames_anim[0x1A];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_GUARD: {
                aip = (AnimeInfo*) &pjames_anim[0x17];
                james_anim_set(aip, 2, 2);
                break;
            }
            case JMS_ST_L_READY: {
                aip = (AnimeInfo*) &pjames_anim[0x13];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_READYOFF: {
                aip = (AnimeInfo*) &pjames_anim[0x14];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_ALERT: {
                if (sh2jms.weapon == WEAPON_ID(WEAPON_CSAW_CHARA_KIND)) {
                    aip = (AnimeInfo*) &pjames_cs_anim[0x17];
                } else {
                    aip = (AnimeInfo*) &pjames_anim[0x12];
                }
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_RELAX: {
                int anime = (shRandI() % 3) + 0x73;
                aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_HOLD: {
                int anime;
                int comp_type;
                int anime_on = 1;
                if (sh2jms.lower_prev == 0x1C) {
                    switch (sh2jms.weapon) {
                        case 1: {
                            if ((!sh2jms.lock_on) && (!sh2jms.reload)) {
                                comp_type = 4;
                                aip = (AnimeInfo*) &pjames_hg_anim[6];
                            } else {
                                anime_on = 0;
                            }
                            break;
                        }
                        case 2: {
                            if ((sh2jms.hold_chg[1] != 0) && (sh2jms.shotgun_dir != sh2jms.shotgun_prev)) {
                                switch (sh2jms.shotgun_prev) {
                                    case 0: {
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x10A;
                                        } else {
                                            anime = 0x108;
                                        }
                                        break;
                                    }
                                    case 1: {
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x105;
                                        } else {
                                            anime = 0x107;
                                        }
                                        break;
                                    }
                                    case 2: {
                                        if (sh2jms.shotgun_dir == 1) {
                                            anime = 0x106;
                                        } else {
                                            anime = 0x109;
                                        }
                                        break;
                                    }
                                }
                                comp_type = 4;
                                sh2jms.hold_type = 1;
                                aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                            } else {
                                anime_on = 0;
                            }
                            break;
                        }
                        case 3: {
                            anime_on = 0;
                            break;
                        }
                        case 4: {
                            comp_type = 4;
                            if (sh2jms.hold_loop[1]) {
                                anime = 0x1F9;
                            } else {
                                anime = 0x1FB;
                            }
                            aip = (AnimeInfo*) &pjames_sp_anim[anime - 0x1F4];
                            break;
                        }
                        case 5: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x169;
                                } else {
                                    anime = 0x16A;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x168;
                                } else {
                                    anime = 0x167;
                                }
                                comp_type = 4;
                            } else if (sh2jms.atk_type == 3) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x16F;
                                } else {
                                    anime = 0x175;
                                }
                                comp_type = 4;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                            break;
                        }
                        case 6: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x197;
                                } else {
                                    anime = 0x198;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x196;
                                } else {
                                    anime = 0x195;
                                }
                                comp_type = 4;
                            } else if (sh2jms.atk_type == 3) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x19D;
                                } else {
                                    anime = 0x1A3;
                                }
                                comp_type = 4;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                            break;
                        }
                        case 8: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1C8;
                                } else {
                                    anime = 0x1C7;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1CA;
                                } else {
                                    anime = 0x1C9;
                                }
                                comp_type = 4;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1C2];
                            break;
                        }
                        case 7: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x233;
                                } else {
                                    anime = 0x234;
                                }
                                comp_type = 4;
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x230;
                                } else {
                                    anime = 0x22F;
                                }
                                comp_type = 2;
                            } else {
                                anime = 0;
                                anime_on = 0;
                            }
                            aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                            break;
                        }
                    }
                    if (anime_on != 0) {
                        james_anim_set(aip, 2, comp_type);
                        player_flg_on(&sh2jms.l_anime_st_flg, 2);
                    }
                    break;
                } else {
                    if (sh2jms.lower_prev == 0x1B) {
                        comp_type = 6;
                    } else {
                        comp_type = 4;
                    }
                    switch ((u_char)sh2jms.weapon) {
                        case 1:
                            if (l_anime_flg_on(0x40) != 0) {
                                anime = 0xCE;
                            } else if ((sh2jms.lock_on != 0) || (sh2jms.hold_type == 1)) {
                                anime = 0xCB;
                            } else {
                                anime = 0xC9;
                            }
                            aip = (AnimeInfo*) &pjames_hg_anim[anime - 0xC8];
                            break;

                        case 2:
                            if ((sh2jms.hold_chg[1] != 0) && (sh2jms.shotgun_dir != sh2jms.shotgun_prev)) {
                                switch (sh2jms.shotgun_prev) {
                                    case 0: {
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x10a;
                                        } else {
                                            anime = 0x108;
                                        }
                                        break;
                                    }
                                    case 1: {
                                        if (sh2jms.shotgun_dir == 2) {
                                            anime = 0x105;
                                        } else {
                                            anime = 0x107;
                                        }
                                        break;
                                    }
                                    case 2: {
                                        if (sh2jms.shotgun_dir == 1) {
                                            anime = 0x106;
                                        } else {
                                            anime = 0x109;
                                        }
                                        break;
                                    }
                                }
                            } else {
                                switch (sh2jms.shotgun_dir) {
                                    case 0: {
                                        anime = 0x101;
                                        break;
                                    }
                                    case 1: {
                                        anime = 0xFB;
                                        break;
                                    }
                                    case 2: {
                                        anime = 0xFE;
                                        break;
                                    }
                                }
                            }
                            aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                            break;

                        case 3: {
                            aip = (AnimeInfo*) &pjames_rg_anim[1];
                            break;
                        }
                        case 4: {
                            if (sh2jms.hold_loop[1]) {
                                anime = 0x1F9;
                            } else {
                                anime = 0x1F5;
                            }
                            aip = (AnimeInfo*) &pjames_sp_anim[anime - 0x1F4];
                            break;
                        }
                        case 5: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x169;
                                } else {
                                    anime = 0x16A;
                                }
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x168;
                                } else {
                                    anime = 0x167;
                                }
                                comp_type = 4;
                            } else {
                                anime = shCharacterAnimeGetInfo_(sh2jms.player, 1)->name;
                                if ((anime == 0x161) || (anime == 0x168)) {
                                    anime = 0x161;
                                } else {
                                    if ((anime == 0x15F) || (anime == 0x167)) {
                                        anime = 0x15F;
                                    } else if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                        anime = 0x15F;
                                    } else {
                                        anime = 0x161;
                                    }
                                }
                            }
                            aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                            break;
                        }
                        case 6: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x197;
                                } else {
                                    anime = 0x198;
                                }
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x196;
                                } else {
                                    anime = 0x195;
                                }
                                comp_type = 2;
                            } else {
                                anime = shCharacterAnimeGetInfo_(sh2jms.player, 1)->name;
                                if ((anime == 0x193) || (anime == 0x196)) {
                                    anime = 0x193;
                                } else {
                                    if ((anime == 0x191) || (anime == 0x195)) {
                                        anime = 0x191;
                                    } else if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                        anime = 0x191;
                                    } else {
                                        anime = 0x193;
                                    }
                                }
                            }
                            aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                            break;
                        }
                        case 8: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1C8;
                                } else {
                                    anime = 0x1C7;
                                }
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x1CA;
                                } else {
                                    anime = 0x1C9;
                                }
                                comp_type = 4;
                            } else {
                                anime = shCharacterAnimeGetInfo_(sh2jms.player, 1)->name;
                                if ((anime == 0x1C5) || (anime == 0x1CA)) {
                                    anime = 0x1C5;
                                } else {
                                    if ((anime == 0x1C3) || (anime == 0x1C9)) {
                                        anime = 0x1C3;
                                    } else if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                        anime = 0x1C3;
                                    } else {
                                        anime = 0x1C5;
                                    }
                                }
                            }
                            aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1C2];
                            break;
                        }
                        case 7: {
                            if (sh2jms.hold_chg[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x233;
                                } else {
                                    anime = 0x234;
                                }
                            } else if (sh2jms.hold_loop[1] != 0) {
                                if (sh2jms.hold_type == 0) {
                                    anime = 0x230;
                                } else {
                                    anime = 0x22F;
                                }
                                comp_type = 2;
                            } else {
                                int name = shCharacterAnimeGetInfo_(sh2jms.player, 1)->name;
                                anime = 0x22b;
                                switch (name) {
                                    case 0x22b:
                                        if (sh2jms.hold_type == -1) {
                                            anime = 0x22B;
                                        } else {
                                            anime = 0x22D;
                                        }
                                        break;

                                    case 0x230: {
                                        anime = 0x22D;
                                        break;
                                    }
                                    case 0x227: {
                                        if (sh2jms.hold_type == -1) {
                                            anime = 0x227;
                                        } else {
                                            anime = 0x229;
                                        }
                                        break;
                                    }

                                    case 0x22F:
                                        anime = 0x229;
                                        break;

                                    default:

                                        if ((sh2jms.r_side.kind == 1) && (sh2jms.l_side.kind != 1)) {
                                            if (sh2jms.hold_type == -1) {
                                                anime = 0x227;
                                            } else {
                                                anime = 0x229;
                                            }
                                            break;
                                        } else if (sh2jms.hold_type == -1) {
                                            anime = 0x22B;

                                        } else {
                                            anime = 0x22d;
                                        }

                                        break;
                                }
                            }
                            aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                            break;
                        }

                        break;
                    }

                    james_anim_set(aip, 2, comp_type);
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                    break;
                }
            }
            case JMS_ST_L_RELEASE: {
                int anime;
                int comp_type;
                switch (sh2jms.weapon) {
                    case 1: {
                        if ((sh2jms.lock_on != 0) || ((sh2jms.lower_prev == 0x1C) && (!sh2jms.reload))) {
                            anime = 0xCC;
                        } else {
                            anime = 0xCA;
                        }
                        aip = (AnimeInfo*) &pjames_hg_anim[anime - 0xC8];
                        break;
                    }
                    case 2: {
                        switch (sh2jms.shotgun_dir) {
                            case 0: {
                                anime = 0x102;
                                break;
                            }
                            case 1: {
                                anime = 0xFC;
                                break;
                            }
                            case 2: {
                                anime = 0xFF;
                                break;
                            }
                        }
                        aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                        break;
                    }
                    case 3: {
                        anime = 0x12E;
                        aip = (AnimeInfo*) &pjames_rg_anim[2];
                        break;
                    }
                    case 4: {
                        anime = 0x1F6;
                        aip = (AnimeInfo*) &pjames_sp_anim[2];
                        break;
                    }
                    case 5: {
                        if (sh2jms.hold_type == 0) {
                            anime = 0x162;
                        } else {
                            anime = 0x160;
                        }
                        aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                        break;
                    }
                    case 6: {
                        if (sh2jms.hold_type == 0) {
                            anime = 0x194;
                        } else {
                            anime = 0x192;
                        }
                        aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                        break;
                    }
                    case 8: {
                        if (sh2jms.hold_type == 0) {
                            anime = 0x1C6;
                        } else {
                            anime = 0x1C4;
                        }
                        aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1C2];
                        break;
                    }
                    case 7: {
                        if (sh2jms.hold_type == 0) {
                            anime = 0x22E;
                        } else {
                            anime = 0x22A;
                        }
                        aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                        break;
                    }
                }
                if (sh2jms.weapon != 7) {
                    if (anime < scp_d->anime.anim_a->name) {
                        comp_type = 4;
                    } else {
                        comp_type = 6;
                    }
                } else {
                    comp_type = 4;
                }
                james_anim_set(aip, 2, comp_type);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_ATTACK: {
                int anime;
                int comp_type = 2;
                switch (sh2jms.weapon) {
                    case 1: {
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            if (sh2jms.hold_type != 0) {
                                anime = 0xD2;
                            } else {
                                anime = 0xD1;
                            }
                        } else if ((sh2jms.hold_type == 1) || (l_anime_flg_on(0x40) != 0)) {
                            anime = 0xCF;
                        } else {
                            anime = 0xD0;
                        }
                        aip = (AnimeInfo*) &pjames_hg_anim[anime - 0xC8];
                        break;
                    }
                    case 2: {
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            anime = 0x104;
                        } else {
                            switch (sh2jms.shotgun_dir) {
                                case 0: {
                                    anime = 0x103;
                                    break;
                                }
                                case 1: {
                                    anime = 0xFD;
                                    break;
                                }
                                case 2: {
                                    anime = 0x100;
                                    break;
                                }
                            }
                        }
                        aip = (AnimeInfo*) &pjames_sg_anim[anime - 0xFA];
                        break;
                    }
                    case 3: {
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            anime = 0x130;
                        } else {
                            anime = 0x12F;
                        }
                        aip = (AnimeInfo*) &pjames_rg_anim[anime - 0x12C];
                        break;
                    }
                    case 4: {
                        if ((sh2jms.shoot_val == 0) && (sh2jms.reload_val != 0)) {
                            if (sh2jms.lower_prev == 0x1C) {
                                anime = 0x1FF;
                            } else {
                                anime = 0x1FE;
                            }
                        } else if (sh2jms.atk_count != 0) {
                            anime = 0x1FD;
                        } else {
                            anime = 0x1FC;
                        }
                        aip = (AnimeInfo*) &pjames_sp_anim[anime - 0x1F4];
                        break;
                    }
                    case 5: {
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x16D;
                                    } else {
                                        anime = 0x16B;
                                    }
                                    break;
                                }
                                case 4: {
                                    anime = 0x177;
                                    break;
                                }
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x173;
                                    } else {
                                        anime = 0x171;
                                    }
                                    break;
                                }
                                case 4: {
                                    anime = 0x17B;
                                    break;
                                }
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    if ((scp_d->anime.anim_a->name != 0x171) && (scp_d->anime.anim_a->name != 0x16B)) {
                                        int unknown = 0;
                                    } else {
                                        scp_d->anime.total_count -= 0x4000;
                                    }
                                    if (sh2jms.hold_type != 0) {
                                        anime = 0x16E;
                                    } else {
                                        anime = 0x174;
                                    }
                                    break;
                                }
                                case 4: {
                                    anime++;
                                    break;
                                }
                            }
                        }
                        aip = (AnimeInfo*) &pjames_ka_anim[anime - 0x15E];
                        break;
                    }
                    case 6: {
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x19B;
                                    } else {
                                        anime = 0x199;
                                    }
                                    break;
                                }
                                case 4: {
                                    anime = 0x1A5;
                                    break;
                                }
                                case 5: {
                                    anime = 0x1AD;
                                    break;
                                }
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    if (sh2jms.atk_count != 0) {
                                        anime = 0x1A1;
                                    } else {
                                        anime = 0x19F;
                                    }
                                    break;
                                }
                                case 4: {
                                    anime = 0x1A9;
                                    break;
                                }
                                case 5: {
                                    anime = 0x1AF;
                                    break;
                                }
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    if ((scp_d->anime.anim_a->name != 0x19F) && (scp_d->anime.anim_a->name != 0x199)) {
                                        int unknown = 0;
                                    } else {
                                        scp_d->anime.total_count -= 0x6000;
                                    }
                                    if (sh2jms.hold_type != 0) {
                                        anime = 0x19C;
                                    } else {
                                        anime = 0x1A2;
                                    }
                                    break;
                                }
                                case 4: {
                                }
                                case 5: {
                                    anime++;
                                    break;
                                }
                            }
                        }
                        aip = (AnimeInfo*) &pjames_pi_anim[anime - 0x190];
                        break;
                    }
                    case 8: {
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    anime = 0x1CB;
                                    break;
                                }
                                case 4: {
                                    anime = 0x1CF;
                                    break;
                                }
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    anime = 0x1CD;
                                    break;
                                }
                                case 4: {
                                    anime = 0x1D1;
                                    break;
                                }
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            anime++;
                        }
                        aip = (AnimeInfo*) &pjames_na_anim[anime - 0x1C2];
                        break;
                    }
                    case 7: {
                        if (sh2jms.hold_type != 0) {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    anime = 0x235;
                                    break;
                                }
                                case 5: {
                                    anime = 0x239;
                                    break;
                                }
                            }
                        } else {
                            switch (sh2jms.atk_type) {
                                case 3: {
                                    anime = 0x237;
                                    break;
                                }
                                case 5: {
                                    anime = 0x23B;
                                    break;
                                }
                            }
                        }
                        if (sh2jms.player->battle.atk_result != 0) {
                            comp_type = 6;
                            anime++;
                        }
                        aip = (AnimeInfo*) &pjames_cs_anim[anime - 0x226];
                        break;
                    }
                }
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_TIRED: {
                int anime;
                int comp_type;
                if (anime_change_check_lower == sh2jms.lower_now) {
                    comp_type = 10;
                    anime = 0x71;
                    player_flg_on(&sh2jms.l_anime_st_flg, 2);
                } else {
                    comp_type = 4;
                    if (sh2jms.tired >= (((sh2jms.tired_max * 2) / 3))) {
                        anime = 0x72;
                    } else {
                        anime = 0x71;
                    }
                    player_flg_on(&sh2jms.l_anime_st_flg, 4);
                }
                aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                james_anim_set(aip, 2, comp_type);
                break;
            }
            case JMS_ST_L_KICK: {
                int anime;
                if (sh2jms.atk_type == 7) {
                    anime = 0x85;
                } else {
                    anime = 0x84;
                }
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                james_anim_set(aip, 2, 4);
                break;
            }
            case JMS_ST_L_WALL_F: {
                int anime;
                switch (sh2jms.lower_prev) {
                    case 12:
                    case 13:
                    case 14: {
                        anime = 0x80;
                        break;
                    }
                    case 16: {
                        anime = 0x81;
                        break;
                    }
                    case 15: {
                        anime = 0x82;
                        break;
                    default:
                        // @todo: un-comment when all rodata migrated
                        // mwcc won't deduplicate the strings here for some reason
                        if (!0) {
                            printf("m3_play.c:5241> assert:(%s)\n", rodata_assertion);
                            do { } while (1);
                        }
                        // ASSERT_ON_LINE(0, 5241);
                    }
                }
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                james_anim_set(aip, 2, 4);
                break;
            }
            case JMS_ST_L_FALL: {
                aip = (AnimeInfo*) &pjames_anim[sh2jms.fall_type + 0xB];
                james_anim_set(aip, 2, 4);
                player_flg_on(&sh2jms.l_anime_st_flg, 2);
                break;
            }
            case JMS_ST_L_DAMAGE: {
                int anime;
                switch (sh2jms.hug_status) {
                    case 0:
                    case 1:
                        anime = sh2jms.damage_no;
                        break;
                    case 2:
                        switch (sh2jms.player->battle.id) {
                            case 0x2F:
                            case 0x30:
                                anime = 0x4E3E;
                                break;
                            case 0x36:
                            case 0x37:
                                anime = 0x4E47;
                                break;
                            case 0x39:
                            case 0x3A:
                                if (sh2jms.hug_dir != 0) {
                                    anime = 0x4E4F;
                                } else {
                                    anime = 0x4E4B;
                                }
                                break;
                            case 0x3B:
                            case 0x3C:
                                anime = 0x4E56;
                                break;
                            case 0x3E:
                            case 0x3F:
                                anime = ((short)((!(shRandI() & 1) ? 0x4E55 : 0x4E54)));
                                break;
                        }
                        break;
                    case 3:
                    case 4:
                        switch (sh2jms.player->battle.id) {
                            case 0x30:
                            case 0x2F:
                                anime = (short)((sh2jms.dead != 0) ? 0x4E3F : 0x4E40);
                                break;
                            case 0x37:
                            case 0x36:
                                anime = (short)(sh2jms.dead != 0 ? 0x4E48 : 0x4E49);
                                break;
                            case 0x3A:
                            case 0x39:
                                if (sh2jms.dead != 0) {
                                    if (sh2jms.hug_dir != 0) {
                                        anime = 0x4E51;
                                    } else {
                                        anime = 0x4E4D;
                                    }
                                } else if (sh2jms.hug_dir != 0) {
                                    anime = 0x4E50;
                                } else {
                                    anime = 0x4E4C;
                                }
                                break;
                            case 0x3C:
                            case 0x3B:
                                anime = (short)(sh2jms.dead ? 0x4E57 : 0x4E59);
                                ;
                                break;
                            case 0x3E:
                            case 0x3F:
                                anime = (short)(sh2jms.dead ? 0x4E27 : 0x4E53);
                                break;
                        }
                        break;
                }
                aip = PlayerGetStageAnime(anime);
                ASSERT_ON_LINE(aip, 5341);
                james_anim_set(aip, 2, 2);
                break;
            }
            case JMS_ST_L_EVENT: {
                int anime;
                int comp_type;
                if (sh2jms.event_move_mode != 0) {
                    switch (sh2jms.event_status_now) {
                        case 0: {
                            anime = 0x65;
                            comp_type = 4;
                            break;
                        }
                        case 1: {
                            anime = 0x68;
                            if (sh2jms.event_status_prev == 2) {
                                comp_type = 10;
                            } else {
                                comp_type = 4;
                            }
                            comp_type = (s_char)comp_type;
                            break;
                        }
                        case 2: {
                            anime = 0x6B;
                            if (sh2jms.event_status_prev == 1) {
                                comp_type = 10;
                            } else {
                                comp_type = 4;
                            }
                            comp_type = (s_char)comp_type;
                            break;
                        }
                    }
                    if (comp_type == 4) {
                        player_flg_on(&sh2jms.l_anime_st_flg, 2);
                    } else {
                        player_flg_on(&sh2jms.l_anime_st_flg, 4);
                    }
                    aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                    sh2jms.event_anime = anime;
                } else {
                    anime = (u_long)sh2jms.event_anime & 0x7FFFFFFF;

                    if (sh2jms.event_anime & 0x80000000) {
                        comp_type = 2;
                    } else {
                        comp_type = 4;
                        player_flg_on(&sh2jms.l_anime_st_flg, 2);
                    }
                    if (anime == 0x65) {
                        aip = (AnimeInfo*) &pjames_anim[anime - 0x64];
                    } else {
                        aip = PlayerGetStageAnime(anime);
                        ASSERT_ON_LINE(aip, 5390);
                    }
                }
                james_anim_set(aip, 2, comp_type);
                break;
            }
        }
        anime_change_check_lower = sh2jms.lower_now;
        player_flg_off(&sh2jms.l_anime_st_flg, 0x40);
    }
    if (scp_d->anime.comp_type < 3 || 6 < scp_d->anime.comp_type) {
        player_flg_off(&sh2jms.l_anime_st_flg, 2);
    }
    if (scp_d->anime.comp_type < 9) {
        player_flg_off(&sh2jms.l_anime_st_flg, 4);
    }
    if (scp_d->anime.comp_type == -1) {
        if (!(sh2jms.anime_pause & 4)) {
            sh2jms.anime_pause |= 1;
        }
    } else {
        sh2jms.anime_pause &= 10;
    }
    sh2jms.hold_chg[1] = 0;
    sh2jms.hold_loop[1] = 0;
}

static void PlayerCheckAnime(void) {
    PlayerCheckAnimeLower();
    PlayerCheckAnimeUpper();
}

#line 5460
void BoatPlayerCheckAnime(void) {
    SubCharacterDisp* scp_d = (SubCharacterDisp*) sh2jms.player; // r16
    AnimeInfo* aip; // r17

    if (sh2bot.anim_change) {
        switch (sh2bot.status_now) {
            case BOAT_ST_BOTH:
                aip = PlayerGetStageAnime(20004);
                break;
            case BOAT_ST_RIGHT:
                aip = PlayerGetStageAnime(20005);
                break;
            case BOAT_ST_LEFT:
                aip = PlayerGetStageAnime(20006);
                break;
        }

        james_anim_set(aip, 2, 10);
        james_anim_set(aip, 1, 10);
        player_flg_on(&sh2jms.l_anime_st_flg, 1 << 2);
        player_flg_on(&sh2jms.u_anime_st_flg, 1 << 2);
        player_flg_off(&sh2jms.l_anime_st_flg, 1 << 6);
        player_flg_off(&sh2jms.u_anime_st_flg, 1 << 6);
    }

    if (scp_d->anime.comp_type < 9) {
        player_flg_on(&sh2jms.l_anime_st_flg, 1 << 2);
        player_flg_on(&sh2jms.u_anime_st_flg, 1 << 2);
        return;
    }

    shCharacterAnimeSpeedAddY_(sh2jms.player, 2, 64);
    shCharacterAnimeSpeedAddY_(sh2jms.player, 1, 64);
}

#line 6476
void PlayerFunction(SubCharacter* this) {
    AnimeInfo* aip; // r2
    sceVu0FVECTOR pos; // r29+0x20
    sceVu0FVECTOR rot; // r29+0x30

    #line 6493
    switch (this->step) {
        #line 6499
        case 0:
            shVectorCopy(pos, &this->pos);
            shVectorCopy(rot, &this->rot);
            
            PlayerCheckInit(this);
            
            
            if (this->status & (1 << 17)) {
                if (this->status & 4) {
                    aip = PlayerGetStageAnime(20004);
                } else {
                    aip = (AnimeInfo*) &pjames_demo_anim[1];
                }
            } else {
                if (this->status & (1 << 2)) {
                    aip = (AnimeInfo*) &pjames_anim[1];
                } else {
                    aip = (AnimeInfo*) &pjames_demo_anim[1];
                }
            }
            james_anim_set_all(aip, 0);
            
            shVectorCopy(&this->pos, pos);
            shVectorCopy(&this->rot, rot);
            shCharacterSetPosAfterDemo(this, (float*) &this->pos, this->rot.y);
            
            sh2jms.dist_pos.y = this->grnd_height = this->pos.y;
            
            
            PlayerCheckSetParameterPhase2(this);
            
            this->step++;
            
            return;
        
        
        
        #line 6537
        case 1:
            if (this->status & (1 << 2)) {
                #line 6543
                if (this->status & (1 << 13)) {
                    
                    sh2jms.tired = 0;
                    sh2jms.running_time = 0.0f;
                    return;
                }

                #line 6556
                PlayerCheckKeyInput();
                
                
                PlayerCheckDamage(this);
                
                
                PlayerCheckSetParameterPhase1(this);
                
                
                
                
                
                
                
                if (shCharacterGetSubCharacter(BOAT_CHARA_KIND, -1) && this->status & (1 << 17)) {
                    #line 6583
                    PlayerCheckModelParts();

                    #line 6597
                    return;
                }

                #line 6603
                switch (playing.control_type) {
                    case 0:
                        // 3d controls
                        PlayerCheckControl3D(this);
                        break;
                    case 1:
                        // 2d controls
                        PlayerCheckControl2D(this);
                        break;
                }
                
                
                
                
                PlayerCheckAnime();
                
                
                PlayerCheckModelParts();
                
                
                
                switch (playing.control_type) {
                    case 0:
                        PlayerUpdatePosition3D(this);
                        break;
                    case 1:
                        PlayerUpdatePosition2D(this);
                        break;
                }

                #line 6639
                SCAddPos(this, &sh2jms.pos);
                
                
                PlayerCheckSetParameterPhase2(this);
                
                
                PlayerCheckEffect();
                
                
                PlayerCheckSound();
                
                
                PlayerCheckDualShock();
            }
        case 2:
            return;
    }

    #line 6674
}

void shGetJamesLightPos(float* pos, float* vec) {
    shVectorCopy(pos, sh2jms.light_pos_revise);
    shVectorCopy(vec, sh2jms.light_vec_revise);
}

void shGetJamesLightPosOriginal(float* pos, float* vec) {
    shVectorCopy(pos, sh2jms.light_pos);
    shVectorCopy(vec, sh2jms.light_vec);
}


#line 6710
void shGetJamesLightPos_Calc_Chest(void) {
    SubCharacter* p; // r16
    shSkelton* top; // r17
    Matrix4 lw_mat; // r29+0x40
    Matrix4 light_mat; // r29+0x80
    Vector4 pos0; // r29+0xC0
    Vector4 pos1; // r29+0xD0
    int i1; // r3

    // if we are currently in a demo, then `shPlayerWork` may not have the character we're looking for
    // check both demo models, or just fallback to the original anyway
    if ((p = sh2jms.player)->status & (1 << SCP_STATUS_BIT_NOW_DEMO_EVENT)) {
        p = shCharacterGetSubCharacter(HHH_JMS_CHARA_KIND, -1);
        if (p == NULL) p = shCharacterGetSubCharacter(HHL_JMS_CHARA_KIND, -1);
        if (p == NULL) p = sh2jms.player;
    }
    
    
    
    if (p != NULL) {
        top = p->sk_top;
        lw_mat.d = p->mat;

        
        for (i1 = 0; i1 < 3; i1++) {
            top = top->next;
        }

        
        light_mat = top->src_m;
        light_mat.d[3][0] = light_mat.d[3][1] = light_mat.d[3][2] = 0.0f;
        light_mat.d[3][3] = 1.0f;
        
        
        
        
        
        #line 6748
        pos0.x = 60.98f;
        pos0.y = -78.37f;
        pos0.z = 94.97f;
        pos0.w = 0.0f;
        
        
        sceVu0ApplyMatrix(&pos0.x, light_mat.d, &pos0.x);
        
        
        pos0.x = pos0.x + top->src_m.d[3][0];
        pos0.y += top->src_m.d[3][1];
        pos0.z += top->src_m.d[3][2];
        pos0.w = top->src_m.d[3][3];
        
        
        sceVu0ApplyMatrix(sh2jms.light_pos, (sceVu0FVECTOR*) &lw_mat, (float*) &pos0);
        
        
        
        
        
        
        pos1.x = -9.0f;
        pos1.y = -34.0f;
        pos1.z = 1117.0f;
        pos1.w = 0.0f;
        
        
        sceVu0ApplyMatrix(&pos1.x, light_mat.d, &pos1.x);
        
        
        pos1.x = pos1.x + top->src_m.d[3][0];
        pos1.y += top->src_m.d[3][1];
        pos1.z += top->src_m.d[3][2];
        pos1.w = 1.0f;
        
        shVectorCopy(sh2jms.light_vec, &pos1);
        
        if (PlayerSearchVIewButtonCheck()) {
            // search button is held
            sh2jms.light_vec_neck[2] = -PlayerGetNeckAngleX();
            sh2jms.light_vec_neck[3] = PlayerGetNeckAngleY();
        } else {
            sh2jms.light_vec_neck[2] = 0.0f;
            sh2jms.light_vec_neck[3] = 0.0f;
        }
        
        
        close_to_angle_target(&sh2jms.light_vec_neck[0],
                              sh2jms.light_vec_neck[2],
                              -PI,
                              PI,
                              30.0f);
        
        close_to_angle_target(&sh2jms.light_vec_neck[1],
                              sh2jms.light_vec_neck[3],
                              -PI,
                              PI,
                              30.0f);

        
        {
            sceVu0FVECTOR neck = {0.0f, 0.0f, 1.0f, 0.0f};
            sceVu0FMATRIX m; // r29+0xF0
            sceVu0FMATRIX mat; // r29+0x130
            neck[0] = -sh2jms.light_vec_neck[0];
            neck[1] = sh2jms.light_vec_neck[1];
            shUnitMatrix(m);
            shRotMatrixZxy(mat, m, neck);
            shVectorTransformTo(sh2jms.light_vec, mat, sh2jms.light_vec);
            
            
            
            sceVu0ApplyMatrix(sh2jms.light_vec, (sceVu0FVECTOR*) &lw_mat, sh2jms.light_vec);
            
            sh2jms.light_vec[0] -= sh2jms.light_pos[0];
            sh2jms.light_vec[1] -= sh2jms.light_pos[1];
            sh2jms.light_vec[2] -= sh2jms.light_pos[2];
            
            
            sceVu0Normalize(sh2jms.light_vec, sh2jms.light_vec);
        }







        
        {
            sceVu0FMATRIX mat; // r29+0x170
            sceVu0FVECTOR vec; // r29+0x1B0
            float pos_x, pos_z; // r20, r21

            GetPlayerPartsWorldMatrix(mat, 8);
            if (sh2jms.player->status & (1 << SCP_STATUS_BIT_NOW_DEMO_EVENT)) {
                pos_x = p->pos.x, pos_z = p->pos.z;
                shVectorCopy(vec, sh2jms.light_vec);
            } else {
                pos_x = sh2jms.column_mov.p[0][0], pos_z = sh2jms.column_mov.p[0][2];
                vec[0] = shSinF(p->rot.y);
                vec[2] = shCosF(p->rot.y);
                
                vec[1] = sh2jms.light_vec[1];
                
                vec[3] = 0.0f;
                shNormalizeVector(vec, vec);
            }
            sh2jms.light_pos_revise[0] = pos_x + (149.99998f * shSinF(PI + p->rot.y));
            
            sh2jms.light_pos_revise[2] = pos_z + (149.99998f * shCosF(PI + p->rot.y));
            
            sh2jms.light_pos_revise[1] = mat[3][1] + 50.0;
            sh2jms.light_pos_revise[3] = 1.0f;
            
            
            if (sh2jms.hold_type == -1) {
                if (sh2jms.light_vec_inner_rate < 0.75f)
                    sh2jms.light_vec_inner_rate += shGetDT();
            } else {
                if (sh2jms.light_vec_inner_rate > 0.25f)
                    sh2jms.light_vec_inner_rate -= shGetDT();
            }
            sh2jms.light_vec_inner_rate = CLAMP(sh2jms.light_vec_inner_rate, 0.25f, 0.75f);
            
            sh2jms.light_vec_revise[0] = LINEAR_INTERPOLATE(sh2jms.light_vec[0], vec[0], sh2jms.light_vec_inner_rate);
            
            sh2jms.light_vec_revise[2] = LINEAR_INTERPOLATE(sh2jms.light_vec[2], vec[2], sh2jms.light_vec_inner_rate);
            

            sh2jms.light_vec_revise[1] = LINEAR_INTERPOLATE(sh2jms.light_vec[1], vec[1], sh2jms.light_vec_inner_rate);
            
            sh2jms.light_pos_revise[3] = 1.0f;
        }
    }

}

#line 6888
static void shGetJamesLightPos_Calc_Hand(void) {
    static float xv; // @ 0x003C7ED0
    static float yv; // @ 0x003C7ED8
    static float zv; // @ 0x002A8E00
    SubCharacter* p; // r2
    shSkelton* top; // r16
    Matrix4 lw_mat, light_mat; // r29+0x30, r29+0x70
    Vector4 pos0, pos1; // r29+0xB0, r29+0xC0
    sceVu0FVECTOR j_light_vec = {0.0f, 500.0f, 0.0f, 500.0f}; // r29+0xD0
    int pad = shPadGetPort(); // @info there was a debug feature here. it's gone now
    
    
    
    
    
    
    float xp = -15.0f; // r20
    float yp = 0.0f; // r21
    float zp = 13.0f; // r22

    #line 6933
    p = shCharacterGetSubCharacter(ITEM_I_J_LIGHT_CHARA_KIND, -1);
    if (p == NULL) p = shCharacterGetSubCharacter(ITEM_X_JLIGHT_CHARA_KIND, -1);

    if (p) {
        #line 6940
        top = p->sk_top;
        lw_mat.d = p->mat;
        
        
        
        light_mat = top->src_m;
        light_mat.d[3][0] = light_mat.d[3][1] = light_mat.d[3][2] = 0.0f;
        light_mat.d[3][3] = 1.0f;

        #line 6954
        pos0.x = xp;
        pos0.y = yp;
        pos0.z = zp;
        pos0.w = 0.0f;
        
        
        sceVu0ApplyMatrix((float*) &pos0, (sceVu0FVECTOR*) &light_mat, (float*) &pos0);
        
        
        pos0.x = pos0.x + top->src_m.d[3][0];
        pos0.y += top->src_m.d[3][1];
        pos0.z += top->src_m.d[3][2];
        pos0.w = top->src_m.d[3][3];
        
        
        sceVu0ApplyMatrix(sh2jms.light_pos, (sceVu0FVECTOR*) &lw_mat, &pos0);

        #line 6976
        pos1.x = xv;
        pos1.y = yv;
        pos1.z = zv;
        pos1.w = 0.0f;
        
        
        sceVu0ApplyMatrix((float*) &pos1, (sceVu0FVECTOR*) &light_mat, (float*) &pos1);
        
        
        pos1.x =  pos1.x + top->src_m.d[3][0];
        pos1.y += top->src_m.d[3][1];
        pos1.z += top->src_m.d[3][2];
        pos1.w = 1.0f;
        
        shVectorCopy(sh2jms.light_vec, &pos1);
        
        
        
        
        sceVu0ApplyMatrix(sh2jms.light_vec, (sceVu0FVECTOR*) &lw_mat, sh2jms.light_vec);
        
        sh2jms.light_vec[0] -= sh2jms.light_pos[0];
        sh2jms.light_vec[1] -= sh2jms.light_pos[1];
        sh2jms.light_vec[2] -= sh2jms.light_pos[2];
        
        
        sceVu0Normalize(sh2jms.light_vec, sh2jms.light_vec);
    }
}

void shGetJamesLightPos_Calc(void) {
    if (sh2jms.player->status & 0x8000) {
        shGetJamesLightPos_Calc_Hand();
    }        
    else shGetJamesLightPos_Calc_Chest();

}

void GetPlayerPartsMatrixForCameraCtrl(sceVu0FMATRIX mat, u_int parts_name) {
    int i1; // r3
    shSkelton* sk; // r6

    sk = sh2jms.player->sk_top;
    for (i1 = 0; i1 < parts_name; i1++) 
        sk = sk->next;
            
    sceVu0MulMatrix(mat, sh2jms.player->mat[0], &sk->src_m);




}

void GetPlayerPartsWorldMatrix(sceVu0FMATRIX mat, u_int parts_name) {
    GetPlayerPartsMatrixForCameraCtrl(mat, parts_name);
}

void GetPlayerPartsLocalMatrix(float (*dest)[4], int parts_name) {
    int i1; // r4
    SubCharacter* p; // r2
    shSkelton* sk; // r5


    if (p = sh2jms.player, p->status & (1 << SCP_STATUS_BIT_NOW_DEMO_EVENT)) {
        p = shCharacterGetSubCharacter(HHH_JMS_CHARA_KIND, -1);
        if (p == NULL) p = shCharacterGetSubCharacter(HHL_JMS_CHARA_KIND, -1);        
        if (p == NULL) p = sh2jms.player;        
    }
    
    
    
    
    
    
    
    
    if (p == NULL) return;
       
    sk = p->sk_top;
    for (i1 = 0; i1 < parts_name; i1++) 
        sk = sk->next;
    
    *(Matrix4*)dest = sk->src_m;        
}

shCharaInfo* GetPlayerInfoForCameraCtrl(void) {
    return (shCharaInfo*) &sh2jms.player->pos;
}

void shCharacterPlayerWorkInitAtPowerOn(void) {
    shQzero(&sh2jms, sizeof(sh2jms));
}

void shCharacterPlayerWorkInitAtGameStart(void) {
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    switch (playing.battle_level) { 
        case 0:
        case 1:
            sh2jms.hp = sh2jms.hp_max = 200.0f;
            
            break;        
        case 2:
        case 3:                       
            sh2jms.hp = sh2jms.hp_max = 100.0f;
    }
    
    
    
    
    
    sh2jms.tired_max = 600;
    sh2jms.light_vec_inner_rate = 0.5f;
    sh2jms.spray_set = 200;
    sh2jms.spray_time = 20.0f;
    
    
    
    
    sh2jms.hold_type = -1;
    actwithwep_flg_set(0, &sh2jms);
    
    
    sh2jms.allbody_now = 0;
    sh2jms.upper_now = 0;
    sh2jms.lower_now = 0;
    sh2jms.allbody_prev = 0xFF;
    sh2jms.upper_prev = 0xFF;
    sh2jms.lower_prev = 0xFF;
    sh2jms.event_status_now = 0xFF;
    sh2jms.event_status_prev = 0xFF;
    
    player_flg_on(&sh2jms.lower_st_flg, 1 << JMS_ST_L_STAND);
    player_flg_on(&sh2jms.upper_st_flg, 1 << JMS_ST_U_STAND);
    
    
    
    sh2jms.column_mov.kind = sh2jms.column_atk.kind = 1;
    sh2jms.column_mov.weight = sh2jms.column_atk.weight = 2;
    
    sh2jms.column_mov.material = sh2jms.column_atk.material = 6;
    sh2jms.column_mov.shape = sh2jms.column_atk.shape = 3;

}

void shCharacterSetPlayerLow(SubCharacter* scp) {
    shCharacterSetFunction(scp, PlayerFunction);
    sh2jms.player = scp;
    
    
    sh2jms.player->battle.hp = sh2jms.hp;
    sh2jms.player->battle.hp_max = sh2jms.hp_max;




}

void PlayerGetTargetInfo(void) {
    
    
    
    sh2jms.enemy_atk_area = shBattleCheckTargetChara(sh2jms.player);
    
    
    sh2jms.enemy_around = shBattleAroundTargetEnemy();
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    sh2jms.look_tgt = (SubCharacter*) shBattleGetTargetChara(sh2jms.player, 0);
    
    
    
        
    if (sh2jms.target != NULL)
        if ((sh2jms.look_tgt == NULL) || (sh2jms.target->battle.status & 2))
            sh2jms.target = NULL;
    
    
    
    
    sh2jms.enemy_liedown = shBattleGetNearDeadlyTargetEnemy(sh2jms.player);
}

void PlayerGetTarget(void) {
    if (sh2jms.enemy_atk_area != 0) 
        if (sh2jms.target == NULL) 
            sh2jms.target = shBattleGetTargetEnemy(sh2jms.player);
    
}

#line 7309
void PlayerChangeTarget(int key) {
    if (!sh2jms.target) {
        ASSERT_ON_LINE(0, 7311);
    }
    
    if (sh2jms.enemy_atk_area) {
        sh2jms.target = shBattleChangeTargetEnemy(sh2jms.player, key);
    }
}

#line 7329
void PlayerCheckHuggingAttack(void) {
    int status; // r5
    float hurihodoki_timer[5][5] = {
        {0.07f, 0.08f, 0.1f, 0.13f, 0.1f},
        {0.35f, 0.4f,  0.5f, 0.65f, 0.5f},
        {0.7f,  0.8f,  1.0f, 1.3f,  1.0f},
        {1.4f,  1.6f,  2.0f, 2.6f,  2.0f},
        {1.4f,  1.6f,  2.0f, 2.6f,  2.0f},
    }; // r29+0x10

    switch (sh2jms.player->battle.id) {
        case 0x2F:
            status = 0;
            break;
        case 0x36:
            status = 1;
            break;
        case 0x39:
            status = 2;
            break;
        case 0x3B:
            status = 3;
            break;
        case 0x3E:
            status = 4;
            break;
        default:
            return;
    }

    sh2jms.hug_status = 1;

    ASSERT_ON_LINE(playing.battle_level <= NOW_ACTION_LEVEL_NUM, 7365);

    sh2jms.hugging_gauge = hurihodoki_timer[playing.battle_level][status];
}


#line 7381
int PlayerChectGuardSuccess(void) {
    float roty; // r29+0x30
    int ac_level; // r16
    int guard_success; // r17

    guard_success = FALSE;

    if (!shBattleCheckAttackByEnemy()) {
        sh2jms.guard_check = FALSE;
        return FALSE;
    }

    switch (playing.battle_level) {
        case SH2_BATTLE_LEVEL_BEGINNER:
        case SH2_BATTLE_LEVEL_EASY:
            ac_level = 1;
            break;
        case SH2_BATTLE_LEVEL_NORMAL:
        case SH2_BATTLE_LEVEL_HARD:
            ac_level = 2;
            break;
    }

    switch (ac_level) {
        case 1:
            if (sh2jms.pad[0].dash || shPadPress(0, key_config.dash)) {
                sh2jms.guard_check = TRUE;
            } else {
                sh2jms.guard_check = FALSE;
            }
            break;

        case 2:
            if (sh2jms.guard_check) {
                if (!shPadPress(0, key_config.dash)) {
                    sh2jms.guard_check = FALSE;
                }
            } else if (shPadTrigger(0, key_config.dash)) {
                sh2jms.guard_check = TRUE;
            }
            break;
    }

    if (sh2jms.player->battle.target && sh2jms.guard_check && sh2jms.upper_now < JMS_ST_U_JUMP && sh2jms.upper_now != JMS_ST_U_WALL_F) {
        switch (sh2jms.player->battle.id) {
            case 0x24:
            case 0x25:
                switch (ac_level) {
                    case 1:
                        guard_success = TRUE;
                        break;
                    case 2:
                        guard_success = FALSE;
                        break;
                }
                break;

            case 0x26:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2A:
            case 0x2B:
            case 0x2E:
            case 0x35:
            case 0x38:
            case 0x3D:
                guard_success = TRUE;
                break;
        }
    }

    if (guard_success) {
        roty = sh2jms.player->battle.target->rot.y - sh2jms.player->rot.y;
        roty = reflexAngle(roty);
        if (shFloatAbs(roty) > QUARTER_TURN) {
            return TRUE;
        }

    }

    return FALSE;
}

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_play", @3326);

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_play", @3350);

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_play", @3351);

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_play", @3495);

const static float attack_sound_volume = 0.5f;

#line 7483
void PlayerRequestAttack(shPlayerWork* w, int num) {
    u_char attack; // r2
    u_char atk2; // r8
    u_char atk1; // r3
    atk2 = w->pad[0].attack2;
    atk1 = w->pad[0].attack1;
    attack = (atk2) ? atk2 : atk1;
    
    if (w->atk_reserve[num]) return; 
    if (!attack) return;
    switch (w->weapon) {
        case WEAPON_ID(WEAPON_ID_START):
            ASSERT_ON_LINE(0, 7495);
        
        
        case WEAPON_ID(WEAPON_HANDGUN_CHARA_KIND):
            if (!sh2jms.shoot_val && !sh2jms.reload_val) {
                if (!atk2) break;
                    
                    
                    
                #line 7505
                SeCallPos(11030, attack_sound_volume, (float*) &w->player->pos, 0);
                
            } else {
                w->atk_reserve[num] = w->lock_on ? 2 : 1;
                
                if (!num) break;
                sh2jms.hold_type = 1;
            
                break;
            }
            break;
        case WEAPON_ID(WEAPON_SHOTGUN_CHARA_KIND): case WEAPON_ID(WEAPON_RIFLGUN_CHARA_KIND):
            if (!sh2jms.shoot_val && !sh2jms.reload_val) {
                if (!atk2) break;



                
                SeCallPos(w->weapon == WEAPON_ID(WEAPON_SHOTGUN_CHARA_KIND) ? 11052 : 11049, attack_sound_volume, (float*) &w->player->pos, 0);
                
                
            } else {            
                w->atk_reserve[num] = 2;
            }
            break;
        case WEAPON_ID(WEAPON_SP_CHARA_KIND):
            w->atk_reserve[num] = 2;
            break;
        
        case WEAPON_ID(WEAPON_KAKUZAI_CHARA_KIND):
            if (w->atk_count) {
                w->atk_reserve[num] = 3;
                break;
            } else {
                w->atk_reserve[num] = attack == 1 || num ? 3 : 4;
            }
            
            break;
        case WEAPON_ID(WEAPON_NATA_CHARA_KIND):
            w->atk_reserve[num] = attack == 1 ? 3 : 4;
            
            break;
        
        case WEAPON_ID(WEAPON_PIPE_CHARA_KIND):
            if ((w->pad[0].dash || w->atk_count || num) && 
                playing.battle_level >= SH2_BATTLE_LEVEL_HARD) {
                w->atk_reserve[num] = 3;
            } else {
                w->atk_reserve[num] = attack == 1 ? 5 : 4;
            }
            
            
            
            
            #line 7559
            break;
        case WEAPON_ID(WEAPON_CSAW_CHARA_KIND):
            if (sh2jms.atk_count) {
                w->atk_reserve[num] = 5;
            } else {
                w->atk_reserve[num] = attack > 0 && attack <= 2 ? 3 : 5;
                break;
            }
    }


    #line 7571
}

void PlayerRequestAttackFinish(shPlayerWork* w) {
    u_char attack; // r2
    u_char atk2; // r5
    u_char atk1; // r2

    atk2 = w->pad[0].attack2;
    atk1 = w->pad[0].attack1;   
    attack = (atk2 != 0) ? atk2 : atk1;

    if (attack != 0) {
        if (w->atk_reserve[0] == 0) {
            if ((attack & 0xFF) == 3) {
                w->atk_reserve[0] = 7;
                return;
            } else w->atk_reserve[0] = 6;
                                 
        }
    } 
}

void PlayerCheckStraightLine(SubCharacter* this, float spd_roty) {
    sceVu0FVECTOR sp;
    sceVu0FVECTOR ep;
    float roty;
    sceVu0FVECTOR me;
    sceVu0FVECTOR wall;

    
    sp[0] = this->pos.x;
    sp[2] = this->pos.z;
    
    
    
    if (playing.control_type == 0) 
        roty = this->rot.y + spd_roty;
     else 
        roty = spd_roty;
    
    sh2jms.rot_y = roty;

    ep[0] = sp[0] + 900.0f * shSinF(roty);
    ep[2] = sp[2] + 900.0f * shCosF(roty);
    
    
    sp[1] = ep[1] = this->eye_y;
    clCheckHitEyes(&this->eye, (u_int) this, sp, ep, 0);
    
    
    sp[1] = -150.0f + this->pos.y;
    
    
    
    ep[1] = -150.0f + this->pos.y + 900.0f * shSinF(TO_RAD(-30)) / shCosF(TO_RAD(-30));
    
    
    
    clCheckHitEyes(&sh2jms.foot, (u_int)this, sp, ep, 0);
        
    if ((this->eye.kind == 1) || (sh2jms.foot.kind == 1)) {
        
                
        me[0] = ep[0] - sp[0];
        
        me[1] = ep[1] - sp[1];
        me[2] = ep[2] - sp[2];
        me[3] = 1.0f;        
        shVectorCopy(wall, sh2jms.foot.hobj.wall.nl);
        shNormalizeVector(me, me);
        shNormalizeVector(wall, wall);
                        
        sh2jms.inner_to_wall = shVectorDotProductXyz(me, wall);
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        sh2jms.dist_to_wall = shVectorDistXz(sh2jms.foot.hobj.wall.cp, sp);
        
        if (sh2jms.dist_to_wall < 250.0f) {            
            sh2jms.cannot_run = 1;
            
            player_flg_off(&sh2jms.lower_st_flg, 1 << JMS_ST_U_WALL_F);
        }
    
    }

}

#line 7700
static void shGetJamesFootPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec, int kind) {
    sceVu0FVECTOR pos0, pos1, vec0; // r29+0x50, 60, 70
    Matrix4 lw_mat, mat; // r29+0x80, C0
    shSkelton* stp; // r16
    int i; // r3
    int sk_num; // r7
    sceVu0FVECTOR wep_range_test[2] = {
        {400.0f,  80.0f, 540.0f, 0.0f},
        {677.0f, -10.0f, 79.0f,  0.0f},
    }; // r29+0x100




















    #line 7731
    if (kind)
        sk_num = JamesSkeleton_RightAnkle;
    else
        sk_num = JamesSkeleton_RightFoot;

    lw_mat.d = sh2jms.player->mat;
    stp = sh2jms.player->sk_top;
    
    for (i = 0; i < sk_num; i++)
        stp = stp->next;
        
    mat = stp->src_m;
    shVectorCopy(pos0, stp->src_m.d[3]);
    
    mat.d[3][0] = mat.d[3][1] = mat.d[3][2] = 0.0f;
    mat.d[3][3] = 1.0f;
    
    sceVu0ApplyMatrix(pos0, (sceVu0FVECTOR*) &lw_mat, pos0);
    shVectorCopy(pos, pos0);
    
    shVectorCopy(pos1, wep_range_test[kind]);
    sceVu0ApplyMatrix(pos1, (sceVu0FVECTOR*) &mat, pos1);
    pos1[0] += stp[1].src_m.d[3][0];
    pos1[1] += stp[1].src_m.d[3][1];
    pos1[2] += stp[1].src_m.d[3][2];
    pos1[3]  = stp[1].src_m.d[3][3];
    sceVu0ApplyMatrix(pos1, (sceVu0FVECTOR*) &lw_mat, pos1);
    shSubVector(vec0, pos1, pos0);
    shNormalizeVector(vec0, vec);
}

void shGetJamesKickStartPos(float* pos, float* vec) {
    shGetJamesFootPos(pos, vec, 0);
}

void shGetJamesTrampStartPos(float* pos, float* vec) {
    shGetJamesFootPos(pos, vec, 1);
}

#line 7778
int PlayerNowItemName(u_char wep) {
    int wep_name[9] = {
        /* none    */ -1,
        /* handgun */ Sh2Item_Handgun,
        /* shotgun */ Sh2Item_Shotgun,
        /* riflgun */ Sh2Item_Rifle,
        /* sp      */ Sh2Item_HyperSpray,
        /* kakuzai */ Sh2Item_WoodenPlank,
        /* pipe    */ Sh2Item_SteelPipe,
        /* csaw    */ Sh2Item_Chainsaw,
        /* nata    */ Sh2Item_GreatKnife
    };
    
    return wep_name[wep];
}

int PlayerSearchVIewButtonCheck(void) {

    if (!(sh2jms.player->status & (1 << SCP_STATUS_BIT_NOW_DEMO_EVENT)) && !(sh2jms.player->status & (1 << SCP_STATUS_BIT_NOW_PLAYABLE_EVENT))) {
        
        switch (playing.view_control) {
            case 0:
                return sh2jms.pad[0].search;
            
            case 1:
                return !sh2jms.pad[0].search;
        }
    } 
    
    return 0;
}

float PlayerGetNeckAngleX(void) {
    SubCharacterDisp* d = (SubCharacterDisp*) sh2jms.player; 
    
    return d->anime2.rot_neck.x;
}

float PlayerGetNeckAngleY(void) {
    SubCharacterDisp* d = (SubCharacterDisp*) sh2jms.player;
    
    return d->anime2.rot_neck.y;
}

void PlayerInitOnConnect(void) {

        
    sh2jms.column_mov.kind = sh2jms.column_atk.kind = 1;    
    sh2jms.column_mov.weight = sh2jms.column_atk.weight = 2;
    
    sh2jms.column_mov.material = 6;
    sh2jms.column_atk.material = 0;    
    sh2jms.column_mov.shape = sh2jms.column_atk.shape = 3;    
    
    sh2jms.column_mov.p[0][3] = sh2jms.column_atk.p[0][3] = 1.0f;    
    sh2jms.column_mov.p[1][0] = sh2jms.column_atk.p[0][0] = 0.0f;    
    sh2jms.column_mov.p[1][2] = sh2jms.column_atk.p[0][2] = 0.0f;
    
    
    sh2jms.column_mov.p[0][0] = sh2jms.column_atk.p[0][0] = sh2jms.player->pos.x;    
    sh2jms.column_mov.p[0][1] = sh2jms.column_atk.p[0][1] = -50.0f + sh2jms.player->pos.y;
    sh2jms.column_mov.p[0][2] = sh2jms.column_atk.p[0][2] = sh2jms.player->pos.z;
    sh2jms.column_mov.p[1][1] = sh2jms.column_atk.p[1][1] = -850.0f + sh2jms.player->pos.y;    
    sh2jms.column_mov.p[1][3] = sh2jms.column_atk.p[1][3] = 200.0f;
    
    
    sh2jms.col_mov_z_hosei = 0.0f;
    sh2jms.col_atk_z_hosei = 0.0f;    
    
    
    sh2jms.player->spd = sh2jms.player->spd_org = 0.0f;
    
    
    PlayerSetReverseMode();
    
    
    sh2jms.room_name_prev = sh2jms.room_name_now;
    sh2jms.room_name_now = RoomNameJms();
    
    if ((sh2jms.room_name_prev == 0x5D) && (sh2jms.room_name_now == 0x5E)) { // @todo: add rooms
    
        sh2jms.player->grnd_height = 0.0f;
        sh2jms.dist_pos.y = 0.0f;
    }









}

void PlayerStatusClear(void) {
    
    
    sh2jms.hold_type = -1;
    sh2jms.lock_on = 0;
    sh2jms.running = 0;
    sh2jms.hold_chg[0] = sh2jms.hold_chg[1] = 0;
    sh2jms.hold_loop[0] = sh2jms.hold_loop[1] = 0;    
    sh2jms.reload = 0;
    sh2jms.atk_type = 0;
    sh2jms.atk_reserve[0] = 0;
    sh2jms.atk_reserve[1] = 0;
    sh2jms.csaw_se_vol = 0.0f;
    sh2jms.player->battle.atk_result = 0;
    sh2jms.cam_chg_flg = 0;
    sh2jms.shotgun_prev = sh2jms.shotgun_dir;
    sh2jms.anime_pause = 0;
    
    
    
    shQzero(sh2jms.pad, sizeof(sh2jms.pad[0]));

}

void close_to_angle_target(float* now, float tgt, float min, float max, float spd) {
    float rot_tmp; float mov_angle; float tgt_tmp; 
    tgt_tmp = tgt;
    
    if (tgt > max) tgt_tmp = max;
    if (tgt_tmp < min) tgt_tmp = min;
    
    rot_tmp = shAngleRegulate(*now - tgt_tmp);
    mov_angle = (rot_tmp / PLAYER_ANGLE_STEP) * (spd * shGetDT()); // forgor a f?

    if (rot_tmp >= 0.0f) {
        if ((rot_tmp - mov_angle) <= 0.0f) 
            *now = tgt_tmp;
        else 
            *now = *now - mov_angle;        
    } else {
        if ((rot_tmp - mov_angle) >= 0.0f) 
            *now = tgt_tmp;
        else 
            *now = *now - mov_angle;        
    }
    *now = shAngleRegulate(*now);

}

void close_to_value(float* now, float tgt, float mov) {

    

    
    if (*now != tgt) {
        if (*now > tgt) {
            *now = *now - mov;
            if (*now < tgt) 
                *now = tgt;            
        } else {
            *now = *now + mov;
            if (*now > tgt)
                *now = tgt;           
        }
    }
}

int PlayerReverseLightCalcIsOn(void) {
    return sh2jms.light_reverse;
}

int PlayerWaterRoadIsOn(void) {
    return sh2jms.water_road;
}
