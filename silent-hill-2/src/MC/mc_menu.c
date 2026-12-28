#include "sh2_common.h"
#include "SH2_common/sh2sys.h"
#include "SH2_common/data_load.h"
#include "SH2_common/mem_share.h"
#include "SH2_common/pad.h"
#include "SH2_common/sh2dt.h"
#include "MC/mc.h"
#include "MC/mc_menu.h"
#include "Fog/spack.h"
#include "Font/font.h"
#include "Font/dic.h"
#include "Font/fj_man.h"
#include "Effect/screen_effect.h"
#include "sound/sh_sound.h"
#include "Multi_thr/filesys/fcread.h"
#include "Multi_thr/dma/dma1cmd.h"
#include "data/daily.thu/data_menu_mc.h"
#include "shGs/sh2gfw_GS_NewLoopEnv.h"

static int mcCheckTimer(void);

static int mcTellYesNo(void);

static int mcPutMes(short n, short x, short y, short align, short align2);
static void mcPutMes2(short n, short x, short y);
static void mcPutBigFont(short n, short y);

static void mcDmaKick(void);
static void mcLoadMenuData(void);
static void mcSoundCursor(void);
static void mcSoundDecide(void);
static void mcSoundSelect(void);
static void mcSoundCancel(void);
static void mcSoundError(void);
static void mcSoundStart(void);

