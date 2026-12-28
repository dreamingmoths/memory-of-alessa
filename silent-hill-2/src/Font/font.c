#include "sh2_common.h"
#include "SH2_common/pad.h"

#include "gs.h"

#include "sce/libgraph.h"
#include "sce/eestruct.h"

#include "Font/font.h"
#include "Font/fj_man.h"

#include "sound/sh_sound.h"
#include "Fog/spack.h"

#pragma fast_fptosi on

extern /* static */ short FontSize[2][2];
extern /* static */ u_long font_dma_data[34];
extern /* static */ u_long font_after_env[8];

FONT_DATA* fontInit(void) {
    int i;
    // @todo: figure out what this translates to
    u_short defmes[8] = {
        0x112, 0xD89, 0x95C,  0xADF,
        0x172, 0x113, 0xFFFF, 0x8000
    };

    shQzero(&font, sizeof font);
    ((u_int*) font_dma_data)[29] = (u_int) font.texbuf;
    ((u_int*) font_dma_data)[61] = (u_int) font.clut;

    
    font.clut[0] = 0;
    for (i = 1; i < 7; i++) {
        font.clut[i] = FONT_CLUT(i);
    }

    
    font.base_y = 0, font.base_x = 0;
    font.base_z = 0xFFFFFF;
    fontClear();
    
    font.top = -1;
    
    font.flag = 1;
    for (i = 0; i < MES_V_COUNT; i++) {
        memcpy(&font.mes_v[i], &defmes, sizeof defmes);
        font.mes_v[i][4] += i;
    }

    
    font.m_w = 32;
    font.m_h = 32;
    font.m_sx = 9;
    font.m_sy = 10;
    font.m_top = -1;
    font.m_base_x = 0x7000;
    font.m_base_y = 0x7000;
    font.m_base_z = 0xFFFFFF;
    font.m_rgba = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x50, 0);

    
    {
        // @todo: figure out what this translates to
        u_short fake_mes[22] = {
            0x0,     0x237,    0x24E,    0xFA,
            0x242,   0x232,    0x225,    0x237,
            0x203,   0x201,    0xBD0,    0x1B3,
            0x1CE,   0x1F3,    0x1F0,    0xFA,
            0x1D6,   0x1C6,    0x1F6,    0xE8,
            0xFFFD,  0xFFFF
        }; // r29+0x40
        u_short* str = &fake_mes; // r16
        u_short c; // r2

        while ((c = *str++) != 0xFFFF) {
            if (c == 0xFFFD) {
                while ((font.bottom % 25) != 0) {
                    fontLoad(0);
                    (&font.page_sound)[font.bottom] = 0x7FFF;
                }
            } else {
                fontLoad(c);
                (&font.page_sound)[font.bottom] = 0x7FFF;
            }
        }
    }

    return &font;
}

void fontClear(void) {
    font.w_st_num = 0;
    font.st_num = 0;
    fontSetColor(0);
    font.rgb_s[0] = 0;
    font.shadow_max = 1;
    font.shadow_now = 0;
    font.alpha_base = 0x80;
    font.alpha = 0x80;
    font.fonttype = 0;
    font.flag = font.flag & 0x38F8 | 1;
    fontSetStreamMax(0x200, 0x40, 0x200);
}

INCLUDE_RODATA("asm/nonmatchings/Font/font", @565);

INCLUDE_RODATA("asm/nonmatchings/Font/font", @566);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontSetStreamMax);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontLoad);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontGetData);

const char rodata_631[] = "wfont over.\n";
const char rodata_632[] = "font over.\n";

void fontSet(u_short code, u_short x, u_short y) {        
    int num; // r2   
    struct WFONT_STREAM_DATA* fstream_w; // r3 I changed name here
    struct FONT_STREAM_DATA* fstream; // r3

    if (font.flag & 0x400) {
        if (font.w_st_num >= font.w_stream_max) {
            printf(rodata_631);
        } else {
            num = fontLoad(code);
            fstream_w = &font.w_stream[font.w_st_num];
            fstream_w->x = x << 4;
            fstream_w->y = y << 4;
            fstream_w->u = (num % 25) * 20;
            fstream_w->v = (num / 25) * 30;
            fstream_w->rgb_u = font.rgb_u | (font.alpha << 24);
            fstream_w->rgb_d = font.rgb_d | (font.shadow_now << 24);
            fstream_w->w = FontSize[font.fonttype][0] << 4;
            fstream_w->h = FontSize[font.fonttype][1] << 4;
            fstream_w->vw = font.wide_w << 4;
            fstream_w->vh = font.wide_h << 4;
            font.w_st_num++;
        }
    } else if (font.st_num >= font.stream_max) {
        printf(rodata_632);
    } else {
        num = fontLoad(code);
        fstream = &font.stream[font.st_num];
        fstream->x = x << 4;
        fstream->y = y << 4;
        fstream->u = (num % 25) * 20;
        fstream->v = (num / 25) * 30;
        fstream->rgb_u = font.rgb_u | (font.alpha << 24);
        fstream->rgb_d = font.rgb_d | (font.shadow_now << 24);
        fstream->w = FontSize[font.fonttype][0] << 4;
        fstream->h = FontSize[font.fonttype][1] << 4;
        font.st_num++;
    }
}

INCLUDE_ASM("asm/nonmatchings/Font/font", fontSetWide);

void fontSetBlankBox(int x0, int x1, int y) {
    FONT_STREAM_DATA* fstream;

    if (font.st_num >= font.stream_max) {
        debugPrintf(rodata_632);
        return;
    }
    
    
    
    fstream = &font.stream[font.st_num];
    fstream->x = x0 * 0x10;
    fstream->y = y * 0x10;
    fstream->u = x1 * 0x10;
    fstream->v = 0xfff7;
    fstream->rgb_u = font.rgb_u | (font.alpha << 0x18);
    fstream->rgb_d = font.rgb_d | (font.shadow_now << 0x18);
    fstream->h = FontSize[font.fonttype][1] * 0x10;

    font.st_num++;
}

INCLUDE_ASM("asm/nonmatchings/Font/font", fontSetLine);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPrintStr);

void fontPrintStrNum(u_short* str, u_short num, int x, int y) {
    fontPrintStr(fontGetMesAdr(str, num), x, y);
}

const char rodata_954[] = "font: double stack!\n";

const char rodata_955[] = "x >= (4096-SCREEN_WIDTH)/2";

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPrintStrMain);

const char rodata_1377_0x003914C0[] = "num >= 0 && num <= 16";

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPrintDec);

