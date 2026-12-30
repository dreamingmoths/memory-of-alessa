#ifndef EN_COMMON_H
#define EN_COMMON_H

#include "sh2_common.h"
#include "Chacter/character.h"

#define ENEMY_MAX   32
#define EnKIND_NONE 0
#define EnKIND_SCU  1
#define EnKIND_MKN  2
#define EnKIND_TYU  3
#define EnKIND_RED  4
#define EnKIND_ONI  5
#define EnKIND_NSE  6
#define EnKIND_IKE  7
#define EnKIND_PAP  8
#define EnKIND_EDB  9
#define EnKIND_ARM  10
#define EnKIND_BOS  11
#define EnKIND_NIK  12
#define EnKIND_TY2  13
#define EnKIND_TY3  14
#define EnKIND_INS  15

#define SET_DP_STATE_LV(_dp, _slv, _sslv) \
    do {                                  \
        _dp->slv  = _slv;                 \
        _dp->sslv = _sslv;                \
    } while (0)

#define ENEMY_STEP(_slv) SET_DP_STATE_LV(dp, _slv, 0)
#define ENEMY_NEXT_SUB_STEP() \
    do {                      \
        dp->sslv++;          \
    } while (0)
#define ENEMY_SUB_STEP(_sslv) \
    do {                      \
        dp->sslv = _sslv;     \
    } while (0)
#define ENEMY_MLV(_mlv) \
    do {                \
        dp->mlv = _mlv; \
    } while (0)
#define ENEMY_FLAG_SET(_flag)          dp->flag |= _flag;
#define ENEMY_FLAG_UNSET(_flag)        dp->flag &= ~_flag;
#define ENEMY_RESET() SET_DP_STATE_LV(dp, 0, 0)
#define ENEMY_FLAG_CHECK(_flag)        (dp->flag & _flag)
#define ENEMY_BATTLE_FLAG_SET(_flag)   dp->scp->battle.status |= _flag;
#define ENEMY_BATTLE_FLAG_UNSET(_flag) dp->scp->battle.status &= ~_flag;
#define ENEMY_BATTLE_FLAG_CHECK(_flag) (dp->scp->battle.status & _flag)
#define ENEMY_POS() ((float*) &dp->scp->pos)
#define ENEMY_DATA_INDEX(dp) (((int) dp - (int) enLocalWork.Data) / (int) sizeof(EnLOCAL_DATA))

typedef enum ENEMY_FLAG {
    ENEMY_FLAG_0  = 1 << 0,
    ENEMY_FLAG_1  = 1 << 1,
    ENEMY_FLAG_2  = 1 << 2,
    ENEMY_FLAG_3  = 1 << 3,
    ENEMY_FLAG_4  = 1 << 4,
    ENEMY_FLAG_5  = 1 << 5,
    ENEMY_FLAG_6  = 1 << 6,
    ENEMY_FLAG_7  = 1 << 7,
    ENEMY_FLAG_8  = 1 << 8,
    ENEMY_FLAG_9  = 1 << 9,
    ENEMY_FLAG_10 = 1 << 10,
    ENEMY_FLAG_11 = 1 << 11,
    ENEMY_FLAG_12 = 1 << 12,
    ENEMY_FLAG_13 = 1 << 13,
    ENEMY_FLAG_14 = 1 << 14,
    ENEMY_FLAG_15 = 1 << 15,
} ENEMY_FLAG;

#define WORLD_DAY                    1
#define WORLD_NIGHT_OUTDOR_LIGHT_ON  2
#define WORLD_NIGHT_INDOOR_LIGHT_OFF 3
#define WORLD_NIGHT_LIGHT_OFF        4

typedef struct EnSOUND_QUEUE {
    // total size: 0x10
    struct SubCharacter* scp; // offset 0x0, size 0x4
    int num;                  // offset 0x4, size 0x4
    float vol;                // offset 0x8, size 0x4
    float time;               // offset 0xC, size 0x4
} EnSOUND_QUEUE;

typedef struct EnFORBIDDENAREA {
    // total size: 0x10
    float x0; // offset 0x0, size 0x4
    float z0; // offset 0x4, size 0x4
    float x1; // offset 0x8, size 0x4
    float z1; // offset 0xC, size 0x4
} EnFORBIDDENAREA;

