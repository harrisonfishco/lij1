// gameapi/unk_0060d480.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x00637650.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>

#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc legoapi/actions/character/tagging.h
typedef struct tag_transfer_s { // size 0x38
    GameObject_s *source;       // 0x00
    NUVEC previous[3];          // 0x04
    f32 height_fraction[3];     // 0x28
    f32 elapsed;                // 0x34
} TAG_TRANSFER;

static TAG_TRANSFER Tag_Transfer[2];

#define Tag_TransferResetTimer 0.5f
extern i32 g_unk00ad1090;
extern i32 g_unk00938244;
extern f32 g_unk00ad108c;

void Tag_SetMode(i32 mode, f32 a, i32 b) {
    g_unk00938244 = mode;
    if (mode == 2) {
        g_unk00ad108c = a;
        g_unk00ad1090 = b;
    } else {
        g_unk00ad1090 = b;
    }
}

i32 GetUnk00ad1090() {
    return g_unk00ad1090;
}

void Tag_SetDone(char *obj) {
    if (*(u32 *)(obj + 0x1fc) & 0x80) {
        if (g_unk009c3080 == 0) {
            g_unk009c3080 = 1;
        } else if (g_unk009c3080 == 1) {
            g_unk009c3080 = 2;
        }
        g_unk009c307c = 1;
    }
}

extern i32 g_unk00ad1090;

struct Unk637a70Info {
    i32 pad0[2];
    u64 f8;
};

extern "C" CHARCONTEXTINFO_s *CInfo;
extern f32 g_unk00ad108c;
extern i32 g_unk00933cc0;

// from lb1 gameapi/unk_00637650.cpp
// Returns the cached target slot in obj+0x9d7 (and clears it), otherwise scans
// the object table round-robin from obj+0x259 for the next valid target and
// returns its obj+0x24c; -1 when none qualifies.
i32 Tag_FindGameObject_TOGGLE(char *obj) {
    i32 n = HIGHGAMEOBJECT - 1;
    i32 idx = *(u8 *)(obj + 0x259);
    if (*(i8 *)(obj + 0x9d7) != -1) {
        u16 r = *(i8 *)(obj + 0x9d7);
        *(i8 *)(obj + 0x9d7) = -1;
        return (i16)r;
    }
    if (n > 0) {
        do {
            idx++;
            if (idx == HIGHGAMEOBJECT) {
                idx = 0;
            }
            n--;
            char *o = ((char *)Obj) + idx * 0x15b0;
            if (o == 0 || o == obj) {
                continue;
            }
            u32 flags = *(u32 *)(o + 0x1fc);
            if (!(flags & 1) || !(flags & 0x1000)) {
                continue;
            }
            if (*(u8 *)(o + 0x257) != 0 || *(u8 *)(o + 0x24c) == 0xff || (flags & 0x80)) {
                continue;
            }
            if ((g_unk00ad1090 & 1) && *(u8 *)(o + 0x254) == 0) {
                continue;
            }
            if ((*(u8 *)(o + 0x9d5) & 2) || (*(u8 *)(o + 0x1378) & 0x4)) {
                continue;
            }
            if (((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9c5)].f8 & 0x8800ULL) {
                continue;
            }
            if (g_unk00ad108c > 0.0f) {
                f64 range = g_unk00ad108c;
                if (NuVecDistSqr((NUVEC *)(o + 0x5c), (NUVEC *)(obj + 0x5c), 0) > range * range) {
                    continue;
                }
            }
            if (g_unk00933cc0 == -1 || *(i8 *)(o + 0x9c5) != g_unk00933cc0) {
                return *(i8 *)(o + 0x24c);
            }
        } while (n > 0);
    }
    return -1;
}

extern i32 g_unk00933d04;
extern i32 g_unk00933d08;
extern "C" i32 Collection_Got(i32 id);
extern char *g_unk00ad109c;

