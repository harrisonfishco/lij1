// gameapi/unk_005a7ef0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/gameapi/gizobstacle_unk.h"

// The rest of this TU is the Mac's GizObstacle file (GizObstacles_Load 0x5b6d60
// .. GizObstacles_RegisterGizmo 0x5b9cd0); callbacks named by their
// RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 GameAnimSet_Stop(GAMEANIMSET_s *parts);

extern "C" i16 EdFileReadShort(void);

void Gizobstacle_ReadAnimSetData(GAMEANIMOBJ *object, u8 version) {
    if (object == NULL) {
        return;
    }
    u16 fallback;
    u16 *data = (u16 *)object->object_data;
    if (data == NULL) {
        fallback = 0;
        data = &fallback;
    }
    if (version > 7) {
        data[0] = EdFileReadShort();
    } else if (object->flags20 & 2) {
        data[0] |= 1;
    }
}

typedef struct GIZOBSTACLESYS_s {
    GIZOBSTACLE *obstacles; // 0x00
    GIZMO **p4;             // 0x04, active gizmos
    u16 count;              // 0x08
    u16 max;                // 0x0a
    u16 active_count;       // 0x0c
    u8 pade[0x10 - 0xe];
    void *pool; // 0x10
} GIZOBSTACLESYS;

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_AddLevelSfx(void *world, void *sys_ptr, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = sys->obstacles;
    for (i32 i = 0; i < sys->count; i++, obstacle++) {
        if (obstacle->sfx[0] != -1) {
            AddLevelSfxFromId(obstacle->sfx[0], sfx_ids, sfx_count, max_sfx);
        }
        if (obstacle->sfx[1] != -1) {
            AddLevelSfxFromId(obstacle->sfx[1], sfx_ids, sfx_count, max_sfx);
        }
    }
}

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

// from lb1 gameapi/unk_005b6c50.cpp
void *GizObstacles_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZOBSTACLESYS));
    sys->max = world->current_level->max_obstacles;
    sys->obstacles = (GIZOBSTACLE *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZOBSTACLE));
    sys->p4 = (GIZMO **)GameBufferAlloc(&world->buf104, &world->bufEnd108, sys->max * sizeof(GIZMO *));
    sys->pool = GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 4, (u16)world->current_level->max_obstacle_objects);
    for (i32 i = 0; i < sys->max; i++) {
        sys->obstacles[i].parts =
            GameAnimSet_Create(&world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)sys->pool, world->game_anim_sys);
    }
    world->giz_obstacle_sys = sys;
    return sys;
}

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *buf_end, i32 a, i32 count);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *anim_sys);

extern "C" i32 GizmoBlowupGetTypeFromNameTableId(WORLDINFO_s *world, i32 id);

extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

nuvec_s *GizmoObstacle_GetPos(GIZMO *gizmo) {
    if (gizmo != NULL && gizmo->object != NULL) {
        return &((GIZOBSTACLE *)gizmo->object)->position;
    }
    return NULL;
}

i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *pos, f32 *radius, f32 *a, i32 b, i32 c, i32 d);

// from lb1 gameapi/unk_005a7ef0.cpp
static void GizObstacle_Unk005a8500(GIZOBSTACLE *obstacle, i32 mode) {
    obstacle->v28 = obstacle->position;
    obstacle->f6c = 1.0f;
    GameAnimSet_GetCentreAndRadius(obstacle->parts, &obstacle->v28, &obstacle->f6c, 0, mode, 1, 1);
}

void Unk_InlineUser_005a8500(GIZOBSTACLE *obstacle, i32 mode) {
    GizObstacle_Unk005a8500(obstacle, mode);
}

