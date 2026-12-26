// legoapi/gizmo.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nustring.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* One empty diagnostic entry is called with varying arguments (none, or the clashing prefix names); it is
 * defined varargs at the end of this unit, so VC8 keeps the calls but knows they preserve every register. */

typedef NUVEC *(*GIZMO_GET_POS_FN)(GIZMO *gizmo);

i32 DefaultGizmo_GetNumOutputs(GIZMO *gizmo);

char *DefaultGizmo_GetOutputName(GIZMO *gizmo, i32 output);
i32 gizmoerrorlogsize = 2048;

// FUNCTION: LEGOINDY 0x005ac820
i32 GizmoFileReadName(char *name) {
    i32 length = EdFileReadChar();
    if (length) {
        EdFileRead(name, length);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005ac860
char *DefaultGizmo_GetOutputName(GIZMO *gizmo, i32 output) {
    return "default";
}

// FUNCTION: LEGOINDY 0x005ac870
i32 DefaultGizmo_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x005ac880
void *GizmoBufferAlloc(VARIPTR *buffer, VARIPTR *end, u32 size) {
    void *allocation = NULL;
    if (buffer != NULL && end != NULL && buffer->addr + size < end->addr) {
        allocation = (void *)((buffer->addr + 15) & ~15u);
        buffer->addr = ((buffer->addr + 15) & ~15u) + size;
        memset(allocation, 0, size);
    }
    return allocation;
}

// GLOBAL: LEGOINDY 0x00aab1cc
GIZMOTYPES *gizmotypes = 0;

// FUNCTION: LEGOINDY 0x005acc90
extern "C" i32 fun_00559a10(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x005ad160
extern "C" i32 ResetGizmoType(GIZMOSYS *system, i32 type_id, char *name) {
    GIZMOSET *set;
    if (type_id == -1 && name != NULL) {
        type_id = GizmoGetTypeIDByName(system, name);
    }
    if (type_id != -1) {
        set = &system->sets[type_id];
        set->count = 0;
        memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005ad1c0
GIZMO *AddGizmo(void *system_ptr, i32 type_id, char *name, void *object) {
    GIZMOSYS *system = (GIZMOSYS *)system_ptr;
    GIZMOTYPES *registry;
    GIZMOSET *set;
    GIZMO *gizmo;
    if (gizmotypes == NULL || system == NULL) {
        return NULL;
    }
    if (name != NULL) {
        type_id = GizmoGetTypeIDByName(system, name);
    }
    registry = gizmotypes;
    if (type_id < 0 || type_id >= registry->count) {
        return NULL;
    }
    set = &system->sets[type_id];
    if (set->count >= set->max_count) {
        return NULL;
    }
    gizmo = &set->gizmos[set->count];
    if (gizmo == NULL) {
        return NULL;
    }
    if (object != NULL) {
        gizmo->object = object;
    }
    gizmo->user_index = 0;
    gizmo->type_id = (u8)type_id;
    ++set->count;
    return gizmo;
}

// FUNCTION: LEGOINDY 0x005ad710
extern "C" i32 GizmoGetGuid(GIZMOSYS *system, GIZMO *gizmo) {
    return -1;
}

// FUNCTION: LEGOINDY 0x005adcf0
extern "C" i32 GizmoNameUsesPrefix(char *name, char *prefix) {
    if (name == NULL || prefix == NULL) {
        return 0;
    }
    while (*name != '\0') {
        if (NuToUpper((u8)*name) != NuToUpper((u8)*prefix)) {
            return 0;
        }
        ++name;
        ++prefix;
    }
    return 1;
}

// Not paired with a LIJ1 address: the functions here need it.
static void GizmoAppendSpecialErrorPrivate(void *ptr, const char *text) {
    GIZMOSYS *system = (GIZMOSYS *)ptr;
    if (!system || !system->error_log || !text) {
        return;
    }
    i32 log_length = NuStrLen(system->error_log);
    i32 text_length = NuStrLen(text);
    if (log_length + text_length <= gizmoerrorlogsize) {
        NuStrNCat(system->error_log, text, gizmoerrorlogsize);
    } else {
        system->flags |= 1;
    }
}

// FUNCTION: LEGOINDY 0x005adfc0
i32 Gizmo_FindNuSpecial(NUGSCN *scene, nuhspecial_s *special, char *name, i32 report_missing, void *ptr, char *prefix, char *suffix) {
    GIZMOSYS *system = (GIZMOSYS *)ptr;
    if (NuSpecialFind(scene, special, name, report_missing)) {
        return 1;
    }
    if (!system || !system->error_log || !(system->flags & 4)) {
        return 0;
    }
    GizmoAppendSpecialErrorPrivate(system, name);
    if (prefix) {
        GizmoAppendSpecialErrorPrivate(system, "\t\t");
        GizmoAppendSpecialErrorPrivate(system, prefix);
    }
    if (suffix) {
        GizmoAppendSpecialErrorPrivate(system, "\t\t");
        GizmoAppendSpecialErrorPrivate(system, suffix);
    }
    GizmoAppendSpecialErrorPrivate(system, "\n");
    return 0;
}

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif
