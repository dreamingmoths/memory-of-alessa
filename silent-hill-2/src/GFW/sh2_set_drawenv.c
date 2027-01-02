#include "sh2_common.h"
#include "math.h"
#include "sce/eestruct.h"
#include "Lens/lens_flare.h"
#include "Event/stg_name.h"
#include "GFW/sh2_DrawEnvData.h"
#include "GFW/sh2gfw_packetVU.h"
#include "GFW/sh2_GsAllEnv.h"
#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2_set_drawenv.h"

#define SET_ADDRESS_DATA2(qwd, id, address, data) \
do {                                              \
    (qwd + (id))->ul64[1] = address;              \
    (qwd + (id))->ul64[0] = data;                 \
} while (0)

extern sh2gfw_VU_PARMS VU1_PARMS;  // size: 0x310, address: 0xE49280


static float hohoho = 0; // size: 0x4, address: 0x614EC0
static float zzzzzz = 0; // size: 0x4, address: 0x614EC8

#pragma force_active on

#line 64
void sh2gfw_Set_Brightness(int pow) {
    switch (pow) {
        case 0:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 75;
            // @bug they forgot the break;

        
        case 1:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 90;
            break;
        
        case 2:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 110;
            
            break;
        
        case 4:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 140;
            
            break;
        
        case 5:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 155;
            break;
        case 6:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 180;
            break;
            
        case 7:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 220;
            break;

        
        default:
            Env_ctl.CopyFilterColor.uc8[0] = 
            Env_ctl.CopyFilterColor.uc8[1] = 
            Env_ctl.CopyFilterColor.uc8[2] = 128;
            break;

        }
}

#line 145
void kari_sh2setGS_fogcolor(u_int fr, u_int fg, u_int fb) {
    SET_ADDRESS_DATA2(shGs_AllEnv.DefaultEnv, 7, SCE_GS_FOGCOL, SCE_GS_SET_FOGCOL((u_char) fr, (u_char) fg, (u_char) fb));

}

#line 155
void kari_sh2setGS_clearcolor(u_int cr, u_int cg, u_int cb, u_int ca) {
    int i;
    
    for (i = 0; i < 3; i++) {
        
        *(u_long*) &shGs_AllEnv.DrawEnv[i].clear.rgbaq = SCE_GS_SET_RGBAQ(cr, cg, cb, ca, FLOAT_ONE);

    
    }

}

#line 327
void kari_sh2gfw_vu_change(sh2gfw_BLOCK_MAN* bm, u_int light_mode) {
    Q_WORDDATA* qwd;
    u_int i;
    u_int j;
    u_int k;
    
    

    
    for (i = 0; i < sizeof(bm->gifnum); i++) {
        u_int igg = bm->gifnum[i];
        for (j = 0; j < igg; j++) {
            u_int ivumax = bm->vunum[i][j];
            for (k = 0; k < ivumax; k++) {
                u_int vuk;
                u_int itopaddr;
                u_int basead;
                u_int offsetad;
                
                qwd = bm->pBlockPack[i] + bm->idVU_tag[i][j][k];
                itopaddr = qwd->uc8[2];
                
                
                
                
                vuk = sh2gfw_Change_VUmode(light_mode, itopaddr, &basead, &offsetad);
                
                
                
                
                
                
                qwd->ui32[0] = (vuk << 16 | DMAcnt);
                qwd++;
                
                
                SET_QWORD(qwd, DMAcnt, 0, SCE_VIF1_SET_OFFSET(offsetad, 0), SCE_VIF1_SET_MSCAL(vuk, 0));
            
            
            
            
            
            
            
            
            
            
            
            
            }
        
        }
    
    }


}

#line 399
int sh2gfw_Rotate_CD11(void) {
    int mapidno = MAP_ID(Glb_crd_lake, 0xB);
    int slot;

    for (slot = 0; slot < 5; slot++) {
        
        sh2gfw_BLOCK_MAN* pB_man = &b_man[slot];
        if (pB_man->pB_H != NULL)
            if (pB_man->pB_H->block_id == mapidno) {
            sceVu0FVECTOR svt = { -50000.0f, 0.0f, -70000.0f, 1.0f };
            sceVu0FVECTOR tmp;
            
            
            
            
            sceVu0RotMatrixY(pB_man->Local_World, pB_man->p_Matrices, -1.570796f);
            
                
                
            sceVu0SubVector(tmp, (float*) &pB_man->p_Matrices[3], svt);
            tmp[0] += -1000.0f + hohoho;
            tmp[2] += -8000.0f + zzzzzz;
            tmp[3] = 0;
            
            sceVu0ApplyMatrix(tmp, pB_man->Local_World, tmp);
            sceVu0AddVector(pB_man->Local_World[3], svt, tmp);
            
                
            sceVu0InversMatrix(pB_man->World_Local, pB_man->Local_World);
            return 1;
        }
    }
    
    
    return 0;

}

