#include "sh2_common.h"

#include "sce/libgraph.h"

#include "Chacter_Draw/vifot/sh_kt_vif1ot2.h"
#include "Chacter_Draw/sh2gfw_CharacterOT.h"

sh2gfw_CharacterOT_Man ChrOT_Man_dblbuf[2];
sh2gfw_CharacterOT_Man* pChrOT_Man;
CharacterOTBuffer CharacterOT_Data[2] __attribute__((aligned(128)));
static int otbuffer_page;

#line 64
void sh2gfw_AllInit_CharacterOT(void) {
    int i; // r16

    for (i = 0; i < 2; i++) {
        ktVif1Ot2* ot; // r2
        ot = &ChrOT_Man_dblbuf[i].vif1ot2;
        ktVif1Ot2Init(
            ot,
            6, ChrOT_Man_dblbuf[i].vif1ot2_top_1,
            6, ChrOT_Man_dblbuf[i].vif1ot2_top_2
        );
        ChrOT_Man_dblbuf[i].pp_top = ChrOT_Man_dblbuf[i].pp_end = CharacterOT_Data[i];
        
        ChrOT_Man_dblbuf[i].pp_max = ChrOT_Man_dblbuf[i].pp_top + sizeof(CharacterOT_Data[0]) / sizeof(u_long128);
        
        
        ChrOT_Man_dblbuf[i].buf_step = 0;
        ChrOT_Man_dblbuf[i].used_qwc = 0;
        ChrOT_Man_dblbuf[i].tmp_qwc = 0;
    }

}

#line 95
void sh2gfw_Init_CharacterOT(void) {
    ktVif1Ot2* ot; // r2
    pChrOT_Man = &ChrOT_Man_dblbuf[otbuffer_page];
    ot = &pChrOT_Man->vif1ot2;
    
    
    ktVif1Ot2Init(
        ot,
        6, pChrOT_Man->vif1ot2_top_1,
        6, pChrOT_Man->vif1ot2_top_2
    );
    pChrOT_Man->pp_top = pChrOT_Man->pp_end = CharacterOT_Data[otbuffer_page];
    pChrOT_Man->pp_max = pChrOT_Man->pp_top + sizeof(CharacterOT_Data[0]) / sizeof(u_long128);
    
    
    pChrOT_Man->buf_step = 0;
    pChrOT_Man->used_qwc = 0;
    pChrOT_Man->tmp_qwc = 0;
    
    otbuffer_page ^= 1;
}

#line 136
ktVif1Ot2* CharacterOt_KtVif1Ot2(void) {
    return &pChrOT_Man->vif1ot2;
}

#line 144
u_long128* CharacterOt_RequestPacket(int qwc) {
    u_long128* pp = pChrOT_Man->pp_end; // r2
    if (pp + qwc > pChrOT_Man->pp_max) {
        printf("CharacterOT: over\n");
        return NULL;
    }
    pChrOT_Man->pp_end += qwc;
    pChrOT_Man->used_qwc += qwc;
    return pp;
}

#line 159
void CharacterOt_Append(u_int depth, u_long128* packet) {
    ktVif1Ot2* ot = &pChrOT_Man->vif1ot2; // r2
    ktVif1Ot2Append(ot, depth, packet);
}

#line 177
int CharacterOt_IsEmpty(void) {
    return pChrOT_Man->used_qwc == pChrOT_Man->tmp_qwc;
}

#line 209
void CharacterOt_ExecPre(void) {
    ktVif1Ot2* ot = &pChrOT_Man->vif1ot2; // r2
    
    ktVif1Ot2KickPre(ot);

    #line 229
}

#line 242
int CharacterOt_ExecPost(void) {
    ktVif1Ot2* ot = &pChrOT_Man->vif1ot2; // r2
  
    #line 271
    sh2_Model_SyncOT(ot->top_2);

    #line 290
}
