#include "sh2_common.h"
#include "GFW/sh2gfw_structs.h"
#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2gfw_read_process.h"
#include "GFW/gfw_test/sh2_dmachain_regist.h"

extern u_int SH2GFW_MF_LOAD_HEAD __attribute__((section(".vutext"))); // size: 0x4, address: 0x299410

#define SET_DMA_CNT(qwd) \
do {                                              \
    (qwd)->ul128 = 0;                             \
    (qwd)->ui32[0] = DMAcnt;                      \
} while (0)

#define SET_QWORD_INVERTED(qwd, i0, i1, i2, i3) do {       \
    (qwd)->ui32[3] = i0;                          \
    (qwd)->ui32[2] = i1;                          \
    (qwd)->ui32[1] = i2;                          \
    (qwd)->ui32[0] = i3;                          \
} while (0)

static inline void shDMAcnt(Q_WORDDATA* qwd) {
    SET_DMA_CNT(qwd);
    qwd->ui32[3] = SCE_VIF1_SET_FLUSH(0);
}

static inline void shScratchpad(Q_WORDDATA* qwd, u_int scratch) {
    qwd->ui32[0] = scratch; 
    qwd->ui32[1] = SCE_VIF1_SET_NOP(0);
    qwd->ul64[1] = SCE_VIF1_SET_NOP(0);
}

#line 41
void sh2gfw_registDrawTag(Q_WORDDATA** ppqwd, u_int addr, u_int tagtail, u_int itnum) {
    Q_WORDDATA* qwd = *ppqwd;
    Q_WORDDATA* pushad; // @note not used
    #line 54
    SET_QWORD(qwd, DMAnext, addr, SCE_VIF1_SET_MARK(itnum & 0xFFFF, 0), 0); qwd++;
    SET_QWORD(qwd, DMAcnt | 2, 0, SCE_VIF1_SET_FLUSH(0), DMAcall | 2);      qwd++;
    SET_QWORD_INVERTED(qwd, 0, 14, DMAcnt, 0x8001);                         qwd++;
    qwd->ul64[1] = 15;
    qwd++;
   
    *ppqwd = qwd;
    
    
    qwd = (Q_WORDDATA*) (addr + (tagtail * 0x10));
    
    
    
    
    shScratchpad(qwd, SCRATCHPAD_START);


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
    SET_QWORD(qwd, DMAcall, (u_int) &SH2GFW_MF_LOAD_HEAD, SCE_VIF1_SET_BASE(sh2gfw_get_VuBase(0), 0), SCE_VIF1_SET_OFFSET(sh2gfw_get_VuOffset(0), 0)); qwd++;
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

    shDMAcnt(qwd);
    qwd++;
    shRefStcyclUnpack(qwd, REF_ADDR(pB_man->Local_World), 0, 12, 1, 1);
    qwd++;
    shMscal(qwd, 14);
    qwd++;
    
    
    *ppqwd = qwd;
}

#line 211
void sh2gfw_regist_BLOCKLIGHTS(sh2gfw_BLOCK_MAN* pB_man, Q_WORDDATA** ppqwd) {
    Q_WORDDATA* qwd = *ppqwd;

    
    shDMAcnt(qwd);
    qwd++;
    
    
    
    shRefStcyclUnpack(qwd, REF_ADDR(&pB_man->blk_LightData), 40, 18, 1, 1);

    
    *ppqwd = qwd + 1;
}
