#include "sh2_common.h"

#include "gs.h"
#include "vec.h"

#include "sce/libgraph.h"

#include "sh2shd/sh2shd_structs.h"
#include "sh2shd/sh2shd_shadow_vu1_packet.h"

#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2gfw_globaldef.h"
#include "GFW/sh2_DrawEnvData.h"
#include "GFW/sh2_GsAllEnv.h"

#include "view/vc_main.h"

#line 24
void shadow_micro_init(SHADOW_MICRO_FRAME* mic, shGsAllEnv* env) {
    mic->color.ui32[0] = 8;
    mic->color.ui32[1] = 8;
    mic->color.ui32[2] = 8;
    mic->color.ui32[3] = 128;
    
    
    
    
    
    
    #line 36
    mic->giftag_color.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1);
    mic->giftag_color.ul64[1] = SCE_GS_RGBAQ;
    
    mic->giftag_dummy.ul64[0] = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 0);
    mic->giftag_dummy.ul64[1] = 0;
    
    mic->giftag_default.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_FALSE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 5);
    mic->giftag_default.ul64[1] = GIF_REGLIST(SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    
    
    mic->giftag_3.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRI, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 5);
    mic->giftag_3.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_4.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 6);
    mic->giftag_4.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_5.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 7);
    mic->giftag_5.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_6.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 8);
    mic->giftag_6.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_7.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 9);
    mic->giftag_7.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_8.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 10);
    mic->giftag_8.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_9.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 11);
    mic->giftag_9.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    mic->giftag_10.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0), SCE_GIF_PACKED, 12);
    mic->giftag_10.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GIF_PACKED_AD, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2, SCE_GS_XYZF2);
    
    
    
    shQwordCopy((u_int) &mic->alpha0, (u_int) &env->GsReg_ALPHA_C[1]);
    
    shQwordCopy((u_int) &mic->alpha1, (u_int) &env->GsReg_ALPHA_B[1]);
    
    mic->flags.ui32[0] = 1;
    mic->flags.ui32[1] = 0;
    mic->flags.ui32[2] = 0;
    mic->flags.ui32[3] = 0;
    
    mic->y_unit[0] = 0.0f; mic->y_unit[1] = 1.0f; mic->y_unit[2] = 0.0f; mic->y_unit[3] = 0.0f;
    
    mic->pKickAddr = NULL;
    mic->pRawData = NULL;
}

#line 92
void shadow_set_micro_params(SHADOW_MICRO_FRAME* mic, CAMERA_DAT* cam, sceVu0FMATRIX drop_shadow, int spot_cam_flag) {

    
    
    
    shMatrixCopy(mic->drop_shadow, drop_shadow);
    shMatrixCopy(mic->world_clip, cam->world_clip);
    shMatrixCopy(mic->clip_screen, cam->clip_screen);









    
    vcGetNowCamPos(mic->cam_pos);
    
    
    
    
    
    
    
    
    
    
    mic->flags.ui32[2] = spot_cam_flag;
}

#line 131
void shadow_add_micro2kick_packet(SHADOW_MICRO_FRAME* mic, SHADOW_PACKET_BUF* packbuf, u_int* rawdata) {
    Q_WORDDATA* curr = packbuf->curr; // r7
    mic->pKickAddr = (u_int*) packbuf;
    mic->pRawData = rawdata;
    
    
    SET_QWORD(curr, DMAcall, (u_int) mic->pRawData, 0, 0);
    curr++;
    
    SET_QWORD(curr,
              DMAref | 34, REF_ADDR(mic),
              SCE_VIF1_SET_STCYCL(1, 1, 0), SCE_VIF1_SET_UNPACK(16, 34, SCE_VIF_UPK_V4_32, 0));
    curr++;
    
    SET_QWORD(curr, DMAcnt | 0, 0,
              SCE_VIF1_SET_BASE(110, 0), SCE_VIF1_SET_OFFSET(457, 0));
    curr++;
    
    
    
    
    curr->ui32[0] = DMAend; curr->ui32[1] = 0; curr->ul64[1] = 0;
    
    
    packbuf->curr = curr;
    
    ASSERT_ON_LINE(packbuf->curr - packbuf->head < SHD_KICK_PACKET_SIZE, 157);
}

