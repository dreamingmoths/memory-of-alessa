#include "common.h"
#include "sce/libvu0.h"
#include "shared/Fog/fog.h"
#include "Fog/fog.h"
#include "SH3_common/sh_vu0.h"
#include "vec.h"

extern FOG_WORK fwork;
extern FOG_PACK_WORK pwork;

extern /* static */ FOG_ASM_DATA1 fog_asm_data1;
extern /* static */ SH3_FOG_ASM_DATA2 fog_asm_data2;
extern /* static */ FOG_ASM_DATA_P fog_asm_data_p;
extern /* static */ FOG_ASM_DATA3 fog_asm_data3;

void fogInit(void) {
    shQzero(&fwork, sizeof fwork);
    func_001E6B90();
    fog_asm_data_p.packet = UNCACHED(&pwork);
    fogSetColor(0x80, 0x80, 0x80, 0x80);
    fogSetCollision();
    fogInitScreen();
}


INCLUDE_ASM("asm/nonmatchings/Fog/fog", func_001E6B90);

void fogSetEnvironment(FOG_ENV_DATA* edata) {
    float d;
    float m;
    u_char f;
    u_char f2;
    s_char Double;
    int old;

    if (edata == fwork.EnvNow) {
        if ((fwork.WindTimer -= shGetDF()) <= 0) {
            fogChangeWind(fwork.WindDef);
        }
        return;
    }
    fwork.EnvNow = edata;
    if (!edata) {
        fwork.PartNum = 0;
        fwork.EnvNow = NULL;
        return;
    }
    f = edata->Flag;
    m = edata->MaxPos;
    f2 = 0;
    if (edata->MaxPos > 2000.0f + fwork.MaxPos) f2 = 1;
    fwork.MaxPos = m;
    fog_asm_data1.maxpos = m;

    fog_asm_data1.maxpos_x2 = 2.0f * m;
    fog_asm_data1.screendiv = 4.0f / m;
    fog_asm_data1.r_maxpos = 2.0f / m;
    fog_asm_data3.maxpos = m;
    d = edata->PartSize;
    fwork.PartSize = d;
    fog_asm_data1.part_size = d;
    fog_asm_data1.wall_range = 10.0f + d;
    fog_asm_data2.part_size = d;
    fog_asm_data2.r_part_size = 1.0f / d;
    d = edata->EscapeRange;
    fwork.EscapeRange = d;
    fog_asm_data1.escape_range = d;
    fog_asm_data1.r_escape_range = 1.0f / d;
    d = edata->FloorY;
    fwork.FloorY = d;
    fog_asm_data2.floor_y = d;
    fwork.WaterY = edata->WaterY;
    
    old = fwork.WindDef;
    fwork.WindDef = edata->WindDef;
    if (fwork.WindDef != old) {
        fogChangeWind(fwork.WindDef);
    }
    if (f & 1) {
        fwork.LimitY = edata->LimitY;
        fwork.LimitY2 = edata->LimitY - edata->LimitHeight;
        fog_asm_data1.r_height = 1.0f / edata->LimitHeight;
    } else {
        fwork.LimitY = -MAX_FLOAT;
    }
    Double = edata->Double;
    fwork.Double = Double;
    if (1 < Double) {
        d = (1 << (Double - 1));
        fog_asm_data3.r_double = 1.0f / d;
    } else {
        d = 1.0f;
        fog_asm_data3.r_double = 1.0f;
    }
    fog_asm_data1.double_rate = 1 << Double;
    d = m / d;
    fog_asm_data1.higher_y = Double < 2 ? m : d;
    fog_asm_data1.lower_y = Double == 0 ? m : 0.0f;
    fog_asm_data1.y_max = Double == 0 ? 2.0f * m : d;
    fog_asm_data1.higher_y2 = 2.0f * (Double < 2 ? m : d);
    fwork.Alpha = edata->Alpha;
    d = edata->Alpha;
    fog_asm_data1.alpha = d;
    fog_asm_data1.minus_alpha = -d / 32.0f;
    fwork.GridRate = edata->GridRate;
    fogSetPartNum(edata->PartNum);
    fwork.Flag = (fwork.Flag & 0xff00) | f;
    if (f2) fogInitParticle();
}

void fogInitScreen(void) {
    fogInitWind();
    fogInitParticle();
}

void fogInitWind(void) {
    shVectorZero(fwork.WindV);
    fogChangeWind(fwork.WindDef);
    shFill(&fwork.GridDense, 0x3f800000 /* 1.0f */, 512);
}

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fogChangeWind);

void fogInitParticle(void) {
    int i;
    FOG_PART_DATA* pd = &fwork;
    for (i = fwork.PartNum; i > 0; i--) {
        fog_init_part_sub(pd++);
    }
    shVectorZero(fwork.sc_degree);
    fwork.sc_degree[2] = -1.0f;
    fwork.sc_tdx = shRandF();
    fwork.sc_tdy = shRandF();
}

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_init_part_sub);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_newpos);

