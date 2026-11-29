#ifndef KEYDATA_H
#define KEYDATA_H

#include "sh2_common.h"
#include "SH2_common/pad.h"

typedef union shGameKeyData {
    u_long bit; // offset 0x0, size 0x4
    // total size: 0x8
    struct /* @anon0 */ {
        // Members
        u_long type : 1; // offset 0x0, size 0x4
        u_long DRINK : 1; // offset 0x0, size 0x4
        u_long RADIO : 1; // offset 0x0, size 0x4
        u_long LIGHT : 1; // offset 0x0, size 0x4
        u_long ITEM : 1; // offset 0x0, size 0x4
        u_long MAP : 1; // offset 0x0, size 0x4
        u_long DECIDE : 1; // offset 0x0, size 0x4
        u_long CANCEL : 1; // offset 0x0, size 0x4
        u_long SKIP : 1; // offset 0x0, size 0x4
        u_long PAUSE : 1; // offset 0x0, size 0x4
        u_long ACTION : 2; // offset 0x0, size 0x4
        u_long DASH : 2; // offset 0x0, size 0x4
        u_long LSLIDE : 2; // offset 0x0, size 0x4
        u_long RSLIDE : 2; // offset 0x0, size 0x4
        u_long READY : 2; // offset 0x0, size 0x4
        u_long VIEW : 2; // offset 0x0, size 0x4
        u_long frame_m1 : 2; // offset 0x0, size 0x4
        long AX : 4; // offset 0x0, size 0x4
        long AY : 4; // offset 0x0, size 0x4
        long BX : 2; // offset 0x0, size 0x4
        long BY : 2; // offset 0x0, size 0x4
        long CX : 4; // offset 0x0, size 0x4
        long CY : 4; // offset 0x0, size 0x4
        u_long reserve : 2; // offset 0x0, size 0x4
        u_long trg : 1; // offset 0x0, size 0x4
        u_long rpt : 1; // offset 0x0, size 0x4
        u_long len : 16; // offset 0x0, size 0x4
    } f; // offset 0x0, size 0x8
} shGameKeyData;

typedef struct shSysKeyAdjustData {
    // total size: 0x100
    u_char AN_6[16]; // offset 0x0, size 0x10
    u_char AN_4[16]; // offset 0x10, size 0x10
    u_char AN_8[16]; // offset 0x20, size 0x10
    u_char AN_2[16]; // offset 0x30, size 0x10
    u_char AN_A[16]; // offset 0x40, size 0x10
    u_char AN_O[16]; // offset 0x50, size 0x10
    u_char AN_X[16]; // offset 0x60, size 0x10
    u_char AN_D[16]; // offset 0x70, size 0x10
    u_char AN_L1[16]; // offset 0x80, size 0x10
    u_char AN_R1[16]; // offset 0x90, size 0x10
    u_char AN_L2[16]; // offset 0xA0, size 0x10
    u_char AN_R2[16]; // offset 0xB0, size 0x10
    u_char AN_L3[16]; // offset 0xC0, size 0x10
    u_char AN_R3[16]; // offset 0xD0, size 0x10
    u_char AN_STA[16]; // offset 0xE0, size 0x10
    u_char AN_SEL[16]; // offset 0xF0, size 0x10
} shSysKeyAdjustData;

int shSysKeyNormalize(s_char* paddata /* r2 */);
int shSysKeyAdjust(s_char* paddata /* r2 */);
int shGameKeyConvert(shGameKeyData* key /* r10 */, s_char* paddata /* r2 */);
void shGameKeyGetAssign(shGameKeyAssign* assign);
void shGameKeySetAssign(shGameKeyAssign* assign);

#endif // KEYDATA_H
