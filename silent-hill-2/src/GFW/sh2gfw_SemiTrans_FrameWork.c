#include "sh2_common.h"
#include "ee.h"
#include "gs.h"
#include "sce/eeregs.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "Fog/spkTexMan.h"
#include "Fog/spack.h"
#include "SH2_common/pad.h"
#include "sh2shd/sh2shd_macros.h"
#include "Chacter_Draw/vifot/sh_kt_pkbuf.h"
#include "Chacter_Draw/vifot/sh_kt_vif1pkbuf.h"
#include "DBG/sh2gfw_SyncDBG.h"
#include "DBG/shDBG_fontHandle.h"
#include "GFW/sh2gfw_blockman.h"
#include "GFW/sh2gfw_alltexman.h"
#include "GFW/sh2gfw_Texpacket.h"
#include "GFW/sh2gfw_SemiTrans_FrameWork.h"

static SemiTrans_SprWork* St_SprW = (SemiTrans_SprWork*) (SCRATCHPAD_START + 0x2000); // size: 0x4, address: 0x348010

/* should be moved to sh2gfw_globaldef or sh2gfw_structs */
extern int SH2GFW_MF_vu0_Day_load_head __attribute__((section(".vutext")));  // size: 0x4, address: 0x2A2F70
extern int SH2GFW_MF_vu0_Night_load_head __attribute__((section(".vutext")));  // size: 0x4, address: 0x2A38E0
extern sh2gfw_VU_PARMS VU1_PARMS;  // size: 0x310, address: 0xE49280
extern sh2gfw_TRANS_MAN sh2_TR_MAN; // size: 0x250, address: 0xE498F0
extern sh2gfw_BLOCK_MAN b_man[6]; // size: 0x4B60, address: 0xE49B40

static int vu0tospr_page = 0; // size: 0x4, address: 0x11B67D0
static int pktmp_page = 0; // size: 0x4, address: 0x11B67D8
static sh2gfw_Vu0_TransMan Vu0TrMan; // size: 0x1C, address: 0x11B6970
static int Spr_WorkTop; // size: 0x4, address: 0x11B6960
static sh2gfw_Vif1Pkbuf NoSortPkbuf;  // size: 0x10, address: 0x11B6950

static void Init_Vu0TrMan(void* pk);
static void Vu0Kick(void* tag);
static void Init_Vu04SemiTrans(int unused /* not found in DWARF */); 
static void SetDrawParmsToVu0(sh2gfw_BLOCK_MAN* pB_man);
static int Kick_Vu0TransCalcPacket(void);
static void MakePacketTemplate(sh2gfw_TexMAN* pT);
static void TrimSet_Packet_SprtoMemBuff(void);
static void* spkSetFakeData128(int dlen);
static void spkSetData128P(u_long128* dat);
static u_long128 sh2_PMAXW(u_long128 rs, u_long128 rt);
static void Transfer_Vu0toSpr(void);
static int Change_Vu0CalcMode(void);
static int CheckGeom(sh2gfw_BLOCK_MAN* pB_m);
static int Check_ViewClip(sh2gfw_BLOCK_MAN* pB_man, int gid, int divflg);
static int Next_Info(void);
static void Exec_Calc_Sort(void* pTexMAN);
static void sh2gfw_Draw_SemiTexUsing(sh2gfw_BLOCK_MAN* pB_man);
static int Check_UseTransTex(void);


#line 138
static void Init_Vu0TrMan(void* pk) {
    
    memset(&Vu0TrMan, 0, sizeof(Vu0TrMan));
    Vu0TrMan.Qaddr = pk;
    Vu0TrMan.Qbase = pk;
    Vu0TrMan.Qinfo = pk;
}

#line 155
static void Vu0Kick(void* tag) {
    BLOCK_WHILE(*D0_CHCR & VIF0_STAT_VSS_M);
    
    *D0_TADR = (int) MAIN_RAM_POINTER(tag);
    *D0_QWC = D_QWC_QWC_O;
    *D0_CHCR = (1 << D_CHCR_STR_O) | (1 << D_CHCR_TTE_O) | (1 << D_CHCR_MOD_O) | (1 << D_CHCR_DIR_O);



}

