#include "sh2_common.h"

#include "sce/libvifpk.h"
#include "sce/libgraph.h"

#include "Effect2/hh_class_flame_00.h"
#include "Effect2/hh_packet.h"
#include "Effect2/hh_class_wrapper.h"
#include "Effect2/hh_effect_object_texture.h"

#pragma divbyzerocheck off

static u_int Object_Initialize(HH_Object_Flame_00* pThis, ImpactQueue_Element* pElement);
static void Particle_Initialize(HH_Object_Flame_00_Particle* pParticle, Flame_Initialize_Parameter* pParameter);
static void Particle_Motion(HH_Object_Flame_00_Particle* pParticle, Flame_Initialize_Parameter* pParameter, float* Position);
static void Particle_Calculator(HH_Object_Flame_00_Particle* pParticle, float* Position);
static u_int Object_Draw(HH_Object_Flame_00* pThis, ImpactQueue_Element* pElement);

#define STQ(x) ((x) / 2048.0f)

static sceVu0FMATRIX _square_00_vertex_0x00376A10 = {
    { STQ(-2048.0f), STQ(-4096.0f), 0.0f, 1.0f },
    { STQ(-2048.0f), 0.0f, 0.0f, 1.0f },
    { 1.0f, STQ(-4096.0f), 0.0f, 1.0f },
    { 1.0f, 0.0f, 0.0f, 1.0f },
};
static sceVu0FMATRIX _square_stq_00_0x00376A50 = {
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, STQ(508.0f), 1.0f, 0.0f },
    { STQ(508.0f), 0.0f, 1.0f, 0.0f },
    { STQ(508.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_01_0x00376A90 = {
    { 0.0f, STQ(512.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1020.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_02_0x00376AD0 = {
    { 0.0f, STQ(1024.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1532.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_03_0x00376B10 = {
    { 0.0f, STQ(1536.0f), 1.0f, 0.0f },
    { 0.0f, STQ(2044.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_10_0x00376B50 = {
    { STQ(512.0f), 0.0f, 1.0f, 0.0f },
    { STQ(512.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1020.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_11_0x00376B90 = {
    { STQ(512.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_12_0x00376BD0 = {
    { STQ(512.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_13_0x00376C10 = {
    { STQ(512.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_20_0x00376C50 = {
    { STQ(1024.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1532.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_21_0x00376C90 = {
    { STQ(1024.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_22_0x00376CD0 = {
    { STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_23_0x00376D10 = {
    { STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_30_0x00376D50 = {
    { STQ(1536.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(2044.0f), 0.0f, 1.0f, 0.0f },
    { STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_31_0x00376D90 = {
    { STQ(1536.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_32_0x00376DD0 = {
    { STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_33_0x00376E10 = {
    { STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_00_0x00376E50 = {
    { 0.0f, STQ(508.0f), 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { STQ(508.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(508.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_01_0x00376E90 = {
    { 0.0f, STQ(1020.0f), 1.0f, 0.0f },
    { 0.0f, STQ(512.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_02_0x00376ED0 = {
    { 0.0f, STQ(1532.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1024.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_03_0x00376F10 = {
    { 0.0f, STQ(2044.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1536.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_10_0x00376F50 = {
    { STQ(512.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(512.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1020.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_11_0x00376F90 = {
    { STQ(512.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_12_0x00376FD0 = {
    { STQ(512.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_13_0x00377010 = {
    { STQ(512.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_20_0x00377050 = {
    { STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1024.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1532.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_21_0x00377090 = {
    { STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_22_0x003770D0 = {
    { STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_23_0x00377110 = {
    { STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_30_0x00377150 = {
    { STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1536.0f), 0.0f, 1.0f, 0.0f },
    { STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(2044.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_31_0x00377190 = {
    { STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_32_0x003771D0 = {
    { STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_rev_33_0x00377210 = {
    { STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_00_0x00377250 = {
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { STQ(508.0f), 0.0f, 1.0f, 0.0f },
    { 0.0f, STQ(508.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_01_0x00377290 = {
    { 0.0f, STQ(512.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(512.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1020.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_02_0x003772D0 = {
    { 0.0f, STQ(1024.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1532.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_03_0x00377310 = {
    { 0.0f, STQ(1536.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f },
    { 0.0f, STQ(2044.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_10_0x00377350 = {
    { STQ(512.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1020.0f), 0.0f, 1.0f, 0.0f },
    { STQ(512.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_11_0x00377390 = {
    { STQ(512.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_12_0x003773D0 = {
    { STQ(512.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_13_0x00377410 = {
    { STQ(512.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_20_0x00377450 = {
    { STQ(1024.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1532.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_21_0x00377490 = {
    { STQ(1024.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_22_0x003774D0 = {
    { STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_23_0x00377510 = {
    { STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_30_0x00377550 = {
    { STQ(1536.0f), 0.0f, 1.0f, 0.0f },
    { STQ(2044.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_31_0x00377590 = {
    { STQ(1536.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_32_0x003775D0 = {
    { STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_l_33_0x00377610 = {
    { STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_00_0x00377650 = {
    { STQ(508.0f), STQ(508.0f), 1.0f, 0.0f },
    { 0.0f, STQ(508.0f), 1.0f, 0.0f },
    { STQ(508.0f), 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_01_0x00377690 = {
    { STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1020.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(512.0f), 1.0f, 0.0f },
    { 0.0f, STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_02_0x003776D0 = {
    { STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1532.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_03_0x00377710 = {
    { STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f },
    { 0.0f, STQ(2044.0f), 1.0f, 0.0f },
    { STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f },
    { 0.0f, STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_10_0x00377750 = {
    { STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1020.0f), 0.0f, 1.0f, 0.0f },
    { STQ(512.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_11_0x00377790 = {
    { STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_12_0x003777D0 = {
    { STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_13_0x00377810 = {
    { STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(512.0f), STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_20_0x00377850 = {
    { STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1532.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1024.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_21_0x00377890 = {
    { STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_22_0x003778D0 = {
    { STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_23_0x00377910 = {
    { STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_30_0x00377950 = {
    { STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f },
    { STQ(2044.0f), 0.0f, 1.0f, 0.0f },
    { STQ(1536.0f), 0.0f, 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_31_0x00377990 = {
    { STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(512.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(512.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_32_0x003779D0 = {
    { STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f },
};
static sceVu0FMATRIX _square_stq_lr_r_33_0x00377A10 = {
    { STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f },
    { STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f },
    { STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f },
};

static float (*_square_stq_list[64])[4] = {
    _square_stq_00_0x00376A50,
    _square_stq_01_0x00376A90,
    _square_stq_02_0x00376AD0,
    _square_stq_03_0x00376B10,
    _square_stq_10_0x00376B50,
    _square_stq_11_0x00376B90,
    _square_stq_12_0x00376BD0,
    _square_stq_13_0x00376C10,
    _square_stq_20_0x00376C50,
    _square_stq_21_0x00376C90,
    _square_stq_22_0x00376CD0,
    _square_stq_23_0x00376D10,
    _square_stq_30_0x00376D50,
    _square_stq_31_0x00376D90,
    _square_stq_32_0x00376DD0,
    _square_stq_33_0x00376E10,
    _square_stq_rev_00_0x00376E50,
    _square_stq_rev_01_0x00376E90,
    _square_stq_rev_02_0x00376ED0,
    _square_stq_rev_03_0x00376F10,
    _square_stq_rev_10_0x00376F50,
    _square_stq_rev_11_0x00376F90,
    _square_stq_rev_12_0x00376FD0,
    _square_stq_rev_13_0x00377010,
    _square_stq_rev_20_0x00377050,
    _square_stq_rev_21_0x00377090,
    _square_stq_rev_22_0x003770D0,
    _square_stq_rev_23_0x00377110,
    _square_stq_rev_30_0x00377150,
    _square_stq_rev_31_0x00377190,
    _square_stq_rev_32_0x003771D0,
    _square_stq_rev_33_0x00377210,
    _square_stq_lr_l_00_0x00377250,
    _square_stq_lr_l_01_0x00377290,
    _square_stq_lr_l_02_0x003772D0,
    _square_stq_lr_l_03_0x00377310,
    _square_stq_lr_l_10_0x00377350,
    _square_stq_lr_l_11_0x00377390,
    _square_stq_lr_l_12_0x003773D0,
    _square_stq_lr_l_13_0x00377410,
    _square_stq_lr_l_20_0x00377450,
    _square_stq_lr_l_21_0x00377490,
    _square_stq_lr_l_22_0x003774D0,
    _square_stq_lr_l_23_0x00377510,
    _square_stq_lr_l_30_0x00377550,
    _square_stq_lr_l_31_0x00377590,
    _square_stq_lr_l_32_0x003775D0,
    _square_stq_lr_l_33_0x00377610,
    _square_stq_lr_r_00_0x00377650,
    _square_stq_lr_r_01_0x00377690,
    _square_stq_lr_r_02_0x003776D0,
    _square_stq_lr_r_03_0x00377710,
    _square_stq_lr_r_10_0x00377750,
    _square_stq_lr_r_11_0x00377790,
    _square_stq_lr_r_12_0x003777D0,
    _square_stq_lr_r_13_0x00377810,
    _square_stq_lr_r_20_0x00377850,
    _square_stq_lr_r_21_0x00377890,
    _square_stq_lr_r_22_0x003778D0,
    _square_stq_lr_r_23_0x00377910,
    _square_stq_lr_r_30_0x00377950,
    _square_stq_lr_r_31_0x00377990,
    _square_stq_lr_r_32_0x003779D0,
    _square_stq_lr_r_33_0x00377A10
};

static Flame_Initialize_Parameter _flame_init_parm_table[8] = {
    {
        /* .particleDrawNum     = */ 80,
        /* .flag                = */ {0, 0, 1},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.18f,
        /* .baseAlpha           = */ 80.0f,
        /* .baseScale           = */ 190.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 1.8f,
        /* .verocity0           = */ {700, 100, 700, 0},
        /* .lengthMax           = */ {10, 250, 500, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 100,
        /* .flag                = */ {0, 0, 1},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.035f,
        /* .gravitySuppressCoff = */ 0.3f,
        /* .baseAlpha           = */ 90.0f,
        /* .baseScale           = */ 210.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 1.8f,
        /* .verocity0           = */ {100, 100, 700, 0},
        /* .lengthMax           = */ {10, 350, 700, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 80,
        /* .flag                = */ {1, 0, 0},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.18f,
        /* .baseAlpha           = */ 80.0f,
        /* .baseScale           = */ 190.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 1.8f,
        /* .verocity0           = */ {700, 100, 700, 0},
        /* .lengthMax           = */ {500, 250, 10, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 80,
        /* .flag                = */ {0, 1, 0},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.2f,
        /* .baseAlpha           = */ 100.0f,
        /* .baseScale           = */ 170.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 1.8f,
        /* .verocity0           = */ {700, 100, 700, 0},
        /* .lengthMax           = */ {10, 600, 100, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 100,
        /* .flag                = */ {0, 1, 0},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.2f,
        /* .baseAlpha           = */ 80.0f,
        /* .baseScale           = */ 180.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 2.0f,
        /* .verocity0           = */ {700, 100, 700, 0},
        /* .lengthMax           = */ {10, 700, 100, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 100,
        /* .flag                = */ {0, 1, 0},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.25f,
        /* .baseAlpha           = */ 90.0f,
        /* .baseScale           = */ 190.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 2.0f,
        /* .verocity0           = */ {100, 100, 700, 0},
        /* .lengthMax           = */ {10, 600, 200, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 70,
        /* .flag                = */ {},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.15f,
        /* .baseAlpha           = */ 128.0f,
        /* .baseScale           = */ 120.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 1.8f,
        /* .verocity0           = */ {700, 100, 700, 0},
        /* .lengthMax           = */ {150, 200, 150, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    },
    {
        /* .particleDrawNum     = */ 100,
        /* .flag                = */ {},
        /* .convergenceCoff     = */ 1.0f,
        /* .convergenceCoffSub  = */ -0.03f,
        /* .gravitySuppressCoff = */ 0.3f,
        /* .baseAlpha           = */ 100.0f,
        /* .baseScale           = */ 200.0f,
        /* .baseTime            = */ 0.4f,
        /* .randTimeWidth       = */ 1.8f,
        /* .verocity0           = */ {900, 300, 900, 0},
        /* .lengthMax           = */ {400, 300, 400, 0},
        /* .rgba                = */ {255.0f, 255.0f, 255.0f, 0.0f},
    }
};

#line 799
static u_int Object_Initialize(HH_Object_Flame_00* pThis, ImpactQueue_Element* pElement) {
    u_int result = false; // r2
    u_int i; // r16
    Flame_Initialize_Parameter* pParameter; // r2
    HH_Object_Flame_00_Particle* pParticle; // r19
    float ratio; // r1
    pThis->Timer = 0.0f;
    
    
    
    
    
    pElement->Option.Int_Value[0] %= 8;
    
    
    
    
    pParameter = &_flame_init_parm_table[pElement->Option.Int_Value[0]];
    
    for (i = 0; i < pParameter->ParticleDraw_Num; i++) {
        pParticle = &pThis->Particle[i];
    
        Particle_Initialize(pParticle, pParameter);



        
        ratio = 0.01f * (rand() % 100);
        
        pParticle->Time = pParticle->Life_Time * ratio;
    
    }
    
    
    pThis->Particle_DrawNum = HH_FLAME_00_PARTICLE_MAX;
    
    result = true;
    return result;
}

#line 848
static void Particle_Initialize(HH_Object_Flame_00_Particle* pParticle, Flame_Initialize_Parameter* pParameter) {
    float ratio; // r1
    float length_max_pow_f = 0.5f * (pParameter->Length_Max[0] + pParameter->Length_Max[2]); // r20

    if (pParameter->Flag[0])
        length_max_pow_f = pParameter->Length_Max[0];

    if (pParameter->Flag[1])
        length_max_pow_f = pParameter->Length_Max[1];

    if (pParameter->Flag[2])
        length_max_pow_f = pParameter->Length_Max[2];

    length_max_pow_f *= length_max_pow_f;

    #define DEVIATE(x) ((rand() % (x)) - ((x) >> 1))
    pParticle->Location[0]   = DEVIATE(pParameter->Length_Max[0]);
    pParticle->Location[1]   = DEVIATE(pParameter->Length_Max[1]);
    pParticle->Location[2]   = DEVIATE(pParameter->Length_Max[2]);
    
    pParticle->Verocity_0[0] = DEVIATE(pParameter->Verocity_0[0]);
    pParticle->Verocity_0[1] = DEVIATE(pParameter->Verocity_0[1]);
    pParticle->Verocity_0[2] = DEVIATE(pParameter->Verocity_0[2]);
    pParticle->Verocity_0[3] = -2450.0f * pParameter->Gravity_Suppress_Coff;
    sceVu0CopyVector(pParticle->RGBA, pParameter->RGBA);
    
    pParticle->Time = 0.0f;
    pParticle->Scale = pParameter->Base_Scale;
    pParticle->Convergence_Coff = pParameter->Convergence_Coff;
    pParticle->Texture_Kind = rand() & 63; // @note mod doesn't match. we care about speed here
    
    ratio = sceVu0InnerProduct(pParticle->Location, pParticle->Location) / length_max_pow_f;
    
    if (ratio > 1.0f)
        ratio = 1.0f;

    pParticle->Life_Time = pParameter->Base_Time + (pParameter->Rand_Time_Width * (1.0f - ratio));
}

#line 898
static void Particle_Motion(HH_Object_Flame_00_Particle* pParticle, Flame_Initialize_Parameter* pParameter, float* Position) {
    if (pParticle->Time > pParticle->Life_Time) {
        Particle_Initialize(pParticle, pParameter);
    }
    {
        float pre_time; // r1
        float life_time_rev; // r2
        float scale_ratio; // r20
        float alpha_ratio; // r29+0x50
        pre_time = 0.25f * pParticle->Life_Time;
        life_time_rev = 1.0f / pParticle->Life_Time;
        scale_ratio = 1.0f - (pParticle->Time * life_time_rev);
        
        
        
        
        if (pParticle->Time < pre_time) {
            alpha_ratio = pParticle->Time / pre_time;
        } else {
            alpha_ratio = 1.0f - ((4.0f / 3.0f) * (life_time_rev * (pParticle->Time - pre_time)));
        }
        
        Particle_Calculator(pParticle, Position);
        if (pParticle->Convergence_Coff > 0.0f) {
            pParticle->Convergence_Coff = pParticle->Convergence_Coff + pParameter->Convergence_Coff_Sub;
        }
        pParticle->Time += TIME_STEP_30FPS;
        pParticle->RGBA[3] = pParameter->Base_Alpha * alpha_ratio;
        pParticle->Scale = pParameter->Base_Scale * scale_ratio;
    }
}

#line 939
static void Particle_Calculator(HH_Object_Flame_00_Particle* pParticle, float* Position) {
    sceVu0FMATRIX time_mat; // r29+0x30

    // X & Z are scaled by the convergence coefficient; the Y translation is quadratic with time
    sceVu0UnitMatrix(time_mat);
    time_mat[0][0] = time_mat[2][2] = pParticle->Time * pParticle->Convergence_Coff;
    
    time_mat[1][1] = pParticle->Time;
    time_mat[3][1] = SQUARE(pParticle->Time);
    time_mat[3][3] = 0;
    sceVu0ApplyMatrix(Position, time_mat, pParticle->Verocity_0);
}

#line 964
static u_int Object_Draw(HH_Object_Flame_00* pThis, ImpactQueue_Element* pElement) {
    u_int result = false; // r2
    Flame_Initialize_Parameter* pParmTable = &_flame_init_parm_table[pElement->Option.Int_Value[0]]; // @note not in dwarf!
    sceVif1Packet* pPk = HH_Vif1Packet_Current_Get(); // r17
    sceVu0FVECTOR* pVertex = _square_00_vertex_0x00376A10[0]; // r18
    sceVu0FMATRIX lwm; // r29+0x90
    sceVu0FMATRIX lsm; // r29+0xD0
    sceVu0FMATRIX _lsm; // r29+0x110
    sceVu0FMATRIX clip_mat; // r29+0x150
    sceVu0FMATRIX _clip_mat; // r29+0x190
    sceVu0IVECTOR xyzf; // r29+0x1D0
    sceVu0IVECTOR rgba; // r29+0x1E0
    sceVu0FVECTOR* pStq; // r19
    sceVu0IVECTOR position; // r29+0x1F0
    sceVu0FVECTOR stq_dummy; // r29+0x200
    u_int i; // r20
    
    HH_ClassWrapper_WorldScreenMatrix_Get(_lsm);
    
    
    HH_ClassWrapper_ViewFrustum_Primitive_ClipMatrix_Get(_clip_mat);
    
    HH_Vif1PacketBuffer_GifTag_Open();

    for (i = 0; i < pParmTable->ParticleDraw_Num; i++) {
        HH_Object_Flame_00_Particle* pParticle = &pThis->Particle[i]; // r21
        Flame_Initialize_Parameter* pParameter = pParmTable;
        
        Particle_Motion(pParticle, pParameter, position);
        
        
        
        
        HH_ClassWrapper_AlwaysFront_WorldView_Matrix_Get(lwm);
        
        
        sceVu0ScaleVector(lwm[0], lwm[0], pParticle->Scale);
        sceVu0ScaleVector(lwm[1], lwm[1], pParticle->Scale);
        sceVu0ScaleVector(lwm[2], lwm[2], pParticle->Scale);
        
        
        sceVu0TransMatrix(lwm, lwm, pElement->Option.Vector[0]);
        sceVu0TransMatrix(lwm, lwm, pParticle->Location);
        sceVu0TransMatrix(lwm, lwm, position);
        sceVu0MulMatrix(lsm, _lsm, lwm);
        
        
        sceVu0MulMatrix(clip_mat, _clip_mat, lwm);
        
        
        pStq = _square_stq_list[pParticle->Texture_Kind];
        sceVu0FTOI0Vector(rgba, pParticle->RGBA);
        
        HH_Vif1Packet_GeneralGifTag_Sprite_Open();
        ((u_long128*) pPk->pCurrent)[0] = *(u_long128*) rgba;
        
        HH_ClassWrapper_Transform_PerspectiveProjection_Clip_N(xyzf, stq_dummy, lsm, clip_mat, pVertex[0], 0x3F);
        ((u_long128*) pPk->pCurrent)[1] = ((u_long128*) pStq)[0];
        xyzf[2] += 800;
        ((u_long128*) pPk->pCurrent)[2] = *(u_long128*) xyzf;
        HH_ClassWrapper_Transform_PerspectiveProjection_Clip_N(xyzf, stq_dummy, lsm, clip_mat, pVertex[3], 0x3F);
        ((u_long128*) pPk->pCurrent)[3] = ((u_long128*) pStq)[3];
        xyzf[2] += 800;
        ((u_long128*) pPk->pCurrent)[4] = *(u_long128*) xyzf;
        pPk->pCurrent += 20;
        sceVif1PkCloseGifTag(pPk);
    }
    HH_Vif1PacketBuffer_GifTag_Close();
    
    return result;
}

#line 1054
u_int HH_Class_Prefix_Flame_00(void) {
    u_long tex0;                                      // r2
    sceVif1Packet* pPk = HH_Vif1Packet_Current_Get(); // r16
    u_int result = true;                              // r2

    HH_Vif1PacketBuffer_GifTag_Open();
    
    tex0 = HH_Effect_Object_Texture_GS_Register_Tex0_Get(HH_FLAME_00_TEX_ID, HH_FLAME_00_CLUT_ID);
    sceVif1PkAddGsAD(pPk, SCE_GS_TEX0_1, tex0);
    
    sceVif1PkAddGsAD(pPk, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(SCE_GS_REGION_REPEAT, SCE_GS_REGION_REPEAT, 0x1ff, 0, 0x1ff, 0)); // 0x1ff001fff
    sceVif1PkAddGsAD(pPk, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));

    #line 1095
    sceVif1PkCloseGifTag(pPk);
    HH_Vif1PacketBuffer_GifTag_Close();
    
    return result;
}

#line 1112
u_int HH_Class_Suffix_Flame_00(void) {
    u_int result = true; // r2
    
    HH_Vif1Packet_GeneralGifTag_GS_AD_Open();
    
    return result;
}

#line 1131
u_int HH_Class_Flame_00(void* pBlock, ImpactQueue_Element* pElement) {
    #line 1139
    u_int result = true; // r16
    HH_Object_Flame_00* pThis = pBlock; // r17
    sceVu0FMATRIX clip_mat; // r29+0x40

    switch (pThis->Step) {
        case HH_FLAME_00_STEP_INIT:
            
            Object_Initialize(pThis, pElement);
            
            
            if (pElement->Option.Float_Value[0] == 0.0f) {
            
                pThis->Step = HH_FLAME_00_STEP_DRAW;
            } else {
             
                
                pThis->Step = HH_FLAME_00_STEP_TIMER;
            }
            break;

        case HH_FLAME_00_STEP_TIMER:
            if (pThis->Timer > pElement->Option.Float_Value[0])
                pThis->Step = HH_FLAME_00_STEP_OFF;
            /* fallthrough */
        case HH_FLAME_00_STEP_DRAW:
            HH_ClassWrapper_ViewFrustum_Primitive_ClipMatrix_Get(clip_mat);
            
            if (!HH_ClassWrapper_Point_Clip_Judge(clip_mat, pElement->Option.Vector[0], 1)) {
            
                Object_Draw(pThis, pElement);
            }
            
            #line 1200
            pThis->Timer += TIME_STEP_30FPS;
            break;
        default:
        case HH_FLAME_00_STEP_OFF:
            pThis->Header.Enable = false;
            result = false;
            break;
    }
    return result;
}
