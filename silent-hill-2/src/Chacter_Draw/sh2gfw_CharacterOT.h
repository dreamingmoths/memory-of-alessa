#ifndef SH2GFW_CHARACTEROT_H
#define SH2GFW_CHARACTEROT_H

#include "sce/libgraph.h"
#include "Chacter_Draw/vifot/sh_kt_vif1ot2.h"

typedef u_long128 CharacterOTBuffer[10240] __attribute__((aligned(128)));

typedef struct sh2gfw_CharacterOT_Man {
    // total size: 0x840
    sceDmaTag vif1ot2_top_1[64]; // offset 0x0, size 0x400
    sceDmaTag vif1ot2_top_2[64]; // offset 0x400, size 0x400
    ktVif1Ot2 vif1ot2; // offset 0x800, size 0x20
    u_long128* pp_top; // offset 0x820, size 0x4
    u_long128* pp_end; // offset 0x824, size 0x4
    u_long128* pp_max; // offset 0x828, size 0x4
    int buf_step; // offset 0x82C, size 0x4
    int used_qwc; // offset 0x830, size 0x4
    int tmp_qwc; // offset 0x834, size 0x4
} sh2gfw_CharacterOT_Man;

void sh2gfw_AllInit_CharacterOT(void);

void sh2gfw_Init_CharacterOT(void);

ktVif1Ot2* CharacterOt_KtVif1Ot2(void);

u_long128* CharacterOt_RequestPacket(int qwc);

void CharacterOt_Append(u_int depth, u_long128* packet);

int CharacterOt_IsEmpty(void);

void CharacterOt_ExecPre(void);

int CharacterOt_ExecPost(void);

#endif // SH2GFW_CHARACTEROT_H