// from lb1 gameapi/unk_00637650.cpp
char *Tag_FindGameObject_HUBTOGGLE(char *src) {
    char *best = 0;
    i32 n = HIGHGAMEOBJECT;
    for (i32 i = 0; i < n; i++) {
        char *o = (char *)Obj + i * 0x15b0;
        if (o != 0 && (*(u32 *)(o + 0x1fc) & 1) && (*(u32 *)(o + 0x1fc) & 0x1000) && o != src && *(u8 *)(o + 0x257) == 0 &&
            !(*(u8 *)(o + 0x9d5) & 2) && (g_unk00933d04 == -1 || *(i8 *)(o + 0x9c5) != g_unk00933d04) &&
            (g_unk00933d08 == -1 || *(i8 *)(o + 0x9c5) != g_unk00933d08) &&
            !(((Unk637a70Info *)CInfo)[*(i8 *)(o + 0x9c5)].f8 & 0x8800ULL) && !(*(u8 *)(o + 0x1378) & 0x4) &&
            Collection_Got(*(i16 *)(o + 0x150c))) {
            NUVEC d;
            if (NuVecDistSqr((NUVEC *)(src + 0x5c), (NUVEC *)(o + 0x5c), &d) < 1.2f) {
                best = o;
                if (g_unk00ad109c == 0 || *(i16 *)(o + 0x150c) != *(i16 *)(g_unk00ad109c + 0x150c)) {
                    g_unk00ad109c = src;
                    return o;
                }
            }
        }
    }
    g_unk00ad109c = src;
    return best;
}

struct TagEntry0060d9b0 {
    char *obj;
    char pad4[0x14 - 4];
    char name[0x10];
    u16 w24;
    u8 b26;
    i8 b27;
    i8 b28;
    char pad29[3];
};

struct TagWorldInner0060d9b0 {
    char pad0[0x64];
    u32 f64;
    char pad68[0xd8 - 0x68];
    i8 b_d8;
};

struct TagWorld00637c00 {
    char pad0[0x12c];
    TagWorldInner0060d9b0 *p12c;
};

extern TagEntry0060d9b0 g_unk00ad0eb8[8];
extern i32 g_unk00ad1088;

struct Unklb1x_637_a70Info {
    i32 pad0[2];
    u64 f8;
};

extern "C" char *Player[];

void ClearTakeOverObjectSys(void) {
    memset(g_unk00ad0eb8, 0, 0x160);
    g_unk00ad1088 = 0;
}

extern i32 g_unk00ad1088;

// g_unk00ad0eb8 as the take-over store and restore passes see it.
struct TakeOverlb1x00637e50 {
    GameObject_s *object; // 0x00
    NUVEC position;       // 0x04
    i32 heading;          // 0x10
    char script_name[16]; // 0x14
    i16 character_id;     // 0x24
    u8 source_creature;   // 0x26
    u8 registered_level;  // 0x27
    u8 current_level;     // 0x28
    u8 hitpoints;         // 0x29
    u8 contact_index;     // 0x2a
    u8 pad2b;
};

#define takeoverobjects ((TakeOverlb1x00637e50 *)g_unk00ad0eb8)
extern i32 g_unk00933c3c;

struct Unk00637cf0Area {
    char pad0[0x108];
    u64 mask;
};
struct DOOR_s;
extern DOOR_s *Door_Last;
extern u64 CharacterMaskAll;
extern "C" i8 Area_CharIDInCurrentList(i32 character_id);

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060daa0(void) {
    i32 index;
    i32 level;
    u8 character_index;
    GameObject_s *object;
    if (netclient != 0) {
        return;
    }
    level = ((TagWorld00637c00 *)WORLD)->p12c->b_d8;
    for (index = 0; index < g_unk00ad1088; ++index) {
        object = takeoverobjects[index].object;
        if (object == NULL) {
            continue;
        }
        takeoverobjects[index].position = object->last_safe_position;
        takeoverobjects[index].heading = object->u246;
        if (object->p1158 != NULL && g_unk00933c3c != -1 && object->p1158->b9db == g_unk00933c3c && object->b24c != -1 &&
            (Unk00637cf0Area *)Door_Last != NULL && ((Unk00637cf0Area *)Door_Last)->mask != 0 &&
            (((Unk00637cf0Area *)Door_Last)->mask == CharacterMaskAll ||
             ((character_index = (u8)Area_CharIDInCurrentList((i16)object->type15b0)) < 63 &&
              (((Unk00637cf0Area *)Door_Last)->mask & ((u64)1 << character_index)) != 0))) {
            takeoverobjects[index].contact_index = takeoverobjects[index].object->b24c;
        } else {
            takeoverobjects[index].contact_index = 0xff;
        }
        takeoverobjects[index].hitpoints = takeoverobjects[index].object->current_hp;
        if (takeoverobjects[index].hitpoints == 0 && takeoverobjects[index].object->hitpoints != 0) {
            takeoverobjects[index].hitpoints = takeoverobjects[index].object->hitpoints;
        }
        takeoverobjects[index].current_level = (u8)level;
    }
}

#define takeoverobjects ((TakeOverlb1x00637e50 *)g_unk00ad0eb8)
struct GameObject_s;
struct nuvec_s;

