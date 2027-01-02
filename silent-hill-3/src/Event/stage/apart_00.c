#include "apart_00.h"

void func_01F6D680_apart_00(Apart00Struct* arg0) {
    int i;
    D_01F6FB80_struct* temp;
    PicLoadImage_Data* pic_load;
    PicDraw_Data* pic;

    for (i = 0, temp = D_01F6FB80_apart_00; i < 5; i++, temp++) {
        if (arg0->unk1B4 >= temp->unk8 && arg0->unk1B4 <= temp->unkC) {
            break;
        }
    }

    if (temp->unk0 < 5) {
        pic_load = &arg0->pic_loads[temp->unk0];
        pic      = &arg0->pic_quads[temp->unk0];

        pic_load->ap       = func_00170410(temp->unk0);
        pic_load->tex_adr  = -1;
        pic_load->clut_adr = -1;
        pic_load->otp      = 0;
        PictureLoadImage(pic_load);

        shQzero(pic, sizeof(PicDraw_Data));
        pic->ap   = func_00170410(temp->unk0);
        pic->tex  = -1;
        pic->clut = -1;
        SET_BIT(pic->status, 0);
        pic->a         = 128;
        pic->alpha_a   = 0;
        pic->alpha_b   = 1;
        pic->alpha_c   = 0;
        pic->alpha_d   = 1;
        pic->alpha_fix = 0;
        SET_BIT(pic->status, 5);
        pic->otp = 1;
        PictureDraw(pic);
    }
}

int func_01F6D7B0_apart_00(Apart00Struct* arg0) {
    return func_001DE5B0(func_01F6D680_apart_00, arg0, 1);
}

void func_01F6D7D0_apart_00(Apart00Struct* arg0) {
    if (arg0->entries[arg0->unk1A8].unk0 && arg0->unk1B4 >= arg0->entries[arg0->unk1A8].unk4) {
        func_001C2290(arg0->entries[arg0->unk1A8].unk0, arg0->entries[arg0->unk1A8].unk8);
        arg0->unk1A8++;
    }
}

void func_01F6D840_apart_00(Apart00Struct* arg0) {
    int i;
    int entry;
    D_01F6FB80_struct* temp;

    shQzero(arg0, sizeof(Apart00Struct));

    for (i = 0, temp = D_01F6FB80_apart_00, entry = 0; i < 5; i++, temp++) {
        func_0016F550(temp->unk4, i);

        if (temp->unk10) {
            arg0->entries[entry].unk0 = temp->unk10;
            arg0->entries[entry].unk4 = temp->unk8;
            arg0->entries[entry].unk8 = temp->unk14;
            entry++;
        }

        if (temp->unk18) {
            arg0->entries[entry].unk0 = temp->unk18;
            arg0->entries[entry].unk4 = temp->unkC - temp->unk1C;
            arg0->entries[entry].unk8 = temp->unk1C;
            entry++;
        }
    }

    arg0->unk1B8 = temp->unk8;
}

int func_01F6D920_apart_00() {
    Apart00Struct* var_s0 = func_00156410(9);

    if (!GET_FLAG(D_1D31670, 80)) {
        SET_FLAG(D_1D31670, 80);
        func_01F6D840_apart_00(var_s0);
        func_00190A20(2);
        var_s0->unk1A4 = 4;
    }

    switch (var_s0->unk1A4) {
        case 0:
            func_001C2290(3, func_00151150(0, 1) ? 0.8f : 1.2f);
            func_0016C1A0();
            var_s0->unk1A4 = 1;
            /* fallthrough */
        case 1:
            if (!func_00151150(0, 1) || !func_001C2580(2)) {
                break;
            }

            var_s0->unk1A4 = 2;
            /* fallthrough */
        case 2:
                func_01F6D7D0_apart_00(var_s0);
                func_01F6D7B0_apart_00(var_s0);

                if (func_0013D080(0, 0, 1, 4)) {
                    var_s0->unk1AC = 1;
                }

                var_s0->unk1B4 += shGetDT();

                if (var_s0->unk1AC || var_s0->unk1B4 >= var_s0->unk1B8) {
                    func_0016C1B0();

                    if (var_s0->unk1AC) {
                        var_s0->unk1A4 = 3;
                        func_001C2290(3, func_00151150(0, 1) ? 0.8f : 1.2f);
                    } else {
                        var_s0->unk1A4 = 4;
                    }
                }

                break;
        case 3:
            if (!func_001C2580(2)) {
                break;
            }

            var_s0->unk1A4 = 4;
            /* fallthrough */
        default:
            func_0016D500(7, 93, D_01F6F990_apart_00);
            SET_BIT(D_1D316AC, 26);
            UNSET_FLAG(D_1D31670, 80);
            func_00199830(3);
            return 1;
    }

    return 0;
}

