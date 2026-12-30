// gameapi/unk_00644c90.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Teleport file (saga
// legoapi/gizmos/transport/teleport.cpp, Teleports_Load ..
// Teleport_RegisterGizmo 0x66dcb0).

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include <stddef.h>
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuvec_api.h"

typedef struct TELEPORT_s {
    char name[0x10]; // 0x00
    u8 pad10[0x40 - 0x10];
    nuvec_s v40; // 0x40
    nuvec_s v4c; // 0x4c
    nuvec_s v58; // 0x58
    nuvec_s v64; // 0x64
    nuvec_s v70; // 0x70
    nuvec_s v7c; // 0x7c
    f32 f88;     // 0x88
    f32 f8c;     // 0x8c
    f32 f90;     // 0x90
    f32 f94;     // 0x94
    f32 f98;     // 0x98
    f32 f9c;     // 0x9c
    u8 pada0[0xaa - 0xa0];
    u16 saa;        // 0xaa
    u16 sac;        // 0xac
    u16 sae;        // 0xae
    u8 visible : 1; // 0xb0
    u8 enabled : 1; // 0xb0 bit 1
    u8 active : 1;  // 0xb0 bit 2, occupied
    u8 padb1[0xb4 - 0xb1];
    nuhspecial_s special_b4; // 0xb4
    nuhspecial_s special_c0; // 0xc0
    nuhspecial_s special_cc; // 0xcc
    nuhspecial_s special_d8; // 0xd8
    u16 rot[4];              // 0xe4
    numtx_s mtx[2];          // 0xec
    u16 s16c;                // 0x16c
    u16 s16e;                // 0x16e
    u16 s170;                // 0x170
    u16 s172;                // 0x172
    f32 f174;                // 0x174
} TELEPORT;

typedef struct TELEPORTPROGRESS_s {
    u32 enabled[1]; // 0x00
    u32 visible[1]; // 0x04
} TELEPORTPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
static char *Teleport_Prefix = "TLT_";
static char *Teleport_OutputNames[2] = {"Occupied", "Not Occupied"};
i32 teleport_gizmotype_id = -1;

void *Teleports_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->teleports = NULL;
    world->teleport_count = 0;
    if (world->current_level->max_teleports > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->teleports = (TELEPORT *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_teleports * sizeof(TELEPORT);
    }
    return world->teleports;
}

void *Teleports_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TELEPORTPROGRESS));
}

void Teleports_ClearProgress(void *world, void *progress_ptr) {
    TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->enabled[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

void Teleports_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TELEPORTPROGRESS *progress = (TELEPORTPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Teleports_ClearProgress(NULL, progress);
    if (world != NULL && world->teleports != NULL) {
        TELEPORT *teleport = world->teleports;
        for (i32 i = 0; i < world->teleport_count; i++, teleport++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i % 32);
            if (!teleport->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!teleport->enabled) {
                progress->enabled[word] &= ~bit;
            }
        }
    }
}

extern "C" void EnableShadowMapRendering(i32 enable);
extern nuvec_s g_unk0093a3e0;
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" nuvec_s v000;
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *pos, u16 rx, u16 rz, f32 scale, f32 alpha, i32 a, i32 b);
extern "C" void ResetShadowMapRendering(void);

// from lb1 gameapi/unk_0066c280.cpp
void Teleports_Draw(WORLDINFO_s *world) {
    TELEPORT *t = world->teleports;
    numtx_s m;
    nuvec_s p;
    if (t != NULL) {
        i32 i;
        EnableShadowMapRendering(0);
        for (i = 0; i < world->teleport_count; i++, t++) {
            if (t->visible) {
                i32 k;
                g_unk0093a3e0.y = t->f94;
                for (k = 0; k < 2; k++) {
                    NuMtxSetTranslation(&m, &(&t->v70)[k]);
                    NuMtxPreRotateY(&m, (&t->saa)[k]);
                    NuSpecialDrawAt(&t->special_c0, &m);
                    m = t->mtx[k];
                    *(nuvec_s *)&m.m30 = v000;
                    NuMtxRotateY(&m, (&t->saa)[k]);
                    p = (&t->v70)[k];
                    p.x += g_unk0093a3e0.x;
                    p.y += g_unk0093a3e0.y;
                    p.z += g_unk0093a3e0.z;
                    NuMtxTranslate(&m, &p);
                    NuSpecialDrawAt(&(&t->special_cc)[k], &m);
                }
                if (t->f174 > 0.0f) {
                    FloorTarget_Draw(world, &t->v40, t->s16c, t->s170, t->f174, 1.0f, -1, -1);
                    if ((*(u8 *)&t->sae & 1) == 0) {
                        FloorTarget_Draw(world, &t->v64, t->s16e, t->s172, t->f174, 1.0f, -1, -1);
                    }
                }
            }
        }
        ResetShadowMapRendering();
    }
}

