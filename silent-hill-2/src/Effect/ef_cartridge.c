#include "sh2_common.h"
#include "SH2_common/sh_vu0.h"
#include "SH2_common/sh2dt.h"

#include "gs.h"
#include "vec.h"

#include "sce/libgraph.h"

#include "Effect/ef_cartridge.h"

#include "Effect2/hh_class_wrapper.h"

#include "GFW/sh2_DrawEnvData.h"
#include "GFW/sh2gfw_globaldef.h"

#include "Chacter/chara_list.h"
#include "Collision/cl_main.h"
#include "view/vb_main.h"
#include "Fog/spack.h"
#include "sound/sh_sound.h"

static void efCartridgeDischargeDel(EF_CARTDISCH_TASK* ptr);
static void efCartridgeDischargeDisp(EF_CARTDISCH_TASK* ptr);
static void efCartridgeDischargeDrawPolyF4(EF_CD_F4* p);
static void efCartridgeDrawCart(EF_CARTDISCH_DATA* cart);

EfCartDrawData efCartDrawData;

#line 96
void EFCTSetDischargeCartridge(int kind) {
    EF_CARTDISCH_TASK* ptr;
    sceVu0FVECTOR rot0;
    sceVu0FMATRIX m0;
    sceVu0FVECTOR pos0, vec, pos1;
    sceVu0FVECTOR svec;
    int room;

    if (kind != WEAPON_ID(WEAPON_HANDGUN_CHARA_KIND) && kind != WEAPON_ID(WEAPON_SHOTGUN_CHARA_KIND) && kind != WEAPON_ID(WEAPON_RIFLGUN_CHARA_KIND)) return;
    

    
    
    ptr = (EF_CARTDISCH_TASK*) shTSKSetTask((TaskFunction*) EFCTCartridgeDischarge, 4);
    if (!ptr) return;

    ptr->exe.atr = 9;
    ptr->exe.mode = 0;
    
    shGetJamesWeaponStartPos(pos0, vec);
    
    shGetJamesWeaponEndPos(pos1, vec);
    switch (kind) {
        case WEAPON_ID(WEAPON_HANDGUN_CHARA_KIND):
            shScaleVector(pos0, pos0, 0.6f);
            shScaleVector(pos1, pos1, 0.4f);
            shAddVector(pos0, pos0, pos1);
            shVectorCopy(ptr->data.pos, pos0);
            break;
        case WEAPON_ID(WEAPON_SHOTGUN_CHARA_KIND):
            shSubVector(pos1, pos0, pos1);
            shScaleVector(pos1, pos1, -0.33f);
            shAddVector(pos0, pos0, pos1);
            shVectorCopy(ptr->data.pos, pos0);
            break;
        case WEAPON_ID(WEAPON_RIFLGUN_CHARA_KIND):
            shSubVector(pos1, pos0, pos1);
            shScaleVector(pos1, pos1, -0.1f);
            shAddVector(pos0, pos0, pos1);
            shVectorCopy(ptr->data.pos, pos0);
            break;
    }
    vwVectorToAngle(rot0, vec);
    shVectorCopy(ptr->data.rot, rot0);
    ptr->data.vrot[0] = -9.075712f + shRandF();
    ptr->data.vrot[1] = 0.0f;
    ptr->data.vrot[2] = 7.330383f + shRandF();
    ptr->data.vrot[3] = 1.0f;
    if (kind != WEAPON_ID(WEAPON_RIFLGUN_CHARA_KIND)) {
        svec[0] = 750.0f + 500.0f * (shRandF() - 0.5f) / 2.0f;
        svec[1] = -1000.0f + 500.0f * (shRandF() - 0.5f) / 2.0f;
        svec[2] = -400.0f + 500.0f * (shRandF() - 0.5f) / 2.0f;
    } else {
        svec[0] = 500.0f * (shRandF() - 0.5f) / 3.0f;
        svec[1] = 0.0f;
        svec[2] = 500.0f * (shRandF() - 0.5f) / 3.0f;
        ptr->data.pos[1] += 500.0f * (shRandF() - 0.5f) / 5.0f;
    }
    svec[3] = 1.0f;

    shUnitMatrix(m0);
    vwRotMatrixYXZ(rot0, m0);

    shVectorTransformTo(ptr->data.mvec, m0, svec);
    ptr->data.life = (int) (2.0f * shGetFPS());
    ptr->data.move = 1;
    ptr->data.kind = kind;
    room = RoomNameJms();
    shVectorZero(ptr->data.refsurf);
    if (room != 0x24) {
        if (room != 1) {
            ptr->data.reflect = 0;
            return;
        }
        ptr->data.reflect = 1;
        ptr->data.refsurf[0] = -20000.0f;
        return;
    }
    ptr->data.reflect = 3;
    ptr->data.refsurf[2] = -99995.0f;
}

