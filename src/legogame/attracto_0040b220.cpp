// legogame/attracto_0040b220.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "gameapi/edtools/edfile.h"
#include "legoapi/actions/character/suit.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/traps/attracto.h"
#include "legoapi/gizmos/traps/shards.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include <stdio.h>
#include "legoapi/items/collect/batarang.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 AttractoFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

ATTRACTO *Attracto_FindNearest(WORLDINFO *world, NUVEC *position, GAMEOBJECT *object, f32 *distance);

static SHARD_s *AttractoSelectShard(WORLDINFO *world, GAMEOBJECT *object) {
    SHARD_s *shard;
    SHARD_s *nearest;
    SHARD_s *result;
    NUVEC delta;
    NUVEC origin;
    NUVEC target;
    NUVEC ray;
    f32 best;
    i32 index;

    shard = world->shards;
    if (shard == NULL) {
        return NULL;
    }
    best = 64.0f;
    nearest = NULL;
    for (index = 0; index < world->shard_count; ++index, ++shard) {
        if (shard->active && shard->visible && shard->drawn && !shard->collecting && !shard->collected) {
            f32 dx;
            f32 dy;
            f32 distance;
            dx = AttractoFabs(shard->screen_position.x - object->player.external_force.x);
            if (dx < (f64)0.2f) {
                dy = AttractoFabs(shard->screen_position.y - object->player.external_force.y);
                if (dy < (f64)0.2f) {
                    distance = NuVecDistSqr(&shard->position, &object->collision_position, &delta);
                    if (distance < best) {
                        best = distance;
                        nearest = shard;
                    }
                }
            }
        }
    }
    result = nearest;
    if (nearest != NULL) {
        origin.x = object->collision_position.x;
        origin.y = ((f64)object->upper_position.y + (f64)object->collision_position.y) * 0.5;
        origin.z = object->collision_position.z;
        target.z = 0.0f;
        target.x = 0.0f;
        target.y = 0.05f;
        if (nearest->angle_z != 0) {
            NuVecRotateZ(&target, &target, nearest->angle_z);
        }
        if (nearest->angle_x != 0) {
            NuVecRotateX(&target, &target, nearest->angle_x);
        }
        NuVecAdd(&target, &target, &nearest->position);
        NuVecSub(&ray, &target, &origin);
        if (NewRayCastScaleYMask(&origin, &ray, 0.0f, 1.0f, 0, 0x1f) != 0) {
            result = NULL;
        }
    }
    return result;
}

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
    char pad0[0xbc];
    f32 hover_height; // 0xbc
    char padc0[0x13c - 0xc0];
    u32 flags_13c; // 0x13c
    char pad140[4];
    u32 flags_144; // 0x144
    u32 flags_148; // 0x148
    char pad14c[0x1f0 - 0x14c];
    i8 aim_locator; // 0x1f0
    char pad1f1[0x212 - 0x1f1];
    i8 rocket_locator; // 0x212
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
    char pad0[0x8];
    MoveAnimPacket anim_packet; // 0x08
    u8 anim_flags;              // 0x38
    u8 blending;                // 0x39
    char pad3a[0x3e - 0x3a];
    u16 animation_index; // 0x3e
    char pad40[0x42 - 0x40];
    i16 requested_animation; // 0x42
    char pad44[0x50 - 0x44];
    MoveModel *model;              // 0x50
    MoveCharacter *character_data; // 0x54
    u16 facing_angle;              // 0x58
    u16 move_angle;                // 0x5a
    nuvec_s position;              // 0x5c
    f32 velocity_x;                // 0x68
    f32 velocity_y;                // 0x6c
    f32 velocity_z;                // 0x70
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x194 - 0x18c];
    f32 upper_y; // 0x194
    char pad198[0x1a0 - 0x198];
    f32 lower_y; // 0x1a0
    char pad1a4[0x1e8 - 0x1a4];
    u64 collision_identity_mask; // 0x1e8
    u64 collision_contact_mask;  // 0x1f0

    union {
        u8 flags_1f8; // 0x1f8
        u32 flags_1f8_word;
    };

    union {
        u32 flags_1fc; // 0x1fc

        struct {
            u32 in_use : 1;
            u32 low : 6;
            u32 player : 1; // 0x80
            u32 mid : 4;
            u32 character : 1; // 0x1000
        } b1fc;
    };

    char pad200[0x24c - 0x200];
    i8 player_index;          // 0x24c
    u8 ground_flags;          // 0x24d
    u8 previous_ground_flags; // 0x24e
    char pad24f[0x254 - 0x24f];
    u8 model_draw_result; // 0x254
    char pad255[2];
    u8 dead; // 0x257
    char pad258[1];
    u8 object_id; // 0x259
    char pad25a[0x8b8 - 0x25a];
    f32 contact_normal_y; // 0x8b8
    char pad8bc[0x94c - 0x8bc];
    f32 external_force_x; // 0x94c
    f32 external_force_y; // 0x950
    f32 external_force_z; // 0x954
    char pad958[0x988 - 0x958];
    f32 context_hover_target_y; // 0x988
    f32 context_timer;          // 0x98c
    char pad990[0x998 - 0x990];
    f32 context_duration; // 0x998
    char pad99c[0x9a8 - 0x99c];
    MoveObj *force_target; // 0x9a8
    char pad9ac[0x9bc - 0x9ac];
    MoveGlowPart *force_throw_part; // 0x9bc
    char pad9c0[0x9d0 - 0x9c0];
    i16 context_animation; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 context_phase; // 0x9d9
    char pad9da[0x9db - 0x9da];

    union {
        u8 character_context; // 0x9db
        i8 context_id;
    };

    char pad9dc[0x9df - 0x9dc];
    u8 action_movement_state; // 0x9df
    char pad9e0[0x9e2 - 0x9e0];
    i8 hit_variant; // 0x9e2
    char pad9e3;

    union {
        u32 context_variant_flags; // 0x9e4

        struct {
            u32 low : 9;
            u32 b9 : 1; // 0x200
        } v9e4;
    };

    char pad9e8[0xb58 - 0x9e8];
    MoveGlow glow; // 0xb58
    char padb84[0x1108 - 0xb84];
    nuvec_s attack_target_position; // 0x1108
    u32 attack_target_velocity[3];  // 0x1114
    char pad1120[0x112c - 0x1120];
    MovePad *pad; // 0x112c
    char pad1130[0x1160 - 0x1130];
    MoveObj *parent_object; // 0x1160
    i32 parent_mode;        // 0x1164
    char pad1168[0x11b4 - 0x1168];
    MoveObj *force_throw_target; // 0x11b4
    char pad11b8[4];
    MoveObj *force_action_target; // 0x11bc

    f32 ground_contact_grace_timer; // 0x11c0
    char pad11c4[0x11c8 - 0x11c4];
    f32 airborne_input_timer; // 0x11c8
    char pad11cc[0x11d4 - 0x11cc];
    f32 communicate_blend; // 0x11d4
    char pad11d8[0x1204 - 0x11d8];
    f32 quick_shoot_timer; // 0x1204
    char pad1208[0x120c - 0x1208];
    f32 hud_icon_timer; // 0x120c
    char pad1210[0x1230 - 0x1210];
    f32 nearby_floor_distance; // 0x1230
    char pad1234[0x123c - 0x1234];
    f32 fall_animation_timer; // 0x123c
    char pad1240[0x127c - 0x1240];
    f32 f127c; // 0x127c
    char pad1280[0x12f6 - 0x1280];
    u16 force_heading; // 0x12f6
    char pad12f8[0x130c - 0x12f8];

    union {
        u32 flags_e20; // 0x130c

        struct {
            u32 low : 7;
            u32 choke : 1;          // 0x80
            u32 lightning : 1;      // 0x100
            u32 take_over : 1;      // 0x200
            u32 highlight_only : 1; // 0x400
            u32 mid : 9;
            u32 glowing : 1; // 0x100000
        } e20;
    };

    u32 flags_e24; // 0x1310
    char pad1314[0x131b - 0x1314];
    char rocket_shot_fired; // 0x131b
    u8 jump_variant_state;  // 0x131c
    char pad131d[0x1323 - 0x131d];
    u8 bolt_fire_phase; // 0x1323
    char pad1324[0x140c - 0x1324];
    u32 portal_flags; // 0x140c
    u32 flags_1410;   // 0x1410
    u32 flags_ef0;    // 0x1414
    char pad1418[0x1440 - 0x1418];
    f32 target_velocity_x; // 0x1440
    char pad1444[4];
    f32 target_velocity_z; // 0x1448
    char pad144c[0x1464 - 0x144c];
    f32 facing_x; // 0x1464
    char pad1468[4];
    f32 facing_z; // 0x146c
    char pad1470[0x1548 - 0x1470];
    f32 reflection_height; // 0x1548
    char pad154c[0x15b0 - 0x154c];
    i16 character_id; // 0x15b0
    char pad15b2[0x15c0 - 0x15b2];
    u8 contact_count; // 0x15c0
    char pad15c1;
    u8 movement_mode;      // 0x15c2
    u8 reflection_enabled; // 0x15c3
    u8 reflection_active;  // 0x15c4
    char pad15c5;
    u8 max_hitpoints; // 0x15c6
    i8 current_hp;    // 0x15c7
    char pad15c8[0x1618 - 0x15c8];
    MoveThrowForce *gizforce_target; // 0x1618
    char pad161c[0x1624 - 0x161c];
    void *gizforce_target_object; // 0x1624
    char pad1628[0x162c - 0x1628];
    u16 default_idle; // 0x162c
};

