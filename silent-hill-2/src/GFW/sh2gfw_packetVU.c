#include "sh2_common.h"

#include "gs.h"
#include "vec.h"

#include "sce/libgraph.h"

#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2gfw_packetVU.h"
#include "GFW/sh2gfw_Texpacket.h"
#include "GFW/sh2_GsAllEnv.h"
#include "GFW/sh2_DrawEnvData.h"

static sh2gfw_VU1_AllMicroMAN AllMicro_Man = {
    /* .NowMicroCode = */ NULL,
    /* .BeforeVu     = */ 0xFFFF,
    /* .NowMode      = */ 0xFFFF,
    /* .NowVu        = */ 0xFFFF,
    /* .MF_data      = */ {
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 2,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 4,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 4,
            /* .tslengmax   = */ 50,
            /* .kickoffset  = */ 104,
            /* .kickoffset2 = */ 316,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 8,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 10,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 12,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 14,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 16,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 18,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 20,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 22,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 24,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 26,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 28,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 30,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 32,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 34,
            /* .tslengmax   = */ 46,
            /* .kickoffset  = */ 108,
            /* .kickoffset2 = */ 265,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 36,
            /* .tslengmax   = */ 46,
            /* .kickoffset  = */ 108,
            /* .kickoffset2 = */ 265,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 38,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 40,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 42,
            /* .tslengmax   = */ 80,
            /* .kickoffset  = */ 164,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 120,
            /* .offset      = */ 452,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        },
        {
            /* .mscaladdr   = */ 0,
            /* .tslengmax   = */ 0,
            /* .kickoffset  = */ 0,
            /* .kickoffset2 = */ 0,
            /* .base        = */ 0,
            /* .offset      = */ 0,
            /* .key         = */ 0,
            /* .key2        = */ 0,
        }
    },
};

