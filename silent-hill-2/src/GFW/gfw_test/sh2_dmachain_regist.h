#ifndef SH2_DMACHAIN_REGIST_H
#define SH2_DMACHAIN_REGIST_H

void sh2gfw_registDrawTag(Q_WORDDATA** ppqwd, u_int addr, u_int tagtail, u_int itnum);
void sh2gfw_setEND_chain(Q_WORDDATA** ppqwd);
void kari_sh2gfw_VUMICRO_registchain(Q_WORDDATA** ppcurr);
void sh2gfw_VUMATIRICES_registchain(sh2gfw_VU_PARMS* VU1_PARMS, Q_WORDDATA** ppcurr);
void sh2gfw_VUGSREGS_registchain(sh2gfw_VU_PARMS* VU1_PARMS, Q_WORDDATA** ppcurr);
void sh2gfw_regist_BLOCKMATRICES(sh2gfw_BLOCK_MAN* pB_man, Q_WORDDATA** ppqwd);
void sh2gfw_regist_BLOCKLIGHTS(sh2gfw_BLOCK_MAN* pB_man, Q_WORDDATA** ppqwd);

#endif // SH2_DMACHAIN_REGIST_H
