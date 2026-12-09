#include "sh2_common.h"

#include "gs.h"
#include "ee.h"
#include "vec.h"

#include "sce/libgraph.h"

#include "Chacter/character.h"
#include "Chacter/chara_list.h"
#include "Chacter/m3_sc.h"

#include "Chacter_Draw/sh2gfw_Draw_Character.h"

#include "GFW/sh2gfw_Init_ModelDrawData.h"
#include "GFW/sh2gfw_structs.h"
#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2gfw_Init_ModelDrawData.h"
#include "GFW/sh2gfw_Texpacket.h"
#include "GFW/sh2gfw_globaldef.h"
#include "GFW/sh2_DrawEnvData.h"

#include "sh2shd/sh2shd_shadow_model.h"
#include "view/vb_main.h"
#include "DBG/sh2gfw_SyncDBG.h"

void Model3Draw_n(void* scp_d_, void* model_, void* work_, sceVu0FMATRIX mwm, Matrix4*, int);

CheckDrawChara_Work CheckCD_W;
sh2gfw_Chara_SyncCid Chr_SyncCid; // size: 0x10, address: 0x489700
Q_WORDDATA dummy_OTFake_packet[4]; // size: 0x40, address: 0x4896C0

static float chr_clip_cos = 0.15f;

/* ==== inlines ==== */
static inline float fastInvSqrt(float d) {
    float x;
    asm volatile(
       "lui t7, 0x3f80;     \
        mtc1 t7, %0;        \
        nop;                \
        rsqrt.s %0, %0, %1; \
    " : "=f"(x): "f"(d));

    return x;
}

static inline void* mainRamPointer(void* addr) {
    return MAIN_RAM_POINTER(addr);
}

static inline int isInRange(int x, int low, int high) {
    if (x >= low && x < high)
        return TRUE;

    return FALSE;
}

static inline int isNpcKind(int kind) {  
    return isInRange(kind, LAU_CHARA_KIND, ENEMY_CHARA_KIND_START);
}

static inline int isEnemyKind(int kind) {
    return isInRange(kind, ENEMY_CHARA_KIND_START, OBJECT_SKELETAL_OUTDOOR_CHARA_KIND_START);
}

static inline int isWorldKind(int kind) {
    return isInRange(kind, OBJECT_ANIMATED_CHARA_KIND_START, OBJECT_G_CHARA_KIND_START);
}

/**
 * @bug! these last couple of inlines have undefined behavior in the v0.10
 * prototype. causes reads from uninitialized registers in
 * `sh2gfw_Exec_Character_Draw`, and `sh2gfw_Exec_Character_Draw_ShadowOnly`,
 * but seems to work as intended anyway.
 */
static inline int isInRangeBroken(int x, int low, int high) { if (x >= low && x <= high) return TRUE; }

static inline int isPlayerKind(int kind) {
    return isInRangeBroken(kind, LLL_JMS_CHARA_KIND, HHH_JMS_CHARA_KIND);
}

static inline int isWeaponKind(int kind) {
    return isInRangeBroken(kind, WEAPON_ID_START, RWEAPON_ID_END + 1);
}

/* ==== main functions ==== */
#line 88
static void Init_CheckDrawChara_Work(void) {
    // clipCS = screenZ / sqrt(hsx^2 + screenZ^2)
    vwGetViewPosition(CheckCD_W.camera_pos);
    sh2gde_getCameraDir(CheckCD_W.camera_dir);
    CheckCD_W.farz = Env_ctl.camera_parms2[2];
    CheckCD_W.scz = VbScreenInfo.scr_z;
    CheckCD_W.hsx = 2048.0f;
    CheckCD_W.clip_cs = CheckCD_W.scz * fastInvSqrt(CheckCD_W.hsx * CheckCD_W.hsx + CheckCD_W.scz * CheckCD_W.scz);
}

