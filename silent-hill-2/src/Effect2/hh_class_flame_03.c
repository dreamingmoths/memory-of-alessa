#include "sh2_common.h"

#include "sce/libvifpk.h"
#include "sce/libgraph.h"

#include "Chacter/character.h"

#include "Effect2/hh_class_flame_03.h"
#include "Effect2/hh_packet.h"
#include "Effect2/hh_class_wrapper.h"
#include "Effect2/hh_effect_object_texture.h"

#pragma divbyzerocheck off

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

static u_int Object_Initialize(HH_Object_Flame_03* pThis, ImpactQueue_Element* pElement);
static void Particle_Initialize(HH_Object_Flame_03_Particle* pParticle, Flame_Initialize_Parameter* pParameter);
static void Particle_Motion(HH_Object_Flame_03_Particle* pParticle, Flame_Initialize_Parameter* pParameter, float* Position, float Ratio);
static void Particle_Calculator(HH_Object_Flame_03_Particle* pParticle, float* Position);
static u_int Object_Draw(HH_Object_Flame_03* pThis, ImpactQueue_Element* pElement);

#define STQ(x) ((x) / 2048.0f)

static sceVu0FMATRIX _square_00_vertex = {
    {-1.0f,         -2.0f,         0.0f, 1.0f},
    {-1.0f,         0.0f,          0.0f, 1.0f},
    {1.0f,          -2.0f,         0.0f, 1.0f},
    {1.0f,          0.0f,          0.0f, 1.0f},
};
static sceVu0FMATRIX _square_stq_00 = {
    {0.0f,        0.0f,        1.0f, 0.0f},
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_01 = {
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_02 = {
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_03 = {
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_10 = {
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_11 = {
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_12 = {
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_13 = {
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_20 = {
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_21 = {
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_22 = {
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_23 = {
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_30 = {
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_31 = {
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_32 = {
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_33 = {
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_00 = {
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {0.0f,        0.0f,        1.0f, 0.0f},
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_01 = {
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_02 = {
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_03 = {
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_10 = {
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_11 = {
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_12 = {
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_13 = {
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_20 = {
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_21 = {
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_22 = {
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_23 = {
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_30 = {
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_31 = {
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_32 = {
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_rev_33 = {
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_00 = {
    {0.0f,        0.0f,        1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_01 = {
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_02 = {
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_03 = {
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_10 = {
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_11 = {
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_12 = {
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_13 = {
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_20 = {
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_21 = {
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_22 = {
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_23 = {
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_30 = {
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_31 = {
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_32 = {
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_l_33 = {
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_00 = {
    {STQ(508.0f), STQ(508.0f), 1.0f, 0.0f},
    {0.0f,        STQ(508.0f), 1.0f, 0.0f},
    {STQ(508.0f), 0.0f,        1.0f, 0.0f},
    {0.0f,        0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_01 = {
    {STQ(508.0f), STQ(1020.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1020.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(512.0f),  1.0f, 0.0f},
    {0.0f,        STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_02 = {
    {STQ(508.0f), STQ(1532.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1532.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1024.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_03 = {
    {STQ(508.0f), STQ(2044.0f), 1.0f, 0.0f},
    {0.0f,        STQ(2044.0f), 1.0f, 0.0f},
    {STQ(508.0f), STQ(1536.0f), 1.0f, 0.0f},
    {0.0f,        STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_10 = {
    {STQ(1020.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(508.0f), 1.0f, 0.0f},
    {STQ(1020.0f), 0.0f,        1.0f, 0.0f},
    {STQ(512.0f),  0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_11 = {
    {STQ(1020.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(512.0f),  STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_12 = {
    {STQ(1020.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_13 = {
    {STQ(1020.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1020.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(512.0f),  STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_20 = {
    {STQ(1532.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1532.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1024.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_21 = {
    {STQ(1532.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1024.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_22 = {
    {STQ(1532.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_23 = {
    {STQ(1532.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1532.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1024.0f), STQ(1536.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_30 = {
    {STQ(2044.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(508.0f), 1.0f, 0.0f},
    {STQ(2044.0f), 0.0f,        1.0f, 0.0f},
    {STQ(1536.0f), 0.0f,        1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_31 = {
    {STQ(2044.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1020.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(512.0f),  1.0f, 0.0f},
    {STQ(1536.0f), STQ(512.0f),  1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_32 = {
    {STQ(2044.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1532.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1024.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1024.0f), 1.0f, 0.0f},
};
static sceVu0FMATRIX _square_stq_lr_r_33 = {
    {STQ(2044.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(2044.0f), 1.0f, 0.0f},
    {STQ(2044.0f), STQ(1536.0f), 1.0f, 0.0f},
    {STQ(1536.0f), STQ(1536.0f), 1.0f, 0.0f},
};

static float (*_square_stq_list[64])[4] = {
    _square_stq_00,
    _square_stq_01,
    _square_stq_02,
    _square_stq_03,
    _square_stq_10,
    _square_stq_11,
    _square_stq_12,
    _square_stq_13,
    _square_stq_20,
    _square_stq_21,
    _square_stq_22,
    _square_stq_23,
    _square_stq_30,
    _square_stq_31,
    _square_stq_32,
    _square_stq_33,
    _square_stq_rev_00,
    _square_stq_rev_01,
    _square_stq_rev_02,
    _square_stq_rev_03,
    _square_stq_rev_10,
    _square_stq_rev_11,
    _square_stq_rev_12,
    _square_stq_rev_13,
    _square_stq_rev_20,
    _square_stq_rev_21,
    _square_stq_rev_22,
    _square_stq_rev_23,
    _square_stq_rev_30,
    _square_stq_rev_31,
    _square_stq_rev_32,
    _square_stq_rev_33,
    _square_stq_lr_l_00,
    _square_stq_lr_l_01,
    _square_stq_lr_l_02,
    _square_stq_lr_l_03,
    _square_stq_lr_l_10,
    _square_stq_lr_l_11,
    _square_stq_lr_l_12,
    _square_stq_lr_l_13,
    _square_stq_lr_l_20,
    _square_stq_lr_l_21,
    _square_stq_lr_l_22,
    _square_stq_lr_l_23,
    _square_stq_lr_l_30,
    _square_stq_lr_l_31,
    _square_stq_lr_l_32,
    _square_stq_lr_l_33,
    _square_stq_lr_r_00,
    _square_stq_lr_r_01,
    _square_stq_lr_r_02,
    _square_stq_lr_r_03,
    _square_stq_lr_r_10,
    _square_stq_lr_r_11,
    _square_stq_lr_r_12,
    _square_stq_lr_r_13,
    _square_stq_lr_r_20,
    _square_stq_lr_r_21,
    _square_stq_lr_r_22,
    _square_stq_lr_r_23,
    _square_stq_lr_r_30,
    _square_stq_lr_r_31,
    _square_stq_lr_r_32,
    _square_stq_lr_r_33
};

static struct Flame_Initialize_Parameter _flame_init_parm_table[8] = {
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

#line 802
static u_int Object_Initialize(HH_Object_Flame_03* pThis, ImpactQueue_Element* pElement) {
    u_int result; // r2
    u_int i; // r16
    Flame_Initialize_Parameter* pParameter; // r2
    HH_Object_Flame_03_Particle* pParticle; // r19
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
    
    
    pThis->Particle_DrawNum = HH_FLAME_03_PARTICLE_MAX;
    
    result = true;
    return result;
}

#line 851
static void Particle_Initialize(HH_Object_Flame_03_Particle* pParticle, Flame_Initialize_Parameter* pParameter) {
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
#line 901
static void Particle_Motion(HH_Object_Flame_03_Particle* pParticle, Flame_Initialize_Parameter* pParameter, float* Position, float Ratio) {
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

#line 946
static void Particle_Calculator(HH_Object_Flame_03_Particle* pParticle, float* Position) {
    sceVu0FMATRIX time_mat; // r29+0x30

    // X & Z are scaled by the convergence coefficient; the Y translation is quadratic with time
    sceVu0UnitMatrix(time_mat);
    time_mat[0][0] = time_mat[2][2] = pParticle->Time * pParticle->Convergence_Coff;
    
    time_mat[1][1] = pParticle->Time;
    time_mat[3][1] = SQUARE(pParticle->Time);
    time_mat[3][3] = 0;
    sceVu0ApplyMatrix(Position, time_mat, pParticle->Verocity_0);
}

#line 971
static u_int Object_Draw(HH_Object_Flame_03* pThis, ImpactQueue_Element* pElement) {
    u_int result = false; 
    Flame_Initialize_Parameter* pParmTable = &_flame_init_parm_table[pElement->Option.Int_Value[0]]; // @note not in dwarf!
    sceVif1Packet* pPk = HH_Vif1Packet_Current_Get(); 
    sceVu0FVECTOR* pVertex = _square_00_vertex[0]; 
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
        HH_Object_Flame_03_Particle* pParticle = &pThis->Particle[i]; 
        Flame_Initialize_Parameter* pParameter = pParmTable;
        
        Particle_Motion(pParticle, pParameter, position, pThis->Ratio);
        
        
        sceVu0AddVector(pParticle->Location, pParticle->Location, pThis->Wind); // @info not present in flame_03
        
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

#line 1062
u_int HH_Class_Prefix_Flame_03(void) {
    u_long tex0;                                      // r2
    sceVif1Packet* pPk = HH_Vif1Packet_Current_Get(); // r16
    u_int result = true;                              // r2

    HH_Vif1PacketBuffer_GifTag_Open();
    
    tex0 = HH_Effect_Object_Texture_GS_Register_Tex0_Get(HH_FLAME_03_TEX_ID, HH_FLAME_03_CLUT_ID);
    sceVif1PkAddGsAD(pPk, SCE_GS_TEX0_1, tex0);
    
    sceVif1PkAddGsAD(pPk, SCE_GS_CLAMP_1, SCE_GS_SET_CLAMP(SCE_GS_REGION_REPEAT, SCE_GS_REGION_REPEAT, 0x1ff, 0, 0x1ff, 0)); // 0x1ff001fff
    sceVif1PkAddGsAD(pPk, SCE_GS_ALPHA_1, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80)); // @weird there's a big line number gap here in the other flame effects, but not here
    sceVif1PkCloseGifTag(pPk);
    HH_Vif1PacketBuffer_GifTag_Close();
    
    return result;
}

#line 1091
u_int HH_Class_Suffix_Flame_03(void) {
    u_int result = true; // r2
    
    HH_Vif1Packet_GeneralGifTag_GS_AD_Open();
    
    return result;
}

#line 1110
u_int HH_Class_Flame_03(void* pBlock, ImpactQueue_Element* pElement) {
    #line 1118
    u_int result = true; // r16
    HH_Object_Flame_03* pThis = pBlock; // r17
    sceVu0FMATRIX clip_mat; // r29+0x50

    switch (pThis->Step) {
        case HH_FLAME_03_STEP_INIT:
            
            Object_Initialize(pThis, pElement);
            
            
            if (pElement->Option.Float_Value[0] == 0.0f) {
            
                pThis->Step = HH_FLAME_03_STEP_DRAW;
            } else {
             
                
                pThis->Step = HH_FLAME_03_STEP_TIMER;
            }
            break;

        case HH_FLAME_03_STEP_TIMER:
            if (pThis->Timer > pElement->Option.Float_Value[0])
                pThis->Step = HH_FLAME_03_STEP_OFF;
            /* fallthrough */

        case HH_FLAME_03_STEP_DRAW:
            if (pThis->Timer > pElement->Option.Float_Value[1]) {
                pThis->Ratio = 1.0f;
            } else {

                pThis->Ratio = pThis->Timer / pElement->Option.Float_Value[1];
            }
            HH_ClassWrapper_ViewFrustum_Primitive_ClipMatrix_Get(clip_mat);
            if (!HH_ClassWrapper_Point_Clip_Judge(clip_mat, pElement->Option.Vector[0], 1)) {
                SubCharacter* pSubChar;
                pSubChar = (SubCharacter*) pElement->Option.Int_Value[1]; // r19
                
                sceVu0CopyVector(pElement->Option.Vector[0], &pSubChar->pos);
                
                pElement->Option.Vector[0][1] = pSubChar->center_y;
                
                
                sceVu0SubVector(pThis->Wind, &pSubChar->b_pos, &pSubChar->pos);
                sceVu0ScaleVector(pThis->Wind, pThis->Wind, 0.8f);
                
                
                
                Object_Draw(pThis, pElement);
            }

            #line 1198
            pThis->Timer += TIME_STEP_30FPS;
            break;
        default:
        case HH_FLAME_03_STEP_OFF:
            pThis->Header.Enable = false;
            result = false;
            break;
    }
    return result;
}