void fontSetYesNo(int y) {
    int w = fontPrintWord(fontGetMesAdr(&msg_station, 0), 0xC8, y, 1, 0);
    int w2 = fontPrintWord(fontGetMesAdr(&msg_station, 1), 0x138, y, 1, 0);

    if (w2 < w) {
        font.sel_yu[1] = (u_short) w;
        return;
    }
    font.sel_yu[1] = (u_short) w2;
}

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPrintWord);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPrintStrWide);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontGetMesWidth);

#ifdef NON_MATCHING
#line 1485
void fontSetColor(int num) {
    UNLINKED(u_int font_color[17][2], {
        { COLOR_RGBA(128, 128, 128, 0), COLOR_RGBA(128, 128, 128, 0) },
        { COLOR_RGBA(128,  96,  96, 0), COLOR_RGBA(128,  96,  96, 0) },
        { COLOR_RGBA( 48,  48, 128, 0), COLOR_RGBA( 48,  48, 128, 0) },
        { COLOR_RGBA( 96, 128,  96, 0), COLOR_RGBA( 96, 128,  96, 0) },
        { COLOR_RGBA( 48, 128, 128, 0), COLOR_RGBA( 48, 128, 128, 0) },
        { COLOR_RGBA(128, 128,  48, 0), COLOR_RGBA(128, 128,  48, 0) },
        { COLOR_RGBA(128,  48, 128, 0), COLOR_RGBA(128,  48, 128, 0) },
        { COLOR_RGBA(160,  80,  80, 0), COLOR_RGBA( 80, 160,  80, 0) },
        { COLOR_RGBA(  0,   0,  48, 0), COLOR_RGBA( 32,  32,  80, 0) },
        { COLOR_RGBA(  0,   0,   0, 0), COLOR_RGBA(  0,   0,   0, 0) },
        { COLOR_RGBA(144, 144, 144, 0), COLOR_RGBA( 32,  32,  32, 0) },
        { COLOR_RGBA( 40,  16, 224, 0), COLOR_RGBA( 40,  16, 224, 0) },
        { COLOR_RGBA(160,  88, 112, 0), COLOR_RGBA(160,  88, 112, 0) },
        { COLOR_RGBA( 56, 208, 136, 0), COLOR_RGBA( 56, 208, 136, 0) },
        { COLOR_RGBA( 16, 248, 248, 0), COLOR_RGBA( 16, 248, 248, 0) },
        { COLOR_RGBA(168, 184,  32, 0), COLOR_RGBA(168, 184,  32, 0) },
        { COLOR_RGBA( 32,  32,  32, 0), COLOR_RGBA( 32,  32,  32, 0) }
    });

    FJ_ASSERT_ON_LINE(num >= 0 && num <= 16, 1508);

    font.rgb_u = font_color[num][0];
    font.rgb_d = font_color[num][1];
}
#else
INCLUDE_ASM("asm/nonmatchings/Font/font", fontSetColor);
#endif

static u_int font_color_data[17][2] = {
    {COLOR_RGBA(128, 128, 128, 0), COLOR_RGBA(128, 128, 128, 0)},
    {COLOR_RGBA(96,  96,  128, 0), COLOR_RGBA(96,  96,  128, 0)},
    {COLOR_RGBA(128, 48,  48,  0), COLOR_RGBA(128, 48,  48,  0)},
    {COLOR_RGBA(96,  128, 96,  0), COLOR_RGBA(96,  128, 96,  0)},
    {COLOR_RGBA(128, 128, 48,  0), COLOR_RGBA(128, 128, 48,  0)},
    {COLOR_RGBA(48,  128, 128, 0), COLOR_RGBA(48,  128, 128, 0)},
    {COLOR_RGBA(128, 48,  128, 0), COLOR_RGBA(128, 48,  128, 0)},
    {COLOR_RGBA(80,  80,  160, 0), COLOR_RGBA(80,  160, 80,  0)},
    {COLOR_RGBA(48,  0,   0,   0), COLOR_RGBA(80,  32,  32,  0)},
    {COLOR_RGBA(0,   0,   0,   0), COLOR_RGBA(0,   0,   0,   0)},
    {COLOR_RGBA(144, 144, 144, 0), COLOR_RGBA(32,  32,  32,  0)},
    {COLOR_RGBA(224, 16,  40,  0), COLOR_RGBA(224, 16,  40,  0)},
    {COLOR_RGBA(112, 88,  160, 0), COLOR_RGBA(112, 88,  160, 0)},
    {COLOR_RGBA(136, 208, 56,  0), COLOR_RGBA(136, 208, 56,  0)},
    {COLOR_RGBA(248, 248, 16,  0), COLOR_RGBA(248, 248, 16,  0)},
    {COLOR_RGBA(32,  184, 168, 0), COLOR_RGBA(32,  184, 168, 0)},
    {COLOR_RGBA(32,  32,  32,  0), COLOR_RGBA(32,  32,  32,  0)},
};

void fontSetColorDirect(u_char r, u_char g, u_char b, u_char alp) {
    font.rgb_u = font.rgb_d = COLOR_RGB(r, g, b);
    font.alpha = alp;
}

void fontSetAlpha(u_char alp) {
    font.alpha = alp;
}

INCLUDE_ASM("asm/nonmatchings/Font/font", fontBarBlink);

/**
 * @note rests on `a` being shifted ahead of time, so not warranting of a
 * general macro in `include`.
 */
#define FONT_COLOR_ALPHA(rgb, a) (((rgb) & 0xFFFFFF) | (a))

