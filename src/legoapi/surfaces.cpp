// legoapi/surfaces.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/misc/gamemain.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x005dec60
void SurfaceMaskOn(u32 *surface_mask) {
    *surface_mask = 0x20;
}

// FUNCTION: LEGOINDY 0x005dec70
void SurfaceMaskOff(u32 *surface_mask) {
    *surface_mask = 0;
}

// FUNCTION: LEGOINDY 0x005df180
void Surface_Deflect(NUVEC *normal, NUVEC *movement, NUVEC *result, i32 mode) {
    f32 correction;
    correction = (-movement->x * normal->x) + (-movement->y * normal->y) + (-movement->z * normal->z);
    if (mode == 2) {
        correction = correction + FRAMETIME * (f64)0.015f;
    } else if (mode == 1) {
        correction = correction - FRAMETIME * (f64)0.006f;
    }
    result->x = movement->x + normal->x * correction;
    result->y = movement->y + normal->y * correction;
    result->z = movement->z + normal->z * correction;
}
