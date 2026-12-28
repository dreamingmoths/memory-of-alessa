#include "sh2_common.h"

#include "sce/libvifpk.h"
#include "sce/libgraph.h"

#include "Effect2/hh_class_flame_01.h"
#include "Effect2/hh_packet.h"
#include "Effect2/hh_class_wrapper.h"
#include "Effect2/hh_effect_object_texture.h"

#pragma divbyzerocheck off

// @note different from the struct of the same name in flame_00.
typedef struct Flame_Initialize_Parameter {
    // total size: 0x60
    u_int ParticleDraw_Num; // offset 0x0, size 0x4
    u_int Flag[3]; // offset 0x4, size 0xC
    float Convergence_Coff; // offset 0x10, size 0x4
    float Convergence_Coff_Sub; // offset 0x14, size 0x4
    float Gravity_Suppress_Coff; // offset 0x18, size 0x4
    float Base_Alpha; // offset 0x1C, size 0x4
    float Base_Scale; // offset 0x20, size 0x4
    float Base_Time; // offset 0x24, size 0x4
    float Rand_Time_Width; // offset 0x28, size 0x4
    sceVu0IVECTOR Verocity_0; // offset 0x30, size 0x10
    sceVu0IVECTOR Length_Max; // offset 0x40, size 0x10
    sceVu0FVECTOR RGBA; // offset 0x50, size 0x10
} Flame_Initialize_Parameter;

static void Particle_Initialize(HH_Object_Flame_01_Particle* pParticle, Flame_Initialize_Parameter* pParameter);
static void Particle_Calculator(HH_Object_Flame_01_Particle* pParticle, float* Position);
static u_int Object_Initialize(HH_Object_Flame_01* pThis, ImpactQueue_Element* pElement);
static void Particle_Motion(HH_Object_Flame_01_Particle* pParticle, Flame_Initialize_Parameter* pParameter, float* Position, float Ratio);
static u_int Object_Draw(HH_Object_Flame_01* pThis, ImpactQueue_Element* pElement);

#define STQ(x) ((x) / 2048.0f)

