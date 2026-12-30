#include "common.h"

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", sh2gfw_Set_FilterData);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", Get_ShadowColor);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", sh2gfw_Set_ShadowColorScaleFactor);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", shdw_Composite_Shadow);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", shdw_fill_Work);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", shdw_clear);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", shdw_StencilBuf2Work);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", shdw_Work2Work);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2_shadow_filters", shdw_shadow_filter_main);
