#include "Event/stage/stg_tgs_trial.h"
#include "Event/event.h"
#include "Event/event_sub.h"
#include "Event/picture.h"

#include "Chacter/character.h"

#include "data/daily.thu/data_pic_hsp.h"

#include "SH2_common/sh2dt.h"
#include "SH2_common/sh2sys.h"

#include "sound/sh_sound.h"

/* static */ int EvProgGetHospitalMap(void);
/* static */  int EvProgGetNeedle(void);

static int EvProgBoxWithKeyCursor(void);
static int EvProgBoxWithKeyLayer(void);
static int EvProgBoxWithKeyOpen(int alp);

/* static */  int EvProgOnlyNeedle(void);

extern /* static */ float cyl_alp; // size: 0x4, address: 0x11EA360
extern /* static */ short tex_1051[9][4][4]; // @ 0x00355FD0
extern /* static */ short pos_1052[9][4][2]; // @ 0x003560F0

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgTrialStartSet);

/* static */ int EvProgGetHospitalMap(void) {
    return 0;
}

#line 321
/* static */ int EvProgGetNeedle(void) {
    return EvSubItemGetAndAnim(Sh2Item_Needle, 25);
}

#line 329
/* static */ int EvProgGuruguruNumber(void) {
    PicDraw_Data pic; // r29+0x30
    int no; // r2
    int i; // r16






























    switch (ev_p_step) {
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, true);
            if (GET_GAME_FLAG(GAME_FLAG_192)) EV_PROG_STEP(2);
            else EV_PROG_STEP(10);
            break;

        case 10:
            if (EvSubMessage(3))
                if (ev_cancel) {
                    ev_prog_flag_set = 0;
                    EV_PROG_STEP(13);
                } else EV_PROG_STEP(2);
            break;

        case 2:
            if (EvSubFileLoadAndFadeOut(
                    NULL,
                    data_pic_hsp_p_boxnumber_tex,
                    data_pic_hsp_p_boxnumber_2_tex))
                EV_PROG_STEP(8);
            break;

        case 8:
        case 7:
        case 4:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            PictureLoadImage((sh2gfw_AREA_HEAD* ) layer_adr, 2, -1, -1);
            
            shQzero(&pic.ap, 0x44);
            
            picture_set_ap(&pic, layer_adr);
            pic.otp = 3;
            picture_set_alpha(&pic, 0x80);
            for (i = 0; i < 4; i++) {
                no = game_flag.guruguru[i];
                
                
                
                picture_set_bounds(&pic,
                                   pos_1052[no][i],
                                   tex_1051[no][i]);
                picture_set_tex_coords(&pic, tex_1051[no][i]);
                PictureDraw(&pic);
            }
            if (ev_p_step == 7) EvSubPictureFilter();
            EvSubPictureEnd();
            if (ev_p_step == 8) {
                if (shPadTrigger(0, key_config.enter))
                    EV_PROG_STEP(7);
            } else
                if (ev_p_step == 7) {
                    if (EvSubMessage(4))
    
                        EV_PROG_STEP(4);
                } else 
                    if (ScreenEffectFadeCheck()) {
                    
                        EV_PROG_STEP(13);
                    }
            break;
        
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, false);
            return 1;
    }
    return 0;
}

#line 437
/* static */ int EvProgLouiseTakecare(void) {
    switch (ev_p_step) {
        case 0:
            if (GET_BIT(game_flag.flag[5], 31)) EV_PROG_STEP(12);
            else EV_PROG_STEP(11);
            SCNowPlayableEventSwitch(sh2jms.player, true);
            break;
        
        case 11:
            if (EvSubMessage(3)) {
                if (ev_cancel) {
                    ev_prog_flag_set = 0;
                    EV_PROG_STEP(13);
                } else EV_PROG_STEP(12);
            }
            break;

        case 12:
            if (EvSubMessage(9))
                EV_PROG_STEP(13);
            break;

        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, false);
            return 1;
    }
    return 0;
}

