// legoapi/gizminicut.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/trigger/minicut.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct minicut_part_s { // size 0x44
    char name[32];              // 0x00
    NUVEC *resolved_position;   // 0x20
    NUVEC position;             // 0x24
    f32 distance;               // 0x30
    u16 pitch;                  // 0x34
    u16 yaw;                    // 0x36
    u16 roll;                   // 0x38
    u16 padding;                // 0x3a
    f32 duration;               // 0x3c
    f32 field_of_view;          // 0x40
} MINICUT_PART;

typedef struct minicut_s { // size 0x30
    char name[16];         // 0x00
    MINICUT_PART *parts;   // 0x10
    i32 part_count;        // 0x14
    u8 played;             // 0x18
    u8 padding[1];         // 0x19
    u16 id;                // 0x1a
    f32 blend_in;          // 0x1c
    f32 tracking_speed;    // 0x20
    f32 blend_out;         // 0x24
    f32 hold_time;         // 0x28
    f32 end_time;          // 0x2c
} MINICUT;

// FUNCTION: LEGOINDY 0x0064a370
const char *GizMiniCut_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case MINICUT_OUTPUT_PLAYED:
            return "Played";
        case MINICUT_OUTPUT_PLAYING:
            return "Playing";
    }
    return "Unknown!";
}

/* Unreferenced: the minicut's id, or -1 without a minicut. */
// FUNCTION: LEGOINDY 0x0064a680
extern "C" i32 fun_005b0dd0(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->minicut != NULL) {
        return gizmo->minicut->id;
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x0064a290
NUVEC *GizMiniCut_GetPos(GIZMO *gizmo) {
    MINICUT *cut;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    cut = (MINICUT *)gizmo->object;
    return cut->part_count != 0 ? cut->parts[0].resolved_position : NULL;
}
