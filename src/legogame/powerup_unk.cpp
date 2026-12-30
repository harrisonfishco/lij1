// legogame/powerup_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>

extern "C" f32 AreaPickupScale;
extern struct nuvec_s g_unk0099d6fc;

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern "C" f32 FRAMETIME;
extern "C" i32 VehicleArea;

void FUN_00489870(char *world, nuvec_s *pos) {
    if (VehicleArea == 0) {
        if (ParticlesPerSecond(10.0f, FRAMETIME) > 0) {
            AddGameDebris((APIDEBRISSYS_s *)(*(void **)(world + 0x138)), g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)], pos);
        }
    }
}

#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
extern "C" ADDGAMEMSG AddGameMsg_Default;
extern "C" f32 g_unklb1x00943814, STATSPOSY;

f32 FUN_004dcc60(i32 index);

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *m);

// from saga-pc legogame/gizmopickup.cpp
void Pup_UpdatePowerUp(char *world, char *pickup) {
    FUN_00489870(world, (nuvec_s *)(pickup + 8));
    PlaySfx("Grv_GuardWeaponLp", (nuvec_s *)(pickup + 8));
}

// from saga-pc legogame/gizmopickup.cpp (PowerUp_UpdateMsg)
static void FUN_00489930(void *message) {
    *(u16 *)((char *)message + 0xe2) = (u16)(i32)(*(u16 *)((char *)message + 0xe2) + 16384.0 * FRAMETIME);
    if (*(i8 *)((char *)message + 0x101) == 0 || *(i8 *)((char *)message + 0x101) == 1) {
        *(f32 *)((char *)message + 0x8c) = FUN_004dcc60(*(i8 *)((char *)message + 0x101)) + STATSPOSY;
    }
}

static void FUN_lb1x0048b910(i32 flag) {
    nuvec_s v;
    ADDGAMEMSG msg;
    v.x = flag ? g_unklb1x00943814 : -g_unklb1x00943814;
    v.y = FUN_004dcc60(flag) + STATSPOSY;
    WORLDINFO_s *w = WORLD;
    msg = AddGameMsg_Default;
    v.z = 1.0f;
    *(i16 *)((char *)&msg + 0x26) = 0x23;
    msg.special = &w->lev_objs[0x23].special;
    msg.scale = 0.6f;
    msg.target_scale = 0.0f;
    msg.duration = 0.3f;
    msg.position = &v;
    msg.flags = 0x20;
    AddGameMsg(&msg);
}

int FindGameMsgs(int type, int unused, int clear, int player, struct GAMEMESSAGE_s *exclude, struct GAMEMESSAGE_s **out);

// from saga-pc legogame/gizmopickup.cpp (PowerUp_EndMsg)
static void FUN_lb1x0048b9d0(void *message) {
    GameAudio_PlaySfx(0x39, 0, 0, 0);
    if (FindGameMsgs(7, 0, 0, *(i8 *)((char *)message + 0x101), (GAMEMESSAGE_s *)message, 0)) {
        FUN_lb1x0048b910(*(i8 *)((char *)message + 0x101));
    }
}

extern i32 ONEPLAYERPOWERUPS;
extern f32 g_unklb1x009437d4;
extern i16 g_unklb1x009c8f2c[];

u16 FUN_lb1x005a28f0(struct Unklb1x_5a2_8f0 *camera);

extern "C" i32 RotDiff(u16 current, u16 target);
struct nupad_s;

extern "C" void NewRumble(nupad_s *pad, f32 strength, i32 frames);

void NewBuzz(nupad_s *pad, f32 duration, i32 mode);

void Cheat_StartPowerUp(nuvec_s *position, GameObject_s *object);

