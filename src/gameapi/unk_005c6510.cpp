// gameapi/unk_005c6510.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include <stdlib.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/worldinfo_unk.h"

// TCS layout, from saga-pc legoapi/actions/movement/climbing.h
typedef struct climb_slot_s {     // size 0x20
    NUVEC normal;                 // 0x00
    f32 impact_x;                 // 0x0c
    f32 impact_z;                 // 0x10
    struct AIPATHCNX *connection; // 0x14
    struct AIPATH *path;          // 0x18
    u32 flags;                    // 0x1c
} CLIMB_SLOT;

// TCS layout, from saga-pc gameapi/ai/aisys/gameaiscript.h
typedef struct climb_system_s {   // size 0x8
    struct climb_slot_s *objects; // 0x0
    u16 count;                    // 0x4
    u16 capacity;                 // 0x6
} CLIMB_SYSTEM;

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

extern "C" nuvec_s ShadNorm;

extern "C" void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern f32 g_unk00ac9444;

extern u32 g_unk00935634;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z, u32 mask);

extern "C" i32 NewRayCastGetImpactTerrainType(void);

void Unk_AdjustVec_005c6510(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9444);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern f32 g_unk00ac9440;

void Unk_AdjustVec_005c6550(char *obj, nuvec_s *vec) {
    NuVecScale(vec, (nuvec_s *)(obj + 0x94c), g_unk00ac9440);
    NuVecAdd(vec, vec, (nuvec_s *)(obj + 0x958));
    NuVecSub(vec, vec, (nuvec_s *)(obj + 0x5c));
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

i32 ClimbType_Allowed(void *obj, u32 type);

// how hard the surface pulls: GOG's is a third of Steam's
#define UNKlb1x005E4080_PULL 3.0f

// from saga-pc legoapi/climbing.cpp
void *CreateClimbObjectSys(VARIPTR *buffer, VARIPTR *end, i32 count) {
    CLIMB_SYSTEM *system = NULL;
    if (count != 0) {
        system = (CLIMB_SYSTEM *)GameBufferAlloc(buffer, end, sizeof(*system));
        if (system != NULL) {
            system->capacity = (u16)count;
            system->objects = (CLIMB_SLOT *)GameBufferAlloc(buffer, end, system->capacity * sizeof(CLIMB_SLOT));
        }
    }
    return system;
}

void ClimbObject_FindNormal(CLIMB_SLOT *object);

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

extern ClimbType_s ClimbTypes[32];
extern i32 g_unk0093482c;

void ClimbObject_FindNormal(char *p) {
    u8 *info = *(u8 **)(p + 0x14);
    char *tab = *(char **)(*(char **)(p + 0x18) + 0x7c);
    char *e0 = tab + info[0x10] * 0x5c;
    char *e1 = tab + info[0x11] * 0x5c;
    char *s = e1;
    if (*(f32 *)(e0 + 8) < *(f32 *)(e1 + 8)) {
        s = e0;
    }
    for (i32 i = 0; i < g_unk0093482c; i++) {
        nuvec_s v;
        nuvec_s w;
        nuvec_s o;
        v.x = (f32)(*(f32 *)(s + 0x10) + 0.5);
        v.y = 0.0f;
        v.z = 0.0f;
        NuVecRotateY(&v, &v, (i * 0x10000) / g_unk0093482c);
        w.x = *(f32 *)(s + 4);
        w.y = (f32)((*(f32 *)(s + 0x20) + *(f32 *)(s + 0x18)) * 0.5);
        w.z = *(f32 *)(s + 0xc);
        NuVecAdd(&o, &v, &w);
        if (NewRayCastScaleYMask(&w, &v, 0.0f, 1.0f, 0, g_unk00935634 | g_unk00acc314 | 0x5f)) {
            i32 t = (i8)NewRayCastGetImpactTerrainType();
            if (ClimbTypes[t].flags & 0x10000) {
                *(u32 *)(p + 0x1c) |= 1;
                *(nuvec_s *)p = ShadNorm;
                *(f32 *)(p + 0xc) = w.x + v.x;
                *(f32 *)(p + 0x10) = w.z + v.z;
                return;
            }
        }
    }
}

struct Unk5e4b30Item {
    char pad0[0x12];
    u16 count;
    char pad14[0x80 - 0x14];
    u32 *entries;
};

struct Unk5e4b30List {
    u8 n;
    char pad1[3];
    Unk5e4b30Item **items;
};

struct Unk5e4b30Sys {
    char pad0[0x21c];
    Unk5e4b30List *list;
};

struct Unk5e4b30Buf {
    char *data;
    u16 count;
    u16 cap;
};

struct Unk5e4b30World {
    u8 pad0[0x2bc4 - 0x0];
    Unk5e4b30Sys *sys;
    u8 pad2bc8[0x4758 - 0x2bc8];
    Unk5e4b30Buf *buf;
};

extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;

// from lb1 gameapi/unk_005e23d0.cpp
void FUN_005c7500(Unk5e4b30World *w) {
    if (w && w->sys && w->sys->list && w->buf) {
        w->buf->count = 0;
        memset(w->buf->data, 0, w->buf->cap << 5);
        for (i32 i = 0; i < w->sys->list->n; i++) {
            Unk5e4b30Item *it = w->sys->list->items[i];
            if (it) {
                u32 *e = it->entries;
                for (i32 j = 0; j < it->count; j++, e += 10) {
                    if (w->buf->count < w->buf->cap && ((LEGO_AIPATHCNX_VARIANT_FLAG0 | LEGO_AIPATHCNX_VARIANT_FLAG1) & (e[1] | e[0]))) {
                        char *slot = w->buf->data + (w->buf->count << 5);
                        w->buf->count++;
                        *(u32 **)(slot + 0x14) = e;
                        *(Unk5e4b30Item **)(slot + 0x18) = it;
                        ClimbObject_FindNormal((climb_slot_s *)slot);
                    }
                }
            }
        }
    }
}

struct AIPATHCNX_s;

struct World005e4c60 {
    u8 gap0[0x2bc4 - 0x0];
    i32 f2bc4;
    u8 pad2bc8[0x4758 - 0x2bc8];
    CLIMB_SYSTEM *climb;
};
struct AIPATH_s;

struct ClimbInfo005c7630 {
    char pad0[0x10];
    f32 f10;
    char pad14[4];
    f32 f18;
    i32 f1c;
    AIPATH_s *f20;
};

extern "C" nuvec_s v001;

// from lb1 gameapi/unk_005e23d0.cpp
void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection, struct AILOCATOR_s *locator) {
    World005e4c60 *world = (World005e4c60 *)world_;
    ClimbInfo005c7630 *info = (ClimbInfo005c7630 *)locator;
    if (world != 0 && world->f2bc4 != 0 && world->climb != 0) {
        if (connection != 0 && info != 0) {
            CLIMB_SLOT *object = 0;
            for (i32 i = 0; i < world->climb->count; i++) {
                if (world->climb->objects[i].connection == (AIPATHCNX *)connection) {
                    object = &world->climb->objects[i];
                    break;
                }
            }
            if (object == 0) {
                if (world->climb->count < world->climb->capacity) {
                    object = &world->climb->objects[world->climb->count++];
                }
            }
            if (object != 0) {
                object->flags = (object->flags & ~2) | 1;
                object->connection = (AIPATHCNX *)connection;
                object->path = (AIPATH *)info->f20;
                object->impact_x = info->f10;
                object->impact_z = info->f18;
                object->normal = v001;
                NuVecRotateY(&object->normal, &object->normal, info->f1c + 0x8000);
            }
        }
    }
}

// from saga-pc legoapi/climbing.cpp
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX *connection) {
    i32 index;
    CLIMB_SLOT *object;
    if (system != NULL) {
        object = system->objects;
        for (index = 0; index < system->count; ++index, ++object) {
            if (object->connection != connection) {
                continue;
            }
            if (object->flags & 2) {
                return NULL;
            }
            if (object->flags & 1) {
                return object;
            }
            ClimbObject_FindNormal(object);
            if (object->flags & 1) {
                return object;
            }
            object->flags |= 2;
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_005e23d0.cpp
void Unk_005c7790(void) {
}

i32 ClimbType_Allowed(void *obj, u32 type);
