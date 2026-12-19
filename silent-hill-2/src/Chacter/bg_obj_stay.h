#ifndef BG_OBJ_STAY_H
#define BG_OBJ_STAY_H

#include "sh2_common.h"
#include "Chacter/character.h"

// total size: 0x40
typedef struct shStayObjectSettingData {
    // Members
    int chara_id; // offset 0x0, size 0x4
    int bg_name_id; // offset 0x4, size 0x4
    int index; // offset 0x8, size 0x4
    Vector4 scale; // offset 0x10, size 0x10
    Vector4 rot; // offset 0x20, size 0x10
    Vector4 trans; // offset 0x30, size 0x10
} shStayObjectSettingData;

void shCharacterSetStayObjectLow(SubCharacter* scp);

#endif // BG_OBJ_STAY_H
