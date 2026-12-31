// legogame/gizmopickup_0048ba90.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include <stdio.h>
#include "gameapi/edptl.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/render/fx/parts.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legogame/game.h"
#include "legogame/gamestatus.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/sfx.h"
#include <string.h>
#include <float.h>
#include "legoapi/gizmos/object/gizobstacle.h"
#include "legoapi/gizmos/traps/gizturret.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nupad.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

u32 GizmoPickups_TotalScore(void *world);

u32 GizmoBlowups_TotalScore(void *world);

u32 GizBuildIts_TotalScore(void *world);

u32 GizForce_TotalScore(void *world);

i32 FUN_005aa920(void *world);

i32 GizTurrets_TotalScore(void *world);

i32 FUN_00445de0(void);

i32 FUN_0048ba90(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5, i32 *o6, i32 *o7) {
    i32 total = GizmoPickups_TotalScore(world);
    if (o1) {
        *o1 = total;
    }
    i32 v = GizmoBlowups_TotalScore(world);
    total += v;
    if (o2) {
        *o2 = v;
    }
    v = GizBuildIts_TotalScore(world);
    total += v;
    if (o3) {
        *o3 = v;
    }
    v = GizForce_TotalScore(world);
    total += v;
    if (o4) {
        *o4 = v;
    }
    v = FUN_005aa920(world);
    total += v;
    if (o5) {
        *o5 = v;
    }
    v = GizTurrets_TotalScore(world);
    total += v;
    if (o6) {
        *o6 = v;
    }
    char *w = *(char **)(world + 0x130);
    v = (w && (*(u32 *)(w + 0x7c) & 0x100)) ? FUN_00445de0() : 0;
    total += v;
    if (o7) {
        *o7 = v;
    }
    return total;
}

struct PowerObjView {
    u8 gap0[0x54 - 0x0];
    char *p54;
    u8 gap58[0x68 - 0x58];
    nuvec_s v68;
    u8 gap74[0x129e - 0x74];
    u8 b129e;
    u8 pad129f[0x1522 - 0x129f];
    u8 b1522;
    i8 b1523;
};

struct APIDEBRISSYS_s {
    u8 pad0[0xc - 0x0];
};

extern "C" i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 a, nuvec_s *b);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);

