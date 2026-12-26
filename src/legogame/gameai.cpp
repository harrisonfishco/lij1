// legogame/gameai.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

static i32 AtOnce_attackersPerRow = 32;

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x004449d0
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
    if (attackers < 0) {
        attackers = 0;
    }
    AtOnce_attackersPerRow = attackers;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOINDY 0x00445a10
i32 AI_GetMaxGizmos(void *world_ptr) {
    return 32;
}
