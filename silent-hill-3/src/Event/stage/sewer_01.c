#include "sewer_01.h"

int func_01F6D680_sewer_01() {
    int ret = 0;
    float var_f20;

    switch (D_01F70888_sewer_01) {
        case 0:
            func_00190A20(2);
            func_001C2290(3, 0.5f);
            D_01F708A0_sewer_01 = &D_01F705A0_sewer_01;
            func_002CD950();
            D_01F70888_sewer_01++;
            /* fallthrough */
        case 1:
            if (!func_001C2580(2)) {
                break;
            }

            D_01F70888_sewer_01++;
            /* fallthrough */
        case 2:
            ret = func_0016C540(&D_01F70600_sewer_01, &D_01F70660_sewer_01);
            func_002CD970();
            var_f20 = func_001643C0();

            if (var_f20 >= 300.0f && var_f20 < 600.0f) {
                func_0013D250(0, &D_01F70460_sewer_01, 1.0f);
            }

            if (D_01F708A0_sewer_01->unk0 > 0.0f && D_01F708A0_sewer_01->unk0 <= var_f20) {
                func_0013D250(0, D_01F708A0_sewer_01->unk4, 1.0f);
                D_01F708A0_sewer_01++;
            }
    }

    if (ret) {
        func_00190A20(0);
        func_00190C40();
        func_0013D280(0);
        D_01F70888_sewer_01 = 0;
    }

    return ret;
}

int func_01F6D830_sewer_01() {
    int ret = 0;

    switch (D_01F70888_sewer_01) {
        case 0:
            func_00190A20(2);
            func_001C2290(3, 0.5f);
            func_002CD950();
            D_01F70888_sewer_01++;
            /* fallthrough */
        case 1:
            if (!func_001C2580(2)) {
                break;
            }

            D_01F70888_sewer_01++;
            /* fallthrough */
        case 2:
            ret = func_0016C540(&D_01F70680_sewer_01, &D_01F706E0_sewer_01);
            func_002CD970();
    }

    if (ret) {
        D_01F70888_sewer_01 = 0;
        func_001C2290(5, 0.5f);
        func_00190A20(0);
    }

    return ret;
}

int func_01F6D920_sewer_01() {
    func_0016BED0(1, 52);
}

