#include "jump_menu.h"

#include "Event/event.h"
#include "Event/item.h"
#include "Event/event_sub.h"
#include "Event/stg_name.h"

#include "Chacter/player_result.h"
#include "Chacter/sh2_battle_list.h"

#include "SH2_common/playing_info.h"
#include "SH2_common/sh2sys.h"

static int jump_after_data_set; // size: 0x4, address: 0x11B6998
int jump_menu_select; // size: 0x4, address: 0x11B6990

static JumpMenuUserData user_data = { // size: 0x14, address: 0x34C1A0
    0,           // x
    0,           // z 
    0,           // flg
    0,           // trg
    Glb_crd_null // glb_crd
}; 

void JumpMenuPosNormal(void) {
    if (user_data.flg != 0) {
        user_data.flg = 0;
    }
}

void CheckModeJumpDataSet(void) {    
    float dummy[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    int i;

    if (jump_after_data_set == 0) {
        jump_after_data_set = 1;
        
        ItemGet(Sh2Item_PhotoOfMary);
        ItemGet(Sh2Item_LetterFromMary);
        
        item.light_switch = 1;
        
        if ((jump_menu_select != 11) &&
            (jump_menu_select != 12) &&
            (jump_menu_select != 48) &&
            (jump_menu_select != 10) &&
            (jump_menu_select != 9) &&
            (jump_menu_select != 8) &&
            (jump_menu_select != 7) &&
            (jump_menu_select != 13) &&
            (jump_menu_select != 0)) {
            
            
            
            
            ItemGet(Sh2Item_Handgun);
            for (i = 0; i < 9; i++) ItemGet(Sh2Item_HandgunBullet);            
            ItemGet(Sh2Item_Shotgun);
            for (i = 0; i < 9; i++) ItemGet(Sh2Item_ShotgunBullet);            
            ItemGet(Sh2Item_Rifle);
            for (i = 0; i < 9; i++) ItemGet(Sh2Item_RifleBullet);
            ItemGet(Sh2Item_HyperSpray);
            ItemGet(Sh2Item_WoodenPlank);
            ItemGet(Sh2Item_SteelPipe);
            ItemGet(Sh2Item_GreatKnife);
            ItemGet(Sh2Item_Chainsaw);
            for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);           
            for (i = 0; i < 16; i++) ItemGet(Sh2Item_FirstAidKit);            
            ItemGet(Sh2Item_JamesLight);
            ItemGet(Sh2Item_Radio);
            
            SET_GAME_FLAG(GAME_FLAG_32);
            SET_GAME_FLAG(GAME_FLAG_24);
            SET_GAME_FLAG(GAME_FLAG_25);
            SET_GAME_FLAG(GAME_FLAG_26);
            SET_GAME_FLAG(GAME_FLAG_27);
            SET_GAME_FLAG(GAME_FLAG_28);
            SET_GAME_FLAG(GAME_FLAG_29);
            SET_GAME_FLAG(GAME_FLAG_30);
            SET_GAME_FLAG(GAME_FLAG_31);
        }
        
        switch (jump_menu_select) {
            case 16:
                UNSET_GAME_FLAG(GAME_FLAG_32);
                break;
            case 6:
                SET_GAME_FLAG(GAME_FLAG_15);
                SET_GAME_FLAG(GAME_FLAG_150);
                SET_GAME_FLAG(GAME_FLAG_166);
                break;
            case 7:
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_Radio);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);                
                item.equip = 11;
                break;
            case 8:
                SET_GAME_FLAG(GAME_FLAG_15);
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_Handgun);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_HandgunBullet);                
                ItemGet(Sh2Item_SteelPipe);
                ItemGet(Sh2Item_Radio);
                ItemGet(Sh2Item_JamesLight);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);
                item.equip = 4;
                break;
            case 98:
                SET_GAME_FLAG(GAME_FLAG_10);
                break;
            case 9:
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_Handgun);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_HandgunBullet);    
                ItemGet(Sh2Item_Shotgun);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_ShotgunBullet);                
                ItemGet(Sh2Item_SteelPipe);
                ItemGet(Sh2Item_Radio);
                ItemGet(Sh2Item_JamesLight);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);                
                item.equip = 4;
                ItemGet(Sh2Item_Battery);
                break;
            case 10:
                ItemGet(Sh2Item_Handgun);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_HandgunBullet);    
                ItemGet(Sh2Item_Shotgun);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_ShotgunBullet);                
                ItemGet(Sh2Item_Rifle);
                for(i = 0; i < 9; i++) ItemGet(Sh2Item_RifleBullet);                    
                ItemGet(Sh2Item_HyperSpray);
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_SteelPipe);
                ItemGet(Sh2Item_GreatKnife);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);    
                ItemGet(Sh2Item_JamesLight);
                ItemGet(Sh2Item_Radio);
                item.equip = 4;
                break;
            case 11:
                ItemGet(Sh2Item_Handgun);    
                for (i = 0; i < 3; i++) ItemGet(Sh2Item_HandgunBullet);    
                ItemGet(Sh2Item_WoodenPlank);    
                for (i = 0; i < 5; i++) ItemGet(Sh2Item_HealthDrink);    
                for (i = 0; i <= 0; i++) ItemGet(Sh2Item_FirstAidKit);                
                ItemGet(Sh2Item_Radio);    
                item.equip = 4;
                SET_GAME_FLAG(GAME_FLAG_25);
                SET_GAME_FLAG(GAME_FLAG_66);
                SET_GAME_FLAG(GAME_FLAG_35);
                SET_GAME_FLAG(GAME_FLAG_40);
                SET_GAME_FLAG(GAME_FLAG_41);
                SET_GAME_FLAG(GAME_FLAG_43);
                SET_GAME_FLAG(GAME_FLAG_49);
                SET_GAME_FLAG(GAME_FLAG_67);
                playing.riddle_level = SH2_RIDDLE_LEVEL_EASY;
                break;
            
            case 12:
                ItemGet(Sh2Item_Handgun);
                for (i = 0; i < 3; i++) ItemGet(Sh2Item_HandgunBullet);                
                ItemGet(Sh2Item_Shotgun);
                for(i = 0; i <= 0; i++) ItemGet(Sh2Item_ShotgunBullet);                
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_SteelPipe);
                for (i = 0; i < 8; i++) ItemGet(Sh2Item_HealthDrink);                
                for (i = 0; i < 2; i++) ItemGet(Sh2Item_FirstAidKit);                
                ItemGet(Sh2Item_JamesLight);
                ItemGet(Sh2Item_Radio);
                item.equip = 4;
                SET_GAME_FLAG(GAME_FLAG_28);
                SET_GAME_FLAG(GAME_FLAG_35);
                playing.riddle_level = SH2_RIDDLE_LEVEL_EASY;
                break;
            case 19:
            case 31:
            case 33:
            case 35:
            case 37:
                SET_GAME_FLAG(GAME_FLAG_251);
                SET_GAME_FLAG(GAME_FLAG_43);
                break;
            case 39:
                SET_GAME_FLAG(GAME_FLAG_12);
                break;
            case 43:
                SET_GAME_FLAG(GAME_FLAG_95);
                break;
            case 47:
                ItemGet(Sh2Item_ClockKey);
                SET_GAME_FLAG(GAME_FLAG_69);
                break;
            case 48:
                SET_GAME_FLAG(GAME_FLAG_68);
                SET_GAME_FLAG(GAME_FLAG_7);
                break;
            case 54:
                ItemGet(Sh2Item_BloodyAppleCannedJuice);
                break;
            case 55:
                ItemGet(Sh2Item_CourtyardKey);
                break;
            case 52:
                SET_GAME_FLAG(GAME_FLAG_67);
                break;
            case 63:
                SET_GAME_FLAG(GAME_FLAG_150);
                break;
            case 64:
                SET_GAME_FLAG(GAME_FLAG_150);
                SET_GAME_FLAG(GAME_FLAG_152);
                SET_GAME_FLAG(GAME_FLAG_15);
                break;
            case 69:
                SET_GAME_FLAG(GAME_FLAG_150);
                SET_GAME_FLAG(GAME_FLAG_15);
                SET_GAME_FLAG(GAME_FLAG_162);
                SET_GAME_FLAG(GAME_FLAG_164);
                SET_GAME_FLAG(GAME_FLAG_166);
                break;
            case 70:
            case 73:
                SET_GAME_FLAG(GAME_FLAG_15);
                break;
            case 78:
                ItemGet(Sh2Item_HospitalElevatorKey);
                break;
            case 82:
                ItemGet(Sh2Item_PurpleBull);
                ItemGet(Sh2Item_LapisEyeKey);
                break;
            case 88:
                ItemGet(Sh2Item_BasementStoreroomKey);
                break;
            case 89:
                SET_GAME_FLAG(GAME_FLAG_15);
                ItemGet(Sh2Item_CopperRing);
                ItemGet(Sh2Item_LeadRing);
                break;
            case 95:
                SET_GAME_FLAG(GAME_FLAG_15);
                break;
            case 60:
                ItemGet(Sh2Item_LyneHouseKey);
                break;
            case 57:
                SET_GAME_FLAG(GAME_FLAG_85);
                break;
            case 58:
                SET_GAME_FLAG(GAME_FLAG_109);
                break;
            case 59:
                ItemGet(Sh2Item_CoinOfSnake);
                ItemGet(Sh2Item_CoinOfElder);
                ItemGet(Sh2Item_CoinOfPrisoner);
                break;
            case 61:
                ItemGet(Sh2Item_NorthsideStairwayKey);
                break;
            case 62:
                SET_GAME_FLAG(GAME_FLAG_146);
                break;
            case 66:
                SET_GAME_FLAG(GAME_FLAG_150);
                SET_GAME_FLAG(GAME_FLAG_162);
                SET_GAME_FLAG(GAME_FLAG_154);
                SET_GAME_FLAG(GAME_FLAG_156);
                SET_GAME_FLAG(GAME_FLAG_157);
                break;
            case 67:
                SET_GAME_FLAG(GAME_FLAG_15);
                break;
            case 83:
                ItemGet(Sh2Item_Hair);
                ItemGet(Sh2Item_Needle);
                break;
            case 79:
                playing.riddle_level = SH2_RIDDLE_LEVEL_EASY;
                ItemGet(Sh2Item_HospitalElevatorKey);
                break;
            case 80:
            case 91:
                SET_GAME_FLAG(GAME_FLAG_15);
                break;
            case 85:
                SET_GAME_FLAG(GAME_FLAG_214);
                break;
            case 93:
                SET_GAME_FLAG(GAME_FLAG_232);
                break;
            case 86:
                SET_GAME_FLAG(GAME_FLAG_222);
                break;
            case 97:
                SET_GAME_FLAG(GAME_FLAG_251);
                SET_GAME_FLAG(GAME_FLAG_150);
                ItemGet(Sh2Item_Wrench);
                break;
            case 99:
                SET_GAME_FLAG(GAME_FLAG_10);
                break;
            case 101:
                SET_GAME_FLAG(GAME_FLAG_265);
                break;
            
            case 102:
                ItemGet(Sh2Item_Battery);
                break;
            case 103:
                ItemGet(Sh2Item_SpiralWritingKey);
                break;
            case 104:
                SET_GAME_FLAG(GAME_FLAG_274);
                break;
            case 107:
                ItemGet(Sh2Item_TabletOfOppressor);
                ItemGet(Sh2Item_TabletOfGluttonousPig);
                ItemGet(Sh2Item_TabletOfSeductress);
                break;
            case 108:
                ItemGet(Sh2Item_Lighter);
                ItemGet(Sh2Item_WaxDoll);
                ItemGet(Sh2Item_Horseshoe);
                
                break;
            case 114:
                ItemGet(Sh2Item_Pliers);
                break;
            case 121:
                ItemGet(Sh2Item_FalseKey);
                break;
            case 129:
                ItemGet(Sh2Item_SnowWhiteMusicBox);
                ItemGet(Sh2Item_LittleMermaidMusicBox);
                ItemGet(Sh2Item_CinderellaMusicBox);
                break;
            case 132:
                ItemGet(Sh2Item_PhotoOfMary);
                ItemGet(Sh2Item_LetterFromMary);
                ItemGet(Sh2Item_19);
                ItemGet(Sh2Item_AngelasKnife);
                ItemGet(Sh2Item_DogKey);
                ItemGet(Sh2Item_ExaminationRoomKey);
                ItemGet(Sh2Item_Room312Key);
                ItemGet(Sh2Item_PaintThinner);
                ItemGet(Sh2Item_LittleMermaidMusicBox);
                ItemGet(Sh2Item_CinderellaMusicBox);
                ItemGet(Sh2Item_BookOfLostMemories);
                ItemGet(Sh2Item_WhiteChrism);
                ItemGet(Sh2Item_ObsidianGoblet);
                SET_GAME_FLAG(GAME_FLAG_415);
                break;
            case 130:
                ItemGet(Sh2Item_FishKey);
                break;
            case 131:
                ItemGet(Sh2Item_PaintThinner);
                break;
            case 136:
                ItemGet(Sh2Item_Hotel3fKey);
                break;
            case 137:
                ItemGet(Sh2Item_VideoTape);
                break;
            case 134:
                ItemGet(Sh2Item_CanOpener);
                ItemGet(Sh2Item_VenusTearsBarKey);
                break;
            case 146:
                SET_GAME_FLAG(GAME_FLAG_483);
                SET_GAME_FLAG(GAME_FLAG_484);
                ItemGet(Sh2Item_ScarletEgg);
                ItemGet(Sh2Item_RustEgg);
                break;
            case 147:
                SET_GAME_FLAG(GAME_FLAG_10);
                UNSET_ITEM_FLAG(15);
                break;
            case 139:
                ItemGet(Sh2Item_DogKey);
                SET_GAME_FLAG(GAME_FLAG_11);
            case 140:
            case 142:
            case 143:
            case 145:
                UNSET_ITEM_FLAG(15);
                break;
        }
    }
}
