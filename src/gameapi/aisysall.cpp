// gameapi/aisysall.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

struct AISYS;
struct AIPACKET;

// saga-pc's AISCRIPTPROCESS, trimmed to what this function proves: the
// script timer at 0x24 (saga-pc's own offset comment agrees, and the
// disassembly reads [processor + 0x24]). The full struct - with its path,
// stack and packet members - comes with the functions that need it.
struct AISCRIPTPROCESS {
    unsigned char pad_00[0x24];
    f32 script_timer; // 0x24
};

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOINDY 0x0067aaa0
f32 Condition_Timer(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char *argument, void *initialized_argument) {
    return processor->script_timer;
}

// from saga-pc gameapi/aisysall.c
// FUNCTION: LEGOINDY 0x0067ab00
f32 Condition_AlwaysTrue(AISYS *sys, AISCRIPTPROCESS *processor, AIPACKET *packet, char *argument, void *initialized_argument) {
    union {
        void *pointer;
        f32 value;
    } result;

    result.pointer = initialized_argument;
    return result.value;
}
