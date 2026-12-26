// gameapi/apiobject.c: from saga-pc's file of that name (tools/mapping/port.py).
#include "gameapi/edptl.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/light/lighting.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include <float.h>
#include <string.h>
// GLOBAL: LEGOINDY 0x00a8f1ac
APICHARSYS *apicharsys = 0;
// GLOBAL: LEGOINDY 0x00a8f1c4
static void *RedirectAnimList = 0;
// GLOBAL: LEGOINDY 0x00a8f1e0
i32 notransparentchardraw = 0;
// GLOBAL: LEGOINDY 0x00a8f1ec
static API_ACTION_INFO *APIActionInfo = 0;
// GLOBAL: LEGOINDY 0x00a8f1f0
static API_EXTRA_ACTION *APIExtraActionData = 0;

// Not paired with a LIJ1 address: the functions here need it.
static f32 APIObjectSafeDivide(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// FUNCTION: LEGOINDY 0x0058bf60
APIOBJECTSYS *APIObjectSysInit(i32 object_size, VARIPTR *buffer, VARIPTR *end) {
    APIOBJECTSYS *system = AISysBufferAlloc(buffer, end, sizeof(*system));
    if (system != NULL) {
        memset(system, 0, sizeof(*system));
        if (object_size != 0) {
            u32 bytes = (u32)object_size * 64u;
            system->objects = AISysBufferAlloc(buffer, end, bytes);
            if (system->objects != NULL) {
                system->object_size = (u32)object_size;
                memset(system->objects, 0, bytes);
            }
        }
    }
    return system;
}

// FUNCTION: LEGOINDY 0x0058c110
void APIObjectDestroyAll(APIOBJECTSYS *system) {
    if (system != NULL) {
        memset(system->objects, 0, system->object_size * 64);
    }
}

// FUNCTION: LEGOINDY 0x0058c130
i32 QuickNewRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 scan_flags, f32 max_distance, f32 step) {
    f32 distance;
    i32 hit;
    NUVEC direction;
    NUVEC travelled;
    NUVEC current;
    NUVEC segment;
    if (step > 0.0f) {
        distance = movement->x * movement->x + movement->y * movement->y + movement->z * movement->z;
        if (distance > max_distance * max_distance) {
            return 0;
        }
        if (distance < step * step) {
            return NewRayCast(position, movement, radius, scan_flags);
        }
        distance = NuFsqrt(distance);
        NuVecScale(&direction, movement, APIObjectSafeDivide(1.0f, distance));
        travelled.z = travelled.y = travelled.x = 0.0f;
        current = *position;
        while (distance > 0.0f) {
            if (distance >= step) {
                NuVecScale(&segment, &direction, step);
                distance -= step;
            } else {
                NuVecScale(&segment, &direction, distance);
                distance = 0.0f;
            }
            hit = NewRayCast(&current, &segment, radius, scan_flags);
            if (hit != 0) {
                NuVecAdd(movement, &travelled, &segment);
                return hit;
            }
            NuVecAdd(&current, &current, &segment);
            NuVecAdd(&travelled, &travelled, &segment);
        }
        return 0;
    } else {
        return NewRayCast(position, movement, radius, scan_flags);
    }
}

// FUNCTION: LEGOINDY 0x0058c7d0
void APIObjectVelocities(GAMEOBJECT *object) {
    f32 horizontal_squared;
    f32 absolute_velocity;
    u32 bits;

    if (object->velocity.x == 0.0f && object->velocity.z == 0.0f) {
        object->horizontal_velocity_magnitude = 0.0f;
        absolute_velocity = object->velocity.y;
        bits = *(u32 *)&absolute_velocity & 0x7fffffff;
        object->velocity_magnitude = *(f32 *)&bits;
        return;
    }

    horizontal_squared = object->velocity.x * object->velocity.x + object->velocity.z * object->velocity.z;
    object->horizontal_velocity_magnitude = NuFsqrt(horizontal_squared);
    if (object->velocity.y == 0.0f) {
        object->velocity_magnitude = object->horizontal_velocity_magnitude;
    } else {
        object->velocity_magnitude = NuFsqrt(object->velocity.y * object->velocity.y + horizontal_squared);
    }
}

