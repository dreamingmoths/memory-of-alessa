#include "sh2_common.h"

#include "vec.h"

#include "sce/libvu0.h"

#include "Chacter/character.h"
#include "Chacter/chara_list.h"
#include "Chacter/m3_sc.h"
#include "Chacter/m3_edb.h"

#include "Enemy/en_common.h"

#define EDB_PLAY_ANIM_START  5900
#define EDB_DRAMA_ANIM_START 6800
#define EDB_PLAY_ANIM(id)    (id + EDB_PLAY_ANIM_START)
#define EDB_DRAMA_ANIM(id)   (id + EDB_DRAMA_ANIM_START)

static int dedb_anime_adr_list[2] = {0, 197524}; // size: 0x8, address: 0x347FE0

static const AnimeInfo edb_anim[22] = {
    {
        /* .name  = */ 0,
        /* .frame = */ 0,
        /* .speed = */ 0,
        /* .start = */ 0,
        /* .end   = */ 0,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_01),
        /* .frame = */ 10,
        /* .speed = */ 384,
        /* .start = */ 0,
        /* .end   = */ 9,
        /* .loop  = */ 1,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_02),
        /* .frame = */ 24,
        /* .speed = */ 2048,
        /* .start = */ 10,
        /* .end   = */ 33,
        /* .loop  = */ 1,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_03),
        /* .frame = */ 24,
        /* .speed = */ 2048,
        /* .start = */ 34,
        /* .end   = */ 57,
        /* .loop  = */ 1,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_04),
        /* .frame = */ 20,
        /* .speed = */ 2048,
        /* .start = */ 58,
        /* .end   = */ 77,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_05),
        /* .frame = */ 20,
        /* .speed = */ 2048,
        /* .start = */ 78,
        /* .end   = */ 97,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_06),
        /* .frame = */ 24,
        /* .speed = */ 2048,
        /* .start = */ 98,
        /* .end   = */ 121,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_07),
        /* .frame = */ 42,
        /* .speed = */ 2048,
        /* .start = */ 122,
        /* .end   = */ 163,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_08),
        /* .frame = */ 33,
        /* .speed = */ 2048,
        /* .start = */ 164,
        /* .end   = */ 196,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_09),
        /* .frame = */ 60,
        /* .speed = */ 2048,
        /* .start = */ 197,
        /* .end   = */ 256,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_10),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 257,
        /* .end   = */ 271,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_11),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 272,
        /* .end   = */ 286,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_12),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 287,
        /* .end   = */ 301,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_13),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 302,
        /* .end   = */ 316,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_14),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 317,
        /* .end   = */ 331,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_15),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 332,
        /* .end   = */ 346,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_16),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 347,
        /* .end   = */ 361,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_17),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 362,
        /* .end   = */ 376,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_18),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 377,
        /* .end   = */ 391,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_19),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 392,
        /* .end   = */ 406,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_20),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 407,
        /* .end   = */ 421,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    {
        /* .name  = */ EDB_PLAY_ANIM(EnEDBAnim_21),
        /* .frame = */ 15,
        /* .speed = */ 2048,
        /* .start = */ 422,
        /* .end   = */ 436,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    }
};
static const AnimeInfo d_edb_anim[2] = {
    {0}, 
    {
        /* .name  = */ EDB_DRAMA_ANIM(1),
        /* .frame = */ 76,
        /* .speed = */ 2048,
        /* .start = */ 0,
        /* .end   = */ 75,
        /* .loop  = */ 0,
        /* .pad   = */ 0,
    },
    /* @todo third missing in prototype? */
};

#line 55
static int EnemyEDBInit(SubCharacter* this /* @note not in dwarf */) {
    return 0;
}

