// legoapi/jumping.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/animation_ids.h"
#include "legoapi/characters/motion/contexts.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void MakeJumpReachHeight(GAMEOBJECT *object, f32 height, i32 force) {
    f32 remaining_height = height - ((f64)object->collision_min.y - object->player.jump_start_height);
    if (remaining_height > 0.0f) {
        f32 radicand = (f64)object->character_data->game_character->gravity * -2.0 * remaining_height;
        f32 speed = NuFsqrt(radicand);
        if (force != 0 || speed > object->velocity.y) {
            object->velocity.y = speed;
        }
    } else if (force != 0) {
        object->velocity.y = 0.0f;
    }
}

i32 (*FindSlamOrigin_UseCPosFn)(GAMEOBJECT *) = 0;

extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" i16 LEGOACT_FALL;

struct GameObject_s {
    u8 pad0[0x15b0 - 0x0];
};

void SuperCarry_Release(struct GameObject_s *object);
extern "C" i32 LEGOCONTEXT_JUMP;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    };

    union {
        f32 previous_time;
        f32 field_0x04;
    };

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    };

    union {
        f32 blend_target_time;
        f32 time2;
    };

    u8 pad_0x18[0x20 - 0x18];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u8 pad_0x24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    };

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    };

    union {
        i16 requested_animation;
        i16 field_0x3a;
    };

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f[0x42 - 0x3f];

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};

extern "C" void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b5f40(char *obj, i32 type, i32 sfx) {
    SuperCarry_Release((struct GameObject_s *)obj);
    i32 g = LEGOCONTEXT_JUMP;
    if (g != -1) {
        *(f32 *)(obj + 0x980) = 0.0f;
        *(u8 *)(obj + 0x9c5) = (u8)g;
        *(u8 *)(obj + 0x9c8) = (u8)type;
        *(i16 *)(obj + 0x9ba) = *(i16 *)(obj + 0x15ac);
        i32 c = (type == 4 || type == 3);
        *(f32 *)(obj + 0x990) = *(f32 *)(obj + 0x17c);
        *(f32 *)(obj + 0x98c) = 0.0f;
        *(u32 *)(obj + 0x9cc) = ((c & 1) << 17) | (*(u32 *)(obj + 0x9cc) & 0xffe4dfff);
        *(u8 *)(obj + 0x9c9) = 1;
        if (sfx != -1) {
            GameAudio_PlaySfx(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
        } else if ((u8)type != 6 && (u8)type != 7) {
            PlayJumpSfx((gameobject_s *)((struct GameObject_s *)obj), 0);
        }
        *(f32 *)(obj + 0x978) = 0.0f;
    }
    *(u8 *)(obj + 0x24d) = 0;
    *(i16 *)(obj + 0x14f8) = 0;
    *(f32 *)(obj + 0x6c) = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x68);
    *(u32 *)(obj + 0x1288) |= 0x200000;
    *(f32 *)(obj + 0x11b0) = 0.0f;
    *(f32 *)(obj + 0x1194) = 0.0f;
    *(i32 *)(obj + 0x1184) = 0;
    ResetAnimPacket((struct ANIMPACKET_s *)(obj + 8), -1);
    *(i16 *)(obj + 0x244) = 0;
    *(i16 *)(obj + 0x248) = 0;
    *(u8 *)(obj + 0x151e) = 2;
}

// from lb1 gameapi/unk_005cf5c0.cpp
void Unk005b60f0(char *obj) {
    i32 v = LEGOCONTEXT_JUMP;
    if (v != -1) {
        *(u8 *)(obj + 0x9c5) = (u8)v;
        *(u8 *)(obj + 0x9c8) = 0;
        *(i16 *)(obj + 0x9ba) = LEGOACT_FALL;
        *(f32 *)(obj + 0x978) = 0.0f;
        u32 f = *(u32 *)(obj + 0x9cc);
        f = (f & 0xffed5fff) | 0x90000;
        *(u8 *)(obj + 0x9c9) = 2;
        *(u32 *)(obj + 0x9cc) = f;
        *(i32 *)(obj + 0x1184) = 0;
    } else {
        *(i32 *)(obj + 0x1184) = 0;
    }
}

