#if !defined(ALESSA_VEC_H) && !defined(__ALESSASTRUCT__) && !defined(__clang__)
#define ALESSA_VEC_H

#include "sce/libvu0.h"

/**
 * miscellaneous vector + matrix helpers used in sh2+3.
 */

/* @note(dreamingmoths, july 20th, 2026): try to use these `vu0_` inlines where possible. */

static inline void shAddVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile("\
	lqc2      vf4,0x0(%1)\n\
	lqc2      vf5,0x0(%2)\n\
	vadd.xyzw vf4,vf4,vf5\n\
	sqc2      vf4,0x0(%0)\n\
	": : "r" (v0) , "r" (v1), "r" (v2) : "memory");
}

static inline void shSubVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile("\
	lqc2      vf4,0x0(%1)\n\
	lqc2      vf5,0x0(%2)\n\
	vsub.xyzw vf4,vf4,vf5\n\
	sqc2      vf4,0x0(%0)\n\
	": : "r" (v0) , "r" (v1), "r" (v2) : "memory");
}

static inline void shScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t) {
    asm volatile("\
        mfc1        t7,  %2;\
	    lqc2        vf4, 0x0(%1)\n\
	    qmtc2       t7,  vf5;\
	    vmulx.xyzw	vf4, vf4,vf5;\
	    sqc2        vf4, 0x0(%0)\n\
	": : "r" (v0) , "r" (v1), "f" (t):"t7", "memory");
}

static inline float shTransformVectorPerspective(sceVu0FVECTOR out, sceVu0FMATRIX mat, sceVu0FVECTOR vec) {
   float q;
   asm("\
         lqc2         vf4, 0x0(%3)\n\
         lqc2         vf5, 0x0(%2)\n\
         lqc2         vf6, 0x10(%2)\n\
         vmulax.xyzw  ACC, vf5, vf4x\n\
         vmadday.xyzw ACC, vf6, vf4y\n\
         lqc2         vf5, 0x20(%2)\n\
         lqc2         vf6, 0x30(%2)\n\
         vmaddaz.xyzw ACC, vf5, vf4z\n\
         vmaddw.xyzw  vf4, vf6, vf4w\n\
         vdiv         Q, vf0w, vf4w\n\
         vwaitq\n\
         vmulq.xyz    vf4, vf4, Q\n\
         cfc2         t7, $vi22\n\
         sqc2         vf4, 0x0(%0)\n\
         mtc1         t7, %1"
        : "=r"(out), "=f"(q) : "r"(mat), "r"(vec) : "t7", "f0");
    return q;
}


static inline void sHVectorTransform3d(sceVu0FVECTOR vec, sceVu0FMATRIX mat) {
    asm("\
        lqc2         vf4, 0x0(%0)\n\
        lqc2         vf5, 0x0(%1)\n\
        lqc2         vf6, 0x10(%1)\n\
        vmulax.xyzw  ACC, vf5, vf4x\n\
        lqc2         vf5, 0x20(%1)\n\
        vmadday.xyzw ACC, vf6, vf4y\n\
        vmaddaz.xyzw ACC, vf5, vf4z\n\
        vmaddw.xyzw  vf4, vf0, vf4w\n\
        sqc2         vf4, 0x0(%0)"
        : "+r"(vec): "r"(mat));
}

static inline void shClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float min, float max) {
    __asm__ __volatile__("\
        mfc1    t6,%2;\
        mfc1    t7,%3;\
	    lqc2    vf4,0x0(%1);\
        qmtc2    t6,vf5;\
    	vmaxx.xyzw $vf04,$vf04,$vf05;\
        qmtc2    t7,vf6;\
    	vminix.xyzw $vf04,$vf04,$vf06;\
    	sqc2    vf4,0x0(%0);\
	": : "r" (v0) , "r" (v1), "f" (min), "f" (max):"$8","$9","memory");
}

static inline long shFastSetRgbaq(int r, int g, int b, int a, float q) {
    long ret = r;
    asm volatile("\
        pextlb  %0,%1,%0;\
        pextlb  t7,%3,%2;\
        mfc1    t6,%4;   \
        pextlh  %0,t7,%0;\
        pextlw  %0,t6,%0;\
        .set reorder"
    : "+r"(ret): "r"(g), "r"(b), "r"(a), "f"(q));
    return ret;
}

