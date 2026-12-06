#ifndef FOG_H
#define FOG_H

#include "sh2_common.h"
#include "shared/Fog/fog.h"

typedef enum {
    WindKind_RandomXz01     = 1,
    WindKind_Still          = 2,
    WindKind_RandomXz03     = 3,
    WindKind_FastRandomX    = 4,
    WindKind_Circular05     = 5,
    WindKind_Circular06     = 6,
    WindKind_Circular07     = 7,
    WindKind_Circular08     = 8,
    WindKind_Circular09     = 9,
    WindKind_Circular10     = 10,
    WindKind_Circular11     = 11,
    WindKind_Circular12     = 12,
    WindKind_GentleBreeze   = 13,
    WindKind_RandomXyz14    = 14,
    WindKind_SlowCircular   = 15,
    WindKind_SlowerRandomXz = 16,
    WindKind_SlowRandomXz   = 17,
    WindKind_RandomXyz18    = 18,
} WindKind;

void fogInit(void);

void fog_set_defpacket(void);

void fogSetEnvironment(FOG_ENV_DATA* edata);

void fogInitScreen(void);

void fogInitWind(void);

void fogChangeWind(int wind);

void fogInitParticle(void);

void fog_init_part_sub(FOG_PART_DATA* pd);

void fog_part_newpos(FOG_PART_DATA* pd);

void fogResetWall(void);

void fogSetWall(void* Vector);

void fogResetObj(void);

void fogSetObj(u_long ID, void* Center, float Size);

void fogMoveObj(u_long ID, void* Center);

void fogSetObj2(u_long ID, void* Center, float Size);

void fogEraseObj(u_long ID);

void fogSetObjSize(u_long ID, float Size);

FOG_OBJ_DATA* fogGetObj(u_long ID);

void fogMoveParticle(void);

void fog_load_objdata(void);

void fog_set_stay(void);

void fog_part_wall(void);

void fog_part_grid(void);

void fog_part_obj(void);

void fog_part_obj2(void);

void fog_part_alp(void);

void fog_part_clamp(void);

void fogMakePacket(void);

void fog_view_screen_fog(void);

void fogSetColor(u_char r, u_char g, u_char b, u_char a);

void fogSetPartNum(int PartNum);

void fogSetProjection(float Projection);

void fogSetFloorY(float FloorY);

void fogSetWorldScreenM(void* WorldScreenM);

void fogSetWorldViewM(void* WorldViewM);

void fogSetWorldPosV(void* WorldPosV);

void fogSetStayPos(void* WorldPosV);

void fogResetStayPos(void);

void fogSetStayPoint(void* StayPoint);

void fogResetStayPoint(void);

void fogSetCameraPosV(void* CameraPosV);

void fogSetLocalPosV(void);

void fogSetSpeedLevel(float SpeedLevel);

u_long* fogTex0Adr(void);

#endif // FOG_H