int func_01F6DB90_apart_00() {
    int ret;
    float var_f20;

    if (!GET_FLAG(D_01D31640, 20)) {
        D_01F70068_apart_00 = 0;
        SET_FLAG(D_01D31640, 20);
        func_00332F00();
        SET_BIT(D_1D316AC, 29);
    }

    ret     = func_0016C540(&D_01F6FC40_apart_00, &D_01F6FCA0_apart_00);
    var_f20 = func_001643C0();

    if (var_f20 > 0.0f) {
        func_00332F20();
    }

    switch (D_01F70068_apart_00) {
        case 0:
            if (var_f20 > 2100.0f) {
                func_001C2290(4, 3.5f);
                D_01F70068_apart_00 = 1;
            }

            break;
        case 1:
            if (var_f20 > 2500.0f) {
                func_001C2290(5, 1.0f);

                if (func_00199AF0() == 1) {
                    func_001D1B70(256, 0, func_00163920(1, 10));
                    func_001D1B70(256, 1, func_00163920(1, 5));
                }

                D_01F70068_apart_00 = 2;
            }
    }

    if (ret) {
        UNSET_FLAG(D_01D31640, 20);
        UNSET_BIT(D_1D316AC, 29);
        func_00332F10();
        func_001D1C20(256, 0);
        func_001D1C20(256, 1);
        func_0016DCE0(10);
        func_0016E400(24, 0);
    }

    return ret;
}

int func_01F6DDA0_apart_00() {
    int ret;
    SubCharacter* missy;

    switch (D_01F70060_apart_00) {
        case 0:
            func_001C2290(2, 0.0f);
            D_01F70060_apart_00++;
    }

    ret   = func_0016C540(&D_01F6FCC0_apart_00, &D_01F6FD20_apart_00);
    missy = shCharacterGetSubCharacter(MISSIONARY_CHARA_KIND, MISSIONARY_ID);

    if (!ret) {
        func_001E22F0(MISSIONARY_CHARA_KIND, MISSIONARY_ID, 0);
        func_001DC9E0(missy, 0);
    } else {
        func_001E22F0(MISSIONARY_CHARA_KIND, MISSIONARY_ID, 1);
        func_001DC9E0(missy, 1);
        func_001C2290(5, 0.5f);

        if (func_001646C0()) {
            func_001602D0(10034, 3, 1, 1.0f);
        }
    }

    return ret;
}

int func_01F6DEB0_apart_00() {
    int ret = func_0016C540(&D_01F6FD40_apart_00, &D_01F6FDA0_apart_00);

    if (ret) {
        func_0016DCE0(0);
        UNSET_BIT(D_1D316AC, 29);
    } else {
        SET_BIT(D_1D316AC, 29);
    }

    return ret;
}

int func_01F6DF30_apart_00() {
    int ret = func_0016C540(&D_01F6FDC0_apart_00, &D_01F6FE20_apart_00);

    if (ret) {
        if (func_001646C0()) {
            func_001602D0(10014, 3, 1, 1.0f);
        }

        func_001C2290(5, 0.5f);
    }

    return ret;
}

void func_01F6DFB0_apart_00() {
    switch (D_01F70058_apart_00) {
        case 0:
            func_001603E0(2, 1);
            SET_BIT(D_1D316AC, 29);
            D_01F70058_apart_00++;
    }

    if (func_0016C9B0(&D_01F6FE40_apart_00, 1, 1)) {
        UNSET_BIT(D_1D316AC, 29);
    }
}