#line 493
int sh2gfw_Jump_BlockPos(int mapidno, sceVu0FVECTOR jv) {
    int slot;

    for (slot = 0; slot < 5; slot++) {
        
        
        
        
        
        
        
        
        sh2gfw_BLOCK_MAN* pB_man = &b_man[slot];
        if (pB_man->pB_H != NULL)
            
        
        
        
            if(pB_man->pB_H->block_id == mapidno) {
                
                sceVu0FVECTOR* sv; //  lw      v0,0x98c(s0)
                
                
                sceVu0AddVector(pB_man->Local_World[3], (float*) &pB_man->p_Matrices[3], jv);
                
                sceVu0InversMatrix(pB_man->World_Local, pB_man->Local_World);
                return 1;
            }
    }
   
    
    return 0;

}

#line 536
int sh2gfw_Reset_BlockPos(int mapidno) {
    int slot;
    
    for (slot = 0; slot < 5; slot++) {
        
        
        
        
        
        
        
        
        sh2gfw_BLOCK_MAN* pB_man = &b_man[slot];
        if (pB_man->pB_H != NULL) 
            
            
            
            
            if (pB_man->pB_H->block_id == mapidno) {
                sceVu0CopyMatrix(pB_man->Local_World, pB_man->p_Matrices);
                sceVu0InversMatrix(pB_man->World_Local, pB_man->Local_World);
                return 1;
            }
    }
    
    
    return 0;

}

#line 572
void sh2gfw_Set_Fogfar(float fogfar) {
    Env_ctl.fogparm.fl32[0] = fogfar;
}

#line 582
void sh2gfw_Set_FogNear(float fogNear) {
    Env_ctl.fogparm.fl32[1] = fogNear;
}

#line 592
void sh2gfw_Set_FogMax(float fogMax) {
    Env_ctl.fogparm.fl32[2] = fogMax;
}

#line 602
void sh2gfw_Set_FogMin(float fogMin) {
    Env_ctl.fogparm.fl32[3] = fogMin;
}

#line 622
void sh2gfw_Set_DepthFog(float fogfar, float fognear, float fmax, float fmin) {
    VU1_PARMS.fog_d.fl32[3] = (fogfar * fognear * (fmin - fmax)) / (fogfar - fognear);

    VU1_PARMS.fog_d.fl32[2] = (fogfar * fmax - fognear * fmin) / (fogfar - fognear);
    
    
    VU1_PARMS.fog_d.fl32[0] = (fmin - fmax) / (fognear - fogfar);
    
    VU1_PARMS.fog_d.fl32[1] = fmin - fognear * VU1_PARMS.fog_d.fl32[0];
    
    
    VU1_PARMS.phong_rgbamax.fl32[0] = 1.0f;
    VU1_PARMS.phong_rgbamax.fl32[1] = 0.3f;

}

#ifdef NON_MATCHING
#line 639
void sh2gfw_Set_DepthFogFAFB(void) {
    sh2gfw_Set_DepthFog(Env_ctl.fogparm.fl32[0], Env_ctl.fogparm.fl32[1], Env_ctl.fogparm.fl32[2], Env_ctl.fogparm.fl32[3]);
}
#else
INCLUDE_ASM("asm/nonmatchings/GFW/sh2_set_drawenv", sh2gfw_Set_DepthFogFAFB);
#endif

#line 706
void sh2gde_SetSpot_JmsOrBG(int bg) {

    DrawEnvData* Now = Get_NowDrawEnvData();

    if (bg != 0) { 
        Now->spotLNum = -1;
    
    }
    else Now->spotLNum = 0;



}

#line 729
void sh2gde_ResetSpot_Jms(void) {

    DrawEnvData* Now = Get_NowDrawEnvData();
    
    ASSERT_ON_LINE(Now!=NULL, 733);
    
    
    
    if (Now->map_id_name == MAP_ID(Glb_crd_hotel_back, 0x5) || Now->map_id_name == MAP_ID(Glb_crd_hotel_back, 0x9)) return;
    
    if (Now->spotLNum == 0) {
        Now->spotLNum = -1;
        light_flare_work.flare_inhibit_f = 0;
    }


}
