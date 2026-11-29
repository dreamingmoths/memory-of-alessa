#ifndef EF_BROKEN_GLASS_H
#define EF_BROKEN_GLASS_H

#include "common.h"
#include "Effect/ef_common.h"

typedef struct EfctBrokenGlassParticle {
    sceVu0FVECTOR pos; // offset 0x0, size 0x10
    sceVu0FMATRIX vertex_start_pos; // offset 0x10, size 0x40
    sceVu0FVECTOR src_pos; // offset 0x50, size 0x10
    sceVu0FVECTOR dst_pos; // offset 0x60, size 0x10
    sceVu0FVECTOR rot; // offset 0x70, size 0x10
    sceVu0FVECTOR trans; // offset 0x80, size 0x10
    sceVu0FVECTOR spd; // offset 0x90, size 0x10
    float hit_time; // offset 0xA0, size 0x4
    float top; // offset 0xA4, size 0x4
    float falling_param; // offset 0xA8, size 0x4
    float top_time; // offset 0xAC, size 0x4
    short status; // offset 0xB0, size 0x2
} EfctBrokenGlassParticle;

extern sceVu0FVECTOR direction; // size: 0x10, address: 0x4918F0
extern sceVu0FVECTOR chara_pos[2]; // size: 0x20, address: 0x491900
extern EfctBrokenGlassParticle particle[300]; // size: 0xE100, address: 0x491920

int InitEffectObjectBrokenGlass(EFCTObject* pObj /* r20 */, int nIndex /* r19 */, sceVu0FVECTOR parent_pos /* r18 */, sceVu0FVECTOR parent_direction /* r17 */, float (*chara_info)[4] /* r16 */);

void DrawBrokenGlass(void* task);

void InitBrokenGlassTexEnv(EFCTTexEnvInfo* pTexInfo);

int GetBrokenGlassEffectLayerNum(void);

#endif // EF_BROKEN_GLASS_H