#line 1570
u_long128* fontFlush(void) {
    u_long* pCur; int i, x, y, z, n, gn, gn2, sn;
    u_short u, v;
    u_int alp, a1;
    u_long* ptag, *pgtag, *pgtag2;
    FONT_STREAM_DATA* fstream, *bbox[16], *hline[16];
    WFONT_STREAM_DATA STR;
    int base, bbnum, hlnum;
    u_long128* ptop, *ppos;
    u_int* pui;

    bbnum = 0;
    hlnum = 0;



    
    if (font.tex0 == 0       || 
        font.flag & (1 << 3) || 
        (font.st_num == 0 && font.w_st_num == 0)) {
        pCur = SPACK_LAST_ALIGN();
        
        *pCur++ = DMAend;
        *pCur++ = 0;
        spack.pk_last = pCur;
        return MAIN_RAM_POINTER(pCur - 2);
    }
    ppos = (u_long128*) (pui = (u_int*) SPACK_LAST_ALIGN());
    alp = font.alpha_base;
    base = 0;
    pCur = (u_long*) SCRATCHPAD_START;
    fstream = font.stream;
    z = font.base_z;
    
    spkDmaWaittoSPR(0);
    spkDmaWaitfromSPR(0);
    
    SyncDCache(ptop = MAIN_RAM_POINTER(ppos), spack.packet + 0x8000);
    
    InvalidDCache(ptop, spack.packet + 0x8000);
    
    
    
    *pCur++ = 0;
    
    *pCur++ = 0;

    
    if (font.wait_type == 4) {
        font.pCur = pCur;
        if (font.sel_max == -1) {
            fontPutYesNoSelectBar();
        } else {
            fontPutSelectBar();
        }
        pCur = font.pCur;
    }
    
    
    *pCur++ = SCE_GIF_SET_TAG(9, SCE_GS_FALSE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, SCE_GS_TRUE /* gouraud */, SCE_GS_TRUE /* texture mapping */, 0, SCE_GS_TRUE /* alpha blending */, 0, SCE_GS_TRUE /* uv */, 0, 0), SCE_GIF_PACKED, 1);
    
    *pCur++ = SCE_GIF_PACKED_AD;
    *pCur++ = 0;
    *pCur++ = SCE_GS_TEXFLUSH;
    *pCur++ = font.tex0;
    *pCur++ = SCE_GS_TEX0_1;
    *pCur++ = SCE_GS_SET_CLAMP(/* wms */ SCE_GS_CLAMP, /* wmt */ SCE_GS_CLAMP, 0, 0, 0, 0);
    *pCur++ = SCE_GS_CLAMP_1;
    *pCur++ = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, /* b */ SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, /* d */ SCE_GS_ALPHA_CD, 0);
    *pCur++ = SCE_GS_ALPHA_1;
    *pCur++ = SCE_GS_SET_PABE(SCE_GS_FALSE);
    *pCur++ = SCE_GS_PABE;
    *pCur++ = SCE_GS_SET_TEST_1(SCE_GS_FALSE, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_KEEP, SCE_GS_FALSE, 0, SCE_GS_TRUE, SCE_GS_ZALWAYS);
    *pCur++ = SCE_GS_TEST_1;
    *pCur++ = SCE_GS_SET_TEX1(0, 0, SCE_GS_NEAREST, SCE_GS_NEAREST, 0, 0, 0);
    *pCur++ = SCE_GS_TEX1_1;
    *pCur++ = SCE_GS_SET_ZBUF(917504 / 2048, SCE_GS_PSMZ16S, SCE_GS_TRUE);
    *pCur++ = SCE_GS_ZBUF_1;
    *pCur++ = SCE_GS_SET_COLCLAMP(SCE_GS_TRUE);
    *pCur++ = SCE_GS_COLCLAMP;
    
    
    
    pgtag = (u_long*) ((u_char*) pui + FONT_PAGE_ADDRESS(pCur));
    *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 10);
    *pCur++ = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
    for (i = font.st_num; i > 0; i--) {
        if ((u_int) (base + SCRATCHPAD_START + 0x1F00) < (u_int) pCur) {
            n = FONT_PAGE_ADDRESS(pCur) / 16;
            spkDmafromSPR(n, base, ppos);
            ppos += n;
            base ^= FONT_PAGE_SIZE;
            pCur = FONT_CIRCULAR_BUFFER_START(base);
        }
        v = fstream->v;
        font.pCur = pCur;
        if (v == 0xFFF7) {
            bbox[bbnum++] = fstream;
        } else if (v == 0xFE00) {
            hline[hlnum++] = fstream;
        } else {
            a1    = fstream->rgb_u >> 24;
            a1    = ((u_int) (a1 * alp) >> 7) << 24;
            STR.w = STR.vw = fstream->w;
            STR.h = STR.vh = fstream->h;
            STR.u = fstream->u;
            STR.v = v;
            sn = ((u_int) fstream->rgb_d >> 24) & 0xFF;
            if (sn < 4) {
                
                STR.x     = fstream->x + 16;
                STR.y     = fstream->y + 16;
                STR.rgb_u =  STR.rgb_d =  font.rgb_s[sn] | a1;
                fontPut(&STR, -1);
            }
            
            STR.x     = fstream->x;
            STR.y     = fstream->y;
            STR.rgb_u = FONT_COLOR_ALPHA(fstream->rgb_u, a1);
            STR.rgb_d = FONT_COLOR_ALPHA(fstream->rgb_d, a1);
            fontPut(&STR, 0);
        }
        
        pCur = font.pCur;
        fstream++;
    }
    n = FONT_PAGE_ADDRESS(pCur) / 16;
    if (n > 0) {
        spkDmafromSPR(n, base, ppos);
        ppos += n;
        base ^= FONT_PAGE_SIZE;
        pCur = FONT_CIRCULAR_BUFFER_START(base);
    }
    gn = (((u_int) ((u_int) ppos - (u_int) pgtag) - 16) / 8) / 10;
    if (gn == 0) {
        ppos--;
    }
    
    
    gn2 = 0;
    if (font.w_st_num) {
        WFONT_STREAM_DATA* wstream = font.w_stream;
    
        *pCur++ = SCE_GIF_SET_TAG(1, SCE_GS_FALSE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, SCE_GS_TRUE, SCE_GS_TRUE, 0, SCE_GS_TRUE, 0, SCE_GS_TRUE, 0, 0), SCE_GIF_PACKED, 1);
        
        *pCur++ = SCE_GIF_PACKED_AD;
        *pCur++ = SCE_GS_SET_TEX1(1, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, -1);
        *pCur++ = SCE_GS_TEX1_1;
        
        
        pgtag2 = (u_long*) ((u_char*) ppos + FONT_PAGE_ADDRESS(pCur));
        *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 10);
        *pCur++ = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
        for (i = font.w_st_num; i > 0; i--) {
            if ((u_int) (base + SCRATCHPAD_START + 0x1F00) < (u_int) pCur) {
                n = FONT_PAGE_ADDRESS(pCur) / 16;
                spkDmafromSPR(n, base, ppos);
                ppos += n;
                base ^= FONT_PAGE_SIZE;
                pCur = FONT_CIRCULAR_BUFFER_START(base);
            }
            font.pCur = pCur;
            a1     = wstream->rgb_u >> 24;
            a1     = ((u_int) (((u_int) a1) * alp) >> 7) << 24;
            STR.w  = wstream->w;
            STR.h  = wstream->h;
            STR.u  = wstream->u;
            STR.v  = wstream->v;
            STR.vw = wstream->vw;
            STR.vh = wstream->vh;
            sn = ((u_int) wstream->rgb_d >> 24) & 0xFF;
            if (sn < 4) {
                
                STR.x = wstream->x + 16;
                STR.y = wstream->y + 16;
                STR.rgb_u = STR.rgb_d = font.rgb_s[sn] | a1;
                fontPut(&STR, -1);
            }
            
            STR.x     = wstream->x;
            STR.y     = wstream->y;
            STR.rgb_u = FONT_COLOR_ALPHA(wstream->rgb_u, a1);
            STR.rgb_d = FONT_COLOR_ALPHA(wstream->rgb_d, a1);
            fontPut(&STR, 0);
            pCur = font.pCur;
            wstream++;
        }
        n = FONT_PAGE_ADDRESS(pCur) / 16;
        if (n > 0) {
            spkDmafromSPR(n, base, ppos);
            ppos += n;
            base ^= FONT_PAGE_SIZE;
            pCur = FONT_CIRCULAR_BUFFER_START(base);
        }
        gn2 = ((((u_int) ppos - (u_int) pgtag2) - 16) / 8) / 10;
        if (gn2 == 0) {
            ppos--;
        }
    }


    
    if (bbnum) {
        ptag = pCur;
        *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 12);
        *pCur++ =  GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ2);
        for (i = 0; i < bbnum; i++) {
            fstream = bbox[i];
            a1      = fstream->rgb_u >> 24;
            a1      = (alp * (a1 * 160) >> 14) << 24;
            x       = fstream->x + 16 + font.base_x;
            y       = fstream->y + 48 + font.base_y;
            u       = fstream->u - 32 + font.base_x;
            v       = (y + fstream->h) - 64;
            *pCur++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, /* gouraud */ SCE_GS_TRUE, 0, 0, /* alpha blending */ SCE_GS_TRUE, 0, 0, 0, 0);
            *pCur++ = FONT_COLOR_ALPHA(fstream->rgb_u, a1);
            *pCur++ = SCE_GS_SET_XYZ3(x, y, z);
            *pCur++ = SCE_GS_SET_XYZ3(u, y, z);
            *pCur++ = FONT_COLOR_ALPHA(fstream->rgb_d, a1);
            *pCur++ = SCE_GS_SET_XYZ2(x, v, z);
            *pCur++ = SCE_GS_SET_XYZ2(u, v, z);
            *pCur++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 0, 0, 0, SCE_GS_TRUE /* alpha blend */, 0, 0, 0, 0);
            sn = ((u_int) fstream->rgb_d >> 24) & 0xFF;
            if (sn < 4) {
                *pCur++ = (font.rgb_s[sn]) | a1;
            } else {
                *pCur++ = 0;
            }
            *pCur++ = SCE_GS_SET_XYZ3(x + 16, v, z);
            *pCur++ = SCE_GS_SET_XYZ2(u, v, z);
            *pCur++ = SCE_GS_SET_XYZ3(u, y + 16, z);
        }
        ptag[0] |= (((((u_int) pCur - (u_int) ptag) - 16) / 8) / 12);
        if ((u_int) pCur & 0xF) *pCur++ = 0;
    }
    
    
    
    if (hlnum) {
        ptag = pCur;
        *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 7);
        *pCur++ = GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2);
        for (i = 0; i < hlnum; i++) {
            fstream = hline[i];
            a1 = fstream->rgb_u >> 24;
            a1 = (u_int) (((u_int) a1) * alp * 10) / 1024;
            if (a1 > 255) a1 = 255;
            
            x = fstream->x + font.base_x;
            y = fstream->y + font.base_y;
            u = (fstream->u + font.base_x);
            *pCur++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
            if (fstream->rgb_d < 4) {
                *pCur++ = (font.rgb_s[fstream->rgb_d]) | (a1 << 24);
            } else {
                *pCur++ = 0;
            }
            *pCur++ = SCE_GS_SET_XYZ3(x + 16, y + 32, z);
            *pCur++ = SCE_GS_SET_XYZ2(u + 16, y + 48, z);
            *pCur++ = (fstream->rgb_u & 0xFFFFFF) | (a1 << 24);
            *pCur++ = SCE_GS_SET_XYZ3(x, y, z);
            *pCur++ = SCE_GS_SET_XYZ2(u, y + 32, z);
        }
        ptag[0] |= (((((u_int) pCur - (u_int) ptag) - 16) / 8) / 7);
        if ((u_int) pCur & 0xF) *pCur++ = 0;

    }
    n = FONT_PAGE_ADDRESS(pCur) / 16;
    if ((int) n > 0) {
        spkDmafromSPR(n, base, ppos);
        ppos += n;
    }
    
    n =  ((int) ppos - (int) pui) / 16;
    spkDmaWaitfromSPR(0);
    *pui = ((n - 1) | DMAend);
    pui += 3;
    *pui = (n - 1) | DMAcall;
    if (gn) *pgtag |= gn;
    if (gn2) *pgtag2 |= gn2;
    spack.pk_last = (u_long*) ppos;
    return ptop;
}

