// legogame/gizpanel.cpp: placed by hand; the neighbour heuristic had put
// this function in fade.cpp (GizPanel and FadeSystem are different
// source files), saga keeps it in legogame/gizpanel.cpp.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

#define PANEL_IN_USE 1

// saga-pc's PANEL_MOVEMENT, trimmed to what this function proves: the
// in-use flag, a byte at 0x62 (the disassembly movzx'es it and ANDs 1).
// The rest - the NUMTX matrix at 0x00, the name, the position - comes with
// the functions that need them.
struct PANEL_MOVEMENT {
    unsigned char pad_00[0x62];
    u8 flags; // 0x62: bit 0 = in use
};

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOINDY 0x0048efb0
extern "C" i32 GizPanel_BeingUsed(PANEL_MOVEMENT *panel) {
    return panel->flags & PANEL_IN_USE;
}
