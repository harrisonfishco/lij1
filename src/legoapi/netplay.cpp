// legoapi/netplay.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00acd3d4
void *LevelHackData = 0;
// GLOBAL: LEGOINDY 0x00acd3d8
i32 LevelHackDataSize = 0;
// GLOBAL: LEGOINDY 0x00acd3dc
void *OldLevelHackData = 0;
// GLOBAL: LEGOINDY 0x00acd558
f32 LevelHackSendTimer = 0;

// FUNCTION: LEGOINDY 0x005fa270
void *SetLevelHack(i32 size) {
    memset(OldLevelHackData, 0, 0x80);
    memset(LevelHackData, 0, 0x80);
    LevelHackSendTimer = 0.0f;
    LevelHackDataSize = size;
    return OldLevelHackData;
}

// FUNCTION: LEGOINDY 0x005fa320
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
    return (high << 16) | low;
}

// FUNCTION: LEGOINDY 0x005fa330
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
    return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// FUNCTION: LEGOINDY 0x005fa360
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
    *high = (value >> 16);
    *low = value;
}

// FUNCTION: LEGOINDY 0x005fa380
extern "C" void NetPlay_Unpack8x4(i32 value, u8 *a, u8 *b, u8 *c, u8 *d) {
    *a = ((u32)value >> 26) & 0x3f;
    *b = (value >> 16);
    *c = (value >> 8);
    *d = value;
}
