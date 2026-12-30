#ifndef SH2SHD_SHADOW_VU1_PACKET_H
#define SH2SHD_SHADOW_VU1_PACKET_H

#include "sh2_common.h"
#include "view/camera_dat.h"
#include "sh2shd/sh2shd_structs.h"
#include "GFW/sh2_GsAllEnv.h"

void shadow_micro_init(SHADOW_MICRO_FRAME* mic, shGsAllEnv* env);

void shadow_set_micro_params(SHADOW_MICRO_FRAME* mic, CAMERA_DAT* cam, sceVu0FMATRIX drop_shadow, int spot_cam_flag);

void shadow_add_micro2kick_packet(SHADOW_MICRO_FRAME* mic, SHADOW_PACKET_BUF* packbuf, u_int* rawdata);

void drop_shadow_micro_init(DROP_SHADOW_MICRO_FRAME* mic, shGsAllEnv* env, DROP_SHADOW_ENV* ds_env);

void drop_shadow_set_micro_params(DROP_SHADOW_MICRO_FRAME* mic, CAMERA_DAT* cam);

void drop_shadow_add_micro2kick_packet(DROP_SHADOW_MICRO_FRAME* mic, SHADOW_PACKET_BUF* packbuf, u_int* rawdata);

#endif // SH2SHD_SHADOW_VU1_PACKET_H
