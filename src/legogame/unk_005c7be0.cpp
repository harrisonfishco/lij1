// legogame/unk_005c7be0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct TUBE_s {
    char name[0x10];  // 0x00
    u32 special[3];   // 0x10, nuhspecial_s
    nuvec_s position; // 0x1c
    f32 f28;          // 0x28
    f32 height;       // 0x2c
    f32 radius;       // 0x30
    f32 f34;          // 0x34
    f32 top;          // 0x38
    f32 radius_sq;    // 0x3c
    u8 active : 1;    // 0x40
    u8 visible : 1;   // 0x40 bit 1
    u8 b2 : 1;
    u8 reversed : 1; // 0x40 bit 3
    u8 b4 : 1;       // 0x40 bit 4
    u8 b5 : 1;       // 0x40 bit 5
    u8 pad41[0x44 - 0x41];
    u32 occupied_object_masks[2]; // 0x44
} TUBE;

typedef struct TUBEPROGRESS_s {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
} TUBEPROGRESS;

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
static char *Tube_OutputName = "Active";

void *Tubes_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->tubes = NULL;
    world->tube_count = 0;
    if (world->current_level->max_tubes > 0) {
        world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
        world->tubes = (TUBE *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_tubes * sizeof(TUBE);
    }
    return world->tubes;
}

void Tube_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((TUBE *)gizmo->object)->active = active != 0;
    }
}

i32 Tube_ActivateRev(GIZMO *gizmo, i32 value, i32 query);

void Tube_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((TUBE *)gizmo->object)->visible = visible != 0;
    }
}

void Tubes_Reset(void *world_ptr, void *unused, void *progress_ptr);

void Tubes_Draw(void *world, void *unused, f32 dt);

i32 Tubes_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_tubes;
    }
    return 0;
}

void Tubes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->tube_count; i++) {
        if (NuStrLen(world->tubes[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->tubes[i]);
        }
    }
}

char *Tube_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TUBE *)gizmo->object)->name : NULL;
}

i32 Tube_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    TUBE *tube = (TUBE *)gizmo->object;
    if (tube->visible && tube->active) {
        return 1;
    }
    return 0;
}

char *Tube_GetOutputName(GIZMO *gizmo, i32 output) {
    return Tube_OutputName;
}

i32 Tube_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

void *Tubes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TUBEPROGRESS));
}

void Tubes_ClearProgress(void *world, void *progress_ptr) {
    TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->visible[0] = 0xffffffff;
        progress->active[0] = 0xffffffff;
    }
}

void Tubes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TUBEPROGRESS *progress = (TUBEPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Tubes_ClearProgress(NULL, progress);
    if (world != NULL && world->tubes != NULL) {
        TUBE *tube = world->tubes;
        for (i32 i = 0; i < world->tube_count; i++, tube++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!tube->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!tube->active) {
                progress->active[word] &= ~bit;
            }
        }
    }
}

nuvec_s *Tube_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &((TUBE *)gizmo->object)->position;
}

struct Unk5e5570P24 {
    char pad0[0x13c];
    u32 flags; // 0x13c
};

struct Unk5e5570P54 {
    char pad0[0x24];
    Unk5e5570P24 *p24; // 0x24
};

struct Unk5e5570Obj {
    char pad0[0x54];
    Unk5e5570P54 *p54; // 0x54
    char pad58[0x80 - 0x58];
    f32 x80;
    f32 y80;
    f32 z80;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[0x188 - 0x180];
    f32 f188;
    char pad18c[0x1dc - 0x18c];
    f32 radius;
};

i32 FUN_005c7d90(Unk5e5570Obj *player, TUBE *tube, f32 *out, i32 force);

// from lb1 gameapi/unk_005e4dd0.cpp
TUBE *FUN_005c7e40(WORLDINFO_s *world, Unk5e5570Obj *object, i32 ignore_height) {
    TUBE *tube = world->tubes;
    i32 index;

    if (tube != NULL) {
        for (index = 0; index < world->tube_count; ++index, ++tube) {
            if (tube->visible && tube->active && !tube->b2 && FUN_005c7d90(object, tube, NULL, ignore_height) != 0) {
                return tube;
            }
        }
    }
    return NULL;
}

struct BitsObj005c7ea0 {
    u8 pad0[0x44 - 0x0];
    u32 bits[1];
};

// from lb1 gameapi/unk_005e4dd0.cpp
void BitsObj005c7ea0Set(BitsObj005c7ea0 *o, i32 idx) {
    o->bits[idx / 32] |= 1 << (idx & 0x1f);
}

struct BitsObj005e57f0 {
    u8 pad0[0x44 - 0x0];
    u32 bits[1];
};

// from lb1 gameapi/unk_005e4dd0.cpp
i32 BitsObj005e57f0Test(BitsObj005e57f0 *o, i32 idx) {
    return (o->bits[idx / 32] & (1 << (idx & 0x1f))) != 0;
}

i32 Tubes_Load(void *world, void *unused);

void Tubes_Update(void *world, void *unused, f32 dt);

inline NUVEC4 operator*(f32 s, const NUVEC4 &v) {
    NUVEC4 r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}
