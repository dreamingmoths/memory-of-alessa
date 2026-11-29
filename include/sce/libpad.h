// kudos: https://github.com/OpenGOAL-Mods/OG-Mod-Base/blob/main/game/sce/libpad.h
#ifndef LIB_PAD_H
#define LIB_PAD_H

#include "common.h"

// CONTROLLER STATES
#define scePadStateDiscon	(0)
#define scePadStateFindPad	(1)
#define scePadStateFindCTP1	(2)
#define scePadStateExecCmd	(5)
#define scePadStateStable	(6)
#define scePadStateError	(7)
#define scePadStateClosed	( 99 )

// CONTROLLER MODE CHECK
#define InfoModecurID		(1)
#define InfoModeCurExID		(2)
#define InfoModeCurExOffs	(3)
#define InfoModeIdTable		(4)

// CONTROLLER TYPE
#define DIGITAL_CONTROLLER   4
#define DUALSHOCK_CONTROLLER 7
#define DUALSHOCK2_CONTROLLER DUALSHOCK_CONTROLLER
#define NEGCON_CONTROLLER    2
#define JOYSTICK_CONTROLLER  5
#define NAMCOGUN_CONTROLLER  6

// ASYNC FUNCTIONS RESULT
#define scePadReqStateComplete	(0)
#define scePadReqStateFaild	    (1)
#define scePadReqStateFailed	(1)
#define scePadReqStateBusy	    (2)

// MACROS FOR BUTTON BITFIELD

#define scePadButtonSelect      (1 << 0)
#define scePadButtonL3          (1 << 1)
#define scePadButtonR3          (1 << 2)
#define scePadButtonStart       (1 << 3)
#define scePadButtonDpadUp      (1 << 4)
#define scePadButtonDpadRight   (1 << 5)
#define scePadButtonDpadDown    (1 << 6)
#define scePadButtonDpadLeft    (1 << 7)
#define scePadButtonL2          (1 << 8)
#define scePadButtonR2          (1 << 9)
#define scePadButtonL1          (1 << 10)
#define scePadButtonR1          (1 << 11)
#define scePadButtonTriangle    (1 << 12)
#define scePadButtonCircle      (1 << 13)
#define scePadButtonCross       (1 << 14)
#define scePadButtonSquare      (1 << 15)


int scePadPortOpen(int port, int slot, void* data);
int scePadGetState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadRead(int port, int slot, u_char* data);
int scePadSetActDirect(int port, int slot, u_char* data);
int scePadSetActAlign(int port, int slot, u_char* data);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadGetReqState(int port, int slot);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);

#endif LIB_PAD_H
