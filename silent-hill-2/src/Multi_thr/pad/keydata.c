#include "Multi_thr/pad/keydata.h"
#include "sce/libpad.h"

#define KEY_ANALOG_RIGHT_X   (4)
#define KEY_ANALOG_RIGHT_Y   (5)
#define KEY_ANALOG_LEFT_X    (6)
#define KEY_ANALOG_LEFT_Y    (7)
#define KEY_DPAD_RIGHT       (8)
#define KEY_DPAD_LEFT        (9)
#define KEY_DPAD_UP          (10)
#define KEY_DPAD_DOWN        (11)
#define KEY_TRIANGLE         (12)
#define KEY_CIRCLE           (13)
#define KEY_CROSS            (14)
#define KEY_SQUARE           (15)
#define KEY_L1               (16)
#define KEY_R1               (17)
#define KEY_L2               (18)
#define KEY_R2               (19)
#define KEY_L3               (20)
#define KEY_R3               (21)
#define KEY_START            (22)
#define KEY_SELECT           (23)
#define DPAD_HORIZONTAL_DIFF (24)
#define DPAD_VERTICAL_DIFF   (25)
#define GET_PAD_BIT(field, bit) ((field & bit) != 0);
#define SET_ADJUST_PRS(key, entry)                          \
if (pd[key] != 0) {                                     \
    pd[key] = adjust_prs.##entry[(u_char)pd[key] >> 4]; \
}

