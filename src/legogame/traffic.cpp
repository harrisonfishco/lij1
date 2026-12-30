// legogame/traffic.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* Vehicle models a traffic system and one animation can name (TRAFFICANIMSYS_s.vehicles, TRAFFICANIM_s.vehicle_indices). */
enum traffic_limits { TRAFFIC_MAX_VEHICLES = 16 };

/* Room mask of a vehicle in every room: a room byte of 0xff in TRAFFICANIM_s.rooms. */
static const u32 TRAFFIC_ALL_ROOMS = 0xffffffffU;
i32 traffic_portalling = 1;

/* Moves an instance from the free list to the active list and starts it on the animation at the given frame; a
   vehicle index outside 0..15 picks a random vehicle of the animation. NULL when there is nothing to spawn. */
static TRAFFICANIMINSTANCE_s *TrafficAnimSys_Spawn(TRAFFICANIMSYS_s *system, TRAFFICANIM_s *animation, i32 vehicle_index, f32 frame) {
    TRAFFICANIMINSTANCE_s *instance = NULL;
    if (system != NULL && animation != NULL && animation->vehicle_count != 0) {
        instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->free_instances));
        if (instance != NULL) {
            NuLinkedListRemove(&system->free_instances, &instance->link);
            NuLinkedListAppend(&system->active_instances, &instance->link);
            instance->frame = frame;
            if (vehicle_index < 0 || vehicle_index >= TRAFFIC_MAX_VEHICLES) {
                vehicle_index = qrand() / (0xffff / animation->vehicle_count + 1);
            }
            instance->animation = animation;
            instance->vehicle_index = vehicle_index;
        }
    }
    return instance;
}

/* Returns an active instance to the free list. */
static TRAFFICANIMINSTANCE_s *TrafficAnimSys_Free(TRAFFICANIMSYS_s *system, TRAFFICANIMINSTANCE_s *instance) {
    if (system != NULL && instance != NULL) {
        NuLinkedListRemove(&system->active_instances, &instance->link);
        instance->link.next = NULL;
        NuLinkedListAppend(&system->free_instances, &instance->link);
    }
    return instance;
}

void TrafficAnimSys_Reset(TRAFFICANIMSYS_s *system) {
    i32 i;
    struct TRAFFICANIM_s *animation;
    i32 animation_index;
    NULISTHDR *free_list;
    NULISTHDR *active_list;
    if (system == NULL) {
        return;
    }
    free_list = &system->free_instances;
    memset(free_list, 0, sizeof(*free_list));
    active_list = &system->active_instances;
    memset(active_list, 0, sizeof(*active_list));
    memset(system->instances, 0, sizeof(system->instances));

    for (i = 0; i < 500; ++i) {
        NuLinkedListAppend(free_list, &system->instances[i].link);
    }

    animation = system->animations;
    for (animation_index = 0; animation_index < system->animation_count; ++animation_index, ++animation) {
        f32 frame = 0.0f;
        while (frame < animation->end_frame) {
            if (TrafficAnimSys_Spawn(system, animation, -1, frame) == NULL) {
                break;
            }
            frame += animation->frame_interval - animation->random_interval + animation->random_interval * 2.0f * NuRandFloat();
        }

        animation->next_spawn_time =
            animation->frame_interval - animation->random_interval + animation->random_interval * 2.0f * NuRandFloat();
    }
}

extern "C" void TrafficAnimSys_Update(TRAFFICANIMSYS_s *system) {
    struct TRAFFICANIMINSTANCE_s *instance;
    struct TRAFFICANIM_s *animation;
    i32 animation_index;
    if (system == NULL) {
        return;
    }

    instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->active_instances));
    while (instance != NULL) {
        TRAFFICANIMINSTANCE_s *next = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetNext(&system->active_instances, &instance->link));
        TRAFFICANIM_s *animation = instance->animation;
        instance->frame += animation->tfactor * FRAMETIME * 60.0f;
        if (instance->frame > animation->end_frame) {
            TrafficAnimSys_Free(system, instance);
        }
        instance = next;
    }

    animation = system->animations;
    for (animation_index = 0; animation_index < system->animation_count; ++animation_index, ++animation) {
        animation->next_spawn_time -= animation->tfactor * FRAMETIME * 60.0f;
        if (animation->next_spawn_time <= 0.0f) {
            TrafficAnimSys_Spawn(system, animation, -1, 0.0f);

            animation->next_spawn_time =
                animation->frame_interval - animation->random_interval + animation->random_interval * 2.0f * NuRandFloat();
        }
    }
}

