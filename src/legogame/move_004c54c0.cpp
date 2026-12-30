// legogame/move_004c54c0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/actions/character/tagging.h"
#include "legoapi/actions/combat/fighting.h"
#include "legoapi/actions/combat/hits.h"
#include "legoapi/actions/movement/climbing.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizbuildit.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/gizmos/door/zipups.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/object/gizpanel.h"
#include "legoapi/gizmos/object/hatmachine.h"
#include "legoapi/gizmos/object/lever.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/transport/ledge.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/gizmos/transport/tubes.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/bolt.h"
#include "legoapi/items/collect/bolts.h"
#include "legoapi/items/collect/thermaldetonators.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/fx/explosions.h"
#include "legoapi/items/objects/cable.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/items/objects/objectsall.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/hint.h"
#include "legoapi/menus/screens/arcade.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/props/objects/tightrope.h"
#include "legoapi/props/objects/zipup.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/rtl.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeI.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeIV.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/episodeVI.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/startup.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nulgtlaser.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include <stdlib.h>
#include "legoapi/actions/character/snake.h"
#include "legoapi/actions/combat/whip.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/items/collect/detonator.h"
#include "legoapi/actions/character/transform.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i16 id_GONKDROID = -1;
f32 rocket_speed = 1.2f;

// write it here

struct Unk4c1900Cfg {
    char pad0[0x68];
    i32 f68;
    i32 f6c;
    i32 f70;
};

struct Unk4c1900A {
    char pad0[0xc];
    Unk4c1900Cfg *c;
};

struct Unk4bfdf0 {
    char pad0[0x50];
    Unk4c1900A *a;
    char pad1[0x80 - 0x54];
    char f80[0x1dc - 0x80];
    f32 f1dc;
    f32 f1e0;
    char pad2[0x24c - 0x1e4];
    u8 f24c;
    i32 run();
};

extern "C" void FUN_005dbd90(void *, void *, f32, i32, f32);

void EndForce(GAMEOBJECT *object, i32 mode) {
    if (object != NULL && !(object->flags_1f8 & 0x40000)) {
        object->player.flags_e20 &= ~0x80000;
        object->player.glow_object = NULL;
        object->player.glow_pending = NULL;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
    }
    GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
}

void ForceLightning_Origin(GAMEOBJECT *object, NUVEC *primary, NUVEC *secondary) {
    i32 joint;
    *primary = object->collision_position;
    if (secondary != NULL) {
        secondary->y = 1000000000.0f;
    }
    if (object->origin_joint_ready == 0) {
        return;
    }
    joint = object->character_data->game_character->hand_locators[0];
    if (joint == -1 || object->character_model->points_of_interest[joint] == NULL) {
        return;
    }
    *primary = *&object->player.locator_matrices[joint].translation;
    if (secondary == NULL || (object->player.weapon_scale != 0.0f && object->player.weapon_draw_state != 2)) {
        return;
    }
    joint = object->character_data->game_character->hand_locators[1];
    if (joint != -1 && object->character_model->points_of_interest[joint] != NULL) {
        *secondary = *&object->player.locator_matrices[joint].translation;
    }
}

void ReleaseForce(GAMEOBJECT *object, i32 mode) {
    switch (object->player.character_context) {
        case CHARACTER_CONTEXT_FORCE_PUSH: {
            GAMEOBJECT *target = object->player.force_target;
            if (target != NULL) {
                if (target->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED) {
                    target->player.character_context = CHARACTER_CONTEXT_NONE;
                    target->player.force_target = NULL;
                }
                object->player.force_target = NULL;
            }
            EndForce(object, mode);
            break;
        }
        case CHARACTER_CONTEXT_FORCE_DEFLECT:
            if (object->player.force_part != NULL) {
                u8 mask = (u8)(1 << object->player_slot);
                object->player.force_part->player_mask = (i8)((u8)object->player.force_part->player_mask & ~mask);
                if (object->player.force_part->player_mask == 0) {
                    object->player.force_part->player_mask = -1;
                }
                object->player.force_part->gravity = GameDeflectPartGravity;
                object->player.force_part = NULL;
            }
            object->player.character_context = CHARACTER_CONTEXT_NONE;
            EndForce(object, mode);
            break;
        case CHARACTER_CONTEXT_FORCE:
            if (object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) {
                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
            }
            EndForce(object, mode);
            break;
    }
}