// from lb1 legogame/move_unk.cpp
void Unk_0040bc20(MoveObj *object, nuvec_s *out) {
    *out = object->collision_position;
}

struct Unk0040bc50Target {
    char pad0[0x64];
    f32 x;
    char pad68[4];
    f32 z;
};

struct Unk0040bc50Obj {
    u8 pad0[0x5c - 0x0];
    f32 x;
    u8 pad60[0x64 - 0x60];
    f32 z;
    u8 pad68[0x9a8 - 0x68];
    Unk0040bc50Target *target;
    u8 pad9ac[0x13a4 - 0x9ac];
    f32 out_x;
    u8 pad13a8[0x13ac - 0x13a8];
    f32 out_z;
};

// from lb1 legogame/unk_0040a860.cpp
i32 Unk_0040bc50(Unk0040bc50Obj *obj) {
    Unk0040bc50Target *t = obj->target;
    obj->out_x = (t->x - obj->x) * 5.0;
    obj->out_z = (t->z - obj->z) * 5.0;
    return 0;
}

// from lb1 gameapi/backdrop_unk.cpp
void FUN_0040bc90(void) {
}

static void AttractoStartSuction(GAMEOBJECT *object) {
    object->player.character_context = CHARACTER_CONTEXT_ATTRACTO_TARGET;
    object->player.context_timer = 0.0f;
    object->player.context_animation = ACTION_ATTRACT;
    object->player.context_duration = 0.2f;
    object->player.external_force.x = object->player.camera_screen_position.x;
    object->player.external_force.y = object->player.camera_screen_position.y;
    object->player.external_force.z = 1.0f;
    object->player.launch_origin = v000;
}