// from lb1 legogame/powerup_unk.cpp
void CollectHitPoint(PowerObjView *obj, nuvec_s *pos) {
    nuvec_s tmp;
    if ((obj->b1523 > 0 && obj->b1523 < obj->b1522) || (obj->b1523 > 0 && obj->b1523 < obj->b1522)) {
        obj->b1523++;
    }
    if (obj->b129e < 4) {
        obj->b129e++;
    }
    if (*(u32 *)(obj->p54 + 4) & 0x2000) {
        NuVecScale(&tmp, &obj->v68, 0.5f);
        AddGameDebrisMom((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 16, pos, 15, &tmp);
    } else {
        AddGameDebris((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 15, pos);
    }
    GameAudio_PlaySfx(0x30, pos, 0, 0);
    NewBuzz((nupad_s *)(**(void ***)((char *)obj + 0x1114)), 0.1f, 0);
}

struct CHEAT_s;
extern CHEAT_s g_unk00909c28;

i32 ReleaseHearts(void) {
    GAMEOBJECT *player = Player[0];
    i32 missing_hitpoints = 0;
    i32 total_hitpoints = 0;
    i32 i;
    i32 hitpoints;
    i32 chance;
    i32 adjustment;
    if (player != NULL && player->dead == 0) {
        hitpoints = player->max_hitpoints;
        if (hitpoints > 0) {
            missing_hitpoints = hitpoints - player->current_hp;
            total_hitpoints = hitpoints;
        }
    }
    player = Player[1];
    if (player != NULL && player->dead == 0) {
        hitpoints = player->max_hitpoints;
        if (hitpoints > 0) {
            missing_hitpoints += hitpoints - player->current_hp;
            total_hitpoints += hitpoints;
        }
    }
    if (total_hitpoints == 0) {
        return 0;
    }
    if (missing_hitpoints > 0 && MAXPARTS > 0) {
        for (i = 0; i < MAXPARTS; ++i) {
            if ((Part[i].active & PART_IN_USE) && Part[i].part_id == 0xf5) {
                --missing_hitpoints;
            }
        }
    }
    if (Game.difficulty <= 5) {
        missing_hitpoints += 8 - Game.difficulty;
    } else {
        missing_hitpoints += 9 - Game.difficulty;
    }
    if (missing_hitpoints > total_hitpoints) {
        missing_hitpoints = total_hitpoints;
    } else if (missing_hitpoints < 0) {
        missing_hitpoints = 0;
    }
    chance = (missing_hitpoints << 16) / total_hitpoints;
    if (Cheat_IsOn((i32)&g_unk00909c28)) {
        adjustment = adtab[adaptivedifficulty.level][1];
        if (adjustment == 1) {
            chance /= 2;
        } else if (adjustment == -1) {
            chance += chance;
        }
    }
    return qrand() < chance;
}

struct Unk0048be00Obj {
    char pad0[0x16];
    u8 v16;
    char pad17[0x25 - 0x17];
    u8 v25;
};

struct Unk0093e348 {
    char *name;
    char *model_name;
    char *appear_sfx;
    u8 code;
    u8 random_model_count;
    u8 flags;
    u8 disabled;
    i16 first_model_id;
    u16 score;
    f32 radius;
    f32 f18;
    f32 f1c;
    f32 f20;
    void *f24;
    void *collect;
    i16 f2c;
    i16 f2e;
    i16 f30;
    i16 pad32;
    f32 height;
    u32 f38;
};

// from lb1 legogame/powerup_unk.cpp
void SetCoinType(i32 id, Unk0048be00Obj *o) {
    if ((u32)(id - 0xe1) <= 3) {
        o->v25 = 0;
        o->v16 = (u8)(id - 0xe1);
    } else if ((u32)(id - 0xe9) <= 3) {
        o->v25 = 1;
        o->v16 = (u8)(id - 0xe9);
    } else if ((u32)(id - 0xf1) <= 3) {
        o->v25 = 2;
        o->v16 = (u8)(id - 0xf1);
    } else {
        o->v25 = 3;
        o->v16 = (u8)(id - 2);
    }
    u8 n = ((Unk0093e348 *)&GizmoPickupType)[o->v25].random_model_count;
    if (n > 0) {
        o->v16 = (u8)(o->v16 % n);
    } else {
        o->v16 = 0;
    }
}

extern u8 CoinTab[4];

i32 GetRandomCoinType() {
    return CoinTab[qrand() / 16384];
}

extern "C" i32 IsACoinType(i32 type) {
    i32 i;
    for (i = 0; i < 4; ++i) {
        if (CoinTab[i] == type) {
            return 1;
        }
    }
    return 0;
}

i32 Arcade_GetMode(u32 *flags);
struct GAMESAVE_s;
extern GAMESAVE_s *Game_;
extern i32 SuperStory;

extern Unk0093e348 g_unk00910d28[10];

// from lb1 legogame/powerup_unk.cpp
void FUN_0048c020(void) {
    u32 arcade_flags;
    i32 index;
    i32 off;
    Arcade_GetMode(&arcade_flags);
    for (index = 0; index < 10; ++index) {
        if (index == 7) {
            off = ChallengeMode != 0;
        } else if (ChallengeMode != 0) {
            off = 0;
        } else {
            off = 1;
            if (index == 6 && *(i32 *)((char *)WORLD + 0x124) != -1 && (((u8 *)&Game)[*(i32 *)((char *)WORLD + 0x124) * 16 + 0x7833] & 1)) {
                off = 0;
            } else if (index == 4 && SuperStory != 0) {
                off = 0;
            } else if (index == 9 && WORLD->area != 0 && (WORLD->area->flags & 0x100) != 0) {
                off = 0;
            } else if ((arcade_flags & 0x10) != 0 && index != 5 && index != 9) {
                off = 0;
            }
        }
        g_unk00910d28[index].disabled = off == 0;
    }
}

void Pup_CollectCoin(WORLDINFO *world, GIZMOPICKUP *pickup, i32 type, GAMEOBJECT *object, i32 flags) {
    GizmoPickup_CollectCoin(world, &pickup->position, type, pickup->model_variant, object, flags);
}

struct PupPickupView {
    char pad0[8];
    char position[14];
    unsigned char model_variant;
};

void FUN_0048aa80(nuvec_s *position, char *name, u16 rotation);

// from lb1 legogame/powerup_unk.cpp
void FUN_0048c3c0(void *world, PupPickupView *pickup, int type, void *object, int flags) {
    ((void (*)(nuvec_s *, char *, u16, i32))FUN_0048aa80)((nuvec_s *)&pickup->position, (char *)pickup, *(u16 *)((char *)pickup + 0x26),
                                                          flags);
    if (object != 0) {
        NewBuzz(**(nupad_s ***)((char *)object + 0x1114), 0.2f, 0);
    }
}

void FUN_0048aa80(nuvec_s *position, char *name, u16 rotation);

void FUN_0048aa80(nuvec_s *position, char *name, u16 rotation);

void Pup_CollectRedBrick(WORLDINFO *world, GIZMOPICKUP *pickup, i32 type, GAMEOBJECT *object, i32 flags) {
    CollectRedBrick(&pickup->position);
    NewBuzz(object->player.pad->bound_pad, 0.2f, 0);
}

void Pup_CollectHeart(WORLDINFO *world, GIZMOPICKUP *pickup, i32 type, GAMEOBJECT *object, i32 flags) {
    CollectHitPoint(object, &pickup->position, flags);
}