int keyhistcnt; // size: 0x4, address: 0x0
int keyhistcnt_dummy; // size: 0x4, address: 0x0
shGameKeyData keyhist[1]; // size: 0x8, address: 0x0
static shSysKeyAdjustData adjust_prs = {
        /* .an6 = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .an4 = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .an8 = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .an2 = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anA = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anO = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anX = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anD = */   {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anL1 = */  {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anR1 = */  {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anL2 = */  {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anR2 = */  {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 191, 191, 255, 255},
        /* .anL3 = */  {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 91,  191, 255, 255},
        /* .anR3 = */  {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 91,  191, 255, 255},
        /* .anSta = */ {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 91,  191, 255, 255},
        /* .anSel = */ {127, 127, 127, 127, 127, 127, 127, 127, 191, 191, 191, 191, 91,  191, 255, 255},
};
shGameKeyAssign gkey_assign = {
        /* .type = */ 0,
        /* .dirAx = */ 17,
        /* .dirAy = */ 34,
        /* .dirBx = */ 4,
        /* .dirBy = */ 8,
        /* .dirCx = */ 4,
        /* .dirCy = */ 8,
        /* .drink = */ 4096,
        /* .radio = */ 8192,
        /* .light = */ 32,
        /* .item = */ 16384,
        /* .map = */ 16,
        /* .decide = */ 64,
        /* .cancel = */ 128,
        /* .skip = */ 16,
        /* .pause = */ 32768,
        /* .action = */ 64,
        /* .dash = */ 128,
        /* .lslide = */ 256,
        /* .rslide = */ 512,
        /* .ready = */ 2048,
        /* .view = */ 1024,
};
static int st_idx_conv[6] = { 6, 7, 4, 5, 24, 25 }; // size: 0x18, address: 0x33B570























































































































































































































































































int shSysKeyNormalize(s_char* paddata) {
    int stat; // r2
    int idlen; // r2
    u_short button; // r3
    u_char* pd; // r2
    int an; // r2
    int add; // r5

    if (paddata == NULL) return false;

    pd = paddata;
    if (pd[0] == 0) { //is communication successful ?

        idlen = pd[1];
        button = (pd[3] << 8) | pd[2];
    } else {
        idlen = 0;
        button = 0;
    }


    if (idlen == 0x79) { // checking if controller is in pressure-sensitive mode?
        //@todo: macro here? 🫩️
        if (pd[KEY_TRIANGLE]   == 0) pd[KEY_TRIANGLE]   = GET_PAD_BIT(button, scePadButtonTriangle);
        if (pd[KEY_CIRCLE]     == 0) pd[KEY_CIRCLE]     = GET_PAD_BIT(button, scePadButtonCircle);
        if (pd[KEY_CROSS]      == 0) pd[KEY_CROSS]      = GET_PAD_BIT(button, scePadButtonCross);
        if (pd[KEY_SQUARE]     == 0) pd[KEY_SQUARE]     = GET_PAD_BIT(button, scePadButtonSquare);
        if (pd[KEY_L1]         == 0) pd[KEY_L1]         = GET_PAD_BIT(button, scePadButtonL1);
        if (pd[KEY_R1]         == 0) pd[KEY_R1]         = GET_PAD_BIT(button, scePadButtonR1);
        if (pd[KEY_L2]         == 0) pd[KEY_L2]         = GET_PAD_BIT(button, scePadButtonL2);
        if (pd[KEY_R2]         == 0) pd[KEY_R2]         = GET_PAD_BIT(button, scePadButtonR2);
        if (pd[KEY_DPAD_RIGHT] == 0) pd[KEY_DPAD_RIGHT] = GET_PAD_BIT(button, scePadButtonDpadRight);
        if (pd[KEY_DPAD_LEFT]  == 0) pd[KEY_DPAD_LEFT]  = GET_PAD_BIT(button, scePadButtonDpadLeft);
        if (pd[KEY_DPAD_UP]    == 0) pd[KEY_DPAD_UP]    = GET_PAD_BIT(button, scePadButtonDpadUp);
        if (pd[KEY_DPAD_DOWN]  == 0) pd[KEY_DPAD_DOWN]  = GET_PAD_BIT(button, scePadButtonDpadDown);
    } else {

        pd[KEY_TRIANGLE]   = -GET_PAD_BIT(button, scePadButtonTriangle);
        pd[KEY_CIRCLE]     = -GET_PAD_BIT(button, scePadButtonCircle);
        pd[KEY_CROSS]      = -GET_PAD_BIT(button, scePadButtonCross);
        pd[KEY_SQUARE]     = -GET_PAD_BIT(button, scePadButtonSquare);
        pd[KEY_L1]         = -GET_PAD_BIT(button, scePadButtonL1);
        pd[KEY_R1]         = -GET_PAD_BIT(button, scePadButtonR1);
        pd[KEY_L2]         = -GET_PAD_BIT(button, scePadButtonL2);
        pd[KEY_R2]         = -GET_PAD_BIT(button, scePadButtonR2);

        pd[KEY_DPAD_RIGHT] = -GET_PAD_BIT(button, scePadButtonDpadRight);
        pd[KEY_DPAD_LEFT]  = -GET_PAD_BIT(button, scePadButtonDpadLeft);
        pd[KEY_DPAD_UP]    = -GET_PAD_BIT(button, scePadButtonDpadUp);
        pd[KEY_DPAD_DOWN]  = -GET_PAD_BIT(button, scePadButtonDpadDown);
    }

    switch (idlen >> 4) {
        case 0:
        case 1:
        case 3:
        case 4:

            pd[KEY_ANALOG_RIGHT_X]   = 128;
            pd[KEY_ANALOG_RIGHT_Y]   = 128;
            pd[KEY_ANALOG_LEFT_X]    = 128;
            pd[KEY_ANALOG_LEFT_Y]    = 128;
            pd[DPAD_HORIZONTAL_DIFF] = 128;
            pd[DPAD_VERTICAL_DIFF]   = 128;
    }








    stat = pd[KEY_DPAD_RIGHT] - pd[KEY_DPAD_LEFT];
    add = stat >> 1;
    if ((add == 0) && (stat != 0)) {
        if (stat > 0) add = 1;
        if (stat < 0) add = 0;
    }
    pd[DPAD_HORIZONTAL_DIFF] = add + 128;

    stat = pd[KEY_DPAD_DOWN] - pd[KEY_DPAD_UP];
    an = stat >> 1;
    if ((an == 0) && (stat != 0)) {
        if (stat > 0) an = 1;
        if (stat < 0) an = 0;
    }
    pd[DPAD_VERTICAL_DIFF] = an + 128;



    pd[KEY_L3]     = -GET_PAD_BIT(button, scePadButtonL3);
    pd[KEY_R3]     = -GET_PAD_BIT(button, scePadButtonR3);
    pd[KEY_START]  = -GET_PAD_BIT(button, scePadButtonStart);
    pd[KEY_SELECT] = -GET_PAD_BIT(button, scePadButtonSelect);

    return true;
}
int shSysKeyAdjust(s_char* paddata) {
    u_char* pd; // r2
    int i; // r5
    int st; // r2
    int idx; // r2
    if (paddata == NULL) return false;
    pd = paddata;


    SET_ADJUST_PRS(KEY_DPAD_RIGHT, AN_6);
    SET_ADJUST_PRS(KEY_DPAD_LEFT, AN_4);
    SET_ADJUST_PRS(KEY_DPAD_UP, AN_8);
    SET_ADJUST_PRS(KEY_DPAD_DOWN, AN_2);
    SET_ADJUST_PRS(KEY_TRIANGLE, AN_A);
    SET_ADJUST_PRS(KEY_CIRCLE, AN_O);
    SET_ADJUST_PRS(KEY_CROSS, AN_X);
    SET_ADJUST_PRS(KEY_SQUARE, AN_D);
    SET_ADJUST_PRS(KEY_L1, AN_L1);
    SET_ADJUST_PRS(KEY_R1, AN_R1);
    SET_ADJUST_PRS(KEY_L2, AN_L2);
    SET_ADJUST_PRS(KEY_R2, AN_R2);
    SET_ADJUST_PRS(KEY_L3, AN_L3);
    SET_ADJUST_PRS(KEY_R3, AN_R3);
    SET_ADJUST_PRS(KEY_START, AN_STA);
    SET_ADJUST_PRS(KEY_SELECT, AN_SEL);













    for (i = 0; i < 6; i++) {
        idx = st_idx_conv[i];
        st = pd[idx];
        if (st < 84)       st = -((84 - st)/12);
        else if (st > 171) st = ((st - 171)/12);
        else               st = 0;
        pd[idx] = st * 16;
    }


    return true;
}

static u_int shGameKeyGetAnalog(s_char* paddata, u_short an_assign, int bit) {
    u_char* pd; // r2
    int an_idx; // r8
    int key; // r2
    int k; // r3

    pd = paddata;
    an_idx = 8;
    key = 0;

    for (; an_assign != 0 && 23 >= an_idx; an_assign >>= 1, an_idx++) {


        if (an_assign & 1) {
            k = pd[an_idx] >> (8 - bit);
            if (k == 0 && pd[an_idx] != 0) k = 1;
            if (key < k)                   key = k;
            if (key != ((1 << bit) - 1))   break;
        }
    }
    return key;
}
static u_int shGameKeyGetStick(s_char* paddata, u_char st_assign, int bit) {
    int minus_absmax; // r7
    int plus_absmax; // r8
    int st; // r2
    int key; // r2
    int st_idx; // r2
    int st_idx_idx; // r9
    minus_absmax = 0;
    plus_absmax = 0;




    for (st_idx_idx = 0; st_assign != 0 && st_idx_idx < 6; st_assign >>= 1, st_idx_idx++) {


        if (st_assign & 1) {
            st_idx = st_idx_conv[st_idx_idx];
            st = paddata[st_idx]; key = st >> (8 - bit);
            if (key == 0) {

                if (st > 0) key = 1;
                if (st < 0) key = -1;
            }
            if (key < 0) {

                if (key < minus_absmax) minus_absmax = key;
            } else {

                if (plus_absmax < key) plus_absmax = key;
            }
        }
    }
    return plus_absmax + minus_absmax;

}







int shGameKeyConvert(shGameKeyData* key, s_char* paddata) {
    if (key == NULL)     return 0;
    if (paddata == NULL) return 0;


    key->f.DRINK  = shGameKeyGetAnalog(paddata,gkey_assign.DRINK, 1);
    key->f.RADIO  = shGameKeyGetAnalog(paddata,gkey_assign.RADIO, 1);
    key->f.LIGHT  = shGameKeyGetAnalog(paddata,gkey_assign.LIGHT, 1);
    key->f.ITEM   = shGameKeyGetAnalog(paddata,gkey_assign.ITEM,  1);
    key->f.MAP    = shGameKeyGetAnalog(paddata,gkey_assign.MAP,   1);
    key->f.DECIDE = shGameKeyGetAnalog(paddata,gkey_assign.DECIDE,1);
    key->f.CANCEL = shGameKeyGetAnalog(paddata,gkey_assign.CANCEL,1);
    key->f.SKIP   = shGameKeyGetAnalog(paddata,gkey_assign.SKIP,  1);
    key->f.PAUSE  = shGameKeyGetAnalog(paddata,gkey_assign.PAUSE, 1);


    key->f.ACTION = shGameKeyGetAnalog(paddata,gkey_assign.ACTION,2);
    key->f.DASH   = shGameKeyGetAnalog(paddata,gkey_assign.DASH,  2);
    key->f.LSLIDE = shGameKeyGetAnalog(paddata,gkey_assign.LSLIDE,2);
    key->f.RSLIDE = shGameKeyGetAnalog(paddata,gkey_assign.RSLIDE,2);
    key->f.READY  = shGameKeyGetAnalog(paddata,gkey_assign.READY, 2);
    key->f.VIEW   = shGameKeyGetAnalog(paddata,gkey_assign.VIEW,  2);


    key->f.AX     = shGameKeyGetStick(paddata,gkey_assign.DIR_AX, 4);
    key->f.AY     = shGameKeyGetStick(paddata,gkey_assign.DIR_AY, 4);
    key->f.BX     = shGameKeyGetStick(paddata,gkey_assign.DIR_BX, 2);
    key->f.BY     = shGameKeyGetStick(paddata,gkey_assign.DIR_BY, 2);
    key->f.CX     = shGameKeyGetStick(paddata,gkey_assign.DIR_CX, 4);
    key->f.CY     = shGameKeyGetStick(paddata,gkey_assign.DIR_CY, 4);

    return 1;
}





















































































































void shGameKeyGetAssign(shGameKeyAssign* assign) {
    if (assign != NULL) *assign = gkey_assign;
}

void shGameKeySetAssign(shGameKeyAssign* assign) {
    if (assign != NULL) gkey_assign = *assign;
}

