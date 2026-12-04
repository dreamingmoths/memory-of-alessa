#include "sce/libgraph.h"
#include "gs.h"
#include "Fog/spack.h"
#include "Event/picture.h"

#define MAX_IMAGE_RESOLUTION (512 * 512)
#define DEFAULT_CLUT_ADDRESS 0x3640
#pragma divbyzerocheck off

#ifdef NON_MATCHING
static inline int shouldSetXy2(PicDraw_Data* pic) { return pic->status & (1 << 7) ? 1 : 0; }
static inline int getPictureBool(PicDraw_Data* pic, u_int flag) { return pic->status & flag ? 1 : 0; }
static inline int getPictureFlag(PicDraw_Data* pic, u_int flag) { return pic->status & (1 << flag); }

#line 36
void PictureDraw(PicDraw_Data* pic /* r21 */) {
    sh2gfw_TEX_HEAD* tp; // r16
    int prim; // r20
    int len; // r3
    int xy2set; // r19
    int alpset; // r18
    int uvset; // r17
    u_long giftag_spr; // r2


    if (!getPictureFlag(pic, 1)) {
        pic->x0 = pic->y0 = -(1 << 12);
        pic->x1 = pic->y1 = (1 << 12);
    }
    
    if (!getPictureFlag(pic, 4)) {
        pic->r = 128;
        pic->g = 128;
        pic->b = 128;
    }
    
    if (!getPictureFlag(pic, 5)) {
        alpset = 0;
        pic->a = 128;
    } else alpset = 1;
    
    xy2set = getPictureFlag(pic, 7) ? true : false;
    
    // something on this line maybe???
    
    if (getPictureFlag(pic, 0)) {
        if (pic->tex == -1)
            pic->tex = sh2gfw_Get_BaseTBP0for2D();
        if (pic->clut == -1) pic->clut = 0x3640;
        tp = (struct sh2gfw_TEX_HEAD *)((u_char*) pic->ap + pic->ap->toGlobalTexHead);
        

        if (!getPictureFlag(pic, 2) && !getPictureFlag(pic, 3)) {
            // there was SOMEHTING here i swear but it got eated
            pic->us0 = pic->vt0 = 0;
            pic->us1 = pic->vt1 = FLOAT_ONE;
        }
        uvset = getPictureFlag(pic, 2) ? true : false;
        
        spkOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GS_FALSE, 1), SCE_GIF_PACKED_AD, (((0x100 - pic->otp) & 0xFFFF) - 0x8000) - 0x8000, 0);
        
        
        (*spack.pos++) = 0; (*spack.pos++) = SCE_GS_TEXFLUSH;
        if (getPictureFlag(pic, 6)) {
            (*spack.pos++) = SCE_GS_SET_TEST_1(pic->test_ate, pic->test_atst, pic->test_aref, pic->test_afail, pic->test_date, pic->test_datm, pic->test_zte, pic->test_ztst); (*spack.pos++) = SCE_GS_TEST_1;
        }
        
        
        
        if (alpset) { (*spack.pos++) = SCE_GS_SET_ALPHA_1(pic->alpha_a, pic->alpha_b, pic->alpha_c, pic->alpha_d, pic->alpha_fix); (*spack.pos++) = SCE_GS_ALPHA_1; }
        
        
        if (xy2set) {
            len = 11;
            prim = SCE_GS_PRIM_TRISTRIP;
            if (uvset) giftag_spr = GIF_REGLIST(SCE_GS_TEX0_1, SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
            else  giftag_spr = GIF_REGLIST(SCE_GS_TEX0_1, SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2);
        } else {
            len = 7;
            prim = SCE_GS_PRIM_SPRITE;
            if (uvset) giftag_spr = GIF_REGLIST(SCE_GS_TEX0_1, SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
            else giftag_spr = GIF_REGLIST(SCE_GS_TEX0_1, SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_ST, SCE_GS_XYZ2, SCE_GS_ST, SCE_GS_XYZ2);
        }
        spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GS_TRUE, len), giftag_spr);
        
        
        (*spack.pos++) = SCE_GS_SET_TEX0_1(pic->tex, tp->w / 64, tp->drawpsm, tp->bitw, tp->bith, 1, 0, pic->clut, 0, 0, 0, 1);

        
        
        (*spack.pos++) = SCE_GS_SET_PRIM(prim, 0, 1, 0, alpset, 0, uvset, 0, 0);

        (*spack.pos++) = SCE_GS_SET_RGBAQ(pic->r, pic->g, pic->b, pic->a, FLOAT_ONE);
        
        if (uvset) (*spack.pos++) = SCE_GS_SET_UV(pic->us0, pic->vt0);
        else (*spack.pos++) = SCE_GS_SET_ST(pic->us0, pic->vt0);
        (*spack.pos++) = SCE_GS_SET_XYZ2(((int) (pic->x0 + 0x7FFF) + 1), ((int) (pic->y0 + 0x7FFF) + 1), 65533);
        
        
        if (xy2set) {
            if (uvset) (*spack.pos++) = SCE_GS_SET_UV(pic->us1, pic->vt0);
            else (*spack.pos++) = SCE_GS_SET_ST(pic->us1, pic->vt0);
        } else {
            if (uvset) (*spack.pos++) = SCE_GS_SET_UV(pic->us1, pic->vt1);
            else (*spack.pos++) = SCE_GS_SET_ST(pic->us1, pic->vt1);
        }
        (*spack.pos++) = SCE_GS_SET_XYZ2((int) (pic->x1 + 0x7FFF) + 1, (int) (pic->y1 + 0x7FFF) + 1, 65533);
        
        
        if (xy2set) {
            if (uvset) (*spack.pos++) = SCE_GS_SET_UV(pic->us0, pic->vt1);
            else (*spack.pos++) = SCE_GS_SET_ST(pic->us0, pic->vt1);
            (*spack.pos++) = SCE_GS_SET_XYZ2((int) (pic->x2 + 0x7FFF) + 1, (int) (pic->y2 + 0x7FFF) + 1, 65533);
            
            
            if (uvset) (*spack.pos++) = SCE_GS_SET_UV(pic->us1, pic->vt1);
            else (*spack.pos++) = SCE_GS_SET_ST(pic->us1, pic->vt1);
            (*spack.pos++) = SCE_GS_SET_XYZ2((int) (pic->x3 + 0x7FFF) + 1, (int) (pic->y3 + 0x7FFF) + 1, 65533);
        }

        
        spkCloseGiftag();
    } else {
        giftag_spr = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1),
            spkOpenDGiftag(giftag_spr, SCE_GIF_PACKED_AD, (((0x100 - pic->otp) & 0xFFFF) - 0x8000) - 0x8000, 0);
        
        if (alpset) {
            (*spack.pos++) = SCE_GS_SET_FBA_1(1); (*spack.pos++) = SCE_GS_FBA_1;
            (*spack.pos++) = SCE_GS_SET_ALPHA_1(pic->alpha_a, pic->alpha_b, pic->alpha_c, pic->alpha_d, pic->alpha_fix); (*spack.pos++) = SCE_GS_ALPHA_1;
        }
        
        
        if (pic->status & (1 << 6)) {
            (*spack.pos++) = SCE_GS_SET_TEST_1(pic->test_ate, pic->test_atst, pic->test_aref, pic->test_afail, pic->test_date, pic->test_datm, pic->test_zte, pic->test_ztst); (*spack.pos++) = SCE_GS_TEST_1;
        }
        
        
        
        spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GS_TRUE, 4), GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ2, SCE_GS_XYZ2));
    

        (*spack.pos++) = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, alpset, 0, 0, 0, 0);
    
        (*spack.pos++) = SCE_GS_SET_RGBAQ(pic->r, pic->g, pic->b, pic->a, FLOAT_ONE);
    
        (*spack.pos++) = SCE_GS_SET_XYZ2((int) (pic->x0 + 0x7FFF) + 1, (int) (pic->y0 + 0x7FFF) + 1, 65533);
        
        
        (*spack.pos++) = SCE_GS_SET_XYZ2((int) (pic->x1 + 0x7FFF) + 1, (int) (pic->y1 + 0x7FFF) + 1, 65533);
        
        
        if (pic->status & (1 << 6)) {
            spkCloseOpenDGiftag(SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GS_FALSE, 1), SCE_GIF_PACKED_AD);
        
            
            (*spack.pos++) = SCE_GS_SET_TEST_1(1, 5, 1, 0, 0, 1, 1, 2); (*spack.pos++) = SCE_GS_TEST_1;
        }
        spkCloseGiftag();
        
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/Event/picture", PictureDraw);
#endif

