// legoapi/parts.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <stdio.h>
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include <float.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x009353e0
static i32 PartVectorSpreadDegrees = 30;

// FUNCTION: LEGOINDY 0x005db860
void InitPartTable(char **names) {
    i32 count = 0;
    part_debris_count = count;
    PDebNameList = names;
    if (names != NULL && *names != NULL) {
        while (*names != NULL) {
            names++;
            count++;
        }
        part_debris_count = count;
    }
}

// FUNCTION: LEGOINDY 0x005dba00
i32 FindPartDebris(PARTDEBRISSYS *system, char *name) {
    i32 index;
    if (system != NULL) {
        for (index = system->named_count; index < system->capacity; ++index) {
            if (NuStrICmp(name, system->entries[index].name) == 0) {
                return system->entries[index].id;
            }
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005dbb70
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position) {
    i32 effect;

    if (sys == NULL || index < 0 || index >= part_debris_count) {
        return;
    }
    effect = sys->entries[index].id;
    if (effect == -1) {
        return;
    }
    AddFiniteShotPART(effect, position, 1);
}

// FUNCTION: LEGOINDY 0x005dbf40
void MakePartVector(NUVEC *velocity, NUVEC *direction, f32 scale) {
    if (direction != NULL) {
        i32 spread;
        u16 z_random;
        u16 x_random;
        FindAnglesZX(direction, NULL, NULL);
        *velocity = v010;
        spread = PartVectorSpreadDegrees * 2 + 1;
        z_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((PartVectorSpreadDegrees << 16) / 360));
        x_random = (u16)(qrand() / (65535 / ((spread << 16) / 360) + 1) - ((PartVectorSpreadDegrees << 16) / 360));
        NuVecRotateZ(velocity, velocity, (u16)(z_random + temp_xrot));
        NuVecRotateX(velocity, velocity, (u16)(x_random + temp_zrot));
        NuVecScale(velocity, velocity, scale);
    } else {
        f64 random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        velocity->x = (f32)(random + random - 1.0);
        if (AreaPickupGravity == 0.0f) {
            velocity->y = 0.0f;
        } else {
            velocity->y = (f64)qrand() * (1.0f / 65535.0f) + 1.0;
        }
        random = (f64)qrand() * (f64)(1.0f / 65535.0f);
        velocity->z = (f32)(random + random - 1.0);
        NuVecScale(velocity, velocity, AreaPickupScale);
    }
}
