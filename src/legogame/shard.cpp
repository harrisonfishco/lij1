// legogame/shard.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// saga-pc's shard sub-object, trimmed to what this function proves: the
// collected flag, a one-bit field at bit 3 of the byte at 0x3c (the
// disassembly shr 3 and ands 1 to read it). Bits 0-2 of that byte are
// unknown.
struct SHARD {
    unsigned char pad_00[0x3c];
    u8 : 3;           // bits 0-2: unknown flags
    u8 collected : 1; // bit 3
};

// saga-pc's GIZMO. Offset 0x00 holds a type-specific sub-object pointer (a
// union in the real GIZMO); trimmed to what this proves: the shard at 0x00.
struct GIZMO {
    SHARD *shard; // 0x00
};

// from saga-pc legogame/shard.cpp
// FUNCTION: LEGOINDY 0x005bc2a0
extern "C" i32 Shard_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    return gizmo->shard->collected;
}