extern "C" void TrafficAnimSys_Draw(TRAFFICANIMSYS_s *system) {
    i32 room;
    NUMTX matrix;
    if (system == NULL) {
        return;
    }

    if (traffic_portalling != 0) {
        struct TRAFFICANIMINSTANCE_s *instance;
        u32 visible_rooms = 0;
        for (room = 0; room < WORLD->current_gscn->portal_info.num_rooms && room < 32; ++room) {
            if (WORLD->rooms_visible_ptr[room] != 0) {
                visible_rooms |= 1U << room;
            }
        }

        instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->active_instances));
        while (instance != NULL) {
            i32 frame_index = (i32)((instance->frame - 1.0f) / instance->animation->room_frame_interval);
            if (frame_index < 256) {
                u32 animation_rooms;
                u8 room = instance->animation->rooms[frame_index];
                if (room == 0xff) {
                    animation_rooms = TRAFFIC_ALL_ROOMS;
                } else {
                    animation_rooms = 1U << room;
                }
                room = instance->animation->rooms[frame_index + 1];
                if (room == 0xff) {
                    animation_rooms = TRAFFIC_ALL_ROOMS;
                } else {
                    animation_rooms |= 1U << room;
                }

                if (animation_rooms == TRAFFIC_ALL_ROOMS || (visible_rooms & animation_rooms) != 0) {
                    EvalAnim(&instance->animation->special, instance->frame, &matrix, 1);
                    matrix.m31 += instance->animation->y_offset;
                    NuSpecialDrawAt(&system->vehicles[instance->vehicle_index], &matrix);
                }
            }

            instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetNext(&system->active_instances, &instance->link));
        }
    } else {
        TRAFFICANIMINSTANCE_s *instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetHead(&system->active_instances));
        while (instance != NULL) {
            TRAFFICANIM_s *animation = instance->animation;
            if (animation->disabled == 0) {
                EvalAnim(&animation->special, instance->frame, &matrix, 1);
                matrix.m31 += instance->animation->y_offset;
                NuSpecialDrawAt(&system->vehicles[instance->vehicle_index], &matrix);
            }
            instance = (TRAFFICANIMINSTANCE_s *)(NuLinkedListGetNext(&system->active_instances, &instance->link));
        }
    }
}

struct Unk659c10Inner {
    char pad0[0x84];
    u32 flags;
};

struct Unk659c10Obj {
    u8 pad0[0x5a - 0x0];
    i16 f5a;
    u8 pad5c[0x9a8 - 0x5c];
    Unk659c10Inner *f9a8;
    u8 pad9ac[0x9c5 - 0x9ac];
    char b9c5;
};

i32 FUN_0062dad0(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type, i32 *out_diff, i32 force);
extern i32 g_unk00933c34;
extern i32 g_unk009396d4;

// from lb1 gameapi/unk_00659930.cpp
void FUN_0062dca0(Unk659c10Obj *obj) {
    i32 base;
    if (FUN_0062dad0(obj, &base, 0, 0, 0)) {
        i32 v = 0;
        if (obj->f9a8 && g_unk00933c34 != -1 && obj->b9c5 == g_unk00933c34) {
            u32 fl = obj->f9a8->flags;
            if (fl & 0x40) {
                v = g_unk009396d4;
                if (fl & 1) {
                    v = -v;
                }
            }
        }
        obj->f5a = base + ((v + 180) << 16) / 360;
    }
}

// from lb1 gameapi/unk_00648950.cpp
void Unk_0062f2d0(void) {
}

extern "C" i32 EdFileReadInt(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

static void NuVecZeroInline(f32 *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" char EdFileReadChar(void);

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