static i32 ForcePushEligible(GAMEOBJECT *candidate, GAMEOBJECT *object, GAMEOBJECT *source) {
    PLAYERCHARACTERCONFIG *character;
    if ((candidate->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || (candidate->flags_1fc_word & APIOBJECT_FLAG_CHARACTER) == 0 ||
        candidate->dead != 0 || candidate == object || candidate == source || candidate->player_index != -1 ||
        (candidate->portal_flags & APIOBJECT_BOSS) != 0 || CannotKill(candidate) != 0 ||
        (candidate->character_data->model_flags & (CHARACTER_MODEL_DROID | CHARACTER_MODEL_VEHICLE | CHARACTER_MODEL_MINIKIT)) != 0x10) {
        return 0;
    }
    character = candidate->character_data->game_character;
    if ((character->flags_090 & CHARACTER_RUNTIME_CAN_TAKE_OVER) != 0) {
        return 0;
    }
    return ((character->flags_094 >> 11) & 1) == 0;
}

i32 ForcePushed_SuperPush_Occurring(GAMEOBJECT *first, GAMEOBJECT *second) {
    GAMEOBJECT *source;
    if (first->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED) {
        if (first->player.action_movement_state == 0) {
            source = first->player.force_target;
            if (source != NULL && source->player.character_context == CHARACTER_CONTEXT_FORCE_PUSH &&
                (source->player.flags_e20 & (APIOBJECT_FORCE_LIGHTNING | APIOBJECT_FORCE_TAKE_OVER)) == 0 &&
                (source->player.flags_e20 & APIOBJECT_FORCE_CHOKE) == 0 && second->id != id_GONKDROID &&
                ForcePushEligible(second, first, source) != 0) {
                return 1;
            }
        }
    } else if (second->player.character_context == CHARACTER_CONTEXT_FORCE_PUSHED && second->player.action_movement_state == 0) {
        source = second->player.force_target;
        if (source != NULL && source->player.character_context == CHARACTER_CONTEXT_FORCE_PUSH &&
            (source->player.flags_e20 & (APIOBJECT_FORCE_LIGHTNING | APIOBJECT_FORCE_TAKE_OVER)) == 0 &&
            (source->player.flags_e20 & APIOBJECT_FORCE_CHOKE) == 0 && first->id != id_GONKDROID &&
            ForcePushEligible(first, second, source) != 0) {
            return 1;
        }
    }
    return 0;
}

static GAMEOBJECT *ForceBackObj = 0;
static NUVEC *ForceBackPos = 0;
static f32 ForceBackRadius = 0;
static f32 ForceBackRadius2 = 0;
static i32 ForceBackType = 0;

void ResetForceBack() {
    ForceBackObj = NULL;
    ForceBackPos = NULL;
}

void SetForceBack(GAMEOBJECT *object, NUVEC *position, f32 radius, i32 type) {
    ForceBackObj = object;
    ForceBackPos = object != NULL ? &object->collision_position : position;
    ForceBackRadius = radius;
    ForceBackRadius2 = radius * radius;
    ForceBackType = type;
}

void DrawForceBackEffect(nuhspecial_s *special) {
    if (special == NULL || !NuSpecialExistsFn(special)) {
        return;
    }
    if (ForceBackObj != NULL && ForceBackType != 3) {
        NUMTX matrix;
        NUVEC position;
        NUVEC scale;
        NuSpecialSetVisibility(special, 1);
        matrix = *NuSpecialGetDrawMtx(special);
        position.x = ForceBackObj->lower_position.x;
        position.y = 0.005f + ForceBackObj->floor_height;
        position.z = ForceBackObj->lower_position.z;
        scale.x = scale.y = scale.z = ForceBackRadius;
        NuMtxSetTranslation(&matrix, &position);
        NuMtxPreScale(&matrix, &scale);
        NuSpecialSetDrawMtx(special, &matrix);
        NuSpecialUpdate(special);
    } else {
        NuSpecialSetVisibility(special, 0);
    }
}

static f32 rocket_lock_distance = 1.0f;

extern "C" void fun_004a5690(void) {
}

void BobaRocket_Move(PART *part, f32 elapsed) {
    NUVEC delta;
    NUVEC next;
    NUVEC scale;
    GAMEOBJECT *recipient = part->recipient;
    if ((part->active & 0x80) != 0) {
        i32 yaw;
        i32 pitch;
        f32 delta_x;
        NuVecSub(&delta, &part->guided_target, &part->position);
        delta_x = delta.x;
        yaw = NuAtan2D(delta_x, delta.z);
        NuVecRotateY(&delta, &delta, -yaw);
        pitch = -NuAtan2D(delta.y, delta.z);
        part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 8.0f);
        part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 8.0f);
        part->spin_rates[3] = (i32)SeekValF((f32)part->spin_rates[3], 0.0f, 1.0f);
    } else {
        if (recipient != NULL) {
            f32 horizontal_squared;
            i32 yaw;
            i32 pitch;
            NuVecSub(&delta, &recipient->collision_position, &part->position);
            horizontal_squared = delta.x * delta.x + delta.z * delta.z;
            yaw = NuAtan2D(delta.x, delta.z);
            NuVecRotateY(&delta, &delta, -yaw);
            delta.y = (f32)((f64)recipient->collision_position.y + 0.5 - (f64)part->position.y);
            pitch = -NuAtan2D(delta.y, delta.z);
            part->rotation_x = SeekRot(part->rotation_x, (u16)pitch, 1.0f);
            part->rotation_y = SeekRot(part->rotation_y, (u16)yaw, 4.0f);
            if (horizontal_squared < rocket_lock_distance * rocket_lock_distance) {
                part->active |= 0x80;
                NuVecSub(&delta, &recipient->collision_position, &part->position);
                NuVecScale(&delta, &delta, 5.0f);
                NuVecAdd(&part->guided_target, &part->position, &delta);
                part->recipient = NULL;
                horizontal_squared += delta.y * delta.y;
                horizontal_squared = NuFsqrt(horizontal_squared);
                part->time_remaining = horizontal_squared / rocket_speed;
            }
        }
        part->spin_rates[3] = 60000;
    }
    part->rotation_z += (i32)((f32)part->spin_rates[3] * FRAMETIME);
    part->velocity.x = 0.0f;
    part->velocity.y = 0.0f;
    part->velocity.z = rocket_speed;
    NuVecRotateX(&part->velocity, &part->velocity, part->rotation_x);
    NuVecRotateY(&part->velocity, &part->velocity, part->rotation_y);
    next.x = part->velocity.x * elapsed + part->position.x;
    next.y = part->velocity.y * elapsed + part->position.y + part->gravity * elapsed;
    next.z = part->velocity.z * elapsed + part->position.z;
    NuMtxSetRotationX(&part->transform, NuAngAdd(part->rotation_x, 0x4000));
    NuMtxRotateY(&part->transform, part->rotation_y);
    NuMtxPreRotateY(&part->transform, part->rotation_z);
    NuMtxTranslate(&part->transform, &next);
    if (part->scale_time < (f64)0.2f) {
        scale.x = scale.y = scale.z = (f32)((f64)part->scale_time / (f64)0.2f);
        NuMtxPreScale(&part->transform, &scale);
    }
    if ((part->active & 0x80) != 0) {
        i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
        delta.x = -part->velocity.x;
        delta.y = -part->velocity.y;
        delta.z = -part->velocity.z;
        AddGameDebrisMom(WORLD->game_debris_sys, 11, &next, count, &delta);
    }
}