#line 112
static int Check_Draw_Chara(SubCharacter* scp) {
    sceVu0FVECTOR vec;
    sceVu0FVECTOR dir;
    float len;
    float inp;

    // always draw if clipping is off
    if (!sh2gfw_Get_ChrClip_FLG()) return TRUE;


    // certain character kinds & maps don't get clipped
    if (!sh2gfw_Check_ClipOKChar(scp)) return TRUE;

    shSubVector(vec, (float*) &scp->pos, CheckCD_W.camera_pos);
    
    // camera culling
    // here we clip objects that are far away
    #define CULL_DISTANCE           500.0f
    #define CHARACTER_CULL_DISTANCE 2000.0f
    len = shVectorLengthXyz(vec);
    
    if (len > CULL_DISTANCE + CheckCD_W.farz)
        // too far from the camera
        return FALSE;
    if (len < CHARACTER_CULL_DISTANCE) {
        // human characters have different culling depending on whether we are outside or not
        if (scp->kind < HUMAN_CHARACTER_MAX) { // @bug should be <= ?
            // normalize the vector (faster than reusing shNormalizeVector)
            sceVu0ScaleVector(vec, vec, 1.0f / len);

            inp = shVectorDotProductXyz(vec, CheckCD_W.camera_dir);
            
            // check if pointing away from the camera
            if (inp < chr_clip_cos) {
                if (BgIsOut(0)) return FALSE;
                return TRUE;
            }
            return TRUE;
        }
        return TRUE;
    }

    // non-character model clipping
    
    shNormalizeVector(vec, dir); // @bug??? the result is not used

    inp = shVectorDotProductXyz(dir, CheckCD_W.camera_dir);
    
    if (inp >= CheckCD_W.clip_cs) 
        // within view of the camera
        return TRUE;

    // pointing away from the camera
    return FALSE;


}

#line 199
static void sh2gfw_init_Chara_SyncCid(void) {

    memset(&Chr_SyncCid, 0, sizeof(Chr_SyncCid));
}

#line 215
void sh2gfw_set_d1cid(void) {
    Chr_SyncCid.SyncCid[Chr_SyncCid.page_id] = UniModelDW_Man.d1cid;
    
    Chr_SyncCid.page_id ^= 1; // flip double buffer page
    
    Chr_SyncCid.counter++;
}

#line 228
void sh2gfw_sync_d1cid(void) {
    #line 230
    if (Chr_SyncCid.counter >= 2) {
        // sync when we've flipped the page twice or more
        d1sSync(0, Chr_SyncCid.SyncCid[Chr_SyncCid.page_id]);
        
    #line 235
    } else return;



    #line 240
}

#line 251
static void sh2gfw_Draw_Character_Pre(void) {
    
    sh2gfw_init_Chara_SyncCid();
    
    
    
    
    
    sh2_Model_MakeMatrixParams();
    
    
    
    
    Model3DrawPre();
    
    
    
    
    
    sh2gfw_set_CommonCharacterLight();
    
    
    
    
    
    Init_CheckDrawChara_Work();
}

#line 318
static void sh2_CharacterDrawOne(void* vscp, Matrix4* ws_mat) {
    SubCharacterDisp* scp_d;
    SubCharacter* scp;
    Matrix4* mwm;
    int i;
    int n_skeletons;
    Matrix4* mat;
    shSkelton* sp;



    
    scp    = (SubCharacter*) vscp;
    mwm    = scp->mat;
    scp_d  = (SubCharacterDisp*) vscp;

    if (scp_d->models[0] == NULL || scp_d->work == NULL) {
        return;
    }
    sp = scp_d->anime.top;
    if (sp == NULL) return;
    
        
        
        
    n_skeletons = Model3NSkeletons(scp_d->models[0]);
    mat = (Matrix4*) Model3WorkMatrices(scp_d->work);
    for (i = 0; i < n_skeletons; i++) {
        mat[i] = sp->src_m;
        sp = sp->next;
    }
    
    
    Model3Draw_n(scp_d, scp_d->models[0], scp_d->work, mwm, ws_mat, 0);
}


#line 369
static void sh2gfw_Character_DrawOne(void* subchar, sh2gfw_ModelDraw_MAN* pMD, sceVu0FMATRIX wld_scr) {
    SubCharacter* pSubc;
    
    
    
    pSubc = (SubCharacter*) subchar;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    UniModelDW_Man = *pMD;
    UniModelDW_Man.nowtex = 0;
    UniModelDW_Man.testSubChar = pSubc;
    
    
    
    
    
    sh2gfw_change_lights(UniModelDW_Man.Model_Head);
    
    sh2gfw_sync_d1cid();
    
    sh2_CharacterDrawOne(pSubc, (Matrix4*) wld_scr);

    
}

