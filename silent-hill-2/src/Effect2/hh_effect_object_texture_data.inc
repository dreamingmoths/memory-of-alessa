#include "Effect2/hh_effect_object_texture.h"
#include "data/daily.thu/data_pic_effect.h"

#define TEXTURE_BUFFER_BLOCK_MAX 5U
#define TEXTURE_HEADER_MAX       21U

static int _fire_01_list[1] = { 170 }; // size: 0x4, address: 0x371370
static int _ps_ground_list[6] = { 122, 124, 126, 128, 130, 133 }; // size: 0x18, address: 0x371380
static int _ps_gesui_list[1] = { 99 }; // size: 0x4, address: 0x371398
static int _ru_bar_list[1] = { 182 }; // size: 0x4, address: 0x3713A0
static int _ru_kitchen_list[1] = { 183 }; // size: 0x4, address: 0x3713A8
static int _ru_passba_list[1] = { 184 }; // size: 0x4, address: 0x3713B0
static int _ru_passbb_list[1] = { 185 }; // size: 0x4, address: 0x3713B8
static int _ru_stair_list[1] = { 171 }; // size: 0x4, address: 0x3713C0
static int _ap_stair_list[1] = { 33 }; // size: 0x4, address: 0x3713C8
static int _water_01_list[1] = { 33 }; // size: 0x4, address: 0x3713D0
static int _water_02_list[3] = { 171, 182, 183 }; // size: 0xC, address: 0x3713D8
static int _water_40_list[3] = { 98, 37, 38 }; // size: 0xC, address: 0x3713E8
static int _glass_list[1] = { 138 }; // size: 0x4, address: 0x3713F8
static int _fly_01_list[2] = { 22, 187 }; // size: 0x8, address: 0x371400
static int _msi_00_list[1] = { 101 }; // size: 0x4, address: 0x371408
static int _boatmask_list[1] = { 14 }; // size: 0x4, address: 0x371410

static HH_Local_TextureInfomeation _TextureInfomeation_Table[TEXTURE_HEADER_MAX] = {
    {
        /* .registerTextureId = */ 0,
        /* .pFileId           = */ data_pic_effect_playable0_tbn2,
        /* .entryLevel        = */ 2,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 0,
        /* .pLinkList         = */ NULL,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 1,
        /* .pFileId           = */ data_pic_effect_fog_tex,
        /* .entryLevel        = */ 1,
        /* .transportPriority = */ 1,
        /* .linkListMax       = */ 0,
        /* .pLinkList         = */ NULL,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 2,
        /* .pFileId           = */ data_pic_effect_poison_tex,
        /* .entryLevel        = */ 2,
        /* .transportPriority = */ 1,
        /* .linkListMax       = */ 0,
        /* .pLinkList         = */ NULL,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 3,
        /* .pFileId           = */ data_pic_effect_fire01_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _fire_01_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 4,
        /* .pFileId           = */ data_pic_effect_psground02_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 6,
        /* .pLinkList         = */ _ps_ground_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 5,
        /* .pFileId           = */ data_pic_effect_gesui01_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ps_gesui_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 6,
        /* .pFileId           = */ data_pic_effect_bar00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ru_bar_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 7,
        /* .pFileId           = */ data_pic_effect_kitchen00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ru_kitchen_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 8,
        /* .pFileId           = */ data_pic_effect_passba00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ru_passba_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 9,
        /* .pFileId           = */ data_pic_effect_passbb00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ru_passbb_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 10,
        /* .pFileId           = */ data_pic_effect_hbstair00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ru_stair_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 11,
        /* .pFileId           = */ data_pic_effect_apstair00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _ap_stair_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 12,
        /* .pFileId           = */ data_pic_effect_water00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 0,
        /* .pLinkList         = */ NULL,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 13,
        /* .pFileId           = */ data_pic_effect_water01_tbn2,
        /* .entryLevel        = */ 0,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _water_01_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 14,
        /* .pFileId           = */ data_pic_effect_water02_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 3,
        /* .pLinkList         = */ _water_02_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 15,
        /* .pFileId           = */ data_pic_effect_gesui00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 0,
        /* .pLinkList         = */ NULL,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 16,
        /* .pFileId           = */ data_pic_effect_water40_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 3,
        /* .pLinkList         = */ _water_40_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 17,
        /* .pFileId           = */ data_pic_effect_glas03_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _glass_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 18,
        /* .pFileId           = */ data_pic_effect_fly1_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 1,
        /* .linkListMax       = */ 2,
        /* .pLinkList         = */ _fly_01_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 19,
        /* .pFileId           = */ data_pic_effect_msi00_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 1,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _msi_00_list,
        /* .pExceptionJudge   = */ NULL,
    },
    {
        /* .registerTextureId = */ 20,
        /* .pFileId           = */ data_pic_effect_boatmask_tbn2,
        /* .entryLevel        = */ 3,
        /* .transportPriority = */ 0,
        /* .linkListMax       = */ 1,
        /* .pLinkList         = */ _boatmask_list,
        /* .pExceptionJudge   = */ NULL,
    }
};

static int* _TextureHeader_Table[TEXTURE_HEADER_MAX] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL
};