#line 1859
u_long128* fontFlushNoSPR(void) {
    int i, x, y, z, n, gn, sn;
    u_short u, v;
    u_int alp, a1;
    u_long* ptag, *pgtag, *pCur;
    FONT_STREAM_DATA* fstream, *bbox[16], *hline[16];
    WFONT_STREAM_DATA STR;
    int bbnum, hlnum;
    u_long128* ptop, *ppos;
    u_int* pui; u_long* pgtag2;
    bbnum = 0;
    hlnum = 0;



    
    if (font.tex0 == 0       || 
        font.flag & (1 << 3) || 
        (font.st_num == 0 && font.w_st_num == 0)) {
        pCur = SPACK_LAST_ALIGN();
        
        *pCur++ = DMAend;
        *pCur++ = 0;
        spack.pk_last = pCur;
        return MAIN_RAM_POINTER(pCur - 2);
    }
    pCur = (u_long*) (ppos = (u_long128*) (pui = (u_int*) SPACK_LAST_ALIGN())); // lmao
    alp = font.alpha_base;

    fstream = font.stream;
    z = font.base_z;
    
    SyncDCache(MAIN_RAM_POINTER(ppos), spack.packet + 0x8000);



    
    InvalidDCache(MAIN_RAM_POINTER(ppos), spack.packet + 0x8000);
    
    
    
    *pCur++ = 0;
    
    *pCur++ = 0;

    
    *pCur++ = SCE_GIF_SET_TAG(9, SCE_GS_FALSE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, SCE_GS_TRUE /* gouraud */, SCE_GS_TRUE /* texture mapping */, 0, SCE_GS_TRUE /* alpha blending */, 0, SCE_GS_TRUE /* uv */, 0, 0), SCE_GIF_PACKED, 1);
    
    *pCur++ = SCE_GIF_PACKED_AD;
    *pCur++ = 0;
    *pCur++ = SCE_GS_TEXFLUSH;
    *pCur++ = font.tex0;
    *pCur++ = SCE_GS_TEX0_1;
    *pCur++ = SCE_GS_SET_CLAMP(/* wms */ SCE_GS_CLAMP, /* wmt */ SCE_GS_CLAMP, 0, 0, 0, 0);
    *pCur++ = SCE_GS_CLAMP_1;
    *pCur++ = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, /* b */ SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, /* d */ SCE_GS_ALPHA_CD, 0);
    *pCur++ = SCE_GS_ALPHA_1;
    *pCur++ = SCE_GS_SET_PABE(SCE_GS_FALSE);
    *pCur++ = SCE_GS_PABE;
    *pCur++ = SCE_GS_SET_TEST_1(SCE_GS_FALSE, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_KEEP, SCE_GS_FALSE, 0, SCE_GS_TRUE, SCE_GS_ZALWAYS);
    *pCur++ = SCE_GS_TEST_1;
    *pCur++ = SCE_GS_SET_TEX1(0, 0, SCE_GS_NEAREST, SCE_GS_NEAREST, 0, 0, 0);
    *pCur++ = SCE_GS_TEX1_1;
    *pCur++ = SCE_GS_SET_ZBUF(917504 / 2048, SCE_GS_PSMZ16S, SCE_GS_TRUE);
    *pCur++ = SCE_GS_ZBUF_1;
    *pCur++ = SCE_GS_SET_COLCLAMP(SCE_GS_TRUE);
    *pCur++ = SCE_GS_COLCLAMP;
    
    
    
    pgtag = pCur;
    *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_FALSE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 10);
    *pCur++ = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
    for (i = font.st_num; i > 0; i--) {
        v = fstream->v;
        font.pCur = pCur;
        if (v == 0xFFF7) {
            bbox[bbnum++] = fstream;
        } else if (v == 0xFE00) {
            hline[hlnum++] = fstream;
        } else {
            a1    = fstream->rgb_u >> 24;
            a1    = ((u_int) (a1 * alp) >> 7) << 24;
            STR.w = STR.vw = fstream->w;
            STR.h = STR.vh = fstream->h;
            STR.u = fstream->u;
            STR.v = v;
            sn = ((u_int) fstream->rgb_d >> 24) & 0xFF;
            if (sn < 4) {
                
                STR.x     = fstream->x + 16;
                STR.y     = fstream->y + 16;
                STR.rgb_u =  STR.rgb_d =  font.rgb_s[sn] | a1;
                
                
                
                fontPut(&STR, -1);
            
            }
            
            STR.x     = fstream->x;
            STR.y     = fstream->y;
            STR.rgb_u = FONT_COLOR_ALPHA(fstream->rgb_u, a1);
            STR.rgb_d = FONT_COLOR_ALPHA(fstream->rgb_d, a1);
            
            
            
            fontPut(&STR, 0);
        
        }
        
        pCur = font.pCur;
        fstream++;
    }
    
    gn = (((u_int) ((u_int) pCur - (u_int) pgtag) - 16) / 8) / 10;
    if (gn == 0) {
    
        pCur -= 2;
    }
    
    
    if (font.w_st_num) {

        WFONT_STREAM_DATA* wstream = font.w_stream;
    
        *pCur++ = SCE_GIF_SET_TAG(1, SCE_GS_FALSE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, SCE_GS_TRUE, SCE_GS_TRUE, 0, SCE_GS_TRUE, 0, SCE_GS_TRUE, 0, 0), SCE_GIF_PACKED, 1);
        
        *pCur++ = SCE_GIF_PACKED_AD;
        *pCur++ = SCE_GS_SET_TEX1(1, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, -1);
        *pCur++ = SCE_GS_TEX1_1;
        
        
        pgtag2 = pCur;
        *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 10);
        *pCur++ = GIF_REGLIST(SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
        font.pCur = pCur;
        for (i = font.w_st_num; i > 0; i--) {
            a1     = wstream->rgb_u >> 24;
            a1     = ((u_int) (a1 * alp) >> 7) << 24;
            STR.w  = wstream->w;
            STR.h  = wstream->h;
            STR.u  = wstream->u;
            STR.v  = wstream->v;
            STR.vw = wstream->vw;
            STR.vh = wstream->vh;
            sn = ((u_int) wstream->rgb_d >> 24) & 0xFF;
            if (sn < 4) {
                
                STR.x = wstream->x + 16;
                STR.y = wstream->y + 16;
                STR.rgb_u = STR.rgb_d = font.rgb_s[sn] | a1;
                
                
                
                fontPut(&STR, -1);
            
            }
            
            STR.x     = wstream->x;
            STR.y     = wstream->y;
            STR.rgb_u = FONT_COLOR_ALPHA(wstream->rgb_u, a1);
            STR.rgb_d = FONT_COLOR_ALPHA(wstream->rgb_d, a1);
            
            
            
            fontPut(&STR, -1);
            
            wstream++;
        }
        pCur = font.pCur;
        n = ((((u_int) pCur - (u_int) pgtag2) - 16) / 8) / 10;
        if (n == 0) {
            pCur -= 2;
        } else {
            *pgtag2 |= n;
        }
    }


    
    if (bbnum) {
        ptag = pCur;
        *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 12);
        *pCur++ =  GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ3, SCE_GS_RGBAQ, SCE_GS_XYZ2, SCE_GS_XYZ2, SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_XYZ2);
        for (i = 0; i < bbnum; i++) {
            fstream = bbox[i];
            a1      = fstream->rgb_u >> 24;
            a1      = (alp * (a1 * 160) >> 14) << 24;
            x       = fstream->x + 16 + font.base_x;
            
            
            
            
            y       = fstream->y + 48 + font.base_y;
            
            u       = fstream->u - 32 + font.base_x;
            
            
            
            v       = (y + fstream->h) - 64;
            
            *pCur++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, /* gouraud */ SCE_GS_TRUE, 0, 0, /* alpha blending */ SCE_GS_TRUE, 0, 0, 0, 0);
            *pCur++ = FONT_COLOR_ALPHA(fstream->rgb_u, a1);
            *pCur++ = SCE_GS_SET_XYZ3(x, y, z);
            *pCur++ = SCE_GS_SET_XYZ3(u, y, z);
            *pCur++ = FONT_COLOR_ALPHA(fstream->rgb_d, a1);
            *pCur++ = SCE_GS_SET_XYZ2(x, v, z);
            *pCur++ = SCE_GS_SET_XYZ2(u, v, z);
            *pCur++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 0, 0, 0, SCE_GS_TRUE /* alpha blend */, 0, 0, 0, 0);
            sn = ((u_int) fstream->rgb_d >> 24) & 0xFF;
            if (sn < 4) {
                *pCur++ = (font.rgb_s[sn]) | a1;
            } else {
                *pCur++ = 0;
            }
            *pCur++ = SCE_GS_SET_XYZ3(x + 16, v, z);
            *pCur++ = SCE_GS_SET_XYZ2(u, v, z);
            *pCur++ = SCE_GS_SET_XYZ3(u, y + 16, z);
        }
        ptag[0] |= (((((u_int) pCur - (u_int) ptag) - 16) / 8) / 12);
        if ((u_int) pCur & 0xF) *pCur++ = 0;
    }
    
    
    
    if (hlnum) {
        ptag = pCur;
        *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 7);
        *pCur++ = GIF_REGLIST(SCE_GS_PRIM, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2, SCE_GS_RGBAQ, SCE_GS_XYZ3, SCE_GS_XYZ2);
        for (i = 0; i < hlnum; i++) {
            fstream = hline[i];
            a1 = fstream->rgb_u >> 24;
            a1 = (((u_int) a1) * alp * 10) / 1024;
            if (a1 > 255) a1 = 255;
            
            x = fstream->x + font.base_x;
            
            
            
            
            y = fstream->y + 48 + font.base_y;
            
            u = fstream->u + font.base_y; // @weird adding y to u?
            *pCur++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, SCE_GS_TRUE /* alpha blending */, 0, 0, 0, 0);
            if (fstream->rgb_d < 4) {
                *pCur++ = (font.rgb_s[fstream->rgb_d]) | (a1 << 24);
            } else {
                *pCur++ = 0;
            }
            *pCur++ = SCE_GS_SET_XYZ3(x + 16, y + 32, z);
            *pCur++ = SCE_GS_SET_XYZ2(u + 16, y + 48, z);
            *pCur++ = (fstream->rgb_u & 0xFFFFFF) | (a1 << 24);
            *pCur++ = SCE_GS_SET_XYZ3(x, y, z);
            *pCur++ = SCE_GS_SET_XYZ2(u, y + 32, z);
        }
        ptag[0] |= (((((u_int) pCur - (u_int) ptag) - 16) / 8) / 7);
        if ((u_int) pCur & 0xF) *pCur++ = 0;

    }
    

    n =  ((int) pCur - (int) pui) / 16;
    *pui = ((n - 1) | DMAend);
    pui += 3;
    *pui = (n - 1) | DMAcall;
    if (gn) *pgtag |= gn;
    spack.pk_last = (u_long*) pCur;
    return MAIN_RAM_POINTER(ppos);
}

