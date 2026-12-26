// legoapi/gizspecial.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmos/trigger/gizspecial.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct gizspecial_progress_s { // size 0x40
    u32 active[8];                     // 0x00
    u32 reversed[8];                   // 0x20
} GIZSPECIAL_PROGRESS;

// FUNCTION: LEGOINDY 0x0063be50
void GizSpecial_Activate(GIZMO *gizmo, i32 active) {
    GIZSPECIAL_s *special;
    if (gizmo == NULL || gizmo->object == NULL) {
        return;
    }
    special = (GIZSPECIAL_s *)gizmo->object;
    if (active != 0) {
        GameAnimSet_JumpToStart(special->anim_set);
        GameAnimSet_Play(special->anim_set, 1.0f, 1);
        special->flags |= GIZSPECIAL_ACTIVE;
    } else {
        GameAnimSet_Stop(special->anim_set);
        special->flags &= ~GIZSPECIAL_ACTIVE;
    }
}

// FUNCTION: LEGOINDY 0x0063bea0
i32 GizSpecial_ActivateRev(GIZMO *gizmo, i32 reverse, i32 check) {
    GIZSPECIAL_s *special;
    if (gizmo == NULL) {
        return 0;
    }
    if (gizmo->object == NULL) {
        return 0;
    }
    special = (GIZSPECIAL_s *)gizmo->object;
    if ((check & 1) != 0) {
        return (special->flags & GIZSPECIAL_REVERSED) != reverse;
    }
    if (reverse != 0) {
        GameAnimSet_Play(special->anim_set, -1.0f, 1);
        special->flags |= GIZSPECIAL_REVERSED;
    } else {
        GameAnimSet_Play(special->anim_set, 1.0f, 1);
        special->flags &= ~GIZSPECIAL_REVERSED;
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x0063bf20
void GizSpecial_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL && gizmo->object != NULL) {
        GameAnimSet_SetVisibility(gizmo->special->anim_set, visible);
    }
}

// FUNCTION: LEGOINDY 0x0063c0c0
void *GizSpecial_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
    return GizmoBufferAlloc(buffer, end, 64);
}

// FUNCTION: LEGOINDY 0x0063c0e0
void GizSpecial_ClearProgress(void *world_ptr, void *progress_ptr) {
    GIZSPECIAL_PROGRESS *progress = (GIZSPECIAL_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->active, 0xff, sizeof(progress->active));
    memset(progress->reversed, 0, sizeof(progress->reversed));
}
