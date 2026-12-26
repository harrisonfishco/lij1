// legogame/hub.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// saga-pc's file-static scale (legogame/hub.cpp), initialized to 1.0 and
// living at 0x938b74 in .data
// GLOBAL: LEGOINDY 0x00938b74
static f32 Arcade_NeedTwoPlayers_Scale = 1.0f;

// from saga-pc legogame/hub.cpp
// FUNCTION: LEGOINDY 0x0061f190
void Arcade_ResetPanel() {
    Arcade_NeedTwoPlayers_Scale = 1.0f;
}
