#ifndef M3_WEP_H
#define M3_WEP_H

#include "sh2_common.h"
#include "Chacter/character.h"

void shUpdateWeaponMatrixAfterAnime(SubCharacter* this, short kind);
void shGetJamesWeaponStartPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec);
void shGetJamesWeaponEndPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec);
void shCharacterSetWeaponLow(SubCharacter* scp);

#endif // M3_WEP_H