int mcSaveMenu(void) {
    int i;
    s_char port = mcw->menu_port;
    s_char n;

    if ((mc.status & (1 << MC_STATUS_02)) == 0 || !Sh2sys.step[SH2SYS_CONNECT]) {
        mcInit();
        mc.status |= (1 << MC_STATUS_02);
    }

    switch (mcw->menu_step) {
        case 0:
            mcw->saveload = 0;
            mcLoadMenuData();
            SetSaveData();
            mcMakeSaveData();
            mcCheckAll();
            mc.status &= 0xfeff;
            MCW_SET_MENU_STEP(1);
            sh2sys_step_3();
            break;

        case 1:
            if ((mc.status & (1 << MC_STATUS_05)) == 0) {
                if (fsSync(1, mcw->fid[0]) >= 0) {
                    mc.status |= (1 << MC_STATUS_05);
                }
            } else {
                if (fsSync(1, mcw->fid[1]) >= 0) {
                    mc.status |= (1 << MC_STATUS_06);
                    ScreenEffectFadeStart(12, 1.5);
                    mc.status |= (1 << MC_STATUS_03);
                    MCW_SET_MENU_STEP(2);
                    mcLoadIconData();
                }
            }
            break;

        case 2:
            if (((mcw->dirstatus[port][0] == 8) || (mcw->dirstatus[port][0] == 0)) &&
                ((mcw->portstatus[port] == 2 || (mcw->portstatus[port] == 3)))) {
                mcw->dirstatus[port][0] = 1;
                mcCheckDir(port);
            }
            mcw->menu_info = -2;
            for (i = 0; i < 5; i = i + 1) {
                if (mcw->dirstatus[port][i] == 1) {
                    mcw->menu_info = 27;
                    break;

                }
            }
            if ((mcw->menu_info == -2)) {
                switch (mcSelectData()) {
                    case 1:
                        if (mcCheckEndLoadIconData()) {
                            n = mcw->portstatus[port];
                            if (n == 4) {
                                MCW_SET_MENU_STEP(3);
                                mcSoundDecide();
                            } else if ((n != 2) && (n != 3)) {
                                mcSoundError();
                            } else {
                                n = mcw->menu_num[port];
                                if (n < mcw->filemax[port]) {
                                    if (((mcw->fileinfo[mcw->menu_port][n].status & 0x80)) ||
                                        (mcw->dirstatus[port][mcw->fileinfo[mcw->menu_port][n].dirid] == 6)) {
                                        mcSoundError();
                                    } else {
                                        MCW_SET_MENU_STEP(5);
                                        mcSoundDecide();
                                    }
                                } else {
                                    n = mcCheckCanSave(port);
                                    if (n < 2) {
                                        MCW_SET_MENU_STEP(4);
                                        mcSoundDecide();
                                    } else {
                                        mcSoundError();
                                    }
                                }
                            }
                        }
                        break;

                    case 2:
                        mc.status |= 1 << MC_STATUS_08;
                        MCW_SET_MENU_STEP(-1);
                        break;

                    case 3:
                        if (mcw->menu_num[port] < mcw->filemax[port]) {
                            MCW_SET_MENU_STEP(9);
                            mcSoundDecide();
                        } else {
                            mcSoundError();
                        }
                    case 4:
                    case 5:
                    case 6:
                        break;

                }
            }
            break;

        case 3:
            if (mcw->menu_sstep == 0) {
                mc.status |= 1 << MC_STATUS_08;
                mcw->menu_yesno = 2;
                mcw->menu_info = 0x1e;
                MCW_SET_MENU_SSTEP();
            } else if (mcw->menu_sstep == 2) {
                if ((mc.status & 2)) {
                    MCW_SET_MENU_STEP(8);
                } else {
                    if ((mcw->portstatus[port] == 2) || (port == 2)) {
                        for (i = 0; i < 5; i++) {
                            mcw->dirstatus[port][i] = 2;
                        }
                        MCW_SET_MENU_STEP(4);
                    } else if (1 < mcw->portstatus[port]) {
                        MCW_SET_MENU_STEP(8);
                    }
                }
                break;

            }
            
            if (mcw->portstatus[port] != 4) {
                MCW_SET_MENU_STEP(2);
                mcw->menu_yesno = 0;
            } else {
                switch (mcTellYesNo()) {
                    case 1:
                        Sh2sys.soft_reset = 0;
                        mcFormat(port);
                        mcw->menu_info = 37;
                        mcw->menu_sstep = 2;
                        break;

                    case 2:
                        MCW_SET_MENU_STEP(2);
                }
            }
            break;

        case 4:
            if (mcw->menu_sstep == 0) {
                int p;
                int cond;
                Sh2sys.soft_reset = 0;

                if ((mcw->menu_num[port] < mcw->filemax[port])) {
                    mcSaveData(port, mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].dirid,
                               mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].fileid);
                } else {
                    for (n = 0; n < MC_MAXFILES; n++) {
                        i = 0;
                        while (i < mcw->filemax[port]) {
                            if ((mcw->fileinfo[mcw->menu_port][i].dirid == mcw->menu_newdir) &&
                                (mcw->fileinfo[mcw->menu_port][i].fileid == n)) {
                                i = -1;
                                break;

                            }
                            i++;
                        }
                        if (i != -1) {
                            mcSaveData(port, mcw->menu_newdir, n);
                            break;

                        }
                    }
                    fjAssert(n < MC_MAXFILES, __FILE__, 0x1cb);
                }

                mc.status |= 1 << MC_STATUS_08;
                mcw->menu_info = 39;
                mcw->menu_bk = 1;
                MCW_SET_MENU_SSTEP();
            }
            if ((mc.status & 2)) {
                mcw->menu_step = 7;
                mcw->menu_sstep = 0;
            } else {
                if ((mc.status & 1)) {
                    MCW_SET_MENU_STEP(6);
                }
            }
            break;

        case 5:
            if (mcCheckStatus(port)) {

                MCW_SET_MENU_STEP(2);
                mcw->menu_yesno = 0;
            } else {
                if (mcw->menu_sstep == 0) {
                    mcw->menu_yesno = 2;
                    mcw->menu_info = 46;
                    MCW_SET_MENU_SSTEP();
                }
                switch (mcTellYesNo()) {
                    case 1:
                        MCW_SET_MENU_STEP(4);
                        break;

                    case 2:
                        MCW_SET_MENU_STEP(2);
                        break;

                }
            }
            break;

        case 6:
            if (mcCheckStatus(port)) {

                MCW_SET_MENU_STEP(2);
            } else {
                if (mcw->menu_sstep == 0) {
                    Sh2sys.soft_reset = 1;
                    mcw->menu_info = 40;
                    mcw->menu_timer = 90;
                    MCW_SET_MENU_SSTEP();
                }
                if (mcCheckTimer()) {
                    for (i = 0; i < 5; i++) {
                        if (mcw->dirstatus[port][i] == 1)
                            break;

                    }
                    if (i == 5) {
                        mcw->saveload = 1;
                        mc.status &= 0xfeff;
                        MCW_SET_MENU_STEP(2);
                    }
                }
            }
            break;

        case 7:
            if (mcw->menu_sstep == 0) {
                mcSoundError();
                Sh2sys.soft_reset = 1;
                mcw->menu_info = 41;
                mcw->menu_timer = 90;
                MCW_SET_MENU_SSTEP();
            }
            if (mcCheckTimer()) {
                mc.status &= 0xfeff;
                MCW_SET_MENU_STEP(2);
            }
            break;

        case 8:
            if (mcw->menu_sstep == 0) {
                mcSoundError();
                Sh2sys.soft_reset = 1;
                mcw->menu_info = 38;
                mcw->menu_timer = 90;
                MCW_SET_MENU_SSTEP();
            }
            if (mcCheckTimer()) {
                mc.status &= 0xfeff;
                MCW_SET_MENU_STEP(2);
            }
            break;

        case 9:
            if (mcCheckStatus(port)) {

                MCW_SET_MENU_STEP(2);
                mcw->menu_yesno = 0;
            } else {
                if (mcw->menu_sstep == 0) {
                    mcw->menu_yesno = 2;
                    mcw->menu_info = 66;
                    MCW_SET_MENU_SSTEP();
                }
                switch (mcTellYesNo()) {
                    case 1:
                        mcw->menu_step = 10;
                        mcw->menu_sstep = 0;
                        break;

                    case 2:
                        MCW_SET_MENU_STEP(2);
                        break;

                }
            }
            break;

        case 10:
            if (mcw->menu_sstep == 0) {
                Sh2sys.soft_reset = 0;
                mcDeleteData(port, mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].dirid,
                             mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].fileid);
                mc.status |= 1 << MC_STATUS_08;
                mcw->menu_info = 67;
                MCW_SET_MENU_SSTEP();
            }
            if ((mc.status & 2)) {

                mcw->menu_step = 12;
                mcw->menu_sstep = 0;
            } else {
                if ((mc.status & 1)) {
                    if (4 <= --mcw->filemax[port]) {
                        if (mcw->menu_base[port] >= (mcw->filemax[port] - 4)) {
                            mcw->menu_base[port]--;
                        }
                    }
                    mcw->menu_step = 11;
                    mcw->menu_sstep = 0;
                }
            }
            break;

        case 11:
            if (mcCheckStatus(port)) {
                MCW_SET_MENU_STEP(2);
            } else {
                if (mcw->menu_sstep == 0) {
                    Sh2sys.soft_reset = 1;
                    mcw->menu_info = 68;
                    mcw->menu_timer = 90;
                    MCW_SET_MENU_SSTEP();
                }
                if (mcCheckTimer()) {
                    mc.status &= 0xfeff;
                    mcw->saveload = 1;
                    MCW_SET_MENU_STEP(2);
                }
            }
            break;

        case 12:
            if (mcw->menu_sstep == 0) {
                mcSoundError();
                Sh2sys.soft_reset = 1;
                mcw->menu_info = 69;
                mcw->menu_timer = 90;
                MCW_SET_MENU_SSTEP();
            }
            if (mcCheckTimer()) {
                mc.status &= 0xfeff;
                MCW_SET_MENU_STEP(2);
            }
            break;

        case 13:
            if (mcw->menu_sstep == 0) {
                mcw->menu_info = 47;
                MCW_SET_MENU_SSTEP();
            }
            switch (mcTellYesNo()) {
                case 1:
                    mc.status |= 1 << MC_STATUS_08;
                    mcw->menu_info = -1;
                    MCW_SET_MENU_STEP(-1);
                    break;

                case 2:
                    do {
                        MCW_SET_MENU_STEP(2);

                    } while (0);
                    break;

            }
            break;

    }
    mcExec();
    if (mcMenuControl()) {
        fontClear();
        sh2sys_set_2(1);
        sh2sys_set_3(6);
        mcStepInit();
        return 1;
    }
    mcDrawMenu();
    return 0;
}

