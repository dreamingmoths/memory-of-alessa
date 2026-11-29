#include "sh2_common.h"
#include "SH2_common/sh_vu0.h"
#include "SH2_common/sh2dt.h"
#include "SH2_common/pad.h"
#include "math.h"
#include "vec.h"
#include "view/vb_main.h"
#include "Effect/ef_common.h"
#include "Effect/ef_malloc.h"
#include "Effect/ef_broken_glass.h"

static float total_time = 0; // size: 0x4, address: 0x4918C0

static u_int InitEffectVertexBrokenGlass(sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_rot, float base_width, float base_height, EFCTVertexData** pVertex, u_char* rgba);
static void InitParticleParam(EfctBrokenGlassParticle* part);
static void SetBrokenGlassSTValue(EFCTObject* pObj);
static void ConvertLocalToWorld(EFCTVertexData* pVertex, int vertex_num, sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_rot, sceVu0FVECTOR part_pos, sceVu0FVECTOR part_rot, sceVu0FVECTOR part_trans, sceVu0FVECTOR* vertex_start_pos);
static void SetBrokenGlassParticalPos(sceVu0FVECTOR pos, EFCTVertexData* pVertex);
static void ReplaceParticlePos(EFCTVertexData* pVertex, sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_rot, sceVu0FVECTOR part_pos, sceVu0FVECTOR part_rot, sceVu0FVECTOR part_trans, sceVu0FVECTOR* vertex_start_pos);
static void GetParticleTrans(EfctBrokenGlassParticle* part, float time);
static short ClipParticle(EFCTVertexData* pVertex);
static void CalcLightParam(EfctBrokenGlassParticle* pParticle, sceVu0FVECTOR light_dir, EFCTVertexData* pVertex);
static short IsBrokenGlassEffectFinished(EFCTVertexData* pVerx, u_short num);
static void GetAngleFromVec(sceVu0FVECTOR rot, sceVu0FVECTOR direction);
static void SetGlassVertex(float width, float height, EFCTVertexData* VertexData);

#line 63
int InitEffectObjectBrokenGlass(EFCTObject* pObj, int nIndex, sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_direction, sceVu0FVECTOR* chara_info) {

    u_char rgba[4] = {98, 96, 88, 112};
    int i;
    
    total_time = 0.0f;
    
    
    shSrand(1);
    
    pObj->Index = nIndex;
    shVectorCopy(pObj->Pos, parent_pos);
    
    
    pObj->width = 5.0f;
    pObj->height = 5.0f;
    
    for (i = 0; i < 4; i++) {
        pObj->trans[i] = 0.0f;
        pObj->rot[i] = 0.0f;     
    }
    
    
    GetAngleFromVec(pObj->rot, parent_direction);
    shVectorCopy(direction, parent_direction);
    
    
    pObj->VertexNum = InitEffectVertexBrokenGlass(pObj->Pos, pObj->rot, pObj->width, pObj->height, &pObj->pVertex, rgba);
    if (pObj->VertexNum == 0) {
    
        return 0;
    }
    
    
    
    shVectorCopy(chara_pos[0], chara_info[0]);
    shVectorCopy(chara_pos[1], chara_info[1]);
    
    
    SetBrokenGlassSTValue(pObj);
    
    return 1;
}

#line 109
static u_int InitEffectVertexBrokenGlass(sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_rot, float base_width, float base_height, EFCTVertexData** pVertex, u_char* rgba) {
    int i;
    int j;
    float width, height;

    if (*pVertex != NULL) {
        EfctFree(*pVertex);
        *pVertex = NULL;
    }    
    *pVertex = EfctMalloc(0x1C200);
    if (*pVertex == NULL) {
        return 0;
    }
    
    
    for (i = 0; i < 300; i++) {
        
        width = base_width * (0.5f + (2.5f * shRandF()));
        height = base_height * (0.5f + (2.5f * shRandF()));
        
        
        
        SetGlassVertex(width, height, *(pVertex) + (i * 4));

        
        for (j = 0; j < 4; j++) {
            shVectorCopy(particle[i].vertex_start_pos[j], *(pVertex) + (j + (i * 4)));
        }
        
        
        InitParticleParam(particle[i].pos);
        
        
        
        
        
        
        ConvertLocalToWorld(*(pVertex) + (i * 4), 4, parent_pos, parent_rot, particle[i].pos, particle[i].rot, particle[i].trans, particle[i].vertex_start_pos);
        
        
        SetBrokenGlassParticalPos(particle[i].dst_pos, *(pVertex) + (i * 4));
        shVectorCopy(particle[i].src_pos, particle[i].dst_pos);
    
        for (j = 0; j < 4; j++) {
            
            (*pVertex)[j + (i * 4)].rgba[0] = rgba[0];
            (*pVertex)[j + (i * 4)].rgba[1] = rgba[1];
            (*pVertex)[j + (i * 4)].rgba[2] = rgba[2];
            (*pVertex)[j + (i * 4)].rgba[3] = rgba[3];
            
            (*pVertex)[j + (i * 4)].is_valid = true;
        }
    }
  
    return 1200;
}

