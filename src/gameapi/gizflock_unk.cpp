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

struct Entry0063db20 {
    u32 pos[3];
    char pad0[0x18 - 12];
    f32 val;
    u8 b1c;
    u8 b1d;
    char pad1[0x60 - 0x1e];
};

struct Pool0063db20 {
    u8 pad0[0x4 - 0x0];
    u16 enabled;
    u8 pad6[0x28 - 0x6];
    Entry0063db20 *entries;
    u16 used;
    u8 pad2e[0x46 - 0x2e];
    u16 capacity;
};

struct Owner0063db20 {
    u8 pad0[0x47e4 - 0x0];
    Pool0063db20 *pool;
};

// from lb1 gameapi/gizflock_unk.cpp
Entry0063db20 *GizFlock_AddDynamicAntinodeSphere(Owner0063db20 *o, Entry0063db20 *src, f32 val) {
    Pool0063db20 *p;
    if (o && (p = o->pool) && p->enabled && p->used < p->capacity) {
        Entry0063db20 *e = &p->entries[p->used++];
        e->b1d = 0xc;
        e->b1c = 0;
        e->pos[0] = src->pos[0];
        e->pos[1] = src->pos[1];
        e->pos[2] = src->pos[2];
        e->val = val;
        return e;
    }
    return 0;
}

// from lb1 gameapi/gizflock_unk.cpp
i32 GizFlock_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_flocks;
}

// from lb1 gameapi/gizflock_unk.cpp
i32 Unk_0063dc10(i32 a) {
    return a;
}

typedef struct GIZFLOCKCREATURE_s {
    u8 pad0[0x38];
} GIZFLOCKCREATURE;

// Editor waypoints of a flock, 0x60 bytes each.
typedef struct GIZFLOCKPOINT_s {
    nuvec_s pos;    // 0x00
    nuvec_s v0c;    // 0x0c
    f32 f18;        // 0x18
    u8 type;        // 0x1c
    u8 flags;       // 0x1d, 1 moved to the end
    u16 pad1e;      // 0x1e
    u32 name[0x10]; // 0x20
} GIZFLOCKPOINT;

typedef struct sGizFlock {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];
    GIZFLOCKCREATURE *creatures; // 0x40
    u16 creature_count;          // 0x44
    u16 pad16;
    u32 flags_lo : 16;     // 0x48
    u32 extra_special : 1; // 0x48 bit 16
    u32 char_special : 1;  // 0x48 bit 17
    u32 flags_hi : 14;
    nuvec_s position; // 0x4c
    u8 pad58[0x5c - 0x58];
    f32 f2c; // 0x5c
    u8 pad60[0x64 - 0x60];
    f32 f34[4]; // 0x64
    u8 pad74[0x78 - 0x74];
    u16 w54; // 0x78
    u16 pad56;
    f32 f58[5]; // 0x7c
    u8 pad90[0x9c - 0x90];
    f32 fa0; // 0x9c
    u8 pada0[0xb0 - 0xa0];
    GIZFLOCKPOINT *points; // 0xb0
    u16 point_count;       // 0xb4
    u16 padaa;
    void *pac; // 0xb8
    u8 padbc[0xd8 - 0xbc];
    f32 fb4; // 0xd8
    u8 paddc[0xe0 - 0xdc];
    f32 fb8;              // 0xe0
    nuhspecial_s special; // 0xe4
    f32 anim_speed;       // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u16 char_id; // 0xf8
    u8 padfa[0x168 - 0xfa];
    f32 f188; // 0x168
    f32 f18c; // 0x16c
    u8 b190;  // 0x170
    u8 b191;  // 0x171
    u8 pad172[0x174 - 0x172];
    nuvec_s v194; // 0x174
    f32 f1a0;     // 0x180
    nuvec_s v1a4; // 0x184
    nuvec_s v1b0; // 0x190
    u16 w1bc;     // 0x19c
    u8 pad19e[0x1a8 - 0x19e];
    u16 b0 : 1;
    u16 active : 1;    // 0x1a8 bit 1
    u16 triggered : 1; // 0x1a8 bit 2
    u16 finished : 1;  // 0x1a8 bit 3
    u16 b4 : 1;        // 0x1a8 bit 4
    u8 pad1aa[0x1ac - 0x1aa];
} GIZFLOCK;

// from lb1 gameapi/gizflock_unk.cpp
char *GizFlock_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZFLOCK *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/gizflock_unk.cpp
char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "Finished";
        case 1:
            return "Started";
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