static NUVEC AttractoBackPackCountPos = {0.0f, 0.45f, 0.15f};

void Attracto_MoveCode(WORLDINFO *world, GAMEOBJECT *object) {
    i32 available;
    char text[32];
    NUVEC position;
    available = (object->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && object->player.suit != NULL &&
                (object->player.suit->flags & SUIT_ATTRACT) != 0;
    if (available) {
        GAME_MESSAGE *message;
        sprintf(text, "%i", object->attract_count);
        NuVecMtxRotate(&position, &AttractoBackPackCountPos, &object->transform);
        NuVecAdd(&position, &position, &object->position);
        message = AddGameMessage(text, &position, 1.3f, NULL, 0.0f, 255, 255, 255,
                                 GAMEMSG_WORLD_POSITION | GAMEMSG_FOLLOW | GAMEMSG_WORLD_SCALE | GAMEMSG_ONE_FRAME | GAMEMSG_KEEP, 0.0f);
        if (message != NULL) {
            message->alpha = (u8)(i32)(((f64)game_pulse * (f64)0.2f + (f64)0.6f) * 128.0);
        }
    }
    if (object->player.character_context == CHARACTER_CONTEXT_ATTRACTO_DEPOSIT) {
        if (object->character_model->action_animations[object->player.context_animation] != NULL &&
            AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) == NULL) {
            return;
        }
        if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
            i32 finished;
            object->player.context_timer = (f64)object->player.context_timer + (f64)FRAMETIME;
            object->player.context_duration = (f64)object->player.context_duration - (f64)FRAMETIME;
            if (!(object->player.context_duration <= 0.0f)) {
                return;
            }
            finished = 1;
            if (object->attract_count > 0) {
                ATTRACTO *attracto = (ATTRACTO *)object->player.grapple;
                if (attracto->collected_count < attracto->capacity) {
                    --object->attract_count;
                    ++attracto->collected_count;
                    object->player.context_duration = 0.2f;
                    attracto = (ATTRACTO *)object->player.grapple;
                    if (attracto->collected_count == attracto->capacity) {
                        attracto->filled = 1;
                    } else if (object->attract_count != 0) {
                        finished = 0;
                    }
                }
            }
            if (finished) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
            }
            if (object->player.character_context == CHARACTER_CONTEXT_NONE) {
                AttractoStartSuction(object);
            }
        } else {
            object->player.context_duration = (f64)object->player.context_duration - (f64)FRAMETIME;
            if (object->player.context_duration <= 0.0f) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
            }
        }
    } else {
        i32 red;
        i32 green;
        i32 blue;
        if (object->player.character_context == CHARACTER_CONTEXT_ATTRACTO_TARGET) {
            if ((object->player.pad->buttons_held & GAMEPAD_SPECIAL) == 0 && !(object->player.context_timer < 0.3f)) {
                object->player.character_context = CHARACTER_CONTEXT_NONE;
                return;
            }
            if (object->character_model->action_animations[object->player.context_animation] == NULL ||
                AnimPlaying(&object->anim_packet, object->player.context_animation, 1, 0) != NULL) {
                f32 x;
                f32 y;
                SHARD_s *nearest;
                object->player.context_timer = (f64)object->player.context_timer + (f64)FRAMETIME;
                x = (f64)object->player.pad->input_direction_z * 1.25;
                y = (f64)object->player.pad->input_direction_x * 1.25;
                if (object->player.context_timer < 0.25f) {
                    f32 ramp = (f64)object->player.context_timer * 4.0;
                    x = (f64)x * (f64)ramp;
                    y = (f64)y * (f64)ramp;
                }
                object->player.launch_origin.x = SeekValF(object->player.launch_origin.x, x, 10.0f);
                object->player.launch_origin.y = SeekValF(object->player.launch_origin.y, y, 10.0f);
                object->player.external_force.x =
                    (f64)object->player.external_force.x + (f64)object->player.launch_origin.x * (f64)FRAMETIME;
                object->player.external_force.y =
                    (f64)object->player.external_force.y + (f64)object->player.launch_origin.y * (f64)FRAMETIME;
                nearest = AttractoSelectShard(world, object);
                if (nearest != NULL) {
                    object->movement_facing_angle = NuAtan2D((f64)nearest->position.x - (f64)object->collision_position.x,
                                                             (f64)nearest->position.z - (f64)object->collision_position.z);
                    if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
                        Shard_Collect(nearest, object);
                    } else {
                        nearest->state_flags |= SHARD_RANDOM_OFFSET;
                        NewRumble(object->player.pad->bound_pad, (f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f, 0);
                    }
                }
            }
            KeepPointOnScreen(&object->player.external_force, &object->player.launch_origin);
            Batarang_GetSightInfo(object->id, &red, &green, &blue, NULL);
            AddGameMessage("[  ]", &object->player.external_force, 1.0f, NULL, 0.0f, red, green, blue, GAMEMSG_ONE_FRAME | GAMEMSG_KEEP,
                           0.0f);
        } else if (available && object->ground_flags != 0 && ObjLandReady(object)) {
            f32 radius = (f64)object->bounds_radius + 0.25;
            f32 distance;
            ATTRACTO *attracto = Attracto_FindNearest(world, &object->lower_position, object, &distance);
            if (attracto != NULL) {
                radius = (f64)radius * (f64)radius;
                if (distance < radius && object->attract_count > 0 && (object->player.pad->buttons_pressed & GAMEPAD_SPECIAL) != 0) {
                    object->player.character_context = CHARACTER_CONTEXT_ATTRACTO_DEPOSIT;
                    object->player.context_timer = 0.0f;
                    object->player.grapple = attracto;
                    object->player.context_animation = ACTION_TRANSFER;
                    object->movement_facing_angle = attracto->angle;
                    return;
                }
            }
            if (object->model_draw_result != 0 && object->player.camera_screen_position.z > 0.0f &&
                (object->player.pad->buttons_held & GAMEPAD_SPECIAL) != 0) {
                AttractoStartSuction(object);
            }
        }
    }
}