#ifdef NON_MATCHING 
#line 168
static void InitParticleParam(EfctBrokenGlassParticle* part) {

    part->rot[0] = TO_RAD(1) * shSway1f(-180.0f, 180.0f);
    part->rot[1] = TO_RAD(1) * shSway1f(-180.0f, 180.0f);
    part->rot[2] = TO_RAD(1) * shSway1f(-180.0f, 180.0f);
    part->rot[3] = 0.0f;
    
    
    
    
    
    
    
    
    
    
    
    
    
    part->pos[0] = shSway1f(-150.0f, 150.0f);
    part->pos[1] = shSway1f(-150.0f, 150.0f);
    part->pos[2] = shSway1f(-5.0f, 5.0f);
    
    part->pos[3] = 0.0f;
    
    
    
    
    
    part->spd[0] = shSway1f(-440.0f, 440.0f);
    part->spd[1] = -1.0f * (120.0f + (2880.0f * shRandF()));
    part->spd[2] = 45.0 +  (500.0 * shRandF());
    
    
    
    part->trans[0] = 0.0f;
    part->trans[1] = 0.0f;
    part->trans[2] = 0.0f;
    part->trans[3] = 0.0f;
    
    
    part->top = 0.0f;
    part->falling_param = 0.0f;
    part->top_time = 0.0f;
    part->status = 0;

}
#else
INCLUDE_ASM("asm/nonmatchings/Effect/ef_broken_glass", InitParticleParam);
#endif

#line 217
static void SetBrokenGlassSTValue(EFCTObject* pObj) {
    int i;
    int s_index, t_index;
    
    for (i = 0; i < 300; i++) {
        #line 264
        switch (shRandI() % 9) {
            case 0:
                s_index = 0;
                t_index = 0;
                break;
            case 1:
                s_index = 1;
                t_index = 0;
                break;
            case 2:
                s_index = 2;
                t_index = 0;
                break;
            case 3:
                s_index = 0;
                t_index = 1;
                break;
            case 4:
                s_index = 1;
                t_index = 1;
                break;
            case 5:
                s_index = 2;
                t_index = 1;
                break;
            case 6:
                s_index = 0;
                t_index = 2;
                break;
            case 7:
            
                s_index = 1;
                t_index = 2;
                
                
                break;
            case 8:
                s_index = 2;
                t_index = 2;
                break;
            default:
                s_index = 0;
                t_index = 0;
                break;
        }
        
       
        pObj->pVertex[4 * i + 0].stq[0] = 0.0625f * s_index;
        pObj->pVertex[4 * i + 0].stq[1] = 0.0625f * t_index;
        pObj->pVertex[4 * i + 1].stq[0] = 0.0625f * (s_index + 1);
        pObj->pVertex[4 * i + 1].stq[1] = 0.0625f * t_index;
        pObj->pVertex[4 * i + 2].stq[0] = 0.0625f * s_index;
        pObj->pVertex[4 * i + 2].stq[1] = 0.0625f * (t_index + 1);
        pObj->pVertex[4 * i + 3].stq[0] = 0.0625f * (s_index + 1);
        pObj->pVertex[4 * i + 3].stq[1] = 0.0625f * (t_index + 1);
    }
}

#line 332
static void ConvertLocalToWorld(EFCTVertexData* pVertex, int vertex_num, sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_rot, sceVu0FVECTOR part_pos, sceVu0FVECTOR part_rot, sceVu0FVECTOR part_trans, sceVu0FVECTOR* vertex_start_pos) {
    sceVu0FMATRIX particle_rot_mtx;
    sceVu0FMATRIX parent_rot_mtx;
    sceVu0FMATRIX local_mtx;
    sceVu0FMATRIX lw_mtx;
    sceVu0FVECTOR trans_xz = {0.0f};
    sceVu0FVECTOR trans_y  = {0.0f};
    int i;
    
    shAddVector(trans_xz, part_pos, part_trans);
    trans_xz[1] = part_pos[1];
    trans_y[1]  = part_trans[1];
    
    
    shUnitMatrix(parent_rot_mtx);
    
    
    
    
    
    shRotMatrixZ(parent_rot_mtx, parent_rot_mtx, parent_rot[2]); shRotMatrixX(parent_rot_mtx, parent_rot_mtx, parent_rot[0]); shRotMatrixY(parent_rot_mtx, parent_rot_mtx, parent_rot[1]);





     
    shUnitMatrix(particle_rot_mtx);
    shRotMatrixZ(particle_rot_mtx, particle_rot_mtx, part_rot[2]); shRotMatrixY(particle_rot_mtx, particle_rot_mtx, part_rot[1]); shRotMatrixX(particle_rot_mtx, particle_rot_mtx, part_rot[0]);
    shTranslateMatrix(particle_rot_mtx, particle_rot_mtx, trans_xz);
    
    
    
    shMulMatrix(local_mtx, parent_rot_mtx, particle_rot_mtx);
    
    
    shTranslateMatrix(local_mtx, local_mtx, trans_y);


    shUnitMatrix(lw_mtx);
    shTranslateMatrix(lw_mtx, lw_mtx, parent_pos);


    for (i = 0; i < vertex_num; i++) {

        shVectorTransformTo(pVertex[i].LocalPos, local_mtx, vertex_start_pos[i]);
        shVectorTransformTo(pVertex[i].WorldPos, lw_mtx, pVertex[i].LocalPos);
    }
}

