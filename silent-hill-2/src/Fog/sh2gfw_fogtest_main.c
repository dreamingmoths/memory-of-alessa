#include "sh2_common.h"

#include "vec.h"
#include "candles.h"

#include "sce/libvu0.h"

#include "view/vc_main.h"
#include "view/vb_main.h"
#include "view/vw_main.h"
#include "view/camera_dat.h"

#include "Chacter/m3_play.h"
#include "Event/stg_name.h"

#include "Effect2/hh_effect_object_texture.h"

#include "Fog/fog.h"
#include "Fog/sh2gfw_fogtest_main.h"

CANDLE(sh2gfw_fogtest_calcmain, CANDLE_TYPE_GPR, /x/x/x/x/x/x+);

#line 54
void sh2gfw_fogtest_calcmain(void) {
    sceVu0FVECTOR ppos;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    sceVu0FMATRIX m0;

    shVectorCopy(ppos, (float*) &GetPlayerInfoForCameraCtrl()->pos);

    
    
    
    
    vwGetViewPosition(v0);
    fogSetCameraPosV(v0);
    
    if (fwork.Global <= Glb_crd_ovservation || fwork.Global == Sh2FogGlobal_FinalBossArea) {
        vcGetNowWatchPos(v0);
        v0[1] = ppos[1];
        fogSetWorldPosV(v0);
    } else {
        fogSetWorldPosV(ppos);
    }
    
    sceVu0CopyMatrix(m0, cam0.world_screen);
    fogSetWorldScreenM(m0);
    sceVu0CopyMatrix(m0, VbWvsMatrix.wvm);
    fogSetWorldViewM(m0);
    
    fogSetProjection(VbScreenInfo.scr_z);
    
    
    
    shVectorCopy(v0, ppos);
    shVectorCopy(v1, ppos);
    v0[1] -= 750.0f;
    v1[1] -= 820.0f;
    if (!fogGetObj(1)) {
        fogSetObj2(1, v0, 110.0f);
        fogSetObj(2, v1, 60.0f);
    } else {
        fogMoveObj(1, v0);
        fogMoveObj(2, v1);
    }
    
    
    
    
    fogMoveParticle();
    
    fogMakePacket();

}

#line 158
void sh2gfw_init_fogTexture(void) {

}

#line 168
void sh2gfw_send_fogtex(void) {
    u_long* fog_Now_pTex0;

    
    fog_Now_pTex0 = fogTex0Adr();
    #line 208
    *fog_Now_pTex0 = HH_Effect_Object_Texture_GS_Register_Tex0_Get(1, 0);


}
