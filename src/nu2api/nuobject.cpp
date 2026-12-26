// nu2api/nuobject.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

// saga-pc's fade group, trimmed to what this function proves: the active
// flag, a word at 0x00. The rest of its 0x40 bytes comes with the functions
// that need them.
struct PC_NUFADEGROUP {
    i16 active; // 0x00
};

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOINDY 0x00652ea0
void NuFadeObjFreeGrp(PC_NUFADEGROUP *group) {
    group->active = 0;
}
