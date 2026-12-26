// gameapi/gameliball.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// saga-pc's SFX_GROUP (legoapi/render/core/gameliball.h), trimmed to what
// this function proves: the sample count, an i16 at 0x00 of an 8-byte
// element (the disassembly movsx'es a word at [group_id * 8]). The rest of
// the element - first_sample and the others - comes with the functions that
// need them.
struct SFX_GROUP {
    i16 sample_count; // 0x00
    unsigned char pad_02[6];
};

// saga-pc's group table (gameliball.cpp: `SFX_GROUP NuSound3Groups[128] =
// {0}`), based at 0x9e353a in the zeroed part of .data. The count is
// saga-pc's; LIJ1's is unproven - this match depends on the base and the
// 8-byte stride, not the count.
// GLOBAL: LEGOINDY 0x009e353a
static SFX_GROUP NuSound3Groups[128] = {0};

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x0054f200
i32 GroupBuffer_GetNumInGroup(i32 group_id) {
    return NuSound3Groups[group_id].sample_count;
}