// from saga-pc legogame/gizmopickup.cpp
void FUN_00489ae0(char *object, nuvec_s *position, u16 rotation, i32 flags) {
    nuvec_s target;
    ADDGAMEMSG msg;
    u16 panel_rotation;
    if (object == 0 || (*(i8 *)(object + 0x24c) != 0 && *(i8 *)(object + 0x24c) != 1)) {
        return;
    }
    if (ONEPLAYERPOWERUPS != 0) {
        panel_rotation = (u16)(rotation - RotDiff(0, FUN_lb1x005a28f0(0)));
        target.x = *(i8 *)(object + 0x24c) != 0 ? g_unklb1x00943814 : -g_unklb1x00943814;
        target.y = FUN_004dcc60(*(i8 *)(object + 0x24c)) + STATSPOSY;
        target.z = 1.0f;
        if (*(f32 *)(object + 0x1278) > 0.0f) {
            FUN_lb1x0048b910(*(i8 *)(object + 0x24c));
        }
        msg = AddGameMsg_Default;
        *(i16 *)((char *)&msg + 0x26) = 0xb2;
        msg.special = &WORLD->lev_objs[0xb2].special;
        msg.scale = AreaPickupScale;
        msg.target_scale = g_unklb1x009437d4;
        msg.position = position;
        msg.duration = 1.0f;
        msg.target_position = &target;
        *(void **)((char *)&msg + 0x3c) = (void *)FUN_00489930;
        *(void **)((char *)&msg + 0x48) = (void *)FUN_lb1x0048b9d0;
        *(u8 *)((char *)&msg + 0x4d) = 1;
        msg.flags = 0x2112d;
        *(u8 *)((char *)&msg + 0x4c) = *(u8 *)(object + 0x24c);
        *(u8 *)((char *)&msg + 0x4e) = 7;
        char *queued = (char *)AddGameMsg(&msg);
        if (queued != 0) {
            *(u16 *)(queued + 0xe2) = panel_rotation;
            g_unklb1x009c8f2c[*(i8 *)(object + 0x24c)] = panel_rotation;
        }
    }
    Cheat_StartPowerUp(position, (GameObject_s *)object);
    NewRumble(**(nupad_s ***)(object + 0x112c), 1.0f, 0);
    NewBuzz(**(nupad_s ***)(object + 0x112c), 0.2f, 0);
}

// from saga-pc legogame/gizmopickup.cpp
void Pup_CollectPowerUp(void *world, char *pickup, i32 type, char *object, i32 flags) {
    FUN_00489ae0(object, (nuvec_s *)(pickup + 8), *(u16 *)(pickup + 0x26), flags);
}

void ConstantRumble(GameObject_s *obj, f32 a, f32 b);

// from lb1 legogame/powerup_unk.cpp
void PowerupTimerTick(char *obj) {
    if (*(f32 *)(obj + 0x123c) > 0.0f) {
        f32 t = *(f32 *)(obj + 0x123c) - FRAMETIME;
        *(f32 *)(obj + 0x123c) = t;
        if (t <= 0.0f) {
            GameAudio_PlaySfx(0x63, 0, 0, 0);
            return;
        }
        GameAudio_PlaySfx(0x62, 0, 0, 0);
        ConstantRumble((GameObject_s *)obj, (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.5), 0.0f);
    }
}

extern f32 g_unk00938a7c, g_unk00938a80, g_unk00938a90, g_unk00938a8c;
// The game message callbacks (gameapi/carrying_unk.cpp).
struct Unk00647b60Obj;
void FUN_0061eb50(Unk00647b60Obj *o);
struct Unk00647dd0Msg;
void MiniKit_End(Unk00647dd0Msg *message);
extern f32 DrawMiniKitTime;
extern i32 g_unk00acc674;

// from lb1 legogame/powerup_unk.cpp
void FUN_00489dc0(void *world, char *pickup, i32 type, char *object, i32 flags) {
    NewBuzz(**(nupad_s ***)(object + 0x1114), 0.2f, 0);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x13, (nuvec_s *)(pickup + 8));
    if (WORLD->lev_objs[0xfc].active != 0) {
        nuvec_s target;
        ADDGAMEMSG msg;
        char *queued;
        target.x = g_unk00938a7c;
        target.y = g_unk00938a80 + g_unk00938a90;
        target.z = 1.0f;
        msg = AddGameMsg_Default;
        msg.position = (nuvec_s *)(pickup + 8);
        msg.target_position = &target;
        msg.scale = AreaPickupScale;
        msg.target_scale = g_unk00938a8c;
        msg.flags = 0x2112d;
        msg.duration = 1.0f;
        msg.icon = 0xfc;
        msg.special = (nuhspecial_s *)&WORLD->lev_objs[0xfc].special;
        msg.tick_fn = (void (*)(GAMEMESSAGE_s *))FUN_0061eb50;
        msg.end_fn = (void (*)(GAMEMESSAGE_s *))MiniKit_End;
        msg.allow_temp = 1;
        queued = (char *)AddGameMsg(&msg);
        if (queued != 0) {
            *(u8 *)(queued + 0x102) = 7;
        }
        DrawMiniKitTime = 2.0f;
        if (g_unk00acc674 < 10) {
            ++g_unk00acc674;
        }
    }
}