static void TagGetPoint(GameObject_s *object, nuvec_s *point, f32 height) {
    f32 lower;
    point->x = object->v80.x;
    point->z = object->v80.z;
    lower = object->collision_min.y;
    point->y = lower + (object->collision_max.y - lower) * height;
}

// from saga-pc legoapi/tagging.cpp
void Tag_ResetTransfers(void) {
    Tag_Transfer[0].elapsed = Tag_TransferResetTimer;
    Tag_Transfer[1].elapsed = Tag_TransferResetTimer;
}

struct TagObjDef {
    u8 pad0[0xf8 - 0x0];
    u32 flags;
};

struct TagObjInner {
    char pad0[0x24];
    TagObjDef *def;
};

struct TagObjList {
    char pad0[0xc];
    i32 *entries;
};

struct TagObj {
    char pad0[0x50];
    TagObjList *list;
    TagObjInner *inner;
};

struct Unk006380a0Entry {
    void *src;
    nuvec_s pts[3];
    f32 r[3];
    f32 f34;
};

extern Unk006380a0Entry g_unk00ad1018[2];

struct Unk0060de50Src {
    char pad0[0x80];
    f32 f80;
    char pad84[4];
    f32 f88;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[8];
    f32 f188;
};

struct Unk0060de50Player {
    char pad0[0x24c];
    i8 b24c;
};

void FUN_0060de50(Unk0060de50Src *s, Unk0060de50Player *p) {
    if (g_unk00ad1090 & 2) {
        if (p->b24c == 0 || p->b24c == 1) {
            g_unk00ad1018[p->b24c].src = s;
            g_unk00ad1018[p->b24c].f34 = 0.0f;
            for (i32 i = 0; i < 3; i++) {
                g_unk00ad1018[p->b24c].r[i] = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.4f + 0.4f);
                f32 r = g_unk00ad1018[p->b24c].r[i];
                nuvec_s *pt = &g_unk00ad1018[p->b24c].pts[i];
                pt->x = s->f80;
                pt->z = s->f88;
                f32 a = s->f17c;
                pt->y = a + (s->f188 - a) * r;
            }
        }
    }
}

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  NUMTX *particle_orientation);
extern "C" f32 FRAMETIME;

static inline void TagGetPoint(char *obj, NUVEC *out, f32 fraction) {
    out->x = *(f32 *)(obj + 0x80);
    out->z = *(f32 *)(obj + 0x88);
    f32 bottom = *(f32 *)(obj + 0x17c);
    out->y = (*(f32 *)(obj + 0x188) - bottom) * fraction + bottom;
}

// from saga-pc legoapi/tagging.cpp Tag_UpdateTransfers
void FUN_0060df70(i32 effect0, i32 effect1, i32 count) {
    f32 phase;
    TAG_TRANSFER *transfer = Tag_Transfer;
    for (i32 player = 0; player < 2; ++player, ++transfer) {
        if (Player[player] == 0) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        if (!(transfer->elapsed < Tag_TransferResetTimer)) {
            continue;
        }
        f64 t = transfer->elapsed + FRAMETIME;
        phase = t;
        transfer->elapsed = t;
        if (phase > Tag_TransferResetTimer) {
            transfer->elapsed = Tag_TransferResetTimer;
            continue;
        }
        phase = phase + phase;
        for (i32 particle = 0; particle < 3; ++particle) {
            NUVEC from;
            NUVEC to;
            TagGetPoint((char *)transfer->source, &from, transfer->height_fraction[particle]);
            TagGetPoint(Player[player], &to, transfer->height_fraction[particle]);
            if (particle == 1) {
                phase = NuSinApprox((i32)(phase * 16384.0));
            } else if (particle == 2) {
                phase = 1.0f - NuSinApprox((i32)(phase * 16384.0 + 16384.0));
            }
            to.x = from.x + (to.x - from.x) * phase;
            to.y = from.y + (to.y - from.y) * phase;
            f32 target_z = to.z;
            to.z = from.z + (target_z - from.z) * phase;
            if (particle == 1) {
                to.y += NuSinApprox((i32)(phase * 65536.0)) * (f64)0.005f;
            } else if (particle == 2) {
                to.y += NuSinApprox(0x4000 - (i32)(phase * -32768.0)) * (f64)0.01f;
            }
            AddVariableShotDebrisEffectTimed1(player == 0 ? effect0 : effect1, &to, count, FRAMETIME, 0, 0, 0);
            transfer->previous[particle] = to;
        }
    }
}

void FUN_005b5f40(char *obj, i32 type, i32 sfx);
extern i32 g_unk00933cac;
extern f32 g_unk00938258;
void PlayGruntSfx(GameObject_s *object);