void fogResetWall(void) {
    fwork.WallNum = 0;
}

void fogSetWall(void* Vector) {
    float (* wv)[4] = Vector;
    FOG_WALL_DATA* wall = &fwork.Wall[fwork.WallNum++];
    int i;
    float cv[4];
    fjAssert(fwork.WallNum <= WALL_MAX, "fog.c", 602);
    shSetMiniMaxN(wall->min, wall->max, wv, 4);
    wall->min[0] -= 10.0f;
    wall->min[2] -= 10.0f;
    wall->max[0] += 10.0f;
    wall->max[2] += 10.0f;
    wall->max[3] = 0.0f, wall->min[3] = 0.0f;
    shVectorZero(cv);
    for (i = 0; i < 4; i++) {
        vec_add(cv, wv[i], cv);
    }
    vec_scale(0.25, cv, &wall->v0);
    shCreateNormal(wall->normal, wv[0], wv[1], wv[2]);
}

void fogResetObj(void) {
    fwork.ObjMax = 0;
}

void fogSetObj(u_long ID, void* Center, float Size) {
    FOG_OBJ_DATA* od = fogGetObj(ID);
    if (!od) {
        fjAssert(fwork.ObjMax < OBJ_MAX, "fog.c", 634);
        od = &fwork.Obj[fwork.ObjMax++];
    }
    shVectorCopyNonvolatile(od->pos, Center);
    shVectorZero(od->mv);
    od->pos[3] = Size;
    od->mv[3] = fwork.EscapeRange;
    od->rer = 1.0f / fwork.EscapeRange;
    od->id = ID;
    od->type = 0;
}


void fogSetObj2(u_long ID, void* Center, float Size) {
    FOG_OBJ_DATA* od = fogGetObj(ID);
    if (!od) {
        fjAssert(fwork.ObjMax < OBJ_MAX, "fog.c", 685);
        od = &fwork.Obj[fwork.ObjMax++];
    }
    shVectorCopyNonvolatile(od->pos, Center);
    shVectorZero(od->mv);
    od->pos[3] = Size;
    od->mv[3] = fwork.EscapeRange;
    od->rer = 1.0f / fwork.EscapeRange;
    od->id = ID;
    od->type = 1;
}

FOG_OBJ_DATA* fogGetObj(u_long ID) {
    FOG_OBJ_DATA* pObj = fwork.Obj;
    int i;
    for (i = fwork.ObjMax; i > 0; i--) {
        if (pObj->id == ID) {
            return pObj;
        }
        pObj++;
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fogMoveParticle);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_load_objdata);

