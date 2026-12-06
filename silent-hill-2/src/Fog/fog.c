#include "sh2_common.h"
#include "SH2_common/sh_vu0.h"

#include "vec.h"
#include "gs.h"

#include "sce/libgraph.h"

#include "shared/Fog/fog.h"
#include "Fog/fog.h"
#include "Fog/spack.h"

#include "Font/fj_man.h"

#pragma force_active on
#pragma fast_fptosi on

extern FOG_WORK fwork; // size: 0x15E90, address: 0x56B6D0
extern FOG_PACK_WORK pwork; // size: 0x19010, address: 0x5526C0
extern FOG_WORK2 fwork2; // size: 0x58, address: 0x1202E70

extern /* static */ FOG_ASM_DATA1 fog_asm_data1; // size: 0x70, address: 0x2AB400
extern /* static */ FOG_ASM_DATA2 fog_asm_data2; // size: 0x70, address: 0x2AB470
extern /* static */ FOG_ASM_DATA_P fog_asm_data_p; // size: 0x20, address: 0x2AB4E0
extern /* static */ FOG_ASM_DATA3 fog_asm_data3; // size: 0x10, address: 0x2AB500

#line 85
void fogInit(void) {
    shQzero(&fwork, sizeof fwork);
    shQzero(&fwork2, sizeof fwork2);
    
    if (!pwork.pk_env) {
        fog_set_defpacket();
    }
    
    fog_asm_data_p.packet = (u_long128*) UNCACHED(&pwork);
    
    fogSetAreaEnvironment();
    fogSetCollision();
    
    fogSetColor(128, 128, 128, 128);
    
    fogInitScreen();
}

