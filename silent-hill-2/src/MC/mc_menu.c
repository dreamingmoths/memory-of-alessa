#include "sh2_common.h"
#include "SH2_common/sh2sys.h"
#include "SH2_common/data_load.h"
#include "SH2_common/mem_share.h"
#include "SH2_common/pad.h"
#include "SH2_common/sh2dt.h"

#include "gs.h"
#include "candles.h"

#include "MC/mc.h"
#include "MC/mc_menu.h"

#include "Font/font.h"
#include "Font/dic.h"
#include "Font/fj_man.h"

#include "Multi_thr/filesys/fcread.h"
#include "Multi_thr/dma/dma1cmd.h"

#include "Effect/screen_effect.h"
#include "sound/sh_sound.h"
#include "data/daily.thu/data_menu_mc.h"
#include "shGs/sh2gfw_GS_NewLoopEnv.h"
#include "Fog/spack.h"

#define MC_MENU_SIZE       512
#define MC_MENU_SIZE_LOG2  9

#define MC_LIST_MARGIN     36
#define MC_LIST_ROW_HEIGHT 40
#define MC_SLOT_MARGIN     (MC_LIST_MARGIN + 1)

#define MC_DRAWBUFFER_OFFSET (2048 - (MC_MENU_SIZE / 2))

#define MC_COORD(v)     (MC_DRAWBUFFER_OFFSET + (v))
#define MC_VERTEX(x, y) ((MC_COORD(x) << 4) | ((u_long) (MC_COORD(y)) << 20))

#define MC_SLOT_FILE_Y(i) (MC_LIST_ROW_HEIGHT * i + 150)

static int mcCheckTimer(void);
static int mcMenuControl(void);
static int mcTellYesNo(void);
static int mcSelectData(void);
static int mcGetBlinkAlpha(void);
static int mcPutMes(short n, short x, short y, short align, short align2);
static void mcPutMes2(short n, short x, short y);
static void mcPutBigFont(short n, short y);
static void mcDrawFrame(void);
static void mcDrawSlot(void);
static void mcDrawPlace(short num, short y);
static void mcDrawAddInfo(MC_FILEINFO* fi, short y);
static void mcDrawWarning(short num);
static void mcDrawStatus(void);
static void mcDrawBG(void);
static void mcDrawBGWord(void);
static void mcDmaKick(void);
static void mcLoadMenuData(void);
static void mcSoundCursor(void);
static void mcSoundDecide(void);
static void mcSoundSelect(void);
static void mcSoundCancel(void);
static void mcSoundError(void);
static void mcSoundStart(void);

/**
 * Plot for the curve of the memory card slot tabs.
 */
static s_char tag_curve1[5][2] = {
    { 3,  18 },
    { 5,  10 },
    { 8,  5  },
    { 13, 1  },
    { 16, 0  },
};

static s_char tag_curve2[4][2] = {
    { 0,  8 },
    { 1,  3 },
    { 3,  1 },
    { 8,  0 },
};

