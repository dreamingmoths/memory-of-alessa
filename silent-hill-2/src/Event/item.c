#include "sh2_common.h"
#include "Event/item.h"
#include "SH2_common/playing_info.h"
#include "Chacter/player_result.h"
#include "Event/item.h"
#include "Event/event.h"

UNLINKED(int cmb_check[11][4], {
    {Sh2Item_None,              Sh2Item_PurpleBull,            Sh2Item_LapisEyeKey,            /* => */  Sh2Item_PurpleBullAndLapisEyeKeys          },
    {Sh2Item_None,              Sh2Item_Hair,                  Sh2Item_Needle,                 /* => */  Sh2Item_HairAndNeedle                      },
    {Sh2Item_None,              Sh2Item_CopperRing,            Sh2Item_LeadRing,               /* => */  Sh2Item_CopperAndLeadRings                 },
    {Sh2Item_None,              Sh2Item_TabletOfOppressor,     Sh2Item_TabletOfGluttonousPig,  /* => */  Sh2Item_TabletsOfOppressorAndGluttonousPig },
    {Sh2Item_None,              Sh2Item_TabletOfOppressor,     Sh2Item_TabletOfSeductress,     /* => */  Sh2Item_TabletsOfOppressorAndSeductress    },
    {Sh2Item_None,              Sh2Item_TabletOfGluttonousPig, Sh2Item_TabletOfSeductress,     /* => */  Sh2Item_TabletsOfGluttonousPigAndSeductress},
    {Sh2Item_TabletOfOppressor, Sh2Item_TabletOfGluttonousPig, Sh2Item_TabletOfSeductress,     /* => */  Sh2Item_AllThreeTablets                    },
    {Sh2Item_None,              Sh2Item_Horseshoe,             Sh2Item_Lighter,                /* => */  Sh2Item_HorseshoeAndLighter                },
    {Sh2Item_None,              Sh2Item_Horseshoe,             Sh2Item_WaxDoll,                /* => */  Sh2Item_HorseshoeAndWaxDoll                },
    {Sh2Item_None,              Sh2Item_Lighter,               Sh2Item_WaxDoll,                /* => */  Sh2Item_LighterAndWaxDoll                  },
    {Sh2Item_Horseshoe,         Sh2Item_Lighter,               Sh2Item_WaxDoll,                /* => */  Sh2Item_HorseshoeLighterAndWaxDoll         },
});

void ItemDataInit(void) {
    shQzero(&item, sizeof(Item));
    ItemGet(Sh2Item_PhotoOfMary);
    ItemGet(Sh2Item_LetterFromMary);
    item.light_switch = 1;
    item.radio_switch = 1;
    item.radio_volume = 0xC;
}

void ItemGet(int kind /* r16 */) {
    int num;
    int work;

    SET_FLAG(item.flag, kind);
    
    if ((kind != Sh2Item_PhotoOfMary) && (kind != Sh2Item_LetterFromMary)) {
        GameItemGetCountUp();
    }

    switch (kind) {
        case Sh2Item_Handgun: case Sh2Item_HandgunBullet:
            work = 10; break;
        case Sh2Item_Shotgun: case Sh2Item_ShotgunBullet:
            work = 6; break;
        case Sh2Item_Rifle: case Sh2Item_RifleBullet:
            work = 4; break;
        case Sh2Item_HyperSpray: work = 8; break;
        case Sh2Item_HealthDrink:
        case Sh2Item_FirstAidKit:
        case Sh2Item_Ampoule: work = 1; break;
        default: return;
    }
    
    switch (kind) {
        case Sh2Item_HandgunBullet:
        case Sh2Item_ShotgunBullet:
        case Sh2Item_RifleBullet:
            work *= playing.bullet_adjust;
            break;
    }
    
    item.number[kind] = shClampMin(item.number[kind] + work, 999);
    return;
}

int ItemUse(int kind /* r2 */) {
    if (kind < 11) {
        if (item.number[kind] > 0) {
            item.number[kind]--;
            if (item.number[kind] != 0) {
                return 1;
            }
        }
    }

    if (kind < Sh2Item_Max) {        
        if ((((kind != Sh2Item_Handgun) && (kind != Sh2Item_Shotgun)) && (kind != Sh2Item_Rifle)) && (kind != Sh2Item_HyperSpray)) {
            UNSET_FLAG(item.flag, kind); 
        }
    } else {           
        // @todo: What are these? also please fix the flags...
        switch (kind) {
            case 0x4B:
                //UNSET_FLAG(item.flag + 1, 0);
                item.flag[1] &= ~1;
                //UNSET_FLAG(item.flag + 1, 1);
                item.flag[1] &= ~2;
                break;
            case 0x4C:
                item.flag[1] &= 0xFFFBFFFF;
                item.flag[1] &= 0xFFF7FFFF;
                break;
            case 0x4D:
                item.flag[1] &= 0xFFDFFFFF;
                item.flag[1] &= 0xFFBFFFFF;
                break;
            case 0x4E:
                item.flag[1] &= 0xFEFFFFFF;
                item.flag[1] &= 0xFDFFFFFF;
                break;
            case 0x4F:
                item.flag[1] &= 0xFEFFFFFF;
                item.flag[1] &= 0xFBFFFFFF;
                break;
            case 0x50:
                item.flag[1] &= 0xFDFFFFFF;
                item.flag[1] &= 0xFBFFFFFF;
                break;
            case 0x51:
                item.flag[1] &= 0xFEFFFFFF;
                item.flag[1] &= 0xFDFFFFFF;
                item.flag[1] &= 0xFBFFFFFF;
                break;
            case 0x55:
                item.flag[1] &= 0xF7FFFFFF;
                item.flag[1] &= 0xEFFFFFFF;
                item.flag[1] &= 0xDFFFFFFF;
                break;
        }
    }
    return 0;
}

