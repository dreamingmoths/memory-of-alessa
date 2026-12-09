#ifndef SH2GFW_SYNCDBG_H
#define SH2GFW_SYNCDBG_H

#define CHARACTER_DRAW_PERF_MD       3
#define DRAW_MAIN_PERF_MD            8
#define ANIME_PERF_MD                10
#define COLLISION_PERF_MD            12
#define BATTLE_PERF_MD               13

void sh2gfw_Init_AllVertCounter(void);

void sh2gfw_Incliment_VertNumIndices(void);

void sh2gfw_Add_SemiTransVertNum(int num /* r2 */);

void sh2gfw_Add_VertexNum(int num /* r2 */);

void sh2gfw_init_Perf(void);

void sh2gfw_Store_Perf2(int count /* r2 */, int md /* r2 */);

#endif // SH2GFW_SYNCDBG_H
