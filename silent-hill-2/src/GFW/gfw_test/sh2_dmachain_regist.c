#include "sh2_common.h"
#include "GFW/sh2gfw_structs.h"
#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2gfw_read_process.h"
#include "GFW/gfw_test/sh2_dmachain_regist.h"

extern u_int SH2GFW_MF_LOAD_HEAD __attribute__((section(".vutext"))); // size: 0x4, address: 0x299410

#line 41
void sh2gfw_registDrawTag(Q_WORDDATA** ppqwd, u_int addr, u_int tagtail, u_int itnum) {
    Q_WORDDATA* qwd = *ppqwd;
    Q_WORDDATA* pushad; // @note not used
    #line 54
    qwd->ui32[0] = DMAnext;    qwd->ui32[1] = addr; qwd->ui32[2] = (itnum & 0xFFFF) | 0x07000000; qwd->ui32[3] = 0;           qwd++;
    qwd->ui32[0] = DMAcnt | 2; qwd->ui32[1] = 0;    qwd->ui32[2] = 0x11000000;                    qwd->ui32[3] = DMAcall | 2; qwd++;
    qwd->ui32[3] = 0;          qwd->ui32[2] = 14;   qwd->ui32[1] = DMAcnt;                        qwd->ui32[0] = 0x8001;      qwd++;
    qwd->ul64[1] = 15;
    qwd++;
   
    *ppqwd = qwd;
    
    
    qwd = (Q_WORDDATA*) (addr + (tagtail * 0x10));
    
    
    
    
    qwd->ui32[0] = SCRATCHPAD_START; qwd->ui32[1] = 0; qwd->ul64[1] = 0;


}

#line 77
void sh2gfw_setEND_chain(Q_WORDDATA** ppqwd) {
    Q_WORDDATA* qwd = *ppqwd;
    
    qwd->ui32[0] = SCRATCHPAD_START; 
    qwd->ui32[1] = 0; 
    qwd->ul64[1] = 0; 

    *ppqwd = ++qwd;

}

#line 94
void kari_sh2gfw_VUMICRO_registchain(Q_WORDDATA** ppcurr) {
    Q_WORDDATA* qwd = *ppcurr;
    #line 110
    qwd->ui32[0] = DMAcall; qwd->ui32[1] = (u_int) &SH2GFW_MF_LOAD_HEAD; qwd->ui32[2] = (sh2gfw_get_VuBase(0) | 0x03000000); qwd->ui32[3] = (sh2gfw_get_VuOffset(0) | 0x02000000); qwd++;
    *ppcurr = qwd;

}

#line 142
void sh2gfw_VUMATIRICES_registchain(sh2gfw_VU_PARMS* VU1_PARMS, Q_WORDDATA** ppcurr) {
    Q_WORDDATA* qwd = *ppcurr;
    
    
    shRefStcyclUnpack(qwd, REF_ADDR(VU1_PARMS), 16, 16, 1, 1);
    *ppcurr = qwd + 1;
}

#line 154
void sh2gfw_VUGSREGS_registchain(sh2gfw_VU_PARMS* VU1_PARMS, Q_WORDDATA** ppcurr) {
    Q_WORDDATA* qwd = *ppcurr;


    
    
    
    
    shRefStcyclUnpack(qwd, REF_ADDR(&VU1_PARMS->GifTag_mskNORMAL), 58, 8, 1, 1);

    *ppcurr = qwd + 1;
}

#line 193
void sh2gfw_regist_BLOCKMATRICES(sh2gfw_BLOCK_MAN* pB_man, Q_WORDDATA** ppqwd) {
    Q_WORDDATA* qwd = *ppqwd;

    qwd->ul128 = 0; qwd->ui32[0] = DMAcnt; qwd->ui32[3] = 0x11000000; qwd++;
    
    shRefStcyclUnpack(qwd, REF_ADDR(pB_man->Local_World), 0, 12, 1, 1);
    qwd++;
    shMscal(qwd, 14);
    qwd++;
    
    
    *ppqwd = qwd;
}

#line 211
void sh2gfw_regist_BLOCKLIGHTS(sh2gfw_BLOCK_MAN* pB_man, Q_WORDDATA** ppqwd) {
    Q_WORDDATA* qwd = *ppqwd;

    
    qwd->ul128 = 0; qwd->ui32[0] = DMAcnt; qwd->ui32[3] = 0x11000000; qwd++;
    
    
    
    
    shRefStcyclUnpack(qwd, REF_ADDR(&pB_man->blk_LightData), 40, 18, 1, 1);

    
    *ppqwd = qwd + 1;
}
