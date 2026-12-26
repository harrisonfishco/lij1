// legoapi/gizturret.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <stdio.h>
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "legoapi/world/levels.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct TURRET_ANIM_DATA { // size 0x4
    u8 flags;                     // 0x0
    u8 role;                      // 0x1
    i16 platform_id;              // 0x2
} TURRET_ANIM_DATA;

typedef struct {      // size 0x70
    u32 enabled[2];   // 0x00
    u32 visible[2];   // 0x08
    u32 reward[2];    // 0x10
    u32 fired[2];     // 0x18
    u32 stopped[2];   // 0x20
    u32 completed[2]; // 0x28
    u8 timers[64];    // 0x30
} TURRET_PROGRESS;

extern "C" {
    // FUNCTION: LEGOINDY 0x006390e0
    void GizTurrets_PostLoad(WORLDINFO *world, void *pointer) {
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)pointer;
        GIZTURRET_s *turret;
        i32 i;
        if (system == NULL) {
            return;
        }
        turret = system->turrets;
        for (i = 0; i < system->count; ++i, ++turret) {
            if (turret->blowup_pending) {
                i32 type_id = GizmoBlowupGetTypeFromNameTableId(world, turret->blowup_type);
                turret->blowup_pending = 0;
                turret->blowup_type = (i16)type_id;
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00639140
    void GizTurrets_AddLevelSfx(void *world, void *system_pointer, i32 *ids, i32 *count, i32 capacity) {
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)system_pointer;
        GIZTURRET_s *turret;
        i32 index;
        if (system == NULL) {
            return;
        }
        turret = system->turrets;
        for (index = 0; index < system->count; ++index, ++turret) {
            if (turret->fire_sfx != -1) {
                AddLevelSfxFromId(turret->fire_sfx, ids, count, capacity);
            }
            if (turret->rotate_sfx != -1) {
                AddLevelSfxFromId(turret->rotate_sfx, ids, count, capacity);
            }
            if (turret->destroy_sfx != -1) {
                AddLevelSfxFromId(turret->destroy_sfx, ids, count, capacity);
            }
        }
    }

    // FUNCTION: LEGOINDY 0x006392b0
    void GizmoTurret_Activate(GIZMO *gizmo, i32 active) {
        GIZTURRET_s *turret;
        if (gizmo != NULL) {
            turret = gizmo->turret;
            turret->active = active != 0;
            if (turret->active) {
                turret->flags &= (u16) ~(TURRET_FLAG_AIM_AT_FIXED_ANGLES | TURRET_FLAG_UPDATE_DISABLED);
                turret->shots_fired = 0;
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00639300
    i32 GizmoTurret_ActivateRev(GIZMO *gizmo, i32 reverse, i32 mode) {
        GIZTURRET_s *turret;
        if (gizmo == NULL || gizmo->object == NULL) {
            return 0;
        }
        turret = gizmo->turret;
        if ((mode & 1) != 0) {
            if (turret->active) {
                return reverse;
            }
            turret->aim_at_fixed_angles = 0;
            return reverse == 0;
        }
        turret->active = reverse == 0;
        return 1;
    }

    // FUNCTION: LEGOINDY 0x00639370
    static void GizTurret_SetVisible(GIZTURRET_s *turret, i32 visible) {
        if (turret != NULL) {
            GameAnimSet_SetVisibility(turret->anim_set, visible);
            turret->visible = visible != 0;
        }
    }

    // FUNCTION: LEGOINDY 0x006393a0
    void GizmoTurret_SetVisibility(GIZMO *gizmo, i32 visible) {
        if (gizmo != NULL && gizmo->object != NULL) {
            GizTurret_SetVisible(gizmo->turret, visible);
        }
    }

    // FUNCTION: LEGOINDY 0x006393e0
    NUVEC *GizmoTurret_GetPos(GIZMO *gizmo) {
        if (gizmo == NULL || gizmo->object == NULL) {
            return NULL;
        }
        return &gizmo->turret->position;
    }

    // FUNCTION: LEGOINDY 0x0063aae0
    GIZTURRET_s *GizTurret_FindNearest(GIZTURRETSYS_s *system, NUVEC *position, GAMEOBJECT *object, f32 *distance_squared) {
        if (system != NULL) {
            GIZTURRET_s *turret = system->turrets;
            GIZTURRET_s *nearest = NULL;
            f32 best_distance = 1000000000.0f;
            f32 distance;
            for (i32 i = 0; i < system->count; ++i, ++turret) {
                if (!turret->visible) {
                    continue;
                }
                if (!turret->active) {
                    continue;
                }
                distance = NuVecDistSqr(position, &turret->position, NULL);
                if (distance < best_distance) {
                    nearest = turret;
                    best_distance = distance;
                }
            }
            if (distance_squared != NULL) {
                *distance_squared = best_distance;
            }
            return nearest;
        }
        return NULL;
    }

    // FUNCTION: LEGOINDY 0x0063ac30
    void GizTurrets_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
        GIZTURRETSYS_s *s = (GIZTURRETSYS_s *)data;
        i32 i;
        if (s == NULL) {
            return;
        }
        for (i = 0; i < s->count; ++i) {
            if (NuStrLen(s->turrets[i].name) != 0) {
                AddGizmo(giz, type, NULL, &s->turrets[i]);
            }
        }
    }

    // FUNCTION: LEGOINDY 0x0063ac90
    char *GizmoTurret_GetGizmoName(GIZMO *gizmo) {
        if (gizmo != NULL) {
            return gizmo->turret->name;
        }
        return NULL;
    }

    // FUNCTION: LEGOINDY 0x0063acb0
    i32 GizmoTurret_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
        GIZTURRET_s *turret = gizmo->turret;
        switch (output) {
            case TURRET_OUTPUT_DESTROYED:
                if (turret->aim_at_fixed_angles || turret->update_disabled) {
                    return 1;
                }
                break;
            case TURRET_OUTPUT_FIRED:
                if (turret->fired_this_frame) {
                    return 1;
                }
                break;
            case TURRET_OUTPUT_FIRED_SHOTS:
                if (turret->shots_fired >= turret->shots_required) {
                    return 1;
                }
                break;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0063ad00
    char *GizmoTurret_GetOutputName(GIZMO *gizmo, i32 output) {
        switch (output) {
            case TURRET_OUTPUT_DESTROYED:
                return "destroyed";
            case TURRET_OUTPUT_FIRED:
                return "fired";
            case TURRET_OUTPUT_FIRED_SHOTS: {
                GIZTURRET_s *turret = gizmo->turret;
                if (turret != NULL) {
                    sprintf(TurretOutputBuffer, "Fired %d Shots", turret->shots_required);
                    return TurretOutputBuffer;
                }
            }
        }
        return NULL;
    }

    // FUNCTION: LEGOINDY 0x0063ad50
    i32 GizmoTurret_GetNumOutputs(GIZMO *gizmo) {
        return 3;
    }

    // FUNCTION: LEGOINDY 0x0063ad60
    void *GizTurrets_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
        return GizmoBufferAlloc(buffer, end, 0x70);
    }

    // FUNCTION: LEGOINDY 0x0063ad80
    void GizTurrets_ClearProgress(void *owner, void *progress_ptr) {
        TURRET_PROGRESS *progress = (TURRET_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->reward, 0, sizeof(progress->reward));
        memset(progress->fired, 0, sizeof(progress->fired));
        memset(progress->stopped, 0, sizeof(progress->stopped));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->timers, 255, sizeof(progress->timers));
    }

    // FUNCTION: LEGOINDY 0x0063add0
    GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name) {
        GIZTURRET_s *turret = NULL;
        if (system != NULL && name != NULL) {
            turret = system->turrets;
            for (i32 i = 0; i < system->count; ++i, ++turret) {
                if (NuStrICmp(turret->name, name) == 0) {
                    return turret;
                }
            }
        }
        return turret;
    }

    // FUNCTION: LEGOINDY 0x0063ae20
    void GizTurrets_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        TURRET_PROGRESS *progress = (TURRET_PROGRESS *)progress_ptr;
        GIZTURRETSYS_s *system = (GIZTURRETSYS_s *)data;
        GIZTURRET_s *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->reward, 0, sizeof(progress->reward));
        memset(progress->fired, 0, sizeof(progress->fired));
        memset(progress->stopped, 0, sizeof(progress->stopped));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->timers, 255, sizeof(progress->timers));

        record = system->turrets;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (!record->visible) {
                progress->visible[word] &= ~bit;
            }
            if (!record->active) {
                progress->enabled[word] &= ~bit;
            }
            if (record->aim_locked) {
                progress->reward[word] |= bit;
            }
            if (record->aim_at_fixed_angles) {
                progress->fired[word] |= bit;
            }
            if (record->update_disabled) {
                progress->stopped[word] |= bit;
            }
            if (record->reward_released) {
                progress->completed[word] |= bit;
            }
            progress->timers[index] = record->state;
        }
    }
}