#line 214
void EFCTSetDischargeCartridgeEddie(sceVu0FVECTOR pos) {
    EF_CARTDISCH_TASK* ptr;
    sceVu0FVECTOR rot0;
    sceVu0FMATRIX m0;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR svec;
    int i;

    for (i = 0; i < 6; i++) {
        
        ptr = shTSKSetTask((TaskFunction*) EFCTCartridgeDischarge, 4);
        if (ptr != NULL) {
        
            ptr->exe.atr = 9;
            ptr->exe.mode = 0;
            
            shVectorCopy(ptr->data.pos, pos);
            ptr->data.pos[1] += 500.0f * (shRandF() - 0.5f) / 5.0f;
            
            
            
            vwVectorToAngle(rot0, vec);
            shVectorCopy(ptr->data.rot, rot0);
            
            
            ptr->data.vrot[0] = -9.075712f + shRandF();
            ptr->data.vrot[1] = 0.0f;
            ptr->data.vrot[2] = 7.330383f + shRandF();
            ptr->data.vrot[3] = 1.0f;
            
            svec[0] = 500.0f * (shRandF() - 0.5f) / 3.0f;
            svec[1] = 0.0f;
            svec[2] = 500.0f * (shRandF() - 0.5f) / 3.0f;
            svec[3] = 1.0f;
            shUnitMatrix(m0);
            vwRotMatrixYXZ(rot0, m0);
            shVectorTransformTo(ptr->data.mvec, m0, svec);
            
            ptr->data.life = (int) (2.0f * shGetFPS());
            ptr->data.move = 1;
            ptr->data.kind = 1;
            ptr->data.reflect = 0;
        }
    }
}

void EFCTCartridgeDischarge(shTskTASK* ptr) {
    switch (ptr->exe.mode) {

        case 0:
            efCartridgeDischargeDisp((EF_CARTDISCH_TASK*) ptr);
            return;

        case 1:
            efCartridgeDischargeDel((EF_CARTDISCH_TASK*) ptr);
            return;
    }
}

#line 303
static void efCartridgeDischargeDisp(EF_CARTDISCH_TASK* ptr) {
    sceVu0FVECTOR mv;
    sceVu0FVECTOR oldpos;
    CL_VHIT_RESULT res;

    if (ptr->data.move == 1) {

        
        shVectorCopy(oldpos, ptr->data.pos);
        shScaleVector(mv, ptr->data.mvec, shGetDT());
        shAddVector(ptr->data.pos, ptr->data.pos, mv);
        
        
        ptr->data.mvec[1] += 10.0f / shGetDT();
        
        
        shScaleVector(mv, ptr->data.vrot, shGetDT());
        shAddVector(ptr->data.rot, ptr->data.rot, mv);
        
        
        
        clCheckHitEyesOnlyFloorThru(&res, NULL, oldpos, &ptr->data.pos);
        if (res.kind == 1)
        {    
            if (shFloatAbs(ptr->data.mvec[1]) > 750.0f) 
            {
                shVectorCopy(ptr->data.pos, res.hobj.wall.cp);
                ptr->data.mvec[1] *= -0.3f;
                ptr->data.mvec[0] *= 0.3f;
                ptr->data.mvec[2] *= 0.3f;
            
                
                switch (res.hobj.wall.pd->material) {
                    case Sh2Material_HardFloor:
                    case Sh2Material_Dirt:
                    
                    case Sh2Material_5:
                    case Sh2Material_7:
                  
                    case Sh2Material_BrokenGlass:
                        SeCallPos(SH2_SOUND_BULLET_DROPPING_11043, 1.0f, res.hobj.wall.cp, 0);
                        break;

                    case Sh2Material_Water:
                        break;
                }
            } else {
                
                
                shVectorZero(ptr->data.mvec);
                shVectorZero(ptr->data.vrot);
                ptr->data.rot[0] = 0.0f;
                ptr->data.rot[2] = 0.0f;
                ptr->data.move = 0;
            }
        }
        
        clCheckHitEyesOnlyWall(&res, oldpos, ptr->data.pos);
        if (res.kind == 1) {
            sceVu0FVECTOR nml;
        
            
            shNormalizeVector(res.hobj.wall.nl, nml);
            
            if (nml[1] <= -0.5f) {
                
                if (shFloatAbs(ptr->data.mvec[1]) > 750.0f) {
                
                    shVectorCopy(ptr->data.pos, res.hobj.wall.cp);
                    ptr->data.mvec[1] *= -0.3f;
                    ptr->data.mvec[0] *= 0.3f;
                    ptr->data.mvec[2] *= 0.3f;
                    SeCallPos(SH2_SOUND_BULLET_DROPPING_11043, 1.0f, res.hobj.wall.cp, 0);
                } else {
                    
                    
                    shVectorZero(ptr->data.mvec);
                    shVectorZero(ptr->data.vrot);
                    ptr->data.rot[0] = 0.0f;
                    ptr->data.rot[2] = 0.0f;
                    ptr->data.move = 0;
                }
            } else {
                float ang;
                sceVu0FVECTOR npos;
                sceVu0FMATRIX m0;
                
                
                
                shVectorZero(npos);
                ang = shAtanV(res.hobj.wall.nl);
                npos[2] = SQRT(ptr->data.mvec[0] * ptr->data.mvec[0] + ptr->data.mvec[2] * ptr->data.mvec[2]);
                
                
                shUnitMatrix(m0);
                shRotMatrixY(m0, m0, ang);
                shVectorTransformTo(npos, m0, npos);
                ptr->data.mvec[0] = npos[0];
                ptr->data.mvec[2] = npos[2];
                shVectorCopy(ptr->data.pos, res.hobj.wall.cp);
            }
        } else {
            if (res.kind == 2) {
                float ang;
                sceVu0FVECTOR vec;
                sceVu0FMATRIX m0;
                CL_HITPOLY_COLUMN* col;
                
                
                col = res.hobj.wall.pd;
                shSubVector(vec, res.hobj.wall.cp, col->p[0]);
                ang = shAtanV(vec);
                vec[2] = SQRT(ptr->data.mvec[0] * ptr->data.mvec[0] + ptr->data.mvec[2] * ptr->data.mvec[2]);
                
                
                shUnitMatrix(m0);
                shRotMatrixY(m0, m0, ang);
                shVectorTransformTo(vec, m0, vec);
                ptr->data.mvec[0] = vec[0];
                ptr->data.mvec[2] = vec[2];
                
                SeCallPos(SH2_SOUND_BULLET_DROPPING_11043, 1.0f, res.hobj.wall.cp, 0);
            }
        }
    }
    
    ptr->data.life--;
    if (ptr->data.life <= 0) {
        ptr->exe.mode++;
    }
    
    efCartridgeDrawCart(&ptr->data);
}

