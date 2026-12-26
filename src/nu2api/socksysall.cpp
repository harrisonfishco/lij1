// nu2api/socksysall.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

struct NUFPAR; // the parser struct; these functions do not touch it

// saga-pc's sock flags these functions OR in (legoapi/props/system/socksys.h);
// the disassembly proves the values at [sockpar_sock + 0x68].
#define SOCK_FLAG_MID_FORCE_DOWN 8
#define SOCK_FLAG_CLAMP_TARGET_Y 0x20
#define SOCK_FLAG_TURN_OFF 0x100
#define SOCK_FLAG_SCALE_LATERAL_OFFSET 0x200
#define SOCK_FLAG_MISC_1 0x800
#define SOCK_FLAG_MISC_2 0x1000
#define SOCK_FLAG_TWO_PLAYER_VERTICAL_SEPARATION 0x4000

// saga-pc's SOCK, trimmed to what these functions prove: the looping byte at
// 0x33 and the flags word at 0x68. The rest comes with the functions that
// need them.
struct SOCK {
    unsigned char pad_00[0x33];
    u8 looping; // 0x33
    unsigned char pad_34[0x34];
    u16 flags; // 0x68
};

// saga-pc's sock global, at 0x2a14a6c in the zeroed part of .data: NULL
// until the sock system sets it
// GLOBAL: LEGOINDY 0x2a14a6c
static SOCK *sockpar_sock = 0;

// saga-pc has these static (its command table references them); nothing here
// references them, so a static would never be emitted - external linkage
// keeps the same bytes

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x006576d0
void SockParCircuit(NUFPAR *parser, void *context) {
    sockpar_sock->looping = 1;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657810
void SockParMidForceDown(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_MID_FORCE_DOWN;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657840
void SockParCamScaleLateral(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_SCALE_LATERAL_OFFSET;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657d70
void SockParMisc1(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_MISC_1;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657d80
void SockParMisc2(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_MISC_2;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657ba0
void SockParCamPullBackYRef(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_TWO_PLAYER_VERTICAL_SEPARATION;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657df0
void SockParTurnOff(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_TURN_OFF;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00657bf0
void SockParYLimits(NUFPAR *parser, void *context) {
    sockpar_sock->flags |= SOCK_FLAG_CLAMP_TARGET_Y;
}