RODATA_PAD_TO(0x003999D0);

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcLoadMenu);

#line 800
int mcAfterLoadMenu(void) {
    if (!(mc.status & (1 << MC_STATUS_09)))
        return TRUE;
    if (ScreenEffectFadeCheck() != 0) {
        mc.status &= ~(1 << MC_STATUS_09);
        mcStepInit();
        fontClear();
        Sh2sys.soft_reset = TRUE;
        return TRUE;
    }
    return FALSE;
}

static int mcCheckTimer(void) {
    if (((mcw->menu_timer -= shGetDF()) <= 0) ||
        (shPadPress(0, key_config.enter | key_config.cancel | 0xF00) != 0) ||
        (shPadPress(0, PAD_KEY_ANALOG_LEFT_Y) < 0x20) ||
        (0xA0 < shPadPress(0, PAD_KEY_ANALOG_LEFT_Y))) {
        return 1;
    }
    return 0;
}

#line 830
int mcMenuControl(void) {
    if (mcw->menu_scroll < 0.0f) {
        if ((mcw->menu_scroll += 5.0f * shGetDT()) > 0.0f) {
            mcw->menu_scroll = 0.0f;
        }
    } else if (mcw->menu_scroll > 0.0f) {
        if ((mcw->menu_scroll -= 5.0f * shGetDT()) < 0.0f) {
            mcw->menu_scroll = 0.0f;
        }
    }
    mcw->menu_count += shGetDT();
    if (mcw->menu_count > 1.0f) {
        if (mc.status & (1 << 8)) {
            mcw->menu_count = 1.0f;
        } else {
            mcw->menu_count -= 1.0f;
        }
    }
    if (mcw->menu_step == -2) {
        if (ScreenEffectFadeCheck()) {
            return TRUE;
        }
    } else if (mcw->menu_step < 0) {
        mc.status &= ~(1 << MC_STATUS_03);
        if (mcw->menu_step == -3) {
            ScreenEffectFadeStart(1, 3.0f);
        } else {
            ScreenEffectFadeStart(2, 2.0f);
            if (mcw->menu_step == -1) {
                mcw->menu_step = -2;
            }
        }
    }
    return FALSE;
}