#line 190
void sh2gfw_Init_NoSortPkbuf(void) {

    memset(NoSortPkbuf, 0, sizeof(NoSortPkbuf));
    
    
    NoSortPkbuf.pkTop = ktVif1PkBufNext();
    SyncDCache(NoSortPkbuf.pkTop, (char*) NoSortPkbuf.pkTop + 0x20000);
    InvalidDCache(NoSortPkbuf.pkTop, (char*) NoSortPkbuf.pkTop + 0x20000);
    
    NoSortPkbuf.pkTop = (void*) UNCACHED(NoSortPkbuf.pkTop);
    NoSortPkbuf.pTail = NoSortPkbuf.pkTop;




}

static inline sh2SetQword(Q_WORDDATA* qwd, u_int first, u_int second, u_int third, u_int fourth, u_int fifth, u_int sixth) {
    qwd->ui32[0] = first;
    qwd->ui32[1] = REF_ADDR(second);
    qwd->ui32[2] = third;
    qwd->ui32[3] = fourth;
    qwd->ui32[2] = fifth;
    qwd->ui32[3] = sixth;
}


static inline sh2SetQword2(Q_WORDDATA* qwd, u_int first, u_int second, u_int third, u_int fourth) {
    qwd->ui32[0] = first;
    qwd->ui32[1] = REF_ADDR(second);
    qwd->ui32[2] = third;
    qwd->ui32[3] = fourth;
}

#line 283
static void Init_Vu04SemiTrans(int unused /* not found in DWARF */) {
    static Q_WORDDATA LoadVu0[8]; // @ 0x011B68D0
    Q_WORDDATA* qwd;
    
    qwd = LoadVu0;
    
    
    
    
    if (sh2gfw_Get_NightOrDay() != 0) {
        qwd->ui32[1] = (int) &SH2GFW_MF_vu0_Night_load_head;
    } else {
        qwd->ui32[1] = (int) &SH2GFW_MF_vu0_Day_load_head;
    }
    qwd->ui32[0] = DMAcall;
    qwd->ui32[2] = 0;
    qwd->ui32[3] = 0;
    
    
    qwd++;
    sh2SetQword(qwd, DMAref | 16, (u_int) &VU1_PARMS, 0, 0, SCE_VIF1_SET_STCYCL(1, 1, 0), SCE_VIF1_SET_UNPACK(16, 16, 12, 0));
    
    
    qwd++;
    sh2SetQword(qwd, DMAref | 10, (u_int) &VU1_PARMS.GifTag_mskRGB, 0, 0, SCE_VIF1_SET_STCYCL(1, 1, 0), SCE_VIF1_SET_UNPACK(56, 10, 12, 0));
    qwd++;
    qwd->ul128 = 0;
    qwd->ui32[0] = DMAend;
    qwd++;
    SyncDCache(LoadVu0, qwd);
    Vu0Kick(LoadVu0);
}

#line 343
static void SetDrawParmsToVu0(sh2gfw_BLOCK_MAN* pB_man) {
    static Q_WORDDATA LoadMatrixVU0[8]; // @ 0x011B6850
    Q_WORDDATA* qwd; // r6

    
    qwd = LoadMatrixVU0;
    
    
    
    
    
    
    
    

    
    sh2SetQword(qwd, DMAref | 12, (u_int) &pB_man->Local_World, 0, 0, SCE_VIF1_SET_STCYCL(1, 1, 0), SCE_VIF1_SET_UNPACK(0, 12, 12, 0));

    
    
    
    
    qwd++;
    sh2SetQword(qwd, DMAref | 18, (u_int) &pB_man->blk_LightData, 0, 0, SCE_VIF1_SET_STCYCL(1, 1, 0), SCE_VIF1_SET_UNPACK(40, 18, 12, 0));
    
    
    qwd++;
    sh2SetQword2(qwd, DMAcnt, 0, SCE_VIF1_SET_MSCAL(4, 0) ,0);
    qwd++;
    qwd->ul128 = 0;
    qwd->ui32[0] = DMAend;
    
    qwd->ui32[2] = SCE_VIF0_SET_STCYCL(2, 2, 0);
    qwd++;
    SyncDCache(LoadMatrixVU0, qwd);
    
    Vu0Kick(LoadMatrixVU0);
    
}