#line 105
void fog_set_defpacket(void) {
    u_long giftag[2]  = { SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GS_TRUE, 15),
                          GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_ST, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_ST, SCE_GS_XYZ3, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2) }; // r29+0x30
    u_long giftag2[2] = { SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GS_TRUE, 6),
                          GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_ST, SCE_GS_XYZ3, SCE_GS_ST, SCE_GS_XYZ2) }; // r29+0x40
    int i; // r16
    u_long128* pos; // r17
    u_long128* epos; // r16

    SyncDCache(&pwork, &pwork.pk_env);
    InvalidDCache(&pwork, &pwork.pk_env);
    pos = pwork.packet;
    for (i = 0; i < 700; i++) {
        // send a lot of triangle fans
        spkStartPacketS(pos);
        spkOpenGiftagS(&giftag);
        
        (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 
                                         SCE_GS_TRUE /* gouraud */, 
                                         SCE_GS_TRUE /* texture mapping */, 0, 
                                         SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
        (*spack.pos++) = SCE_GS_SET_RGBAQ(128, 128, 128, 128, FLOAT_ONE);
        spack.pos += 2;
        (*spack.pos++) = SCE_GS_SET_RGBAQ(128, 128, 128, 0, FLOAT_ONE);
        spack.pos += 10;
        spkCloseGiftagS();
        pos = spkEndPacketS();
    }
    
    pwork.pk_screen = pos;
    spkStartPacketS(pos);
    spkOpenGiftagS(&giftag2);
    
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 
                                     SCE_GS_FALSE /* no gouraud */, 
                                     SCE_GS_TRUE /* texture mapping */, 0, 
                                     SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
    (*spack.pos++) = SCE_GS_SET_RGBAQ(128, 128, 128, 128, FLOAT_ONE);
    spack.pos++;
    (*spack.pos++) = SCE_GS_SET_XYZ3(X_COORD(64), Y_COORD(-16), 0xFFFFFF);
    
    spack.pos++;
    (*spack.pos++) = SCE_GS_SET_XYZ3(X_COORD(576), Y_COORD(496), 0xFFFFFF);
    
    spkCloseGiftagS();
    pos = spkEndPacketS();
    
    pwork.pk_env = pos;
    spkStartPacketS(pos);
    spkOpenDGiftagS(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    spkAddressData(0, SCE_GS_TEXFLUSH);
    spkAddressData(SCE_GS_FALSE, SCE_GS_PABE);
    spkAddressData(SCE_GS_CLAMP, SCE_GS_COLCLAMP);
    
    spkAddressData(
        SCE_GS_SET_ZBUF(0xE0000 / 2048, SCE_GS_PSMZ16S, SCE_GS_TRUE),
        SCE_GS_ZBUF_1
    );
    spkCloseGiftagS();
    pos = spkEndPacketS();
    
    epos = pos;
    spkStartPacketS(pos);
    spkOpenDGiftagS(SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    pwork.pk_tex0 = spack.pos;
    
    spkAddressData(0, SCE_GS_TEX0_1);
    spkAddressData(0, SCE_GS_CLAMP_1);
    spkAddressData(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), SCE_GS_ALPHA_1);
    spkAddressData(SCE_GS_SET_TEX1(1 /* fixed LOD */, 0 /* no mip */, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, /* L */ 0, /* K */ -1), SCE_GS_TEX1_1);
    spkAddressData(SCE_GS_SET_TEST_1(0, 0, 0, 0, 0, 0, SCE_GS_TRUE /* depth test */, SCE_GS_DEPTH_GEQUAL), SCE_GS_TEST_1);

    
    #define FOG_PACKET_SIZE(_packet) ((u_int) MAIN_RAM_POINTER(_packet) - (u_int) &pwork)
    #define TO_KILOBYTES(_bytes) ((_bytes) / 1024 + (((_bytes) % 1024) ? 1 : 0))
    
    
    #line 183
    spkCloseGiftagS();
    pos = spkEndPacketS();
    spkSetEnvPacket(epos, 1);

    
    printf("fog packet size = %#x(%dkb)\n",  FOG_PACKET_SIZE(pos), TO_KILOBYTES(FOG_PACKET_SIZE(pos)));
}

#line 195
void fogSetEnvironment(FOG_ENV_DATA* edata) {
    float d, m; // r1
    u_char f, f2; // r16
    char Double; /* r2 */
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
    {
        int old = fwork.WindDef;
        fwork.WindDef = edata->WindDef;
        if (fwork.WindDef != old) {
            if (fwork.Global == 5) {
                fogInitWind();
            } else {
                fogChangeWind(fwork.WindDef);
            }
        }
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
    if (sh2gfw_Get_NightOrDay() && fwork.Global < 5) {
        fogSetPartNum(edata->PartNum / 2);
    } else {
        fogSetPartNum(edata->PartNum);
    }
    fwork.Flag = (fwork.Flag & 0xff00) | f;
    if (f2) fogInitParticle();
}

#line 285
void fogInitScreen(void) {
    fogInitWind();
    fogInitParticle();
    fogInitParticle2();
}

#line 294
void fogInitWind(void) {
    shVectorZero(fwork.WindV);
    fogChangeWind(fwork.WindDef);
    shFill(&fwork.GridDense, FLOAT_ONE, 512);
}

#line 304
void fogChangeWind(int wind) {
    float* Wind = ((ScratchpadFog*) SCRATCHPAD_START)->Wind;      // r2
    float* Wind2 = ((ScratchpadFog*) SCRATCHPAD_START)->Wind2;     // r2
    float WindSpeed = 0.4f;  // r29+0x40
    float WindRandom = 0.1f; // r29+0x40
    float a1, a2;
    switch (wind) {
        case WindKind_RandomXz01:
        case WindKind_RandomXz03:
            Wind[0] = (shRandF() - 0.5f);
            Wind[1] = 0.0f;
            Wind[2] = (shRandF() - 0.5f);
            break;
        case WindKind_Still:
            shVectorZero(Wind);
            WindRandom = 0.0f;
            break;
        case WindKind_SlowRandomXz:
            Wind[0] = (shRandF() - 0.5f);
            Wind[1] = 0.0f;
            Wind[2] = (shRandF() - 0.5f);
            WindSpeed = 0.2f;
            WindRandom = 0.0f;
            break;
        case WindKind_Circular05:
            shSinCosV(Wind, PI + ((PI * (shRandF() - 0.5f)) / 4.0f));
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular06:
            shSinCosV(Wind, (PI * (shRandF() - 0.5f)) / 4.0f);
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular07:
            shSinCosV(Wind, ((PI * (shRandF() - 0.5f)) / 4.0f) - QUARTER_TURN);
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular08:
            shSinCosV(Wind, QUARTER_TURN + ((PI * (shRandF() - 0.5f)) / 4.0f));
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular09:
            shSinCosV(Wind, (PI * 0.75f) + ((PI * (shRandF() - 0.5f)) / 4.0f));
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular10:
            shSinCosV(Wind, (PI / 4) + ((PI * (shRandF() - 0.5f)) / 4.0f));
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular11:
            shSinCosV(Wind, ((PI * (shRandF() - 0.5f)) / 4.0f) - (PI / 4));
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_Circular12:
            shSinCosV(Wind, ((PI * (shRandF() - 0.5f)) / 4.0f) - (PI * 0.75f));
            Wind[1] = (0.1f * shRandF());
            break;
        case WindKind_FastRandomX:
            Wind[0] = (shRandF() - (WindSpeed = 0.5f)) * 0.1f;
            Wind[1] = 0.0f;
            Wind[2] = 1.0f;
            WindRandom = 0.0f;
            break;
        case WindKind_GentleBreeze:
            Wind[0] = 0.5f;
            Wind[1] = 0.1f;
            Wind[2] = 0.0f;
            WindSpeed = 0.2f;
            break;
        case WindKind_RandomXyz14:
            Wind[0] = (-(0.2f * shRandF()) - 0.2f);
            Wind[1] = (0.1f + (0.2f * shRandF()));
            Wind[2] = (0.8f + (0.5f * shRandF()));
            WindSpeed = 1.5f;
            break;
        case WindKind_SlowCircular:
            shSinCosV(Wind, TO_RAD(150) + (TO_RAD(5) * (shRandF() - 0.5f)));
            Wind[1] = -0.1f;
            WindSpeed = 0.3f;
            WindRandom = 0.0f;
            break;
        case WindKind_SlowerRandomXz:
            Wind[0] = (shRandF() - 0.5f);
            Wind[1] = 0.0f;
            Wind[2] = (shRandF() - 0.5f);
            WindSpeed = 0.1f;
            WindRandom = 0.0f;
            break;
        case WindKind_RandomXyz18:
            Wind[0] = (1.0f + shRandF());
            Wind[1] = (0.1f * shRandF());
            Wind[2] = (0.1f + (0.1f * shRandF()));
            WindSpeed = 0.7f;
            break;
        default:
            Wind[0] = (shRandF() - 0.5f);
            Wind[1] = (0.1f * shRandF());
            Wind[2] = (shRandF() - 0.5f);
            break;
    }
    Wind[3] = 0;
    shNormalizeVector(Wind, Wind);
    shScaleVector(Wind, Wind, WindSpeed);
    shRandV_Scale(Wind2, 0.5f);
    shNormalizeVector(Wind2, Wind2);
    shScaleVector(Wind2, Wind2, WindRandom);
    shAddVector(Wind, Wind, Wind2);
    if (fwork.WindV[0] != 0.0f || fwork.WindV[1] != 0.0f || fwork.WindV[2] != 0.0f) {
        a1 = shAtanV(fwork.WindV);
        a2 = shAtanV(Wind);
        a2 = shAngleRegulate(a1 - a2);
        if (shFloatAbs(a2) > (PI / 3)) {
            a1 += ((PI / 3) * shFloatSign(a2));
            shSinCosV_Scale(Wind2, a1, shVectorLength(Wind));
            Wind[0] = Wind2[0];
            Wind[2] = Wind2[2];
        }
    }
    shVectorCopy(fwork.WindV, Wind);
    fwork.WindTimer += (int) shSway1f(-300.0f, 0.1f);
    if (fwork.WindTimer < 300.0f || fwork.WindTimer > 900.0f) {
        fwork.WindTimer = 600;
    }
}

#line 431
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

#line 588
void fogResetWall(void) {
    fwork.WallNum = 0;
}

#line 597
void fogSetWall(void* Vector) {
    sceVu0FVECTOR* wv = (sceVu0FVECTOR*) Vector; // r16
    FOG_WALL_DATA* wall = &fwork.Wall[fwork.WallNum++]; // r17
    int i; // r3
    sceVu0FVECTOR cv; // r29+0x30
    FJ_ASSERT_ON_LINE(fwork.WallNum <= WALL_MAX, 602);
    shSetMiniMaxN(wall->min, wall->max, wv, 4);
    wall->min[0] -= 10.0f;
    wall->min[2] -= 10.0f;
    wall->max[0] += 10.0f;
    wall->max[2] += 10.0f;
    wall->max[3] = 0.0f, wall->min[3] = 0.0f;
    *(u_long128*) &cv = 0;
    for (i = 0; i < 4; i++) {
        shAddVector(cv, cv, wv[i]);
    }
    shScaleVector(wall->v0, cv, 0.25f);
    shCreateNormal(wall->normal, wv[0], wv[1], wv[2]);
}

#line 620
void fogResetObj(void) {
    fwork.ObjMax = 0;
}

#line 631
void fogSetObj(u_long ID, void* Center, float Size) {
    FOG_OBJ_DATA* od = fogGetObj(ID);
    if (!od) {
        FJ_ASSERT_ON_LINE(fwork.ObjMax < OBJ_MAX, 634);
        od = &fwork.Obj[fwork.ObjMax++];
    }
    shVectorCopy(od->pos, Center);
    shVectorZero(od->mv);
    od->pos[3] = Size;
    od->mv[3] = fwork.EscapeRange;
    od->rer = 1.0f / fwork.EscapeRange;
    od->id = ID;
    od->type = 0;
}

#line 652
void fogMoveObj(u_long ID, void* Center) {
    FOG_OBJ_DATA* od = fogGetObj(ID); // r2
    float es; // r29+0x20
    if (od == NULL) return;
    es = od->mv[3];
    shSubVectorXyz(od->mv, Center, od->pos);
    od->mv[3] = es;
    shVectorCopyXyz(od->pos, Center);
}

#line 682
void fogSetObj2(u_long ID, void* Center, float Size) {
    FOG_OBJ_DATA* od = fogGetObj(ID);
    if (!od) {
        FJ_ASSERT_ON_LINE(fwork.ObjMax < OBJ_MAX, 685);
        od = &fwork.Obj[fwork.ObjMax++];
    }
    shVectorCopy(od->pos, Center);
    shVectorZero(od->mv);
    od->pos[3] = Size;
    od->mv[3] = fwork.EscapeRange;
    od->rer = 1.0f / fwork.EscapeRange;
    od->id = ID;
    od->type = 1;
}

#line 702
void fogEraseObj(u_long ID) {
    FOG_OBJ_DATA* od = fogGetObj(ID); // r2
    FOG_OBJ_DATA* od2; // r2
    if (od == NULL) return;
    od2 = &fwork.Obj[--fwork.ObjMax];
    if (od2->id == ID) return;
    #line 707
    #ifdef __MWERKS__
    asm volatile(
        "lq $t0, 0x00(%1);\
         lq $t1, 0x10(%1);\
         lq $t2, 0x20(%1);\
         sq $t0, 0x00(%0);\
         sq $t1, 0x10(%0);\
         sq $t2, 0x20(%0);" 
    :: "r"(od), "r"(od2));
    #else
    *od = *od2;
    #endif
}

#line 723
void fogSetObjSize(u_long ID, float Size) {
    FOG_OBJ_DATA* od = fogGetObj(ID); // r2
    if (od != NULL)
        od->pos[3] = Size;
}

#line 745
FOG_OBJ_DATA* fogGetObj(u_long ID) {
    FOG_OBJ_DATA* pObj = fwork.Obj; // r2
    int i; // r5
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
    float* fv = (float*) (SCRATCHPAD_START | 0x3ff0); // r2
    float* dn = (float*) (SCRATCHPAD_START | 0x800); // r5
    int px; // r6
    int py; // r7
    int pz; // r8
    int tx; // r4
    int ty; // r9
    int tz; // r3
    int i; // r10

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

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_grid);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_obj);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_obj2);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_alp);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_part_clamp);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fogMakePacket);