#line 444
void sh2gfw_Exec_AnimeAndCollision(void) {
    // order of events:

    // 1. run collision, init battle, run character & enemy tasks
    // 2. execute all animations
    // 3. execute battle
    clFrameInitCollisionData();
    
    shBattleInit();
    
    shCharacterExecFunctionAll();
    
    enExecTask();
    
    clCollectCharaPosition();
    sh2gfw_Store_Perf2(*T0_COUNT, COLLISION_PERF_MD);
    
    shCharacterExecAnimeAll();
    sh2gfw_Store_Perf2(*T0_COUNT, ANIME_PERF_MD);
    
    shBattleExec();
    
    clBattleCheckExec();
    
    sh2gfw_Store_Perf2(*T0_COUNT, BATTLE_PERF_MD);

}

#line 473
void sh2gfw_Exec_Character_Draw(sceVu0FMATRIX wld_scr, int comm) {
    int i;
    int imax;
    sceVu0FVECTOR spot_pos;
    sceVu0FVECTOR spot_dir;
    sceVu0FVECTOR spot_pam;
    SubCharacter* scp;
    int ix;

    #line 483
    sh2gfw_Draw_Character_Pre();

    #line 498
    for (scp = sh2chara.head; scp != NULL; scp = scp->next) {
        
        if (scp->status & (1 << SCP_STATUS_BIT_4)) {
            imax = SH2_MODEL_DRAWWORK_COUNT - 16 /* @todo */;
            
            
            for (i = 0; i < imax; i++) {
            
                
                if (scp->kind != ModelDW_Man[i].chara_id) continue;
                
                
                if (Check_Draw_Chara(scp)) {
                    sh2gfw_Character_DrawOne(scp, &ModelDW_Man[i], wld_scr);
                

                    #line 522
                    if (comm && 
                        (isNpcKind(scp->kind)   ||
                         isEnemyKind(scp->kind) ||
                         isWorldKind(scp->kind))) {

                        #line 533
                        if (ModelDW_Man[i].pKg1Work != NULL) {

                            
                            ix = sh2gfw_Get_ShadowLight(0, spot_pos, spot_dir, spot_pam, scp);
                            if (ix>= 0) {
                                sh2shd_Draw_ShadowChar(scp, ModelDW_Man[i].pKg1Work, scp->kind, scp->id, ix, spot_pos, spot_dir, spot_pam);
                            }
                        }

                    #line 546
                    } else if (comm) {
                        if (isPlayerKind(scp->kind) || isWeaponKind(scp->kind)) {
                            Draw_Jms_Shadow(0, &ModelDW_Man[i], scp);
                        }
                    }
                }
            }
        }
    }
    ModelDrawPost();
    sh2gfw_Store_Perf2(*T0_COUNT, CHARACTER_DRAW_PERF_MD);
}

#line 566
void sh2gfw_Exec_Character_Draw_ShadowOnly(void) {
    int i;
    int imax;
    sceVu0FVECTOR spot_pos;
    sceVu0FVECTOR spot_dir;
    sceVu0FVECTOR spot_pam;
    SubCharacter* scp;
    int ix;

    #line 585
    for (scp = sh2chara.head; scp != NULL; scp = scp->next) {
        
        if (scp->status & (1 << SCP_STATUS_BIT_4)) {
            imax = SH2_MODEL_DRAWWORK_COUNT - 16 /* @todo */;
            
            
            for (i = 0; i < imax; i++) {
            
                
                if (scp->kind != ModelDW_Man[i].chara_id) continue;
                
                
                if (Check_Draw_Chara(scp)) {
                






                    if ((isNpcKind(scp->kind)   ||
                         isEnemyKind(scp->kind) ||
                         isWorldKind(scp->kind))) {


                        if (ModelDW_Man[i].pKg1Work != NULL) {

                            ix = sh2gfw_Get_ShadowLight(1, spot_pos, spot_dir, spot_pam, scp);
                            if (ix>= 0) {
                                sh2shd_Draw_ShadowChar(scp, ModelDW_Man[i].pKg1Work, scp->kind, scp->id, ix, spot_pos, spot_dir, spot_pam);
                            }
                        }
                        continue;
                    }
                    if (isPlayerKind(scp->kind) || isWeaponKind(scp->kind)) {
                        Draw_Jms_Shadow(1, &ModelDW_Man[i], scp);
                    }
                }
            }
        }
    }

}


