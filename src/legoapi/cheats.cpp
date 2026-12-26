// legoapi/cheats.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/core/config/cheats.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00acc2b0
static f32 Cheat_PowerUpTime = 0;
i32 ONEPLAYERPOWERUPS = 1;

// Not paired with a LIJ1 address: the functions here need it.
extern "C" void Cheats_Update(void) {
    if (ONEPLAYERPOWERUPS == 0 && Cheat_PowerUpTime > 0.0f) {
        Cheat_PowerUpTime -= FRAMETIME;
        if (Cheat_PowerUpTime <= 0.0f) {
            GameAudio_PlaySfx(0x52, NULL, 0, 0);
        } else {
            GameAudio_PlaySfx(0x51, NULL, 0, 0);
            ConstantRumble(NULL, (f32)(qrand() * (1.0f / 65535.0f) * NuQFntHalfScale), 0.0f);
        }
    }
}

// FUNCTION: LEGOINDY 0x005dc9e0
void Cheats_Reset(void) {
    Cheat_PowerUpTime = 0.0f;
    Cheats_SetFlags();
}

// FUNCTION: LEGOINDY 0x005dc9f0
void Cheats_FrameUpdate(void) {
    Cheats_Update();
    Cheats_SetFlags();
}