void func_01F6E050_apart_00() {
    shQzero(D_01F70020_apart_00, sizeof(D_01F70020_apart_00));
}

#ifdef NON_MATCHING
void func_01F6E060_apart_00(int arg0) {
    sceVu0FMATRIX* sp40[4];
    sceVu0FMATRIX* sp50[4];
    sceVu0FVECTOR sp60;
    sceVu0FVECTOR sp70;
    sceVu0FVECTOR sp80;
    float temp_f1;
    float temp_f2;
    float temp_f3;
    int i;
    int j;
    ApartPair* pair;
    Apart00Condition* temp_D_01F70020  = &D_01F70020_apart_00[arg0];
    D_01F6FEA0_struct* temp_D_01F6FEA0 = &D_01F6FEA0_apart_00[arg0];

    if (!func_001646F0()) {
        if (arg0 == 1) {
            temp_D_01F70020->value = 0;
            temp_D_01F70020->unk18 = 2.0f;
            temp_D_01F70020->unk14 = 2.0f;
        }

        switch (temp_D_01F70020->value) {
            case 4:
                if (shRandI() & 3) {
                    temp_f1 = 0.0f;

                    if (temp_D_01F70020->unkC != 0.0f) {
                        temp_D_01F70020->unkC = 0.0f;
                    } else {
                        temp_D_01F70020->unkC = 0.1f;
                    }
                }

                temp_D_01F70020->unk10 = temp_D_01F70020->unkC + 0.6f * (temp_D_01F70020->unk18 - temp_D_01F70020->unk14) / temp_D_01F70020->unk18;

                if (0.1f + temp_D_01F70020->unk14 > temp_D_01F70020->unk18) {
                    temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[7].unk0;
                } else {
                    temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[5].unk0;
                }

                if (temp_D_01F70020->unk14 > 0.0f) {
                    temp_D_01F70020->unk14 -= shGetDT();
                } else {
                    temp_D_01F70020->value = 0;
                    temp_D_01F70020->unk14 = temp_D_01F70020->unk18 = 2.0f + 5.0f * shRandF();
                    temp_D_01F70020->unk8  = temp_D_01F6FEA0->pairs[0].unk0;
                }

                temp_D_01F70020->unk4 = 4;
                break;
            case 2:
                if (shRandI() & 3) {
                    temp_f1 = 0.0f;

                    if (temp_D_01F70020->unkC != 0.0f) {
                        temp_D_01F70020->unkC = 0.0f;
                    } else {
                        temp_D_01F70020->unkC = 0.1f;
                    }
                }

                temp_f1 = 0.0f;

                if (temp_D_01F70020->unk14 > 0.0f) {
                    temp_D_01F70020->unk14 -= shGetDT();
                    temp_D_01F70020->unk10 = 0.4f + 1.1f * temp_D_01F70020->unk14 / temp_D_01F70020->unk18;
                    i                      = 0;
                    j                      = 0;

                    do {
                        pair = (ApartPair*) ((u_char*) temp_D_01F6FEA0 + j);

                        if (temp_D_01F70020->unk10 > pair[2].unk4) {
                            temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[i].unk0;
                            break;
                        }

                        i++;
                        j += 8;
                    } while (i < 5);

                    if ((i == 3 || i == 4) && !temp_D_01F70020->unkC) {
                        temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[5].unk0;
                    }

                    temp_D_01F70020->unk10 += temp_D_01F70020->unkC;
                } else {
                    temp_D_01F70020->value = 3;
                    temp_D_01F70020->unk14 = temp_D_01F70020->unk18 = 1.0f + 2.0f * shRandF();
                    temp_D_01F70020->unk10 = 0.0f;
                    temp_D_01F70020->unk8  = temp_D_01F6FEA0->pairs[7].unk0;
                    temp_D_01F70020->unk4  = 2;
                }

                break;
            case 3:
                temp_f2 = 0.05f;

                if (0.05f + temp_D_01F70020->unk14 > temp_D_01F70020->unk18) {
                    temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[6].unk0;
                } else {
                    temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[7].unk0;
                }

                temp_f1 = temp_D_01F70020->unk18;
                temp_f3 = temp_D_01F70020->unk14;

                if (temp_D_01F70020->unk18 - temp_D_01F70020->unk14 < 0.05f) {
                    temp_D_01F70020->unk10 = 0.2f * (0.05f + temp_D_01F70020->unk14 - temp_D_01F70020->unk18) / 0.05f;
                } else {
                    temp_D_01F70020->unk10 = 0.0f;
                }

                if (temp_D_01F70020->unk14 > 0.0f) {
                    temp_D_01F70020->unk14 -= shGetDT();
                } else {
                    if (shRandI() % 2) {
                        temp_D_01F70020->value = 4;
                        temp_D_01F70020->unk18 = 0.2f;
                        temp_D_01F70020->unk14 = 0.2f;
                        temp_D_01F70020->unk8  = temp_D_01F6FEA0->pairs[7].unk0;
                    } else {
                        temp_D_01F70020->value = 1;
                        temp_D_01F70020->unk14 = temp_D_01F70020->unk18 = 0.4f + 0.8f * shRandF();
                        temp_D_01F70020->unk8  = temp_D_01F6FEA0->pairs[7].unk0;
                    }

                    temp_D_01F70020->unk4 = 3;
                }

                break;
            case 1:
                if (shRandI() & 3) {
                    temp_f1 = 0.0f;

                    if (temp_D_01F70020->unkC != 0.0f) {
                        temp_D_01F70020->unkC = 0.0f;
                    } else {
                        temp_D_01F70020->unkC = 0.1f;
                    }
                }

                temp_D_01F70020->unk10 = 0.6f + temp_D_01F70020->unkC;

                if (0.1f + temp_D_01F70020->unk14 > temp_D_01F70020->unk18) {
                    temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[7].unk0;
                } else {
                    temp_D_01F70020->unk8 = temp_D_01F6FEA0->pairs[4].unk0;
                }

                temp_f1 = 0.0f;

                if (temp_D_01F70020->unk14 > 0.0f) {
                    temp_D_01F70020->unk14 -= shGetDT();
                } else {
                    temp_D_01F70020->value = 3;
                    temp_D_01F70020->unk14 = temp_D_01F70020->unk18 = 1.0f + 2.0f * shRandF();
                    temp_D_01F70020->unk8  = temp_D_01F6FEA0->pairs[7].unk0;
                    temp_D_01F70020->unk10 = 0.0f;
                }

                temp_D_01F70020->unk4 = 1;
                break;
            default:
                if (shRandI() & 3) {
                    temp_f1 = 0.0f;

                    if (temp_D_01F70020->unkC != 0.0f) {
                        temp_D_01F70020->unkC = 0.0f;
                    } else {
                        temp_D_01F70020->unkC = 0.1f;
                    }
                }

                temp_D_01F70020->unk10 = 1.5f + temp_D_01F70020->unkC;
                temp_D_01F70020->unk8  = temp_D_01F6FEA0->pairs[0].unk0;

                if (temp_D_01F70020->unk14 > 0.0f) {
                    temp_D_01F70020->unk14 -= shGetDT();
                } else {
                    temp_D_01F70020->unk4  = temp_D_01F70020->value;
                    temp_D_01F70020->value = 2;
                    temp_D_01F70020->unk18 = temp_D_01F70020->unk14 = 1.0f + 2.0f * shRandF();
                }
        }

        func_0016CA40(temp_D_01F70020->unk8);
        sp70    = D_01F70000_apart_00;
        sp70[0] = temp_D_01F70020->unk10;
        sp70[1] = temp_D_01F70020->unk10;
        sp70[2] = temp_D_01F70020->unk10;
        sp80    = D_01F70010_apart_00;
        sp80[0] = temp_D_01F6FEA0->unk8;
        sp80[1] = temp_D_01F6FEA0->unkC;
        func_0016CBD0(sp40, sp50, temp_D_01F6FEA0->unk4);
        shVectorCopy(sp60, (sceVu0FVECTOR*) sp40[0] + 3);
        func_001C7C80(sp70, sp80, sp60, arg0 + 5);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/Event/stage/apart_00", func_01F6E060_apart_00);
#endif

int func_01F6E770_apart_00(int arg0) {
    return !(D_01F70020_apart_00[arg0].value == 3);
}

void func_01F6E7A0_apart_00(int arg0, sceVu0FVECTOR arg1) {
    sceVu0FMATRIX* sp20[4];
    sceVu0FMATRIX* sp30[4];
    D_01F6FEA0_struct* temp = &D_01F6FEA0_apart_00[arg0];

    func_0016CBD0(sp20, sp30, temp->unk4);
    shVectorCopy(arg1, (sceVu0FVECTOR*) sp20[0] + 3);
}

void func_01F6E800_apart_00() {
    if (!GET_FLAG(D_1D31670, 81)) {
        func_01F6EB70_apart_00();
        SET_FLAG(D_1D31670, 81);
    }

    switch (RoomName()) {
        case APARTMENTS_ROOFTOP:
            func_01F6E050_apart_00();
            D_01F70060_apart_00 = 0;

            if (!GET_FLAG(D_01D31640, 22)) {
                func_00316C50(0);

                if (GET_FLAG(D_01D31640, 21)) {
                    func_001C2290(2, 0.0f);
                }
            }

            break;
        case APARTMENTS_LIVING_ROOM:
            if (func_0016D5B0()) {
                func_001C2290(2, 0.0f);
                break;
            }

            if (!GET_FLAG(D_1D31670, 78) && !(GET_FLAG(D_1D31670, 69))) {
                SET_FLAG(D_1D31670, 69);
            }

            SET_BIT(D_1D3171C, 9);
            break;
        case APARTMENTS_HARRYS_BEDROOM:
            SET_BIT(D_1D3171C, 6);
            break;
        case APARTMENTS_HALLWAY:
            SET_BIT(D_1D3171C, 8);
            SET_BIT(D_1D3171C, 10);
            break;
        case APARTMENTS_OUTSIDE:
            D_01F70058_apart_00 = 0;
    }
}

void func_01F6E9A0_apart_00() {
    sceVu0FMATRIX* sp10[4];
    sceVu0FMATRIX* sp20[4];
    sceVu0FMATRIX sp30;

    switch (RoomName()) {
        case APARTMENTS_LIVING_ROOM:
            if (GET_FLAG(D_01D31640, 24)) {
                func_0016CA40(1);
                func_0016CA40(2);
            }

            break;
        case APARTMENTS_ROOFTOP:
            if (GET_FLAG(D_01D31640, 22)) {
                func_0016CBD0(sp10, sp20, 1);
                shMatrixCopy(sp30, sp10[0]);
                func_001C2A80(1, sp30);
            }

            func_01F6E060_apart_00(0);
            func_01F6E060_apart_00(1);

            if (!func_00190240() && func_0022F150(2) && !GET_FLAG(D_1D31670, 70)) {
                SET_FLAG(D_1D31670, 70);
                func_001603E0(2, 2);
            }

            break;
        case APARTMENTS_HARRYS_BEDROOM:
            if (GET_FLAG(D_01D31640, 24)) {
                func_0016CA40(3);
                func_0016CA40(4);
                func_0016CA40(2);
                func_0016CA40(1);
            }

            break;
        case APARTMENTS_HEATHERS_BEDROOM:
            if (!GET_FLAG(D_1D31670, 73)) {
                func_0016CA40(9);
                SET_BIT(D_1D3171C, 11);
            } else {
                UNSET_BIT(D_1D3171C, 11);
            }
    }
}

void func_01F6EB70_apart_00() {
    if (func_00199C70(7) == 1 && !GET_FLAG(D_1D31670, 71)) {
        SET_FLAG(D_1D31670, 71);
    }

    if (func_00199C70(9) == 1 && !GET_FLAG(D_1D31670, 78)) {
        SET_FLAG(D_1D31670, 78);
    }
}