void GizObstacle_Stop(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL) {
        GameAnimSet_Stop(obstacle->parts);
    }
}

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacle_PlayForwards(GIZOBSTACLE *obstacle) {
    if (obstacle == NULL) {
        return;
    }
    GameAnimSet_SetRepeating(obstacle->parts, obstacle->bc4 == 2 && !obstacle->b20);
    if (obstacle->control < 0.0f) {
        GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f64, 0);
    } else {
        GameAnimSet_Play(obstacle->parts, obstacle->control * obstacle->f60, 0);
        if (obstacle->bc4 != 4) {
            obstacle->f54 = obstacle->f50;
        }
    }
}

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle) {
    if (obstacle == NULL) {
        return;
    }
    GameAnimSet_SetRepeating(obstacle->parts, obstacle->bc4 == 2 && !obstacle->b20);
    if (obstacle->control < 0.0f) {
        GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f60, 0);
    } else {
        GameAnimSet_Play(obstacle->parts, -obstacle->control * obstacle->f64, 0);
    }
}

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

void GizObstacleUpdate_Proximity(GIZOBSTACLE *obstacle);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacleUpdate_NoTrigger(GIZOBSTACLE *obstacle) {
    if ((obstacle->flags90 & 0x800) || obstacle->stay_open || obstacle->parts->state != 0) {
        obstacle->stay_shut = 1;
        GizObstacleUpdate_Proximity(obstacle);
    }
}

extern "C" void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 unk);

void Unk_005a9350(void) {
}

void Unk_005a9360(void) {
}

void GizObstacle_ShakeUnk005a9370(void) {
    GameCam_NewShake(g_unk00933024, 1.0f, 1.0f, 1.0f);
}

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacle_SetTechnoControlled(GIZOBSTACLE *obstacle, f32 control) {
    obstacle->techno_controlled = 1;
    obstacle->control = control;
}

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacle_SetPushControlled(GIZOBSTACLE *obstacle, GameObject_s *pusher, f32 control) {
    if (obstacle->bc4 != 0 || obstacle->parts->state != 2 || (obstacle->flags90 & 0x100)) {
        obstacle->push_controlled = 1;
        obstacle->control = control;
        obstacle->pusher = pusher;
    }
}

i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *out, i32 a, i32 b, i32 c);

// from lb1 gameapi/unk_005b6c50.cpp
GIZOBSTACLE *GizObstacle_FindNearest(GIZOBSTACLESYS *sys, nuvec_s *position, GameObject_s *use_average, f32 *distance_out, i32 type) {
    nuvec_s average;
    if (sys != NULL) {
        f32 best = 1000000000.0f;
        GIZOBSTACLE *found = NULL;
        GIZOBSTACLE *obstacle = sys->obstacles;
        for (i32 i = 0; i < sys->count; i++, obstacle++) {
            if ((type == -1 || obstacle->mode == type) && obstacle->visible && obstacle->active && !obstacle->b18) {
                f32 distance;
                if (use_average != NULL && obstacle->parts != NULL) {
                    if (!GameAnimSet_GetAveragePos(obstacle->parts, &average, 2, 1, 0)) {
                        continue;
                    }
                    distance = NuVecDistSqr(position, &average, NULL);
                } else {
                    distance = NuVecDistSqr(position, &obstacle->position, NULL);
                }
                if (distance < best) {
                    best = distance;
                    found = obstacle;
                }
            }
        }
        if (distance_out != NULL) {
            *distance_out = best;
        }
        return found;
    }
    return NULL;
}

i32 GizObstacles_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_obstacles;
    }
    return 0;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/unk_005b6c50.cpp
void GizObstacles_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world, void *sys_ptr) {
    GIZOBSTACLESYS *sys = (GIZOBSTACLESYS *)sys_ptr;
    if (sys == NULL) {
        return;
    }
    for (i32 i = 0; i < sys->count; i++) {
        if (NuStrLen(sys->obstacles[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &sys->obstacles[i]);
        }
    }
}

char *GizmoObstacle_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((GIZOBSTACLE *)gizmo->object)->name : NULL;
}

char *GizmoObstacle_GetOutputName(GIZMO *gizmo, i32 output) {
    switch (output) {
        case 0:
            return "AtEnd";
        case 1:
            return "NotAtStart";
        case 2:
            return "Proximity";
        case 3:
            return "AtStart";
        case 4:
            return "PlayingForward";
        case 5:
            return "Destroyed";
        case 6:
            return "WithinActiveFrames";
    }
    return NULL;
}

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizmoObstacle_GetNumOutputs(GIZMO *gizmo) {
    return 7;
}