typedef struct EnLOCAL_WORK {
    // total size: 0x1E10
    struct EnLOCAL_DATA Data[ENEMY_MAX];     // offset 0x0, size 0x1C00
    struct EnCOMMUNICATION Communication[8]; // offset 0x1C00, size 0x100
    struct EnFORBIDDENAREA ForbiddenArea[2]; // offset 0x1D00, size 0x20
    struct EnSOUND_QUEUE SoundQueue[8];      // offset 0x1D20, size 0x80
    int CommunicationNum;                    // offset 0x1DA0, size 0x4
    int ForbiddenNum;                        // offset 0x1DA4, size 0x4
    int SoundQueueNum;                       // offset 0x1DA8, size 0x4
    u_int Status;                            // offset 0x1DAC, size 0x4
    struct EnLOCAL_DATA* This;               // offset 0x1DB0, size 0x4
    struct _CL_VHIT_RESULT HitResult;        // offset 0x1DC0, size 0x40
    int Max3DSounds;                         // offset 0x1E00, size 0x4
    int ActiveEnemy;                         // offset 0x1E04, size 0x4
} EnLOCAL_WORK;

// total size: 0x4
typedef struct EnANIME_DATA {
    // Members
    u_short Anime; // offset 0x0, size 0x2
    u_char Loop;   // offset 0x2, size 0x1
} EnANIME_DATA;

typedef struct EnANIME_RANGE {
    // total size: 0x6
    u_short Anime; // offset 0x0, size 0x2
    short Start; // offset 0x2, size 0x2
    short End; // offset 0x4, size 0x2
} EnANIME_RANGE;

// total size: 0x8
typedef struct EnSKELETON_DATA {
    // Members
    short num1; // offset 0x0, size 0x2
    short num2; // offset 0x2, size 0x2
    float rate; // offset 0x4, size 0x4
} EnSKELETON_DATA;

void enInitEnemy(void);
void enExecTask(void);
EnLOCAL_DATA* enEntryEnemy(int kind /* r2 */);
void enInitData(EnLOCAL_DATA* dp /* r18 */, SubCharacter* scp /* r17 */);
void enDeleteEnemy(EnLOCAL_DATA* dp /* r2 */);
void enDummyCtrl(EnLOCAL_DATA* dp /* r2 */);
int enTransID(int id /* r2 */);
int enGetWorldCondition(void);
int enGetPlace(void);
int enGetStage(void);
int enGetMode(void);
int enCheckDarkOrBright(SubCharacter* scp /* r2 */);
int enCheckDarkOrBrightPlayer(void);
void enSetBattleTarget(EnLOCAL_DATA* dp /* r16 */, u_int type /* r2 */);
void enSetHP(EnLOCAL_DATA* dp /* r17 */, float hp /* r21 */, float endurance /* r20 */);
float enReduceHP(EnLOCAL_DATA* dp /* r2 */);
float enAddHP(EnLOCAL_DATA* dp /* r2 */, float n /* r29 */);
float enAddEnduranceDT(EnLOCAL_DATA* dp /* r17 */, float n /* r20 */);

int enCheckSpray(EnLOCAL_DATA* dp /* r2 */);
void enResetDamage(EnLOCAL_DATA* dp /* r2 */);
int enCheckDeath(EnLOCAL_DATA* dp /* r2 */);
void enSetHitBack(EnLOCAL_DATA* dp /* r2 */);
int enCheckInstantDeath(EnLOCAL_DATA* dp /* r2 */);
void enSetSize(EnLOCAL_DATA* dp /* r2 */, float size /* r29 */, float tall /* r29 */, float center /* r29 */, float eye /* r29 */);
void enSetNewSize(EnLOCAL_DATA* dp /* r2 */, float size /* r29 */, float tall /* r29 */, float center /* r29 */, float eye /* r29 */);
void enSetSeeLightStatus(EnLOCAL_DATA* dp /* r2 */, float center /* r29 */, float radius /* r29 */);
int enCheckSeeLight(EnLOCAL_DATA* dp /* r2 */);
int enCheckAimedByHuman(EnLOCAL_DATA* dp /* r2 */);
int enCheckFinishedByHuman(EnLOCAL_DATA* dp /* r2 */);
int enCheckNoDamageHuman(EnLOCAL_DATA* dp /* r2 */);
void enAttackStart(EnLOCAL_DATA* dp /* r16 */);
int enAttackCheck(EnLOCAL_DATA* dp /* r2 */, int ID /* r2 */);
int enAttackCheckHug(EnLOCAL_DATA* dp /* r16 */, int ID /* r2 */);
int enCheckHuggedPlayer(void);
int enCheckSleepIn(EnLOCAL_DATA* dp);
int enCheckSleepOut(EnLOCAL_DATA* dp);
void enSleepIn(EnLOCAL_DATA* dp /* r2 */);
void enSleepOut(EnLOCAL_DATA* dp /* r2 */);
void enKillCountUp(EnLOCAL_DATA* dp /* r2 */);
float* enGetPlayerPos(EnLOCAL_DATA* dp /* r2 */);

