#include "sh2_common.h"

int one_block_tupk = 0; // size: 0x4, address: 0xE4E6A0
int one_block_gpk  = 0; // size: 0x4, address: 0xE4E6A8

Q_WORDDATA areabuf[2][17664] __attribute__((aligned(128))); // size: 0x8A000, address: 0xF04700
Q_WORDDATA SemiTrans_Packet_Buffer[5][2048]; // size: 0x28000, address: 0xEDC6C0
Q_WORDDATA BLOCK_TEXUNIT_PACK[5][1024]; // size: 0x14000, address: 0xEC86C0
Q_WORDDATA GEOM_PACK[5][6144]; // size: 0x78000, address: 0xE506C0
Q_WORDDATA BLOCK_MAIN_PACK[512]; // size: 0x2000, address: 0xE4E6C0
static Q_WORDDATA sh2gfw_packet_Poly_SemiTrans_qword;

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Get_BTADDR);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Get_PKTADDR);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Get_BGAREABUF);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Get_TransLocalBuf);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Get_BLOCKmainPack);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Get_SemiTransPKADDR);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_DBG_packsize);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_parse_HEAD);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_parse_global);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_parse_SemiTransTex);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_parse_local);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", TransFormTileNo);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_packet_Poly_GlobalTexUsing);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_packet_Poly_LocalTexUsing);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_packet_Poly_SemiTrans);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_Set_SpecularAlpha);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", PacketGIF_Pre);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", PacketGIF_Post);

INCLUDE_ASM("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", sh2gfw_init_zeroQ_BMAN);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @68_0x0038F5F0);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @69_0x0038F620);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @70_0x0038F640);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @71_0x0038F670);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @89_0x0038F688);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @90_0x0038F6A0);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @131_0x0038F6C0);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @132_0x0038F6E0);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @133_0x0038F700);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @353_0x0038F720);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @354_0x0038F740);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @355_0x0038F770);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @385);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @386);

INCLUDE_RODATA("asm/nonmatchings/GFW/sh2gfw_parse_and_packet", @408);
