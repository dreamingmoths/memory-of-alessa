#ifndef SH2_COMMON_H
#define SH2_COMMON_H

#include "common.h"
#include "sce/libvu0.h"

#pragma fast_fptosi off

typedef enum {
    Sh2Material_HardFloor   = 0,
    Sh2Material_Dirt        = 1,
    Sh2Material_Grass       = 2,
    Sh2Material_Wood        = 3,
    Sh2Material_4           = 4,
    Sh2Material_5           = 5,
    Sh2Material_Water       = 6,
    Sh2Material_7           = 7,
    Sh2Material_SoftFloor   = 8,
    Sh2Material_9           = 9,
    Sh2Material_BrokenGlass = 10,
    Sh2Material_11          = 11,
    Sh2Material_12          = 12
} SilentHill2MaterialKind;

#define SH2_SOUND_1012                  1012
#define SH2_SOUND_1015                  1015
#define SH_SOUND_CHANGE_SELECTION_10000 10000
#define SH_SOUND_ENTER_SELECTION_10002  10002
#define SH_SOUND_CANCEL_SELECTION_10003 10003
#define SH2_SOUND_10006                 10006
#define SH2_SOUND_11032                 11032
#define SH2_SOUND_11037                 11037
#define SH2_SOUND_11038                 11038
#define SH2_SOUND_11040                 11040
#define SH2_SOUND_BULLET_DROPPING_11043 11043
#define SH2_SOUND_11045                 11045
#define SH2_SOUND_11046                 11046
#define SH2_SOUND_11056                 11056
#define SH2_SOUND_15002                 15002
#define SH2_SOUND_16021                 16021
#define SH2_SOUND_16502                 16502
#define SH2_SOUND_19023                 19023
#define SH2_SOUND_19025                 19025
#define SH2_SOUND_19031                 19031
#define SH2_SOUND_19032                 19032
#define SH2_SOUND_19033                 19033
#define SH2_SOUND_19034                 19034
#define SH2_SOUND_19035                 19035
#define SH2_SOUND_19036                 19036
#define SH2_SOUND_19037                 19037
#define SH2_SOUND_19038                 19038
#define SH2_SOUND_19039                 19039
#define SH2_SOUND_19040                 19040
#define SH2_SOUND_19041                 19041

// @todo: move to vec.h if possible, but arg order is different from the one we
// have for sh3 `amusement_01`
static inline float shVectorDistXz(sceVu0FVECTOR w, sceVu0FVECTOR v) {
    float d;
    asm("lwc1 %2, 0(%0);\
         lwc1 f8, 0(%1);\
         lwc1 f9, 8(%0);\
         lwc1 f10, 8(%1);\
         sub.s %2, %2, f8;\
         sub.s f9, f9, f10;\
         mula.s %2, %2;\
         madd.s %2, f9, f9;\
         sqrt.s %2, %2"
        : "+r"(v), "+r"(w), "+f"(d));
    return d;
}

static inline float shVectorDistXz_reverse(sceVu0FVECTOR v, sceVu0FVECTOR w) {
    float d;
    asm("lwc1 %2, 0(%0);\
         lwc1 f8, 0(%1);\
         lwc1 f9, 8(%0);\
         lwc1 f10, 8(%1);\
         sub.s %2, %2, f8;\
         sub.s f9, f9, f10;\
         mula.s %2, %2;\
         madd.s %2, f9, f9;\
         sqrt.s %2, %2"
        : "+r"(v), "+r"(w), "+f"(d));
    return d;
}

static inline int shFloatToInt(float f) {
    int i;
    asm("cvt.w.s %0, %0; mfc1 %1, %0" : "=f"(f), "=r"(i));
    return i;
}

static inline float shIntToFloat(int i) {
    float f;
    asm("mtc1 %1, %0; cvt.s.w %0, %0" : "=f"(f) : "r"(i));
    return f;
}

static inline int shVu0FloatToInt(float x) {
    int ret;

    asm("mfc1     %0,  %1 ;\
         qmtc2.ni %0,  vf4;\
         vftoi4.x vf4, vf4;\
         qmfc2.ni %0,  vf4;\
    " : "=r"(ret) : "f"(x));

    return ret;
}

#endif