static s_char mc_cs_mes[7] = {0x24, 0x23, 0x36, 0x41, 0x36, 0x23, 0x27};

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
            mc.status &= ~(1 << MC_STATUS_08);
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
                if (mc.status & (1 << MC_STATUS_01)) {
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
            if (mc.status & (1 << MC_STATUS_01)) {
                mcw->menu_step = 7;
                mcw->menu_sstep = 0;
            } else {
                if ((mc.status & (1 << MC_STATUS_00))) {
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
                        mc.status &= ~(1 << MC_STATUS_08);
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
                mc.status &= ~(1 << MC_STATUS_08);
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
                mc.status &= ~(1 << MC_STATUS_08);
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
            if (mc.status & (1 << MC_STATUS_01)) {

                mcw->menu_step = 12;
                mcw->menu_sstep = 0;
            } else {
                if ((mc.status & (1 << MC_STATUS_00))) {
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
                    mc.status &= ~(1 << MC_STATUS_08);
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
                mc.status &= ~(1 << MC_STATUS_08);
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

#line 650
int mcLoadMenu(void) {
    int i; // r4
    s_char port = mcw->menu_port;
    s_char n; // r5
    if (((mc.status & (1 << 2)) == 0) || (Sh2sys.step[SH2SYS_CONNECT] == 0)) {
        mcInit();
        mc.status |= (1 << MC_STATUS_02);
    }
    switch (mcw->menu_step) {
        case 0:
            mcLoadMenuData();
            mcw->saveload = 2;
            mcCheckAll();
            mc.status &= ~(1 << MC_STATUS_08);
            
            ScreenEffectFadeStart(3, 0.0);
            MCW_SET_MENU_STEP(1);
            sh2sys_step_3();
            break;
        case 1:
            if ((mc.status & (1 << 5)) == 0) {
                if (fsSync(1, mcw->fid[0]) < 0) break;
                mc.status |= (1 << MC_STATUS_05);    
                #line 674
            } else if (fsSync(1, mcw->fid[1]) >= 0) {
                mc.status |= (1 << MC_STATUS_06);
                ScreenEffectFadeStart(4, 1.5);
                mc.status |= (1 << MC_STATUS_03);
                MCW_SET_MENU_STEP(2);
            };
            break;
        case 2:
            if (((mcw->dirstatus[port][0] == 8)  || 
                 (mcw->dirstatus[port][0] == 0)) &&
                ((mcw->portstatus[port] == 2)    || 
                 (mcw->portstatus[port] == 3))) {
                mcw->dirstatus[port][0] = 1;
                mcCheckDir(port);
            }
            mcw->menu_info = -2;
            for (i = 0; i < 5; i++) {
                if (mcw->dirstatus[port][i] != 1) continue;
                
                mcw->menu_info = 27;
                break;
            
            }
            if (mcw->menu_info == -2) {
                
                
                switch (mcSelectData()) {
                    case 1:
                        n = mcw->menu_num[port];
                        if (((mcw->portstatus[port] != 2)  && 
                             (mcw->portstatus[port] != 3)) ||
                            (mcw->filemax[port] == 0)) {
                            mcSoundError();
                        } else if (
                            (mcw->fileinfo[mcw->menu_port][n].status & (1 << 7)) ||
                            (mcw->dirstatus[port][mcw->fileinfo[mcw->menu_port][n].dirid] == 6)) {
                            mcSoundError();
                        } else {
                            mcSoundDecide();
                            MCW_SET_MENU_STEP(3);
                        }
                        break;
                    case 2:
                        mc.status |= (1 << MC_STATUS_08);
                        MCW_SET_MENU_STEP(-1);
                        break;
                    case 0:
                        break;
                    case 4:
                        break;
                    case 5:
                        break;
                    case 6:
                        break;
                    case 3:
                        mcSoundError();
                        break;
                }
            }


            
            break;
        case 3:
            if (mcw->menu_sstep == 0) {
                Sh2sys.soft_reset = 0;
                mcLoadData(port, mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].dirid,
                           mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].fileid);
                mc.status |= (1 << MC_STATUS_08);
                mcw->menu_info = 42;
                MCW_SET_MENU_SSTEP();
            }
            if (mc.status & (1 << MC_STATUS_01)) {
                MCW_SET_MENU_STEP(5);
            } else if (mc.status & (1 << 0)) {
                MCW_SET_MENU_STEP(4);
            }
            break;
        case 4:
            if (mcw->menu_sstep == 0) {
                mcSoundStart();
                Sh2sys.soft_reset = TRUE;
                mcw->menu_info    = 43;
                MCW_SET_MENU_SSTEP();
            } else {
                mcCodecAll();
                MCW_SET_MENU_STEP(-3);
            }
            break;
        case 5:
            if (mcw->menu_sstep == 0) {
                mcSoundError();
                Sh2sys.soft_reset = 1;
                mcw->menu_info    = 44;
                mcw->menu_timer   = 90;
                MCW_SET_MENU_SSTEP();
            }
            if (mcCheckTimer()) {
                mc.status &= ~(1 << 8);
                MCW_SET_MENU_STEP(2);
            }
    }
    
    mcExec();
    if (mcMenuControl()) {
        fontClear();
        sh2sys_set_1(7);
        mcStepInit();
        return 1;
    }
    mcDrawMenu();
    if ((mcw->menu_step == -3) && ((mc.status & (1 << MC_STATUS_09)) == 0)) {
        ExtGameData();
        mc.status |= (1 << MC_STATUS_09);
        mcStepInit();
        Sh2sys.main_status = Sh2sys.main_status | 0x20;
        sh2sys_set_1(13);
        sh2sys_set_2(1);
    }
    return 0;
}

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

#line 898
int mcSelectData(void) {
    s_char port = mcw->menu_port; // r16
    short fmax = mcw->filemax[port] + (mcw->saveload < 2) - 1; // r17
    short num = mcw->menu_num[port]; // r18
    short base = mcw->menu_base[port]; /* r19 */ int an;
    if (mcw->menu_info == 27) {
        if (shPadTrigger(0, key_config.cancel)) {
            mcSoundCancel();
            return 2;
        } else if (shPadTrigger(0, PAD_KEY_L1) && port != 0) {
            mcw->menu_port   = 0;
            mcw->menu_scroll = 0.0f;
            mcSoundSelect();
            return 4;
        }  else if (shPadTrigger(0, PAD_KEY_R1) && port != 1) {
            mcw->menu_port   = 1;
            mcw->menu_scroll = 0.0f;
            mcSoundSelect();
            return 5;
        }
        return 0;
    }
    if (num < base) {
        num = base;
    }
    if (fmax >= 4 && num >= fmax - 1 && base != fmax - 4) {
        base = fmax - 4;
    }
    if (((num == 0) && (fmax != 0)) && (shPadTrigger(0, PAD_KEY_DPAD_UP))) {
        mcSoundCursor();
        num = fmax;
        if ((base = (fmax - 4))< 0) {
            base = 0;
        }
        mcw->menu_scroll = -1.0f;
    } else if (num > 0 && (shPadRepeat(0, PAD_KEY_DPAD_UP))) {
        mcSoundCursor();
        if ((--num <= base)) {
            if (base > 0) 
                base--;
        }
        
        mcw->menu_scroll = 1.0f;
    }
    if (((num == fmax) && (fmax != 0)) && (shPadTrigger(0, PAD_KEY_DPAD_DOWN))) {
        mcSoundCursor();
        num            = base            = 0;
        mcw->menu_scroll = 1.0f;
    } else if ((num < fmax) && (shPadRepeat(0, PAD_KEY_DPAD_DOWN))) {
        mcSoundCursor();
        if ((++num >= base + 4)) {
            if (base < (fmax - 4))
                base++;
        }
        
        mcw->menu_scroll = -1.0f;
    }
    if ((num > 0) && (shPadRepeat(0, PAD_KEY_DPAD_LEFT))) {
        mcSoundCursor();
        if (num == fmax) {
            if ((num -= 5) <= 0) {
                num =  base = 0;
            } else {
                if ((base =  ((num - 3))) < 0)
                    base = 0;
            }
        
        } else {
            base -= 5;    
            if ((num -= 5) < 0) {
                num =  base = 0;
            } else if (((base)) < 0) {
                base = 0;
            }
        } 
        mcw->menu_scroll = 1.0f;
    }
    if ((num < fmax) && (shPadRepeat(0, PAD_KEY_DPAD_RIGHT))) {
        mcSoundCursor();
        if (num == 0) {
            if ((num = fmax) < 5) {
                num = fmax;
            } else {
                base = 2;
                num = 5;
            }
        } else {
            if ((base += 5) >= fmax - 4) {
                if ((num = fmax) < 5) {
                    base = 0;
                } else {
                    base = (fmax - 4);
                }
            } else {
                num += 5;
            }
        }
        mcw->menu_scroll = -1.0f;
    }
    
    an = shPadPress(0, PAD_KEY_ANALOG_LEFT_Y);
    if (an > 96 && an < 160) {
        mcw->menu_an_count = 0.0f;
    } else if (an < PAD_KEY_ANALOG_LEFT_Y) {
        if (mcw->menu_an_count == 0.0f) {
            mcw->menu_an_count = -1.000001f;
        } else {
            mcw->menu_an_count -= (shIntToFloat(96 - an) / 9.6f) * shGetDT();
        }
    } else {
        if (mcw->menu_an_count == 0.0f) {
            mcw->menu_an_count = 1.000001f;
        } else {
            mcw->menu_an_count += (shIntToFloat(an - 160) / 9.6f) * shGetDT();
        }
    }
    if (num > 0 && (mcw->menu_an_count < -1.0f)) {
        mcw->menu_an_count += 1.0f;
        mcSoundCursor();
        if (--num <= base) {
            if (base > 0) {
                base--;
            }
        }
        mcw->menu_scroll = 1.0f;
    }
    if (num < fmax && mcw->menu_an_count > 1.0f) {
        mcw->menu_an_count -= 1.0f;
        mcSoundCursor();
        if (++num >= base + 4) {
            if (base < fmax - 4)
                base++;
        }
        
        mcw->menu_scroll = -1.0f;
    }
    
    mcw->menu_num[port]  = num;
    mcw->menu_base[port] = base;
    if (shPadRepeat(0, key_config.light)) {
        if (++mcw->menu_infotype >= ((mc.status & (1 << 4)) ? 3 : 2) ) {
            mcw->menu_infotype = 0;
        }
    }
    if (shPadTrigger(0, key_config.enter)) {
        return 1;
    } else if (shPadTrigger(0, key_config.cancel)) {
        mcSoundCancel();
        return 2;
    } else if (shPadTrigger(0, PAD_KEY_SELECT)) {
        return 3;
    }
    
    
    
    
    
    
    
    
    if ((shPadTrigger(0, PAD_KEY_L1)) && port != 0) {
        mcw->menu_port   = 0;
        mcw->menu_scroll = 0.0f;
        mcSoundSelect();
        return 4;
    } else if ((shPadTrigger(0, PAD_KEY_R1)) && port != 1) {
        mcw->menu_port   = 1;
        mcw->menu_scroll = 0.0f;
        mcSoundSelect();
        return 5;
    }
    return 0;
}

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

#ifdef NON_MATCHING
#line 1168
void mcDrawFrame(void) {
    int i; // r2
    int d = mcw->menu_port == 0 ? -1 : 1; // r2
    spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 2),
                   GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ),
                   -MAX_INT + 1, 0);
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
    (*spack.pos++) = SCE_GS_SET_RGBAQ(48, 0, 0, 64, 0);
    spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 1), SCE_GS_XYZ2);
    for (i = 4; i >= 0; i--) {
        (*spack.pos++) = MC_VERTEX(256 - d * tag_curve1[i][0], 
                                   60 + tag_curve1[i][1]);
        (*spack.pos++) = MC_VERTEX(256 - d * (235 - tag_curve1[i][0]),
                                   60 + tag_curve1[i][1]);
    }
    (*spack.pos++) = MC_VERTEX(256, 100);
    (*spack.pos++) = MC_VERTEX(256 - d * 235, 100);
    spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 8), GIF_REGLIST(SCE_GS_PRIM, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_PRIM, SCE_GS_RGBAQ));
    
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
    (*spack.pos++) = MC_VERTEX(256 - d * 235, 100);
    for (i = 3; i >= 0; i--) {
        (*spack.pos++) = MC_VERTEX(256 - d * (235 - tag_curve2[i][0]),
                                   100 + tag_curve2[i][1]);
    }
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
    (*spack.pos++) = SCE_GS_SET_RGBAQ(0, 0, 0, 96, 0);
    
    spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 1), SCE_GS_XYZ2);
    (*spack.pos++) = MC_VERTEX(256 + d * 235, 100);
    for (i = 0; i < 5; i++) {
        (*spack.pos++) = MC_VERTEX(256 + d * (235 - tag_curve1[i][0]),
                                   60 + tag_curve1[i][1]);
    }
    for (i = 4; i >= 0; i--) {
        (*spack.pos++) = MC_VERTEX(256 + d * tag_curve1[i][0],
                                   60 + tag_curve1[i][1]);
    }
    (*spack.pos++) = MC_VERTEX(256, 100);
    for (i = 3; i >= 0; i--) {
        (*spack.pos++) = MC_VERTEX(256 - d * (235 - tag_curve2[i][0]),
                                   100 + tag_curve2[i][1]);
    }
    for (i = 0; i < 4; i++) {
        (*spack.pos++) = MC_VERTEX(256 - d * (235 - tag_curve2[i][0]),
                                   370 - tag_curve2[i][1]);
    }
    for (i = 3; i >= 0; i--) {
        (*spack.pos++) = MC_VERTEX(256 + d * (235 - tag_curve2[i][0]),
                                   370 - tag_curve2[i][1]);
    }
    (*spack.pos++) = MC_VERTEX(256 + d * 235, 100);
    spkCloseGiftag();
    
    fontCrushOn();
    if (mcw->menu_port == 0) {
        fontSetColorDirect(128, 128, 96, 80);
    } else {
        fontSetColorDirect(0, 0, 0, 48);
    }
    mcPutMes(48, 139, 80, 1, 1);
    if (mcw->menu_port == 1) {
        fontSetColorDirect(128, 128, 96, 80);
    } else {
        fontSetColorDirect(0, 0, 0, 48);
    }
    mcPutMes(49, 373, 80, 1, 1);
    fontCrushOff();
}

