// legoapi/gizspinner.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/door/gizspinner.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}
extern "C" {}
extern "C" {}

// Not paired with a LIJ1 address: the functions here need it.
static i32 GizSpinner_WithinOutput(GIZSPINNER_s *spinner) {
    NUINSTANIM *instance;
    if (spinner != NULL && spinner->anim_set != NULL && spinner->primary_anim_obj != NULL &&
        (instance = spinner->primary_anim_obj->instance_animation) != NULL) {
        f32 length = (f64)spinner->primary_anim_obj->end_frame - spinner->primary_anim_obj->start_frame + 1.0;
        f32 margin = length / 40.0;
        for (i32 output = 0; output < spinner->output_count - 1; ++output) {
            f32 point = spinner->animation_points[output + 1];
            if (instance->ltime < (f64)point + margin && instance->ltime > (f64)point - margin) {
                return output;
            }
        }
        if (instance->ltime < (f64)length + margin && instance->ltime > (f64)length - margin) {
            return spinner->output_count - 1;
        }
    }
    return -1;
}

extern "C" {}

// FUNCTION: LEGOINDY 0x005a61b0
extern "C" NUVEC *GizSpinner_GetPos(GIZMO *gizmo_pointer) {
    GIZMO *gizmo = gizmo_pointer;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    return &gizmo->spinner->position;
}

// FUNCTION: LEGOINDY 0x005a6450
extern "C" void GizSpinner_GetSpinnerPos(GIZSPINNER_s *spinner, NUVEC *position) {
    if (position != NULL && spinner != NULL) {
        *position = spinner->position;
    }
}

extern "C" {}

// FUNCTION: LEGOINDY 0x005a6e40
extern "C" i32 GizSpinner_GetOutput(GIZMO *gizmo_pointer, i32 output_index, i32 unused) {
    GIZSPINNER_s *spinner = gizmo_pointer->spinner;
    if (spinner != NULL) {
        return GizSpinner_WithinOutput(spinner) == output_index;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005a79d0
extern "C" f32 GizSpinner_GetNearestTargetPoint(GIZSPINNER_s *spinner, NUVEC *origin, NUVEC *position, NUVEC *direction,
                                                i32 check_direction) {
    NUVEC positions[8];
    NUVEC directions[8];
    f32 nearest_distance = 1000000000.0f;
    NUVEC *nearest_position = NULL;
    NUVEC *nearest_direction = NULL;
    i32 in_front = 0;
    i32 count = GizSpinner_GetTargetPoints(spinner, positions, directions);
    if (count == 0 || origin == NULL) {
        return -1.0f;
    }
    for (i32 i = 0; i < count; ++i) {
        f32 distance = NuVecDistSqr(origin, &positions[i], NULL);
        if (check_direction != 0) {
            u16 angle = spinner->angle_offset - (0x10000 / spinner->type) * i - spinner->rotation - spinner->initial_rotation + 0x4000;
            NUVEC offset;
            in_front = 0;
            NuVecSub(&offset, origin, &spinner->position);
            NuVecRotateY(&offset, &offset, angle);
            if (offset.z >= 0.0f) {
                in_front = 1;
            }
        }
        if (distance < nearest_distance) {
            if (check_direction != 0) {
                if (in_front != 0) {
                    nearest_distance = distance;
                    nearest_position = &positions[i];
                    nearest_direction = &directions[i];
                }
            } else {
                nearest_distance = distance;
                nearest_position = &positions[i];
                nearest_direction = &directions[i];
            }
        }
    }
    if (nearest_position == NULL) {
        return -1.0f;
    }
    *position = *nearest_position;
    *direction = *nearest_direction;
    return nearest_distance;
}
