// legoapi/pushblocks.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/actions/movement/pushblocks.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}
extern "C" {}

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x005ee7e0
void Push_Reset(void *world, void *, void *progress) {
    ResetPushProgress(static_cast<WORLDINFO *>(world), progress);
}

// FUNCTION: LEGOINDY 0x005ee980
char *GizPush_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL) {
        return gizmo->push_block->name;
    }
    return NULL;
}

extern "C" {}
extern "C" {}
