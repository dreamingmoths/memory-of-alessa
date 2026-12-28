#include "common.h"

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbCalcViewScreenMatrix);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbInitCoordinate);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbSetWorldScreenMatrix);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbGetLw);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbSetRefView);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbNormalizeRadianAngle);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbTransposeMatrixWithoutTr);

INCLUDE_ASM("asm/nonmatchings/view/vb_main", vbApplyMatrixWithoutTr);