struct TpFindObj {
    u8 pad0[0xac];
    f32 radius; // 0xac
    u8 padb0[0x19c - 0xb0];
    nuvec_s pos; // 0x19c
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern i32 g_unk00ad333c;

// from lb1 gameapi/unk_0066c280.cpp
TELEPORT *FUN_00643de0(TpFindObj *object, f32 range, TELEPORT *only) {
    TELEPORT *t = WORLD->teleports;
    if (t == NULL) {
        return NULL;
    }
    TELEPORT *best = NULL;
    f32 radius_sq = object->radius * 2.0f;
    radius_sq *= radius_sq;
    f32 best_dist = 100000000.0f;
    for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
        if (only != NULL) {
            t = only;
            i = WORLD->teleport_count;
        }
        if (t->active || !t->enabled) {
            continue;
        }
        if (NuSpecialExistsFn(&t->special_b4)) {
            nuinstanim_s *anim = NuSpecialGetInstAnim(&t->special_b4);
            if (anim != NULL) {
                if ((anim->flags50 & 1) || anim->ltime == 1.0f) {
                    continue;
                }
            } else if (NuSpecialGetVisibilityFn(&t->special_b4)) {
                continue;
            }
        }
        i32 range_flag = t->sae & 2;
        f32 dist = NuVecDistSqr(&object->pos, &t->v40, 0);
        if ((range != 0.0f ? dist < range : dist < (f64)(0.35f * 0.35f)) && (best == NULL || dist < best_dist)) {
            best_dist = dist;
            best = t;
            g_unk00ad333c = 0;
        }
        if (t->sae & 1) {
            continue;
        }
        dist = NuVecDistSqr(&object->pos, &t->v64, 0);
        if (((range != 0.0f && dist < range) || (range_flag ? dist < (f64)(0.35f * 0.35f) : dist < radius_sq)) &&
            (best == NULL || dist < best_dist)) {
            best_dist = dist;
            best = t;
            g_unk00ad333c = 1;
        }
    }
    return best;
}

struct TeleportE8 {
    char pad0[0xe8];
    i32 f_e8;
    char pad1[0x178 - 0xec];
};

// from lb1 gameapi/unk_0066c280.cpp
void Teleports_ClearE8(WORLDINFO_s *world) {
    TeleportE8 *t = (TeleportE8 *)world->teleports;
    if (t != NULL) {
        for (i32 i = 0; i < WORLD->teleport_count; i++, t++) {
            t->f_e8 = 0;
        }
    }
}

#define TELEPORT_RESET_END(pos, mid, side, angle, x_rot, z_rot)                                                                            \
    {                                                                                                                                      \
        Teleport_SetOffset(&v);                                                                                                            \
        NuVecRotateY(&v, &v, angle);                                                                                                       \
        NuVecAdd(&side, &mid, &v);                                                                                                         \
        NuVecSub(&pos, &mid, &v);                                                                                                          \
        NewTerrPlatformsOff();                                                                                                             \
        f32 h = GameShadow(NULL, &pos, 0.2f, -1);                                                                                          \
        f32 d;                                                                                                                             \
        if (h != 2000000.0f && (d = NuFabs(h - pos.y)) < 0.2f) {                                                                           \
            pos.y = h + 0.005f;                                                                                                            \
            FindAnglesZX(&ShadNorm, &x_rot, &z_rot);                                                                                       \
        } else {                                                                                                                           \
            x_rot = z_rot = 0;                                                                                                             \
        }                                                                                                                                  \
    }

struct Objlb1x0066ce30Inner {
    char pad0[0xae];
    u8 fae;
};

struct Objlb1x0066ce30 {
    char pad0[0x9bc];
    Objlb1x0066ce30Inner *p9bc;
    char pad1[0x9da - 0x9c0];
    u8 f9da;
    char pad2[0x9e4 - 0x9db];
    u32 f9e4;
};

#define O66D(T, off) (*(T *)(o + (off)))
#undef O66D

struct ClearFlagInner {
    char pad0[0xb0];
    u8 low : 2;
    u8 bit2 : 1;
};

struct ClearFlagObj {
    u8 pad0[0x9a8 - 0x0];
    ClearFlagInner *inner;
    u8 pad9ac[0x9c5 - 0x9ac];
    char id;
};

