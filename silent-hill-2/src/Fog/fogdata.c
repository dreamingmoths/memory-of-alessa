#include "sh2_common.h"
#include "SH2_common/sh2sys.h"

#include "Event/event.h"
#include "Event/stg_name.h"

#include "Fog/fog.h"
#include "Fog/fogdata.h"

#include "data/fs_structs.h"

#include "Multi_thr/filesys/fcread.h"

extern fsFileIndex data_bg_ca_caGB_fcl[1];
extern fsFileIndex data_bg_cb_cbGB_fcl[1];
extern fsFileIndex data_bg_cc_ccGB_fcl[1];
extern fsFileIndex data_bg_cc_ccnw_fcl[1];
extern fsFileIndex data_bg_cc_park_fcl[1];
extern fsFileIndex data_bg_cd_cdGB_fcl[1];
extern fsFileIndex data_bg_ob_obGB_fcl[1];
extern fsFileIndex data_bg_ps_psGB_fcl[1];
extern fsFileIndex data_bg_rr_rrGB_fcl[1];

extern u_short fog_colis_data[6144]; // size: 0x3000, address: 0x581580
static FOG_ENV_DATA fog_defset_data; // size: 0x18, address: 0x2AB530

static FOG_ENV_DATA fog_defset_data = {
    /* .partNum     = */ 500,
    /* .maxPos      = */ 2000,
    /* .partSize    = */ 300,
    /* .escapeRange = */ 100,
    /* .floorY      = */ 0,
    /* .limitY      = */ 0,
    /* .limitHeight = */ 0,
    /* .waterY      = */ 10000,
    /* .windDef     = */ 0,
    /* .flag        = */ 0,
    /* .double      = */ 1,
    /* .alpha       = */ 16,
    /* .gridRate    = */ 2.0f,
};

static FOG_ENV_DATA fog_demoenv_grave = {
    /* .partNum     = */ 200,
    /* .maxPos      = */ 2000,
    /* .partSize    = */ 300,
    /* .escapeRange = */ 100,
    /* .floorY      = */ 2500,
    /* .limitY      = */ 0,
    /* .limitHeight = */ 0,
    /* .waterY      = */ 10000,
    /* .windDef     = */ 15,
    /* .flag        = */ 8,
    /* .double      = */ 2,
    /* .alpha       = */ 32,
    /* .gridRate    = */ 2.0f,
};