EfctBrokenGlassParticle particle[300]; // size: 0xE100, address: 0x491920
sceVu0FVECTOR chara_pos[2]; // size: 0x20, address: 0x491900
sceVu0FVECTOR direction; // size: 0x10, address: 0x4918F0

static inline void vec_div_xyz(void* v, float s, void* out) {
    asm("lui t7, 0x3f80\n\
         mtc1 t7, f8\n\
         nop\n\
         div.s f8, f8, %1\n\
         lqc2 vf4, 0(%0)\n\
         mfc1 t7, f8;\
         qmtc2 t7, vf5\n\
         vmulx.xyz vf4, vf4, vf5x\n\
         sqc2 vf4, 0(%2)"
        : "+r"(v), "+f"(s), "+r"(out)::"t7");
}

#line 385
static void SetBrokenGlassParticalPos(sceVu0FVECTOR pos, EFCTVertexData* pVertex) {
    int i;

    shVectorZero(pos);
    
    
    for (i = 0; i < 4; i++) {
        shAddVectorXyz(pos, pVertex[i].WorldPos, pos);
    }
    vec_div_xyz(pos, 4.0f, pos);
}

#line 357
void DrawBrokenGlass(void* task) {
    EFCTTask* pTask;
    int i, j;
    sceVu0FMATRIX l_pos_bakcup;

    pTask = task;
    if (pTask == NULL) {
        ASSERT_ON_LINE(0, 405);
    }
    
    
    
    total_time += EFCTGetPassingTimePerFrame();

    
    for (i = 0; i < 300; i++) {
        
        
        if (particle[i].status != 1) {
            
            
            
            if (particle[i].status != 2) {
               
                
                
                
                
                
                
                
                
                GetParticleTrans(&particle[i], total_time);
            }

            
            for (j = 0; j < 4; j++) {
                shVectorCopy(l_pos_bakcup[j], &pTask->pObj->pVertex[j + (i * 4)].LocalPos);
            }
                 
           
            ReplaceParticlePos(&pTask->pObj->pVertex[i * 4], pTask->pObj->Pos, pTask->pObj->rot, particle[i].pos, particle[i].rot, particle[i].trans, particle[i].vertex_start_pos);
            #line 461
        }
    }
    
    
    EFCTThreeDWork(pTask->pObj);
    
    
    for (i = 0; i < 300; i++) {
    
        if (particle[i].status != 1) {
            ClipParticle(&pTask->pObj->pVertex[i * 4]);
        
        
        
        
        
        
        }
    }
    
    
    
    for (i = 0; i < 300; i++) {
    
        if (particle[i].status != 1) {
            CalcLightParam(&particle[i], pTask->pObj->rot, &pTask->pObj->pVertex[i * 4]);
        }   
    }
    
    
    
    DrawPrimitive(pTask->pObj);
    
    
    if (IsBrokenGlassEffectFinished(pTask->pObj->pVertex, pTask->pObj->VertexNum)) {
        
        EFCTDeleteTask(pTask->pObj->EffectKind);
        
        
        
        
        
        total_time = 0.0f;
    }
}

#line 509
static void ReplaceParticlePos(EFCTVertexData* pVertex, sceVu0FVECTOR parent_pos, sceVu0FVECTOR parent_rot, sceVu0FVECTOR part_pos, sceVu0FVECTOR part_rot, sceVu0FVECTOR part_trans, sceVu0FVECTOR* vertex_start_pos) {
    part_rot[0] += TAU * 2 * shGetDT();
    part_rot[1] += 8.377581f  * shGetDT();

    if (part_rot[0] > PI) {
        part_rot[0] -= TAU;
    }
    if (part_rot[1] > PI) {
        part_rot[1] -= TAU;
    }
    
    ConvertLocalToWorld(pVertex, 4, parent_pos, parent_rot, part_pos, part_rot, part_trans, vertex_start_pos);
    
}

