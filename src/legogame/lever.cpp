// legogame/lever.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

// saga-pc's lever gizmo object, trimmed to what these two prove: the inline
// name at 0x58 and the flags byte at 0x94 (bit 1 = being pulled). The rest
// comes with the functions that need them.
struct GIZMO_LEVER {
    unsigned char pad_00[0x58];
    char name[1]; // 0x58: inline string; GetGizmoName returns its address
    unsigned char pad_59[0x3b];
    u8 flags; // 0x94: bit 1 = being pulled
};

// saga-pc's GIZMO. Offset 0x00 holds a type-specific sub-object pointer (a
// union in the real GIZMO); trimmed to what these prove: the lever at 0x00.
struct GIZMO {
    GIZMO_LEVER *lever; // 0x00
};

// from saga-pc legogame/lever.cpp; saga-pc has GetGizmoName static (its table
// references it), but nothing here references it, so a static would never be
// emitted - external linkage keeps the same bytes
// FUNCTION: LEGOINDY 0x005abac0
char *Lever_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL) {
        return gizmo->lever->name;
    }
    return NULL;
}

// from saga-pc legogame/lever.cpp
// FUNCTION: LEGOINDY 0x005abb10
i32 Lever_BeingPulled(GIZMO_LEVER *lever) {
    return (lever->flags >> 1) & 1;
}