#line 1281
static void mcDrawSlot(void) {
    s_char port = mcw->menu_port; // r2
    int fmax = mcw->filemax[port]; // r16
    int i, n, s; // r17, r18, r19

    if (mcw->menu_info == 27) {
        mcDrawWarning(27);
        return;
    }
    
    switch (mcw->portstatus[port]) {
        case 0:
        case 1:
            if (mcw->saveload < 2   &&
                mcw->menu_step == 3 && mcw->menu_sstep == 2) {
                mcDrawWarning(37);
            }
            return;
        case 5:
            mcw->menu_num[port] = mcw->menu_base[port] = mcw->filemax[port] = 0;
            mcDrawWarning(28);
            return;
        case 4:
            mcDrawWarning(29);
            return;
        case 6:
        case 7:
            mcDrawWarning(31);
            return;
    }
    if (mcw->saveload >= 2 && fmax == 0) {
        mcDrawWarning(33);
        return;
    }
    
    fontSetColorDirect(128, 128, 96, 128);
    n = 0;
    if (mcw->menu_num[port] < fmax) {
        n = mcw->fileinfo[mcw->menu_port][mcw->menu_num[port]].dirid + 1;
    } else {
        int i;
        for (i = 0; i < 5; i++) {
            if (mcw->dirstatus[port][i] == 3 ||
                mcw->dirstatus[port][i] == 4) {
                n = i + 1;
                mcw->menu_newdir = i;
                break;
            }
        }
        if (n == 0) {
            for (i = 0; i < 5; i++) {
                if (mcw->dirstatus[port][i] == 2) {
                    n = i + 1;
                    mcw->menu_newdir = i;
                    break;
                }
            }
        }
    }
    if (n > 0 && n < 6) {
        font.mes_v[0][0] = n + 16;
        font.mes_v[0][1] = 0xFFFF;
        if (mc.status & (1 << MC_STATUS_05)) {
            fontPrintStr(fontGetMesAdr(msg_buffer, 64), 36, 110);
        }
    }
    
    
    n = mcw->menu_base[port];
    for (i = 0; i < 5; i++, n++) {
        if (n > fmax) break;
            fontSetColorDirect(128, 128, 128, 128);
        if (n == fmax) {
            if (mcw->saveload < 2) {
                if (mcw->menu_step == (s = 6)) {
                    if (mcw->menu_bk == 0) {
                        mcw->menu_bk = 1;
                    }
                    s = mcw->menu_bk;
                } else if (mcw->menu_step != 4) {
                    s = mcCheckCanSave(port);
                    if (s == 5 && fmax == 0) return;
                    mcw->menu_bk = s;
                } else {
                    if (mcw->menu_num[port] == n) {
                        s = 6;
                    } else {
                        s = mcw->menu_bk;        
                    }
                }
                mcDrawPlace(mc_cs_mes[s], MC_SLOT_FILE_Y(i));
                break;
            } else {
                break;
            }
        }
        if (mcw->fileinfo[mcw->menu_port][n].status & (1 << 7)) {
            int id = mcw->fileinfo[mcw->menu_port][n].dirid; // @note not in dwarf
            if (id < 0 || id >= 5 ||
                mcw->dirstatus[port][id] == 6) {
                mcDrawPlace(34, MC_SLOT_FILE_Y(i));
            } else {
                mcDrawPlace(45, MC_SLOT_FILE_Y(i));
            }
        } else {
            mcDrawPlace(mcw->fileinfo[mcw->menu_port][n].scene, MC_SLOT_FILE_Y(i));
            mcDrawAddInfo(&mcw->fileinfo[mcw->menu_port][n], MC_SLOT_FILE_Y(i));
        }
    }
    
    n = mcw->menu_num[port] - mcw->menu_base[port];
    s = (int) (40.0f * mcw->menu_scroll);
    spkOpenDGiftag(SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_REGLIST, 4),
                   GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_PRIM), -65532, 0U);
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, SCE_GS_TRUE /* alpha blend */, 0, 0, 0, 0);
    (*spack.pos++) = 0x208080 | ((mcGetBlinkAlpha() + 32) << 24); // 128, 128, 32
    (*spack.pos++) = MC_VERTEX(MC_LIST_MARGIN,                MC_SLOT_FILE_Y(n) + s);
    (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_LIST_MARGIN, MC_LIST_ROW_HEIGHT - 1 + MC_SLOT_FILE_Y(n) + s);
    spkCloseGiftag();
    
    if (mcw->menu_base[port] == 0) {
        spkOpenDGiftag(SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_REGLIST, 8), GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_XYZ2), -65533, 0U);
    
        (*spack.pos++) = SCE_GS_PRIM_TRI;
        (*spack.pos++) = SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0);
        (*spack.pos++) = MC_VERTEX(MC_SLOT_MARGIN,                      151);
        (*spack.pos++) = MC_VERTEX(MC_SLOT_MARGIN + 6,                  151);
        (*spack.pos++) = MC_VERTEX(MC_SLOT_MARGIN,                      157);
        (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_SLOT_MARGIN,       151);
        (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - (MC_SLOT_MARGIN + 6), 151);
        (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_SLOT_MARGIN,       157);
        spkCloseGiftag();
    }
    if (mcw->saveload < 2) fmax++;
    if (mcw->menu_base[port] >= (fmax - 5)) {
        
        fmax = fmax < 5 ? fmax : 5;
        spkOpenDGiftag(SCE_GIF_SET_TAG(0, 1, 0, 0, SCE_GIF_REGLIST, 8), GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_XYZ2), -65533, 0U);
        
        (*spack.pos++) = SCE_GS_PRIM_TRI;
        (*spack.pos++) = SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0);
        (*spack.pos++) = MC_VERTEX(MC_SLOT_MARGIN,                      149 + fmax * MC_LIST_ROW_HEIGHT);
        (*spack.pos++) = MC_VERTEX(MC_SLOT_MARGIN + 6,                  149 + fmax * MC_LIST_ROW_HEIGHT);
        (*spack.pos++) = MC_VERTEX(MC_SLOT_MARGIN,                      143 + fmax * MC_LIST_ROW_HEIGHT);
        (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_SLOT_MARGIN,       149 + fmax * MC_LIST_ROW_HEIGHT);
        (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - (MC_SLOT_MARGIN + 6), 149 + fmax * MC_LIST_ROW_HEIGHT);
        (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_SLOT_MARGIN,       143 + fmax * MC_LIST_ROW_HEIGHT);
        spkCloseGiftag();
    }
}
#else
RODATA_PAD_TO(0x00399A10);
INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawFrame);
INCLUDE_ASM("asm/nonmatchings/MC/mc_menu", mcDrawSlot);
#endif