struct Unk0060e1d0Inner {
    u8 pad0[0x60 - 0x0];
    f32 f60;
    u8 pad64[0x70 - 0x64];
    f32 f70;
};

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060e1d0(char *obj, char *target) {
    u16 a = qrand();
    f32 s = (f32)((f64)qrand() * 1.5259021893143654e-05 * 0.09f + 0.01f);
    *(f32 *)(obj + 0x68) = NuSinApprox(a) * s;
    *(f32 *)(obj + 0x70) = NuCosApprox(a) * s;
    FUN_005b5f40(obj, 0, -1);
    *(f32 *)(obj + 0x68) = 0.0f;
    *(u8 *)(obj + 0x9d5) |= 1;
    *(f32 *)(obj + 0x70) = 0.0f;
    *(char **)(obj + 0x1184) = target;
    *(i32 *)(*(char **)(obj + 0x1114) + 4) = 0;
    *(i32 *)(*(char **)(obj + 0x1114) + 8) = 0;
    f32 h = *(f32 *)(target + 0x194);
    if ((*(u32 *)(*(char **)(*(char **)(target + 0x54) + 0x24) + 0xf8) & 0x80000) && g_unk00933cac != -1 &&
        *(i8 *)(target + 0x9c5) == g_unk00933cac) {
        h += g_unk00938258;
        PlayGruntSfx((GameObject_s *)target);
    }
    h -= *(f32 *)(obj + 0x1a0);
    h += 0.1f;
    Unk0060e1d0Inner *c = *(Unk0060e1d0Inner **)(*(char **)(obj + 0x54) + 0x24);
    if (h > c->f70) {
        *(f32 *)(obj + 0x6c) = NuFsqrt((f32)(c->f60 * -2.0 * h));
    }
}

extern i32 g_unk00933cac;
extern i16 g_unk00934ad8;

// from lb1 gameapi/unk_00637650.cpp
i32 TagHasEntry(TagObj *obj) {
    if (g_unk00933cac != -1 && (obj->inner->def->flags & 0x80000) && g_unk00934ad8 != -1 && obj->list->entries[g_unk00934ad8] != 0) {
        return 1;
    }
    return 0;
}

extern i32 g_unk00933cac;
extern "C" void ReleaseTakeOver(GameObject_s *obj, i32 a);
extern "C" i32 LEGOCONTEXT_JUMP;
extern "C" void Hint_SetComplete(i32 id);
extern i32 g_unk009369ec;
i32 FUN_0060e3d0(char *obj, char *player);

// from lb1 gameapi/unk_00637650.cpp
void FUN_0060e4a0(char *obj, i32 flag) {
    if (g_unk00933cac != -1 && *(i8 *)(obj + 0x9c5) == g_unk00933cac) {
        i32 playing = 0;
        f32 *p = AnimPlaying((ANIMPACKET_s *)(obj + 8), *(i16 *)(obj + 0x9ba), 1, 0);
        if (p != 0) {
            f64 d = *p;
            if (AnimListFrame(*(CHARACTERMODEL_s **)(obj + 0x50), *(i16 *)(obj + 0x9ba), 0) <= d) {
                playing = 1;
            }
        }
        f32 t = FRAMETIME + *(f32 *)(obj + 0x980);
        *(f32 *)(obj + 0x980) = t;
        if ((t >= *(f32 *)(obj + 0x988) && (*(i8 *)(obj + 0x9c5) = -1, !(*(u32 *)(obj + 0x9cc) & 0x40))) || playing) {
            i32 idx = *(i8 *)(obj + 0x24c);
            *(u32 *)(obj + 0x9cc) |= 0x40;
            ReleaseTakeOver((GameObject_s *)obj, 1);
            if (idx != -1) {
                char *pl = (char *)Player[idx];
                if (pl != 0 && LEGOCONTEXT_JUMP != -1 && *(i8 *)(pl + 0x9c5) == LEGOCONTEXT_JUMP) {
                    i32 a = *(u16 *)(pl + 0x5a);
                    char *q = *(char **)(pl + 0x54);
                    *(f32 *)(pl + 0x68) = NuSinApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0x58);
                    *(f32 *)(pl + 0x70) = NuCosApprox(a) * *(f32 *)(*(char **)(q + 0x24) + 0x58);
                    *(f32 *)(pl + 0x12b4) = 0.0f;
                    Hint_SetComplete(g_unk009369ec);
                }
            }
        }
    } else if (*(u8 *)(obj + 0x9c5) == 0xff && flag != 0) {
        FUN_0060e3d0(obj, *(char **)(obj + 0x1140));
    }
}