INCLUDE_ASM("asm/nonmatchings/Fog/fog", fog_view_screen_fog);

void fogSetColor(u_char r, u_char g, u_char b, u_char a) {
    fwork.Color = COLOR_RGBA(r, g, b, a);
}

/* sh2+3 shared func */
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
        shVectorCopy(fwork.WorldPosV, WorldPosV);
    }
}

void fogSetStayPos(void* WorldPosV) {
    fwork.Flag |= 0x40;
    vec_copy_reverse(WorldPosV, fwork.WorldPosV);
}

void fogResetStayPos(void) {
    fwork.Flag &= ~0x40;
} 

void fogSetStayPoint(void* StayPoint) {
    shVectorCopyVu0(fwork.StayPoint, StayPoint);
}

void fogResetStayPoint(void) {
    shVectorZero(fwork.StayPoint);
}

void fogSetCameraPosV(void* CameraPosV) {
    shVectorCopy(fwork.CameraPosV, CameraPosV);
}

void fogSetLocalPosV(void) {
    float * FVector = (float*) (SCRATCHPAD_START | 0x3ff0); // r2
    float * TVector = (float*) (SCRATCHPAD_START | 0x3fe0); // r2
    float d, dx;
    vec_sub_reverse(fwork.CameraPosV, fwork.WorldPosV, FVector);
    d = shVectorLengthXyz(FVector);
    if (fwork.Flag & 0x20) {
        shVectorCopy(TVector, fwork.LocalPosV);
        dx = FVector[0] / shFloatAbs(FVector[2]);
    }
    if (d > 2000.0f) {
        vec_scale(2000.0f / d, FVector, FVector);
        vec_add(fwork.CameraPosV, FVector, fwork.LocalPosV);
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
}

void fogSetSpeedLevel(float SpeedLevel) {
    fwork.SpeedLevel = SpeedLevel;
}

u_long* fogTex0Adr(void) {
    return pwork.pk_tex0;
}