int func_01F6D930_sewer_01() {
    int ret     = 0;
    int temp_a1 = D_01F70888_sewer_01;

    switch (D_01F70888_sewer_01) {
        case 0:
            if (GET_BIT(D_1D31BF0, 2)) {
                func_00190A20(2);

                if (!GET_BIT(D_1D31664, 3)) {
                    D_01F70888_sewer_01 = 1;
                } else {
                    D_01F70888_sewer_01 = 3;
                }
            } else if (GET_BIT(D_1D31BF0, 8)) {
                func_00190A20(2);
                D_01F70888_sewer_01 = 4;
            } else if (GET_BIT(D_1D31BF0, 7)) {
                func_00190A20(2);
                D_01F70888_sewer_01 = 5;
            } else {
                ret = 1;
            }

            break;
        case 1:
            if (func_0016C1C0(39)) {
                if (!func_0016CB70()) {
                    func_0016C3C0();

                    if (func_0016DC80() == 2) {
                        D_01F70888_sewer_01 = 7;
                    } else {
                        D_01F70888_sewer_01 = 2;
                        SeCall(12901, 1.0f, 0.0f);
                    }
                } else {
                    D_01F70888_sewer_01 = 22;
                }
            }

            break;
        case 2:
            if (func_01F6DD20_sewer_01()) {
                D_01F70888_sewer_01 = 22;
            }

            break;
        case 3:
            if (func_0016C1C0(39)) {
                if (!func_0016CB70()) {
                    func_0016C3C0();

                    if (func_0016DC80() == 2) {
                        D_01F70888_sewer_01 = 7;
                    } else {
                        func_0016D810(2);
                        D_01F70898_sewer_01 = 40;
                        D_01F70888_sewer_01 = 6;
                        SeCall(12901, 1.0f, 0.0f);
                    }
                } else {
                    D_01F70888_sewer_01 = 22;
                }
            }

            break;
        case 4:
            if (func_0016C1C0(41)) {
                if (!func_0016CB70()) {
                    func_0016C3C0();

                    if (func_0016DC80() == 8) {
                        D_01F70888_sewer_01 = 7;
                    } else {
                        func_0016D810(8);
                        D_01F70898_sewer_01 = 42;
                        D_01F70888_sewer_01 = 6;
                        SeCall(12901, 1.0f, 0.0f);
                    }
                } else {
                    D_01F70888_sewer_01 = 22;
                }
            }

            break;
        case 5:
            if (func_0016C1C0(43)) {
                if (!func_0016CB70()) {
                    func_0016C3C0();

                    if (func_0016DC80() == 7) {
                        D_01F70888_sewer_01 = 7;
                    } else {
                        func_0016D810(7);
                        D_01F70898_sewer_01 = 44;
                        D_01F70888_sewer_01 = 6;
                        SeCall(12901, 1.0f, 0.0f);
                    }
                } else {
                    D_01F70888_sewer_01 = 22;
                }
            }

            break;
        case 6:
            if (func_0016C1C0(D_01F70898_sewer_01)) {
                D_01F70888_sewer_01 = 22;
            }

            break;
        case 7:
            if (func_0016C1C0(45)) {
                D_01F70888_sewer_01 = 22;
            }

            break;
        case 22:
            D_01F70888_sewer_01 = 0;
            func_0016C3C0();
            func_00190A20(0);
            ret = 1;
    }

    return ret;
}

