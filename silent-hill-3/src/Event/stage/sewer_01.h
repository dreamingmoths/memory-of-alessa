#ifndef SEWER_01_H
#define SEWER_01_H

#include "Chacter/m3_sc.h"
#include "vec.h"

typedef struct {
    // total size: 0x8
    float unk0; // offset 0x0, size 0x4
    int*  unk4; // offset 0x4, size 0x4
} D_01F705A0_struct;

typedef struct {
    // total size: 0x1C
    int    unk0;      // offset 0x0,  size 0x4
    float  unk4;      // offset 0x4,  size 0x4
    u_char unk8[0x8]; // offset 0x8,  size 0x8
    float  unk10;     // offset 0x10, size 0x4
    float  unk14;     // offset 0x14, size 0x4
    float  unk18;     // offset 0x18, size 0x4
} unk_01F6E4A0_sewer_01_struct;

typedef struct {
    // total size: 0x1C
    int    unk0;      // offset 0x0,  size 0x4
    float  unk4;      // offset 0x4,  size 0x4
    u_char unk8[0x8]; // offset 0x8,  size 0x8
    float  unk10;     // offset 0x10, size 0x4
    float  unk14;     // offset 0x14, size 0x4
    float  unk18;     // offset 0x18, size 0x4
} unk_01F6E500_sewer_01_struct;

typedef struct {
    // total size: 0x40
    u_char unk0[0x4];  // offset 0x0,  size 0x4
    short  unk4;       // offset 0x4,  size 0x2
    short  unk6;       // offset 0x6,  size 0x2
    u_char unk8[0x8];  // offset 0x8,  size 0x8
    float  unk10;      // offset 0x10, size 0x4
    float  unk14;      // offset 0x14, size 0x4
    float  unk18;      // offset 0x18, size 0x4
    u_char unk1C[0x8]; // offset 0x1C, size 0x8
    float  unk24;      // offset 0x24, size 0x4
    u_char unk28[0x8]; // offset 0x28, size 0x8
    int    unk30;      // offset 0x30, size 0x4
    int    unk34;      // offset 0x34, size 0x4
    u_char unk38[0x8]; // offset 0x38, size 0x8
} func_0016A080_struct;

typedef struct {
    // total size: 0x18
    short  unk0;       // offset 0x0,  size 0x2
    short  unk2;       // offset 0x2,  size 0x2
    int    unk4;       // offset 0x4,  size 0x4
    int    unk8;       // offset 0x8,  size 0x4
    short  unkC;       // offset 0xC,  size 0x2
    short  unkE;       // offset 0xE,  size 0x2
    short  unk10;      // offset 0x10, size 0x2
    u_char unk12[0x4]; // offset 0x12, size 0x4
    short  unk16;      // offset 0x16, size 0x2
} D_01F6F960_struct;

void func_0013D250(int, int*, float);
void func_0013D280(int);
float func_001643C0(void);
int func_0016C540(int*, int*);
int func_00190A20(int);
void func_00190C40(void);
void func_001C2290(int, float);
int func_001C2580(int);
void func_002CD950(void);
void func_002CD970(void);
int func_0016BED0(int, int);
int SeCall(int, float, float);
int func_0016C1C0(int);
void func_0016C3C0(void);
int func_0016CB70(void);
void func_0016D810(u_int);
int func_0016DC80(void);
void ItemGet(u_int);
int func_0013D080(int, int, int, int);
int func_00151150(int, int);
void func_0015E780(int);
int func_001646D0(void);
void func_00164810(void);
void func_0016BBF0(void);
void func_0016BC00(int);
void func_0016BEB0(void);
void func_0016C1A0(void);
void func_0016C1B0(void);
void func_0016CF70(void);
int func_0016CF80(int, int, int*);
int func_0016F4C0(int);
float shGetDT(void);
void* func_00190AC0(void);
void func_0016A080(func_0016A080_struct*);
int func_0016B4E0(D_01F6F960_struct*);
void shQzero(void*, u_int);
void func_0018FE60(sceVu0FVECTOR*);
int RoomName(void);
int func_00199C70(int);
void clAddDynamicWall(int*);
void func_0016CA40(int);
void func_0016CBD0(sceVu0FMATRIX*[], sceVu0FMATRIX*[], int);
int func_00190950(void);
int func_001909B0(void);
void func_001DC9E0(SubCharacter*, int);
void func_001E22F0(int, int, int);

int func_01F6D680_sewer_01(void);
int func_01F6D830_sewer_01(void);
int func_01F6D920_sewer_01(void);
int func_01F6D930_sewer_01(void);
int func_01F6DD20_sewer_01(void);
int func_01F6E3D0_sewer_01(void);
int func_01F6E4A0_sewer_01(void);
int func_01F6E500_sewer_01(void);
void func_01F6E570_sewer_01(void);
void func_01F6E6E0_sewer_01(void);
void func_01F6E920_sewer_01(void);
void func_01F6EA00_sewer_01(void);

extern int D_01F6FBB0_sewer_01;
extern int D_01F6FDE0_sewer_01;
extern int D_01F70060_sewer_01;
extern int D_01F70330_sewer_01;
extern int D_01F70350_sewer_01;
extern int D_01F70460_sewer_01;
extern int D_01F70600_sewer_01;
extern int D_01F70660_sewer_01;
extern int D_01F70680_sewer_01;
extern int D_01F706E0_sewer_01;
extern int D_01F70700_sewer_01;
extern int D_01F70710_sewer_01;
extern int D_01F70880_sewer_01;
extern int D_01F70888_sewer_01;
extern float D_01F70890_sewer_01;
extern int D_01F70898_sewer_01;
extern int D_01F708A8_sewer_01;
extern u_int D_1D31644;
extern u_int D_1D31660;
extern u_int D_1D31664;
extern u_int D_1D316AC;
extern u_int D_1D3177C;
extern u_int D_1D31BF0;

extern D_01F6F960_struct D_01F6F960_sewer_01;

extern D_01F705A0_struct D_01F705A0_sewer_01;
extern D_01F705A0_struct* D_01F708A0_sewer_01;

#endif