float enCheckPlayerHitEyes(EnLOCAL_DATA* dp, float* ep);

float enCalcDirection(float* pa, float* pb);
float enGetPlayerDistance(EnLOCAL_DATA* dp /* r2 */);
float enGetPlayerDirection(EnLOCAL_DATA* dp /* r2 */);
int enGetPlayerWeapon(void);
int enCheckPlayerWeapon(void);
float enGetPlayerAngle(EnLOCAL_DATA* dp /* r2 */);
float enGetPlayerSize(void);
int enCheckPlayerSound(EnLOCAL_DATA* dp /* r2 */);
int enCheckPlayerCondition(EnLOCAL_DATA* dp /* r17 */);
int enCheckPlayerLight(void);
int enCheckPlayerSprayNow(void);
int enGetSprayPower(void);
int enCheckPlayerBulletEmpty(void);
int enCheckDeadPlayer(void);
void enSetGameOver(void);
void enFlagSetMoved(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetMoved(EnLOCAL_DATA* dp /* r2 */);
void enFlagSetLieDown(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetLieDown(EnLOCAL_DATA* dp /* r2 */);
void enFlagSetCritical(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetCritical(EnLOCAL_DATA* dp /* r2 */);
int enCheckCritical(EnLOCAL_DATA* dp /* r2 */);
void enFlagSetNoDamage(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetNoDamage(EnLOCAL_DATA* dp /* r2 */);
void enFlagSetDead(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetDead(EnLOCAL_DATA* dp /* r2 */);
void enFlagSetRotFloor(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetRotFloor(EnLOCAL_DATA* dp /* r2 */);
void enFlagResetRotFloorJust(EnLOCAL_DATA* dp /* r2 */);
void enFlagSetDisplay(EnLOCAL_DATA* dp /* r2 */);
void enFlyingFunc(struct SubCharacter* scp /* r2 */);
void enFlagResetDisplay(EnLOCAL_DATA* dp /* r2 */);
void enSetHitColumn(struct EnLOCAL_DATA* dp /* r17 */);
float enCalcDirection(float* pa /* r2 */, float* pb /* r2 */);
float enCalcAngleDifference(float angle1 /* r29+0x10 */, float angle2 /* r29+0x10 */);
float enCalcSpeedRate(float angle, float* mpos, float* tpos);
void enMakeRotVector(float* vec, float* rot, float range);
int enCheckIntoScreen(EnLOCAL_DATA* dp);
SubCharacter* enGetNearCharacter(EnLOCAL_DATA* dp);
int enCalcTimer(int t /* r2 */);
void enSetTimer(EnLOCAL_DATA* dp /* r16 */, int t /* r2 */);
int enReduceTimer(EnLOCAL_DATA* dp /* r18 */);

EnLOCAL_DATA* enGetNearOtherEnemy(EnLOCAL_DATA* dp);

void enCheckNearPlayer(EnLOCAL_DATA* dp, int* count, float* dist, float limit);

void enSetRadioVolume(EnLOCAL_DATA* dp /* r2 */);
void enMoveAngle(EnPATH_DATA* p /* r16 */, float delta /* r20 */);
void enMoveAngleToPlayer(EnLOCAL_DATA* dp, float delta);

void enSetRotFloor(EnLOCAL_DATA* dp);

void enARMTrans(EnLOCAL_DATA* dp);

void enWaitRegenerate(EnLOCAL_DATA* dp);

void enDeleteCharacter(EnLOCAL_DATA* dp /* r2 */);

float enCheckPath(EnLOCAL_DATA* dp, float* tpos, float* mpos);
float enCheckPath2(EnLOCAL_DATA* dp, float* tpos, float* mpos);
float enCheckForward(EnLOCAL_DATA* dp, float* pos, float* rot, float range);
float enCheckHitEyes(EnLOCAL_DATA* dp /* r18 */, float* sp /* r17 */, float* ep /* r2 */);
float enCheckHitEyes2(EnLOCAL_DATA* dp /* r18 */, float* sp /* r17 */, float* ep /* r19 */);

void enInitPath(EnPATH_DATA* p /* r16 */, float angle /* r29+0x20 */);
int enSetPath(EnLOCAL_DATA* dp /* r19 */, float* target /* r17 */, float* pos /* r18 */);

int enCheckFloor(float* pos);
void enGetSkeletonVector(float* vec, EnLOCAL_DATA* dp, int n);
void enGetSkeletonMatrix(sceVu0FMATRIX mat, EnLOCAL_DATA* dp, int n);
int enGetDamageMotion(EnLOCAL_DATA* dp);
int enGetDownMotion(EnLOCAL_DATA* dp /* r18 */);
int enGetLieDirection(int dm);
void enAnimeSet(EnLOCAL_DATA* dp /* r17 */, int anim /* r18 */, int id /* r16 */);
void enAnimeSetDirectFrame(EnLOCAL_DATA* dp, int anim, int id, int frame);
void enSetTrans(EnLOCAL_DATA* dp);

void enSetTransN(EnLOCAL_DATA* dp, int n);

void enSetTransForward(EnLOCAL_DATA* dp, float s);
void enAnimePause(EnLOCAL_DATA* dp /* r2 */);
void enAnimeRestart(EnLOCAL_DATA* dp /* r2 */);
void enAnimeFrameSet(EnLOCAL_DATA* dp /* r2 */, u_short frame /* r2 */);
void enAnimeReverse(EnLOCAL_DATA* dp /* r16 */);
void enSetAnimeCount(EnLOCAL_DATA* dp /* r17 */, int count /* r16 */);
void enEfctBloodPool(EnLOCAL_DATA* dp /* r2 */);
void enEfctPoisonFog(float* pos /* r2 */, float* vec /* r2 */);
void enSetBlur(void);
void enSetFadeOut(void);
void enResetFilter(void);
void enSoundCall(int num /* r2 */, float vol /* r29+0x10 */, float* pos /* r2 */);
void enSoundCall3D(int num /* r2 */, float vol /* r29+0x10 */, float* pos /* r2 */);
void enSoundStop(int num /* r2 */);
void enSoundSetQueue(SubCharacter* scp /* r2 */, int num /* r2 */, float vol /* r29 */, float time /* r29 */);
EnCOMMUNICATION* enSetCommunication(int kind, int type, float* pos, float dist, int time);
EnCOMMUNICATION* enCommunicateTribe(int kind /* r2 */, float* pos /* r2 */);
void enResetForbiddenArea(void);
void enRoomForbiddenArea(void);
int enCheckForbiddenArea(float* sp, float* ep, float size);
int enCheckForbiddenAreaSub(EnFORBIDDENAREA* fa /* r2 */, float* sp /* r2 */, float* ep /* r2 */, float size /* r29 */);
void enEventDriven(int event /* r2 */, int id /* r2 */);

void enDyingExec(EnLOCAL_DATA* dp);

void enAnimeExec(EnLOCAL_DATA* dp, EnANIME_DATA* pa, short anm_none);
void enSetTransWalk(EnLOCAL_DATA* dp);
extern EnLOCAL_WORK enLocalWork; // size: 0x1E10, address: 0x5506A0

extern void enSCUCtrlMain(EnLOCAL_DATA*);
extern void enMKNCtrlMain(EnLOCAL_DATA*);
extern void enTYUCtrlMain(EnLOCAL_DATA*);
extern void enREDCtrlMain(EnLOCAL_DATA*);
extern void enONICtrlMain(EnLOCAL_DATA*);
extern void enNSECtrlMain(EnLOCAL_DATA*);
extern void enIKECtrlMain(EnLOCAL_DATA*);
extern void enPAPCtrlMain(EnLOCAL_DATA*);
extern void enEDBCtrlMain(EnLOCAL_DATA*);
extern void enARMCtrlMain(EnLOCAL_DATA*);
extern void enBOSCtrlMain(EnLOCAL_DATA*);
extern void enNIKCtrlMain(EnLOCAL_DATA*);
extern void enTY2CtrlMain(EnLOCAL_DATA*);
extern void enTY3CtrlMain(EnLOCAL_DATA*);
extern void enINSCtrlMain(EnLOCAL_DATA*);
extern void enSCUInitData(EnLOCAL_DATA*);
extern void enMKNInitData(EnLOCAL_DATA*);
extern void enTYUInitData(EnLOCAL_DATA*);
extern void enREDInitData(EnLOCAL_DATA*);
extern void enONIInitData(EnLOCAL_DATA*);
extern void enNSEInitData(EnLOCAL_DATA*);
extern void enIKEInitData(EnLOCAL_DATA*);
extern void enPAPInitData(EnLOCAL_DATA*);
extern void enEDBInitData(EnLOCAL_DATA*);
extern void enARMInitData(EnLOCAL_DATA*);
extern void enBOSInitData(EnLOCAL_DATA*);
extern void enNIKInitData(EnLOCAL_DATA*);
extern void enTY2InitData(EnLOCAL_DATA*);
extern void enTY3InitData(EnLOCAL_DATA*);
extern void enINSInitData(EnLOCAL_DATA*);

#endif