// GLOBAL: LEGOINDY 0x00932b60
static f32 MINFORCEAPART = 0.333f;
// GLOBAL: LEGOINDY 0x00932b64
static f32 MAXFORCEAPART = 0.666f;

// FUNCTION: LEGOINDY 0x0058c880
i32 APIObjectCollision(APIOBJECT *first_input, APIOBJECT *second_input) {
    GAMEOBJECT *second = (GAMEOBJECT *)second_input;
    NUVEC first_component;
    NUVEC normal;
    i32 unused;
    GAMEOBJECT *first = (GAMEOBJECT *)first_input;
    f32 value;
    f32 radius_sum;
    f32 first_dot;
    f32 first_speed;
    f32 second_radius;
    f32 force;
    f32 first_weight;
    f32 second_weight;
    i32 already_touching;
    NUVEC *first_position = &first->initial_position;
    NUVEC *second_position = &second->initial_position;
    f32 second_speed;
    f32 second_dot;
    NUVEC second_component;
    NUVEC average;
    if ((U64_PAIR(first->collision_contact_mask) & U64_PAIR(second->collision_identity_mask)) != 0 ||
        (U64_PAIR(second->collision_contact_mask) & U64_PAIR(first->collision_identity_mask)) != 0) {
        already_touching = 1;
    } else {
        already_touching = 0;
    }
    U64_PAIR(first->collision_contact_mask) |= U64_PAIR(second->collision_identity_mask);
    U64_PAIR(second->collision_contact_mask) |= U64_PAIR(first->collision_identity_mask);
    second_radius = second->scaled_radius;
    radius_sum = first->scaled_radius + second_radius;
    value = radius_sum;
    if (value > 0.0f) {
        first_weight = first->scaled_radius / value * 2.0f;
        second_weight = 2.0f - first_weight;
    } else {
        first_weight = second_weight = 1.0f;
    }
    if (already_touching == 0) {
        if ((first->flags_1f8 & 0x80) != 0) {
            return 2;
        }
        if ((second->flags_1f8 & 0x80) != 0) {
            return 2;
        }
        NuVecSub(&normal, second_position, first_position);
        NuVecNorm(&normal, &normal);
        first_speed =
            NuFsqrt(first->velocity.x * first->velocity.x + first->velocity.y * first->velocity.y + first->velocity.z * first->velocity.z);
        if (first_speed == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / first_speed;
        }
        first_component.x = first->velocity.x * value;
        first_component.y = first->velocity.y * value;
        first_component.z = first->velocity.z * value;
        second_speed = NuFsqrt((second->velocity.z * second->velocity.z) +
                               ((second->velocity.y * second->velocity.y) + (second->velocity.x * second->velocity.x)));
        if (second_speed == 0.0f) {
            value = 0.0f;
        } else {
            value = 1.0f / second_speed;
        }
        second_component.x = second->velocity.x * value;
        second_component.y = second->velocity.y * value;
        second_component.z = second->velocity.z * value;
        first_dot = NuVecDot(&first_component, &normal);
        second_dot = NuVecDot(&second_component, &normal);
        value = first_dot * first_speed;
        first_component.x = normal.x * value;
        first_component.y = normal.y * value;
        first_component.z = normal.z * value;
        value = second_dot * second_speed;
        second_component.x = normal.x * value;
        second_component.y = normal.y * value;
        second_component.z = normal.z * value;
        if (first->flags_1fc_bit_1 != 0 && second->flags_1fc_bit_1 == 0) {
            second->velocity.x += (first_component.x - second_component.x) * first_weight * 2.0f;
            second->velocity.y += (first_component.y - second_component.y) * first_weight * 2.0f;
            second->velocity.z += (first_component.z - second_component.z) * first_weight * 2.0f;
        } else if (first->flags_1fc_bit_1 == 0 && second->flags_1fc_bit_1 != 0) {
            first->velocity.x += (second_component.x - first_component.x) * second_weight * 2.0f;
            first->velocity.y += (second_component.y - first_component.y) * second_weight * 2.0f;
            first->velocity.z += (second_component.z - first_component.z) * second_weight * 2.0f;
        } else {
            first->velocity.x += (second_component.x - first_component.x) * second_weight;
            first->velocity.y += (second_component.y - first_component.y) * second_weight;
            first->velocity.z += (second_component.z - first_component.z) * second_weight;
            second->velocity.x += (first_component.x - second_component.x) * first_weight;
            second->velocity.y += (first_component.y - second_component.y) * first_weight;
            second->velocity.z += (first_component.z - second_component.z) * first_weight;
        }
        return 2;
    }
    if ((first->flags_1f8 & 0x80) != 0) {
        return 1;
    }
    if ((second->flags_1f8 & 0x80) != 0) {
        return 1;
    }
    average.x = 0.5f * (first->velocity.x + second->velocity.x);
    average.y = 0.5f * (first->velocity.y + second->velocity.y);
    average.z = 0.5f * (first->velocity.z + second->velocity.z);
    if (first_position->x != second_position->x || first_position->y != second_position->y || first_position->z != second_position->z) {
        NuVecSub(&normal, second_position, first_position);
        NuVecNorm(&normal, &normal);
        value = NuFsqrt(average.x * average.x + average.y * average.y + average.z * average.z);
        if (value < MINFORCEAPART) {
            value = MINFORCEAPART;
        } else if (value > MAXFORCEAPART) {
            value = MAXFORCEAPART;
        }
        force = 3.0f;
        value = value * (3.0 / 2.1f);
        NuVecScale(&normal, &normal, value);
        if (first->flags_1fc_bit_1 != 0 && second->flags_1fc_bit_1 == 0) {
            NuVecAdd(&second->velocity, &average, &normal);
            NuVecAdd(&second->velocity, &average, &normal);
        } else if (first->flags_1fc_bit_1 == 0 && second->flags_1fc_bit_1 != 0) {
            NuVecSub(&first->velocity, &average, &normal);
            NuVecSub(&first->velocity, &average, &normal);
        } else {
            NuVecSub(&first->velocity, &average, &normal);
            NuVecAdd(&second->velocity, &average, &normal);
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x0058db50
i32 FindGameDebris(APIDEBRISSYS *system, char *name) {
    i32 index;
    for (index = system->named_count; index < system->capacity; ++index) {
        if (NuStrICmp(name, system->entries[index].name) == 0) {
            return index;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x0058dba0
APIDEBRISSYS *InitGameDebris(VARIPTR *cursor, VARIPTR *end, i32 count, i32 named_count, char **names, i32 page) {
    APIDEBRISSYS *system;
    i32 i;
    i32 j;
    system = (APIDEBRISSYS *)((cursor->addr + 15) & ~15u);
    cursor->addr = ((cursor->addr + 15) & ~15u) + sizeof(*system);
    if (system != NULL) {
        memset(system, 0, sizeof(*system));
        system->capacity = count;
        system->named_count = named_count;
        system->entries = (GAMEDEBRISENTRY *)((cursor->addr + 15) & ~15u);
        cursor->addr = ((cursor->addr + 15) & ~15u) + count * sizeof(*system->entries);
        if (system->entries != NULL) {
            memset(system->entries, -1, count * sizeof(*system->entries));
            for (i = 0; i < system->named_count; ++i) {
                NuStrCpy(system->entries[i].name, names[i]);
                system->entries[i].effect = -1;
                system->entries[i].effect = LookupDebrisEffectPage(system->entries[i].name, page);
            }
            for (j = 1; i < system->capacity && j < debinf_count; ++j) {
                system->entries[i].effect = -1;
                if (debtab[j] != NULL) {
                    NuStrCpy(system->entries[i].name, debtab[j]->name);
                    system->entries[i].effect = LookupDebrisEffectPageOnly(system->entries[i].name, page);
                    ++i;
                }
            }
            for (; i < system->capacity; ++i) {
                system->entries[i].effect = -1;
            }
            return system;
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0058dd00
i32 AddGameDebris(APIDEBRISSYS *system, i32 type, NUVEC *position) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1) {
        i32 handle = -1;
        AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, position, 1);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0058dd50
i32 AddGameDebrisMomentum(APIDEBRISSYS *system, i32 type, NUVEC *position, NUVEC *emitter_momentum, NUVEC *particle_momentum) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1) {
        i32 handle = -1;
        AddFiniteShotDebrisEffect2(&handle, system->entries[type].effect, position, emitter_momentum, particle_momentum, 1);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0058ddb0
i32 AddGameDebrisXYZ(APIDEBRISSYS *system, i32 type, f32 x, f32 y, f32 z) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1) {
        i32 handle = -1;
        NUVEC position = {x, y, z};
        AddFiniteShotDebrisEffect(&handle, system->entries[type].effect, &position, 1);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0058de20
i32 AddGameDebrisRot(APIDEBRISSYS *system, i32 type, NUVEC *position, i32 count, u16 z_rotation, u16 y_rotation) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1 && count > 0) {
        AddVariableShotDebrisEffect(system->entries[type].effect, position, count, z_rotation, y_rotation);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0058de70
i32 AddGameDebrisMtx(APIDEBRISSYS *system, i32 type, NUVEC *position, i32 count, NUMTX *matrix) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1 && count > 0) {
        NUMTX orientation;
        NuMtxSetRotationX(&orientation, 0x4000);
        NuMtxMulR(&orientation, &orientation, matrix);
        AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position, &APIObjectZeroMomentumPC, count, &orientation,
                                        &NuMtxSetIdentityTemplate);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0058df00
i32 AddGameDebrisMom(APIDEBRISSYS *system, i32 type, NUVEC *position, i32 count, NUVEC *momentum) {
    if (type >= 0 && type < system->capacity && system->entries[type].effect != -1 && count > 0) {
        NUVEC zero = {0.0f, 0.0f, 0.0f};
        if (momentum == NULL) {
            momentum = &zero;
        }
        AddVariableShotDebrisEffectMtx3(system->entries[type].effect, position, momentum, count, NULL, NULL);
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0058df70
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, NUVEC *)) {
    APIObjPlaySfxByIdFn = play_sfx;
}

// GLOBAL: LEGOINDY 0x00932b80
static char RedirectAnimDir[64] = "chars\\commonanims\\";

// FUNCTION: LEGOINDY 0x0058ed80
void APIObjectRegisterAnimRedirect(i32 (*callback)(char *, void *, CHARACTERANIM_CONFIG *, char *), void *list, char *directory) {
    i32 length = NuStrLen(directory);
    RedirectAnimFn = callback;
    RedirectAnimList = list;
    if (length < 64) {
        NuStrCpy(RedirectAnimDir, directory);
        if (directory[length - 1] != '\\') {
            NuStrCat(RedirectAnimDir, "\\");
        }
    }
}

// FUNCTION: LEGOINDY 0x0058ffc0
i32 PCBuildModelLayerList(CHARACTER_MODEL_LAYERS *model, i16 *indices, u32 mask) {
    i32 count;
    u32 bit;
    i32 index;
    if (model == NULL) {
        return 0;
    }
    count = 0;
    bit = 1;
    for (index = 0; index < 32 && model->hierarchy->render_count > index; ++index, bit <<= 1) {
        if ((mask & bit) != 0) {
            *indices++ = (i16)index;
            ++count;
        }
    }
    return count;
}

// FUNCTION: LEGOINDY 0x005900c0
void EvalModelAnim(CHARACTER_MODEL_LAYERS *model, ANIMPACKET *packet, NUMTX *world_matrix, NUMTX *joint_matrices,
                   DWA_WEIGHT_BLOCK ***dwa_output, NUVEC *locator_positions, NUMTX *locator_matrices, u32 layer_mask) {
    i16 render_indices[32];
    i32 render_count = MakeLayerList(model, render_indices, layer_mask);
    if (render_count < 1) {
        return;
    }
    if (dwa_output != NULL) {
        if (packet->blending != 0 && packet->blend_source_animation >= 0 &&
            packet->blend_source_animation < apicharsys->model_id_capacity && model->model_data_c[packet->blend_source_animation] != NULL &&
            packet->blend_target_animation >= 0 && packet->blend_target_animation < apicharsys->model_id_capacity &&
            model->model_data_c[packet->blend_target_animation] != NULL) {
            f32 fraction = packet->blend_elapsed / packet->blend_duration;
            *dwa_output = NuHGobjEvalDwaBlend2(render_count, render_indices, model->model_data_c[packet->blend_source_animation],
                                               packet->blend_source_time, model->model_data_c[packet->blend_target_animation],
                                               packet->blend_target_time, fraction);
        } else if (packet->blending != 0 && packet->blend_target_animation >= 0 &&
                   packet->blend_target_animation < apicharsys->model_id_capacity &&
                   model->model_data_c[packet->blend_target_animation] != NULL) {
            *dwa_output = NuHGobjEvalDwa2(render_count, render_indices, model->model_data_c[packet->blend_target_animation],
                                          packet->blend_target_time);
        } else if (packet->blending != 0 && packet->blend_source_animation >= 0 &&
                   packet->blend_source_animation < apicharsys->model_id_capacity &&
                   model->model_data_c[packet->blend_source_animation] != NULL) {
            *dwa_output = NuHGobjEvalDwa2(render_count, render_indices, model->model_data_c[packet->blend_source_animation],
                                          packet->blend_source_time);
        } else if (packet->blending == 0 && packet->animation_index >= 0 && packet->animation_index < apicharsys->model_id_capacity &&
                   model->model_data_c[packet->animation_index] != NULL) {
            *dwa_output = NuHGobjEvalDwa2(render_count, render_indices, model->model_data_c[packet->animation_index], packet->current_time);
        } else {
            *dwa_output = NULL;
        }
    }
    if (packet->blending != 0 && packet->blend_source_animation >= 0 && packet->blend_source_animation < apicharsys->model_id_capacity &&
        model->model_data_b[packet->blend_source_animation] != NULL && packet->blend_target_animation >= 0 &&
        packet->blend_target_animation < apicharsys->model_id_capacity && model->model_data_b[packet->blend_target_animation] != NULL) {
        f32 fraction = packet->blend_elapsed / packet->blend_duration;
        NuHGobjEvalAnimBlend2(model->hierarchy, model->model_data_b[packet->blend_source_animation], packet->blend_source_time,
                              model->model_data_b[packet->blend_target_animation], packet->blend_target_time, fraction, 0, NULL,
                              joint_matrices);
    } else if (packet->blending != 0 && packet->blend_target_animation >= 0 &&
               packet->blend_target_animation < apicharsys->model_id_capacity &&
               model->model_data_b[packet->blend_target_animation] != NULL) {
        NuHGobjEvalAnim2(model->hierarchy, model->model_data_b[packet->blend_target_animation], packet->blend_target_time, 0, NULL,
                         joint_matrices);
    } else if (packet->blending != 0 && packet->blend_source_animation >= 0 &&
               packet->blend_source_animation < apicharsys->model_id_capacity &&
               model->model_data_b[packet->blend_source_animation] != NULL) {
        NuHGobjEvalAnim2(model->hierarchy, model->model_data_b[packet->blend_source_animation], packet->blend_source_time, 0, NULL,
                         joint_matrices);
    } else if (packet->blending == 0 && packet->animation_index >= 0 && packet->animation_index < apicharsys->model_id_capacity &&
               model->model_data_b[packet->animation_index] != NULL) {
        NuHGobjEvalAnim2(model->hierarchy, model->model_data_b[packet->animation_index], packet->current_time, 0, NULL, joint_matrices);
    } else {
        NuHGobjEval(model->hierarchy, 0, NULL, joint_matrices);
    }
    PCStoreModelLocatorCoordinates(model, world_matrix, joint_matrices, locator_positions, locator_matrices);
}

// FUNCTION: LEGOINDY 0x00590420
f32 BlendTimeBetweenAnims(CHARACTER_MODEL_LAYERS *model, i32 source_animation, i32 target_animation) {
    f32 time;
    if (model->animation_configs[source_animation] == NULL) {
        return 0.0f;
    }
    if (model->animation_configs[target_animation] == NULL) {
        return 0.0f;
    }
    time = model->animation_configs[target_animation]->blend_in_time;
    if (model->animation_configs[source_animation]->blend_out_time < time) {
        time = model->animation_configs[source_animation]->blend_out_time;
    }
    return time;
}

// FUNCTION: LEGOINDY 0x00590480
void ResetAnimPacket(ANIMPACKET *packet, i32 animation) {
    if (packet == NULL) {
        return;
    }
    packet->previous_time = 1.0f;
    packet->requested_animation = animation;
    packet->blend_target_time = 1.0f;
    packet->previous_animation = animation;
    packet->current_time = 1.0f;
    packet->animation_index = animation;
    packet->blending = 0;
    packet->flags = 4;
    packet->overlay_animation = ACTION_NONE;
    packet->reversed_3e = 0;
    packet->reversed_3c = 0;
    packet->reversed_3d = 0;
}

// FUNCTION: LEGOINDY 0x005904c0
void ResetMiniAnimPacket(MINIANIMPACKET *packet, i32 animation) {
    if (packet == NULL) {
        return;
    }
    packet->previous_time = 1.0f;
    packet->requested_animation = (i16)animation;
    packet->blend_target_time = 1.0f;
    packet->previous_animation = (i16)animation;
    packet->current_time = 1.0f;
    packet->animation_index = (i16)animation;
    packet->blending = 0;
    packet->flags = 4;
}

// FUNCTION: LEGOINDY 0x005904f0
void SetAnimTimeRandom(CHARACTER_MODEL_LAYERS *model, ANIMPACKET *packet) {
    f64 duration;
    if (model == NULL || packet == NULL) {
        return;
    }
    if (model->action_animations[packet->requested_animation] != NULL) {
        duration = (f64)NuAnimEndFrame(model->action_animations[packet->requested_animation]) - 1.0;
        packet->current_time = NuRandFloat() * duration + 1.0;
    }
}

// FUNCTION: LEGOINDY 0x00590540
f32 GetAnimTimeRandom(CHARACTER_MODEL_LAYERS *model, i32 animation) {
    f64 duration;
    if (model != NULL && model->action_animations[animation] != NULL) {
        duration = NuAnimEndFrame(model->action_animations[animation]) - 1.0;
        return NuRandFloat() * duration + 1.0;
    }
    return 0.0f;
}

// FUNCTION: LEGOINDY 0x00590f20
void AnimPacketMiniToFull(MINIANIMPACKET *source, ANIMPACKET *destination) {
    destination->current_time = source->current_time;
    destination->previous_time = source->previous_time;
    destination->blend_elapsed = source->blend_elapsed;
    destination->blend_duration = source->blend_duration;
    destination->blend_source_time = source->blend_source_time;
    destination->blend_target_time = source->blend_target_time;
    destination->flags = source->flags;
    destination->blending = source->blending;
    destination->blend_source_animation = source->blend_source_animation;
    destination->blend_target_animation = source->blend_target_animation;
    destination->animation_index = source->animation_index;
    destination->previous_animation = source->previous_animation;
    destination->requested_animation = source->requested_animation;
    destination->reversed_3c = 0;
    destination->reversed_3d = 0;
    destination->reversed_3e = 0;
    destination->overlay_animation = ACTION_NONE;
}

// FUNCTION: LEGOINDY 0x00590fa0
void AnimPacketFullToMini(ANIMPACKET *source, MINIANIMPACKET *destination) {
    destination->current_time = source->current_time;
    destination->previous_time = source->previous_time;
    destination->blend_elapsed = source->blend_elapsed;
    destination->blend_duration = source->blend_duration;
    destination->blend_source_time = source->blend_source_time;
    destination->blend_target_time = source->blend_target_time;
    destination->flags = source->flags;
    destination->blending = source->blending;
    destination->blend_source_animation = source->blend_source_animation;
    destination->blend_target_animation = source->blend_target_animation;
    destination->animation_index = source->animation_index;
    destination->previous_animation = source->previous_animation;
    destination->requested_animation = source->requested_animation;
}

// FUNCTION: LEGOINDY 0x00591010
void UpdateMiniAnimPacket(CHARACTER_MODEL_LAYERS *model, MINIANIMPACKET *mini, f32 frame_step, f32 movement_speed, f32 blend_step) {
    union {
        ANIMPACKET packet;
        u32 words[18];
    } full;

    AnimPacketMiniToFull(mini, &full.packet);
    UpdateAnimPacket(model, &full.packet, frame_step, movement_speed, blend_step, 0.0f);
    AnimPacketFullToMini(&full.packet, mini);
}

// FUNCTION: LEGOINDY 0x00591070
i32 AnimBlendingFromTo(CHARACTER_MODEL_LAYERS *model, ANIMPACKET *packet, i32 source_animation, i32 target_animation) {
    if (packet->blending != 0 && source_animation != -1 && packet->blend_source_animation == source_animation && target_animation != -1 &&
        packet->blend_target_animation == target_animation) {
        if (model != NULL && (model->model_data_b[source_animation] == NULL || model->model_data_b[target_animation] == NULL)) {
            return 0;
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005910c0
f32 *AnimPlaying(ANIMPACKET *packet, i32 animation, i32 target, i32 source) {
    if (animation == -1) {
        return NULL;
    }
    if (packet->blending != 0) {
        if (target != 0 && packet->blend_target_animation == animation) {
            return &packet->blend_target_time;
        }
        if (source != 0 && packet->blend_source_animation == animation) {
            return &packet->blend_source_time;
        }
    } else if (packet->animation_index == animation) {
        return &packet->current_time;
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00591180
i32 CurrentAnim(ANIMPACKET *packet) {
    if (packet->blending != 0) {
        return packet->blend_target_animation;
    }
    return packet->animation_index;
}

// GLOBAL: LEGOINDY 0x02a14a00
NUMTL *APITrans_Mtl[2] = {0};

// FUNCTION: LEGOINDY 0x00591410
void APITransparentInit(void) {
    APITrans_Mtl[0] = NuMtlCreate3D(1);
    APITrans_Mtl[0]->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    APITrans_Mtl[0]->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    APITrans_Mtl[0]->diffuse_r = 0.0f;
    APITrans_Mtl[0]->diffuse_g = 0.0f;
    APITrans_Mtl[0]->diffuse_b = 0.0f;
    APITrans_Mtl[0]->opacity = 1.0f;
    APITrans_Mtl[0]->attribs.alpha_mode = NUMTL_ALPHA_ADDITIVE;
    APITrans_Mtl[0]->attribs.z_mode = NUMTL_ZMODE_NORMAL;
    APITrans_Mtl[0]->attribs.alpha_ref = 0;
    APITrans_Mtl[0]->sort_priority = 0;
    NuMtlUpdate(APITrans_Mtl[0]);

    APITrans_Mtl[1] = NuMtlCreate3D(1);
    APITrans_Mtl[1]->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    APITrans_Mtl[1]->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    APITrans_Mtl[1]->diffuse_r = 0.0f;
    APITrans_Mtl[1]->diffuse_g = 0.0f;
    APITrans_Mtl[1]->diffuse_b = 0.0f;
    APITrans_Mtl[1]->opacity = 1.0f;
    APITrans_Mtl[1]->attribs.alpha_mode = NUMTL_ALPHA_ADDITIVE;
    APITrans_Mtl[1]->attribs.z_mode = NUMTL_ZMODE_READ_ONLY;
    APITrans_Mtl[1]->attribs.alpha_ref = 0;
    APITrans_Mtl[1]->sort_priority = 0;
    NuMtlUpdate(APITrans_Mtl[1]);
}

// FUNCTION: LEGOINDY 0x00591560
void APITransparentCharDraw(NUHGOBJ_EVAL *hierarchy, NUMTX *world, i32 render_count, i16 *indices, NUMTX *joints,
                            DWA_WEIGHT_BLOCK **weights, i32 render_flags) {
    i32 i;
    i32 six;
    i32 zero;
    NUHGOBJ_EVAL *object;
    i32 old;

    six = 0;
    zero = 0;
    if (notransparentchardraw == 1 || APITrans_Mtl[0] == NULL) {
        return;
    }
    if (render_count > 1) {
        for (i = 0; i < render_count; ++i) {
            if (indices[i] == 6) {
                indices[i] = indices[render_count - 1];
                six = render_count - 1;
                --render_count;
            }
            if (indices[i] == 0) {
                indices[i] = indices[render_count - 1];
                zero = render_count - 1;
                --render_count;
            }
        }
    }
    PCSpecialForcedMaterial = APITrans_Mtl[0];
    NuSpecialForceMaterials(2, APITrans_Mtl);
    object = hierarchy;
    old = object->suppress_shadow_points;
    object->suppress_shadow_points = 1;
    NuSpecialConstAlpha(1, 0.0f);
    NuHGobjRndrMtxDwa(hierarchy, world, render_count, indices, joints, weights, render_flags);
    NuSpecialConstAlpha(0, 0.0f);
    NuSpecialForceMaterials(0, NULL);
    PCSpecialForcedMaterial = NULL;
    object->suppress_shadow_points = old;
    if (six != 0) {
        indices[six] = 6;
    }
    if (zero != 0) {
        indices[zero] = 0;
    }
}

// FUNCTION: LEGOINDY 0x005920c0
i32 InModelList(APICHARACTERMODELLIST *list, i32 id, i32 *out_index) {
    if (list != NULL) {
        i32 i = 0;
        for (; list->model_id != -1; ++list, ++i) {
            if (list->model_id == id) {
                if (out_index != NULL) {
                    *out_index = i;
                }
                return 1;
            }
        }
    }
    if (out_index != NULL) {
        *out_index = -1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00592120
void SetActionInfo(API_ACTION_INFO *info, API_EXTRA_ACTION *extra) {
    APIActionInfo = info;
    APIExtraActionData = extra;
}

// FUNCTION: LEGOINDY 0x00592140
u32 ActionInfoFlags(i32 action) {
    return APIActionInfo != NULL ? APIActionInfo[action].flags : 0;
}

// FUNCTION: LEGOINDY 0x00592160
const char *ActionInfoName(i32 action) {
    return APIActionInfo != NULL ? APIActionInfo[action].name : "?";
}

// FUNCTION: LEGOINDY 0x00592180
i32 ActionFromName(const char *name) {
    i32 action;
    API_EXTRA_ACTION *extra;

    if (apicharsys == NULL) {
        return -1;
    }
    if (APIActionInfo != NULL) {
        for (action = 0; action < apicharsys->model_id_capacity; ++action) {
            if (NuStrICmp(APIActionInfo[action].name, name) == 0) {
                return action;
            }
        }
    }
    if (APIExtraActionData != NULL) {
        for (extra = APIExtraActionData; extra->name != NULL; ++extra) {
            if (NuStrICmp(extra->name, name) == 0) {
                return extra->action;
            }
        }
    }
    return -1;
}
