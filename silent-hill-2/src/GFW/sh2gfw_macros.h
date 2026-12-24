#ifndef SH2GFW_MACROS_H
#define SH2GFW_MACROS_H

#include "sce/libvifpk.h"

#define SET_DMATAG(qwd, id, i0, i1, i2, i3)       \
do {                                              \
    (qwd + (id))->ui32[0] = i0;                   \
    (qwd + (id))->ui32[1] = i1;                   \
    (qwd + (id))->ui32[2] = i2;                   \
    (qwd + (id))->ui32[3] = i3;                   \
    (id)++;                                       \
} while (0)
#define SET_QWORD_U32(qwd, id, i0, i1, i2, i3)    \
do {                                              \
    (qwd + (id))->ui32[0] = i0;                   \
    (qwd + (id))->ui32[1] = i1;                   \
    (qwd + (id))->ui32[2] = i2;                   \
    (qwd + (id))->ui32[3] = i3;                   \
    (id)++;                                       \
} while (0)
#define WRITE_QWORD_U64(qwd, i0, i1)              \
do {                                              \
    (qwd)->ul64[0] = i0;                          \
    (qwd)->ul64[1] = i1;                          \
    (qwd)++;                                      \
} while (0)
#define SET_QWORD_U64(qwd, i0, i1)                \
do {                                              \
    (qwd)->ul64[0] = i0;                          \
    (qwd)->ul64[1] = i1;                          \
} while (0)
#define SET_GIFTAG_QWD(qwd, ul0, ul1)             \
do {                                              \
    (qwd)->ui32[3] = (u_long) ul1 >> 0x20;        \
    (qwd)->ui32[2] = ul1;                         \
    (qwd)->ui32[1] = (u_long) ul0 >> 0x20;        \
    (qwd)->ui32[0] = ul0;                         \
} while (0)
#define SET_GIFTAG(qwd, id, ul0, ul1)             \
do {                                              \
    (qwd + (id))->ui32[3] = (u_long) ul1 >> 0x20; \
    (qwd + (id))->ui32[2] = ul1;                  \
    (qwd + (id))->ui32[1] = (u_long) ul0 >> 0x20; \
    (qwd + (id))->ui32[0] = ul0;                  \
    (id)++;                                       \
} while (0)
#define SET_ADDRESS_DATA(qwd, id, address, data)  \
do {                                              \
    (qwd + (id))->ul64[1] = address;              \
    (qwd + (id))->ul64[0] = data;                 \
    (id)++;                                       \
} while (0)
#define SET_DMA_RET(qwd) \
do {                                              \
    (qwd)->ul128 = 0;                             \
    (qwd)->ui32[0] = DMAret;                      \
} while (0)
#define SET_DMA_END(qwd)                          \
do {                                              \
    (qwd)->ul128 = 0;                             \
    (qwd)->ui32[0] = DMAend;                      \
} while (0)

#define REF_ADDR(x) ((u_int) (x) & 0x7fffffff)

/**
 * from ee/sample/graphics/framework/general/packbuf.h
 */

static inline void shDmaRef(Q_WORDDATA* curr, u_int src_addr ,u_int size) {
    curr->ui32[0] = DMAref | size; 
    curr->ui32[1] = src_addr; 
    curr->ui32[2] = SCE_VIF1_SET_NOP(0); 
    curr->ui32[3] = SCE_VIF1_SET_NOP(0);
}

static inline void shAddStcycl(Q_WORDDATA* curr, u_int field, u_int wl, u_int cl) {
    curr->ui32[field] = SCE_VIF1_SET_STCYCL(wl, cl, 0);
}

static inline void shAddUnpack(Q_WORDDATA* curr, u_int field, u_int dest_addr, u_int size){
    curr->ui32[field] = SCE_VIF1_SET_UNPACK(dest_addr, size, SCE_VIF_UPK_V4_32, 0);
}

static inline void shRefStcyclUnpack(Q_WORDDATA* curr, u_int  src_addr, u_int  dest_addr, u_int size, u_int wl, u_int cl) {
    shDmaRef(curr, src_addr, size); 
    shAddStcycl(curr, 2, wl, cl); 
    shAddUnpack(curr, 3, dest_addr, size);
}

static inline shMscal(Q_WORDDATA* qwd, u_int start) {
    qwd->ui32[0] = DMAcnt | 0;
    qwd->ui32[1] = 0;
    qwd->ui32[2] = SCE_VIF1_SET_MSCAL(4, 0);
    qwd->ui32[3] = SCE_VIF1_SET_NOP(0);
}
#define SH_GIF_SET_XYZ3 SH_GIF_SET_XYZ
#define SH_GIF_SET_XYZ2 SH_GIF_SET_XYZ
#define SH_GIF_SET_XYZ(qw, idx, x, y, z, e) \
	(qw)[idx].ul64[0] = ((u_long)(x) | ((u_long)(y) << 32)); (qw)[idx++].ul64[1] = (((u_long)(z) << 4) | ((u_long)(e) << 47)) 

#define SH_GIF_PACK_XY(x, y) ((u_long)(x) | ((u_long)(y) << 32))
#define SH_GIF_PACK_UV(u, v) ((u_long)(u) | ((u_long)(v) << 32))

#endif // SH2GFW_MACROS_H
