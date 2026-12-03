#ifndef EN_EDB_H
#define EN_EDB_H

void enEDBInitData(EnLOCAL_DATA* dp);
void enEDBCtrlMain(EnLOCAL_DATA* dp);
void enEDBSetGunFire(EnLOCAL_DATA* dp);
void enNIKInitData(EnLOCAL_DATA* dp);
void enNIKCtrlMain(EnLOCAL_DATA* dp);

typedef enum {
    Sh2Sound_EnEDBStep            = 18200,
    Sh2Sound_EnEDBGunFire         = 18201,
    Sh2Sound_EnEDBReload          = 18202,
    Sh2Sound_EnEDBGroan           = 18203,
    Sh2Sound_EnEDBSmackAndLaugh   = 18204,
    Sh2Sound_EnEDBDamaged         = 18205,
    Sh2Sound_EnEDBGunFire2        = 18206,
    Sh2Sound_EnEDBDeath           = 18207,
    Sh2Sound_EnEDBPunch           = 18208,
} EnEDBSoundKind;

typedef enum {
    EnEDBAnim_01 = 1,
    EnEDBAnim_02 = 2,
    EnEDBAnim_03 = 3,
    EnEDBAnim_04 = 4,
    EnEDBAnim_05 = 5,
    EnEDBAnim_06 = 6,
    EnEDBAnim_07 = 7,
    EnEDBAnim_08 = 8,
    EnEDBAnim_09 = 9,
    EnEDBAnim_10 = 10,
    EnEDBAnim_11 = 11,
    EnEDBAnim_12 = 12,
    EnEDBAnim_13 = 13,
    EnEDBAnim_14 = 14,
    EnEDBAnim_15 = 15,
    EnEDBAnim_16 = 16,
    EnEDBAnim_17 = 17,
    EnEDBAnim_18 = 18,
    EnEDBAnim_19 = 19,
    EnEDBAnim_20 = 20,
    EnEDBAnim_21 = 21,
} EnEDBAnimKind;

typedef struct EDB_ANM_DATA1 {
    signed short start1; // offset 0x0, size 0x2
    signed short end1; // offset 0x2, size 0x2
    float rate1; // offset 0x4, size 0x4
    signed short end2; // offset 0x8, size 0x2
    float rate2; // offset 0xC, size 0x4
} EDB_ANM_DATA1;

typedef struct EDB_ANM_DATA2 {
    signed short end; // offset 0x0, size 0x2
    float rate; // offset 0x4, size 0x4
} EDB_ANM_DATA2;

#endif // EN_EDB_H