#line 1437
static void mcDrawPlace(short num, short y) {
    // draws the location text in each listing
    spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 7), 
                   GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_XYZ2), -65533, 0);
    (*spack.pos++) = SCE_GS_PRIM_LINESTRIP;
    (*spack.pos++) = SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0);
    (*spack.pos++) = MC_VERTEX(MC_LIST_MARGIN, y);
    (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_LIST_MARGIN, y);
    (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE - MC_LIST_MARGIN, y + (MC_LIST_ROW_HEIGHT - 1));
    (*spack.pos++) = MC_VERTEX(MC_LIST_MARGIN, y + (MC_LIST_ROW_HEIGHT - 1));
    (*spack.pos++) = MC_VERTEX(MC_LIST_MARGIN, y);
    
    spkCloseGiftag();
    mcPutMes(num, MC_LIST_MARGIN + 8, y + 4, 0, 0);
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

#line 1509
static void mcDrawStatus(void) {
    s_char buf[32]; // r29+0x30
    int n;          // r2
    int x;          // r16
    int y;          // r17

    if (mcw->menu_info == -2) {
        n = mcw->menu_num[mcw->menu_port];
        if (n >= mcw->filemax[mcw->menu_port]) {
            if (mcw->saveload < 2) {
                fontSetColor(0);
                sprintf(buf, "%s%d", playing.language != Sh2Language_Japanese ? "\\h" : "", mcw->free[mcw->menu_port]);
                fontSetMes(0, dicSetStr(buf));
                switch (mcCheckCanSave(mcw->menu_port)) {
                    case 0:
                        mcPutMes2(71, 256, 404);
                        mcPutMes2(72, 256, 448);
                        break;
                    case 1:
                        mcPutMes2(70, 256, 404);
                        mcPutMes2(72, 256, 448);
                        break;
                }
            }
            return;
        } else if ((mcw->fileinfo[mcw->menu_port][n].status & (1 << 7))) {
            if (mcw->saveload <= 1) {
                fontSetColor(0);
                mcPutMes2(73, 256, 448);
            }
            if (mcw->dirstatus[mcw->menu_port][mcw->fileinfo[mcw->menu_port][n].dirid] != 6) {
                fontSetColor(10);
                fontWide(24, 36);
                mcPutMes(60, 46, 404, 0, 1);
                fontAllCenterOn();
                fontAllCenter2On();
                sprintf(buf, "\\h%d", mcw->fileinfo[mcw->menu_port][n].fileid + 1);
                fontPrintStr(dicSetStr(buf), 156, 404);
                fontAllCenterOff();
                fontAllCenter2Off();
            }
            return;
        } else {
            fontSetColorDirect(96, 96, 96, 128);
            fontSetColor(10);
            fontWide(24, 36);
            mcPutMes(60, 46, 404, 0, 1);
            mcPutMes(62, 266, 404, 0, 1);
            mcPutMes(55, 46, 448, 0, 1);
            mcPutMes(56, 266, 448, 0, 1);
            fontAllCenterOn();
            fontAllCenter2On();
            sprintf(buf, "\\h%d", mcw->fileinfo[mcw->menu_port][n].fileid + 1);
            fontPrintStr(dicSetStr(buf), 156, 404);
            sprintf(buf, "\\h%d", mcw->fileinfo[mcw->menu_port][n].savecount);
            fontPrintStr(dicSetStr(buf), 376, 404);
            if ((mcw->fileinfo[mcw->menu_port][n].b_level > 0) && (mcw->fileinfo[mcw->menu_port][n].b_level < 4)) {
                mcPutMes(mcw->fileinfo[mcw->menu_port][n].b_level + 56, 186, 448, 1, 1);
            }
            mcPutMes(mcw->fileinfo[mcw->menu_port][n].r_level + 57, 406, 448, 1, 1);
            fontAllCenterOff();
            fontAllCenter2Off();
        }
        return;
    } else if ((mcw->menu_info == -1) || (mcw->menu_info == 27)) {
        return;
    }
    fontSetColorDirect(128, 128, 128, 128);
    mcPutMes(mcw->menu_info, 256, 404, 1, 1);
    if ((mcw->menu_info == 37) || (mcw->menu_info == 39 || (mcw->menu_info == 42))) {
        mcPutMes(63, 256, 448, 1, 1);
    } else if (mcw->menu_yesno) {
        if (mcw->menu_yesno == 1) {
            x = 200;
        } else {
            x = 312;
        }
        if (mcw->menu_info == 66) {
            y = 458;
        } else {
            y = 448;
        }
        fontSetYesNo(y - 14);
        spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 4),
                       GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2), -65531, 0);
        (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, SCE_GS_TRUE, 0, 0, 0, 0);
        (*spack.pos++) = 0x208080 | ((mcGetBlinkAlpha() + 32) << 24);
        (*spack.pos++) = MC_VERTEX(-40 + x, -14 + y);
        (*spack.pos++) = MC_VERTEX(40 + x, 18 + y);
        spkCloseGiftag();
    }
}

