// legoapi/fighting.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legogame/startup.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 ObjOpponentStillThere(GAMEOBJECT *object, GAMEOBJECT *opponent, f32 gap) {
    NUVEC forward;
    NUVEC difference;
    f32 distance;
    f32 dot;
    f32 radius;
    f32 radius_squared;
    if (object->player.force_target == NULL) {
        return 0;
    }
    NuVecRotateY(&forward, &v001, object->movement_angle);
    distance = NuVecDistSqr(&opponent->position, &object->position, &difference);
    dot = forward.x * difference.x + forward.z * difference.z;
    if ((!((object->player.context_variant_flags >> 7) & 1) && dot >= 0.0f) ||
        (((object->player.context_variant_flags >> 7) & 1) && dot <= 0.0f)) {
        radius = object->bounds_radius + opponent->bounds_radius;
        radius += gap;
        radius_squared = radius * radius;
        if (distance < radius_squared) {
            return 1;
        }
    }
    return 0;
}

struct Obj005ddfb0 {
    u8 pad0[0x11a4 - 0x0];
    f32 f11a4;
    f32 f11a8;
    u8 pad11ac[0x1288 - 0x11ac];
    u32 f1288;
    u8 pad128c[0x1299 - 0x128c];
    u8 f1299;
    u8 pad129a[0x129c - 0x129a];
};

extern i32 g_unk00935184;
extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

struct GameObject_s {
    u8 gap0[0x9c5 - 0x0];
    char b9db;
    u8 pad9c6[0x11a4 - 0x9c6];
    f32 weapon_scale; // 0x11a4
    u8 pad11a8[0x1288 - 0x11a8];
    u32 flags130c; // 0x1288
    u8 pad128c[0x1299 - 0x128c];
    u8 weapon_scale_state; // 0x1299
    u8 pad129a[0x1370 - 0x129a];

    union {
        u32 flags140c;

        struct {
            u32 : 6;
            u32 keep_weapon_out : 1;
            u32 : 4;
            u32 can_attack : 1;
            u32 : 7;
            u32 predictive_aim : 1;
            u32 : 2;
            u32 respawnable : 1;
            u32 respawn_at_origin : 1;
            u32 portal_enabled : 1;
            u32 portal_update_room : 1;
            u32 : 1;
            u32 catch_up_forbidden : 1;
            u32 cannot_drop_in : 1;
        };
    }; // 0x1370

    u8 pad1374[0x15b0 - 0x1374];
};

extern i32 g_unk00935184;

extern i32 g_unk00935184;

// from lb1 gameapi/unk_00639330.cpp
void SetWeaponOut(GameObject_s *object) {
    if (g_unk00935184 == 0) {
        char context = object->b9db;
        if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
            object->b9db = -1;
        }
        object->weapon_scale = 1.0f;
        object->flags130c |= 0x40000;
        object->weapon_scale_state = 0;
    }
}

// from lb1 gameapi/unk_00639330.cpp
void KeepWeaponOut(GameObject_s *object) {
    if (g_unk00935184 == 0) {
        object->weapon_scale = 1.0f;
        object->flags130c |= 0x40000;
        object->weapon_scale_state = 0;
        object->flags140c |= 0x40;
    }
}

extern i32 g_unk00935184;

// from lb1 gameapi/unk_00639330.cpp
void SetWeaponIn(GameObject_s *object) {
    if (g_unk00935184 == 0) {
        char context = object->b9db;
        if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
            object->b9db = -1;
        }
        object->weapon_scale = 0.0f;
        object->flags130c &= ~0x40000;
        object->weapon_scale_state = 0;
    }
}

extern i32 g_unk00935184;

// from lb1 gameapi/unk_00639330.cpp
void FUN_005ddea0(GameObject_s *object) {
    if (g_unk00935184 != 0) {
        return;
    }
    object->flags130c &= ~0x40000;
    object->weapon_scale = 0.0f;
    object->flags140c &= ~0x40;
    object->weapon_scale_state = 0;
}

// from lb1 gameapi/unk_00639330.cpp
void FUN_005ddfb0(Obj005ddfb0 *o) {
    if (g_unk00935184 != 0) {
        return;
    }
    switch (o->f1299) {
        case 1:
            o->f11a4 = SeekLinearF(o->f11a4, 1.0f, o->f11a8 * FRAMETIME);
            if (o->f11a4 >= 1.0f) {
                o->f1288 |= 0x40000;
                o->f1299 = 0;
            }
            break;
        case 2:
            o->f11a4 = SeekLinearF(o->f11a4, 0.0f, o->f11a8 * FRAMETIME);
            if (o->f11a4 <= 0.0f) {
                o->f1288 &= ~0x40000;
                o->f1299 = 0;
            }
            break;
    }
}

i32 NewBlockAction(GAMEOBJECT *object) {
    i32 actions[3];
    i32 count = 0;
    i32 action;
    for (action = 0; count < 3 && action < apicharsys->model_id_capacity; ++action) {
        if ((((API_ACTION_INFO *)PlayerBlockActionInfo)[action].flags & 8) != 0 && object->character_model->model_data_b[action] != NULL) {
            actions[count++] = action;
        }
    }
    if (count == 0) {
        return 0;
    }
    if (count > 1) {
        do {
            action = actions[qrand() / (0xffff / count + 1)];
        } while (action == object->player.previous_block_animation);
    } else {
        action = actions[0];
    }
    object->player.previous_block_animation = (i16)action;
    object->player.context_animation = (i16)action;
    return 1;
}

struct Unk005de140Obj {
    u8 gap0[0x80 - 0x0];
    nuvec_s v80;
    u8 gap8c[0x994 - 0x8c];
    void *p994;
};

