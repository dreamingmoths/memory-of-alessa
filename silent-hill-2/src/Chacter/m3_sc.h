#ifndef M3_SC_H
#define M3_SC_H

#include "common.h"
#include "sce/libvu0.h"
#include "Chacter/character.h"
#include "Chacter_Draw/clani.h"
#include "Chacter/item_screen_obj.h"
#include "Chacter/chara_list.h"

#define SCP_STATUS_BIT_0                  0
#define SCP_STATUS_BIT_1                  1
#define SCP_STATUS_BIT_ANIME_TYPE         2
#define SCP_STATUS_BIT_3                  3
#define SCP_STATUS_BIT_4                  4
#define SCP_STATUS_BIT_5                  5
#define SCP_STATUS_BIT_6                  6
#define SCP_STATUS_BIT_ROT_ZYX            7
#define SCP_STATUS_BIT_STAY_MODEL         8
#define SCP_STATUS_BIT_LIGHT_ON_NOW       9
#define SCP_STATUS_BIT_10                 10
#define SCP_STATUS_BIT_11                 11
#define SCP_STATUS_BIT_12                 12
#define SCP_STATUS_BIT_NOW_DEMO_EVENT     13
#define SCP_STATUS_BIT_NOW_PLAYABLE_EVENT 14
#define SCP_STATUS_BIT_15                 15
#define SCP_STATUS_BIT_FREEFALL           16
#define SCP_STATUS_BIT_17                 17
#define SCP_STATUS_BIT_18                 18
#define SCP_STATUS_BIT_19                 19
#define SCP_STATUS_BIT_20                 20
#define SCP_STATUS_BIT_21                 21
#define SCP_STATUS_BIT_22                 22
#define SCP_STATUS_BIT_23                 23
#define SCP_STATUS_BIT_24                 24
#define SCP_STATUS_BIT_25                 25
#define SCP_STATUS_BIT_26                 26
#define SCP_STATUS_BIT_27                 27
#define SCP_STATUS_BIT_28                 28
#define SCP_STATUS_BIT_29                 29
#define SCP_STATUS_BIT_30                 30
#define SCP_STATUS_BIT_31                 31

void shCharacterSetPlayer(SubCharacter* scp);

short shCharacterAnimeFrameGet_(SubCharacter* scp /* r2 */, u_int type /* r2 */);
AnimeInfo* shCharacterAnimeGetInfo(SubCharacter* scp /* r2 */);
AnimeInfo* shCharacterAnimeGetInfo_(SubCharacter* scp /* r2 */, int ctrl_type /* r2 */);
void shCharacterAnimeFrameSet(SubCharacter* scp /* r2 */, u_short frame /* r2 */);
void shCharacterAnimeRestart(SubCharacter* scp /* r2 */);
int shCharacterGetSkeltonNum(short kind);

void shCharacterDelete(SubCharacter* scp);
void shCharacterPlayingExecAnimeOne(SubCharacter* scp /* r16 */);
void shCharacterDramaExecAnimeOne(SubCharacter* scp /* r16 */);

SubCharacter* shCharacterCreate(u_int id, int model, int anime, int clani, int chr_id);
short shCharacterGetModelID(SubCharacter* scp /* r2 */);
SubCharacter* shCharacterGetSubCharacter(u_short kind /* r2 */, short id /* r2 */);
int shCharacterAnimeOneFrameSize(u_short id);
void shCharacterInitSubCharacter(void);
void* shCharacterGetAnimeAdrForPlay(SubCharacter* scp /* r2 */);
void shCharacterExecAnimeAll(void);
void shCharacterUpdateAll(void);
void shCharacterSetFunction(SubCharacter* scp /* r2 */, void (*func)(SubCharacter*) /* r2 */);
void shCharacterExecFunctionAll(void);
void shCharacterAnimeSet(SubCharacter* scp /* r19 */, int ctrl_type /* r2 */, int inter_type /* r18 */, AnimeInfo* anim_info /* r17 */, int anime /* r2 */);
void SCSetModel(SubCharacter* scp /* r18 */, int model /* r2 */, int anime);
void* shCharacterGetAnimeAdrForDrama(SubCharacter* scp /* r2 */, int arg1); // @note: second arg not present in dwarf
void* shCharacterGetClusterAnimeAdr(SubCharacter* scp);
void SCAddPos(SubCharacter* scp, Vector4* pos);
void SCSetRot(SubCharacter* scp, Vector4* rot);
void SCAddRot(SubCharacter* scp, Vector4* rot);
void shCharacterClusterAnimeSet(SubCharacter* scp, int anime);

