#ifndef M3_BOS_H
#define M3_BOS_H

#include "Chacter/character.h"

#define BOS_PLAY_ANIM_START  5800
#define BOS_DRAMA_ANIM_START 6700
#define BOS_PLAY_ANIM(id)    (id + BOS_PLAY_ANIM_START)
#define BOS_DRAMA_ANIM(id)   (id + BOS_DRAMA_ANIM_START)

typedef enum {
    EnBOSPlayAnim_01 = 1,
    EnBOSPlayAnim_02 = 2,
    EnBOSPlayAnim_03 = 3,
    EnBOSPlayAnim_04 = 4,
    EnBOSPlayAnim_05 = 5,
    EnBOSPlayAnim_06 = 6,
    EnBOSPlayAnim_07 = 7,
    EnBOSPlayAnim_08 = 8,
    EnBOSPlayAnim_09 = 9
} EnBOSPlayAnimKind;

typedef enum {
    EnBOSDramaAnim_01 = 1,
    EnBOSDramaAnim_02 = 2,
    EnBOSDramaAnim_03 = 3,
    EnBOSDramaAnim_04 = 4,
    EnBOSDramaAnim_05 = 5,
    EnBOSDramaAnim_06 = 6,
    EnBOSDramaAnim_08 = 8,
    EnBOSDramaAnim_07 = 7,
    EnBOSDramaAnim_09 = 9,
    EnBOSDramaAnim_10 = 10,
    EnBOSDramaAnim_11 = 11,
    EnBOSDramaAnim_12 = 12,
    EnBOSDramaAnim_13 = 13,
    EnBOSDramaAnim_14 = 14,
    EnBOSDramaAnim_15 = 15,
    EnBOSDramaAnim_16 = 16,
    EnBOSDramaAnim_17 = 17,
    EnBOSDramaAnim_18 = 18,
    EnBOSDramaAnim_19 = 19,
    EnBOSDramaAnim_20 = 20
} EnBOSDramaAnimKind;

int shCharacterEnemyBOSAnimeSetP(SubCharacter* scp, int anime_id, int comp);
void shCharacterSetEnemyBOSLow(SubCharacter* scp);
int shCharacterEnemyBOSAnimeSet(SubCharacter* scp, int anime_id);
void shGetEnemyBOSAttackPos(SubCharacter* scp, sceVu0FVECTOR s_pos, sceVu0FVECTOR s_vec, u_short atk);


#endif // M3_BOS_H
