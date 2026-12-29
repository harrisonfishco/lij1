// legogame/unk_005ab310.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

// The rest of this TU is the Mac's Lever file (.. Levers_RegisterGizmo
// 0x5bb4f0, Lever_MoveCode); callbacks named by their RegisterGizmo slot.

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nulist.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct LEVER_s {
    u8 pad0[0x40];
    nuvec_s v40;     // 0x40
    nuvec_s v4c;     // 0x4c
    char name[0x10]; // 0x58
    nuvec_s pos68;   // 0x68
    f32 f74;         // 0x74
    f32 pull;        // 0x78
    f32 f7c;         // 0x7c
    f32 f80;         // 0x80
    f32 f84;         // 0x84
    u16 rot_y;       // 0x88
    u16 colour;      // 0x8a
    i16 plat;        // 0x8c, -1 = none
    u16 s8e;         // 0x8e
    u16 s90;         // 0x90
    u16 s92;         // 0x92

    union {
        struct {
            u16 b0 : 1;
            u16 being_pulled : 1; // 0x94 bit 1
            u16 goodie : 1;       // 0x94 bit 2
            u16 baddie : 1;       // 0x94 bit 3
            u16 visible : 1;      // 0x94 bit 4
            u16 b5 : 1;
            u16 b6 : 1;
            u16 active : 1; // 0x94 bit 7
            u16 b8 : 1;
            u16 b9 : 1;
            u16 b10 : 1;
            u16 b11 : 1;
            u16 b12 : 1;
            u16 b13 : 1;
        };

        u16 state; // 0x94
    };

    i16 s96;          // 0x96
    char colour_code; // 0x98
    u8 pad99[0xa0 - 0x99];
    nuhspecial_s special; // 0xa0
    f32 fac;              // 0xac
} LEVER;

extern i32 g_unk009337cc;
extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

// from lb1 legogame/unk_005b9e30.cpp
void Levers_InitTerrain(WORLDINFO_s *world) {
    if (world->levers == NULL || g_unk009337cc == -1) {
        return;
    }
    for (i32 i = 0; i < world->lever_count; i++) {
        world->levers[i].plat = NewPlatPickupInst(&world->levers[i], g_unk009337cc);
        PlatInstRotate(world->levers[i].plat, 1);
    }
}

// from lb1 legogame/unk_005b9e30.cpp
void *Levers_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->levers = NULL;
    world->lever_count = 0;
    if (world->current_level->max_levers > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->levers = (LEVER *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_levers * sizeof(LEVER);
    }
    return world->levers;
}

i32 Lever_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL && gizmo->object != NULL) {
        LEVER *lever = (LEVER *)gizmo->object;
        if (query & 1) {
            if (lever->active) {
                return value;
            }
            return value == 0;
        }
        lever->active = value == 0;
    }
    return 1;
}

extern "C" void Lever_GetAbsTargetPos(LEVER *lever, nuvec_s *out) {
    if (lever != NULL && out != NULL) {
        nuvec_s t = lever->v40;
        t.y += 0.005f;
        *out = t;
    }
}
struct nuvec_s;
