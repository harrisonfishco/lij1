// gameapi/gizflock_unk.cpp: ported from lb1 (tools/mapping/port.py).

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

#include <math.h>
#include <stddef.h>
#include <string.h>
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

void GizFlock_ActivateAntinode(char *p, int on) {
    if (p) {
        if (on) {
            p[0x1d] |= 4;
        } else {
            p[0x1d] &= ~4;
        }
    }
}

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_flocks;
}

// from lb1 gameapi/gizflock_unk.cpp
char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "Started";
        case 1:
            return "Finished";
    }
    return NULL;
}

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

// from lb1 gameapi/gizflock_unk.cpp
void Unk_00640b90(void) {
}

#include <stdlib.h>

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))
#define GFO(p, T, o) (*(T *)((char *)(p) + (o)))