struct Unk489f20Tbl {
    char pad0[8];
    i32 *ids;
};

void NewBuzz(void *pad, f32 duration, i32 mode);

extern "C" GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                               i32 animation, i32 character_id, i32 player_index, f32 *distance_squared,
                                               i32 horizontal_only, i32 (*filter)(GameObject_s *));

extern "C" f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legogame/gizmopickup.cpp (PartMove_VehiclePickup)
typedef struct AREADATA_s {
    char dir[0x40];  // 0x00
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60, level ids into LDataList
    u32 flags;       // 0x7c, bit 0x40: keep area models in cutscenes
    u8 index;        // 0x80
    u8 level_count;  // 0x81
    u8 pad82[0x88 - 0x82];
    u16 challenge_trial_time; // 0x88
    u8 episode_index;         // 0x8a, set by InitGameAfterConfig
    u8 area_index;            // 0x8b, its place in that episode
    u8 pad8c[0x8e - 0x8c];
    i16 minikit_id;           // 0x8e
    i32 true_hero_targets[2]; // 0x90, indexed by FreePlay (TrueHeroBarActive)
    u8 pad98[0xac - 0x98];
} AREADATA;

extern f32 g_unk00910d24;

extern "C" void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation);

// from lb1 legogame/powerup_unk.cpp
static void FUN_00489f20(i32 index, nuvec_s *position) {
    i32 effect = ((Unk489f20Tbl *)WORLD->p138)->ids[index * 5];
    i32 count;
    if (effect == -1) {
        return;
    }
    count = ParticlesPerSecond(WORLD->area != NULL && (WORLD->area->flags & 0x104) == 4 ? g_unk00910d24 * 0.5 : g_unk00910d24, FRAMETIME);
    if (count > 0) {
        AddVariableShotDebrisEffect(effect, position, count, 0, 0);
    }
}

void Unk_InlineUser_00489f20(i32 index, nuvec_s *position) {
    FUN_00489f20(index, position);
}

struct GizmoPickup_489fd0 {
    u8 pad00[8];
    nuvec_s position; // 0x08
    u8 pad14[3];
    u8 flags; // 0x17, 0x10 = drawn, 0x20 = visible
};

// from saga-pc legogame/gizmopickup.cpp
void Pup_UpdateBlueCoin(WORLDINFO_s *world, GizmoPickup_489fd0 *pickup) {
    if ((pickup->flags & 0x10) != 0 && (pickup->flags & 0x20) != 0) {
        FUN_00489f20(56, &pickup->position);
    }
}

// from saga-pc legogame/gizmopickup.cpp
void Pup_UpdatePurpleCoin(WORLDINFO_s *world, GizmoPickup_489fd0 *pickup) {
    if ((pickup->flags & 0x10) != 0 && (pickup->flags & 0x20) != 0) {
        FUN_00489f20(57, &pickup->position);
    }
}

struct Unk0048a030Msg {
    u8 unk_00[0x88];
    f32 x; // 0x88
    u8 unk_8c[0x101 - 0x8c];
    i8 index; // 0x101
};

extern f32 g_unk009c472c[2];

// from lb1 gameapi/unk_006334f0.cpp
extern "C" void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk0048a030Msg *msg) {
    msg->x = g_unk009c472c[msg->index];
}

extern i32 g_unk00acc660;
extern f32 RedBrickScale;
extern "C" void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
extern "C" void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" GAMECAMERA_s *GameCam;

