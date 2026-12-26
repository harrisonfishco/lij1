// legoapi/gizportal.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/transport/gizportal.h"
#include "nu2api/nu3d/nuportal.h"
#include <string.h>

#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x0093a614
char *PortalRegistrationPrefix = "portal_";
// GLOBAL: LEGOINDY 0x0093a6c0
static char portal_output_name[64] = "Active";
// GLOBAL: LEGOINDY 0x00ad4754
static char portal_gizmo_name[16] = {0};

// FUNCTION: LEGOINDY 0x00648f70
char *Portal_GetGizmoName(GIZMO *gizmo) {
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    sprintf(portal_gizmo_name, "%s%d", PortalRegistrationPrefix, gizmo->portal->id);
    return portal_gizmo_name;
}

// FUNCTION: LEGOINDY 0x00648fb0
i32 Portal_GetOutput(GIZMO *gizmo, i32 output, i32 include_inactive) {
    if (gizmo != NULL && gizmo->object != NULL && (gizmo->portal->flags & 1) != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00648fe0
char *Portal_GetOutputName(GIZMO *gizmo, i32 output) {
    return portal_output_name;
}

// FUNCTION: LEGOINDY 0x00648fd0
i32 Portal_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00648ff0
void Portal_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        NuPortalSetActiveDirect((NUPORTAL *)gizmo->object, active);
    }
}

// FUNCTION: LEGOINDY 0x00649010
i32 Portal_ActivateRev(GIZMO *gizmo, i32 inactive, i32 check) {
    NUPORTAL *portal;
    if (gizmo == NULL || gizmo->object == NULL) {
        return 0;
    }
    portal = (NUPORTAL *)gizmo->object;
    if ((check & 1) != 0) {
        u8 flags = portal->flags;
        if (inactive != 0 && inactive != (flags & NUPORTAL_FLAG_ACTIVE)) {
            return 0;
        }
        return 1;
    }
    NuPortalSetActiveDirect(portal, inactive == 0);
    return 1;
}

// FUNCTION: LEGOINDY 0x00649110
void *Portals_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
    return GizmoBufferAlloc(buffer, end, 4);
}

// FUNCTION: LEGOINDY 0x00649130
void Portals_ClearProgress(void *world, void *progress_ptr) {
    if (progress_ptr != NULL) {
        *(u32 *)progress_ptr = 0xffffffff;
    }
}