static inline void shVectorTransformTo(sceVu0FVECTOR dst, sceVu0FMATRIX mat, sceVu0FVECTOR src) {
    asm("\
        lqc2         vf4, 0x0(%2)\n\
        lqc2         vf5, 0x0(%1)\n\
        lqc2         vf6, 0x10(%1)\n\
        vmulax.xyzw  ACC, vf5, vf4x\n\
        lqc2         vf5, 0x20(%1)\n\
        vmadday.xyzw ACC, vf6, vf4y\n\
        lqc2         vf6, 0x30(%1)\n\
        vmaddaz.xyzw ACC, vf5, vf4z\n\
        vmaddw.xyzw  vf4, vf6, vf4w\n\
        sqc2         vf4, 0x0(%0)"
        : "+r"(dst) : "r"(mat), "r"(src));
}

/* all inlines below may be used, but they may not exist forever. */
static inline void shVectorCopyNonvolatile(void* dst, void* src) {
    asm("\
         lq t7, 0(%1)\n\
         sq t7, 0(%0)"
        : "+r"(dst), "+r"(src)::"t7");
}

static inline void shVectorCopy(void* dst, void* src) {
    asm volatile("\
         lq t7, 0(%1)\n\
         sq t7, 0(%0)"
                 : "=r"(dst) : "r"(src) : "t7");
}