#undef FONT_COLOR_ALPHA

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPut);

void fontPutSelectBar(void) {
    /* v0 */ int x0; /* v0 */ int y0; /* v0 */ int x1; /* v0 */ int y1; /* v0 */ int z;  /* v0 */ int a;
    /* s0 */ u_long* pCur = font.pCur;

    x0 = FP16(font.sel_xl) + font.base_x;
    x1 = FP16(font.sel_xr) + font.base_x;
    y0 = FP16(font.sel_yu[font.sel_now] + 1) + font.base_y;
    y1 = FP16(font.sel_yd[font.sel_now] + 1) + font.base_y;
    z = font.base_z;
    fontBarBlink();
    if (font.bar_blink > 0.5f) {
        a = 64.0f * ((1.0f - font.bar_blink) / 0.5f);
    } else {
        a = 64.0f * (font.bar_blink / 0.5f);
    }

    
    
    
    *pCur++ = SCE_GIF_SET_TAG(3, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, /* Alpha blend */ SCE_GS_TRUE, 0, 0, 0, 0), SCE_GIF_PACKED, 1);
    
    
    *pCur++ = SCE_GIF_PACKED_AD;
    *pCur++ = SCE_GS_SET_ALPHA_1(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    *pCur++ = SCE_GS_ALPHA_1;
    *pCur++ = SCE_GS_SET_TEST_1(SCE_GS_FALSE, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_KEEP, SCE_GS_FALSE, 0, SCE_GS_TRUE, SCE_GS_ZALWAYS);
    *pCur++ = SCE_GS_TEST_1;
    *pCur++ = SCE_GS_SET_PABE(SCE_GS_FALSE);
    *pCur++ = SCE_GS_PABE;
    
    
    
    
    
    
    
    
    
    
    *pCur++ = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_FALSE, NULL, SCE_GIF_REGLIST, 3);
    *pCur++ = GIF_REG(SCE_GS_RGBAQ, 0) | GIF_REG(SCE_GS_XYZ2, 1) | GIF_REG(SCE_GS_XYZ2, 2);
    *pCur++ = SCE_GS_SET_RGBAQ(16, 32, 192, a + 16, 0);
    *pCur++ = shFastSetXyz(x0, y0, z);
    *pCur++ = shFastSetXyz(x1, y1, z);
    *pCur++ = 0;
    
    font.pCur = pCur;
}