extern i32 g_unk009369ec;
extern i32 g_unk009369e4;
extern i32 g_unk009369e8;

// from lb1 gameapi/unk_00637650.cpp
// Whether a player on a takeover can use the sound effect *sfx.
i32 FUN_0060e600(i16 *sfx) {
    for (i32 i = 0; i < 8; i++) {
        char *obj = (char *)Player[i];
        if (obj != 0 && (*(u8 *)(obj + 0x1fc) & 0x80) && *(i32 *)(obj + 0x1140) != 0) {
            char *info = *(char **)(obj + 0x54);
            if (*(u32 *)(info + 4) & 0x40000000) {
                char *data = *(char **)(info + 0x24);
                if ((*(u32 *)(data + 0xf8) & 0x80000) && *sfx == g_unk009369ec) {
                    return 1;
                }
                if ((*(u32 *)(data + 0xfc) & 0x4) &&
                    (*sfx == g_unk009369e4 || (*sfx == g_unk009369e8 && (*(u32 *)(data + 0xf0) & 0x4000000)))) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

struct CHARPLATFORM_s {
    nuhspecial_s special; // 0x00
    i16 object_id;        // 0x0c
    i16 platform_id;      // 0x0e
    GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
    nugscn_s *scene; // 0x00
    i32 platform_count;
    CHARPLATFORM_s platforms[1];
};

extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern "C" i32 CharIDFromName(char *name);
extern "C" void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/unk_00638f70.cpp
void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
    world->char_platform_sys = NULL;
    if (world->scn140 == NULL) {
        return;
    }

    NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
    if (parser == NULL) {
        return;
    }

    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buf104.void_ptr;
    world->char_platform_sys = system;
    system->scene = world->scn140;
    world->char_platform_sys->platform_count = 0;

    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0) {
            break;
        }
        if (NuStrICmp(parser->word_buf, "char_platform") != 0 || NuFParGetWord(parser) == 0) {
            continue;
        }

        system = world->char_platform_sys;
        CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
        platform->object_id = CharIDFromName(parser->word_buf);
        if (platform->object_id == -1 || NuFParGetWord(parser) == 0) {
            continue;
        }
        if (NuSpecialFind(world->scn140, &platform->special, parser->word_buf, 1) == 0) {
            continue;
        }

        platform->platform_id = -1;
        platform->object = NULL;
        world->char_platform_sys->platform_count++;
    }

    NuFParDestroy(parser);
    if (world->char_platform_sys->platform_count > 0) {
        world->buf104.addr =
            (world->buf104.addr + sizeof(CHARPLATFORMSYS_s) + (world->char_platform_sys->platform_count - 1) * sizeof(CHARPLATFORM_s) + 3) &
            ~3;
    } else {
        world->char_platform_sys = NULL;
    }
}

struct Unk639100Entry {
    char pad0[0xc];
    i16 id;
    i16 plat;
    GameObject_s *object;
};

struct Unk639100Sys {
    char pad0[4];
    i32 count;
    Unk639100Entry entries[1];
};

struct Unk639100Obj {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x1518 - 0x200];
    i16 plat;
    u8 pad151a[0x15b0 - 0x151a];
};

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
extern "C" i32 FindPlatInst(i32 instance);
extern "C" i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only);

// from lb1 gameapi/unk_00638f70.cpp
void FUN_0060e820(Unk639100Sys *sys) {
    if (sys != 0) {
        Unk639100Obj *o = (Unk639100Obj *)Obj;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
            if ((o->flags & 1) != 0) {
                o->plat = -1;
            }
        }
        i32 i = 0;
        if (i < sys->count) {
            Unk639100Entry *e = sys->entries;
            do {
                NuSpecialSetVisibility(e, 0);
                e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)e));
                e->object = 0;
                if (e->plat != -1) {
                    GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
                    if (g != 0) {
                        *(i16 *)((char *)g + 0x1518) = e->plat;
                        e->object = g;
                    }
                }
                i++;
                e++;
            } while (i < sys->count);
        }
    }
}

struct Unklb1x00638420Inner {
    char padb8[0xb8];
    f32 fb8;
    char padbc[0xc8 - 0xbc];
    f32 fc8;
};

struct Unk638900Ent {
    f32 x, m, y;
    f32 pad[13];
};

struct Unklb1x_638_900Tab {
    char pad0[0x14];
    i32 present[20];
};

struct Unklb1x_638_900World {
    char pad0[0x130];
    char *area;
    char pad134[0x2b04 - 0x134];
    char *items;
};
