// legoapi/grapples.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include <stdio.h>
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct {
    u32 enabled[1];
    u32 visible[1];
} GRAPPLE_PROGRESS;

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x0059d170
    char *Grapple_GetOutputName(GIZMO *gizmo, i32 output) {
        switch (output) {
            case GRAPPLE_OUTPUT_OCCUPIED:
                return "Occupied";
            case GRAPPLE_OUTPUT_OCCUPIED_BY_2:
                return "Occupied By 2";
        }
        return "Active";
    }
}

// FUNCTION: LEGOINDY 0x0059d190
extern "C" i32 Grapple_GetNumOutputs(GIZMO *unused) {
    return 3;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0059d1a0
    void *Grapples_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
        return GizmoBufferAlloc(buffer, end, 0x8);
    }

    // FUNCTION: LEGOINDY 0x0059d1c0
    void Grapples_ClearProgress(void *owner, void *progress_ptr) {
        GRAPPLE_PROGRESS *progress = (GRAPPLE_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        progress->enabled[0] = 0xffffffffu;
        progress->visible[0] = 0xffffffffu;
    }
}
extern "C" {}
extern "C" {}
extern "C" {}
