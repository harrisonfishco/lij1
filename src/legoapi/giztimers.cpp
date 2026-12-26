// legoapi/giztimers.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmos/trigger/giztimer.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00649ca0
char *GizTimer_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? gizmo->timer->name : NULL;
}

// FUNCTION: LEGOINDY 0x00649cc0
i32 GizTimer_GetOutput(GIZMO *gizmo, i32 unused1, i32 unused2) {
    GIZTIMER *timer = (GIZTIMER *)gizmo->object;
    if (timer->flags & 1) {
        return timer->time_remaining <= 0.0f;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00649ce0
char *GizTimer_GetOutputName(GIZMO *gizmo, i32 output_index) {
    return "Ping";
}

// FUNCTION: LEGOINDY 0x00649cf0
i32 GizTimer_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00649d00
void GizTimer_Activate(GIZMO *gizmo, i32 active) {
    GIZTIMER *timer = (GIZTIMER *)gizmo->object;
    if (timer->flags & 2) {
        timer->time_remaining = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)timer->start_time);
    } else {
        timer->time_remaining = timer->start_time;
    }
    if (active != 0) {
        timer->flags |= 1;
    } else {
        timer->flags &= (u8)~1;
    }
}