int func_01F6DD20_sewer_01() {
    int ret = 0;
    int var_s1;

    switch (D_01F708A8_sewer_01) {
        case 0:
            func_0016F4C0(82);
            func_001C2290(3, func_00151150(0, 1) ? 0.8f : 1.2f);
            func_0016BBF0();
            D_01F708A8_sewer_01 = 8;
            /* fallthrough */
        case 8:
            if (func_00151150(0, 1) && func_001C2580(2)) {
                D_01F708A8_sewer_01 = 9;
            }

            break;
        case 9:
            D_01F708A8_sewer_01 = 10;
            func_0016C1A0();
            break;
        case 10:
            D_01F70890_sewer_01 += shGetDT();
            func_0016BEB0();
            D_01F708A8_sewer_01 = 11;
            func_0016CF70();
            D_01F70890_sewer_01 = 0.0f;
            /* fallthrough */
        case 11:
        case 13:
        case 15:
            var_s1 = 0;
            func_0016BEB0();

            if (D_01F708A8_sewer_01 == 11) {
                func_0016CF80(8, -1, NULL);
                var_s1 = 12;
            } else if (D_01F708A8_sewer_01 == 13) {
                func_0016CF80(9, -1, NULL);
                var_s1 = 14;
            } else if (D_01F708A8_sewer_01 == 15) {
                func_0016CF80(10, -1, NULL);
                var_s1 = 16;
            }

            if (func_001646D0()) {
                D_01F708A8_sewer_01 = var_s1;
            }

            break;
        case 12:
            func_001C2290(5, 0.8f);
            var_s1 = func_0016CF80(8, -1, NULL);
            D_01F70890_sewer_01 += shGetDT();
            func_0016BEB0();

            if (D_01F70890_sewer_01 >= 3.5f && D_01F70890_sewer_01 >= 4.5f && func_0016C1C0(33)) {
                if (!func_0016CB70()) {
                    D_01F708A8_sewer_01 = 18;
                } else {
                    D_01F708A8_sewer_01 = 13;
                }

                if (!var_s1) {
                    func_0015E780(5);
                    func_00164810();
                }

                func_0016CF70();
                func_0016C3C0();
                D_01F70890_sewer_01 = 0.0f;
            }

            break;
        case 14:
            var_s1 = func_0016CF80(9, -1, NULL);
            D_01F70890_sewer_01 += shGetDT();
            func_0016BEB0();

            if (D_01F70890_sewer_01 >= 0.2f && func_0016C1C0(34)) {
                if (!func_0016CB70()) {
                    D_01F708A8_sewer_01 = 18;
                } else {
                    D_01F708A8_sewer_01 = 15;
                }

                if (!var_s1) {
                    func_0015E780(5);
                    func_00164810();
                }

                func_0016CF70();
                func_0016C3C0();
                D_01F70890_sewer_01 = 0.0f;
            }

            break;
        case 16:
            var_s1 = func_0016CF80(10, -1, NULL);
            D_01F70890_sewer_01 += shGetDT();
            func_0016BEB0();

            if (D_01F70890_sewer_01 >= 0.2f && func_0016C1C0(35)) {
                if (!func_0016CB70()) {
                    D_01F708A8_sewer_01 = 17;
                } else {
                    D_01F708A8_sewer_01 = 18;
                }

                if (!var_s1) {
                    func_0015E780(5);
                    func_00164810();
                }

                func_0016CF70();
                func_0016C3C0();
                D_01F70890_sewer_01 = 0.0f;
            }

            break;
        case 17:
            func_0016BEB0();
            var_s1 = func_0016CF80(11, 36, &D_01F70330_sewer_01);

            if (func_0013D080(0, 0, 1, 4) || var_s1) {
                if (!var_s1) {
                    func_0015E780(5);
                    func_00164810();
                }

                D_01F708A8_sewer_01 = 19;
                func_0016CF70();
                func_0016C3C0();
                D_01F70890_sewer_01 = 0.0f;
                SeCall(11041, 1.0f, 0.0f);
                ItemGet(7);
                SET_BIT(D_1D31664, 3);
            }

            break;
        case 18:
            func_0016BEB0();
            var_s1 = func_0016CF80(12, 38, &D_01F70350_sewer_01);

            if (func_0013D080(0, 0, 1, 4) || var_s1) {
                if (!var_s1) {
                    func_0015E780(5);
                    func_00164810();
                }

                D_01F708A8_sewer_01 = 21;
                func_0016D810(2);
                func_0016CF70();
                func_0016C3C0();
                D_01F70890_sewer_01 = 0.0f;
                SET_BIT(D_1D31664, 3);
            }

            break;
        case 19:
            func_0016BEB0();
            func_0016BC00(1);

            if (func_0016C1C0(66)) {
                D_01F708A8_sewer_01 = 20;
                func_0016C3C0();
                SeCall(11041, 1.0f, 0.0f);
                ItemGet(8);
            }

            break;
        case 20:
            func_0016BEB0();
            func_0016BC00(1);

            if (func_0016C1C0(67)) {
                D_01F708A8_sewer_01 = 21;
                func_0016C3C0();
            }

            break;
        case 21:
            func_0016BEB0();
            func_0016BC00(1);
            func_001C2290(3, func_00151150(0, 1) ? 0.8f : 1.2f);

            if (func_001C2580(2)) {
                D_01F708A8_sewer_01 = 22;
            }

            break;
        case 22:
            func_0016C1B0();
            func_001C2290(5, 0.8f);
            ret                 = 1;
            D_01F708A8_sewer_01 = 0;
    }

    return ret;
}

int func_01F6E3D0_sewer_01() {
    int ret = 0;

    switch (D_01F70888_sewer_01) {
        case 0:
            func_00190A20(2);
            D_01F70888_sewer_01++;
            /* fallthrough */
        case 1:
            if (GET_BIT(D_1D31660, 23)) {
                if (!func_0016C1C0(29)) {
                    return 0;
                }
            } else if (!func_0016C1C0(28)) {
                return 0;
            }
            /* fallthrough */
        case 2:
            func_0016C3C0();
            func_00190A20(0);
            ret                 = 1;
            D_01F70888_sewer_01 = 0;
    }

    return ret;
}