#line 394
static int Kick_Vu0TransCalcPacket(void) {
    Q_WORDDATA* qwd = Vu0TrMan.Qaddr;



    
    BLOCK_WHILE(*D0_CHCR & VIF0_STAT_VSS_M);

    BLOCK_WHILE(*VIF0_STAT & (VIF0_STAT_VPS_M | VIF0_STAT_FQC_M));
    
    
    
    
    *D0_QWC = D_QWC_QWC_O;
    *(Q_WORDDATA**) D0_TADR = qwd;
    qwd++;
    Vu0TrMan.Qaddr = qwd + 1;
    
    Vu0TrMan.tsleng[vu0tospr_page] = qwd->ui32[1];

    
    
    BLOCK_WHILE(*D9_CHCR & VIF0_STAT_VSS_M);
    *D0_CHCR = (1 << D_CHCR_STR_O) | (1 << D_CHCR_TTE_O) | (1 << D_CHCR_MOD_O) | (1 << D_CHCR_DIR_O);
    
    
    
    
    
    vu0tospr_page ^= 1;
    
    
    
    return qwd->uc8[3] & 1;


}

#line 441
static void MakePacketTemplate(sh2gfw_TexMAN* pT) {
    Q_WORDDATA* worktop;
    SH2_SemiTrans_Triangle* stg;
    u_long128* ul;

    St_SprW->info = *(worktop = Vu0TrMan.Qinfo);
    stg = St_SprW->sstg;
    ul = sh2gfw_Get_RegTEX0(pT, St_SprW->info.us16[0], 1);
    
    
    
    
    stg->tex0.ul128 = *ul;
    
    
    
    stg->alpha.ul64[1] = SCE_GS_ALPHA_1; stg->alpha.ul64[0] = SCE_GS_SET_ALPHA_1(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 128);
    stg->giftag.ul64[1] = GIF_REGLIST(SCE_GIF_PACKED_AD, SCE_GIF_PACKED_AD, SCE_GS_ST, SCE_GS_RGBAQ, SCE_GS_XYZF2, SCE_GS_ST, SCE_GS_RGBAQ, SCE_GS_XYZF2, SCE_GS_ST, SCE_GS_RGBAQ, SCE_GS_XYZF2);
    
    stg->giftag.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRI, /* GOURAUD */ SCE_GS_TRUE, /* Texture Mapping */ SCE_GS_TRUE, /* FOG */ SCE_GS_TRUE, /* Alpha Blend */ SCE_GS_TRUE, 0, 0, 0, 0), SCE_GIF_PACKED, 11);
    

    
    


    St_SprW->sstg[1] = *stg;

}

#line 586
static void TrimSet_Packet_SprtoMemBuff(void) {
    // top0 should go here but for some reasons mismatches if placed here
    Q_WORDDATA* top1;
    Q_WORDDATA* top2;
    Q_WORDDATA maxw;
    int i;
    int tsleng;
    SH2_SemiTrans_Triangle* stg = St_SprW->sstg;
    SH2_SemiTrans_Triangle* pkSpr;
    Q_WORDDATA* top0;
    top0 = (Q_WORDDATA*) (Spr_WorkTop + 0x60);
    top1 = (Q_WORDDATA*) (top0 - 3);
    top2 = (Q_WORDDATA*) (top0 - 6);

    
    
    

    tsleng = Vu0TrMan.tsleng[vu0tospr_page];
    
    
    
    
    
    
    
    
    
    
    for (i = 2; i < tsleng; i++, top0 += 3) {
        
        if (!(top0->ui32[11] & (1 << 15))) {
            
            
            
            
            maxw.ul128 = sh2_PMAXW(top0->ul128, top1->ul128);
            maxw.ul128 = sh2_PMAXW(maxw.ul128, top2->ul128);
            
            pkSpr = &stg[pktmp_page ^= 1];
            
            
            
            spkOpenGiftag(pkSpr, maxw.ui32[3], 3);
            
            
            
            
            
            
            spkSetData128P(&pkSpr->tex0);
            spkSetData128P(&pkSpr->alpha);
            
            
            
            
            
            
            
            do {
            } while (*D8_CHCR & VIF0_STAT_VSS_M);

            *D8_SADR = (int) top2 & 0x7FFF;
            *D8_QWC = 9;
            
            *D8_MADR = (int) MAIN_RAM_POINTER(spkSetFakeData128(9));
            
            *D8_CHCR = D_CHCR_STR_M;
            
            
            spkCloseGiftag();
        }
    
        
        top2 = top1;
        top1 = top0;
    }
    
    
    
}

#line 168 // line numbers broken
static void* spkSetFakeData128(int dlen)  {
    void* top = MAIN_RAM_POINTER(spack.pos);
    spack.pos += dlen * 2;
    return top;
}


