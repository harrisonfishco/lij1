// legoapi/particles.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/world_shared.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 DEBPAGE_GENERAL = -1;
i32 DEBPAGE_CHARACTER = -1;
i32 DEBPAGE_AREA = -1;

void Particles_Stop(WORLDINFO *world) {
    if (world->page_anim != -1) {
        edanimStopPage(world->page_anim);
    }
    if (world->page_pp != -1) {
        edppStopPage((i8)(u8)world->page_pp);
    }
    if (DEBPAGE_CHARACTER != -1) {
        edppStopPage((i8)DEBPAGE_CHARACTER);
    }
    if (DEBPAGE_GENERAL != -1) {
        edppStopPage((i8)DEBPAGE_GENERAL);
    }
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)DEBPAGE_AREA);
    }
    DebFreeAllCreatedEffects();
}

void SetEffectVisibility(char *name, i32 visible) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 type = LookupDebrisEffectPageOnly(name, (i8)world->page_pp);

    if (type != -1) {
        if (visible != 0) {
            DebrisTypeStatusAlwaysOn(type);
        } else {
            DebrisTypeStatusAlwaysOff(type);
        }
    }
}

void Particles_Start(WORLDINFO *world) {
    if (DEBPAGE_AREA != -1) {
        edppStartPage(DEBPAGE_AREA);
    }
    if (world->page_pp != -1) {
        edppStartPage((u8)world->page_pp);
    }
    DebrisSetRenderGroup(1);
    if (world->page_anim >= 0) {
        edanimStartPage(world->page_anim);
    }
}

typedef struct TIGHTROPE_s {
    nuvec_s position; // 0x00
    nuvec_s end;      // 0x0c
    nuvec_s v18;      // 0x18
    nuvec_s v24;      // 0x24
    nuvec_s dir;      // 0x30
    char name[0x10];  // 0x3c
    u16 s4c;          // 0x4c
    u16 s4e;          // 0x4e
    u16 s50;          // 0x50
    u16 s52;          // 0x52
    u8 b54;           // 0x54
    u8 b55;           // 0x55
    i8 b56;           // 0x56
    u8 pad57;
    f32 length;     // 0x58
    u16 angle;      // 0x5c
    u8 visible : 1; // 0x5e
    u8 active : 1;  // 0x5e bit 1
    u8 steep : 1;   // 0x5e bit 2
    u8 users;       // 0x5f
    f32 appear;     // 0x60
} TIGHTROPE;

// from lb1 gameapi/unk_00649780.cpp
TIGHTROPE *FUN_0062f7c0(char *o, WORLDINFO_s *world, nuvec_s *position) {
    TIGHTROPE *rope = world->tightropes;
    f32 width = (f32)(*(f32 *)(o + 0x1dc) * 3.0);
    nuvec_s origin = *(nuvec_s *)(o + 0x80);
    nuvec_s offset;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        if (!rope->visible || !rope->active) {
            continue;
        }
        if (rope->appear > 0.0f) {
            continue;
        }
        offset.x = origin.x - rope->position.x;
        offset.z = origin.z - rope->position.z;
        NuVecRotateY(&offset, &offset, -rope->angle);
        if (offset.z >= -0.04f && offset.z <= rope->length + (f64)0.04f && offset.x >= -width && width >= offset.x) {
            offset.x = 0.0f;
            offset.y = (rope->end.y - rope->position.y) * (offset.z / rope->length) + rope->position.y;
            f32 delta = offset.y - origin.y;
            f32 distance;
            *(i32 *)&distance = *(i32 *)&delta & 0x7fffffff;
            if (distance < *(f32 *)(o + 0x1e0)) {
                if (position != NULL) {
                    f32 margin = (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0 ? *(f32 *)(o + 0x1e0)
                                                                                                              : *(f32 *)(o + 0x1dc);
                    if (offset.z > rope->length - margin) {
                        offset.z = rope->length - margin;
                    } else if (margin > offset.z) {
                        offset.z = margin;
                    }
                    NuVecRotateY(position, &offset, rope->angle);
                    position->x += rope->position.x;
                    position->z += rope->position.z;
                }
                return rope;
            }
        }
    }
    return NULL;
}

extern "C" f32 FRAMETIME;

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TIGHTROPE *rope = world->tightropes;
    if (rope == NULL) {
        return;
    }
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        if (rope->active && rope->appear > 0.0f) {
            rope->appear = rope->appear - FRAMETIME * 1.5;
            if (rope->appear < 0.0f) {
                rope->appear = 0.0f;
            }
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRope_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
        rope->active = active != 0;
        if (active) {
            rope->appear = 1.0f;
            PlaySfx("TightRope_App", &rope->position);
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRope_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((TIGHTROPE *)gizmo->object)->visible = visible != 0;
    }
}

// from lb1 gameapi/unk_00649780.cpp
char *TightRope_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TIGHTROPE *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/unk_00649780.cpp
i32 TightRope_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
    if (rope->visible && rope->active) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_00649780.cpp
char *TightRope_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

// from lb1 gameapi/unk_00649780.cpp
i32 TightRope_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

typedef struct TIGHTROPEPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} TIGHTROPEPROGRESS;

// from lb1 gameapi/unk_00649780.cpp
void *TightRopes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TIGHTROPEPROGRESS));
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_ClearProgress(void *world, void *progress_ptr) {
    TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->tightrope_count != 0) {
        AddLevelSfxFromName("TightRope_App", sfx_ids, sfx_count, max_sfx);
    }
}

void Particles_Load(WORLDINFO *world, char **names, i32 count, i32 named_count) {
    char path[256];
    world->page_pp = -1;
    sprintf(path, "%s.ptl", world->config_file);
    if (NuFileExists(path)) {
        world->page_pp = edppLoadPage(path, 1, world->current_gscn);
    }
    world->game_debris_sys = InitGameDebris(&world->giz_buffer, &world->buffer_end, count, named_count, names, world->page_pp);
}

void Particles_LoadAreaPage(char *path) {
    DEBPAGE_AREA = -1;
    if (NuFileExists(path) != 0) {
        DEBPAGE_AREA = edppLoadPage(path, 1, 0);
    }
}

void Particles_DumpAreaPage() {
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)(DEBPAGE_AREA));
        edppClearPage((i8)(DEBPAGE_AREA));
        DEBPAGE_AREA = -1;
    }
}