#line 88
void fogSetCollision(void) {
    int glb; // r16
    if (stage == NULL) return;
    glb = stage->glb_crd;
    
    if (sh2jms.player == NULL) return;
    if ((glb == Glb_crd_town_west)        && 
        (fwork.WorldPosV[0] > -40000.0f)  && 
        ((fwork.WorldPosV[2] >= 80000.0f) || 
         ((fwork.WorldPosV[2] > 65500.0f) && (fwork.Global == 100)))) {
        glb = 100;
    } else if (glb == Glb_crd_town_west && 
               (((fwork.WorldPosV[0] <= -55000.0f) && 
                 (fwork.WorldPosV[2] > 55000.0f))  || 
                ((fwork.Global == 101)             && 
                 (fwork.WorldPosV[2] > 40000.0f)   && (fwork.WorldPosV[0] <= -50000.0f)) || 
                ((fwork.WorldPosV[0] < -40000.0f)  && (fwork.WorldPosV[2] > 50000.0f)))) {
        glb = 101;
    } else if (glb == Glb_crd_delusion) {
        switch (RoomNameJms()) {
            case 142:
                glb = 103;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
            case 143:
                glb = 104;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
            case 144:
                glb = 105;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
        }
    } else if (glb == Glb_crd_hotel_face) {
        switch (RoomNameJms()) {
            case 152:
                glb = 106;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
            case 155:
                glb = 107;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
            case 162:
                glb = 108;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
        }

    } else if (glb == Glb_crd_apart) {
        switch (RoomNameJms()) {
            case 40:
                glb = 102;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
        }

    } else if (glb == Glb_crd_hotel_back) {
        switch (RoomNameJms()) {
            case 176:
                glb = 107;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                break;
            case 187:
                if (fwork.WorldPosV[1] < -15000.0f) {
                    glb = 109;
                    if (fwork.LoadStep == 2) fwork.LoadStep = 0;
                }
                break;
        }

    } else if (glb == Glb_crd_last_stage) {
        switch (RoomNameJms()) {
            case 189:
                glb = 110;
                if (fwork.LoadStep == 2) fwork.LoadStep = 0;
        }
    }
    if (fwork.LoadStep == 1) {
        if (fsSync(1, fwork.fid) >= 0) {
            fwork.ColisHead = (FOG_COLIS_HEAD*) fog_colis_data;
            fwork.LoadStep  = 0;
            if (glb == 101) {
                fogSetCollisionMain2();
            } else {
                fogSetCollisionMain();
            }
        }
        return;
    }
    if ((glb != fwork.Global) && (fwork.LoadStep == 0)) {
        fwork.ColisHead = NULL;
        fwork.AreaTop   = NULL;
        fwork.AreaMax   = 0;
        fogResetWall();
        fogResetObj();
        fogSetEnvironment(&fog_defset_data);
        fwork.Flag &= 0xfeff;
        switch (glb) {
            case Glb_crd_forest:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_ca_caGB_fcl, fog_colis_data);
                break;
            case Glb_crd_town_east:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_cb_cbGB_fcl, fog_colis_data);
                break;
            case Glb_crd_town_west:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_cc_ccGB_fcl, fog_colis_data);
                break;
            case Glb_crd_lake:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_cd_cdGB_fcl, fog_colis_data);
                break;
            case Glb_crd_ovservation:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_ob_obGB_fcl, fog_colis_data);
                break;
            case 100:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_cc_park_fcl, fog_colis_data);
                break;
            case 101:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_cc_ccnw_fcl, fog_colis_data);
                break;
            case 103:
            case 104:
            case 105:
                fwork.Global = glb;
                fwork.Flag |= (1 << 8);
                fwork.fid = FcRead(data_bg_ps_psGB_fcl, fog_colis_data);
                break;
            case 106:
            case 107:
            case 108:
            case 102:
            case 109:
            case 110:
                fwork.Global = glb;
                fwork.fid    = FcRead(data_bg_rr_rrGB_fcl, fog_colis_data);
                break;
            default:
                fwork.Global = -1;
                shQzero(fog_colis_data, sizeof(FOG_COLIS_HEAD));
                fwork.ColisHead = (FOG_COLIS_HEAD*) fog_colis_data;
                fogSetPartNum(0);
                fwork.LoadStep = 2;
                return;
        }
        fwork.LoadStep = 1;
        return;
    }
    switch (fwork.Global) {
        case Glb_crd_ovservation:
            fogSetWorldPosV(&sh2jms.player->pos);
            fogSetLocalPosV();
            fwork.LocalPosV[1] = 1000.0f;
            fwork.LocalPosV[2] = 7000.0f;
            break;
        case 102:
            fwork.WorldPosV[0] = fwork.LocalPosV[0] = 16000.0f;
            fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
            fwork.WorldPosV[2] = fwork.LocalPosV[2] = -99000.0f;
            break;
        case 104:
            fwork.WorldPosV[0] = fwork.LocalPosV[0] = 100000.0f;
            fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
            fwork.WorldPosV[2] = fwork.LocalPosV[2] = -100000.0f;
            break;
        case 106:
            fwork.WorldPosV[0] = fwork.LocalPosV[0] = -60000.0f;
            fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
            fwork.WorldPosV[2] = fwork.LocalPosV[2] = 56500.0f;
            break;
        case 107:
            fwork.WorldPosV[0] = fwork.LocalPosV[0] = 20000.0f;
            fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
            fwork.WorldPosV[2] = fwork.LocalPosV[2] = -63300.0f;
            break;
        case 108:
            fwork.WorldPosV[0] = fwork.LocalPosV[0] = 60000.0f;
            fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
            fwork.WorldPosV[2] = fwork.LocalPosV[2] = 16000.0f;
            break;
        case 110:
            fwork.WorldPosV[0] = fwork.LocalPosV[0] = 10000.0f;
            fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
            fwork.WorldPosV[2] = fwork.LocalPosV[2] = 9600.0f;
            break;
        case 101:
            if (shVectorDistXz(fwork.MapPosV, fwork.WorldPosV) > 500.0f) {
                fogSetCollisionMain2();
            }
            return;
        case -1:
            fogSetPartNum(0);
            return;
    }

    
    if (shVectorDistXz(fwork.MapPosV, fwork.WorldPosV) > 500.0f) {
        fogSetCollisionMain();
    }
}

INCLUDE_ASM("asm/nonmatchings/Fog/fogdata", fogSetCollisionMain);

INCLUDE_ASM("asm/nonmatchings/Fog/fogdata", fogSetCollisionMain2);

#line 584
void fogSetAreaEnvironment(void) {
    int i, max; // r4, r5
    short wx, wz; // r6, r7
    FOG_AREA_DATA* pa; // r8
    if (GET_BIT(Sh2sys.main_status, 6)) {
        switch (fwork.Global) {
            case Glb_crd_forest:
                if (fwork.WorldPosV[0] > -20000.0f &&
                    fwork.WorldPosV[2] > -20000.0f) {
                    fogSetEnvironment(&fog_demoenv_grave);
                    return;
                }
                break;
            case 105:
                fogSetEnvironment(fwork.EnvTop);
                fwork.WorldPosV[0] = fwork.LocalPosV[0] = 140000.0f;
                fwork.WorldPosV[1] = fwork.LocalPosV[1] = 0.0f;
                fwork.WorldPosV[2] = fwork.LocalPosV[2] = -101500.0f;
                return;
        }
    }
    if (fwork.ColisHead) {
        pa = fwork.AreaTop;
        if (fwork.Global == 101) {
            wx = shFloatToInt((100000.0f + fwork.WorldPosV[0]) / 50.0f);
            wz = shFloatToInt((fwork.WorldPosV[2] - 100000.0f) / 50.0f);
        } else {
            wx = shFloatToInt(fwork.WorldPosV[0] / 50.0f);
            wz = shFloatToInt(fwork.WorldPosV[2] / 50.0f);
        }
        max = fwork.ColisHead->area;
        for (i = 0; i < max; i++, pa++) {
            if (wx >= pa->x0 && wx <= pa->x1 && wz >= pa->z0 && wz <= pa->z1) {
                fogSetEnvironment(&fwork.EnvTop[pa->env]);
                return;
            }
        }
        fogSetEnvironment(fwork.EnvTop);
        return;
    }
    fogSetEnvironment(&fog_defset_data);
}