#line 1609
static void mcDrawBG(void) {
    int y; // r17
    int base = sh2gfw_Get_BaseTBP0for2D(); // r16
    spkStartEnvLoadImage(16);
    for (y = 0; y < MC_MENU_SIZE; y += MC_MENU_SIZE / 4) {
        spkSetEnvLoadImage(MemShare_gp_data_buf + y * MC_MENU_SIZE * 3, base, MC_MENU_SIZE / 64, SCE_GS_PSMCT24, 0, y, MC_MENU_SIZE, MC_MENU_SIZE / 4);
    }
    spkEndEnvLoadImage();
    
    spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD, -MAX_INT, 16);
    spkAddressData(SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, /* b */ SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, /* d */ SCE_GS_ALPHA_CD, 0), SCE_GS_ALPHA_1);
    spkAddressData(SCE_GS_SET_TEST_1(SCE_GS_FALSE, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_KEEP, SCE_GS_FALSE, 0, SCE_GS_TRUE, SCE_GS_ZALWAYS), SCE_GS_TEST_1);
    spkAddressData(SCE_GS_SET_TEX1(0, 0, SCE_GS_NEAREST, SCE_GS_NEAREST, 0, 0, 0), SCE_GS_TEX1_1);
    spkAddressData(SCE_GS_SET_ZBUF(917504 / 2048, SCE_GS_PSMZ16S, SCE_GS_TRUE), SCE_GS_ZBUF_1);
    spkAddressData(0, SCE_GS_TEXFLUSH);
    spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 7), GIF_REGLIST(SCE_GS_PRIM, SCE_GS_TEX0_1, SCE_GS_RGBAQ, SCE_GS_ST, SCE_GS_XYZ3, SCE_GS_ST, SCE_GS_XYZ2));
    
    (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, SCE_GS_TRUE, 0, 0, 0, 0, 0, 0);
    
    (*spack.pos++) = SCE_GS_SET_TEX0(base, MC_MENU_SIZE / 64, SCE_GS_PSMCT24, MC_MENU_SIZE_LOG2, MC_MENU_SIZE_LOG2, SCE_GS_FALSE /* rgb */, SCE_GS_MODULATE, 0, SCE_GS_PSMCT32, 0, 0, 0);
    (*spack.pos++) = SCE_GS_SET_RGBAQ(64, 64, 64, 128, FLOAT_ONE);
    (*spack.pos++) = SCE_GS_SET_ST(0, 0);
    (*spack.pos++) = MC_VERTEX(0, 0);
    (*spack.pos++) = SCE_GS_SET_ST(FLOAT_ONE, FLOAT_ONE);
    (*spack.pos++) = MC_VERTEX(MC_MENU_SIZE, MC_MENU_SIZE);
    spkCloseGiftag();
}

