#include "sh2_common.h"

#include "vec.h"

#include "sce/libvu0.h"

#include "Chacter/character.h"
#include "Chacter/chara_list.h"
#include "Chacter/m3_sc.h"
#include "Chacter/m3_bos.h"

#include "Enemy/en_bos.h"

static int EnemyBOSInit(SubCharacter* this /* @note not in dwarf */);
static void EnemyBOSFunction(struct SubCharacter* this);

static int dbos_anime_adr_list[21] = {
    0,      242004, 252176, 268396, 281256, 290012, 129960, 
    242004, 252392, 273196, 289968, 310532, 242004, 254384, 
    269596, 279456, 291596, 242004, 250568, 268060, 286752
};

static const AnimeInfo bos_anim[10] = {
    {0},
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_01),
        /* .frame = */ 59,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 58,
        /* .loop  = */ 1,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_02),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 59,
        /* .end   = */ 73,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_03),
        /* .frame = */ 15,
        /* .speed = */ 1024,
        /* .start = */ 74,
        /* .end   = */ 88,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_04),
        /* .frame = */ 24,
        /* .speed = */ 2048,
        /* .start = */ 89,
        /* .end   = */ 112,
        /* .loop  = */ 1,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_05),
        /* .frame = */ 24,
        /* .speed = */ 2048,
        /* .start = */ 113,
        /* .end   = */ 136,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_06),
        /* .frame = */ 9,
        /* .speed = */ 2048,
        /* .start = */ 137,
        /* .end   = */ 145,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_07),
        /* .frame = */ 27,
        /* .speed = */ 2048,
        /* .start = */ 146,
        /* .end   = */ 172,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_08),
        /* .frame = */ 24,
        /* .speed = */ 2048,
        /* .start = */ 173,
        /* .end   = */ 196,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_PLAY_ANIM(EnBOSPlayAnim_09),
        /* .frame = */ 31,
        /* .speed = */ 2048,
        /* .start = */ 197,
        /* .end   = */ 227,
        /* .loop  = */ 1,
        /* .pad   = */ 0,
    }
};

static const AnimeInfo d_bos_anim[21] = {
    {0},
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_01),
        /* .frame = */ 401,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 400,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_02),
        /* .frame = */ 653,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 652,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_03),
        /* .frame = */ 513,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 512,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_04),
        /* .frame = */ 342,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 341,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_05),
        /* .frame = */ 188,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 187,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_06),
        /* .frame = */ 399,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 398,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_07),
        /* .frame = */ 410,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 409,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_08),
        /* .frame = */ 844,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 843,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_09),
        /* .frame = */ 676,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 675,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_10),
        /* .frame = */ 834,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 833,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_11),
        /* .frame = */ 188,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 187,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_12),
        /* .frame = */ 493,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 492,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_13),
        /* .frame = */ 611,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 610,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_14),
        /* .frame = */ 388,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 387,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_15),
        /* .frame = */ 483,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 482,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_16),
        /* .frame = */ 188,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 187,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_17),
        /* .frame = */ 334,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 333,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_18),
        /* .frame = */ 706,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 705,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_19),
        /* .frame = */ 756,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 755,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ BOS_DRAMA_ANIM(EnBOSDramaAnim_20),
        /* .frame = */ 188,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 188,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    }
};

#line 81
static int EnemyBOSInit(SubCharacter* this /* @note not in dwarf */) {
    return 0;
}

#line 95
static void EnemyBOSFunction(SubCharacter* this) {
    sceVu0FVECTOR pos, rot;
    EnLOCAL_DATA* dp;
    
    switch (this->step) {
        case 0:



            #line 105
            shVectorCopy(pos, (float*) &this->pos);
            shVectorCopy(rot, (float*) &this->rot);
            
            
            #line 110
            EnemyBOSInit(this);
            
            if (!PlayerNowDemoEventMode()) {
                // initialize enemy
                SCAnimeTypeSwitch(this, 1);
                
                shCharacterEnemyBOSAnimeSetP(this, BOS_PLAY_ANIM(EnBOSPlayAnim_01), 1);








                #line 126
                if (this->status & (1 << SCP_STATUS_BIT_ANIME_TYPE)) {
                    #line 128
                    // initialize enemy pointer
                    if ((dp = enEntryEnemy(EnKIND_BOS))) {
                        this->enemy_p = dp;
                        enInitData(dp, this);
                    } else {
                        this->enemy_p = NULL;
                    }
                }
            }
            
            shVectorCopy((float*) &this->pos, pos);
            shVectorCopy((float*) &this->rot, rot);
            
            this->step++;
        
            /* fallthrough */
            /*    ...      */
        
        case 1:
            return;
    }
}

