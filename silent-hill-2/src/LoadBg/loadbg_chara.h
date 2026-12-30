#ifndef LOADBG_CHARA_H
#define LOADBG_CHARA_H

#include "LoadBg/loadbg_mem.h"

typedef struct {
    // Members
    loadBgMem_LoadCtrl ctrl; // offset 0x0, size 0x18
    loadBgMem_UnitL UnitLArray[16]; // offset 0x18, size 0x100
    loadBgMem_UnitR UnitRArray[16]; // offset 0x118, size 0x100
    loadBgMem_CacheCtrl cache; // offset 0x218, size 0x18
    loadBgMem_UnitC UnitCArray[8]; // offset 0x230, size 0x80
    loadBgMem_Sect* SectList[3]; // offset 0x2B0, size 0xC
    loadBgMem_Sect SectListBuf[2]; // offset 0x2BC, size 0x28
    loadBgMem_File filelist[2]; // offset 0x2E4, size 0x20
    loadBgMem_Sect* CheckList[2]; // offset 0x304, size 0x8
    int memflg; // offset 0x30C, size 0x4
    loadBgMem_LoadCtrl* ctrlp; // offset 0x310, size 0x4
} LoadBgCharaData;

void LoadBgCharaInit(void);

int LoadBgCharaIsLoad(void);

int LoadBgCharaIsLoadSlot(int no);

int LoadBgCharaIsMapEdge(void);

void LoadBgCharaLoadSync(void);

void LoadBgGetUraCharaSlot(void** slot0, void** slot1);

#endif // LOADBG_CHARA_H