struct GameObject_s {
    u8 pad0[0x5c - 0x0];
    nuvec_s position; // 0x5c
    u8 pad68[0x1fc - 0x68];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x24c - 0x200];
    char b24c; // 0x24c
    u8 pad24d[0x15b0 - 0x24d];
};

// PART view for BobaRocket_Move (LB1 PART is 0x250 bytes, saga-pc's 0x220:
// fields from rotation_x on sit 4 bytes later).
struct MovePart {
    nuvec_s mtx_rows[3]; // 0x00
    nuvec_s pad_rows;    // 0x24..0x30
    nuvec_s position;    // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0xbc - 0x8c];
    nuvec_s guided_target; // 0xbc
    char padc8[0xd4 - 0xc8];
    GameObject_s *owner;     // 0xd4
    GameObject_s *recipient; // 0xd8
    char padd8[0xe8 - 0xdc];
    f32 gravity; // 0xe8
    char padec[0xfc - 0xec];
    f32 scale_time;     // 0xfc
    f32 time_remaining; // 0x100
    char pad104[0x134 - 0x104];
    i32 spin_rate; // 0x134 (saga spin_rates[3])
    char pad138[0x13c - 0x138];
    u16 rotation_x; // 0x13c
    u16 rotation_y; // 0x13e
    u16 rotation_z; // 0x140
    char pad142[0x148 - 0x142];
    u32 active; // 0x148
};

