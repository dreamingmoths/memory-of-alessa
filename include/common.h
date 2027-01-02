#ifndef COMMON_H
#define COMMON_H

#ifdef __MWERKS__
#pragma divbyzerocheck on
#pragma mpwc_relax     on
#pragma fast_fptosi    on
#endif

#include "types.h"
#include "math.h"
#include "sdk.h"
#include "ee.h"
#include "macros.h"

typedef union Q {
    u_long128 u128;  // offset 0x0, size 0x10
    u_long u64[2];   // offset 0x0, size 0x8
    u_int u32[4];    // offset 0x0, size 0x10
    u_short u16[8];  // offset 0x0, size 0x10
    u_char u8[16];   // offset 0x0, size 0x10
    long s64[2];     // offset 0x0, size 0x8
    int s32[4];      // offset 0x0, size 0x10
    short s16[8];    // offset 0x0, size 0x10
    s_char s8[16];   // offset 0x0, size 0x10
    int q[4];        // offset 0x0, size 0x10
    float fv[4];     // offset 0x0, size 0x10
    int iv[4];       // offset 0x0, size 0x10
} Q;

typedef union Q_WORDDATA {
    u_int ui32[4];   // offset 0x0, size 0x10
    u_short us16[8]; // offset 0x0, size 0x10
    float fl32[4];   // offset 0x0, size 0x10
    u_char uc8[16];  // offset 0x0, size 0x10
    int si32[4];     // offset 0x0, size 0x10
    short ss16[8];   // offset 0x0, size 0x10
    s_char sc8[16];  // offset 0x0, size 0x10
    u_long ul64[2];  // offset 0x0, size 0x8
    u_long128 ul128; // offset 0x0, size 0x10
} Q_WORDDATA __attribute__((aligned(16)));

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vector4 __attribute__((aligned(16)));

typedef struct {
    int x;
    int y;
    int z;
    int w;
} IVector4 __attribute__((aligned(16)));

typedef struct {
    // total size: 0x40
    float d[4][4]; // offset 0x0, size 0x40
} Matrix4 __attribute__((aligned(16)));

static inline u_int reinterpret_as_u_int(float v) {
    return *(u_int*) &v;
}

static inline int float_floor(float x) {
    int out;
    asm("mfc1 %1, %0;\
          addi t7, zero, 1;\
          slt %1, %1, zero;\
          cvt.w.s %0, %0;\
          movz t7, zero, %1;\
          mfc1 %1, %0;\
          sub %1, %1, t7"
        : "+f"(x), "+r"(out));
    return out;
}

typedef struct {
    // total size: 0x390
    u_int flag[160];                     // offset: 0x0, size: 0x280
    u_int shakespeare;                   // offset: 0x280, size: 0x4
    u_int unk284;                        // offset: 0x284, size: 0x4
    u_int unk288;                        // offset: 0x288, size: 0x4
    float unk28C;                        // offset: 0x28C, size: 0x4
    float unk290;                        // offset: 0x290, size: 0x4
    float unk294;                        // offset: 0x294, size: 0x4
    float unk298;                        // offset: 0x298, size: 0x4
    u_int clock;                         // offset: 0x29C, size: 0x4
    u_int unk2A0;                        // offset: 0x2A0, size: 0x4
    u_int unk2A4;                        // offset: 0x2A4, size: 0x4
    u_int unk2AC;                        // offset: 0x2AC, size: 0x4
    u_int unk2B0[18];                    // offset: 0x2B0, size: 0x48
    u_int unk2B8[5];                     // offset: 0x2B0, size: 0x14
    u_int unk2C4[5];                     // offset: 0x2C4, size: 0x14
    int birthday_room_ammo_total;        // offset: 0x2D8, size: 0x4
    int birthday_room_drug_total;        // offset: 0x2DC, size: 0x4
    int birthday_handgun_bullets;        // offset: 0x2E0, size: 0x4
    int birthday_shotgun_shells;         // offset: 0x2E4, size: 0x4
    int birthday_submachine_gun_bullets; // offset: 0x2E8, size: 0x4
    int birthday_health_drinks;          // offset: 0x2EC, size: 0x4
    int birthday_first_aid_kits;         // offset: 0x2D0, size: 0x4
    int birthday_ampoules;               // offset: 0x2D4, size: 0x4
    
} GameFlag;

extern GameFlag game_flag; // address 0x01D31640

#define GET_GAME_FLAG(index) ((game_flag.flag[(index) >> 5] >> ((index) & 0x1F)) & 1)
#define SET_GAME_FLAG(index) ((game_flag.flag[(index) >> 5] |= (1 << ((index) & 0x1F))))
#define UNSET_GAME_FLAG(index) ((game_flag.flag[(index) >> 5] &= ~(1 << ((index) & 0x1F))))

#endif
