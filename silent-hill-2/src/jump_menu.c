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
        
        ItemGet(Sh2Item_17);
        ItemGet(Sh2Item_18);
        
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
            
            
            
            
            ItemGet(Sh2Item_04);
            for (i = 0; i < 9; i++) ItemGet(Sh2Item_05);            
            ItemGet(Sh2Item_06);
            for (i = 0; i < 9; i++) ItemGet(Sh2Item_07);            
            ItemGet(Sh2Item_08);
            for (i = 0; i < 9; i++) ItemGet(Sh2Item_09);
            ItemGet(Sh2Item_10);
            ItemGet(Sh2Item_WoodenPlank);
            ItemGet(Sh2Item_12);
            ItemGet(Sh2Item_13);
            ItemGet(Sh2Item_Chainsaw);
            for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);           
            for (i = 0; i < 16; i++) ItemGet(Sh2Item_FirstAidKit);            
            ItemGet(Sh2Item_15);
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
                ItemGet(Sh2Item_04);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_05);                
                ItemGet(Sh2Item_12);
                ItemGet(Sh2Item_Radio);
                ItemGet(Sh2Item_15);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);
                item.equip = 4;
                break;
            case 98:
                SET_GAME_FLAG(GAME_FLAG_10);
                break;
            case 9:
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_04);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_05);    
                ItemGet(Sh2Item_06);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_07);                
                ItemGet(Sh2Item_12);
                ItemGet(Sh2Item_Radio);
                ItemGet(Sh2Item_15);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);                
                item.equip = 4;
                ItemGet(Sh2Item_52);
                break;
            case 10:
                ItemGet(Sh2Item_04);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_05);    
                ItemGet(Sh2Item_06);
                for (i = 0; i < 9; i++) ItemGet(Sh2Item_07);                
                ItemGet(Sh2Item_08);
                for(i = 0; i < 9; i++) ItemGet(Sh2Item_09);                    
                ItemGet(Sh2Item_10);
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_12);
                ItemGet(Sh2Item_13);
                for (i = 0; i < 16; i++) ItemGet(Sh2Item_HealthDrink);    
                ItemGet(Sh2Item_15);
                ItemGet(Sh2Item_Radio);
                item.equip = 4;
                break;
            case 11:
                ItemGet(Sh2Item_04);    
                for (i = 0; i < 3; i++) ItemGet(Sh2Item_05);    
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
                ItemGet(Sh2Item_04);
                for (i = 0; i < 3; i++) ItemGet(Sh2Item_05);                
                ItemGet(Sh2Item_06);
                for(i = 0; i <= 0; i++) ItemGet(Sh2Item_07);                
                ItemGet(Sh2Item_WoodenPlank);
                ItemGet(Sh2Item_12);
                for (i = 0; i < 8; i++) ItemGet(Sh2Item_HealthDrink);                
                for (i = 0; i < 2; i++) ItemGet(Sh2Item_FirstAidKit);                
                ItemGet(Sh2Item_15);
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
                ItemGet(Sh2Item_25);
                SET_GAME_FLAG(GAME_FLAG_69);
                break;
            case 48:
                SET_GAME_FLAG(GAME_FLAG_68);
                SET_GAME_FLAG(GAME_FLAG_7);
                break;
            case 54:
                ItemGet(Sh2Item_46);
                break;
            case 55:
                ItemGet(Sh2Item_27);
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
                ItemGet(Sh2Item_34);
                break;
            case 82:
                ItemGet(Sh2Item_32);
                ItemGet(Sh2Item_33);
                break;
            case 88:
                ItemGet(Sh2Item_35);
                break;
            case 89:
                SET_GAME_FLAG(GAME_FLAG_15);
                ItemGet(Sh2Item_53);
                ItemGet(Sh2Item_54);
                break;
            case 95:
                SET_GAME_FLAG(GAME_FLAG_15);
                break;
            case 60:
                ItemGet(Sh2Item_28);
                break;
            case 57:
                SET_GAME_FLAG(GAME_FLAG_85);
                break;
            case 58:
                SET_GAME_FLAG(GAME_FLAG_109);
                break;
            case 59:
                ItemGet(Sh2Item_CoinOfSnake);
                ItemGet(Sh2Item_48);
                ItemGet(Sh2Item_49);
                break;
            case 61:
                ItemGet(Sh2Item_29);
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
                ItemGet(Sh2Item_50);
                ItemGet(Sh2Item_Needle);
                break;
            case 79:
                playing.riddle_level = SH2_RIDDLE_LEVEL_EASY;
                ItemGet(Sh2Item_34);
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
                ItemGet(Sh2Item_55);
                break;
            case 99:
                SET_GAME_FLAG(GAME_FLAG_10);
                break;
            case 101:
                SET_GAME_FLAG(GAME_FLAG_265);
                break;
            
            case 102:
                ItemGet(Sh2Item_52);
                break;
            case 103:
                ItemGet(Sh2Item_38);
                break;
            case 104:
                SET_GAME_FLAG(GAME_FLAG_274);
                break;
            case 107:
                ItemGet(Sh2Item_56);
                ItemGet(Sh2Item_57);
                ItemGet(Sh2Item_58);
                break;
            case 108:
                ItemGet(Sh2Item_60);
                ItemGet(Sh2Item_61);
                ItemGet(Sh2Item_59);
                
                break;
            case 114:
                ItemGet(Sh2Item_62);
                break;
            case 121:
                ItemGet(Sh2Item_39);
                break;
            case 129:
                ItemGet(Sh2Item_66);
                ItemGet(Sh2Item_64);
                ItemGet(Sh2Item_65);
                break;
            case 132:
                ItemGet(Sh2Item_17);
                ItemGet(Sh2Item_18);
                ItemGet(Sh2Item_19);
                ItemGet(Sh2Item_21);
                ItemGet(Sh2Item_22);
                ItemGet(Sh2Item_30);
                ItemGet(Sh2Item_40);
                ItemGet(Sh2Item_63);
                ItemGet(Sh2Item_64);
                ItemGet(Sh2Item_65);
                ItemGet(Sh2Item_71);
                ItemGet(Sh2Item_73);
                ItemGet(Sh2Item_74);
                SET_GAME_FLAG(GAME_FLAG_415);
                break;
            case 130:
                ItemGet(Sh2Item_44);
                break;
            case 131:
                ItemGet(Sh2Item_63);
                break;
            case 136:
                ItemGet(Sh2Item_45);
                break;
            case 137:
                ItemGet(Sh2Item_20);
                break;
            case 134:
                ItemGet(Sh2Item_67);
                ItemGet(Sh2Item_43);
                break;
            case 146:
                SET_GAME_FLAG(GAME_FLAG_483);
                SET_GAME_FLAG(GAME_FLAG_484);
                ItemGet(Sh2Item_70);
                ItemGet(Sh2Item_69);
                break;
            case 147:
                SET_GAME_FLAG(GAME_FLAG_10);
                UNSET_ITEM_FLAG(15);
                break;
            case 139:
                ItemGet(Sh2Item_22);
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