struct GameObject_s;

ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id) {
    static char *name = "Tube";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(TUBEPROGRESS);
    addtype.fns.get_max_gizmos_fn = Tubes_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Tubes_AddGizmos;
    addtype.fns.early_update_fn = NULL;
    addtype.fns.late_update_fn = Tubes_Update;
    addtype.fns.draw_fn = Tubes_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Tube_GetGizmoName;
    addtype.fns.get_output_fn = Tube_GetOutput;
    addtype.fns.get_output_name_fn = Tube_GetOutputName;
    addtype.fns.get_num_outputs_fn = Tube_GetNumOutputs;
    addtype.fns.activate_fn = Tube_Activate;
    addtype.fns.activate_rev_fn = Tube_ActivateRev;
    addtype.fns.set_visibility_fn = Tube_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = Tube_GetPos;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Tubes_AllocateProgressData;
    addtype.fns.clear_progress_fn = Tubes_ClearProgress;
    addtype.fns.store_progress_fn = Tubes_StoreProgress;
    addtype.fns.reset_fn = Tubes_Reset;
    addtype.fns.reserve_buffer_space_fn = Tubes_ReserveBufferSpace;
    addtype.fns.load_fn = Tubes_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    return &addtype;
}

struct HeadAnimCfg {
    u32 pad0;
    u32 flags; // 0x04
    u32 pad8[7];
    u8 event[4]; // 0x24
};

struct HeadModel {
    u32 pad0[2];
    HeadAnimCfg **configs; // 0x08
    void **anims;          // 0x0c
};

struct HeadGameChar {
    u8 pad0[0x8c - 0x0];
    f32 head_yaw_limit;   // 0x8c
    f32 head_pitch_limit; // 0x90
    f32 head_turn_rate;   // 0x94
    f32 lean_max;         // 0x98
    f32 lean_min;         // 0x9c
    u32 pada0[20];
    u8 padf0[0xfc - 0xf0];
    u32 flags148; // 0xfc
    u8 pad100[0x196 - 0x100];
    i8 head_locator; // 0x196
    u8 pad197[0x1a2 - 0x197];
    i8 head_joint;    // 0x1a2
    i8 cloak_joint;   // 0x1a3
    i8 cloak_joint_2; // 0x1a4
};

struct HeadCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad8[7];
    HeadGameChar *gc; // 0x24
};

struct HeadJoint {
    f32 rx, ry, rz;
    u32 pad0c[6];
    i16 rot_max[3]; // 0x24
    i16 rot_min[3]; // 0x2a
    u8 joint;       // 0x30
    u8 flags;       // 0x31
    u16 pad32;
};

struct HeadObj {
    u32 pad0[2];
    f32 time_a; // 0x08
    f32 time_b; // 0x0c
    u32 pad10[10];
    u8 pflags;     // 0x38
    u8 blending;   // 0x39
    i16 blend_src; // 0x3a
    i16 blend_tgt; // 0x3c
    i16 anim;      // 0x3e
    u32 pad40[4];
    HeadModel *model;    // 0x50
    HeadCharData *cdata; // 0x54
    u32 pad58[0x260];
    u8 pad9d8[3];
    i8 context; // 0x9db
    u32 pad9dc[0x6f];
    numtx_s loc[32]; // 0xb98
    u32 pad1398[30];
    u32 flags1410; // 0x1410
    u32 pad1414[23];
    HeadJoint ovr[3]; // 0x1470
    nuvec_s *target;  // 0x150c
    nuvec_s pos;      // 0x1510
    f32 f151c;
    f32 f1520;
    u32 pad1524[27];
    i8 pad1590;
    i8 prio; // 0x1591
    u8 pad1592[0x15c5 - 0x1592];
    u8 count; // 0x15c5
};

void PlayFootStepSfx(GameObject_s *object);

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from lb1 legogame/unk_005c7be0.cpp
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_005c86b0(f32 *v, f32 a) {
    NuVec4Set(v, a, a, a, a);
}

void AddFootSteps(HeadObj *object) {
    HeadAnimCfg *config;
    i32 valid_interval;
    i32 crossed;
    f32 frame;
    f32 previous;
    f32 current;
    i32 index;
    if (object->blending != 0) {
        return;
    }
    index = object->anim;
    if (index == -1 || object->model->anims[index] == NULL) {
        return;
    }
    config = object->model->configs[index];
    if ((config->flags & 0x100) == 0) {
        return;
    }
    previous = object->time_b;
    current = object->time_a;
    if (current == previous) {
        return;
    }
    crossed = 0;
    valid_interval = 0;
    if ((object->pflags & 2) != 0) {
        if (previous > current) {
            valid_interval = 1;
        }
    } else if (previous < current) {
        valid_interval = 1;
    }
    if ((config->flags & 0x800) != 0) {
        frame = (f32)config->event[0];
        if (frame >= 1.0f && valid_interval) {
            if (frame <= current) {
                if (previous > current) {
                    crossed = 1;
                } else if (frame > previous) {
                    crossed = 1;
                }
            } else if (previous > current) {
                if (frame > previous) {
                    crossed = 1;
                }
            }
        }
    }
    if ((config->flags & 0x800) != 0) {
        frame = (f32)config->event[1];
        if (frame >= 1.0f && valid_interval) {
            if (frame <= current) {
                if (previous > current) {
                    crossed = 1;
                } else if (frame > previous) {
                    crossed = 1;
                }
            } else if (previous > current) {
                if (frame > previous) {
                    crossed = 1;
                }
            }
        }
    }
    frame = (f32)config->event[2];
    if (frame >= 1.0f && valid_interval) {
        if (frame <= current) {
            if (previous > current) {
                crossed = 1;
            } else if (frame > previous) {
                crossed = 1;
            }
        } else if (previous > current) {
            if (frame > previous) {
                crossed = 1;
            }
        }
    }
    frame = (f32)config->event[3];
    if (frame >= 1.0f && valid_interval) {
        if (frame <= current) {
            if (previous > current) {
                crossed = 1;
            } else if (frame > previous) {
                crossed = 1;
            }
        } else if (previous > current) {
            if (frame > previous) {
                crossed = 1;
            }
        }
    }
    if (crossed) {
        PlayFootStepSfx((GameObject_s *)object);
    }
}