extern i16 g_unk009349b8;
extern i16 g_unk009349a8;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 Unk005b6160(char *obj) {
    i16 a = g_unk009349b8;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    a = g_unk009349a8;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    return *(i16 *)(obj + 0x15ac);
}

extern i16 g_unk009349bc;
extern i16 g_unk009349b0;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 Unk005b61b0(char *obj) {
    i16 a = g_unk009349bc;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    a = g_unk009349b0;
    if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
        return a;
    }
    return *(i16 *)(obj + 0x15ae);
}

void FindSlamOrigin(GAMEOBJECT *object, NUVEC *start, NUVEC *end) {
    i32 joint;
    if (FindSlamOrigin_UseCPosFn != NULL && FindSlamOrigin_UseCPosFn(object)) {
        start->x = object->collision_position.x;
        start->z = object->collision_position.z;
    } else {
        joint = object->character_data->game_character->streak_joints[0][0];
        if (joint == -1 || object->origin_joint_ready == 0 || object->character_model == NULL ||
            object->character_model->points_of_interest[joint] == NULL) {
            start->x = object->position.x;
            start->z = object->position.z;
        } else {
            start->x = object->player.locator_matrices[joint].m30;
            start->z = object->player.locator_matrices[joint].m32;
        }
    }
    start->y = object->floor_height;
    if (end != NULL) {
        joint = object->character_data->game_character->streak_joints[0][1];
        if (joint == -1 || object->origin_joint_ready == 0 || object->character_model == NULL ||
            object->character_model->points_of_interest[joint] == NULL) {
            *end = *start;
        } else {
            *end = object->player.locator_matrices[joint].translation;
        }
    }
}

extern "C" i32 ObjLandReady(GAMEOBJECT *object) {
    i32 context = object->player.character_context;
    if ((CInfo[context].flags & 0x1004) != 0 &&
        (ZipUpLandCombatRollContext == -1 || context != ZipUpLandCombatRollContext || object->player.context_phase >= 1)) {
        if (ZipUpWallShuffleContext != -1 && context == ZipUpWallShuffleContext) {
            return 0;
        }
        return 1;
    }
    return 0;
}

i32 UseFallAnim(GAMEOBJECT *object) {
    if ((CInfo[object->player.character_context].flags & 8) != 0 && LEGOACT_FALL != -1 &&
        object->character_model->model_data_b[LEGOACT_FALL] != NULL) {
        return 1;
    }
    return 0;
}

extern i32 g_unk00933c54;
extern "C" u32 GAMEPAD_JUMP;

i32 CurrentAnim(ANIMPACKET_s *packet);
extern "C" f32 FRAMETIME;
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, nuvec_s *source);
extern "C" GAMECAMERA *GameCam;
struct nupad_s;
extern "C" void NewRumble(struct nupad_s *pad, f32 strength, i32 a);
i32 FUN_005b6800(char *obj);

// from lb1 gameapi/unk_005cf5c0.cpp
void FUN_005b68e0(char *obj) {
    if (g_unk00933c54 != -1) {
        if (*(i8 *)(obj + 0x9c5) == g_unk00933c54) {
            if ((*(u32 *)(obj + 0x1288) & 0x200000) && !(*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_JUMP)) {
                *(u32 *)(obj + 0x1288) &= ~0x200000;
            }
            *(f32 *)(obj + 0x980) = *(f32 *)(0x980 + obj);
            if ((*(i32 **)(*(char **)(obj + 0x50) + 0xc))[*(i16 *)(obj + 0x9ba)] != 0 &&
                CurrentAnim((ANIMPACKET_s *)(obj + 8)) != *(i16 *)(obj + 0x9ba)) {
                return;
            }
            *(f32 *)(obj + 0x980) -= FRAMETIME;
            if (!(*(f32 *)(obj + 0x980) <= 0.0f)) {
                return;
            }
            *(u8 *)(obj + 0x9c5) = 0xff;
            if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf0) & 0x800000) {
                GameCam_Judder(GameCam, 0.25f, 0, (nuvec_s *)(obj + 0x80));
                NewRumble((nupad_s *)(*(void **)(*(char **)(obj + 0x1114))), 0.3f, 0);
            }
            if ((*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_JUMP) && !(*(u32 *)(obj + 0x1288) & 0x200000)) {
                FUN_005b6800(obj);
            } else {
                *(f32 *)(obj + 0x68) = 0.0f;
                *(f32 *)(obj + 0x70) = 0.0f;
            }
        }
    }
}