#line 165
void shCharacterSetEnemyBOSLow(SubCharacter* scp) {
    shCharacterSetFunction(scp, EnemyBOSFunction);
}

#line 180
int shCharacterEnemyBOSAnimeSet(SubCharacter* scp, int anime_id) {
    AnimeInfo* aip; // r2

    if (shCharacterGetModelID(scp) == EN_BOS_CHARA_KIND) {
        SCAnimeTypeSwitch(scp, 0);
        aip = (AnimeInfo*) &d_bos_anim[anime_id - BOS_DRAMA_ANIM_START];
        shCharacterAnimeSet(
            scp,
            0,
            2,
            aip,
            dbos_anime_adr_list[anime_id - BOS_DRAMA_ANIM_START] + (int) shCharacterGetAnimeAdrForDrama(scp, anime_id - BOS_DRAMA_ANIM_START)
        );
        return 0;
    }
    return -1;
}

#line 211
int shCharacterEnemyBOSAnimeSetP(SubCharacter* scp, int anime_id, int comp) {
    AnimeInfo* aip; // r18

    if (shCharacterGetModelID(scp) == EN_BOS_CHARA_KIND) {
        aip = (AnimeInfo*) &bos_anim[anime_id - BOS_PLAY_ANIM_START];
        shCharacterAnimeSet(scp, 0, (s_char) (comp == 1 ? 4 : 2), aip, (int) shCharacterGetAnimeAdrForPlay(scp));
        return 0;
    }
    return -1;
}

#line 240
void shGetEnemyBOSAttackPos(SubCharacter* scp, sceVu0FVECTOR s_pos, sceVu0FVECTOR s_vec, u_short atk) {
    sceVu0FVECTOR pos0; // r29+0x40
    sceVu0FVECTOR pos1; // r29+0x50
    sceVu0FVECTOR vec; // r29+0x60
    Matrix4 lw_mat; // r29+0x70
    Matrix4 mat; // r29+0xB0
    int i; // r3
    int sk_num; // r4
    sceVu0FVECTOR wep_range = { 500.0f, 0.0f, 0.0f, 0.0f }; // r29+0xF0
    shSkelton* stp; // r16

    lw_mat.d = scp->mat;
    stp = scp->sk_top;

    if (atk == 62 || atk == 63) {
        s_pos[0] = sh2jms.player->pos.x;
        s_pos[1] = sh2jms.player->pos.y - 1000.0f;
        s_pos[2] = sh2jms.player->pos.z;
        s_pos[3] = 1.0f;
        s_vec[0] = 0.0f;
        s_vec[1] = 1.0f;
        s_vec[2] = 0.0f;
        s_vec[3] = 1.0f;
        return;
    }
    
    sk_num = 44;
    
    for (i = 0; i < sk_num; i++)
        stp = stp->next;


    mat = stp->src_m;
    pos0[0] = stp->src_m.d[3][0];
    pos0[1] = stp->src_m.d[3][1];
    pos0[2] = stp->src_m.d[3][2];
    pos0[3] = stp->src_m.d[3][3];
    mat.d[3][0] = 0.0f;
    mat.d[3][3] = 1.0f;
   
    sceVu0ApplyMatrix(pos0, (sceVu0FVECTOR*) &lw_mat, pos0);
    shVectorCopy(s_pos, pos0);
    
    
    sceVu0ApplyMatrix(pos1, (sceVu0FVECTOR*) &mat, wep_range);
    pos1[0] += stp->src_m.d[3][0];
    pos1[1] += stp->src_m.d[3][1];
    pos1[2] += stp->src_m.d[3][2];
    pos1[3] = stp->src_m.d[3][3];
    sceVu0ApplyMatrix(pos1, (sceVu0FVECTOR*) &lw_mat, pos1);
    vec[0] = pos1[0] - pos0[0];
    vec[1] = pos1[1] - pos0[1];
    vec[2] = pos1[2] - pos0[2];
    vec[3] = 0.0f;
    shNormalizeVector(vec, s_vec);
}