void fog_set_stay(void) {
    float* fv = (float*) (SCRATCHPAD_START | 0x3ff0);
    float* dn = (float*) (SCRATCHPAD_START | 0x800);
    int px;
    int py;
    int pz;
    int tx;
    int ty;
    int tz;
    int i;

    vec_sub_reverse(fwork.LocalPosV, fwork.StayPoint, fv);
    vec_scale(4.0f / fwork.MaxPos, fv, fv);
    if (fwork.Double) {
        fv[1] *= 1 << fwork.Double;
    }
    px = float_floor(fv[0] - 0.5f) & 7;
    py = float_floor(fv[1] - 0.5f) & 7;
    pz = float_floor(fv[2] - 0.5f) & 7;
    for (i = 0; i < 8; i++) {
        tx = px + (i & 1);
        ty = py + ((i >> 1) & 1);
        tz = pz + (i >> 2);
        if ((tx >= 0) && (ty >= 0) && (tz >= 0) && (tx < 8) && (ty < 8) && (tz < 8)) {
            dn[((pz << 6) | (px | (py << 3)))] -= fwork.PartNum;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_wall);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", func_001E91E0);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_obj);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_obj2);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_alp);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_clamp);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fogMakePacket);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_view_screen_fog);

void fogSetColor(u_char r, u_char g, u_char b, u_char a) {
    fwork.Color = COLOR_RGBA(r, g, b, a);
}


#line 3448
void fogSetPartNum(int PartNum) {
    if (PartNum <= 0) {
        fwork.PartNum = 0;
        return;
    }
    if (PART_MAX < PartNum) PartNum = PART_MAX;
    if (fwork.PartNum < PartNum) {
        int i;
        for (i = fwork.PartNum; i < PartNum; i++) {
            fog_part_newpos(&fwork.Part[i]);
        }
    }
    fwork.PartNum = PartNum;
    fog_asm_data1.gridrate = fwork.GridRate / PartNum;
}

void fogSetProjection(float Projection) {
    fwork.Projection = Projection;
    fog_asm_data2.part_size_proj2 = fwork.PartSize * Projection;
    fog_asm_data2.part_size_proj = fwork.PartSize * Projection;
    fog_asm_data2.proj = Projection;
}

void fogSetAspectRatio(float w, float h) {
    float f = w * (fwork.PartSize * fwork.Projection);
    fog_asm_data2.pixel_aspect = h / w;
    fog_asm_data2.part_size_proj2 = f;
    fog_asm_data2.part_size_proj = f;
}

void fogSetFloorY(float FloorY) {
    fwork.FloorY = FloorY;
    fog_asm_data2.floor_y = FloorY;
}


void fogSetWorldScreenM(void* WorldScreenM) {
    shMatrixCopy(fwork.WorldScreenM, WorldScreenM);
}

void fogSetWorldViewM(void* WorldViewM) {
    shMatrixCopy3d(fwork.WorldViewM, WorldViewM);
}

void fogSetWorldPosV(void* WorldPosV) {
    if (!(fwork.Flag & 0x40)) {
        shVectorCopyNonvolatile(fwork.WorldPosV, WorldPosV);
    }
}

void fogSetStayPos(void* WorldPosV) {
    fwork.Flag |= 0x40;
    shVectorCopyNonvolatile(fwork.WorldPosV, WorldPosV);
}

void fogSetStayPoint(void* StayPoint) {
    shVectorCopyVu0(fwork.StayPoint, StayPoint);
}

void fogResetStayPoint(void) {
    shVectorZero(fwork.StayPoint);
}

void fogSetCameraPosV(void* CameraPosV) {
    shVectorCopyNonvolatile(fwork.CameraPosV, CameraPosV);
}

/**
 * This function was refactored since the time of the SH2 proto:
 * - FVector and TVector were moved onto the stack and copied into the
 *   scratchpad at the end
 * - More use of `sceVu0` functions instead of inlines
 * - An additional flag is handled for setting LocalPosV.Z instead of just X
 */
void fogSetLocalPosV(void) {
    sceVu0FVECTOR FVector;
    sceVu0FVECTOR TVector;
    float d, dx;
    vec_sub_reverse(fwork.CameraPosV, fwork.WorldPosV, FVector);
    d = shVectorLengthXyz(FVector);
    if (fwork.Flag & 0x20) {
        vec_copy_reverse(fwork.LocalPosV, TVector);
        dx = FVector[0] / shFloatAbs(FVector[2]);
    }
    if (fwork.Flag & 0x800) {
        vec_copy_reverse(fwork.LocalPosV, TVector);
        dx = FVector[2] / shFloatAbs(FVector[0]);
    }
    if (d > 2000.0f) {
        sceVu0ScaleVector(FVector, FVector, 2000.0f / d);
        sceVu0AddVector(fwork.LocalPosV, fwork.CameraPosV, FVector);
    } else {
        vec_copy_reverse(fwork.WorldPosV, fwork.LocalPosV);
        if (fwork.Double != 0) fwork.LocalPosV[1] = fwork.FloorY;
    }
    if (fwork.Flag & 0x20) {
        float mp = fwork.MaxPos;
        dx *= TVector[2] - fwork.WorldPosV[2];
        if (dx > mp) dx = mp;
        if (dx < -mp) dx = -mp;
        fwork.LocalPosV[0] += dx;
        fwork.LocalPosV[1] = TVector[1];
        fwork.LocalPosV[2] = TVector[2];
    }
    if (fwork.Flag & 0x800) {
        float mp = fwork.MaxPos;
        dx *= TVector[0] - fwork.WorldPosV[0];
        if (dx > mp) dx = mp;
        if (dx < -mp) dx = -mp;
        fwork.LocalPosV[0] = TVector[0];
        fwork.LocalPosV[1] = TVector[1];
        fwork.LocalPosV[2] += dx;
    }
    sceVu0CopyVector((float*) (SCRATCHPAD_START | 0x3ff0), &FVector);
    sceVu0CopyVector((float*) (SCRATCHPAD_START | 0x3fe0), &TVector);
}

void func_001EA980(void* LightPosV) {
    shVectorCopyNonvolatile(fwork.LightPosV, LightPosV);
    fwork.LightPosV[3] = 1.0f;
}

void func_001EA9A0(void) {
    SET_BIT(fwork.Flag, 2);
}

void func_001EA9C0(void) {
    UNSET_BIT(fwork.Flag, 2);
}

void func_001EA9E0(int WindDef) {
    if (WindDef < 0 || WindDef >= 19) WindDef = 0;
    fwork.WindDef = WindDef;
}

void fogSetSpeedLevel(float SpeedLevel) {
    fwork.SpeedLevel = SpeedLevel;
}

INCLUDE_ASM("asm/nonmatchings/Fog/fog", func_001EAA10);

void func_001EAA60(int light_max, float light_rate, int light_under) {
    fog_asm_data2.light_max = light_max;
    fog_asm_data2.light_rate = light_rate;
    fog_asm_data2.light_under = light_under;
}


void func_001EAA80(u_char x, u_char y) {
    fog_asm_data2.center_x = x;
    fog_asm_data2.center_y = y;
}
