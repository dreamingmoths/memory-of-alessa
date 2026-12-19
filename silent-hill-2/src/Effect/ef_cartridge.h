#ifndef EF_CARTRIDGE_H
#define EF_CARTRIDGE_H

#include "taskman/shtskman.h"

void EFCTSetDischargeCartridge(int kind);

void EFCTSetDischargeCartridgeEddie(sceVu0FVECTOR pos);

void EFCTCartridgeDischarge(shTskTASK* ptr);

#endif // EF_CARTRIDGE_H