#line 193
void PictureLoadImage(sh2gfw_AREA_HEAD* ap, int otp, int tex_adr, int clut_adr) {
    sh2gfw_TEX_HEAD* tp;
    sh2gfw_CLUTS_HEAD* cp;
    int tpws;
    int load_img_all;
    int i;
    int load_img;

    tp = (sh2gfw_TEX_HEAD*) ((u_char*) ap + ap->toGlobalTexHead);
    cp = (sh2gfw_CLUTS_HEAD*) ((u_char*) ap + ap->toGlobalClutsHead);
    tpws = tp->w >> tp->bitshift;
    load_img_all = tp->datasize >> 2;
    if (tex_adr == -1) tex_adr = sh2gfw_Get_BaseTBP0for2D();
    if (clut_adr == -1) clut_adr = DEFAULT_CLUT_ADDRESS;
    
    spkStartEnvLoadImage(otp + 16 /* envid */);
    for (i = 0; load_img_all != 0; i++) {
        if (0x10000 < load_img_all) load_img = 0x10000;
        else load_img = load_img_all;
        load_img_all -= load_img;
        spkSetEnvLoadImage(
            (u_char*) tp + tp->padbyte + i * MAX_IMAGE_RESOLUTION + sizeof(sh2gfw_TEX_HEAD),
            tex_adr + i * 1024, tpws >> 6, tp->sendpsm, 0, 0, tpws, load_img / tpws
        );
    }
    if (tp->drawpsm != 0)
        spkSetEnvLoadImage(
            (u_char*) cp + cp->toRawClut + sizeof(sh2gfw_CLUTS_HEAD),
            clut_adr, cp->clw >> 6, 0, 0, 0, cp->clw, cp->clh
        );

    spkEndEnvLoadImage();    

    spkOpenDGiftag(SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1), SCE_GIF_PACKED_AD, (((0x100 - otp) & 0xFFFF) - 0x8000) - 0x8000, (otp + 0x10) & 0xFFFF);
    
    (*spack.pos++) = 0; (*spack.pos++) = 0x3F;
    spkCloseGiftag();
}

