#ifndef ITEM_H
#define ITEM_H

#include "sh2_common.h"
#include "Chacter/character.h"

#define GET_ITEM_FLAG(index)   ((item.flag[(index) >> 5] >> ((index) & 0x1F)) & 1)
#define SET_ITEM_FLAG(index)   ((item.flag[(index) >> 5] |= (1 << ((index) & 0x1F))))
#define UNSET_ITEM_FLAG(index) ((item.flag[(index) >> 5] &= ~(1 << ((index) & 0x1F))))

typedef enum {
    Sh2Item_HealthDrink  = 1,
    Sh2Item_FirstAidKit  = 2,
    Sh2Item_Ampoule      = 3,
    Sh2Item_04           = 4,
    Sh2Item_05           = 5,
    Sh2Item_06           = 6,
    Sh2Item_07           = 7,
    Sh2Item_08           = 8,
    Sh2Item_09           = 9,
    Sh2Item_10           = 10,
    Sh2Item_WoodenPlank  = 11,
    Sh2Item_12           = 12,
    Sh2Item_13           = 13,
    Sh2Item_Chainsaw     = 14,
    Sh2Item_15           = 15,
    Sh2Item_Radio        = 16,
    Sh2Item_17           = 17,
    Sh2Item_18           = 18,
    Sh2Item_19           = 19,
    Sh2Item_20           = 20,
    Sh2Item_21           = 21,
    Sh2Item_22           = 22,
    Sh2Item_ApartGateKey = 23,
    Sh2Item_Apart202Key  = 24,
    Sh2Item_25           = 25,
    Sh2Item_26           = 26,
    Sh2Item_27           = 27,
    Sh2Item_28           = 28,
    Sh2Item_29           = 29,
    Sh2Item_30           = 30,
    Sh2Item_31           = 31,
    Sh2Item_32           = 32,
    Sh2Item_33           = 33,
    Sh2Item_34           = 34,
    Sh2Item_35           = 35,
    Sh2Item_36           = 36,
    Sh2Item_37           = 37,
    Sh2Item_38           = 38,
    Sh2Item_39           = 39,
    Sh2Item_40           = 40,
    Sh2Item_41           = 41,
    Sh2Item_42           = 42,
    Sh2Item_43           = 43,
    Sh2Item_44           = 44,
    Sh2Item_45           = 45,
    Sh2Item_46           = 46,
    Sh2Item_CoinOfSnake  = 47,
    Sh2Item_48           = 48,
    Sh2Item_49           = 49,
    Sh2Item_50           = 50,
    Sh2Item_Needle       = 51,
    Sh2Item_52           = 52,
    Sh2Item_53           = 53,
    Sh2Item_54           = 54,
    Sh2Item_55           = 55,
    Sh2Item_56           = 56,
    Sh2Item_57           = 57,
    Sh2Item_58           = 58,
    Sh2Item_59           = 59,
    Sh2Item_60           = 60,
    Sh2Item_61           = 61,
    Sh2Item_62           = 62,
    Sh2Item_63           = 63,
    Sh2Item_64           = 64,
    Sh2Item_65           = 65,
    Sh2Item_66           = 66,
    Sh2Item_67           = 67,
    Sh2Item_68           = 68,
    Sh2Item_69           = 69,
    Sh2Item_70           = 70,
    Sh2Item_71           = 71,
    Sh2Item_72           = 72,
    Sh2Item_73           = 73,
    Sh2Item_74           = 74
} SilentHill2ItemKind;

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