static short GifVu2MicExecAddr[2][8][16] = {
    {
        {2, 2, 34, 2, 24, 2, 2, 2, 18, 30, 0, 0, 0, 0, 0, 0},
        {20, 20, 34, 20, 20, 20, 20, 20, 42, 38, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {2, 2, 34, 2, 2, 2, 2, 2, 18, 30, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {34, 26, 34, 26, 26, 26, 26, 26, 18, 26, 0, 0, 0, 0, 0, 0},
        {20, 20, 34, 20, 20, 20, 20, 20, 18, 20, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    },
    {
        {8, 8, 36, 8, 16, 8, 8, 8, 18, 32, 0, 0, 0, 0, 0, 0},
        {22, 22, 36, 22, 22, 22, 22, 22, 42, 40, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {8, 8, 36, 8, 8, 8, 8, 8, 18, 32, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {36, 28, 36, 28, 28, 28, 28, 28, 18, 28, 0, 0, 0, 0, 0, 0},
        {22, 22, 36, 22, 22, 22, 22, 22, 18, 22, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    }
};

static short Vuchange_LightTable[32][2] = {
    { 0,  0  },
    { 2,  8  },
    { 4,  8  },
    { 6,  8  },
    { 2,  8  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 24, 16 },
    { 18, 18 },
    { 20, 22 },
    { 20, 22 },
    { 24, 16 },
    { 26, 28 },
    { 26, 28 },
    { 30, 32 },
    { 30, 32 },
    { 34, 36 },
    { 34, 36 },
    { 38, 40 },
    { 38, 40 },
    { 42, 42 },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
    { 0,  0  },
};

#line 63
int sh2gfw_get_VuBase(int execaddr) {
    return AllMicro_Man.MF_data[execaddr >> 1].base;
}

#line 73
int sh2gfw_get_VuOffset(int execaddr) {
    return AllMicro_Man.MF_data[execaddr >> 1].offset;
}

#line 81
void sh2gfw_Init_VuCounter(void) {
    AllMicro_Man.BeforeVu = -1;
}

#line 92
int sh2gfw_Check_VuCounter(int vc) {
    if (AllMicro_Man.BeforeVu == vc) return TRUE;
    
    AllMicro_Man.BeforeVu = vc;
    return FALSE;

}

#line 105
int sh2gfw_GetVuKick_Addr(int execaddr) {
    return AllMicro_Man.MF_data[execaddr >> 1].kickoffset;
}

#line 116
int sh2gfw_GetVuKick_Addr2(int execaddr) {
    return AllMicro_Man.MF_data[execaddr >> 1].kickoffset2;
}

#line 133
void sh2gfw_init_VU_PARAMS(sh2gfw_VU_PARMS* VU_PARMS) {
    sceVu0FMATRIX unit; // r29+0x20
    sceVu0FMATRIX zero; // r29+0x60
    
    sceVu0UnitMatrix(zero);
    zero[1][1] = zero[0][0] = 0.0f;
    zero[3][3] = zero[2][2] = 0.0f;
    sceVu0UnitMatrix(unit);
    
    sceVu0CopyMatrix(VU_PARMS->world_screen, unit);
    sceVu0CopyMatrix(VU_PARMS->world_clip, unit);
    sceVu0CopyMatrix(VU_PARMS->clip_screen, unit);
    sceVu0CopyMatrix((sceVu0FVECTOR*) VU_PARMS->fog_d.fl32, unit); // @weird
    
    
    
    
    
    
    VU_PARMS->rgbamin.ui32[0] = 0;
    VU_PARMS->rgbamin.ui32[1] = 0;
    VU_PARMS->rgbamin.ui32[2] = 0;
    
    
    // packed ad
    SET_GIFTAG_QWD(&VU_PARMS->GifTag_mskRGB, SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    SET_GIFTAG_QWD(&VU_PARMS->GifTag_mskALPHA, SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    SET_GIFTAG_QWD(&VU_PARMS->GifTag_mskNORMAL, SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    
    VU_PARMS->GifTag_mskZ.ul128 = VU_PARMS->GifTag_mskRGB.ul128;
    VU_PARMS->GifTag_unmskZ.ul128 = VU_PARMS->GifTag_mskRGB.ul128;
    return;
}

#line 217
void sh2gfw_allinit_lightenv(LightEnv* slv) {
    u_int i; // r5
    for (i = 0; i < sizeof(*slv) / sizeof(sceVu0FVECTOR); i++) {
        shVectorZero(slv);
    }
}

#line 231
void sh2gfw_set_GSREGS2Vu(sh2gfw_VU_PARMS* vupam) {
    vupam->Frame_mskRGB = shGs_AllEnv.Now_DrawEnv.frame_mskRGB;
    vupam->Frame_mskALPHA = shGs_AllEnv.Now_DrawEnv.frame_mskalpha;
    vupam->Frame_mskNORMAL = shGs_AllEnv.Now_DrawEnv.frame_normal;
    
    vupam->mskZ = shGs_AllEnv.GsReg_ZBUF_B[1];
    vupam->unmskZ = shGs_AllEnv.GsReg_ZBUF_A[1];


}

#line 259
int sh2gfw_set_VuSend(void* pT, sh2gfw_GIFTAG_HEAD* pGH, sh2gfw_VU_HEAD* vuh, int* exec, Q_WORDDATA** ppqwd) {
    
    Q_WORDDATA* b_pack = *ppqwd; // r16
    
    
    
    
    
    int tfx = sh2gfw_Get_TFX(pT, pGH->id); // r17
    
    
    
    u_int execaddr = sh2gfw_get_VUmode(Env_ctl.light_mode, tfx, pGH, vuh); // r2
    
    
    u_int bpack;
    u_int basead; 
    u_int offstad;

    
    basead = sh2gfw_get_VuBase(execaddr); // r18
    offstad = sh2gfw_get_VuOffset(execaddr); // r19
    
    
    if (sh2gfw_Check_VuCounter(execaddr)) {
        
        b_pack->ui32[0] = DMAcnt | (execaddr << 16); b_pack->ui32[2] = SCE_VIF1_SET_ITOP(execaddr, 0); b_pack->ui32[3] = SCE_VIF1_SET_BASE(basead, 0);
        b_pack->ui32[2] |= PACK_ABE_TFX(pGH->abe, tfx);
    } else {


        
        b_pack->ui32[0] = DMAcnt | (execaddr << 16); b_pack->ui32[2] = SCE_VIF1_SET_FLUSH(0); b_pack->ui32[3] = SCE_VIF1_SET_BASE(basead, 0);
        b_pack->ui32[2] |= PACK_ABE_TFX(pGH->abe, tfx);
    }
    
    b_pack++;
    b_pack->ui32[0] = DMAcnt | 0; b_pack->ui32[1] = 0; b_pack->ui32[2] = SCE_VIF1_SET_OFFSET(offstad, 0); b_pack->ui32[3] = SCE_VIF1_SET_MSCAL(execaddr, 0);
    b_pack++;
    *ppqwd = b_pack;
    *exec = execaddr;
    
    
    
    
    
    
    
    
    return AllMicro_Man.MF_data[(int) execaddr >> 1].tslengmax;
}

#line 334
int sh2gfw_get_VUmode(int light_mode, int tfx, sh2gfw_GIFTAG_HEAD* pGIF_H, sh2gfw_VU_HEAD* pVU_H) {
    #line 345
    if (tfx == SCE_GS_HILIGHT) {
        pVU_H->vukind = 4;
    }

    #line 387
    if (pVU_H->vukind == 3) {
        verbose(1, "EnvMap!\n");
    } else if (pGIF_H->abe == 5) {
        verbose(1, "BlinnEV!\n");
        
        pVU_H->vukind = 2;
    } else if (pVU_H->vukind == 2) {
        verbose(1, "M-Blinn!\n");
    }
    
    return GifVu2MicExecAddr[light_mode - 1][pGIF_H->abe][pVU_H->vukind];
    #line 409
}

#line 425
int sh2gfw_Change_VUmode(u_int light_mode, u_int vuid, u_int* baseaddr, u_int* offsetaddr) {
    int id;
    int execaddr;
    
    id = vuid >> 1; 
    
    execaddr = Vuchange_LightTable[id][light_mode - 1u]; // r2
    
    *baseaddr = sh2gfw_get_VuBase(vuid);
    *offsetaddr = sh2gfw_get_VuOffset(vuid);
    
    return execaddr;

}
