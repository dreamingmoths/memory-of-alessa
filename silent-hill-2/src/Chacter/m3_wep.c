#include "Chacter/m3_wep.h"
#include "Chacter/m3_sc.h"
#include "Chacter/m3_play.h"
#include "Chacter/chara_list.h"
#include "sce/libvu0.h"
#include "vec.h"

static const AnimeInfo weapon_anim[9] = {
    // name,  frame, speed, start, end, loop, pad
    { 0x0000, 0,     0,     0,     0,   0,    0 }, // [0]
    { 0x1B59, 1,     0,     0,     0,   0,    0 }, // [1] handgun
    { 0x1B5A, 1,     0,     1,     1,   0,    0 }, // [2] shotgun
    { 0x1B5B, 1,     0,     2,     2,   0,    0 }, // [3] rifle
    { 0x1B5C, 1,     0,     3,     3,   0,    0 }, // [4] spray
    { 0x1B5D, 1,     0,     4,     4,   0,    0 }, // [5] stick
    { 0x1B5E, 1,     0,     5,     5,   0,    0 }, // [6] pipe
    { 0x1B5F, 1,     0,     6,     6,   0,    0 }, // [7] great knife
    { 0x1B60, 1,     0,     7,     7,   0,    0 }  // [8] chainsaw
};

static void WeaponFunction(SubCharacter* this);
static void shGetJamesWeaponPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec, int kind);

static void WeaponFunction(SubCharacter* this) {
    AnimeInfo* aip;
    float scale; // @note: present in DWARF but unused

    switch (this->step) {
        case 0:
            SCAnimeTypeSwitch(this, 0);
            switch (shCharacterGetModelID(this)) {
                case WEAPON_HANDGUN_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[1];
                    break;
                case WEAPON_SHOTGUN_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[2];
                    break;
                case WEAPON_RIFLGUN_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[3];
                    break;
                case WEAPON_KAKUZAI_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[5];
                    break;
                case WEAPON_PIPE_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[6];
                    break;
                case WEAPON_SP_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[4];
                    break;
                case WEAPON_CSAW_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[8];
                    break;
                case WEAPON_NATA_CHARA_KIND:
                    aip = (AnimeInfo*) &weapon_anim[7];
                    break;
                }
        
        shCharacterAnimeSet(this, 0, 0, aip, (int) shCharacterGetAnimeAdrForPlay(this));
        this->step++;
        /* fallthrough */
        case 1:
            return;
    }
}

void shUpdateWeaponMatrixAfterAnime(SubCharacter* this, short kind) {
    SubCharacter* player;
    Matrix4 mat;

    
    if (this != NULL) {
        
        GetPlayerPartsLocalMatrix(&mat, 35);    
        this->sk_top->src_m.d = mat.d;    
        this->sk_top->src_t = *(Vector4*) mat.d[3];
    
        player = shCharacterGetSubCharacter(kind, -1);        
        if (player != NULL) {

            
            this->mat = player->mat;

            
            shVectorCopy(&this->pos, this->mat[3]);
        } 
    }
}

static void shGetJamesWeaponPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec, int kind) {
    sceVu0FVECTOR pos0; sceVu0FVECTOR pos1; 
    sceVu0FVECTOR vec0; 
    Matrix4 lw_mat; Matrix4 mat; 
    u_char weapon;
    SubCharacter* scp; 
    shSkelton* stp;
    sceVu0FVECTOR wep_range_test[9] = {
        { 0.0f,     0.0f,     0.0f,     0.0f }, 
        { 500.0f,   0.0f,     0.0f,     0.0f },
        { 500.0f,   0.0f,     0.0f,     0.0f }, 
        { 500.0f,   0.0f,     0.0f,     0.0f },
        { 500.0f,   0.0f,     0.0f,     0.0f },
        { 0.0f,     500.0f,   0.0f,     0.0f },
        { 0.0f,     500.0f,   0.0f,     0.0f },
        { 0.0f,     500.0f,   0.0f,     0.0f },
        { 0.0f,     500.0f,   0.0f,     0.0f }
    };

    
    
    
    
    
    
    weapon = PlayerGetJamesWeapon();
    
    scp = shCharacterGetSubCharacter((WEAPON_ID_START + weapon), -1);
    
    if (scp != NULL) {
        lw_mat.d = scp->mat;
        
        
        
        
        
        
        
        
        
        stp = scp->sk_top;
        
        switch (kind) {
            case 0:
                mat.d = stp->src_m.d;
                shVectorCopy(pos0, stp->src_m.d[3]);
                break;
            case 1:
                mat.d = stp->next->src_m.d;
                shVectorCopy(pos0, stp->next->src_m.d[3]);
                break;
        }
        mat.d[3][0] = mat.d[3][1] = mat.d[3][2] = 0.0f;
        mat.d[3][3] = 1.0f;
        
        sceVu0ApplyMatrix(pos0, &lw_mat, pos0);
        shVectorCopy(pos, pos0);

        switch (kind) {
            case 0:
                mat = stp->next->src_m;
                shVectorCopy(pos1, stp->next->src_m.d[3]);
                mat.d[3][0] = mat.d[3][1] = mat.d[3][2] = 0.0f;
                mat.d[3][3] = 1.0f;
                break;
            case 1:
                sceVu0CopyVector(pos1, wep_range_test[(u_char) sh2jms.weapon]);
                sceVu0ApplyMatrix(pos1, &mat, pos1);
                pos1[0] += stp->next->src_m.d[3][0];
                pos1[1] += stp->next->src_m.d[3][1];
                pos1[2] += stp->next->src_m.d[3][2];
                pos1[3] = stp->next->src_m.d[3][3];
                break;
        }

        sceVu0ApplyMatrix(pos1, &lw_mat, pos1);
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        shSubVector(vec0, pos1, pos0);
        shNormalizeVector(vec0, vec);
}}

void shGetJamesWeaponStartPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec) {
    shGetJamesWeaponPos(pos, vec, 0);
}

void shGetJamesWeaponEndPos(sceVu0FVECTOR pos, sceVu0FVECTOR vec) {
    shGetJamesWeaponPos(pos, vec, 1);
}

void shCharacterSetWeaponLow(SubCharacter* scp) {
    shCharacterSetFunction(scp, WeaponFunction);
}

INCLUDE_RODATA("asm/nonmatchings/Chacter/m3_wep", sh2_attack_list);