extern "C" void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// from lb1 legogame/unk_004916c0.cpp
void *GizTorpedo_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, 0x90);
}

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS *sys, char *name) {
    if (sys != NULL && name != NULL) {
        GIZOBSTACLE *obstacle = sys->obstacles;
        for (i32 i = 0; i < sys->count; i++, obstacle++) {
            if (NuStrICmp(obstacle->name, name) == 0) {
                return obstacle;
            }
        }
    }
    return NULL;
}

extern "C" i32 GameAnimSet_JumpToStart(GAMEANIMSET *set);

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" void GizObstacle_JumpToStart(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL && obstacle->parts != NULL) {
        GameAnimSet_JumpToStart(obstacle->parts);
    }
}

extern "C" i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *parts);

// from lb1 gameapi/unk_005b6c50.cpp
extern "C" void GizObstacle_JumpToEnd(GIZOBSTACLE *obstacle) {
    if (obstacle != NULL && obstacle->parts != NULL) {
        GameAnimSet_JumpToEnd(obstacle->parts);
    }
}

extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

// from lb1 gameapi/unk_005b6c50.cpp
i32 FUN_005aa840(void) {
    WORLDINFO_s *world = WORLD;
    if (world->giz_obstacle_sys) {
        GIZOBSTACLESYS **sys = &world->giz_obstacle_sys;
        GIZOBSTACLE *ob = (*sys)->obstacles;
        for (i32 i = 0; i < WORLD->giz_obstacle_sys->count; i++, ob++) {
            if ((ob->flags & 2) && (ob->flags & 1) && !(ob->flags & 0x40000) && ob->f74 > 1.0f) {
                if ((player != NULL && NuVecDistSqr(&player->position, &ob->position, NULL) < 2.25f) ||
                    (player2 != NULL && NuVecDistSqr(&player2->position, &ob->position, NULL) < 2.25f)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);

// from lb1 gameapi/unk_005b6c50.cpp
void GizmoObstacle_Activate(GIZMO *gizmo, i32 activate) {
    if (gizmo == NULL) {
        return;
    }
    GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
    if (activate) {
        if (!(obstacle->flags & 1)) {
            GameAnimSet_JumpToStart(obstacle->parts);
        }
    } else if (obstacle->flags & 1) {
        obstacle->flags |= 0x100000;
        GameAnimSet_SetRepeating(obstacle->parts, 0);
        obstacle->flags &= ~0x100000;
    }
    obstacle->flags &= ~0x400;
    obstacle->active = activate != 0;
    if (activate) {
        obstacle->flags &= ~0x40200;
        GameAnimSet_EvaluateState(obstacle->parts);
    }
}

extern "C" void GizObstacle_PlayBackwards(GIZOBSTACLE *obstacle);

// from lb1 gameapi/unk_005b6c50.cpp
i32 GizmoObstacle_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo == NULL) {
        return 0;
    }
    GIZOBSTACLE *obstacle = (GIZOBSTACLE *)gizmo->object;
    if (obstacle == NULL) {
        return 0;
    }
    if ((obstacle->flags & 0x200) && (obstacle->parts->state == 2 || obstacle->parts->state == 1)) {
        obstacle->flags = (obstacle->flags & ~0x200) | 1;
    }
    if (obstacle->flags & 0x2000) {
        obstacle->flags = (obstacle->flags & ~0x200) | 1;
    }
    if (query & 1) {
        if (value == ((obstacle->flags >> 9) & 1) && (!(query & 4) || ((obstacle->flags >> 1) & 1) != value)) {
            return 0;
        }
        if (value == 1 && (obstacle->flags & 0x2000)) {
            return 0;
        }
        return 1;
    }
    if (value) {
        obstacle->flags |= 0x100000;
        GameAnimSet_SetRepeating(obstacle->parts, 0);
        GizObstacle_PlayBackwards(obstacle);
        obstacle->flags = (obstacle->flags & ~0x100001) | 0x200;
        return 1;
    }
    obstacle->flags = (obstacle->flags & ~0x200) | 1;
    return 1;
}
