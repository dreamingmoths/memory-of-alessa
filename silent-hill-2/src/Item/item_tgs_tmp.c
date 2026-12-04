#include "sh2_common.h"

#include "candles.h"
#include "gamemain.h"

#include "data/daily.thu/data_pic_etc.h"

#include "Event/item.h"
#include "Event/picture.h"

#include "Item/item_tgs_tmp.h"

static float item_size[80] = { 
    1.0f, 1.4f, 1.6f, 2.1f, 1.6f, 1.3f, 1.3f, 1.1f, 
    1.6f, 1.1f, 1.1f, 0.9f, 1.1f, 1.1f, 0.9f, 1.0f,
    1.1f, 1.1f, 1.1f, 1.1f, 1.1f, 1.1f, 1.1f, 1.1f,
    1.1f, 1.1f, 1.1f, 1.1f, 1.1f, 0.8f, 1.2f, 1.1f,
    1.1f, 1.2f, 1.2f, 1.1f, 1.3f, 1.2f, 1.1f, 1.1f,
    1.1f, 1.2f, 1.4f, 1.1f, 1.3f, 1.2f, 1.1f, 1.4f,
    1.1f, 1.1f, 1.3f, 1.1f, 1.1f, 1.1f, 1.1f, 1.2f,
    1.3f, 1.1f, 0.8f, 1.1f, 1.1f, 1.3f, 1.3f, 1.1f,
    1.4f, 0.9f, 1.4f, 1.0f, 1.1f, 1.1f, 1.1f, 1.3f,
    1.3f, 1.1f, 0.9f, 1.1f, 1.1f, 1.1f, 1.1f, 1.1f 
};

static PicDraw_Data i_pic;

#line 15
void TgsItemPictureLoad(void) {
    FcRead(data_pic_etc_itemmenu2_tex, get_gp_data_buf_addr());
}

#line 22
void TgsItemPitureStart(void) {
    PictureLoadImage((sh2gfw_AREA_HEAD*) get_gp_data_buf_addr(), 0, -1, -1);
    shQzero(&i_pic, sizeof(PicDraw_Data));
    picture_set_ap(&i_pic, get_gp_data_buf_addr());
    picture_set_alpha(&i_pic, 128);
}

CANDLE(TgsItemPitureDraw, CANDLE_TYPE_GPR, *);

