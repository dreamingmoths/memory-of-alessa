#ifndef ITEM_H
#define ITEM_H

#include "sh2_common.h"
#include "Chacter/character.h"

#define GET_ITEM_FLAG(index)   ((item.flag[(index) >> 5] >> ((index) & 0x1F)) & 1)
#define SET_ITEM_FLAG(index)   ((item.flag[(index) >> 5] |= (1 << ((index) & 0x1F))))
#define UNSET_ITEM_FLAG(index) ((item.flag[(index) >> 5] &= ~(1 << ((index) & 0x1F))))

typedef enum {
    Sh2Item_None                   = 0,
    Sh2Item_HealthDrink            = 1,
    Sh2Item_FirstAidKit            = 2,
    Sh2Item_Ampoule                = 3,
    Sh2Item_Handgun                = 4,
    Sh2Item_HandgunBullet          = 5,
    Sh2Item_Shotgun                = 6,
    Sh2Item_ShotgunBullet          = 7,
    Sh2Item_Rifle                  = 8,
    Sh2Item_RifleBullet            = 9,
    Sh2Item_HyperSpray             = 10,
    Sh2Item_WoodenPlank            = 11,
    Sh2Item_SteelPipe              = 12,
    Sh2Item_GreatKnife             = 13,
    Sh2Item_Chainsaw               = 14,
    Sh2Item_JamesLight             = 15,
    Sh2Item_Radio                  = 16,
    Sh2Item_PhotoOfMary            = 17,
    Sh2Item_LetterFromMary         = 18,
    Sh2Item_19                     = 19,
    Sh2Item_VideoTape              = 20,
    Sh2Item_AngelasKnife           = 21,
    Sh2Item_DogKey                 = 22,
    Sh2Item_ApartGateKey           = 23,
    Sh2Item_Apart202Key            = 24,
    Sh2Item_ClockKey               = 25,
    Sh2Item_EmergencyStairwellKey  = 26,
    Sh2Item_CourtyardKey           = 27,
    Sh2Item_LyneHouseKey           = 28,
    Sh2Item_NorthsideStairwayKey   = 29,
    Sh2Item_ExaminationRoomKey     = 30,
    Sh2Item_RoofKey                = 31,
    Sh2Item_PurpleBull             = 32,
    Sh2Item_LapisEyeKey            = 33,
    Sh2Item_HospitalElevatorKey    = 34,
    Sh2Item_BasementStoreroomKey   = 35,
    Sh2Item_HospitalKey            = 36,
    Sh2Item_OldBronzeKey           = 37,
    Sh2Item_SpiralWritingKey       = 38,
    Sh2Item_FalseKey               = 39,
    Sh2Item_Room312Key             = 40,
    Sh2Item_HotelRoom204Key        = 41,
    Sh2Item_EmployeeElevatorKey    = 42,
    Sh2Item_VenusTearsBarKey       = 43,
    Sh2Item_FishKey                = 44,
    Sh2Item_Hotel3fKey             = 45,
    Sh2Item_BloodyAppleCannedJuice = 46,
    Sh2Item_CoinOfSnake            = 47,
    Sh2Item_CoinOfElder            = 48,
    Sh2Item_CoinOfPrisoner         = 49,
    Sh2Item_Hair                   = 50,
    Sh2Item_Needle                 = 51,
    Sh2Item_Battery                = 52,
    Sh2Item_CopperRing             = 53,
    Sh2Item_LeadRing               = 54,
    Sh2Item_Wrench                 = 55,
    Sh2Item_TabletOfOppressor      = 56,
    Sh2Item_TabletOfGluttonousPig  = 57,
    Sh2Item_TabletOfSeductress     = 58,
    Sh2Item_Horseshoe              = 59,
    Sh2Item_Lighter                = 60,
    Sh2Item_WaxDoll                = 61,
    Sh2Item_Pliers                 = 62,
    Sh2Item_PaintThinner           = 63,
    Sh2Item_LittleMermaidMusicBox  = 64,
    Sh2Item_CinderellaMusicBox     = 65,
    Sh2Item_SnowWhiteMusicBox      = 66,
    Sh2Item_CanOpener              = 67,
    Sh2Item_Lightbulb              = 68,
    Sh2Item_RustEgg                = 69,
    Sh2Item_ScarletEgg             = 70,
    Sh2Item_BookOfLostMemories     = 71,
    Sh2Item_CrimsonCeremonyBook    = 72,
    Sh2Item_WhiteChrism            = 73,
    Sh2Item_ObsidianGoblet         = 74,
    Sh2Item_Max                    = 75
} SilentHill2ItemKind;

typedef enum {
    Sh2Item_PurpleBullAndLapisEyeKeys           = 75,
    Sh2Item_HairAndNeedle                       = 76,
    Sh2Item_CopperAndLeadRings                  = 77,
    Sh2Item_TabletsOfOppressorAndGluttonousPig  = 78,
    Sh2Item_TabletsOfOppressorAndSeductress     = 79,
    Sh2Item_TabletsOfGluttonousPigAndSeductress = 80,
    Sh2Item_AllThreeTablets                     = 81,
    Sh2Item_HorseshoeAndLighter                 = 82,
    Sh2Item_HorseshoeAndWaxDoll                 = 83,
    Sh2Item_LighterAndWaxDoll                   = 84,
    Sh2Item_HorseshoeLighterAndWaxDoll          = 85,
} SilentHill2ItemCombination;

// total size: 0x34
typedef struct Item {
    // Members
    u_int flag[2];          // offset 0x0, size 0x8
    u_short number[11];     // offset 0x8, size 0x16
    u_char light_switch;    // offset 0x1E, size 0x1
    u_char radio_switch;    // offset 0x1F, size 0x1
    u_char radio_volume;    // offset 0x20, size 0x1
    u_char equip;           // offset 0x21, size 0x1
    float ampoule_efficacy; // offset 0x24, size 0x4
    u_short event_use[3];   // offset 0x28, size 0x6
    u_short short_pad;      // offset 0x2E, size 0x2
    u_char last_cursor;     // offset 0x30, size 0x1
} Item;

// src\SH2_common\sh_vu0.c
extern void shQzero(void*, int);

void ItemDataInit(void);
void ItemGet(int kind /* r16 */);
int ItemUse(int kind /* r2 */);
int ItemWeaponShoot(int kind /* r16 */, int use /* r2 */);
int ItemWeaponReload(int kind /* r2 */, int use /* r2 */);
int ItemMedicineUse(int kind /* r16 */);
float ItemAmpolueEfficacy(void);
int ItemEventCheck(int kind_0 /* r2 */, int kind_1 /* r2 */, int kind_2 /* r2 */);
int ItemCombinationUseCheck(int kind_0 /* r2 */, int kind_1 /* r2 */, int kind_2 /* r2 */);
void ItemPutForShelf(void);

extern Item item;
extern int cmb_check_1042[11][4];

#endif