// Partial view of a player object; only the fields FUN_lb1x0066da00 touches.
struct Unk0066da00Data {
    u32 u0;
    u32 flags; // 0x04
};

struct Unklb1x0066da00Obj {
    u8 pad0[0x54];
    Unk0066da00Data *data; // 0x54
    u8 pad58[0x1fc - 0x58];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x1310 - 0x200];
    u8 flags1310; // 0x1310
};

void Unk_00644340(void) {
}

extern i32 g_unk00933cc0;

// from lb1 gameapi/unk_0066c280.cpp
void ClearInnerFlag4(GameObject_s *object) {
    ClearFlagObj *o = (ClearFlagObj *)object;
    if (g_unk00933cc0 != -1 && o->id == g_unk00933cc0) {
        if (o->inner && o->inner->bit2) {
            o->inner->bit2 = 0;
        }
    }
}

i32 Teleport_ActivateRev(GIZMO *gizmo, i32 activate, i32 flags) {
    if (gizmo == NULL) {
        return 0;
    }
    TELEPORT *teleport = (TELEPORT *)gizmo->object;
    if (teleport == NULL) {
        return 0;
    }
    if ((flags & 1) != 0 && teleport->enabled != activate) {
        return 0;
    }
    if (activate != 0) {
        teleport->enabled = 0;
    } else if (teleport->enabled == 0) {
        teleport->enabled = 1;
    }
    return 1;
}

void Teleport_Activate(GIZMO *gizmo, i32 activate) {
    TELEPORT *teleport = (TELEPORT *)gizmo->object;
    if (activate != 0) {
        teleport->active = 0;
        teleport->enabled = 1;
    } else {
        teleport->enabled = 0;
    }
}

i32 Teleport_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    return world != NULL ? world->current_level->max_teleports : 0;
}

void Teleport_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL && world->teleports != NULL) {
        for (i32 i = 0; i < world->teleport_count; i++) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->teleports[i]);
        }
    }
}

char *Teleport_GetGizmoName(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return (char *)gizmo->object;
    }
    return NULL;
}

i32 Teleport_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
    if (gizmo != NULL && gizmo->object != NULL) {
        TELEPORT *teleport = (TELEPORT *)gizmo->object;
        switch (output_index) {
            case 0:
                if (teleport->active) {
                    return 1;
                }
                break;
            case 1:
                if (!teleport->active) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

char *Teleport_GetOutputName(GIZMO *gizmo, i32 output_index) {
    if ((u32)output_index <= 1) {
        return Teleport_OutputNames[output_index];
    }
    return NULL;
}

i32 Teleport_GetNumOutputs(GIZMO *gizmo) {
    return 2;
}

void Teleport_SetVisibility(GIZMO *gizmo, i32 visible) {
    ((TELEPORT *)gizmo->object)->visible = visible;
}

i32 Teleport_GetVisibility(GIZMO *gizmo) {
    if (gizmo != NULL && ((TELEPORT *)gizmo->object)->visible) {
        return 1;
    }
    return 0;
}

void Teleports_Draw(void *world, void *unused, f32 dt);

void Teleports_Reset(void *world, void *unused, void *progress);

i32 Teleports_Load(void *world, void *unused);

ADDGIZMOTYPE *Teleport_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = "Teleport";
    addtype.prefix = Teleport_Prefix;
    addtype.progress_size = 0;
    addtype.fns.get_max_gizmos_fn = Teleport_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Teleport_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = Teleports_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Teleport_GetGizmoName;
    addtype.fns.get_output_fn = Teleport_GetOutput;
    addtype.fns.get_output_name_fn = Teleport_GetOutputName;
    addtype.fns.get_num_outputs_fn = Teleport_GetNumOutputs;
    addtype.fns.activate_fn = Teleport_Activate;
    addtype.fns.activate_rev_fn = Teleport_ActivateRev;
    addtype.fns.set_visibility_fn = Teleport_SetVisibility;
    addtype.fns.get_visibility_fn = Teleport_GetVisibility;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Teleports_AllocateProgressData;
    addtype.fns.clear_progress_fn = Teleports_ClearProgress;
    addtype.fns.store_progress_fn = Teleports_StoreProgress;
    addtype.fns.reset_fn = Teleports_Reset;
    addtype.fns.reserve_buffer_space_fn = Teleports_ReserveBufferSpace;
    addtype.fns.load_fn = Teleports_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    teleport_gizmotype_id = type_id;
    return &addtype;
}

// from lb1 legogame/unk_00679840.cpp
void Unk_00644f90(void) {
}
