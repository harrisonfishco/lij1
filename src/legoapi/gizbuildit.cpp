// legoapi/gizbuildit.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/startup_dats.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct buildit_reset_progress_s { // size 0x60
    u32 completed[2];                     // 0x00
    u32 active[2];                        // 0x08
    u32 visible[2];                       // 0x10
    u32 reward_released[2];               // 0x18
    u8 built_object_count[64];            // 0x20
} BUILDIT_RESET_PROGRESS;

extern "C" {}
extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x0060ef00
    i32 GizBuildIt_AtStart(GIZBUILDIT *buildit) {
        if (buildit != NULL && buildit->built_object_count == 0 && buildit->builders_active == 0) {
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0060ef20
    i32 GizBuildIt_AtEnd(void *buildit_pointer) {
        GIZBUILDIT *buildit = (GIZBUILDIT *)buildit_pointer;
        if (buildit != NULL && buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0060ef40
    void GizBuildIt_TurnOff(GIZBUILDIT *buildit) {
        if (buildit != NULL) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= ~2;
        }
    }
}

// FUNCTION: LEGOINDY 0x0060ef70
extern "C" void GizBuildIt_SetHeadTarget(GIZBUILDIT *buildit, GAMEOBJECT *player) {
    if (buildit->anim_object_count != 0) {
        i32 index = buildit->built_object_count;
        if (index >= buildit->anim_object_count) {
            index = buildit->anim_object_count - 1;
        }
        GIZBUILDITANIMDATA_s *data = buildit->anim_objects[index]->buildit_data;
        SetHeadTarget(player, &data->start_mtx.translation, 0, 2.0f, 1.0f, 2.0f);
    }
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0060f630
    void GizBuildItPushAwayFromStart(GAMEOBJECT *player, GIZBUILDIT *buildit) {
        GIZBUILDITANIMDATA_s *data;
        GAMEANIMOBJ *object;
        NUVEC maximum = v000;
        NUVEC minimum = v000;
        NUVEC start_position;
        NUVEC centre;
        NUVEC radius_centre;
        NUVEC player_position;
        NUVEC position;
        f32 radius;
        f32 nearest_distance;
        f32 dx;
        f32 dz;
        f32 distance;
        i32 nearest = 0;
        i32 i;
        if (player == NULL || buildit == NULL || buildit->anim_set == NULL || buildit->anim_object_count == 0) {
            return;
        }
        minimum.x = 1.0e9f;
        minimum.z = 1.0e9f;
        player_position = player->collision_position;
        maximum.x = -1.0e9f;
        maximum.z = -1.0e9f;
        start_position = buildit->start_position;
        if (buildit->state_flags & 0x10) {
            nearest_distance = 1.0e9f;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - player_position.x;
                dz = position.z - player_position.z;
                distance = dz * dz + dx * dx;
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    centre = position;
                    nearest = i;
                }
            }
            object = buildit->anim_objects[nearest];
            NuSpecialGetBounds(&object->special, &minimum, &maximum);
            NuSpecialGetRadius(&object->special, &radius_centre, &radius);
        } else {
            centre = start_position;
            for (i = 0; i < buildit->anim_object_count; ++i) {
                data = buildit->anim_objects[i]->buildit_data;
                position = data->start_mtx.translation;
                dx = position.x - start_position.x;
                dz = position.z - start_position.z;
                if (!(maximum.x > dx)) {
                    maximum.x = dx;
                }
                if (!(maximum.z > dz)) {
                    maximum.z = dz;
                }
                if (!(minimum.x < dx)) {
                    minimum.x = dx;
                }
                if (!(minimum.z < dz)) {
                    minimum.z = dz;
                }
            }
            radius = maximum.z * maximum.z + maximum.x * maximum.x;
            radius = NuFsqrt(radius);
        }
        maximum.x += centre.x;
        maximum.z += centre.z;
        minimum.x += centre.x;
        minimum.z += centre.z;
        PushAway(&centre, radius, &minimum, &maximum, player, NULL, 1.0f, 0);
    }

    // FUNCTION: LEGOINDY 0x006101b0
    void GizBuildIts_PostLoad(WORLDINFO *world, void *pointer) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            if (buildit->availability_flags & 0x80) {
                i32 type_id = GizmoBlowupGetTypeFromNameTableId(world, buildit->blowup_type);
                buildit->availability_flags &= ~0x80;
                buildit->blowup_type = (i16)type_id;
            }
        }
    }

    // FUNCTION: LEGOINDY 0x006102e0
    void GizBuildit_SetVisibility(GIZBUILDIT *buildit, i32 visible) {
        if (buildit != NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, visible);
            buildit->availability.visible = visible != 0;
        }
    }

    // FUNCTION: LEGOINDY 0x00610320
    void GizmoBuildit_SetVisibility(GIZMO *gizmo, i32 visible) {
        GIZBUILDIT *buildit;
        if (gizmo == NULL) {
            return;
        }
        buildit = gizmo->buildit;
        if (buildit == NULL) {
            return;
        }
        GameAnimSet_SetVisibility(buildit->anim_set, visible);
        buildit->availability.visible = visible != 0;
    }

    // FUNCTION: LEGOINDY 0x00610360
    NUVEC *GizmoBuildit_GetPos(GIZMO *gizmo) {
        if (gizmo == NULL || gizmo->object == NULL) {
            return NULL;
        }
        return &gizmo->buildit->position;
    }

    // Not paired with a LIJ1 address: the functions here need it.
    void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO *world_ptr) {
        buildit->availability.active = 1;
        buildit->availability.visible = 1;
        buildit->availability.reward_released = 0;

        buildit->start_position = buildit->position = buildit->file_position;
        buildit->bounds_radius = NuTrigTable[0x3000];

        if (buildit->anim_set != NULL && buildit->anim_set->objects != NULL) {
            struct gameanimobj_s *object;
            f32 span;
            f32 span_z;
            NUVEC start_max;
            NUVEC start_min;
            NUVEC end_min;
            NUVEC end_max;
            start_min.x = end_min.x = 1000000000.0f;
            start_max.x = end_max.x = -1000000000.0f;
            start_min.y = end_min.y = 1000000000.0f;
            start_max.y = end_max.y = -1000000000.0f;
            start_min.z = end_min.z = 1000000000.0f;
            start_max.z = end_max.z = -1000000000.0f;

            for (object = buildit->anim_set->objects; object != NULL; object = object->next) {
                NUMTX evaluated;
                GIZBUILDITANIMDATA_s *data = object->buildit_data;
                memset(data, 0, sizeof(*data));

                EvalAnim(&object->special, object->start_frame, &evaluated, 1);
                data->start_mtx = evaluated;
                if (buildit->linked_buildit != NULL) {
                    data->start_mtx.m30 -= buildit->linked_buildit->file_position.x;
                    data->start_mtx.m31 -= buildit->linked_buildit->file_position.y;
                    data->start_mtx.m32 -= buildit->linked_buildit->file_position.z;
                    NuMtxRotateY(&data->start_mtx, buildit->linked_rotation);
                    data->start_mtx.m30 += buildit->file_position.x;
                    data->start_mtx.m31 += buildit->file_position.y;
                    data->start_mtx.m32 += buildit->file_position.z;
                    data->draw_mtx = data->start_mtx;
                }

                EvalAnim(&object->special, object->end_frame, &evaluated, 1);
                data->end_mtx = evaluated;
                if (buildit->linked_buildit != NULL) {
                    data->end_mtx.m30 -= buildit->linked_buildit->file_position.x;
                    data->end_mtx.m31 -= buildit->linked_buildit->file_position.y;
                    data->end_mtx.m32 -= buildit->linked_buildit->file_position.z;
                    NuMtxRotateY(&data->end_mtx, buildit->linked_rotation);
                    data->end_mtx.m30 += buildit->file_position.x;
                    data->end_mtx.m31 += buildit->file_position.y;
                    data->end_mtx.m32 += buildit->file_position.z;
                }

                if (data->start_mtx.m30 < start_min.x) {
                    start_min.x = data->start_mtx.m30;
                }
                if (data->start_mtx.m30 > start_max.x) {
                    start_max.x = data->start_mtx.m30;
                }
                if (data->start_mtx.m31 < start_min.y) {
                    start_min.y = data->start_mtx.m31;
                }
                if (data->start_mtx.m31 > start_max.y) {
                    start_max.y = data->start_mtx.m31;
                }
                if (data->start_mtx.m32 < start_min.z) {
                    start_min.z = data->start_mtx.m32;
                }
                if (data->start_mtx.m32 > start_max.z) {
                    start_max.z = data->start_mtx.m32;
                }

                if (data->end_mtx.m30 < end_min.x) {
                    end_min.x = data->end_mtx.m30;
                }
                if (data->end_mtx.m30 > end_max.x) {
                    end_max.x = data->end_mtx.m30;
                }
                if (data->end_mtx.m31 < end_min.y) {
                    end_min.y = data->end_mtx.m31;
                }
                if (data->end_mtx.m31 > end_max.y) {
                    end_max.y = data->end_mtx.m31;
                }
                if (data->end_mtx.m32 < end_min.z) {
                    end_min.z = data->end_mtx.m32;
                }
                if (data->end_mtx.m32 > end_max.z) {
                    end_max.z = data->end_mtx.m32;
                }

                data->wobble_time = 0.2f;
            }

            buildit->start_position.x = (start_min.x + start_max.x) * 0.5;
            buildit->start_position.y = (start_min.y + start_max.y) * 0.5;
            buildit->start_position.z = (start_min.z + start_max.z) * 0.5;
            span = start_max.x - start_min.x;
            span_z = start_max.z - start_min.z;
            if (span > span_z) {
                buildit->bounds_radius = span;
            } else {
                buildit->bounds_radius = span_z;
            }
            buildit->bounds_radius *= NuTrigTable[0x3000];
            buildit->position.x = (end_min.x + end_max.x) * 0.5;
            buildit->position.y = (end_min.y + end_max.y) * 0.5;
            buildit->position.z = (end_min.z + end_max.z) * 0.5;
        }

        if (buildit->wobble_parameter != 0) {
            buildit->state_flags |= GIZBUILDIT_STATE_ROTATING_WOBBLE;
        } else {
            buildit->state_flags &= (u16)(~GIZBUILDIT_STATE_ROTATING_WOBBLE);
        }
        buildit->build_state = GIZBUILDIT_BUILD_IDLE;
        buildit->built_object_count = 0;

        if (world_ptr != NULL) {
            WORLDINFO *world = world_ptr;
            buildit->room_index = world->current_gscn != NULL ? NuPortalWhichRoom(world->current_gscn, &buildit->file_position) : -1;
        }
    }

    // FUNCTION: LEGOINDY 0x00610780
    void GizBuildIts_Reset(WORLDINFO *world, void *system_pointer, void *progress_pointer) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        BUILDIT_RESET_PROGRESS *progress = (BUILDIT_RESET_PROGRESS *)progress_pointer;
        GIZBUILDIT *buildit = system->buildits;
        i32 index;
        for (index = 0; index < system->count; ++index, ++buildit) {
            GizBuildit_Reset(buildit, world);
            if (progress != NULL && index < 64) {
                i32 word = index / 32;
                u32 bit = 1u << (index & 31);
                buildit->build_state = (progress->completed[word] & bit) != 0 ? GIZBUILDIT_BUILD_BUILT : GIZBUILDIT_BUILD_IDLE;
                buildit->availability.visible = (progress->visible[word] & bit) != 0;
                buildit->availability.active = (progress->active[word] & bit) != 0;
                buildit->availability.reward_released = (progress->reward_released[word] & bit) != 0;
                buildit->built_object_count = progress->built_object_count[index];
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00610860
    void GizBuildIts_EarlyUpdate(void *world, void *pointer, f32 delta_time) {
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)pointer;
        GIZBUILDIT *buildit;
        i32 i;
        if (system == NULL) {
            return;
        }
        buildit = system->buildits;
        for (i = 0; i < system->count; ++i, ++buildit) {
            buildit->availability_flags &= ~4;
            buildit->builders_active = 0;
        }
    }

    // FUNCTION: LEGOINDY 0x00610bd0
    void GizBuildIts_AddGizmos(GIZMOSYS *giz, i32 type, void *world, void *data) {
        GIZBUILDITSYS_s *s = (GIZBUILDITSYS_s *)data;
        i32 i;
        if (s == NULL) {
            return;
        }
        for (i = 0; i < s->count; ++i) {
            if (NuStrLen(s->buildits[i].name) != 0) {
                AddGizmo(giz, type, NULL, &s->buildits[i]);
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00610c30
    char *GizmoBuildit_GetGizmoName(GIZMO *gizmo) {
        return gizmo != NULL ? (char *)gizmo->object : NULL;
    }

    // FUNCTION: LEGOINDY 0x00610c40
    i32 GizmoBuildit_GetOutput(GIZMO *gizmo, i32 output_index, i32 force_read) {
        GIZBUILDIT *buildit = gizmo->buildit;
        if (((buildit->availability.visible && buildit->availability.active) || force_read != 0) &&
            buildit->build_state == GIZBUILDIT_BUILD_BUILT) {
            return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00610c70
    char *GizmoBuildit_GetOutputName(GIZMO *gizmo, i32 output) {
        return "Finished";
    }

    // FUNCTION: LEGOINDY 0x00610c80
    i32 GizmoBuildit_GetNumOutputs(GIZMO *gizmo) {
        return 1;
    }

    // FUNCTION: LEGOINDY 0x00610c90
    void *GizBuildIts_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
        return GizmoBufferAlloc(buffer, end, 0x60);
    }

    // FUNCTION: LEGOINDY 0x00610cb0
    void GizBuildIts_ClearProgress(void *owner, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));
    }

    // FUNCTION: LEGOINDY 0x00610cf0
    void GizBuildIts_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        BUILD_PROGRESS_SYSTEM *system = (BUILD_PROGRESS_SYSTEM *)data;
        BUILD_PROGRESS_RECORD *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));

        record = system->records;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (record->build_state != 0) {
                progress->built[word] |= bit;
            }
            if (!(record->flags & 2)) {
                progress->visible[word] &= ~bit;
            }
            if (!(record->flags & 1)) {
                progress->enabled[word] &= ~bit;
            }
            if (record->flags & 0x200) {
                progress->completed[word] |= bit;
            }
            progress->object_count[index] = record->built_object_count;
        }
    }

    // FUNCTION: LEGOINDY 0x00610df0
    void GizBuildIt_Finish(GIZBUILDIT *buildit) {
        buildit->build_state = GIZBUILDIT_BUILD_BUILT;
        if ((buildit->state_flags & 2) != 0) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= (u16)~2u;
        }
        if (GizBuildIt_FinishFn != NULL) {
            GizBuildIt_FinishFn(buildit);
        }
    }

    // FUNCTION: LEGOINDY 0x00610e30
    void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GAMEOBJECT *player) {
        buildit->step_duration = 0.3f;
        if (player != NULL) {
            buildit->step_duration = (f64)0.3f / GizBuildItMul(player);
        }
        buildit->step_timer = buildit->step_duration;
    }
}

// FUNCTION: LEGOINDY 0x00611030
extern "C" void GizBuildIt_SetToEnd(GIZBUILDIT *buildit) {
    if (buildit == NULL) {
        return;
    }
    buildit->availability_flags |= 2;
    if (buildit->linked_buildit != NULL) {
        for (i32 i = 0; i < buildit->anim_object_count; ++i) {
            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
            data->draw_mtx = data->start_mtx;
        }
    } else {
        GameAnimSet_SetVisibility(buildit->anim_set, 1);
        GameAnimSet_JumpToEnd(buildit->anim_set);
        buildit->step_duration = 0.3f;
        buildit->step_timer = 0.3f;
    }
    buildit->built_object_count = 0;
    if (buildit->anim_set != NULL) {
        buildit->built_object_count = buildit->anim_object_count;
    }
    buildit->availability_flags &= ~4U;
    buildit->builders_active = 0;
    buildit->build_state = 2;
    if ((buildit->state_flags & 2) != 0) {
        if (buildit->linked_buildit == NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, 0);
        }
        buildit->availability_flags &= ~2U;
    }
    if (GizBuildIt_FinishFn != NULL) {
        GizBuildIt_FinishFn(buildit);
    }
}

extern "C" {}
