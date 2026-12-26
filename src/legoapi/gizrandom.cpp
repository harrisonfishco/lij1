// legoapi/gizrandom.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/trigger/gizrandom.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x006498c0
i32 GizRandom_GetOutput(GIZMO *gizmo, i32 output_index, i32 unused) {
    GIZRANDOM *random = (GIZRANDOM *)gizmo->object;
    if ((random->flags & 1) == 0) {
        return 0;
    }
    return output_index == random->selected_output;
}

// FUNCTION: LEGOINDY 0x006498e0
char *GizRandom_GetOutputName(GIZMO *unused0, i32 unused1) {
    return ((char *)("Random Output"));
}

// FUNCTION: LEGOINDY 0x006498f0
i32 GizRandom_GetNumOutputs(void *gizmo_pointer) {
    GIZMO *gizmo = (GIZMO *)gizmo_pointer;
    return gizmo->random->output_count;
}

// FUNCTION: LEGOINDY 0x00649900
void GizRandom_Activate(GIZMO *gizmo, i32 active) {
    GIZRANDOM *random = (GIZRANDOM *)gizmo->object;
    i32 roll;
    i32 cumulative_weight = 0;
    i32 i;
    if (active != 0) {
        random->flags |= 1;
        random->selected_output = -1;
        roll = 1 - (i32)((f64)qrand() * PlayerRandomScale * -100.0);
        for (i = 0; i < random->output_count; ++i) {
            if (roll >= cumulative_weight && roll <= cumulative_weight + random->output_weights[i]) {
                random->selected_output = i;
                break;
            }
            cumulative_weight += random->output_weights[i];
        }
    } else {
        random->flags &= (u8)~1;
    }
}
