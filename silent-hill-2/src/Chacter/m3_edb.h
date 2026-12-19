#ifndef M3_EDB_H
#define M3_EDB_H

#include "sh2_common.h"
#include "Chacter/character.h"

#define EDB_PLAY_ANIM_START  5900
#define EDB_DRAMA_ANIM_START 6800
#define EDB_PLAY_ANIM(id)    (id + EDB_PLAY_ANIM_START)
#define EDB_DRAMA_ANIM(id)   (id + EDB_DRAMA_ANIM_START)

typedef enum {
    EnEDBAnim_01 = 1,
    EnEDBAnim_02 = 2,
    EnEDBAnim_03 = 3,
    EnEDBAnim_04 = 4,
    EnEDBAnim_05 = 5,
    EnEDBAnim_06 = 6,
    EnEDBAnim_07 = 7,
    EnEDBAnim_08 = 8,
    EnEDBAnim_09 = 9,
    EnEDBAnim_10 = 10,
    EnEDBAnim_11 = 11,
    EnEDBAnim_12 = 12,
    EnEDBAnim_13 = 13,
    EnEDBAnim_14 = 14,
    EnEDBAnim_15 = 15,
    EnEDBAnim_16 = 16,
    EnEDBAnim_17 = 17,
    EnEDBAnim_18 = 18,
    EnEDBAnim_19 = 19,
    EnEDBAnim_20 = 20,
    EnEDBAnim_21 = 21,
} EnEDBPlayAnimKind;

void shCharacterSetEnemyEDBLow(SubCharacter* scp);
int shCharacterEnemyEDBAnimeSet(SubCharacter* scp, int anime_id);
int shCharacterEnemyEDBAnimeSetP(SubCharacter* scp, int anime_id, int comp);
void shGetEnemyEDBAttackPos(SubCharacter* scp, float* s_pos, float* s_vec, u_short atk);

#endif // M3_EDB_H
