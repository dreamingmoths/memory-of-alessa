#ifndef EF_CARTRIDGE_H
#define EF_CARTRIDGE_H

#include "taskman/shtskman.h"

typedef struct _EF_CARTDISCH_DATA {
    // total size: 0x80
    sceVu0FVECTOR pos;     // offset 0x0, size 0x10
    sceVu0FVECTOR mvec;    // offset 0x10, size 0x10
    sceVu0FVECTOR rot;     // offset 0x20, size 0x10
    sceVu0FVECTOR vrot;    // offset 0x30, size 0x10
    int kind;              // offset 0x40, size 0x4
    int life;              // offset 0x44, size 0x4
    int move;              // offset 0x48, size 0x4
    int reflect;           // offset 0x4C, size 0x4
    sceVu0FVECTOR refsurf; // offset 0x50, size 0x10
} EF_CARTDISCH_DATA;

typedef struct _EF_CARTDISCH_TASK {
    // total size: 0x240
    shTskEXECUTE exe;                                    // offset 0x0, size 0x14
    EF_CARTDISCH_DATA data __attribute__((aligned(64))); // offset 0x40, size 0x80
    u_char freemem[364];                                 // offset 0xC0, size 0x16C
} EF_CARTDISCH_TASK;

typedef struct _EF_CD_F4 {
    // total size: 0x50
    sceVu0FMATRIX v; // offset 0x0, size 0x40
    u_char rgba[4];  // offset 0x40, size 0x4
} EF_CD_F4;

typedef struct /* @anon4 */ {
    // total size: 0xA0
    int spoton;             // offset 0x0, size 0x4
    sceVu0FVECTOR ambcol;   // offset 0x10, size 0x10
    sceVu0FVECTOR lightpos; // offset 0x20, size 0x10
    sceVu0FVECTOR lightdir; // offset 0x30, size 0x10
    sceVu0FVECTOR lightcol; // offset 0x40, size 0x10
    sceVu0FVECTOR lightpar; // offset 0x50, size 0x10
    sceVu0FMATRIX wcm;      // offset 0x60, size 0x40
} EfCartDrawData;

void EFCTSetDischargeCartridge(int kind);

void EFCTSetDischargeCartridgeEddie(sceVu0FVECTOR pos);

void EFCTCartridgeDischarge(shTskTASK* ptr);

#endif // EF_CARTRIDGE_H