#line 447
static void efCartridgeDischargeDel(EF_CARTDISCH_TASK* ptr) {
    shTSKDelTask((shTskTASK*) ptr);
}

#line 472
static void efCartridgeDrawCart(EF_CARTDISCH_DATA* cart) {
    EF_CD_F4 f4;
    sceVu0FMATRIX v;
    int dang;

    sceVu0FVECTOR v0, v1;
    sceVu0FMATRIX m0, m1, m2;
    float br, rl;
    
    HH_ClassWrapper_AmbientColor_Get(efCartDrawData.ambcol);
    efCartDrawData.spoton = HH_ClassWrapper_SpotLight_Enable_Check();
    if (sh2gfw_Get_NightOrDay() && efCartDrawData.spoton) 
    {    
        HH_ClassWrapper_SpotLight_EnvironmentParameter_Get(efCartDrawData.lightpos, efCartDrawData.lightdir, efCartDrawData.lightcol, efCartDrawData.lightpar);
    }


    
    
    
    
    sceVu0CopyMatrix(efCartDrawData.wcm, cam0.view_clip);
    shMulMatrix(efCartDrawData.wcm, efCartDrawData.wcm, VbWvsMatrix.wvm);
    
    
    spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, -MAX_INT - 1, 0U);
    spkAddressData(SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 128), SCE_GS_ALPHA_1);
    spkAddressData(SCE_GS_SET_TEST(SCE_GS_TRUE, SCE_GS_ALPHA_ALWAYS, 0, 0, 0, 0, SCE_GS_TRUE, SCE_GS_DEPTH_GREATER), SCE_GS_TEST_1);

    
    spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_REGLIST, 6), GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2));

    switch (cart->kind) 
    {
        case 1:
            br = 2.0f;
            rl = 5.0f;
            break;
        
        case 2:
            br = 4.0f;
            rl = 5.0f;
            break;
        
        case 3:
            br = 2.5f;
            rl = 7.5f;
            break;
    }
    
    f4.v[0][3] = 1.0f;
    f4.v[1][3] = 1.0f;
    f4.v[2][3] = 1.0f;
    f4.v[3][3] = 1.0f;
    
    v[0][3] = 1.0f;
    v[1][3] = 1.0f;
    v[2][3] = 1.0f;
    v[3][3] = 1.0f;
    
    v0[0] = br;
    v0[1] = 0.0f;
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    
    f4.rgba[0] = 182;
    f4.rgba[1] = 149;
    f4.rgba[2] = 16;
    f4.rgba[3] = 128;
    shUnitMatrix(m0);
    shRotMatrixZyx(m0, m0, cart->rot);
    shTranslateMatrix(m0, m0, cart->pos);

    
    if (cart->reflect) 
    {
        shMatrixCopy(m1, m0);
        shScaleVector(m1[cart->reflect - 1],  m1[cart->reflect - 1], -1.0f);
        m1[2][3 + cart->reflect] = cart->refsurf[cart->reflect - 1] + -1.0f * (m0[3][cart->reflect - 1] - cart->refsurf[cart->reflect - 1]);
    }
    v[0][2] = rl;
    v[1][2] = rl;
    v[2][2] = -rl;
    v[3][2] = -rl;
    for (dang = 0; dang < 360; dang += 45) 
    {    
        shUnitMatrix(m2);
        shRotMatrixZ(m2, m2, vbNormalizeRadianAngle(TO_RAD(dang)));
        shVectorTransformTo(v1, m2, v0);
        v[0][0] = v1[0];
        v[0][1] = v1[1];
        v[3][0] = v1[0];
        v[3][1] = v1[1];
        
        shUnitMatrix(m2);
        shRotMatrixZ(m2, m2, vbNormalizeRadianAngle(TO_RAD(dang + 45)));
        shVectorTransformTo(v1, m2, v0);
        v[1][0] = v1[0];
        v[1][1] = v1[1];
        v[2][0] = v1[0];
        v[2][1] = v1[1];
        
        shVectorTransformTo(f4.v[0], m0, v[0]);
        shVectorTransformTo(f4.v[1], m0, v[1]);
        shVectorTransformTo(f4.v[2], m0, v[2]);
        shVectorTransformTo(f4.v[3], m0, v[3]);
        
        efCartridgeDischargeDrawPolyF4(&f4);
        
        if (cart->reflect) 
        {
            shVectorTransformTo(f4.v[0], m1, v[0]);
            shVectorTransformTo(f4.v[1], m1, v[1]);
            shVectorTransformTo(f4.v[2], m1, v[2]);
            shVectorTransformTo(f4.v[3], m1, v[3]);
            
            efCartridgeDischargeDrawPolyF4(&f4);
        }
        
        f4.rgba[0] += 10;
        f4.rgba[1] += 8;
        f4.rgba[2]++;
    }
    
    spkCloseGiftag();
}