#line 159 // line numbers broken
static void spkSetData128P(u_long128* dat)  {
    *((u_long128*) spack.pos)++ = *dat;
}


#line 564 // line numbers broken
static u_long128 sh2_PMAXW(u_long128 rs, u_long128 rt) {
    u_long128 rd;
    asm volatile ("pmaxw %0, %1, %2" : "=r" (rd) : "r"(rs), "r"(rt));
    return rd;
}

#line 729
static void Transfer_Vu0toSpr(void) {
    int work_sadr = vu0tospr_page << 12;

    Spr_WorkTop = work_sadr + DMAend;

    
    
    BLOCK_WHILE(*D0_CHCR & VIF0_STAT_VSS_M);
    
    BLOCK_WHILE(*VIF0_STAT & (VIF0_STAT_FQC_M | VIF0_STAT_VPS_M));
    
    
    
    
    BLOCK_WHILE(*D9_CHCR & VIF0_STAT_VSS_M);
    
    *D9_SADR = work_sadr;
    *D9_MADR = 0x11004920;
    *D9_QWC = 0x6E;
    
    *D9_CHCR = D_CHCR_STR_M | D_CHCR_DIR_M;







}

static int Vu0ModeBuffer; // size: 0x4, address: 0x11B6840

#line 774
static int Change_Vu0CalcMode(void) {
    static Q_WORDDATA Vu0_pkbuf[4] __attribute__((aligned(64))); // @ 0x011B6800
    Q_WORDDATA* qwd = Vu0TrMan.Qaddr;
    Q_WORDDATA* pK;
    int mode;


    
        
    Vu0TrMan.Qaddr = qwd + 1;
    
    Vu0TrMan.Qinfo = qwd;
    
    
    if (Vu0ModeBuffer == qwd->uc8[2]) return 1;

    
    
    
    
    
    
    pK = (Q_WORDDATA*) ((int) Vu0_pkbuf | DMAnext);
    pK->ui32[0] = DMAend;
    pK->ui32[1] = 0;
    pK->ui32[2] = SCE_VIF0_SET_STCYCL(2, 2, 0);
    
    
    switch (qwd->uc8[2]) {
        case 8:
    
            
            
            
            pK->ui32[3] = SCE_VIF1_SET_MSCAL(6, 0);
            Vu0ModeBuffer = 8;
            break;
        case 9:
            pK->ui32[3] = SCE_VIF1_SET_MSCAL(8, 0);
            Vu0ModeBuffer = 9;
            break;
        default:
        case 0:
            
            pK->ui32[3] = SCE_VIF1_SET_MSCAL(2, 0);
            Vu0ModeBuffer = 0;
            break;
    }
    
    
    
    BLOCK_WHILE(*D0_CHCR & VIF0_STAT_VSS_M);
    
    BLOCK_WHILE(*VIF0_STAT & (VIF0_STAT_FQC_M | VIF0_STAT_VPS_M));
    
    Vu0Kick(Vu0_pkbuf);
    
    
    return 1;

}

#line 869
static int CheckGeom(sh2gfw_BLOCK_MAN* pB_m) {
    Q_WORDDATA* qif = Vu0TrMan.Qinfo;
    int divflg;


    divflg = pB_m->pB_H->divflg;
    
    while (Check_ViewClip(pB_m, qif->us16[2], divflg) == 0) {
        
        qif = (Q_WORDDATA*) qif->ui32[2];
        
        
        if (qif->ui32[0] == -1) {
        
            if (qif->ui32[1] == -1) return 0;
            
            Vu0TrMan.Qinfo = ++qif;
            Vu0TrMan.Qaddr = qif;
        }
    }
            

    
    Vu0TrMan.Qinfo = qif;
    Vu0TrMan.Qaddr = qif;
    
    return 1;
    
}

#line 839 // line numbers broken
static int Check_ViewClip(sh2gfw_BLOCK_MAN* pB_man, int gid, int divflg) {
    u_char* taif;
    int ret;
    
    if (gid & 0x100) {
        
        
        
        
        
        ret = pB_man->ObjCondition & (1 << (gid & 0xFF));}
    
    else if (divflg != 0) {
        taif = pB_man->tileViewClipInfo;
        
        
        taif = (u_char*) pB_man->tileViewClipInfo;
        taif += gid;
        ret = *taif - 16;
    }
        
        
    
    
    else ret = 1;
    return ret;
}

