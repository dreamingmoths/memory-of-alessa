#include "sound/snd_select.h"

// static shAttackInfo sh2_attack_list[66]; // size: 0x948, address: 0x0 // unused
NEAR_SOUND_DATA sndExData[9] = {
    {
        /* .inVol    = */ {2, 0, 0, 0, 0, 0, 0},
        /* .outVol   = */ {1, 0, 0, 0, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 2, 0, 0, 0, 0, 0},
        /* .outVol   = */ {1, 1, 0, 0, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 0, 2, 0, 0, 0, 0},
        /* .outVol   = */ {1, 0, 1, 0, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 2, 2, 0, 0, 0, 0},
        /* .outVol   = */ {1, 1, 1, 0, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 0, 0, 2, 0, 0, 0},
        /* .outVol   = */ {1, 0, 0, 1, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 2, 0, 2, 0, 0, 0},
        /* .outVol   = */ {1, 1, 0, 1, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 0, 2, 2, 0, 0, 0},
        /* .outVol   = */ {1, 0, 1, 1, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {2, 2, 2, 2, 0, 0, 0},
        /* .outVol   = */ {1, 1, 1, 1, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    },
    {
        /* .inVol    = */ {0, 0, 0, 0, 0, 0, 0},
        /* .outVol   = */ {0, 0, 0, 0, 0, 0, 0},
        /* .errCode  = */ 0,
        /* .absIndex = */ 0,
        /* .len      = */ 0.0f,
    }
}; // size: 0xFC, address: 0x34C340
int snd_local_on_num[9] = { 1, 2, 2, 3, 2, 3, 3, 4, 0 }; // size: 0x24, address: 0x34C440
u_char sndBoxNumInStage[53]; // size: 0x35, address: 0x0

































































































































































void sndVolumeMain(void) { /* stub */ }






void sndGetSoundAryByCharaPos(SOUND_WORK* w_p)
{
    int i; // r6
    int j; // r3
    SOUND_DATA* sd_p; // r5
    float get_min_x; // r1
    float get_max_x; // r29+0x10
    float get_min_z; // r2
    float get_max_z; // r3




































    if (w_p->page >= 6) {
        w_p->near_sound_num = 1;
        w_p->near_sound_ary[0] = sndExData[w_p->page - 6];

        w_p->on_num = snd_local_on_num[w_p->page - 6];
        for (i = 0; i < 7; i++) {
            w_p->on_chan[i] = sndExData[w_p->page - 6].inVol[i];
        }




        return;
    }











    for (i = 0; i < 7; i++) {
        w_p->on_chan[i] = 0;
    }


    sd_p = w_p->sound_ary;
    w_p->near_sound_num = 0;

    sd_p++;










    for (; !(sd_p->flags & 0x80000000); sd_p++) {




























































        get_min_x = w_p->chara_pos[0] - w_p->half_w;
        get_max_x = w_p->chara_pos[0] + w_p->half_w;
        get_min_z = w_p->chara_pos[2] - w_p->half_w;
        get_max_z = w_p->chara_pos[2] + w_p->half_w;


        if (
                (sd_p->lim_sw.x0 <= get_max_x)
            && !(sd_p->lim_sw.x2 <  get_min_x)
            &&  (sd_p->lim_sw.z2 <= get_max_z)
            && !(sd_p->lim_sw.z0 <  get_min_z)
        ) {




            if (
                  !(sd_p->lim_sw.min_hy <  w_p->chara_pos[1])
                && (sd_p->lim_sw.max_hy <= w_p->chara_pos[1])
            ) {






                if (sd_p->flags & (1 << w_p->page)) {
                    for (j = 0; j < 7; j++) {
                        if (!((sd_p->chanstat[j] >> w_p->page * 5) & 1)) {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = 0;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = 0;
                        } else {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = (sd_p->chanstat[j] >> (w_p->page * 5 + 1) & 3) + 1;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = (sd_p->chanstat[j] >> (w_p->page * 5 + 3) & 3) + 1;
                            w_p->on_chan[j] = 1;
                        }
                    }
                    w_p->near_sound_ary[w_p->near_sound_num].errCode = 0;
                } else {
                    for (j = 0; j < 7; j++) {
                        if (!(sd_p->chanstat[j] & 1)) {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = 0;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = 0;
                        } else {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = ((sd_p->chanstat[j] >> 1) & 3) + 1;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = ((sd_p->chanstat[j] >> 3) & 3) + 1;
                            w_p->on_chan[j] = 1;
                        }
                    }
                    w_p->near_sound_ary[w_p->near_sound_num].errCode = 1;
                }






                w_p->near_sound_num++;

                ASSERT(w_p->near_sound_num <= 8);
            }}}


            if (w_p->near_sound_num == 0) {
                sd_p = w_p->sound_ary;

                if (sd_p->flags & (1 << w_p->page)) {
                    for (j = 0; j < 7; j++) {
                        if (!((sd_p->chanstat[j] >> w_p->page * 5) & 1)) {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = 0;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = 0;
                        } else {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = (sd_p->chanstat[j] >> (w_p->page * 5 + 1) & 3) + 1;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = (sd_p->chanstat[j] >> (w_p->page * 5 + 3) & 3) + 1;
                            w_p->on_chan[j] = 1;
                        }
                    }
                    w_p->near_sound_ary[w_p->near_sound_num].errCode = 0;
                } else {
                    for (j = 0; j < 7; j++) {
                        if (!(sd_p->chanstat[j] & 1)) {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = 0;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = 0;
                        } else {
                            w_p->near_sound_ary[w_p->near_sound_num].inVol[j]  = ((sd_p->chanstat[j] >> 1) & 3) + 1;
                            w_p->near_sound_ary[w_p->near_sound_num].outVol[j] = ((sd_p->chanstat[j] >> 3) & 3) + 1;
                            w_p->on_chan[j] = 1;
                        }
                    }
                    w_p->near_sound_ary[w_p->near_sound_num].errCode = 1;
                }





                w_p->near_sound_num = 1;
            }


            for (i = w_p->on_num = 0; i < 7; i++) {
                if (w_p->on_chan[i] == 1) {
                    w_p->on_num++;
                }
            }














}