#line 803
int sh2_Model_SyncOT(void* pktop) {
    
    sh2gfw_ModelDraw_MAN* pMD = &UniModelDW_Man;
    int d1cid;
    int i;
    int id;
    if (pMD->TB_change_VU0num) {
        
        
        
        for (i = -1; i < pMD->TB_change_VU0num - 1; i++) {
            
            id = pMD->TB_change_VU0num + i + pMD->TB_change_VU1num;
            
            d1cid = sh2gfw_Thr_d1d2SyncKick(
                mainRamPointer(pktop),
                pMD->chr_cid[id],
                pMD->chr_slotid[id]
            );
        }
    
    } else {
    
        d1cid = d1cSend(mainRamPointer(pktop));
    }
   
    pMD->d1cid = d1cid;

    return d1cid;
}

int sh2_Model_DummySyncOT(void) {
    int d1cid;
    sh2gfw_ModelDraw_MAN* pMD = &UniModelDW_Man;
    Q_WORDDATA* qwd = UNCACHED_POINTER(dummy_OTFake_packet);
    int i; /* r17 */ int id = 0;
    SET_DMATAG(qwd, id, DMAcnt | 2, 0, SCE_VIF1_SET_FLUSH(0), SCE_VIF1_SET_DIRECT(2, 0));
    SET_GIFTAG(qwd, id, SCE_GIF_SET_TAG(1, SCE_GS_TRUE, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    SET_ADDRESS_DATA(qwd, id, SCE_GS_TEXFLUSH, 0);
    qwd[id].ui32[0] = DMAend; qwd[id].ui32[1] = 0; qwd[id].ul64[1] = 0;



    
    if (pMD->TB_change_VU0num) {
        
        
        
        for (i = -1; i < pMD->TB_change_VU0num - 1; i++) {

            
            id = pMD->TB_change_VU0num + i + pMD->TB_change_VU1num;

            
            d1cid = sh2gfw_Thr_d1d2SyncKick(
                dummy_OTFake_packet,
                pMD->chr_cid[id],
                pMD->chr_slotid[id]
            );
        }
        pMD->d1cid = d1cid;
    }

    return pMD->d1cid;
}

int sh2gfw_get_ModelChangeTB(int texno) {
    return UniModelDW_Man.TB_change_VU1[texno];
}

int sh2gfw_get_ModelIndexTB(int texno) {
    return UniModelDW_Man.TB_index_VU1[texno];
}

void sh2gfw_Thr_Chracter_d1d2SyncKick(void* pktop, int index) {
    sh2gfw_Thr_d1d2SyncKick(mainRamPointer(pktop), UniModelDW_Man.chr_cid[index], UniModelDW_Man.chr_slotid[index]);

}

int sh2gfw_get_Charaid(void) {
    return UniModelDW_Man.chara_id;

}

int sh2gfw_get_TBChangeVU1num(void) {
    return UniModelDW_Man.TB_change_VU1num;

}

void sh2gfw_set_CharaD1CID(int cid) {
    UniModelDW_Man.d1cid = cid;

}

void sh2gfw_SetNoise_CharaTexture(int charaid) {
    int i;  
    sh2gfw_Model_Header* sMH; sh2gfw_ModelDraw_MAN* pMD;
    pMD = sh2gfw_Get_pMD(charaid);
    
    if (pMD != NULL) {
        sMH = pMD->pModel_Header;
        for (i = 0; i < sMH->texnum; i++) {
            
            sh2gfw_Change_TexBody(pMD->pTexMAN[i], CalcTex_buffer);
        }   
    }
}

void sh2gfw_RemoveNoise_CharaTexture(int charaid) {
    int i;  
    sh2gfw_Model_Header* sMH; sh2gfw_ModelDraw_MAN* pMD;
    pMD = sh2gfw_Get_pMD(charaid);
    
    if (pMD != NULL) {
        sMH = pMD->pModel_Header;
        
        for (i = 0; i < sMH->texnum; i++) {            
            
            sh2gfw_Reset_TexBody(pMD->pTexMAN[i]);
        }   
    }
}
