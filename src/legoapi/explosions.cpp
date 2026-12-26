// legoapi/explosions.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/items/fx/explosions.h"
#include "legoapi/misc/gamemain.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00acc0d0
EXPLOSION Explosions[8] = {0};
// GLOBAL: LEGOINDY 0x00acc290
static i32 i_explosion = 0;

// FUNCTION: LEGOINDY 0x005dae00
void ResetExplosions(void) {
    memset(Explosions, 0, sizeof(Explosions));
    i_explosion = 0;
}

/* Native draw entry is a genuine one-byte RET. */
// FUNCTION: LEGOINDY 0x005daed0
void DrawExplosions(void) {
}

// FUNCTION: LEGOINDY 0x005db710
void UpdateExplosions(void) {
    i32 i;
    EXPLOSION *explosion = Explosions;
    f32 time;
    for (i = 0; i < 8; ++i, ++explosion) {
        if (explosion->time < explosion->duration) {
            time = FRAMETIME + explosion->time;
            explosion->time = time;
            if (explosion->time >= explosion->duration) {
                explosion->time = explosion->duration;
            } else {
                if (explosion->owner != NULL && (explosion->owner->flags_1fc & APIOBJECT_FLAG_IN_USE) == 0) {
                    explosion->owner = NULL;
                }
                UpdateExplosion_Generic(explosion);
            }
        }
    }
}