#line 474
/* static */ int EvProgBoxWithKey(void) {
    switch (ev_p_step) {
        case 0:
            if (GET_GAME_FLAG(GAME_FLAG_197)) cyl_alp = 0.0f;
            else cyl_alp = 1.0f;
            SCNowPlayableEventSwitch(sh2jms.player, true);            
            ev_cursor_x = ev_cursor_y = 0.0f;
            EV_PROG_STEP(2);
            break;
        
        case 2:
            if (EvSubFileLoadAndFadeOut(NULL, 
                                        &data_pic_hsp_p_box_tex,
                                        &data_pic_hsp_pboxkey01_tex)) {
                
                if (GET_GAME_FLAG(GAME_FLAG_194)) {
                    EV_PROG_STEP(9);
                    SeCall(19898, 1.0f, 0);
                } else EV_PROG_STEP(10);
            }
            break;
        
        case 9:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvSubPictureFilter();
            EvProgBoxWithKeyLayer();
            EvSubPictureEnd();            
            if (EvSubItemUse0(Sh2Item_PurpleBull, 0x17, 0, 0, 0, 0)) {
                
                SET_GAME_FLAG(GAME_FLAG_193);
                if (GET_GAME_FLAG(GAME_FLAG_197)) EV_PROG_STEP(12);
                else EV_PROG_STEP(10);
            }
            break;
        
        case 10:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvSubPictureFilter();
            EvProgBoxWithKeyLayer();
            EvSubPictureEnd();
            if (EvSubMessage(10)) {
                ev_cursor_x = 0.0f;
                ev_cursor_y = 0.0f;
                EV_PROG_STEP(7);
            }
            break;
        
        case 7:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvProgBoxWithKeyLayer();
            EvProgBoxWithKeyCursor();
            EvSubPictureCursor(0);
            EvSubPictureEnd();
            if ((game_flag.guruguru[0] == game_flag.cylinder[0]) &&
                (game_flag.guruguru[1] == game_flag.cylinder[1]) &&
                (game_flag.guruguru[2] == game_flag.cylinder[2]) &&
                (game_flag.guruguru[3] == game_flag.cylinder[3])) {
                SET_GAME_FLAG(GAME_FLAG_197);
                SeCall(19014, 1.0f, 0);
                EV_PROG_STEP(14);
            } else if (shPadTrigger(0, key_config.cancel)) {
                
                EV_PROG_STEP(4);
            }
            break;

        case 14:            
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvProgBoxWithKeyLayer();
            EvSubPictureCursor(0);
            EvSubPictureEnd();
            cyl_alp -= 0.5f * shGetDT();
            if (cyl_alp <= 0.0f) {
                if (GET_GAME_FLAG(GAME_FLAG_193))
                    EV_PROG_STEP(12);
                else EV_PROG_STEP(16);
            }
            break;
        
        case 16:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvSubPictureEnd();
            if ((shPadTrigger(0, key_config.enter)) || (shPadTrigger(0, key_config.cancel))) {
                
                                
                EV_PROG_STEP(4);
            }
            break;
        
        case 12:
            if (EvSubFileLoadAndFadeOut(NULL, 
                                        &data_pic_hsp_p_hair_tex, 
                                        &data_pic_hsp_p_hair_hair_tex)) {
                ev_timer = 0.0f;
                
                EV_PROG_STEP(15);
            }
            break;
        
        case 15:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvProgBoxWithKeyOpen(0x80);
            EvSubPictureEnd();
            if ((shPadTrigger(0, key_config.enter)) || (shPadTrigger(0, key_config.cancel))) 
                EV_PROG_STEP(17);
            break;
        
        case 17:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvProgBoxWithKeyOpen(0x80);
            EvSubPictureFilter();
            EvSubPictureEnd();
            if (EvSubMessage(7)) EV_PROG_STEP(8);            
            break;
        
        case 8:
            ev_timer += shGetDT();
            if (ev_timer > 2.0f) {
                ev_timer = 2.0f;
                EV_PROG_STEP(18);
            }
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvProgBoxWithKeyOpen(0x80 - shFloatToInt((128.0f * ev_timer) / 2.0f));
            
            EvSubPictureEnd();
            break;
        
        case 18:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();
            EvSubPictureFilter();
            EvSubPictureEnd();
            if (EvSubItemGet(Sh2Item_Hair, 0x18)) {
            
                EV_PROG_STEP(4);
                SET_GAME_FLAG(GAME_FLAG_171);
            }
            break;
        
        case 4:
            EvSubPictureStart();
            EvSubPictureDisplayOnly();            
            if (!GET_GAME_FLAG(GAME_FLAG_171) && !GET_GAME_FLAG(GAME_FLAG_197)) 
                EvProgBoxWithKeyLayer();            
            EvSubPictureEnd();
            if (ScreenEffectFadeCheck()) 
                
                EV_PROG_STEP(13);            
            break;
    
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, false);
            UNSET_GAME_FLAG(GAME_FLAG_194);
            return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgBoxWithKeyLayer);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgBoxWithKeyCursor);

/* static */ int EvProgBoxWithKeyOpen(int alp) {
    PicDraw_Data pic;

    PictureLoadImage(layer_adr, 2, -1, -1);
    
    shQzero(&pic, sizeof(pic));
    
    picture_set_ap(&pic, layer_adr);    
    pic.otp = 3;
    picture_set_alpha(&pic, alp);    
    picture_set_xy(&pic, -1136, -832, 2960, 192);
    PictureDraw(&pic);
    
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgEmptyBox);

#line 884
/* static */ int EvProgOnlyNeedle(void) {
    switch (ev_p_step) {
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, true);
            PlayerEventAnimeSet(20001);
            EV_PROG_STEP(16);
            break;
            
        case 16:
            if (PlayerEventAnimeSuccessFrame()) {
                shCharacterAnimePause(sh2jms.player);
                EV_PROG_STEP(15);
            }
            break;
        
        case 15:
            if (EvSubMessage(15)) {
                shCharacterAnimeRestart(sh2jms.player);
                EV_PROG_STEP(1);
            }
            break;
        
        case 1:
            if (shCharacterAnimeIsEnd(sh2jms.player)) 
                EV_PROG_STEP(13);            
            break;
        
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, false);
            return 1;
    }
    return 0;
}

/* static */ int EvProgOnlyHair(void) {
    switch (ev_p_step) {
        case 0:
            SCNowPlayableEventSwitch(sh2jms.player, true);
            PlayerEventAnimeSet(20001);
            EV_PROG_STEP(16);
            break;
            
        case 16:
            if (PlayerEventAnimeSuccessFrame()) {
                shCharacterAnimePause(sh2jms.player);
                EV_PROG_STEP(15);
            }
            break;
        
        case 15:
            if (EvSubMessage(14)) {
                shCharacterAnimeRestart(sh2jms.player);
                EV_PROG_STEP(1);
            }
            break;
        
        case 1:
            if (shCharacterAnimeIsEnd(sh2jms.player)) 
                EV_PROG_STEP(13);
            break;
        
        case 13:
            SCNowPlayableEventSwitch(sh2jms.player, false);
            return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgInShowerDrain);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgFishKey);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgDoctorMemo1st);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgDoctorMemo2nd);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgUseElevatorKey);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgElevatorButton);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgElevatorButtonCheck);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgElevatorButtonLight);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvProgTrialEnd);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvRoomInit);

INCLUDE_ASM("asm/nonmatchings/Event/stage/stg_tgs_trial", EvAllTimeFunc);