int ItemWeaponShoot(int kind /* r16 */, int use /* r2 */) {
    if (kind == 0) {
        kind = item.equip;
    }
    if ((kind != Sh2Item_HyperSpray) && (kind != Sh2Item_Rifle) && (kind != Sh2Item_Shotgun) && (kind != 4)) {
        return 1;
    }
    if (!GET_FLAG(item.flag, kind)) {
        return 0;
    }
    if (use != 0) {
        ItemUse(kind);
    }
    return item.number[kind];
}


int ItemWeaponReload(int kind /* r2 */, int use /* r2 */) {
    int work;
    int weapon;
    int bullet;

    if (kind == 0) { kind = item.equip; }

    switch (kind) {
        case Sh2Item_Handgun: 
        case Sh2Item_Shotgun: 
        case Sh2Item_Rifle:
            weapon = kind;
            kind++;
            break;
        case Sh2Item_HandgunBullet: 
        case Sh2Item_ShotgunBullet: 
        case Sh2Item_RifleBullet:
            weapon = kind - 1;

            break;
        case Sh2Item_HyperSpray:
            if (use == 0) { return 1; }
            item.number[10] = 8;
            return 8;
        default:
            return 1;
    }

    if (use == 0) { return item.number[kind]; }

    ASSERT_ON_LINE(((*(item.flag+((weapon)>>5))>>((weapon)&31))&1), 230); /* @todo GET_FLAG(item.flag, weapon) ? */

    item.number[kind] += item.number[weapon];
    item.number[weapon] = 0;

    switch (weapon) {
        default: case Sh2Item_Handgun: 
            bullet = 10; break;
        case Sh2Item_Shotgun: bullet = 6; break;
        case Sh2Item_Rifle: bullet = 4; break;
    }

    if (bullet >= item.number[kind]) {
        bullet = item.number[kind];
        UNSET_FLAG(item.flag, kind);
    }

    item.number[weapon] += bullet;
    item.number[kind] -= bullet;
    return item.number[weapon];
}

int ItemMedicineUse(int kind /* r16 */) {
    if ((kind != Sh2Item_HealthDrink) && (kind != Sh2Item_FirstAidKit) && (kind != Sh2Item_Ampoule)) {
        return 0;
    }

    if (item.number[kind] == 0) {
        return 0;
    }

    ItemUse(kind);

    if (kind == Sh2Item_HealthDrink) {
        sh2jms.player->battle.hp += 0.25f * sh2jms.player->battle.hp_max;
    } else if (kind == Sh2Item_FirstAidKit) {
        sh2jms.player->battle.hp += 0.5f * sh2jms.player->battle.hp_max;
    } else {
        sh2jms.player->battle.hp += sh2jms.player->battle.hp_max;
        item.ampoule_efficacy = 600.0f;
    }

    if (sh2jms.player->battle.hp > sh2jms.player->battle.hp_max)
        sh2jms.player->battle.hp = sh2jms.player->battle.hp_max;

    return 1;
}

float ItemAmpolueEfficacy(void) {
    float work = item.ampoule_efficacy;
    
    if (work == 0.0f) return 0.0f;
    if (work > 300.0f) return 1.0f;
    return work / 300.0f;
}

int ItemEventCheck(int kind_0 /* r2 */, int kind_1 /* r2 */, int kind_2 /* r2 */) {
    int use_item;

    use_item = ItemCombinationUseCheck(kind_0, kind_1, kind_2);
    if (use_item == 0) {
        return -2;
    }
    return EventCheck(0, use_item, 1);
}

int ItemCombinationUseCheck(int kind_0 /* r2 */, int kind_1 /* r2 */, int kind_2 /* r2 */) {
    int i;
    int kind_x;

    if (kind_1 < kind_0) { kind_x = kind_0; kind_0 = kind_1; kind_1 = kind_x; }
    if (kind_2 < kind_0) { kind_x = kind_0; kind_0 = kind_2; kind_2 = kind_x; }
    if (kind_2 < kind_1) { kind_x = kind_1; kind_1 = kind_2; kind_2 = kind_x; }
    
    
    if (kind_1 == 0) {
        kind_x = kind_2;
    } else {
        kind_x = 0;
        for (i = 0; i < 11; i++) {
            if (kind_0 == cmb_check_1042[i][0] 
                && kind_1 == cmb_check_1042[i][1]
                && kind_2 == cmb_check_1042[i][2]) {
                kind_x = cmb_check_1042[i][3];
                break;
            }
        }
    }
    return kind_x;
}

void ItemPutForShelf(void) {
    stage->ev_prog[1]();
}