// from lb1 legogame/move_unk.cpp
void BobaRocket_Kill(MovePart *part) {
    EXPLOSION *explosion = Detonate(&part->position, 0x0, 0.75f);
    GameObject_s *owner;
    if (explosion == 0 || Arcade == 0) {
        return;
    }
    owner = part->owner;
    if (owner != 0 && (owner == (GameObject_s *)Player[0] || owner == (GameObject_s *)Player[1]) && (owner->flags1fc & 1) != 0 &&
        (owner->flags1fc & 0x1000) != 0 && (owner->b24c == 0 || owner->b24c == 1)) {
        explosion->flags |= 0x10000;
        explosion->owner = (gameobject_s *)owner;
    }
}

void PartRandomizeSeedsUnk(char *p);

void Unk_004c9b00(char *part) {
    *(u32 *)(part + 0x10c) = (*(u32 *)(part + 0x10c) & ~0x4000) | 0x80;
    PartRandomizeSeedsUnk(part);
}

void PartUpdate_Basketball(PART *part) {
    GIZMOBLOWUP *blowup;
    if (LevGizmo[0] == NULL) {
        return;
    }
    blowup = (GIZMOBLOWUP *)LevGizmo[0]->object;
    if ((blowup->status_flags & BLOWUP_STATUS_ACTIVE) == 0 && (blowup->status_flags & BLOWUP_STATUS_BLOWN_UP) == 0 &&
        NuVecDistSqr(&blowup->position, &part->position, NULL) < 0.1f * 0.1f) {
        GizmoActivate(WORLD->gizmo_sys, LevGizmo[0], 1, 0);
        GizmoBlowupBlowup(blowup, 1, -1, -1, NULL, 1);
    }
}

void PartImpact_Basketball(PART *part) {
    f32 volume = NuVecMag(&part->velocity);
    if (volume >= 2.5f) {
        volume = 1.0f;
    } else if (volume >= (f64)0.1f) {
        volume = (f32)(((f64)volume - (f64)0.1f) / (f64)2.4f);
    } else {
        return;
    }
    if (volume > 0.0f) {
        PlaySfxAndSetVolume("BBounce", &part->position, volume);
    }
}