int func_01F6E4A0_sewer_01() {
    unk_01F6E4A0_sewer_01_struct* temp_v0;

    if (func_00190A20(8)) {
        temp_v0        = func_00190AC0();
        temp_v0->unk0  = 64;
        temp_v0->unk10 = -62410.0f;
        temp_v0->unk14 = 0.0f;
        temp_v0->unk18 = 61669.95f;
        temp_v0->unk4  = PI;
    }

    return 1;
}

int func_01F6E500_sewer_01() {
    unk_01F6E500_sewer_01_struct* temp_v0;

    if (func_00190A20(8)) {
        temp_v0        = func_00190AC0();
        temp_v0->unk0  = 64;
        temp_v0->unk10 = 23870.0f;
        temp_v0->unk14 = -1400.0f;
        temp_v0->unk18 = -100000.01f;
        temp_v0->unk4  = -QUARTER_TURN;
    }

    return 1;
}

void func_01F6E570_sewer_01() {
    func_0016A080_struct sp30;
    int* id;
    D_01F6F960_struct* p_D_01F6F960;

    SET_BIT(D_1D31660, 27);

    if (GET_BIT(D_1D3177C, 20)) {
        return;
    }

    for (id = &D_01F70700_sewer_01; *id; id++) {
        if (shCharacterGetSubCharacter(PENDULUM_CHARA_KIND, *id) == NULL) {
            for (p_D_01F6F960 = &D_01F6F960_sewer_01; p_D_01F6F960 != NULL && p_D_01F6F960->unk0 != 0; p_D_01F6F960++) {
                if (p_D_01F6F960->unk0 == PENDULUM_CHARA_KIND && p_D_01F6F960->unk2 == *id) {
                    break;
                }
            }

            if (p_D_01F6F960 != NULL && func_0016B4E0(p_D_01F6F960)) {
                shQzero(&sp30, sizeof(func_0016A080_struct));

                sp30.unk4  = p_D_01F6F960->unk0;
                sp30.unk6  = p_D_01F6F960->unk2;
                sp30.unk10 = p_D_01F6F960->unk4;
                sp30.unk14 = p_D_01F6F960->unkC;
                sp30.unk18 = p_D_01F6F960->unk8;
                sp30.unk24 = TAU * p_D_01F6F960->unkE / 4096.0f;
                sp30.unk30 = p_D_01F6F960->unk10;
                sp30.unk34 = p_D_01F6F960->unk16;

                func_0016A080(&sp30);
            }
        }
    }
}

void func_01F6E6E0_sewer_01() {
    func_0016A080_struct sp30;
    sceVu0FVECTOR sp70;
    int var_s0;
    D_01F6F960_struct* p_D_01F6F960;
    int* id;
    SubCharacter* pendulum;
    int temp_id;
    int temp_unk0;

    if (GET_BIT(D_1D3177C, 20)) {
        SET_BIT(D_1D31660, 29);
        return;
    }

    func_0018FE60(sp70);
    var_s0 = 0;

    for (id = &D_01F70700_sewer_01; temp_id = *id; id++) {
        pendulum = shCharacterGetSubCharacter(PENDULUM_CHARA_KIND, temp_id);

        if (pendulum != NULL && SQRT(shVectorDistSq(sp70, &pendulum->pos)) <= 1250.0f) {
            var_s0 = 1;
            break;
        }
    }

    if (!var_s0) {
        return;
    }

    SET_BIT(D_1D31660, 29);

    for (id = &D_01F70710_sewer_01; temp_id = *id; id++) {
        if (shCharacterGetSubCharacter(PENDULUM_CHARA_KIND, temp_id) == NULL) {
            for (p_D_01F6F960 = &D_01F6F960_sewer_01; p_D_01F6F960 != NULL && (temp_unk0 = p_D_01F6F960->unk0); p_D_01F6F960++) {
                if (temp_unk0 == PENDULUM_CHARA_KIND && p_D_01F6F960->unk2 == *id) {
                    break;
                }
            }

            if (p_D_01F6F960 != NULL && func_0016B4E0(p_D_01F6F960)) {
                shQzero(&sp30, sizeof(func_0016A080_struct));

                sp30.unk4  = p_D_01F6F960->unk0;
                sp30.unk6  = p_D_01F6F960->unk2;
                sp30.unk10 = p_D_01F6F960->unk4;
                sp30.unk14 = p_D_01F6F960->unkC;
                sp30.unk18 = p_D_01F6F960->unk8;
                sp30.unk24 = TAU * p_D_01F6F960->unkE / 4096.0f;
                sp30.unk30 = p_D_01F6F960->unk10;
                sp30.unk34 = p_D_01F6F960->unk16;

                func_0016A080(&sp30);
            }
        }
    }
}

