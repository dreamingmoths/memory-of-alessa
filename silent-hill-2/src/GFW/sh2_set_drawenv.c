#include "common.h"

#pragma force_active on

RODATA_PAD_TO(0x38F060);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_Brightness);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", kari_sh2setGS_fogcolor);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", kari_sh2setGS_clearcolor);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", kari_sh2gfw_vu_change);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Rotate_CD11);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Jump_BlockPos);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Reset_BlockPos);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_Fogfar);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_FogNear);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_FogMax);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_FogMin);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_DepthFog);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_DepthFogFAFB);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gde_SetSpot_JmsOrBG);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gde_ResetSpot_Jms);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2_set_drawenv", @1212_0x0038F080);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2_set_drawenv", @1213_0x0038F0A8);