static sceVu0FMATRIX _square_00_vertex_0x00377E50 = {
    {STQ(-2048.0f), STQ(-4096.0f), 0.0f, 1.0f},
    {STQ(-2048.0f), 0.0f,          0.0f, 1.0f},
    {1.0f,          STQ(-4096.0f), 0.0f, 1.0f},
    {1.0f,          0.0f,          0.0f, 1.0f},
};
static sceVu0FMATRIX _square_stq_00_0x00377E90 = {
    {0.0f,        0.0f,        1.0f, 0.0f},
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_01_0x00377ED0 = {
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_02_0x00377F10 = {
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_03_0x00377F50 = {
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_10_0x00377F90 = {
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_11_0x00377FD0 = {
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_12_0x00378010 = {
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_13_0x00378050 = {
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_20_0x00378090 = {
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_21_0x003780D0 = {
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_22_0x00378110 = {
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_23_0x00378150 = {
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_30_0x00378190 = {
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_31_0x003781D0 = {
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_32_0x00378210 = {
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_33_0x00378250 = {
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_00_0x00378290 = {
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {0.0f,        0.0f,        1.0f, 0.0f},
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_01_0x003782D0 = {
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_02_0x00378310 = {
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_03_0x00378350 = {
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_10_0x00378390 = {
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_11_0x003783D0 = {
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_12_0x00378410 = {
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_13_0x00378450 = {
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_20_0x00378490 = {
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_21_0x003784D0 = {
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_22_0x00378510 = {
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_23_0x00378550 = {
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_30_0x00378590 = {
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_31_0x003785D0 = {
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_32_0x00378610 = {
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_33_0x00378650 = {
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_00_0x00378690 = {
    {0.0f,        0.0f,        1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_01_0x003786D0 = {
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_02_0x00378710 = {
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_03_0x00378750 = {
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_10_0x00378790 = {
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_11_0x003787D0 = {
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_12_0x00378810 = {
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_13_0x00378850 = {
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_20_0x00378890 = {
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_21_0x003788D0 = {
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_22_0x00378910 = {
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_23_0x00378950 = {
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_30_0x00378990 = {
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_31_0x003789D0 = {
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_32_0x00378A10 = {
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_33_0x00378A50 = {
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_00_0x00378A90 = {
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
    {0.0f,        0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_01_0x00378AD0 = {
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_02_0x00378B10 = {
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_03_0x00378B50 = {
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_10_0x00378B90 = {
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_11_0x00378BD0 = {
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_12_0x00378C10 = {
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_13_0x00378C50 = {
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_20_0x00378C90 = {
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_21_0x00378CD0 = {
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_22_0x00378D10 = {
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_23_0x00378D50 = {
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_30_0x00378D90 = {
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_31_0x00378DD0 = {
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_32_0x00378E10 = {
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_33_0x00378E50 = {
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
};

static float (*_square_stq_list[64])[4] = {
    _square_stq_00_0x00377E90,
    _square_stq_01_0x00377ED0,
    _square_stq_02_0x00377F10,
    _square_stq_03_0x00377F50,
    _square_stq_10_0x00377F90,
    _square_stq_11_0x00377FD0,
    _square_stq_12_0x00378010,
    _square_stq_13_0x00378050,
    _square_stq_20_0x00378090,
    _square_stq_21_0x003780D0,
    _square_stq_22_0x00378110,
    _square_stq_23_0x00378150,
    _square_stq_30_0x00378190,
    _square_stq_31_0x003781D0,
    _square_stq_32_0x00378210,
    _square_stq_33_0x00378250,
    _square_stq_rev_00_0x00378290,
    _square_stq_rev_01_0x003782D0,
    _square_stq_rev_02_0x00378310,
    _square_stq_rev_03_0x00378350,
    _square_stq_rev_10_0x00378390,
    _square_stq_rev_11_0x003783D0,
    _square_stq_rev_12_0x00378410,
    _square_stq_rev_13_0x00378450,
    _square_stq_rev_20_0x00378490,
    _square_stq_rev_21_0x003784D0,
    _square_stq_rev_22_0x00378510,
    _square_stq_rev_23_0x00378550,
    _square_stq_rev_30_0x00378590,
    _square_stq_rev_31_0x003785D0,
    _square_stq_rev_32_0x00378610,
    _square_stq_rev_33_0x00378650,
    _square_stq_lr_l_00_0x00378690,
    _square_stq_lr_l_01_0x003786D0,
    _square_stq_lr_l_02_0x00378710,
    _square_stq_lr_l_03_0x00378750,
    _square_stq_lr_l_10_0x00378790,
    _square_stq_lr_l_11_0x003787D0,
    _square_stq_lr_l_12_0x00378810,
    _square_stq_lr_l_13_0x00378850,
    _square_stq_lr_l_20_0x00378890,
    _square_stq_lr_l_21_0x003788D0,
    _square_stq_lr_l_22_0x00378910,
    _square_stq_lr_l_23_0x00378950,
    _square_stq_lr_l_30_0x00378990,
    _square_stq_lr_l_31_0x003789D0,
    _square_stq_lr_l_32_0x00378A10,
    _square_stq_lr_l_33_0x00378A50,
    _square_stq_lr_r_00_0x00378A90,
    _square_stq_lr_r_01_0x00378AD0,
    _square_stq_lr_r_02_0x00378B10,
    _square_stq_lr_r_03_0x00378B50,
    _square_stq_lr_r_10_0x00378B90,
    _square_stq_lr_r_11_0x00378BD0,
    _square_stq_lr_r_12_0x00378C10,
    _square_stq_lr_r_13_0x00378C50,
    _square_stq_lr_r_20_0x00378C90,
    _square_stq_lr_r_21_0x00378CD0,
    _square_stq_lr_r_22_0x00378D10,
    _square_stq_lr_r_23_0x00378D50,
    _square_stq_lr_r_30_0x00378D90,
    _square_stq_lr_r_31_0x00378DD0,
    _square_stq_lr_r_32_0x00378E10,
    _square_stq_lr_r_33_0x00378E50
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

#line 801
static u_int Object_Initialize(HH_Object_Flame_01* pThis, ImpactQueue_Element* pElement) {
    u_int result; // r2
    u_int i; // r16
    Flame_Initialize_Parameter* pParameter; // r2
    HH_Object_Flame_01_Particle* pParticle; // r19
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
    
    
    pThis->Particle_DrawNum = HH_FLAME_01_PARTICLE_MAX;
    
    result = true;
    return result;
}

#line 850
static void Particle_Initialize(HH_Object_Flame_01_Particle* pParticle, Flame_Initialize_Parameter* pParameter) {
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

/* @note almost exact same as Flame_00, except it has the `Ratio` */
#line 900
static void Particle_Motion(HH_Object_Flame_01_Particle* pParticle, Flame_Initialize_Parameter* pParameter, float* Position, float Ratio) {
    if (pParticle->Time > pParticle->Life_Time) {
        Particle_Initialize(pParticle, pParameter);
        pParticle->Life_Time *= Ratio;
        sceVu0ScaleVector(pParticle->Location, pParticle->Location, Ratio);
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
        pParticle->RGBA[3] = Ratio * (pParameter->Base_Alpha * alpha_ratio);
        pParticle->Scale = Ratio * (pParameter->Base_Scale * scale_ratio);
    }
}

#line 945
static void Particle_Calculator(HH_Object_Flame_01_Particle* pParticle, float* Position) {
    sceVu0FMATRIX time_mat; // r29+0x30

    // X & Z are scaled by the convergence coefficient; the Y translation is quadratic with time
    sceVu0UnitMatrix(time_mat);
    time_mat[0][0] = time_mat[2][2] = pParticle->Time * pParticle->Convergence_Coff;
    
    time_mat[1][1] = pParticle->Time;
    time_mat[3][1] = SQUARE(pParticle->Time);
    time_mat[3][3] = 0;
    sceVu0ApplyMatrix(Position, time_mat, pParticle->Verocity_0);
}

#line 970
static u_int Object_Draw(HH_Object_Flame_01* pThis, ImpactQueue_Element* pElement) {
    u_int result = false; 
    Flame_Initialize_Parameter* pParmTable = &_flame_init_parm_table[pElement->Option.Int_Value[0]]; // @note not in dwarf!
    sceVif1Packet* pPk = HH_Vif1Packet_Current_Get(); 
    sceVu0FVECTOR* pVertex = _square_00_vertex_0x00377E50[0]; 
    sceVu0FMATRIX lwm; 
    sceVu0FMATRIX lsm; 
    sceVu0FMATRIX _lsm; 
    sceVu0FMATRIX clip_mat; 
    sceVu0FMATRIX _clip_mat; 
    sceVu0IVECTOR xyzf; 
    sceVu0IVECTOR rgba; 
    sceVu0FVECTOR* pStq; 
    sceVu0IVECTOR position; 
    sceVu0FVECTOR stq_dummy; 
    u_int i; 
    
    HH_ClassWrapper_WorldScreenMatrix_Get(_lsm);
    
    
    HH_ClassWrapper_ViewFrustum_Primitive_ClipMatrix_Get(_clip_mat);
    
    HH_Vif1PacketBuffer_GifTag_Open();

    for (i = 0; i < pParmTable->ParticleDraw_Num; i++) {
        HH_Object_Flame_01_Particle* pParticle = &pThis->Particle[i]; 
        Flame_Initialize_Parameter* pParameter = pParmTable;
        
        Particle_Motion(pParticle, pParameter, position, pThis->Ratio);
        
        
        
        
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

#line 1060
u_int HH_Class_Prefix_Flame_01(void) {
    u_long tex0;                                      // r2
    sceVif1Packet* pPk = HH_Vif1Packet_Current_Get(); // r16
    u_int result = true;                              // r2

    HH_Vif1PacketBuffer_GifTag_Open();
    
    tex0 = HH_Effect_Object_Texture_GS_Register_Tex0_Get(HH_FLAME_01_TEX_ID, HH_FLAME_01_CLUT_ID);
    sceVif1PkAddGsAD(pPk, SCE_GS_TEX0_1, tex0);
    
    sceVif1PkAddGsAD(pPk, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(SCE_GS_REGION_REPEAT, SCE_GS_REGION_REPEAT, 0x1ff, 0, 0x1ff, 0)); // 0x1ff001fff
    sceVif1PkAddGsAD(pPk, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));

    #line 1101
    sceVif1PkCloseGifTag(pPk);
    HH_Vif1PacketBuffer_GifTag_Close();
    
    return result;
}

u_int HH_Class_Suffix_Flame_01(void) {
    u_int result = true; // r2
    
    HH_Vif1Packet_GeneralGifTag_GS_AD_Open();
    
    return result;
}

#line 1137
u_int HH_Class_Flame_01(void* pBlock, ImpactQueue_Element* pElement) {
    #line 1145
    u_int result = true; // r16
    HH_Object_Flame_01* pThis = pBlock; // r17
    sceVu0FMATRIX clip_mat; // r29+0x40

    switch (pThis->Step) {
        case HH_FLAME_01_STEP_INIT:
            
            Object_Initialize(pThis, pElement);
            
            
            if (pElement->Option.Float_Value[0] == 0.0f) {
            
                pThis->Step = HH_FLAME_01_STEP_DRAW;
            } else {
             
                
                pThis->Step = HH_FLAME_01_STEP_TIMER;
            }
            break;

        case HH_FLAME_01_STEP_TIMER:
            if (pThis->Timer > pElement->Option.Float_Value[0])
                pThis->Step = HH_FLAME_01_STEP_OFF;
            /* fallthrough */

        case HH_FLAME_01_STEP_DRAW:
            if (pThis->Timer > pElement->Option.Float_Value[1]) {
                pThis->Ratio = 1.0f;
            } else {

                pThis->Ratio = pThis->Timer / pElement->Option.Float_Value[1];
            }

            #line 1183
            Object_Draw(pThis, pElement);
            pThis->Timer += TIME_STEP_30FPS;
            break;
        default:
        case HH_FLAME_01_STEP_OFF:
            pThis->Header.Enable = false;
            result = false;
            break;
    }
    return result;
}

