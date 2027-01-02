#ifndef APART_00_H
#define APART_00_H

#include "Chacter/m3_sc.h"
#include "Event/picture.h"
#include "Event/stg_name.h"
#include "vec.h"

#define MISSIONARY_ID       0xF0

typedef struct {
    // total size: 0x20
    int   unk0;  // offset 0x0,  size 0x4
    int   unk4;  // offset 0x4,  size 0x4
    float unk8;  // offset 0x8,  size 0x4
    float unkC;  // offset 0xC,  size 0x4
    int   unk10; // offset 0x10, size 0x4
    float unk14; // offset 0x14, size 0x4
    int   unk18; // offset 0x18, size 0x4
    float unk1C; // offset 0x1C, size 0x4
} D_01F6FB80_struct;

typedef struct ApartPair {
    // total size: 0x8
    int   unk0; // offset 0x0, size 0x4
    float unk4; // offset 0x4, size 0x4
} ApartPair;

typedef struct {
    // total size: 0x90
    int       unk0;        // offset 0x0,  size 0x4
    int       unk4;        // offset 0x4,  size 0x4
    float     unk8;        // offset 0x8,  size 0x4
    float     unkC;        // offset 0xC,  size 0x4
    ApartPair pairs[8];    // offset 0x10, size 0x40
    u_char    unk50[0x40]; // offset 0x50, size 0x40
} D_01F6FEA0_struct;

typedef struct func_0016D500_struct {
    // total size: 0x8
    float unk0; // offset 0x0, size 0x4
    float unk4; // offset 0x4, size 0x4
} func_0016D500_struct;

typedef struct Apart00Entry {
    // total size: 0xC
    int   unk0; // offset 0x0, size 0x4
    float unk4; // offset 0x4, size 0x4
    float unk8; // offset 0x8, size 0x4
} Apart00Entry;

typedef struct Apart00Struct {
    // total size: 0x240
    PicLoadImage_Data pic_loads[5]; // offset 0x0,   size 0x50
    PicDraw_Data      pic_quads[5]; // offset 0x50,  size 0x154
    int               unk1A4;       // offset 0x1A4, size 0x4
    int               unk1A8;       // offset 0x1A8, size 0x4
    int               unk1AC;       // offset 0x1AC, size 0x4
    u_char            unk1B0[0x4];  // offset 0x1B0, size 0x4
    float             unk1B4;       // offset 0x1B4, size 0x4
    float             unk1B8;       // offset 0x1B8, size 0x4
    Apart00Entry      entries[11];  // offset 0x1BC, size 0x84
} Apart00Struct;

typedef struct Apart00Condition {
    // total size: 0x1C
    int   value; // offset 0x0,  size 0x4
    int   unk4;  // offset 0x4,  size 0x4
    int   unk8;  // offset 0x8,  size 0x4
    float unkC;  // offset 0xC,  size 0x4
    float unk10; // offset 0x10, size 0x4
    float unk14; // offset 0x14, size 0x4
    float unk18; // offset 0x18, size 0x4
} Apart00Condition;

void shQzero(void*, int);
int func_001DE5B0(void (*cb)(void*), void* arg, int flag);
void func_001C2290(int, float);
void func_0016F550(int, int);
int func_0013D080(int, int, int, int);
int func_00151150(int, int);
void* func_00156410(int);
void func_0016C1A0(void);
void func_0016C1B0(void);
void func_0016D500(int, int, func_0016D500_struct*);
int func_00190A20(int);
void func_00199830(int);
int func_001C2580(int);
float shGetDT(void);
int func_00163920(int, int);
float func_001643C0(void);
int func_0016C540(void*, void*);
void func_0016DCE0(int);
void func_0016E400(int, int);
u_char func_00199AF0(void);
void func_001D1B70(int, int, int);
void func_001D1C20(int, int);
void func_00332F00(void);
void func_00332F10(void);
void func_00332F20(void);
void func_001E22F0(int, int, int);
void func_001DC9E0(SubCharacter*, int);
int func_001646C0(void);
void func_001602D0(int, int, int, float);
void func_001603E0(int, int);
int func_0016C9B0(int*, int, int);
int func_001646F0(void);
void func_0016CA40(int);
void func_0016CBD0(sceVu0FMATRIX*[], sceVu0FMATRIX*[], int);
void func_001C7C80(sceVu0FVECTOR, sceVu0FVECTOR, sceVu0FVECTOR, int);
float shGetDT(void);
float shRandF(void);
int shRandI(void);
int RoomName(void);
void func_00316C50(int);
int func_0016D5B0(void);
int func_00190240(void);
void func_001C2A80(int, sceVu0FMATRIX*);
int func_0022F150(int);
int func_00199C70(int);

void func_01F6D680_apart_00(Apart00Struct* arg0);
int func_01F6D7B0_apart_00(Apart00Struct* arg0);
void func_01F6D7D0_apart_00(Apart00Struct* arg0);
void func_01F6D840_apart_00(Apart00Struct* arg0);
int func_01F6D920_apart_00(void);
int func_01F6DB90_apart_00(void);
int func_01F6DDA0_apart_00(void);
int func_01F6DEB0_apart_00(void);
int func_01F6DF30_apart_00(void);
void func_01F6DFB0_apart_00(void);
void func_01F6E050_apart_00(void);
void func_01F6E060_apart_00(int arg0);
int func_01F6E770_apart_00(int arg0);
void func_01F6E7A0_apart_00(int arg0, sceVu0FVECTOR arg1);
void func_01F6E800_apart_00(void);
void func_01F6E9A0_apart_00(void);
void func_01F6EB70_apart_00(void);

extern u_int D_01D31640[];
extern u_int D_1D31670[];
extern u_int D_1D316AC;
extern u_int D_1D3171C;
extern int D_01F6FC40_apart_00;
extern int D_01F6FCA0_apart_00;
extern float D_01F6FCC0_apart_00;
extern float D_01F6FD20_apart_00;
extern void* D_01F6FD40_apart_00;
extern void* D_01F6FDA0_apart_00;
extern void* D_01F6FDC0_apart_00;
extern void* D_01F6FE20_apart_00;
extern int D_01F6FE40_apart_00;
extern int D_01F70058_apart_00;
extern int D_01F70060_apart_00;
extern int D_01F70068_apart_00;

extern func_0016D500_struct D_01F6F990_apart_00[];

extern D_01F6FB80_struct D_01F6FB80_apart_00[];

extern D_01F6FEA0_struct D_01F6FEA0_apart_00[2];

extern sceVu0FVECTOR D_01F70000_apart_00;
extern sceVu0FVECTOR D_01F70010_apart_00;

extern Apart00Condition D_01F70020_apart_00[2];

#endif