static inline void vec_add(void* x, void* y, void* out) {
    asm("\
        lqc2 vf4, 0(%0)\n\
        lqc2 vf5, 0(%1)\n\
        vadd.xyzw vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline void shAddVectorXyz(sceVu0FVECTOR x, sceVu0FVECTOR y, sceVu0FVECTOR out) {
    asm("\
        lqc2 vf4, 0(%0)\n\
        lqc2 vf5, 0(%1)\n\
        vadd.xyz vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline void vec_add_alt(void* x, void* y, void* out) {
    asm("\
        lqc2 vf4, 0(%1)\n\
        lqc2 vf5, 0(%0)\n\
        vadd.xyzw vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline void vec_sub(void* x, void* y, void* out) {
    asm("\
        lqc2 vf4, 0(%0)\n\
        lqc2 vf5, 0(%1)\n\
        vsub.xyzw vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline void vec_sub_xyz_reverse(void* x, void* y, void* out) {
    asm("\
        lqc2 vf4, 0(%1)\n\
        lqc2 vf5, 0(%0)\n\
        vsub.xyz vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline void vec_scale(float s, void* v, void* out) {
    asm("mfc1 t7, %1;\
          lqc2 vf4, 0(%0)\n\
          qmtc2 t7, vf5\n\
          vmulx.xyzw vf4, vf4, vf5x\n\
          sqc2 vf4, 0(%2)"
        : "+r"(v), "+f"(s), "+r"(out)::"t7");
}

static inline void vec_scale_xyz(float s, void* v, void* out) {
    asm("mfc1 t7, %1;\
          lqc2 vf4, 0(%0)\n\
          qmtc2 t7, vf5\n\
          vmulx.xyz vf4, vf4, vf5x\n\
          sqc2 vf4, 0(%2)"
        : "+r"(v), "+f"(s), "+r"(out)::"t7");
}

static inline void shVectorZero(void* x) { asm("sq zero, 0(%0)" : "+r"(x)); }
static inline void shVectorZeroXyz(void* x) { asm("sqc2 vf0, 0(%0)" : "+r"(x)); }

static inline float shNormalizeVector(float* out, float* in) {
    asm("lqc2 vf4, 0(%0)\n\
        vmul.xyz vf5, vf4, vf4\n\
        vaddy.x vf5, vf5, vf5y\n\
        vaddz.x vf5, vf5, vf5z\n\
        vrsqrt Q, vf0w, vf5x\n\
        vwaitq\n\
        vmulq.xyz vf4, vf4, Q\n\
        sqc2 vf4, 0(%1)"
        : "=r"(out), "+r"(in));
}


static inline void shVectorCrossProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile("\
        lqc2    vf5, 0x0(%1);\
        lqc2    vf6, 0x0(%2);\
        vsub.w  vf4, vf0, vf0;\
        vopmula.xyz	ACC, vf5, vf6;\
        vopmsub.xyz	vf4, vf6, vf5;\
        sqc2    vf4, 0x0(%0);\
    ": : "r" (v0) , "r" (v1) ,"r" (v2) : "memory");
}

static inline float vec_cross_product(float* v, float* w, float* out) {
    asm("lqc2 vf5, 0(%0)\n\
        lqc2 vf6, 0(%1)\n\
        vsub.w vf4, vf0, vf0\n\
        vopmula.xyz ACC, vf5, vf6\n\
        vopmsub.xyz vf4, vf6, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(v), "+r"(w), "=r"(out));
}

static inline float vec_cross_product_reverse(float* w, float* v, float* out) {
    asm("lqc2 vf5, 0(%1)\n\
        lqc2 vf6, 0(%2)\n\
        vsub.w vf4, vf0, vf0\n\
        vopmula.xyz ACC, vf5, vf6\n\
        vopmsub.xyz vf4, vf6, vf5\n\
        sqc2 vf4, 0(%0)"
        : "=r"(out) : "r"(v), "r"(w));
}

static inline void vec_copy_reverse(void* src, void* dst) {
    asm("\
         lq t7, 0(%1)\n\
         sq t7, 0(%0)"
        : "+r"(dst), "+r"(src)::"t7");
}

static inline void shVectorCopyVu0(void* dst, void* src) {
    asm("\
         lqc2 vf4, 0(%1)\n\
         vmove.w vf4, vf0\n\
         sqc2 vf4, 0(%0)"
        :: "r"(dst), "r"(src));
}

static inline void shVectorCopyXyz(void* dst, void* src) {
    asm("\
         lq t7, 0(%1)\n\
         sd t7, 0(%0)\n\
         pcpyud t7, t7, zero\n\
         sw t7, 8(%0)"
        :: "r"(dst), "r"(src));
}

static inline float shVectorLengthXyz(void* v) {
    float d;
    asm("lwc1    %1,0(%0)\n\
        lwc1     f8,4(%0)\n\
        lwc1     f9,8(%0)\n\
        mula.s   %1,%1;\
        madda.s  f8,f8\n\
        madd.s   %1,f9,f9\n\
        sqrt.s   %1, %1"
        : "+r"(v), "+f"(d)::"f8", "f9");
    return d;
}

static inline float vec3_lenght_alt(void* v) {
    float d;
    asm("lwc1    %1, 0(%0)\n\
        lwc1     f8, 0(%0)\n\
        lwc1     f9, 4(%0)\n\
        mov.s    f10, f9\n\
        mula.s   %1, f8\n\
        lwc1     %1, 8(%0)\n\
        lwc1     f8, 8(%0)\n\
        madda.s  f9, f10\n\
        madd.s   %1, %1, f8\n\
        sqrt.s   %1, %1"
        : "+r"(v), "=&f"(d) :: "f8", "f9", "f10");
    return d;
}

// @todo: combine with the inline from `vc_play.h`
static inline float vec2_length(float* a, float* b) {
    float result;
    asm volatile("lwc1   $f13,0(%1)\n\
        lwc1   $f8,0(%2)\n\
        mula.s $f13, $f13\n\
        madd.s %0, $f8, $f8\n\
        sqrt.s %0, %0"
                 : "=f"(result) : "m"(a), "m"(b) : "f20", "f8", "f13");
    return result;
}

inline void vec_sub_reverse(void* y, void* x, void* out) {
    asm("\
        lqc2 vf4, 0(%0)\n\
        lqc2 vf5, 0(%1)\n\
        vsub.xyzw vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline void vec_sub_xyz(void* x, void* y, void* out) {
    asm("\
        lqc2 vf4, 0(%0)\n\
        lqc2 vf5, 0(%1)\n\
        vsub.xyz vf4, vf4, vf5\n\
        sqc2 vf4, 0(%2)"
        : "+r"(x), "+r"(y), "+r"(out));
}

static inline vec_lerp(float* out, float* v, float* w, float t) {
    asm("mfc1 t7, %3;\
         qmtc2 t7, vf6x;\
         vsubx.w vf6w, vf0, vf6x;\
         lqc2 vf4, 0(%1);\
         lqc2 vf5, 0(%2);\
         vmulax ACC, vf4, vf6;\
         vmaddw vf4, vf5, vf6;\
         sqc2 vf4, 0(%0)" : "=r"(out) : "r"(v), "r"(w), "f"(t) : "t7");
}

static inline float shVectorLength(float* a) {
    float result;
    asm volatile("lwc1   %0,0(%1);\
        lwc1   $f8,8(%1);\
        mula.s %0, %0;\
        madd.s %0, $f8, $f8;\
        sqrt.s %0, %0"
                 : "=f"(result) : "m"(a) : "f20", "f8", "f13");
    return result;
}

/* @todo deduplicate with sh3 version in subway overlay (shVectorDotProductXyz) */
static inline float shVectorDotProductXyz(void* v, void* w) {
    float d;

    asm ("\
        lwc1 %0, 0(%1)\n\
        lwc1 f8, 0(%2)\n\
        lwc1 f9, 4(%1)\n\
        lwc1 f10, 4(%2)\n\
        mula.s %0, f8\n\
        lwc1 %0, 8(%1)\n\
        lwc1 f8, 8(%2)\n\
        madda.s f9, f10\n\
        madd.s %0, %0, f8"
        : "+f"(d) : "r"(v), "r"(w) : "f8", "f9", "f10");

    return d;
}

static inline float sh3VectorDotProductXyz(void* v, void* w) {
    float d;

    asm volatile("\
        lwc1 %0, 0(%1)\n\
        lwc1 f8, 0(%2)\n\
        lwc1 f9, 4(%1)\n\
        lwc1 f10, 4(%2)\n\
        mula.s %0, f8\n\
        lwc1 %0, 8(%1)\n\
        lwc1 f8, 8(%2)\n\
        madda.s f9, f10\n\
        madd.s %0, %0, f8"
        : "+f"(d) : "r"(v), "r"(w) : "f8", "f9", "f10");

    return d;
}

static inline float shVectorDistSq(sceVu0FVECTOR v, sceVu0FVECTOR w) {
    float d;
    asm volatile(
        "lwc1 %2, 0(%0)\n\
         lwc1 f8, 0(%1)\n\
         lwc1 f9, 4(%0)\n\
         sub.s %2, %2, f8;\
         lwc1 f10, 4(%1)\n\
         mula.s %2, %2;\
         lwc1 %2, 8(%0)\n\
         lwc1 f8, 8(%1)\n\
         sub.s f9, f9, f10\n\
         sub.s %2, %2, f8\n\
         madda.s f9, f9\n\
         madd.s %2, %2, %2"
        : "+r"(v), "+r"(w), "=&f"(d)::"f8", "f9", "f10");
    return d;
}

static inline float shVectorDist(sceVu0FVECTOR v, sceVu0FVECTOR w) {
    float d;
    asm volatile(
        "lwc1 %2, 0(%0)\n\
         lwc1 f8, 0(%1)\n\
         lwc1 f9, 4(%0)\n\
         sub.s %2, %2, f8;\
         lwc1 f10, 4(%1)\n\
         mula.s %2, %2;\
         lwc1 %2, 8(%0)\n\
         lwc1 f8, 8(%1)\n\
         sub.s f9, f9, f10\n\
         sub.s %2, %2, f8\n\
         madda.s f9, f9\n\
         madd.s %2, %2, %2;\
         sqrt.s %2, %2"
        : "+r"(v), "+r"(w), "=&f"(d)::"f8", "f9", "f10");
    return d;
}

static inline float vec3_dist_reverse(sceVu0FVECTOR v, sceVu0FVECTOR w) {
    float d;
    asm("lwc1 %2, 0(%0)\n\
         lwc1 f8, 0(%1)\n\
         lwc1 f9, 4(%0)\n\
         sub.s %2, %2, f8;\
         lwc1 f10, 4(%1)\n\
         mula.s %2, %2;\
         lwc1 %2, 8(%0)\n\
         lwc1 f8, 8(%1)\n\
         sub.s f9, f9, f10\n\
         sub.s %2, %2, f8\n\
         madda.s f9, f9\n\
         madd.s %2, %2, %2;\
         sqrt.s %2, %2"
        : "+r"(w), "+r"(v), "=&f"(d)::"f8", "f9", "f10");
    return d;
}

/* build 4x4 identity matrix using VU0 */
static inline void shUnitMatrix(sceVu0FMATRIX out) {
    asm("\
        vsub.xyzw vf5, vf0, vf0\n\
        vsub.xyzw vf6, vf0, vf0\n\
        vmr32.xyzw vf4, vf0\n\
        vaddw.y vf5, vf0, vf0\n\
        vaddw.x vf6, vf0, vf0\n\
        sqc2 vf0, 0x30(%0)\n\
        sqc2 vf4, 0x20(%0)\n\
        sqc2 vf5, 0x10(%0)\n\
        sqc2 vf6, 0(%0)"
        : "+r"(out));
}

static inline void shVectorTransform(sceVu0FVECTOR vec, sceVu0FMATRIX mat) {
    asm("\
        lqc2         vf4, 0x0(%0)\n\
        lqc2         vf5, 0x0(%1)\n\
        lqc2         vf6, 0x10(%1)\n\
        vmulax.xyzw  ACC, vf5, vf4x\n\
        lqc2         vf5, 0x20(%1)\n\
        vmadday.xyzw ACC, vf6, vf4y\n\
        lqc2         vf6, 0x30(%1)\n\
        vmaddaz.xyzw ACC, vf5, vf4z\n\
        vmaddw.xyzw  vf4, vf6, vf4w\n\
        sqc2         vf4, 0x0(%0)"
        : "+r"(vec): "r"(mat));
}

static inline void vu0_transform_vector_alt(sceVu0FVECTOR dst, sceVu0FVECTOR src, sceVu0FMATRIX mat) {
    asm("\
        lqc2         vf4, 0x0(%1)\n\
        lqc2         vf5, 0x0(%2)\n\
        lqc2         vf6, 0x10(%2)\n\
        vmulax.xyzw  ACC, vf5, vf4x\n\
        lqc2         vf5, 0x20(%2)\n\
        vmadday.xyzw ACC, vf6, vf4y\n\
        lqc2         vf6, 0x30(%2)\n\
        vmaddaz.xyzw ACC, vf5, vf4z\n\
        vmaddw.xyzw  vf4, vf6, vf4w\n\
        sqc2         vf4, 0x0(%0)"
        : "+r"(dst) : "r"(src), "r"(mat));
}

static inline void shTranslateMatrix(sceVu0FMATRIX m0,  sceVu0FMATRIX m1,  sceVu0FVECTOR tv) {
    asm volatile("               \
        lqc2     vf5, 0x0(%2);   \
        lqc2     vf4, 0x30(%1);  \
        lq       $15, 0x0(%1);   \
        lq       $14, 0x10(%1);  \
        sq       $15, 0x0(%1);   \
        vadd.xyz vf4, vf4, vf5;  \
        sq       $14, 0x10(%0);  \
        lq       $15, 0x20(%0);  \
        sq       $15, 0x20(%0);  \
        sqc2     vf4, 0x30(%0);  \
    ": : "r" (m0), "r" (m1), "r" (tv): "$15", "$14", "$9", "memory");
}

static inline void shMatrixCopy(void* dst, void* src) {
    asm volatile("\
        lq $t6, 0(%1)\n\
        lq $t7, 0x10(%1)\n\
        sq $t6, 0(%0)\n\
        sq $t7, 0x10(%0)\n\
        lq $t6, 0x20(%1)\n\
        lq $t7, 0x30(%1)\n\
        sq $t6, 0x20(%0)\n\
        sq $t7, 0x30(%0)"
                 : : "r"(dst), "r"(src) : "t6", "t7");
}

static inline void shMatrixCopy3d(void* dst, void* src) {
    asm volatile("\
        lq   $t7,  0(%1)\n\
        lq   $t6,  0x10(%1)\n\
        sq   $t7,  0x0(%0)\n\
        sq   $t6,  0x10(%0)\n\
        lq   $t7,  0x20(%1)\n\
        sqc2 $vf0, 0x30(%0)\n\
        sq   $t7,  0x20(%0)"
                 : : "r"(dst), "r"(src) : "t6", "t7");
}

static inline void shUnitVector(sceVu0FVECTOR out) {
    asm("\
        sqc2 vf0, 0x0(%0)"
        : "+r"(out));
}


static inline void shRotMatrixZyx(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot) {
    extern void shRotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);
    extern void shRotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);
    extern void shRotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
    shRotMatrixZ(m0, m1, rot[2]);
    shRotMatrixY(m0, m0, rot[1]);
    shRotMatrixX(m0, m0, rot[0]);
}

static inline void shRotMatrixZxy(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot) {
    extern void shRotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);
    extern void shRotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);
    extern void shRotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
    shRotMatrixZ(m0, m1, rot[2]);
    shRotMatrixX(m0, m0, rot[0]);
    shRotMatrixY(m0, m0, rot[1]);
}

#endif // ALESSA_VEC_H