static inline float floatSquare(float x) {
    float r = (float) x;
    r *= r;
    return r;
}

#line 576
static void GetParticleTrans(EfctBrokenGlassParticle* part, float time) {
    float v;

    
    
    
    
    
    part->trans[0] = part->spd[0] * time;
    part->trans[2] = part->spd[2] * time;

    
    
    
    
    
    if (part->top == 0.0f) {
        part->trans[1] = part->spd[1] * time + floatSquare(time) * 1225.0f;
        
        
        v = part->spd[1] + (2450.0f * time);
        if (v >= 0.0f) {
            part->top = part->trans[1];
            part->falling_param = 0.05f + (0.45f * shRandF());
            part->top_time = time;
        }
    
    }
        
    else {
        part->trans[1] = part->top + part->falling_param * 0.5f * 4900.0f * floatSquare(time - part->top_time);
    }





}

#line 618
static short ClipParticle(EFCTVertexData* pVertex) {
    int i;
    short valid = 0;
    

    for( i = 0; i < 4; i++) {
    
        
        if (EFCTClipVertex(pVertex[i].ScreenPos) == 0) {
            
            valid = 1;
            break;
        }
    }
    
    
    for (i = 0; i < 4; i++) {
        pVertex[i].is_valid = valid;
    }
    
    return valid;
}

#line 665
static void CalcLightParam(EfctBrokenGlassParticle* pParticle, sceVu0FVECTOR light_dir, EFCTVertexData* pVertex) {
    u_short alpha = 0x70;
    u_short rgb = 0;
    int rgba[4];

    if ((pParticle->rot[0] > (light_dir[0] - 0.2f)) && (pParticle->rot[0] < (0.2f + light_dir[0]))) {
        rgb += 0x34;
        alpha += 0x8;
    }
    if ((pParticle->rot[1] > (light_dir[1] - 0.2f)) && (pParticle->rot[1] < (0.2f + light_dir[1]))) {
        rgb += 0x34;
        alpha += 0x8;
    }
    
    rgba[0] = rgb + 0x62;
    rgba[1] = rgb + 0x60;
    rgba[2] = rgb + 0x58;
    rgba[3] = alpha;
    EFCTResetRGBA(rgba, pVertex);
}

#line 689
static short IsBrokenGlassEffectFinished(EFCTVertexData* pVertex, u_short num) {
    int i;
    short ret = 1;
    #line 711
    for (i = 0; i < num; i++) {
        
        if (pVertex[i].WorldPos[1] < 0.0f) {
      
            ret = 0;
            break;
        }     
    }
    
    
    
    return ret;
}

#line 728
void InitBrokenGlassTexEnv(EFCTTexEnvInfo* pTexInfo) {
    pTexInfo->tfx = 0;
    
    pTexInfo->transparency = 2;
    pTexInfo->clut_id = 0;
}

#line 739
int GetBrokenGlassEffectLayerNum(void) {
    return 1;
}

#line 745
static void GetAngleFromVec(sceVu0FVECTOR rot, sceVu0FVECTOR direction) {

    
    
    
    
    
    vwVectorToAngle(rot, direction);


}

#line 771
static void SetGlassVertex(float width, float height, EFCTVertexData* VertexData) {
    VertexData[0].LocalPos[0] = -width  * (0.5f + (2.0f * shRandF()));
    VertexData[0].LocalPos[1] = -height * (0.5f + (2.0f * shRandF()));
    VertexData[0].LocalPos[2] = 0.0f;
    VertexData[0].LocalPos[3] = 1.0f;
    
    VertexData[1].LocalPos[0] =  width  * (0.5f + (2.0f * shRandF()));
    VertexData[1].LocalPos[1] = -height * (0.5f + (2.0f * shRandF()));
    VertexData[1].LocalPos[2] = 0;
    VertexData[1].LocalPos[3] = 1.0f;
    
    VertexData[2].LocalPos[0] = -width * (0.5f + (2.0f * shRandF()));
    VertexData[2].LocalPos[1] = height * (0.5f + (2.0f * shRandF()));
    VertexData[2].LocalPos[2] = 0;
    VertexData[2].LocalPos[3] = 1.0f;
    
    VertexData[3].LocalPos[0] = width  * (0.5f + (2.0f * shRandF()));
    VertexData[3].LocalPos[1] = height * (0.5f + (2.0f * shRandF()));
    VertexData[3].LocalPos[2] = 0;
    VertexData[3].LocalPos[3] = 1.0f;

}