static int mcTellYesNo(void) {
    int n; // r16        
    if (shPadRepeat(0, PAD_KEY_DPAD_LEFT) || shPadRepeat(0, PAD_KEY_DPAD_RIGHT)) {
        mcSoundCursor();
        if (mcw->menu_yesno == 1) {
            mcw->menu_yesno = 2;
        } else {
            mcw->menu_yesno = 1;
        }
    }
    if (shPadTrigger(0, key_config.enter)) {
        n = mcw->menu_yesno;
        mcSoundDecide();
        mcw->menu_yesno = 0;
        return n;
    }
    if (shPadTrigger(0, key_config.cancel)) {
        mcSoundCancel();
        mcw->menu_yesno = 0;
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcSelectData);

#line 1077
int mcGetBlinkAlpha(void) {
    if (mcw->menu_count > 0.5f) {
        return shFloatToInt(32.0f * ((1.0f - mcw->menu_count) / 0.5f));
    }
    
    return shFloatToInt(32.0f * (mcw->menu_count / 0.5f));
}

static int mcPutMes(short n, short x, short y, short align, short align2) {
    if (mc.status & (1 << MC_STATUS_05)) {
        return fontPrintWord(fontGetMesAdr(msg_buffer, n), x, y, align, align2);
    }
    

    return 0;
}

static void mcPutMes2(short n, short x, short y) {
    if (mc.status & (1 << MC_STATUS_05)) {
        fontAllCenterOn();
        fontAllCenter2On();
        fontPrintStr(fontGetMesAdr(msg_buffer, n), x, y);
        fontAllCenterOff();
        fontAllCenter2Off();
    }
}

static void mcPutBigFont(short n, short y) {
    u_int bak; // r17    
    if (mc.status & (1 << MC_STATUS_05)) {
        bak = font.flag;
        font.flag = 0x100;
        fontPrintStrWide(fontGetMesAdr(msg_buffer, n), 256, y, 180, 180);
        
        font.flag = bak;
    }
}

#line 1135
void mcDrawMenu(void) {
    fontClear();
    if (!(mc.status & (1 << MC_STATUS_06))) return;
    fontShadowOff();
    
    mcDrawBG();
    
    if (playing.language == 0) {
        fontCrushOn();
        mcDrawBGWord();
        fontCrushOff();
    }
    mcDrawBGWord();
    
    mcDmaKick();
    fontShadowOff();
    
    
    
    
    
    
    mcDrawFrame();
    
    mcDrawSlot();
    
    mcDrawStatus();
    d1cSend(spkDmaKick());
}

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawFrame);

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawSlot);

#include "gs.h"
#define MC_X_COORD(x) COORD((2048 - (512  / 2) + (x)))
#define MC_Y_COORD(y) COORD((2048 - (512  / 2) + (y)))