void fontPutYesNoSelectBar(void) {
    /* v0 */ int x0; /* v0 */ int y0; /* v0 */ int x1; /* v0 */ int y1; /* v0 */ int z;  /* v0 */ int a;
    /* s0 */ u_long* pCur = font.pCur;
    if (font.sel_now == 0) {
        x0 = X_COORD(264.0);
    } else {
        x0 = X_COORD(376.0);
    }
    x0 += font.base_x;
    x1 = x0 + FP16(font.sel_yu[1] / 2 + 4);
    x0 -= FP16(font.sel_yu[1] / 2 + 4);
    y0 = FP16(font.sel_yu[0] + 1) + font.base_y;
    y1 = FP16(font.sel_yd[0] + 1) + font.base_y;
    z = font.base_z;
    fontBarBlink();
    if (font.bar_blink > 0.5f) {
        a = 64.0f * ((1.0f - font.bar_blink) / 0.5f);
    } else {
        a = 64.0f * (font.bar_blink / 0.5f);
    }

    
    
    
    *pCur++ = SCE_GIF_SET_TAG(3, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, /* Alpha blend */ SCE_GS_TRUE, 0, 0, 0, 0), SCE_GIF_PACKED, 1);
    
    
    *pCur++ = SCE_GIF_PACKED_AD;
    *pCur++ = SCE_GS_SET_ALPHA_1(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    *pCur++ = SCE_GS_ALPHA_1;
    *pCur++ = SCE_GS_SET_TEST_1(SCE_GS_FALSE, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_KEEP, SCE_GS_FALSE, 0, SCE_GS_TRUE, SCE_GS_ZALWAYS);
    *pCur++ = SCE_GS_TEST_1;
    *pCur++ = SCE_GS_SET_PABE(SCE_GS_FALSE);
    *pCur++ = SCE_GS_PABE;
    
    
    
    
    
    
    
    
    
    
    *pCur++ = SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_FALSE, NULL, SCE_GIF_REGLIST, 3);
    *pCur++ = GIF_REG(SCE_GS_RGBAQ, 0) | GIF_REG(SCE_GS_XYZ2, 1) | GIF_REG(SCE_GS_XYZ2, 2);
    *pCur++ = SCE_GS_SET_RGBAQ(16, 32, 192, a + 16, 0);
    *pCur++ = shFastSetXyz(x0, y0, z);
    *pCur++ = shFastSetXyz(x1, y1, z);
    *pCur++ = 0;
    
    font.pCur = pCur;
}