i32 SetObjTarget(GAMEOBJECT *object, GAMEOBJECT *target) {
    object->player.attack_target_position = target->collision_position;
    if ((object->character_data->model_flags & CHARACTER_MODEL_VEHICLE) == 0 && (object->flags_1f8 & APIOBJECT_SIDE_BADDIE) != 0) {
        object->player.attack_target_position.y += Bolt_ObjTargetPosYAdjust(target);
    }
    object->player.attack_target_velocity = v000;
    object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
    object->player.collision_target = VehicleArea != 0 ? NULL : target;
    return 1;
}

struct Unk004cb560Src {
    char pad0[0x58];
    u32 pos[3];
};

struct Unk004cb560Obj {
    u8 pad0[0x10f0 - 0x0];
    u32 pos[3];
    u32 dir[3];
    u8 pad1108[0x1138 - 0x1108];
    Unk004cb560Src *area;
    u8 pad113c[0x1288 - 0x113c];
    u32 flags;
};

// from lb1 legogame/move_unk.cpp
i32 FUN_004cb560(Unk004cb560Obj *obj, Unk004cb560Src *src) {
    obj->pos[0] = src->pos[0];
    obj->pos[1] = src->pos[1];
    obj->pos[2] = src->pos[2];
    obj->dir[0] = ((u32 *)&v000)[0];
    obj->dir[1] = ((u32 *)&v000)[1];
    obj->dir[2] = ((u32 *)&v000)[2];
    obj->flags |= 0x800;
    obj->area = ((void *)VehicleArea) ? 0 : src;
    return 1;
}

i32 SetPartTarget(GAMEOBJECT *object, PART *target) {
    object->player.attack_target_position = target->position;
    object->player.attack_target_velocity = target->velocity;
    object->player.flags_e20 |= APIOBJECT_ATTACK_TARGET_SET;
    object->player.collision_target = VehicleArea != 0 ? NULL : (GAMEOBJECT *)target;
    return 1;
}

struct MoveUnk4cc9f0Obj {
    void Update();
};

struct MoveAnimPacket {
    i32 pad[12];
};

struct MoveCharData {
    union {
        i32 anims[1]; // 0x00, indexed by animation
        char pad0[0x14];
    };

    i32 i14; // 0x14
    char pad18[0xac - 0x18];
    i32 i0ac; // 0xac
    char pad0b0[0x104 - 0xb0];
    i32 i104; // 0x104
    char pad108[0x14c - 0x108];
    i32 i14c; // 0x14c
    i32 i150; // 0x150
    char pad154[0x164 - 0x154];
    i32 i164; // 0x164
    char pad168[0x1ac - 0x168];
    i32 i1ac; // 0x1ac
    char pad1b0[0x2d8 - 0x1b0];
    i32 i2d8; // 0x2d8
    char pad2dc[0x2e4 - 0x2dc];
    i32 i2e4; // 0x2e4
};

struct MoveModel {
    char pad0[0xc];
    MoveCharData *data; // 0xc
    char pad10[4];
    void *points_of_interest[1]; // 0x14
};

struct MoveCharConfig {
    u8 pad0[0x64 - 0x0];
    f32 hover_height;
    u8 pad68[0xf0 - 0x68];
    u32 flags_13c;
    u8 padf4[0xf8 - 0xf4];
    u32 flags_144;
    u32 flags_148;
    u8 pad100[0x172 - 0x100];
    i8 aim_locator;
    u8 pad173[0x194 - 0x173];
    i8 rocket_locator;
    u8 pad195[0x196 - 0x195];
};

struct MoveCharacter {
    char pad0[4];
    u32 model_flags; // 4
    char pad8[0x24 - 8];
    MoveCharConfig *config; // 0x24
};

struct MoveGlowPart {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0xe0 - 0x3c];
    f32 glow_radius; // 0xe0
    char pade4[0x148 - 0xe4];
    u32 active; // 0x148
    char pad14c[0x150 - 0x14c];
    i32 special; // 0x150
};