#line 451
void drop_shadow_micro_init(DROP_SHADOW_MICRO_FRAME* mic, shGsAllEnv* env, DROP_SHADOW_ENV* ds_env) {
    sceVu0FMATRIX unit; // r29

    #line 458
    shUnitMatrix(unit);

    shMatrixCopy(mic->world_clip, unit);
    shMatrixCopy(mic->clip_screen, unit);

    #line 479
    mic->color.ui32[0] = ds_env->color;
    mic->color.ui32[1] = ds_env->color;
    mic->color.ui32[2] = ds_env->color;
    mic->color.ui32[3] = 128;
    
    
    mic->giftag_color.ul64[0] = SCE_GIF_SET_TAG(1, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 1);
    mic->giftag_color.ul64[1] = SCE_GS_RGBAQ;
    
    
    mic->giftag_dummy.ul64[0] = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_PACKED, 0);
    mic->giftag_dummy.ul64[1] = 0;
    
    
    mic->giftag_default.ul64[0] = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 0, 0, SCE_GS_TRUE /* alpha blend */, 0, 0, 0, 0), SCE_GIF_PACKED, 2);
    mic->giftag_default.ul64[1] = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GS_XYZF2);
    
    
    
    
    
    
    
    
    
    
    
    mic->fog_param.fl32[2] = (FOGFAR * FOGMAX - FOGNEAR * FOGMIN) / (FOGFAR - FOGNEAR);
    mic->fog_param.fl32[3] = FOGFAR * FOGNEAR * (FOGMIN - FOGMAX) / (FOGFAR - FOGNEAR);
    
    
    shQwordCopy((u_int) &mic->alpha0, (u_int) &env->GsReg_ALPHA_B[1]);

    #line 539
    mic->alpha_range.fl32[0] = ds_env->alpha_min;
    mic->alpha_range.fl32[1] = ds_env->alpha_max;
    mic->alpha_range.ui32[2] = 0;
    mic->alpha_range.ui32[3] = 0;
    
    
    mic->alpha_switch.ui32[0] = 0;
    
    mic->pKickAddr = NULL;
    mic->pRawData = NULL;
}

#line 555
void drop_shadow_set_micro_params(DROP_SHADOW_MICRO_FRAME* mic, CAMERA_DAT* cam) {
    shMatrixCopy(mic->world_clip, cam->world_clip);
    shMatrixCopy(mic->clip_screen, cam->clip_screen);
}

#line 568
void drop_shadow_add_micro2kick_packet(DROP_SHADOW_MICRO_FRAME* mic, SHADOW_PACKET_BUF* packbuf, u_int* rawdata) {
    Q_WORDDATA* curr= packbuf->curr; // r7
    mic->pKickAddr = (u_int*) packbuf;
    mic->pRawData = rawdata;
    
    
    
    SET_QWORD(curr, DMAcall, (u_int) mic->pRawData, 0, 0);
    curr++;
    SET_QWORD(curr,
              DMAref | 16, REF_ADDR(mic->world_clip),
              SCE_VIF1_SET_STCYCL(1, 1, 0), SCE_VIF1_SET_UNPACK(16, 16, SCE_VIF_UPK_V4_32, 0));
    curr++;
    
    SET_QWORD(curr, DMAcnt | 0, 0,
              SCE_VIF1_SET_BASE(110, 0), SCE_VIF1_SET_OFFSET(457, 0));
    curr++;
    
    
    
    
    curr->ui32[0] = DMAend; curr->ui32[1] = 0; curr->ul64[1] = 0;
    
    packbuf->curr = curr;
    
    ASSERT_ON_LINE(packbuf->curr - packbuf->head < SHD_KICK_PACKET_SIZE, 593);
}

