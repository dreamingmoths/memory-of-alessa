#ifndef HOSPITAL_B_00_H
#define HOSPITAL_B_00_H

#include "common.h"
#include "Chacter/m3_bgobj.h"
#include "Chacter/m3_sc.h"

typedef struct {
    int unk0;
    int unk4;
    u_char pad8[8];
    float unk10;
    float unk14;
    float unk18;
} unk_01F6E230_hospital_b_00_struct;

typedef struct {
    short unk0;
    short unk2;
    int unk4;
    int unk8;
    short unkC;
    short unkE;
    short unk10;
    short pad12;
    short pad14;
    short unk16;
} Unk01F6F8C0;

typedef struct {
    int unk0;
    int unk4;
} Unk01F70510;

typedef struct {
    int pad0;
    short unk4;
    short unk6;
    short pad8;
    short padA;
    int padC;
    float unk10;
    float unk14;
    float unk18;
    int pad1C;
    int pad20;
    float unk24;
    int pad28;
    int pad2C;
    int unk30;
    int unk34;
} Unk01F6E360;

/**
 * @brief Deletes nurses from the birthday room based on drug & ammo points.
 */
void func_01F6E5B0_hospital_b_00(void);

void func_01F6DBF0_hospital_b_00(void);
void func_01F6E4E0_hospital_b_00(void);
void func_01F6DD80_hospital_b_00(void);
void func_01F6E360_hospital_b_00(void);
void func_01F6E980_hospital_b_00(void);

void fontClear(void);
int func_00168440(void);
int func_0016C190(void);
void func_0016C1A0(void);
void func_0016C1B0(void);
int func_0016C1C0(int);
void func_0016C3C0(void);
int func_0016BED0(int, int);
int func_00190A20(int);
int func_00190C00(void);
void func_001C2290(int, float);
void func_0016CA40(int);
void func_00189F00(u_short);
void func_00189FA0(int, int);
int func_00190050(void);
int func_00190950(void);
int func_0019B580(int);
void func_0019F820(void);
void func_002FE380(void);
void func_001602D0(int, int, int, float);
int func_001646C0(void);
int func_0016C540(int*, int*);
void func_0019B4B0(int);
int func_001C2580(int);
void func_0016A080(void*);
int func_0016B4E0(void*);
int RoomName(void);
u_char GetActionLevel(void);
int GetItemCount(int);
int SeCall(int, float, float);
float shGetDT(void);
void clAddDynamicWall(int*);
void clAddDynamicFloor(int*);
void shQzero(void*, int);

void* func_00190AC0(void);

extern Unk01F6F8C0 D_01F6F8C0_hospital_b_00[];

extern Unk01F70510 D_01F70510_hospital_b_00[];

extern int D_01F70528_hospital_b_00;
extern int D_01F70540_hospital_b_00;
extern int birthday_room_ammo_total;
extern int birthday_room_drug_total;

extern int D_01F70640_hospital_b_00[];
extern int D_01F706C0_hospital_b_00;

extern int D_01F70600_hospital_b_00;
extern float D_01F70608_hospital_b_00;
extern int D_01F70610_hospital_b_00;
extern int D_01F70618_hospital_b_00;
extern int D_01F70620_hospital_b_00;
extern int D_01F70628_hospital_b_00;
extern int D_01F70630_hospital_b_00;
extern int D_01F706C8_hospital_b_00;
extern int D_01F706D0_hospital_b_00;
extern int D_01F706D8_hospital_b_00;
extern int D_01F706E0_hospital_b_00;
extern int D_01F706E8_hospital_b_00;
extern int D_01F706F0_hospital_b_00;
extern int D_01F6FC20_hospital_b_00;
extern int D_01F6FCC0_hospital_b_00;
extern int D_01F6FEA0_hospital_b_00;
extern int D_01F70030_hospital_b_00;
extern int D_01F702B0_hospital_b_00;
extern int D_01F70350_hospital_b_00;
extern int D_01F70490_hospital_b_00;
extern int D_01F704F0_hospital_b_00;

extern int birthday_ampoules;
extern int birthday_first_aid_kits;
extern int birthday_handgun_bullets;
extern int birthday_health_drinks;
extern int birthday_shotgun_shells;
extern int birthday_submachine_gun_bullets;

extern u_int D_01F706F8_hospital_b_00;
extern u_int D_01D31640[];
extern u_int D_1D31644[];
extern u_int D_1D31648[];
extern u_int D_1D31694[];
extern u_int D_1D31698[];
extern u_int D_1D316F4[];
extern u_int D_1D31728[];
extern u_int D_1D317C0[];
extern u_int D_1D3172C[];
extern u_int D_1D3177C[];

#endif