void* fontTexLoad(int texadr, int clutadr) {
    font_dma_data[0x04] = SCE_GS_SET_BITBLTBUF(0, 0, SCE_GS_PSMCT32, texadr, 512 / 64, SCE_GS_PSMT4);
    font_dma_data[0x14] = SCE_GS_SET_BITBLTBUF(0, 0, SCE_GS_PSMCT32, clutadr, 64 / 64, SCE_GS_PSMCT32);
    font.tex0 = SCE_GS_SET_TEX0(texadr, 512 / 64, SCE_GS_PSMT4, 9 /* 512 */, 9 /* 512 */, SCE_GS_TRUE, SCE_GS_MODULATE, clutadr, SCE_GS_PSMCT32, SCE_GS_FALSE, 0, 1);

    return font_dma_data;
}

void* fontAfterEnv(void) {
    return &font_after_env;
}

void fontEachTurn() {
    if (!font.tex0)
        return;
    if (font.prl_count) {
        fontPreload();
    } 
    else if (font.bottom < 0x190) {
        fontLoad(++font.preload);
    }

    if (font.flag & 2) {
        font.flag &= ~2;
    } else if (!(font.flag & 0x20)) {
        if ((short) font.sel_max == -1) {
            if (shPadTrigger(0, 0x200)) {
                fontSelectUp();
            }
            if (shPadTrigger(0, 0x100)) {
                fontSelectDown();
            }
        } else {
            if (shPadRepeat(0, 0x400)) {
                fontSelectUp();
            }
            if (shPadRepeat(0, 0x800)) {
                fontSelectDown();
            }
        }
        if (shPadTrigger(0, key_config.enter)) {
            fontPushButton();
        }
        if (shPadTrigger(0, key_config.cancel)) {
            fontPushButton2();
        }
    }

    if (font.wait_type & 7 && font.wait_type != 4) {
        if (font.wait_count > 0 && !(font.flag & 0x10)) {
            font.wait_count = font.wait_count - (short) shGetDF();
        }
        if (font.wait_count == 0) {
            if (font.wait_type & 8) {
                font.st_num = 0;
                font.sel_max = 0;
                font.wait_type = 0;
                return;
            }
            fontNextMessage();
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/Font/font", fontPreload);

void fontSetMes(int num, u_short* str) {
    
    if ((num < 0) || (9 < num)) {
        printf("fontSetMes: Illegal number!\n");
        num = 0;
    }
    fontCopyMessage(font.mes_v[num],str);

}

void fontCopyMessage(u_short* pto, u_short* pfrom) {
    u_short n;
    do {
        n = *pfrom++;
        *pto++ = n;
    } while (n != 0xffff);
}

void fontPushButton(void) {
    if (font.wait_type == 4) {
        font.wait_type = 5;
        font.st_num = 0;
    
    } else if (((font.wait_type & 7) != 2) &&
               !(font.flag & 0x10)) { // @note: macro?       
        font.wait_count = 0;
    
    }


}

void fontPushButton2(void) {
    if (((font.wait_type & 7) != 2) &&
        !(font.flag & 0x10)) {
        font.wait_count = 0;
    }



}

void fontSelectUp(void) {
    if (font.wait_type == 4) {
        SeCall(10000, 1.0, 0);
        if (font.sel_max == -1) {
            font.sel_now = 0;
        }                   
        else if (--font.sel_now < 0) font.sel_now = font.sel_max - 1;
                    
    }
}

void fontSelectDown(void) {
    if (font.wait_type == 4) {
        SeCall(10000, 1.0, 0);
        if (font.sel_max == -1) {
            font.sel_now = 1;
        }                      
        else if (++font.sel_now >= font.sel_max)  font.sel_now = 0;
                   
    }
}

u_short* fontGetMesAdr(u_short* str, u_short num) {
    if (str == NULL) {
        return NULL;
    }
    if (num >= str[0]) {
        printf("message number over! (%d/%d)\n", num, *str);
        return NULL;
    }
    return str + str[num + 1];
}

void fontMessageNum(u_short* str, u_short num) {
    fontMessage(fontGetMesAdr(str, num));
}

void fontMessage(u_short* str)  {
    if (str == 0) {
        font.mes_str_now = 0;
        return;
    }
    font.mes_str = str;
    UNSET_BIT(font.flag, 0);
    fontNextMessage();
    if ((font.prl_count == 0) && (font.wait_type > 0) && (font.wait_type < 8)) {
        font.prl_str = font.mes_str;
        font.prl_count = 1;
        UNSET_BIT(font.flag, 6);
    }
}

void fontNextMessage(void) {
    u_int wm; // r5
    
    font.st_num = 0;
    if (GET_BIT(font.flag, 0)) {
        font.mes_str_now = NULL;
        return;
    }
    fontSetColor(0);
    UNSET_BIT(font.flag, 3);
    font.mes_str_now = font.mes_str;
    wm = fontPrintStrMain(&font.mes_str, 0);
    if (font.sel_max) {
        font.wait_type = 4;
        font.wait_count = -1;
    } else {
        font.wait_type = wm >> 12;
        if ((font.wait_type & 7) == 1 || (font.wait_type & 7) == 0) {
            font.wait_count = -1;
        } else {
            font.wait_count = (((wm & 0xFFF) * 0x3C) / 60);
        }
    }
    SET_BIT(font.flag, 1);
}

int fontGetStatus(void) {
    if (font.wait_type == 5) {
        return font.sel_now;
    }
    return font.st_num == 0 ? -2 : -1;
}

void fontWide(u_short w, u_short h) {
    SET_BIT(font.flag, 10);
    font.wide_w = w;
    font.wide_h = h;
}

void fontAllCenterOn(void) {
    SET_BIT(font.flag, 8); // 0x100
}

void fontAllCenterOff(void) {
    UNSET_BIT(font.flag, 8); // 0x100
}

INCLUDE_ASM("asm/nonmatchings/Font/font", fontAllCenter2On);

INCLUDE_ASM("asm/nonmatchings/Font/font", fontAllCenter2Off);

void fontShadowOff(void) {
    if (font.shadow_now < 4) {
        font.shadow_now += 4;
    }
}

void fontCrushOn(void) {
    font.fonttype = 1;
}

void fontCrushOff(void) {
    font.fonttype = 0;
}

INCLUDE_ASM("asm/nonmatchings/Font/font", mfontClear);

#line 3166
u_long128* mfontFlush(void) {
    int i, z, n;
    u_short x, y, w, h, bx, by, u, v;
    u_long* pCur;
    u_long128* ptop, *ppos;
    int base;
    u_int* pui;
    MFONT_STREAM_DATA* fstream;


    
    if ((font.flag & (1 << 11)) || (font.m_st_num == 0)) {
        pCur = SPACK_LAST_ALIGN();
        pui  = (u_int*) MAIN_RAM_POINTER(pCur);
        *pCur++ = DMAend;
        *pCur++ = 0;
        spack.pk_last = pCur;
        return pui;
    }
    ptop = ppos = (u_long128*) (pui = (u_int*) SPACK_LAST_ALIGN());
    base = 0;
    pCur = (u_long*) SCRATCHPAD_START;
    fstream = font.m_stream;
    z = font.m_base_z;
    bx = font.m_base_x;
    by = font.m_base_y;
    w = font.m_w * 8;
    h = font.m_h * 8;
    
    spkDmaWaittoSPR(0);
    spkDmaWaitfromSPR(0);
    
    SyncDCache(ptop = MAIN_RAM_POINTER(pui), spack.packet + 0x8000);
    
    InvalidDCache(MAIN_RAM_POINTER(pui), spack.packet + 0x8000);
    
    
    
    *pCur++ = 0;
    
    *pCur++ = 0;

    *pCur++ =  SCE_GIF_SET_TAG(9, SCE_GS_FALSE, SCE_GS_TRUE, 
                               SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, SCE_GS_TRUE /* texture mapping */, 0, SCE_GS_TRUE /* alpha blending */, 0, SCE_GS_TRUE /* uv */, 0, 0), SCE_GIF_PACKED, 1);
    *pCur++ = SCE_GIF_PACKED_AD;

    *pCur++ = 0;
    *pCur++ = SCE_GS_TEXFLUSH;
    *pCur++ = font.tex0;
    *pCur++ = SCE_GS_TEX0_1;
    *pCur++ = SCE_GS_SET_CLAMP(/* wms */ SCE_GS_CLAMP, /* wmt */ SCE_GS_CLAMP, 0, 0, 0, 0);
    *pCur++ = SCE_GS_CLAMP_1;
    *pCur++ = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, /* b */ SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, /* d */ SCE_GS_ALPHA_CD, 0);
    *pCur++ = SCE_GS_ALPHA_1;
    *pCur++ = SCE_GS_SET_TEST_1(SCE_GS_FALSE, SCE_GS_ALPHA_NEVER, 0, SCE_GS_AFAIL_KEEP, SCE_GS_FALSE, 0, SCE_GS_TRUE, SCE_GS_ZALWAYS);
    *pCur++ = SCE_GS_TEST_1;
    *pCur++ = SCE_GS_SET_TEX1(0, 0, SCE_GS_NEAREST, SCE_GS_NEAREST, 0, 0, 0);
    *pCur++ = SCE_GS_TEX1_1;
    *pCur++ = SCE_GS_SET_ZBUF(917504 / 2048, SCE_GS_PSMZ16S, SCE_GS_TRUE);
    *pCur++ = SCE_GS_ZBUF_1;
    *pCur++ = SCE_GS_SET_COLCLAMP(SCE_GS_TRUE);
    *pCur++ = SCE_GS_COLCLAMP;
    if (font.flag & (1 << 12)) { 
        *pCur++ = font.m_rgba;
    } else { 
        *pCur++ = font.m_rgba | 0xff000000;
    }
    *pCur++ = 1;
    
    *pCur++ = SCE_GIF_SET_TAG(0, SCE_GS_TRUE, SCE_GS_FALSE, 0, SCE_GIF_REGLIST, 4);
    *pCur++ = GIF_REGLIST(SCE_GS_UV, SCE_GS_XYZ3, SCE_GS_UV, SCE_GS_XYZ2);
    
    for (i = font.m_st_num; i > 0; i--) {
        if ((u_int) pCur == (base + SCRATCHPAD_START + FONT_PAGE_SIZE)) {
            spkDmafromSPR(FONT_PAGE_SIZE / 16, base, (void*) ppos);
            ppos += FONT_PAGE_SIZE / sizeof(*ppos);
            base ^= FONT_PAGE_SIZE;
            pCur = FONT_CIRCULAR_BUFFER_START(base);
        }
        x = bx + fstream->x;
        y = by + fstream->y;
        u = fstream->u;
        v = fstream->v;
        *pCur++ = SH_GIF_SET_UV(u, v);
        *pCur++ = shFastSetXyz(x, y, z);
        *pCur++ = SH_GIF_SET_UV(u + 8, v + 8);
        *pCur++ = shFastSetXyz(x + w, y + h, z);
        fstream++;
    }
    n = (u_int) ((u_int) pCur - (base + SCRATCHPAD_START)) / 16;
    if (n > 0) {
        spkDmafromSPR(n, base, ppos);
        ppos += n;
    }
    
    n =  ((u_int) ppos - (u_int) pui) / 16;
    spkDmaWaitfromSPR(0);
    if (n < 13) {
        *pui = DMAend;
        spack.pk_last++;
        return pui;
    }
    pui[0] = (n - 1) | DMAend;
    
    pui[3] = (n - 1) | DMAcall;
    pui[44] |= ((n - 12) / 2);
    spack.pk_last = (u_long*) ppos;
    return MAIN_RAM_POINTER(pui);
}