// Local view of the player object: only the fields these functions use.
struct MoveGlow {
    nuvec_s glow_position; // +0xb58
    void *glow_object;     // +0xb64
    void *glow_pending;    // +0xb68
    f32 glow_alpha;        // +0xb6c
    f32 glow_target;       // +0xb70
    f32 glow_recovery;     // +0xb74
    f32 glow_radius;       // +0xb78
    f32 glow_hold;         // +0xb7c
    i16 glow_model;        // +0xb80
    u8 glow_kind;          // +0xb82
    u8 glow_pending_kind;  // +0xb83
};

struct MovePad {
    nupad_s *bound_pad; // 0x00
    char pad4[8 - 4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    char pad2c[0x5a - 0x2c];

    union {
        u8 runtime_flags; // 0x5a

        struct {
            u8 low_flags : 4;
            u8 forced_flag : 1;
        } bits;

        struct {
            u16 low_flags : 4;
            u16 forced_flag : 1;
        } wbits;
    };
};

struct MoveThrowAnimSet {
    char pad0[8];
    u8 object_count; // 8
    char pad9[0x24 - 9];
    void *objects; // 0x24 (entries hold the special handle at +4)
};
struct MoveObj;

struct MoveThrowForce {
    char pad0[0x28];
    MoveThrowAnimSet *anim_set; // 0x28
    char pad2c[0x38 - 0x2c];
    MoveObj *using_object; // 0x38
    char pad3c[0x74 - 0x3c];
    u8 config_flags; // 0x74
};

struct MoveObj {
    u8 pad0[0x8 - 0x0];
    MoveAnimPacket anim_packet;
    u8 anim_flags;
    u8 blending;
    u8 pad3a[0x3e - 0x3a];
    u16 animation_index;
    u8 pad40[0x42 - 0x40];
    i16 requested_animation;
    u8 pad44[0x50 - 0x44];
    MoveModel *model;
    MoveCharacter *character_data;
    u16 facing_angle;
    u16 move_angle;
    nuvec_s position;
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    u8 pad8c[0x17c - 0x8c];
    f32 f17c;
    u8 pad180[0x188 - 0x180];
    f32 f188;
    u8 pad18c[0x194 - 0x18c];
    f32 upper_y;
    u8 pad198[0x1a0 - 0x198];
    f32 lower_y;
    u8 pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask;
    u64 collision_contact_mask;

    union {
        u8 flags_1f8;
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc;

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1;
            u32 mid : 4;
            u32 character : 1;
        } b1fc;
    };