void func_01F6E920_sewer_01() {
    short room_name = RoomName();

    D_01F708A8_sewer_01 = 0;
    D_01F70888_sewer_01 = 0;

    switch (room_name) {
        case 0x5B:
            if (!GET_BIT(D_1D31660, 30)) {
                SET_BIT(D_1D31660, 30);
            }

            break;
        case 0x5E:
            D_01F70880_sewer_01 = 0;

            if (GET_BIT(D_1D31644, 1)) {
                D_01F70880_sewer_01++;
            }

            if (func_00199C70(3)) {
                SET_BIT(D_1D316AC, 27);
            }
            /* fallthrough */
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5A:
        case 0x5C:
        case 0x5D:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
            break;
    }
}

void func_01F6EA00_sewer_01() {
    sceVu0FMATRIX* sp20[4];
    sceVu0FMATRIX* sp30[4];
    sceVu0FMATRIX sp40;
    SubCharacter* sewer_monster;
    int temp_a0;

    switch ((short) RoomName()) {
        case 0x59:
            if (func_001909B0() == 1) {
                clAddDynamicWall(&D_01F6FDE0_sewer_01);
            }

            break;
        case 0x5B:
            if (!GET_BIT(D_1D31660, 17)) {
                func_0016CA40(9);
            }

            break;
        case 0x5E:
            if (GET_BIT(D_1D31644, 1)) {
                if (D_01F70880_sewer_01) {
                    temp_a0 = 1;
                } else {
                    sewer_monster = shCharacterGetSubCharacter(SEWER_MONSTER_CHARA_KIND, 164);
                    func_0016CBD0(sp20, sp30, 5);
                    shMatrixCopy(sp40, sp20[0]);
                    shVectorCopy(&sewer_monster->pos, sp40[3]);
                    func_001DC9E0(sewer_monster, 1);
                    func_001E22F0(SEWER_MONSTER_CHARA_KIND, 164, 1);
                    D_01F70880_sewer_01++;
                }

                func_0016CA40(1);
            } else {
                func_001DC9E0(shCharacterGetSubCharacter(SEWER_MONSTER_CHARA_KIND, 164), 0);
                func_001E22F0(SEWER_MONSTER_CHARA_KIND, 164, 0);
            }

            if (func_00190950() == 1) {
                clAddDynamicWall(&D_01F6FBB0_sewer_01);
            }

            break;
        case 0x60:
            if (GET_BIT(D_1D31660, 26) && !GET_BIT(D_1D31660, 27)) {
                func_01F6E570_sewer_01();
            }

            if (GET_BIT(D_1D31660, 28) && !GET_BIT(D_1D31660, 29)) {
                func_01F6E6E0_sewer_01();
            }

            if (func_001909B0() == 1) {
                clAddDynamicWall(&D_01F70060_sewer_01);
            }
            /* fallthrough */
        case 0x57:
        case 0x58:
        case 0x5A:
        case 0x5C:
        case 0x5D:
        case 0x5F:
        case 0x61:
        case 0x62:
            break;
    }
}