// from lb1 legogame/powerup_unk.cpp
void FUN_0048a890(void *message) {
    if (g_unk00acc660 != 0) {
        g_unk00acc660 = 2;
    }
    RedBrickScale = 2.0f;
    GameAudio_PlaySfx(0x2f, 0, 0, 0);
    NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
}

struct CoinPartViewImpact {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0x142 - 0x8c];
    i16 part_id; // 0x142
};

extern f32 g_unk009c1f40;
extern "C" const f64 _real;
extern i32 g_unk00aca428;
extern "C" i32 g_unk00aca424, GAMEDEMO;
extern struct nuvec_s g_unk0099d6fc;

// from lb1 legogame/powerup_unk.cpp
void PartImpact_Coin(PART_s *part) {
    CoinPartViewImpact *p = (CoinPartViewImpact *)part;
    if (g_unk009c1f40 <= 0.0f) {
        f32 speed = NuVecMag(&p->velocity);
        if (speed > 0.0f) {
            if (speed > 1.5f) {
                speed = 1.5f;
            }
            speed = NuCosApprox(-(i32)((_real - speed) / _real * -16384.0));
            if (GAMEDEMO != 0) {
                PlaySfxAndSetVolume("PickupCoin", &p->position, speed);
                g_unk009c1f40 = 0.1f;
            } else if (p->part_id >= 0xe1 && p->part_id <= 0xe4) {
                PlaySfxAndSetVolume("CoinDropS", &p->position, speed);
            } else {
                PlaySfxAndSetVolume("CoinDropG", &p->position, speed);
            }
        }
    }
    NuVecAdd(&p->velocity, &g_unk0099d6fc, &p->velocity);
}

void FUN_0048af20(PART_s *part, f32 timestep) {
    f32 gain;
    if (*(f32 *)((char *)part + 0x104) == 0.0f) {
        gain = 0.0f;
    } else {
        gain = 1.0f - NuFdiv(*(f32 *)((char *)part + 0xfc), *(f32 *)((char *)part + 0x104));
    }
    if (gain <= 0.0f) {
        part->flags148 |= 2;
        if (part->stop_callback != NULL) {
            part->stop_callback(part);
        }
        return;
    }
    GameObject_s *object = FindNearestGameObject(&part->pos, NULL, 0, 0.0f, 0.0f, -1, -1, 99, NULL, 0, NULL);
    if (object != NULL) {
        f32 target = (f32)((f64)(*(f32 *)((char *)object + 0x84) - part->pos.y) * 3.0);
        part->v80.y = SeekValF(part->v80.y, target, 3.0f);
    }
    part->pos.x += part->v80.x * gain * FRAMETIME;
    part->pos.y += part->v80.y * gain * FRAMETIME;
    part->pos.z += part->v80.z * gain * FRAMETIME;
}
struct PART_s;

void AddOffsetToVec80(char *obj) {
    struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
    NuVecAdd(v, &g_unk0099d6fc, v);
}
struct numtx_s;
struct PART_s;

// The early returns are written as !(mag >= lo) / !(vol > 0.0f): the
// NaN-aware `test ah, 0x41/5; jp` forms.
void PowerUp_ImpactPart(PART_s *part) {
    f32 lo = AreaPickupScale * 0.1f;
    f32 hi = AreaPickupScale * 2.5f;
    f32 mag = NuVecMag(&part->v80);
    f32 vol;
    if (mag >= hi) {
        vol = 1.0f;
    } else {
        if (!(mag >= lo)) {
            return;
        }
        vol = (mag - lo) / (hi - lo);
        if (!(vol > 0.0f)) {
            return;
        }
    }
    PlaySfxAndSetVolume("Gungan_BlueOrbBounce", &part->pos, vol);
}

struct Unk0048b790Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x13e - 0x3c];
    u16 f13e;
};

void FUN_0048b790(Unk0048b790Obj *o) {
    nuvec_s pos = o->pos;
    o->f13e = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
    NuMtxSetRotationY((numtx_s *)o, o->f13e);
    NuMtxTranslate((numtx_s *)o, &pos);
    FUN_00489870((char *)WorldInfo_CurrentlyActive(), &pos);
    PlaySfx("Grv_GuardWeaponLp", &pos);
}