#line 1640
void mcDrawBGWord(void) {
    int i, n, y;
    if (playing.language == Sh2Language_Japanese) {
        fontSetColorDirect(128, 128, 128, 16);
    } else {
        fontSetColorDirect(128, 128, 128, 28);
    }
    y = 166 - shFloatToInt((3.0f * (180.0f * mcw->menu_scroll)) / 2.0f);
    for (i = -2; i < 3; i++) {
        n = i + mcw->menu_num[mcw->menu_port];
        if (n >= 0 && n < mcw->filemax[mcw->menu_port]) {
            if (!(mcw->fileinfo[mcw->menu_port][n].status & (1 << 7)))
                mcPutBigFont(mcw->fileinfo[mcw->menu_port][n].scene, y + i * 270);
        }
    }
}

static void mcDmaKick(void) {
    d1cSend(spkDmaKick());
    d1cSend(fontTexLoad(sh2gfw_Get_BaseTBP0for2D(), FONT_TEX_CLUT_ADR));
    d1cSend(fontFlush());
    spkResetOT2();
    fontClear();
}

static void mcLoadMenuData(void) {
    mc.status &= ~((1 << MC_STATUS_05) | (1 << MC_STATUS_06));  
    if ((mcw->fid[0] = DataLoadMessage(SH2_MES_FILE_M_CARD)) == -2) {
        
        mc.status |= (1 << MC_STATUS_05);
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