    u8 pad200[0x24c - 0x200];
    i8 player_index;
    u8 ground_flags;
    u8 previous_ground_flags;
    u8 pad24f[0x254 - 0x24f];
    u8 model_draw_result;
    u8 pad255[0x257 - 0x255];
    u8 dead;
    u8 pad258[0x259 - 0x258];
    u8 object_id;
    u8 pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y;
    u8 pad8bc[0x94c - 0x8bc];
    f32 external_force_x;
    f32 external_force_y;
    f32 external_force_z;
    u8 pad958[0x97c - 0x958];
    f32 context_hover_target_y;
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_duration;
    u8 pad98c[0x994 - 0x98c];
    MoveObj *force_target;
    u8 pad998[0x9a8 - 0x998];
    MoveGlowPart *force_throw_part;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];

    union {
        u8 character_context;
        i8 context_id;
    };

    u8 pad9c6[0x9c8 - 0x9c6];
    u8 action_movement_state;
    u8 pad9c9[0x9cb - 0x9c9];
    i8 hit_variant;

    union {
        u32 context_variant_flags;

        struct {
            u32 low : 9;
            u32 b9 : 1;
        } v9e4;
    };

    u8 pad9d0[0xb40 - 0x9d0];
    MoveGlow glow;
    u8 padb6c[0x10f0 - 0xb6c];
    nuvec_s attack_target_position;
    u32 attack_target_velocity[3];
    u8 pad1108[0x1114 - 0x1108];
    MovePad *pad;
    u8 pad1118[0x1148 - 0x1118];
    MoveObj *parent_object;
    i32 parent_mode;
    u8 pad1150[0x1180 - 0x1150];
    MoveObj *force_throw_target;
    u8 pad1184[0x1188 - 0x1184];
    MoveObj *force_action_target;
    f32 ground_contact_grace_timer;
    u8 pad1190[0x1194 - 0x1190];
    f32 airborne_input_timer;
    u8 pad1198[0x11a0 - 0x1198];
    f32 communicate_blend;
    u8 pad11a4[0x11c0 - 0x11a4];
    f32 quick_shoot_timer;
    u8 pad11c4[0x11c8 - 0x11c4];
    f32 hud_icon_timer;
    u8 pad11cc[0x11f0 - 0x11cc];
    f32 nearby_floor_distance;
    u8 pad11f4[0x11fc - 0x11f4];
    f32 fall_animation_timer;
    u8 pad1200[0x1240 - 0x1200];
    f32 f127c;
    u8 pad1244[0x1272 - 0x1244];
    u16 force_heading;
    u8 pad1274[0x1288 - 0x1274];

    union {
        u32 flags_e20;

        struct {
            u32 low : 7;
            u32 choke : 1;
            u32 lightning : 1;
            u32 take_over : 1;
            u32 highlight_only : 1;
            u32 mid : 9;
            u32 glowing : 1;
        } e20;
    };

    u32 flags_e24;
    u8 pad1290[0x1297 - 0x1290];
    char rocket_shot_fired;
    u8 jump_variant_state;
    u8 pad1299[0x129f - 0x1299];
    u8 bolt_fire_phase;
    u8 pad12a0[0x1370 - 0x12a0];
    u32 portal_flags;
    u32 flags_1410;
    u32 flags_ef0;
    u8 pad137c[0x13a4 - 0x137c];
    f32 target_velocity_x;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 target_velocity_z;
    u8 pad13b0[0x13c8 - 0x13b0];
    f32 facing_x;
    u8 pad13cc[0x13d0 - 0x13cc];
    f32 facing_z;
    u8 pad13d4[0x14ac - 0x13d4];
    f32 reflection_height;
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id;
    u8 pad150e[0x151c - 0x150e];
    u8 contact_count;
    u8 pad151d[0x151e - 0x151d];
    u8 movement_mode;
    u8 reflection_enabled;
    u8 reflection_active;
    u8 pad1521[0x1522 - 0x1521];
    u8 max_hitpoints;
    i8 current_hp;
    u8 pad1524[0x1570 - 0x1524];
    MoveThrowForce *gizforce_target;
    u8 pad1574[0x157c - 0x1574];
    void *gizforce_target_object;
    u8 pad1580[0x1598 - 0x1580];
    u16 default_idle;
    u8 pad159a[0x159c - 0x159a];
};

// from lb1 legogame/move_unk.cpp
// saga-pc SetDefaultCharacterAnim
void MoveUnk4cc9f0Obj::Update() {
    MoveObj *object = (MoveObj *)this;
    object->requested_animation = 5;
    if (object->character_context == 0x2b) {
        return;
    }
    if (object->ground_flags != 0 || object->ground_contact_grace_timer > 0.0f || object->model->data->i14 == 0 ||
        (object->fall_animation_timer < (f64)0.2f && object->nearby_floor_distance != 2000000.0 && object->nearby_floor_distance < 0.25f &&
         object->velocity_y < 0.0f)) {
        if (!(object->character_data->config->hover_height > 0.0f) || object->ground_flags != 0 || object->model->data->i14 == 0) {
            object->requested_animation = object->default_idle;
        }
    }
}

f32 GameDeflectPartGravity = -2.5f;

struct GameObject_s;

struct GameObject_s;

struct GameObject_s;