extern "C" i32 LEGOCONTEXT_JUMP;
extern i16 g_unk00934aac;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6a20(char *obj, f32 a) {
    if (LEGOCONTEXT_JUMP != -1) {
        u32 v;
        *(u8 *)(obj + 0x9c5) = (u8)LEGOCONTEXT_JUMP;
        *(u8 *)(obj + 0x9c8) = 4;
        *(i16 *)(obj + 0x9ba) = g_unk00934aac;
        *(f32 *)(obj + 0x980) = 0.0f;
        if (*(u8 *)(obj + 0x1fc) & 0x80) {
            *(u32 *)(obj + 0x1370) |= 0x2000;
        }
        *(f32 *)(obj + 0x6c) = a;
        *(u8 *)(obj + 0x9c9) = 0;
        PlayJumpSfx((gameobject_s *)obj, 4);
        NewRumble((nupad_s *)(**(void ***)(obj + 0x1114)), 0.5f, 0);
        v = *(u32 *)(obj + 0x9cc);
        *(f32 *)(obj + 0x978) = 0.0f;
        v &= 0xffefffff;
        v |= 0xa0000;
        *(u32 *)(obj + 0x9cc) = v;
        return 1;
    }
    return 0;
}

extern "C" i32 LEGOCONTEXT_JUMP;

struct ClimbTypeEnt {
    u32 flags;
    char pad4[0x18];
};
struct ClimbType_s;

struct TERRSURFACE_s {
    u8 pad0[0x4 - 0x0];
    u32 flags; // 0x4
    u8 pad8[0x1c - 0x8];
};
extern struct TERRSURFACE_s TerSurface[32];
// The terrain code addresses the surface flags on their own (0x009623cc).
#define ClimbTypes ((struct ClimbType_s *)&TerSurface[0].flags)
void FUN_005b5f40(char *obj, i32 type, i32 sfx);
extern i16 g_unk00934b30;
extern "C" u32 GAMEPAD_JUMP;
void MakeJumpReachHeight(char *obj, f32 a, i32 b);
extern f32 g_unk0093407c;
extern f32 g_unk00934078;

// from lb1 gameapi/unk_005cf5c0.cpp
i32 FUN_005b6ba0(char *obj) {
    i32 g = LEGOCONTEXT_JUMP;
    if (g == -1) {
        return 0;
    }
    if ((*(u8 *)(obj + 0x24d) & 2) && *(i8 *)(obj + 0x251) >= 0 && *(i8 *)(obj + 0x251) < 0x20 &&
        (((ClimbTypeEnt *)ClimbTypes)[*(i8 *)(obj + 0x251)].flags & 0x40000)) {
        i32 r;
        if (*(i8 *)(obj + 0x9c5) == g && *(f32 *)(obj + 0x978) > 0.0f) {
            r = 1;
        } else {
            r = 0;
        }
        Player_ClearContext((GAMEOBJECT *)obj, 0);
        FUN_005b5f40(obj, 0, -1);
        *(u32 *)(obj + 0x9cc) |= 0x80000;
        if (g_unk00934b30 != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[g_unk00934b30] != 0) {
            *(i16 *)(obj + 0x9ba) = g_unk00934b30;
        }
        if ((*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_JUMP) && !r) {
            MakeJumpReachHeight(obj, g_unk0093407c, 1);
            GameAudio_PlaySfx(0x7d, (nuvec_s *)(obj + 0x19c), r, r);
            return r + 1;
        }
        MakeJumpReachHeight(obj, g_unk00934078, 1);
        GameAudio_PlaySfx(0x7e, (nuvec_s *)(obj + 0x19c), 0, 0);
        return 1;
    }
    return 0;
}