#line 1437
static void mcDrawPlace(short num, short y) {
    
    spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 7), 
                   GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_XYZ2), -65533, 0);
    (*spack.pos++) = SCE_GS_PRIM_LINESTRIP;
    (*spack.pos++) = SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0);
    (*spack.pos++) = MC_X_COORD(36)  | ((u_long) (0x700 + y) << 20);
    (*spack.pos++) = MC_X_COORD(476) | ((u_long) (0x700 + y) << 20);
    (*spack.pos++) = MC_X_COORD(476) | ((u_long) (0x727 + y) << 20); // y=39
    (*spack.pos++) = MC_X_COORD(36)  | ((u_long) (0x727 + y) << 20); // y=39
    (*spack.pos++) = MC_X_COORD(36)  | ((u_long) (0x700 + y) << 20);
    
    spkCloseGiftag();
    mcPutMes(num, 44, y + 4, 0, 0);
}

#line 1456
static void mcDrawAddInfo(MC_FILEINFO* fi, short y) {
    switch (mcw->menu_infotype) {
        case 0: {
            char buf[9]; // r29+0x30
            u_int itime; // r3
            itime = shFloatToInt(fi->time) / 60;
            if (itime > 600000 - 1) itime = 600000 - 1;
            sprintf(buf, "%4d:%02d", itime / 60, itime % 60);
            fontPrintStr(dicSetStr(buf), 316, y + 4);
            return;
        }

        case 1: {
            char buf[9]; // r29+0x40
            u_int itime; // r3
            itime = shFloatToInt(fi->total_time) / 60;
            if (itime > 600000 - 1) itime = 600000 - 1;
            sprintf(buf, "%4d:%02d", itime / 60, itime % 60);
            fontSetColorDirect(80, 80, 16, 128);
            fontPrintStr(dicSetStr(buf), 316, y + 4);
            return;
        }

        case 2: {
            u_short buf[8]; // r29+0x20
            u_short data[7] = { 313, 320, 285, 318, 311, 316, 231 }; // r29+0x50
            int i; // r6
            int n; // r7
            for (i = n = 0; i < 7; i++) {
                if (fi->status & (1 << i)) {
                    buf[n] = data[i];
                    n++;
                }
            }
            if (n) {
                buf[n] = 0xFFFF;
                fontPrintStr(buf, 468 - n * 22, y + 4);
            }
        }
    }
}

void mcDrawWarning(short num) {
    fontSetColorDirect(128, 128, 32, 128);
    mcPutMes(num, 256, 235, 1, 1);
}

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawStatus);

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawBG);

INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawBGWord);

static void mcDmaKick(void) {
    d1cSend(spkDmaKick());
    d1cSend(fontTexLoad(sh2gfw_Get_BaseTBP0for2D(), FONT_TEX_CLUT_ADR));
    d1cSend(fontFlush());
    spkResetOT2();
    fontClear();
}

static void mcLoadMenuData(void) {
    mc.status &= 0xFF9F;  
    if ((mcw->fid[0] = DataLoadMessage(SH2_MES_FILE_M_CARD)) == -2) {
        
        mc.status |= 0x20;
    }
    mcw->fid[1] = FcRead(data_menu_mc_savebg_raw, MemShare_gp_data_buf);
}

static void mcSoundCursor(void) {
    SeCall(10000, 1.0f, 0);
}

static void mcSoundDecide(void) {
    SeCall(10002, 1.0f, 0);
}

static void mcSoundSelect(void) {
    SeCall(10004, 1.0f, 0);
}

static void mcSoundCancel(void) {
    SeCall(10003, 1.0f, 0);
}

static void mcSoundError(void) {
    SeCall(10005, 1.0f, 0);
}

static void mcSoundStart(void) {
    SeCall(15002, 1.0f, 0);
}

INCLUDE_RODATA("asm/nonmatchings/MC/mc_menu", @1933);

INCLUDE_RODATA("asm/nonmatchings/MC/mc_menu", @2000);

INCLUDE_RODATA("asm/nonmatchings/MC/mc_menu", @2001);

INCLUDE_RODATA("asm/nonmatchings/MC/mc_menu", @2002);

INCLUDE_RODATA("asm/nonmatchings/MC/mc_menu", @2003);