#line 901
static int Next_Info(void) {
    Q_WORDDATA* qif = Vu0TrMan.Qinfo;
    qif = (Q_WORDDATA*) qif->ui32[2];
    if (qif->ui32[0] == -1) qif++;
    Vu0TrMan.Qinfo = qif;
    
    
    return qif->ui32[-3];
}

#line 921
static void Exec_Calc_Sort(void* pTexMAN) {
    int flg;
    flg = Kick_Vu0TransCalcPacket();
    
    
    
    
    MakePacketTemplate(pTexMAN);

    while (flg == 0) {
        
        Transfer_Vu0toSpr();
        
        flg = Kick_Vu0TransCalcPacket();
        
        
        TrimSet_Packet_SprtoMemBuff();        
    }

    Transfer_Vu0toSpr();
    
    vu0tospr_page ^= 1;
    
    
    BLOCK_WHILE(*D9_CHCR & VIF0_STAT_VSS_M);
    
    TrimSet_Packet_SprtoMemBuff();
    
    
    
    
    BLOCK_WHILE(*D8_CHCR & VIF0_STAT_VSS_M);
}

#line 1005
static void sh2gfw_Draw_SemiTexUsing(sh2gfw_BLOCK_MAN* pB_man) {

    
    
    
    if ((pB_man->pKT_GTR != NULL) || (pB_man->pKT_LTR != NULL)) {
        
        SetDrawParmsToVu0(pB_man);
        #line 1074
        Vu0ModeBuffer = -1;
        
        
        
        
        
        if (pB_man->pKT_GTR != NULL) {
            
            Init_Vu0TrMan(pB_man->pKT_GTR);
            
            
            while (CheckGeom(pB_man) != 0) {
            
                Change_Vu0CalcMode();
                Exec_Calc_Sort(pB_man->pTexMAN[0]);
                if (Next_Info() == -1) break;
            }
        
        }

        if (pB_man->pKT_LTR == NULL) {
            return;
        }
        if (sh2_TR_MAN.p_TRTexMan == NULL) {
            return;
        }
        Init_Vu0TrMan(pB_man->pKT_LTR);
            
        
        while (CheckGeom(pB_man) != 0) {
        
            Change_Vu0CalcMode();
            Exec_Calc_Sort(sh2_TR_MAN.p_TRTexMan);
            if (Next_Info() == -1) break;
        }
    }


}

#line 1128
static int Check_UseTransTex(void) {
    int slot;
    int ret;
    int gbl; 
    int lca;

    lca = gbl = ret = 0;
    for (slot = 0; slot < 5; slot++) {
        if (b_man[slot].pB_H != 0) {
            gbl += b_man[slot].tr_gbl_gifnum;
            lca += b_man[slot].tr_gifnum;
        }
    }


    
    
    
    
    
    
    
    
    if (gbl != 0) ret |= 1;
    if (lca != 0) ret |= 2;
    
    return ret;
}

#line 1165
int sh2gfw_Draw_SemiTransBG(void) {

    
    int tnum = Check_UseTransTex();
    
    
    
    if (tnum & 1) {
    
        
        printf("Global_Semitrans Used!\n");
        ASSERT_ON_LINE(0, 1176);
    }
    
    
    
    
    
    
    
    
    
    if (tnum & 2) {
        int comid;
        int slotid;
        
        if (sh2_TR_MAN.p_TRTexMan != NULL) {
        
            
            sh2gfw_EnQue_spkTexture(sh2_TR_MAN.p_TRTexMan, &comid, &slotid);
        


        } else if ((shPadGetPort() == 2) || (shPadGetPort() == 3)) {
            char buf[16];
            
            
            
            sprintf(&buf, "%s", "No SemiTex!");
            shDBG_print_string(&buf, 8, 0x42);
        }
    }
    
    
    
    sh2gfw_Store_Perf2(*T0_COUNT, 4);
    
    if (tnum != 0) {
        int slot;
        
        
        
        Init_Vu04SemiTrans(0);
        
        
        sh2gfw_Init_NoSortPkbuf();
        
        for (slot = 0; slot < 5; slot++) {
            if (b_man[slot].pB_H != 0) {
                sh2gfw_Draw_SemiTexUsing(&b_man[slot]);
            }   
        }
    
    
    
    
    
    
    
    }
    
    
    sh2gfw_Store_Perf2(*T0_COUNT, 5);
    
    
    
    
    return tnum;
    
}