void TgsItemPitureDraw(int kind, int cx, int cy, int rgb, int otp, float size) {
    static short tex[80][3] = {
        {20,  0,   97  },
        {123, 0,   225 },
        {236, 0,   338 },
        {363, 0,   436 },
        {460, 0,   564 },
        {570, 0,   680 },
        {700, 0,   770 },
        {790, 0,   868 },
        {900, 0,   954 },
        {973, 0,   999 },
        {26,  128, 100 },
        {120, 128, 214 },
        {214, 128, 311 },
        {330, 128, 422 },
        {435, 128, 527 },
        {560, 128, 604 },
        {640, 128, 722 },
        {745, 128, 808 },
        {825, 128, 900 },
        {937, 128, 981 },
        {24,  256, 96  },
        {118, 256, 185 },
        {208, 256, 286 },
        {298, 256, 386 },
        {397, 256, 480 },
        {490, 256, 578 },
        {586, 256, 690 },
        {696, 256, 787 },
        {794, 256, 900 },
        {922, 256, 992 },
        {12,  384, 112 },
        {137, 384, 196 },
        {220, 384, 304 },
        {323, 384, 414 },
        {424, 384, 515 },
        {535, 384, 616 },
        {633, 384, 728 },
        {738, 384, 826 },
        {840, 384, 935 },
        {943, 384, 999 },
        {26,  512, 104 },
        {120, 512, 215 },
        {224, 512, 318 },
        {330, 512, 420 },
        {425, 512, 517 },
        {520, 512, 613 },
        {618, 512, 708 },
        {712, 512, 822 },
        {828, 512, 918 },
        {928, 512, 999 },
        {12,  640, 101 },
        {122, 640, 195 },
        {218, 640, 307 },
        {323, 640, 390 },
        {425, 640, 500 },
        {526, 640, 599 },
        {616, 640, 708 },
        {716, 640, 815 },
        {836, 640, 904 },
        {938, 640, 980 },
        {28,  768, 96  },
        {121, 768, 195 },
        {216, 768, 292 },
        {312, 768, 376 },
        {394, 768, 475 },
        {506, 768, 565 },
        {590, 768, 690 },
        {712, 768, 805 },
        {824, 768, 904 },
        {916, 768, 1001},
        {24,  896, 100 },
        {138, 896, 180 },
        {214, 896, 264 },
        {300, 896, 404 },
        {424, 896, 500 },
        {522, 896, 598 },
        {618, 896, 708 },
        {724, 896, 820 },
        {824, 896, 910 },
        {920, 896, 999 },
    };
    static int item_list[80] = { 
        Sh2Item_HyperSpray, Sh2Item_Shotgun, Sh2Item_Rifle, Sh2Item_SteelPipe, 
        Sh2Item_GreatKnife, Sh2Item_Chainsaw, Sh2Item_Handgun, 
        Sh2Item_AngelasKnife, Sh2Item_WoodenPlank, Sh2Item_None, 
        Sh2Item_HandgunBullet,Sh2Item_ShotgunBullet, Sh2Item_RifleBullet, 
        Sh2Item_Pliers, Sh2Item_PhotoOfMary, Sh2Item_JamesLight, Sh2Item_CanOpener,
        Sh2Item_LeadRing, Sh2Item_CopperRing, Sh2Item_Battery, Sh2Item_CoinOfElder,
        Sh2Item_CoinOfPrisoner, Sh2Item_CoinOfSnake, Sh2Item_TabletOfGluttonousPig,
        Sh2Item_TabletOfSeductress, Sh2Item_TabletOfOppressor, 
        Sh2Item_CinderellaMusicBox, Sh2Item_LittleMermaidMusicBox, 
        Sh2Item_SnowWhiteMusicBox, Sh2Item_WaxDoll, Sh2Item_Radio, 
        Sh2Item_PaintThinner, Sh2Item_Apart202Key, Sh2Item_HotelRoom204Key, 
        Sh2Item_Room312Key, Sh2Item_Hotel3fKey, Sh2Item_VenusTearsBarKey, 
        Sh2Item_BasementStoreroomKey, Sh2Item_OldBronzeKey, Sh2Item_None, 
        Sh2Item_ClockKey, Sh2Item_EmergencyStairwellKey, 
        Sh2Item_HospitalElevatorKey, Sh2Item_CourtyardKey,
        Sh2Item_EmployeeElevatorKey, Sh2Item_ExaminationRoomKey, 
        Sh2Item_FalseKey, Sh2Item_FishKey, Sh2Item_ApartGateKey, Sh2Item_None, 
        Sh2Item_HospitalKey, Sh2Item_LyneHouseKey, Sh2Item_NorthsideStairwayKey, 
        Sh2Item_PurpleBull, Sh2Item_LapisEyeKey, Sh2Item_RoofKey, 
        Sh2Item_SpiralWritingKey, Sh2Item_None, Sh2Item_Lightbulb, 
        Sh2Item_WhiteChrism, Sh2Item_Lighter, 
        Sh2Item_BookOfLostMemories, Sh2Item_CrimsonCeremonyBook, Sh2Item_Needle,
        Sh2Item_Hair, Sh2Item_HealthDrink, Sh2Item_BloodyAppleCannedJuice, 
        Sh2Item_LetterFromMary, Sh2Item_Ampoule, Sh2Item_DogKey, 
        Sh2Item_ObsidianGoblet, Sh2Item_RustEgg, Sh2Item_ScarletEgg, 
        Sh2Item_FirstAidKit, Sh2Item_Horseshoe, Sh2Item_Wrench, Sh2Item_VideoTape, 
        Sh2Item_19, Sh2Item_None, Sh2Item_None
    };
    static short texsize[80]; 
    int i;
    int xy;

    for (i = 0; i < 80; i++) {
        texsize[i] = tex[i][2] - tex[i][0];
    }

    for (i = 0; i < 79; i++) {
        if (kind == item_list[i]) break;
    }
    xy = shVu0FloatToInt(size * 64.0f);

    // @todo add picture inlines
    i_pic.x0 = cx - (int) (size * (texsize[i] / 2) * item_size[i]) * 16;
    i_pic.y0 = cy - (int) (xy * item_size[i]);
    i_pic.x1 = cx + (int) (size * (texsize[i] / 2) * item_size[i]) * 16;
    i_pic.y1 = cy + (int) (xy * item_size[i]);
    i_pic.status |= 1 << 1;
    i_pic.us0 = tex[i][0] * 16;
    i_pic.vt0 = tex[i][1] * 16;
    i_pic.us1 = (tex[i][0] + texsize[i]) * 16;
    i_pic.vt1 = (tex[i][1] + 127) * 16;
    i_pic.status |= 1 << 2;
    i_pic.r = rgb;
    i_pic.g = rgb;
    i_pic.b = rgb;
    i_pic.status |= 1 << 4;
    i_pic.otp = otp;

    PictureDraw(&i_pic);
}

