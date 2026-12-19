#ifndef SH2GFW_PACKETVU_H
#define SH2GFW_PACKETVU_H

#include "GFW/sh2gfw_structs.h"

/* @todo: what does this actually do? */
#define PACK_ABE_TFX(abe, tfx) ((((abe) & 0xF) << 0x14) | (((tfx) & 0xF) << 0x10))

int sh2gfw_get_VuBase(int execaddr);

int sh2gfw_get_VuOffset(int execaddr);

void sh2gfw_Init_VuCounter(void);

int sh2gfw_Check_VuCounter(int vc);

int sh2gfw_GetVuKick_Addr(int execaddr);

int sh2gfw_GetVuKick_Addr2(int execaddr);

void sh2gfw_init_VU_PARAMS(sh2gfw_VU_PARMS* VU_PARMS);

void sh2gfw_allinit_lightenv(LightEnv* slv);

void sh2gfw_set_GSREGS2Vu(sh2gfw_VU_PARMS* vupam);

int sh2gfw_set_VuSend(void* pT, sh2gfw_GIFTAG_HEAD* pGH, sh2gfw_VU_HEAD* vuh, int* exec, union Q_WORDDATA** ppqwd);

int sh2gfw_get_VUmode(int light_mode, int tfx, sh2gfw_GIFTAG_HEAD* pGIF_H, sh2gfw_VU_HEAD* pVU_H);

int sh2gfw_Change_VUmode(u_int light_mode, u_int vuid, u_int* baseaddr, u_int* offsetaddr);

#endif // SH2GFW_PACKETVU_H