static inline float shCalcFogCoeff(float* q) {
    float b = (FOGFAR * FOGMAX - FOGNEAR * FOGMIN) / (FOGFAR - FOGNEAR);
    float a = FOGFAR * FOGNEAR * (FOGMIN - FOGMAX) / (FOGFAR - FOGNEAR);
    return b + *q * a;
}

#line 603
static void efCartridgeDischargeDrawPolyF4(EF_CD_F4* p) {
    float q = 1.0f;
    float z = 0; // @note unused
    sceVu0IVECTOR sp[4];
    int i;
    u_char fog;
    u_char rgba[4];
    float w;


    for (i = 0; i < 4; i++) {
        
        if (HH_ClassWrapper_RotTrans_PerspectiveProjection_Clip(
            sp[i], 
            &w,
            VbWvsMatrix.wsm,
            efCartDrawData.wcm,
            p->v[i])) 
            return;
    }

    fog = shClamp(shCalcFogCoeff(&w), 0, 255);
    if (sh2gfw_Get_NightOrDay() && efCartDrawData.spoton) {
        float perc;
        
        
        
        perc = HH_ClassWrapper_SpotLight_ColorRatio_Calculator(efCartDrawData.lightpos, efCartDrawData.lightdir, p->v[0], efCartDrawData.lightpar[0], efCartDrawData.lightpar[2]);
        
        
        
        
        
        
        for (i = 0; i < 3; i++) {
        
            float para = shFloatClamp(p->rgba[i] * perc, 0.0f, 255.0f);
            para = shFloatClamp(para, efCartDrawData.ambcol[i] * 128.0f, 255.0f);
            rgba[i] = (u_int) para;
        }
    } else {
        for (i = 0; i < 3; i++) {




            
            float para = efCartDrawData.ambcol[i] / 2.0f;
            para = shFloatClamp(p->rgba[i] * para, 0.0f, 255.0f);
            rgba[i] = (u_int) para;
        }
    }
    
    
    
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 0, SCE_GS_TRUE /* fog */, 0, 0, 0, 0, 0);
    (*spack.pos++) = SCE_GS_SET_RGBAQ(rgba[0], rgba[1], rgba[2], 255, *(u_int*) &q);
    (*spack.pos++) = SCE_GS_SET_XYZF2(sp[0][0], sp[0][1], sp[0][2], fog);
    (*spack.pos++) = SCE_GS_SET_XYZF2(sp[1][0], sp[1][1], sp[1][2], fog);
    (*spack.pos++) = SCE_GS_SET_XYZF2(sp[3][0], sp[3][1], sp[3][2], fog);
    (*spack.pos++) = SCE_GS_SET_XYZF2(sp[2][0], sp[2][1], sp[2][2], fog);

}