#line 70
static void EnemyEDBFunction(SubCharacter* this) {
    sceVu0FVECTOR pos, rot;
    EnLOCAL_DATA* dp;
    
    switch (this->step) {
        case 0:
            #line 80
            shVectorCopy(pos, (float*) &this->pos);
            shVectorCopy(rot, (float*) &this->rot);
            
            if (!PlayerNowDemoEventMode()) {
                // initialize enemy
                EnemyEDBInit(this);
                SCAnimeTypeSwitch(this, 1);
                
                shCharacterEnemyEDBAnimeSetP(this, EDB_PLAY_ANIM(EnEDBAnim_01), 1);

                #line 98
                if (this->status & (1 << SCP_STATUS_BIT_ANIME_TYPE)) {
                    #line 100
                    // initialize enemy pointer
                    if ((dp = enEntryEnemy(EnKIND_EDB))) {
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

#line 137
void shCharacterSetEnemyEDBLow(SubCharacter* scp) {
    shCharacterSetFunction(scp, EnemyEDBFunction);
}

#line 152
int shCharacterEnemyEDBAnimeSet(SubCharacter* scp, int anime_id) {
    short id; // r3
    AnimeInfo* aip; // r2

    id = shCharacterGetModelID(scp);

    if (id == EN_LLL_EDI_CHARA_KIND) {
        SCAnimeTypeSwitch(scp, 0);
        aip = (AnimeInfo*) &d_edb_anim[anime_id - EDB_DRAMA_ANIM_START];
        shCharacterAnimeSet(
            scp,
            0,
            2,
            aip,
            dedb_anime_adr_list[anime_id - EDB_DRAMA_ANIM_START] + (int) shCharacterGetAnimeAdrForDrama(scp, anime_id - EDB_DRAMA_ANIM_START)
        );
        return 0;
    }
    return -1;
}

#line 185
int shCharacterEnemyEDBAnimeSetP(SubCharacter* scp, int anime_id, int comp) {
    AnimeInfo* aip; // r18

    if (shCharacterGetModelID(scp) == EN_LLL_EDI_CHARA_KIND) {
        aip = (AnimeInfo*) &edb_anim[anime_id - EDB_PLAY_ANIM_START];
        shCharacterAnimeSet(scp, 0, (s_char) (comp == 1 ? 4 : 2), aip, (int) shCharacterGetAnimeAdrForPlay(scp));
        return 0;
    }
    return -1;
}

#line 219
void shGetEnemyEDBAttackPos(SubCharacter* scp, sceVu0FVECTOR s_pos, sceVu0FVECTOR s_vec, u_short atk) {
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
    
    switch (atk) {
        case 52:
            sk_num = 31;
    
            for (i = 0; i < sk_num; i++) 
                stp = stp->next;

            
            mat = stp->src_m;
            mat.d[3][0] = 0.0f;
            mat.d[3][3] = 1.0f;
            pos0[0] = 208.0f;
            pos0[1] = -26.0f;
            pos0[2] = -68.0f;
            pos0[3] = 0.0f;
            
            sceVu0ApplyMatrix(pos0, mat.d, pos0);
            
            pos0[0] += stp->src_m.d[3][0];
            pos0[1] += stp->src_m.d[3][1];
            pos0[2] += stp->src_m.d[3][2];
            pos0[3] = stp->src_m.d[3][3];
            
            
            sceVu0ApplyMatrix(s_pos, (sceVu0FVECTOR*) &lw_mat, (float*) &pos0);
            
            pos1[0] = 511.0f;
            pos1[1] = -64.0f;
            pos1[2] = -88.0f;
            pos1[3] = 0.0f;
            
            
            sceVu0ApplyMatrix(pos1, mat.d, pos1);
            
            pos1[0] += stp->src_m.d[3][0];
            pos1[1] += stp->src_m.d[3][1];
            pos1[2] += stp->src_m.d[3][2];
            pos1[3] = 1.0f;
            
            
            sceVu0ApplyMatrix(s_vec, (sceVu0FVECTOR*) &lw_mat, (float*) &pos1);
            
            s_vec[0] -= s_pos[0];
            s_vec[1] -= s_pos[1];
            s_vec[2] -= s_pos[2];
            
            
            shNormalizeVector(s_vec, s_vec);
            return;
        case 53:
            sk_num = 27;
            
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
            return;
        }

    
}