u32 ObjBlocking(GameObject_s *object);

// from lb1 gameapi/unk_00639330.cpp
void FUN_005de140(Unk005de140Obj *obj) {
    if (obj->p994 != NULL && ObjBlocking((GameObject_s *)obj->p994) != 0) {
        GameAudio_PlaySfx(0x4a, &obj->v80, GameAudio_GetPlrSfxBits(obj->p994), 0);
    }
}

i32 CanStepBack(GAMEOBJECT *object) {
    i8 context = object->player.character_context;
    if ((CInfo[context].flags & 0x10000) != 0) {
        return 1;
    }
    if (LEGOCONTEXT_JUMP != -1 && context == LEGOCONTEXT_JUMP && object->player.action_movement_state == JUMP_KIND_LUNGE) {
        return 1;
    }
    if ((object->character_data->game_character->flags_090 & CHARACTER_RUNTIME_GHOST) && LEGOCONTEXT_COMBO != 0 &&
        context == LEGOCONTEXT_COMBO) {
        return 1;
    }
    return 0;
}

struct Unk0063a2f0Def {
    u8 gap0[0xf0 - 0x0];
    u32 flags;
};

struct Unk0063a2f0Inner {
    char pad0[0x24];
    Unk0063a2f0Def *def;
};

struct Unk005de200Obj {
    u8 gap0[0x50 - 0x0];
    void *model;
    Unk0063a2f0Inner *p54;
    u8 gap58[0x5a - 0x58];
    u16 facing;
    u8 gap5c[0x80 - 0x5c];
    nuvec_s v80;
    u8 gap8c[0xac - 0x8c];
    f32 radius;
    u8 gapb0[0x1dc - 0xb0];
    f32 bounds_radius;
    u8 gap1e0[0x994 - 0x1e0];
    Unk005de200Obj *force_target;
    char *blowup;
    u8 pad99c[0x9ba - 0x99c];
    i16 s9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    i8 b9c5;
    u8 pad9c6[0x9c8 - 0x9c6];
    u8 b9c8;
    u8 pad9c9[0x13a4 - 0x9c9];
    f32 velocity_x;
    f32 f13a8;
    f32 velocity_z;
};

extern i32 g_unk009604a8;
extern i32 g_unk00933c1c;

struct CHARACTERMODEL_s {
    u8 pad0[0x2 - 0x0];
    u8 flags; // 0x2
    u8 pad3[0x6c - 0x3];
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern "C" f32 NuFsqrt(f32 f);
f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

i32 StepBackFromTarget(Unk005de200Obj *object);

struct Unk005de430View {
    u8 gap0[0x80 - 0x0];
    nuvec_s v80;
    u8 gap8c[0x994 - 0x8c];
    void *p994;
    u8 pad998[0x9cc - 0x998];
    u32 f9cc;
    u8 pad9d0[0x129a - 0x9d0];
    u8 b129a;
    u8 b129b;
};

// from lb1 gameapi/unk_00639330.cpp
void FUN_005de430(Unk005de430View *o, u8 v) {
    o->f9cc |= 0x40;
    o->b129a |= 5;
    o->b129b = v;
    if (*((u8 *)o + 0x1fc) & 0x80) {
        if (Player_HasDoubleWeaponDamage((GAMEOBJECT *)o) != 0) {
            o->b129b += o->b129b;
        }
    }
    if (o->p994 != NULL && ObjBlocking((GameObject_s *)o->p994) != 0) {
        GameAudio_PlaySfx(0x4a, &o->v80, GameAudio_GetPlrSfxBits(o->p994), 0);
    }
}

i32 (*CanStartHoldFn)(GAMEOBJECT *) = 0;

extern "C" void StartHold(GAMEOBJECT *object) {
    if (CanStartHoldFn == NULL) {
        return;
    }
    if (CanStartHoldFn(object) == 2) {
        object->player.hold_timer = 0.0f;
        object->player.character_context = CHARACTER_CONTEXT_NONE;
        return;
    }
    if (LEGOCONTEXT_HOLD != -1 && NewBlockAction(object)) {
        object->player.character_context = (i8)LEGOCONTEXT_HOLD;
        object->player.context_timer = 0.3f;
        PlaySabreSfx(NULL, object, NULL, 1);
        return;
    }
    object->player.character_context = CHARACTER_CONTEXT_NONE;
}

extern "C" void Fighting_UpdateHoldContext(GAMEOBJECT *object) {
    if (LEGOCONTEXT_HOLD != -1 && object->player.character_context == LEGOCONTEXT_HOLD) {
        if (object->player.context_timer > 0.0f) {
            object->player.context_timer -= FRAMETIME;
        } else if ((object->player.pad->buttons_held & GAMEPAD_ACTION) == 0) {
            object->player.character_context = CHARACTER_CONTEXT_NONE;
        }
    }
}

extern "C" i32 LEGOCONTEXT_HOLD;
extern "C" u32 GAMEPAD_ACTION;

// from lb1 gameapi/unk_00639330.cpp
void FUN_005de580(char *obj) {
    if (LEGOCONTEXT_HOLD != -1 && *(i8 *)(obj + 0x9c5) == LEGOCONTEXT_HOLD) {
        if (*(f32 *)(obj + 0x980) > 0.0f) {
            *(f32 *)(obj + 0x980) = *(f32 *)(obj + 0x980) - FRAMETIME;
        } else if ((*(u32 *)(*(char **)(obj + 0x1114) + 4) & GAMEPAD_ACTION) == 0) {
            *(i8 *)(obj + 0x9c5) = -1;
        }
    }
}