void shCharacterStayObjectScaleSet(SubCharacter* scp, float scale);
void shCharacterItemScreenObjectSet(SubCharacter* scp, shItemScreenObjectSettingData* data);
void shCharacterStayObjectNthPartsGet1st(SubCharacter* scp /* r2 */, int n /* r2 */, float* pos /* r2 */, float* rot /* r2 */);
void shCharacterStayObjectNthPartsSet(SubCharacter* scp /* r2 */, int n /* r2 */, float* pos /* r2 */, float* rot /* r17 */);

void shCharacterAnimeCopyForReverseModel(SubCharacter * scp /* r16 */);
void SCNowDemoEventSwitch(SubCharacter* scp, int flag);
void SCNowPlayableEventSwitch(SubCharacter* scp /* r2 */, int flag /* r2 */);
void SCStayModelSwitch(SubCharacter* scp, int flag);
void SCAnimeTypeSwitch(SubCharacter* scp, int flag);
void SCRotZYXSwitch(SubCharacter* scp, int flag);
void SCFreefallSwitch(SubCharacter* scp, int sw);
void SCLightOnNowSwitch(SubCharacter* scp, int sw);

short shCharacterAnimeSpeedGet_(SubCharacter* scp, u_int type);
void shCharacterAnimeSpeedAdd(SubCharacter* scp, short add);
void shCharacterAnimeSpeedAdd_(SubCharacter* scp, u_int type, short add);
void shCharacterAnimeSpeedAddY(SubCharacter* scp, short add);
void shCharacterAnimeSpeedAddY_(SubCharacter* scp /* r2 */, u_int type /* r2 */, short add /* r2 */);
void shCharacterAnimePause(SubCharacter* scp);
void shCharacterAnimePause_(SubCharacter* scp, u_int type);
void shCharacterAnimeRestart(SubCharacter* scp);
void shCharacterAnimeRestart_(SubCharacter* scp, u_int type);
int shCharacterAnimeIsEnd(SubCharacter* scp);
int shCharacterAnimeIsEnd_(SubCharacter* scp, u_int type);
short shCharacterAnimeFrameGet(SubCharacter* scp);
short shCharacterAnimeFrameGet_(SubCharacter* scp /* r2 */, u_int type /* r2 */);
void shCharacterAnimeFrameSet(SubCharacter* scp, u_short frame);
void shCharacterAnimeFrameSet_(SubCharacter* scp, u_int type, u_short frame);
int shCharacterAnimeCounterGet(SubCharacter* scp);
int shCharacterAnimeCounterGet_(SubCharacter* scp, u_int type);
void shCharacterAnimeCounterSet_(SubCharacter* scp, u_int type, int counter);
AnimeInfo* shCharacterAnimeGetInfo(SubCharacter* scp);
void shCharacterPlayerModelToDrama(void);
void shCharacterPlayerModelToPlayable(void);
void shCharacterMariaModelToDrama(void);
void shCharacterMariaModelToPlayable(void);
void shCharacterSetPosAfterDemo(SubCharacter* scp, float* pos, float roty);
void shCharacterGetPartsMatrixForShadow(sceVu0FMATRIX mat, u_short kind, u_short id, u_int parts_name);
void shCharacterGetGroundInfoForShadow(float* pos, float* normal, float* height, u_short kind, u_short id);

static inline void shCharacterLowerAnimeSpeedAdd(SubCharacter* p, short speed) {
    shCharacterAnimeSpeedAdd_(p, BodyType_Lower, speed);
}

static inline void shCharacterUpperAnimeSpeedAdd(SubCharacter* p, short speed) {
    shCharacterAnimeSpeedAdd_(p, BodyType_Upper, speed);
}

// @todo move these out?
extern shCharacterAll sh2chara; // size: 0x6810, address: 0x3C84D0
extern int demo_status;
extern Matrix4 kt_unit_matrix;

#endif
