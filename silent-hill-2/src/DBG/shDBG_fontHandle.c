#include "sh2_common.h"

#include "gs.h"
#include "sce/libgraph.h"

#include "DBG/dbg_font8.h"

#include "GFW/sh2gfw_macros.h"
#include "GFW/sh2_GsAllEnv.h"
#include "GFW/sh2_DrawEnvData.h"

typedef struct shDBG_font_Packet {
    // total size: 0x40150
    Q_WORDDATA* Qtail; // offset 0x0, size 0x4
    Q_WORDDATA* QKick; // offset 0x4, size 0x4
    Q_WORDDATA* QAddr; // offset 0x8, size 0x4
    Q_WORDDATA* Q; // offset 0xC, size 0x4
    Q_WORDDATA dbg_font_env[16]; // offset 0x10, size 0x100
    Q_WORDDATA ret_font_packet[4]; // offset 0x110, size 0x40
    Q_WORDDATA dbg_font_packet[16384]; // offset 0x150, size 0x40000
} shDBG_font_Packet;
extern shDBG_font_Packet sh_DBGFontPacket; // size: 0x40150, address: 0x11765C0

shDBG_font_Packet sh_DBGFontPacket;

#line 56
void shDBG_font_init(void) {
    sh_DBGFontPacket.Qtail = sh_DBGFontPacket.dbg_font_packet;


    
}

#line 95
void shDBG_InitFontEnv(void) {
    Q_WORDDATA* qwd = sh_DBGFontPacket.dbg_font_env;
    int id = 0;
    
    SET_DMATAG(qwd, id, DMAcnt | 7, 0, 0, SCE_VIF1_SET_DIRECT(7, 0));
    
    SET_GIFTAG(qwd, id, SCE_GIF_SET_TAG(6, SCE_GS_TRUE, 0, 0, SCE_GIF_PACKED, 1), SCE_GIF_PACKED_AD);
    SET_ADDRESS_DATA(qwd, id, SCE_GS_TEXFLUSH, 0);
    
    
    
    
    
    
    
    
    
    SET_ADDRESS_DATA(qwd, id, SCE_GS_TEST_1, SCE_GS_SET_TEST(SCE_GS_TRUE, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, SCE_GS_TRUE, SCE_GS_DEPTH_ALWAYS));
    
    
    
    
    SET_ADDRESS_DATA(qwd, id, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(0xE0000 / 2048, SCE_GS_PSMZ16S, SCE_GS_TRUE));
    
    
    
    
    
    
    
    SET_ADDRESS_DATA(qwd, id, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0x2DF400 / 64 , 128 / 64, SCE_GS_PSMT4, 7 /* 128 */, 6 /* 64 */, SH_GS_RGBA, SCE_GS_MODULATE, 0x37CC, SCE_GS_PSMCT32, SH_GS_CSM1, 0, 1));

    
    
    SET_QWORD_U64(&qwd[id], 0, 0x14);
    id++;
    
    
    SET_ADDRESS_DATA(qwd, id, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(128, 128, 128, 128, 0x3f800000 /* 1.0f */));
    
    
    
    
    
    qwd[8].ui32[0] = DMAnext; qwd[8].ui32[1] = (u32) sh_DBGFontPacket.dbg_font_packet; qwd[8].ul64[1] = 0;
    
    
    
    qwd = sh_DBGFontPacket.ret_font_packet;
    
    sh2gfw_setREF_tagchain(&qwd, shGs_AllEnv.DefaultEnv);
    
    
    qwd[0].ui32[0] = DMAend; qwd[0].ui32[1] = 0; qwd[0].ul64[1] = 0;










    
}

#line 244
void _shDBG_print_string(s_char* st, int ix, int iy) {
    Q_WORDDATA* qwd;
    int code;
    int ix2;
    int num = 0, id = 0;
    
    qwd = sh_DBGFontPacket.Qtail;
    
    ix *= 0x10;
    
    ix2 = ix + 0x80;

    
    qwd++;
    while (*st) {
        num++;
        code = (u_char) *st++ - 0x20;
        
        qwd->ul64[0] =  SCE_GIF_SET_TAG(1, SCE_GS_TRUE, SCE_GS_TRUE, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, SCE_GS_FALSE /* alpha blending */, 0, 1, 0, 0), SCE_GIF_PACKED, 4);
        
        qwd++->ul64[1] =  GIF_REGLIST(SCE_GS_UV, SCE_GS_XYZ2, SCE_GS_UV, SCE_GS_XYZ2);
        
        WRITE_QWORD_U64(qwd, SH_GIF_PACK_UV(dbg_font_uv[code][0], dbg_font_uv[code][1]), 0);





        WRITE_QWORD_U64(qwd, SH_GIF_PACK_XY((ix + 0x7000), ((iy << 4) + 0x7000)), 0x10);

        WRITE_QWORD_U64(qwd, SH_GIF_PACK_UV(dbg_font_uv[code][2], dbg_font_uv[code][3]), 0);

        
        
        
        
        WRITE_QWORD_U64(qwd, SH_GIF_PACK_XY((ix2+0x7000), ((iy << 4u) + 0x7080)), 0x10);

        ix = ix2;
        ix2 += 0x80;
    }

    SET_QWORD_U32(sh_DBGFontPacket.Qtail, id, num * 5 | DMAcnt, 0, 0, num * 5 | DMAcall);
    sh_DBGFontPacket.Qtail = qwd;
    
    
    
    
    ASSERT((sh_DBGFontPacket.Qtail - &sh_DBGFontPacket.dbg_font_packet[0])<64*DBG_FONT_KB);

}

#line 298
void shDBG_print_string(s_char* st, int ix, int iy) {
    if (dbSwitchSysPadPort()) {
        /* print when debug flag is enabled */
        dbfntlocate(ix, iy);
        dbfntprint(st);
    }
    #line 307
}

#ifdef NEVER
void shDBG_font_PrintDrawAll(void) {
    if (Env_ctl.stat_ctl_2.uc8[0] != 4) {
        (sh_DBGFontPacket.Qtail)->ui32[0] = DMAnext;
        (sh_DBGFontPacket.Qtail)->ui32[1] = (u_int) &sh_DBGFontPacket.ret_font_packet;
        (sh_DBGFontPacket.Qtail)->ul64[1] = 0;
        d1cSend(sh_DBGFontPacket.dbg_font_env);
    }
}
#endif
