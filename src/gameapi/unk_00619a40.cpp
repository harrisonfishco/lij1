// gameapi/unk_00619a40.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdlib.h>
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Slot00ad1c60 {
    u8 active;
    char pad1[0xf];
    void *ptr;
    char pad14[0xc];
};

extern Slot00ad1c60 g_unk00ad1c60[1];

Slot00ad1c60 *Unk_00619a40(void *p) {
    if (!p) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (g_unk00ad1c60[i].active && g_unk00ad1c60[i].ptr == p) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

Slot00ad1c60 *Unk_00619ac0() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk00ad1c60[i].active) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

struct Unk00ad1c60 {
    char active;
    char pad1[7];
    void *p[2];
    char pad2[16];
};

Unk00ad1c60 *SuperCarry_FindCoopCarryByObj(void *key) {
    if (!key) {
        return 0;
    }
    for (i32 i = 0; i < 1; i++) {
        if (((Unk00ad1c60 *)g_unk00ad1c60)[i].active &&
            (((Unk00ad1c60 *)g_unk00ad1c60)[i].p[0] == key || ((Unk00ad1c60 *)g_unk00ad1c60)[i].p[1] == key)) {
            return &((Unk00ad1c60 *)g_unk00ad1c60)[i];
        }
    }
    return 0;
}
struct GameObject_s;

extern "C" i32 ObjLandReady(GameObject_s *obj);
extern i32 (*g_unk00ad1c80)(char *);

struct Unk00619af0Slot {
    u8 active;
    u8 b1;
    char pad2[2];
    f32 f4;
    void *p[2];
    i32 f10;
    char pad14[0xc];
};

#define g_slots ((Unk00619af0Slot *)g_unk00ad1c60)

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
extern f32 g_unklb1x009ca98c;
extern i32 g_unk00ad1c84;
extern u32 ClimbTypes[][7];

extern "C" void NewTerrPlatformsOff(void);

extern "C" i32 ShadowInfo(void);

extern "C" i32 EShadowInfo(void);

extern "C" f32 GameShadow(struct GameObject_s *object, struct nuvec_s *position, f32 probe_height, i32 terrain_mask);
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;
extern i32 g_unklb1x00960e14;

struct Unk619dc0Mtx {
    u32 w[16];
};

extern Unk619dc0Mtx g_unk0093b890;

char *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter, u32 mask, void *only);

extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

void Plug_MakeDrawMtx(void *plug, void *matrix);

i32 Plug_Plug(void *p, i32 a, i32 b);

extern "C" void Hint_SetComplete(i32 id);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct GIZMOBLOWUP_s;

void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 vis);

void GizmoBlowUp_AddEffects(char *a, char *b, i32 c, i32 d, i32 e);

static i32 FUN_00619dc0(f32 *from, char *inner, char *pos, u16 rot, char flag) {
    f32 dist;
    f32 a[3];
    f32 c[3];
    char *hit = Plug_FindNearest(*(void **)(((char *)WORLD) + 0x52f8), (nuvec_s *)pos, &dist, 1, *(u16 *)(inner + 0xaa), 0);
    if (hit != 0 && dist < *(f32 *)(hit + 0x40) * *(f32 *)(hit + 0x40)) {
        if (from != 0) {
            i32 i;
            a[0] = from[0];
            a[1] = from[1] + (f64)0.1f;
            a[2] = from[2];
            i = 0;
            if (g_unk009383b8 > 0) {
                do {
                    f32 t = (f32)i / (g_unk009383b8 - 1);
                    c[0] = t * (*(f32 *)(hit + 0x10) - a[0]) + a[0];
                    c[1] = a[1] + t * (*(f32 *)(hit + 0x14) - a[1]);
                    c[2] = a[2] + (*(f32 *)(hit + 0x18) - a[2]) * t;
                    AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + g_unk009383bc[i] * 0x14),
                                                (nuvec_s *)c, 1, 0, 0);
                    AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + g_unk009383bc[i] * 0x14),
                                                (nuvec_s *)a, 1, 0, 0);
                    i++;
                } while (i < g_unk009383b8);
            }
        }
        Plug_MakeDrawMtx(hit, inner);
        Plug_Plug(hit, 0, *(u16 *)(inner + 0xaa));
        *(i32 *)(hit + 0x28) = (inner - *(char **)(((char *)WORLD) + 0x5230)) / 300;
        Hint_SetComplete(g_unklb1x00960e14);
        GizmoBlowUp_AddEffects(hit + 0x10, inner, 0, 3, 0);
        GameAudio_PlaySfx(0x51, (nuvec_s *)(hit + 0x10), 0, 0);
        if (*(u8 *)(hit + 0x26) & 8) {
            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
        } else {
            GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 0);
        }
        *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x10010000;
        return 1;
    }
    if (flag == 0) {
        if (g_unk00938980 != 0) {
            NuMtxSetRotationY((numtx_s *)inner, rot);
            *(u16 *)(inner + 0xf6) = rot;
        } else {
            *(Unk619dc0Mtx *)inner = g_unk0093b890;
        }
        NuMtxTranslate((numtx_s *)inner, (nuvec_s *)pos);
        *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x800000;
        GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
        *(u32 *)(inner + 0xa0) |= 0x10000;
    }
    return 0;
}
struct nuhspecial_s;
struct numtx_s;

extern "C" int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 GizmoBlowupBlowup(void *blowup, i32 effects, i32 hit_type, i32 a, void *b, i32 c);

void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
struct GIZMOBLOWUP_s;
struct GameObject_s;

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.

// from lb1 gameapi/unk_00619a40.cpp
static i32 FUN_00619af0(void *key) {
    i32 i;
    i32 which;
    for (i = 0; i < 1; i++) {
        if (g_slots[i].active) {
            if (g_slots[i].p[0] == key) {
                which = 0;
                goto found;
            }
            if (g_slots[i].p[1] == key) {
                which = 1;
                goto found;
            }
        }
    }
    return 0;
found:
    g_slots[i].p[which] = 0;
    g_slots[i].b1 = 0;
    if (g_slots[i].p[which == 0] == 0) {
        g_slots[i].active = 0;
        g_slots[i].f4 = 0.0f;
        g_slots[i].f10 = 0;
    }
    return 1;
}

extern "C" i32 RotDiff(u16 current, u16 target);

// from lb1 gameapi/unk_00642690.cpp
u32 FUN_00619b80(char *obj, void *special, u16 target, f32 *out, f32 *out2, i16 *rot, f32 *size) {
    nuvec_s mn;
    nuvec_s mx;
    nuvec_s d;
    if (out == 0 || out2 == 0 || rot == 0 || size == 0) {
        return 0;
    }
    NuSpecialGetBounds(special, &mn, &mx);
    i32 raw = RotDiff(*(u16 *)(obj + 0x5a), target);
    i32 diff = abs(raw);
    if (diff < 0x2000) {
        *rot = 0;
    } else if (diff > 0x6000) {
        *rot = (i16)0x8000;
    } else {
        u16 r = raw < 0 ? 0xc000 : 0x4000;
        *rot = r;
    }
    NuVecSub(&d, &mx, &mn);
    i16 s = *(i16 *)(obj + 0x9b6);
    if (s == 0x4000 || s == -0x4000) {
        if (d.x * (f64)0.8f > d.z) {
            *(i16 *)(obj + 0x9b6) = s + 0x4000;
        }
    } else if (d.z * (f64)0.8f > d.x) {
        *(i16 *)(obj + 0x9b6) = s + 0x4000;
    }
    if (*rot == 0) {
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = -mn.z;
        *size = NuFabs(mn.z) + NuFabs(mx.z);
    } else if (*rot == -0x8000) {
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = mx.z;
        *size = NuFabs(mn.z) + NuFabs(mx.z);
    } else if (*rot == -0x4000) {
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = mx.x;
        *size = NuFabs(mn.x) + NuFabs(mx.x);
    } else {
        *rot = 0x4000;
        out[0] = 0.0f;
        out[1] = -mn.y;
        out[2] = -mn.x;
        *size = NuFabs(mn.x) + NuFabs(mx.x);
    }
    out2[0] = out[0];
    out2[1] = (mx.y - mn.y) * 0.5 + out[1];
    out2[2] = out[2];
    return target;
}

i32 Unk_InlineUser_00619af0(void *key) {
    return FUN_00619af0(key);
}

i32 FUN_0061a3b0(char *obj) {
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    char *special = *(char **)(*(char **)(obj + 0x228) + 0xb0) + 0x30;
    NuSpecialGetBounds(special, &mn, &mx);
    PCByteCopy(m, obj, 0x40);
    f32 y = *(f32 *)(obj + 0xe0) + mn.y;
    m[13] -= y;
    NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
    return 0;
}

void FUN_0061a420(char *obj) {
    char *inner = *(char **)(obj + 0x228);
    i32 layer = -1;
    i32 info = 0;
    char *pos;
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unklb1x009ca98c, -1) != 2000000.0) {
        info = ShadowInfo();
        layer = EShadowInfo();
    }
    if ((*(u32 *)(obj + 0x148) & 0x10) || ((u32)info <= 0x1f && (ClimbTypes[info][0] & 0x1001)) || layer == 3 || layer == 6) {
        *(f32 *)(inner + 0xdc) = 5.0f;
        *(u32 *)(inner + 0xa0) |= 0x800000;
        FUN_00619dc0(0, inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
        GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
        GizmoBlowUp_AddEffects(pos, inner, 1, 3, 0);
        GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
        return;
    }
    if (g_unk00ad1c84 == 0 && !(*(u8 *)(inner + 0xa8) & 4) && !(*(u32 *)(inner + 0xa0) & 0x40000000)) {
        FUN_00619dc0((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
        return;
    }
    FUN_00619dc0((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
    if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad1c84 != 0) {
        GizmoBlowUp_AddEffects(pos, inner, 0, 0xf, 0);
    }
}

extern u16 g_unk009389ac;
extern u16 g_unk009389b0;

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061aa70(char *obj, void *m, nuvec_s *out) {
    nuvec_s v;
    nuvec_s mn;
    nuvec_s mx;
    nuvec_s d;
    NuVecRotateY(out, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
    NuSpecialGetBounds((char *)*(char **)(*(char **)(obj + 0x9a8) + 0xb0) + 0x30, &mn, &mx);
    NuVecSub(&d, &mx, &mn);
    i32 deg;
    if ((d.x + d.z) * (f64)0.1f > d.y) {
        deg = g_unk009389ac;
    } else {
        deg = g_unk009389b0;
    }
    NuVecScale(&d, &d, 0.5f);
    u16 s9ca = *(u16 *)(obj + 0x9b6);
    mn.x = -d.x;
    mn.y = -d.y;
    mn.z = -d.z;
    mx.x = d.x;
    mx.y = d.y;
    mx.z = d.z;
    if (s9ca == 0) {
        NuMtxSetRotationX((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
        NuVecMtxTransform(&v, &mx, (numtx_s *)m);
        NuVecSub(&v, &v, &mx);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246));
        NuVecAdd(out, out, &v);
    } else if (s9ca == 0x4000) {
        NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
        mn.y = mx.y;
        NuVecMtxTransform(&v, &mn, (numtx_s *)m);
        NuVecSub(&v, &v, &mn);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0xc000);
        NuVecAdd(out, out, &v);
    } else if (s9ca == 0x8000) {
        NuMtxSetRotationX((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
        mn.y = mx.y;
        NuVecMtxTransform(&v, &mn, (numtx_s *)m);
        NuVecSub(&v, &v, &mn);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x8000);
        NuVecAdd(out, out, &v);
    } else {
        NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
        NuVecMtxTransform(&v, &mx, (numtx_s *)m);
        NuVecSub(&v, &v, &mx);
        NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x4000);
        NuVecAdd(out, out, &v);
    }
    NuMtxRotateY((numtx_s *)m, s9ca);
}

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061ace0(char *obj, f32 *out, f32 offset) {
    char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
    i32 a = *(signed char *)(p + 0x190);
    if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
        u32 *s = (u32 *)(obj + 0xbb0 + (a << 6));
        ((u32 *)out)[0] = s[0];
        ((u32 *)out)[1] = s[1];
        ((u32 *)out)[2] = s[2];
        i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x191);
        if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
            char *t = obj + (b << 6);
            out[0] = (*(f32 *)(t + 0xbb0) - out[0]) * 0.5 + out[0];
            out[1] = (*(f32 *)(t + 0xbb4) - out[1]) * 0.5 + out[1];
            out[2] = (*(f32 *)(t + 0xbb8) - out[2]) * 0.5 + out[2];
        }
    } else {
        ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
        ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
        ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
    }
    if (offset != 0.0f) {
        out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
        out[2] = NuCosApprox(*(u16 *)(obj + 0x246)) * offset + out[2];
    }
}

struct nuvec_s;

void FUN_0061adf0(char *obj, f32 *out, f32 *add) {
    f32 v[3];
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
    FUN_0061ace0(obj, out, 0.0f);
    if (g_unk00938980 != 0) {
        if (add != 0) {
            NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x958), *(u16 *)(obj + 0x246));
            NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
        }
        NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
        NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
    }
}
struct GameObject_s;

struct ADDPART_s {
    u32 w[0x36];
};

i32 FUN_0061b520(char *obj, i32 flag) {
    if (g_unk00ad1c80 != 0 && g_unk00ad1c80(obj) != 0 && (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
        if (flag == 0 || (*(u8 *)(obj + 0x24d) != 0 && ObjLandReady((GameObject_s *)obj) != 0)) {
            return 1;
        }
    }
    return 0;
}

extern i32 LEGOCONTEXT_SUPERCARRY;
extern "C" i32 PLAYERCOUNT;

struct Unk644650Gizmo {
    char pad0[0xa0];
    u32 f_a0;
};

struct Unk644650Player {
    u8 pad0[0x1fc - 0x0];
    u32 flags;
    u8 pad200[0x9a8 - 0x200];
    Unk644650Gizmo *gizmo;
    u8 pad9ac[0x9c5 - 0x9ac];
    i8 b9c5;
};

extern "C" GameObject_s *Player[8];

// from lb1 gameapi/unk_00642690.cpp
void FUN_0061b610(struct CreditsObj_s *obj) {
    if (LEGOCONTEXT_SUPERCARRY != -1) {
        for (i32 i = 0; i < PLAYERCOUNT; i++) {
            Unk644650Player *p = (Unk644650Player *)Player[i];
            if (p != 0 && (p->flags & 1) != 0 && (p->flags & 0x1000) != 0 && p->b9c5 == LEGOCONTEXT_SUPERCARRY) {
                if (p->gizmo != 0) {
                    p->gizmo->f_a0 &= ~0x20000000;
                    p->gizmo->f_a0 &= ~0x40000000;
                    p->gizmo->f_a0 |= 0x800000;
                    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)p->gizmo, 1);
                }
                p->b9c5 = -1;
            }
        }
    }
}

struct Unk00ad1080 {
    u8 active;
    u8 busy;
    u8 pad2[2];
    f32 f4;
    GameObject_s *p[2];
    void *blowup;
    nuvec_s position;
};

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

static i32 SuperCarry_Walk(GameObject_s *obj, u16 angle, f32 speed) {
    OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(angle) * speed;
    OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(angle) * speed;
    return 0;
}

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
extern i16 LEGOACT_SUPERCARRY_WALK;

// from lb1 gameapi/unk_00642690.cpp
i32 FUN_0061be20(GameObject_s *obj, f32 speed, u16 target) {
    Unk00ad1080 *s = (Unk00ad1080 *)(SuperCarry_FindCoopCarryByObj((GameObject_s *)obj));
    OF(obj, nuvec_s, 0x13a4).x = 0.0f;
    OF(obj, nuvec_s, 0x13a4).z = 0.0f;
    if (s != NULL) {
        if (s->busy == 0) {
            OF(obj, nuvec_s, 0x13a4).x = 0.0f;
            OF(obj, nuvec_s, 0x13a4).y = 0.0f;
            OF(obj, nuvec_s, 0x13a4).z = 0.0f;
        } else {
            i32 k = obj != s->p[0];
            f32 half;
            f32 dist;
            nuvec_s d;
            if (OF(obj, u8, 0x1fc) & 0x80) {
                dist = NuFabs(NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80), (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d));
                NuAtan2D(-d.x, -d.z);
                half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
                if (speed > 0.0f) {
                    if (dist > s->f4 + 0.12f) {
                        return SuperCarry_Walk(obj, NuAtan2D(-d.x, -d.z), half);
                    } else if (s->f4 + 0.1f > dist) {
                        return SuperCarry_Walk(obj, NuAtan2D(d.x, d.z), half);
                    } else {
                        OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(OF(obj, GAMEPAD_s *, 0x1114)->input_angle) * half;
                        OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(OF(obj, GAMEPAD_s *, 0x1114)->input_angle) * half;
                        return 0;
                    }
                } else {
                    OF(obj, nuvec_s, 0x13a4).x = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).y = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).z = 0.0f;
                }
            } else {
                GameObject_s *other = (GameObject_s *)s->p[k == 0];
                dist = NuFabs(NuVecDist((nuvec_s *)((char *)obj + 0x80), (nuvec_s *)((char *)other + 0x80), &d));
                half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
                if (dist > s->f4 + 0.12f) {
                    return SuperCarry_Walk(obj, NuAtan2D(-d.x, -d.z), half);
                } else if (s->f4 + 0.1f > dist) {
                    return SuperCarry_Walk(obj, NuAtan2D(d.x, d.z), half);
                } else if (OF(other, GAMEPAD_s *, 0x1114)->input_magnitude == 0.0f) {
                    OF(obj, nuvec_s, 0x13a4).x = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).y = 0.0f;
                    OF(obj, nuvec_s, 0x13a4).z = 0.0f;
                }
            }
            return 0;
        }
    }
    if (speed > 0.0f) {
        f32 spd;
        u16 a;
        if (OF(obj, u8, 0x9c3) == 3 && OF(obj, i16, 0x9ba) != -1 && OF(OF(obj, void *, 0x50), void **, 0xc)[OF(obj, i16, 0x9ba)] != NULL) {
            spd = AnimSpeedZ((CHARACTERMODEL_s *)OF(obj, void *, 0x50), OF(obj, i16, 0x9ba));
            if (spd <= 0.0f) {
                spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
            }
        } else if (OF(obj, u8, 0x9c3) == 3) {
            spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
        } else if (OF(obj, u8, 0x9c3) == 6) {
            if ((i16)LEGOACT_SUPERCARRY_WALK != 0 && OF(OF(obj, void *, 0x50), void **, 0xc)[(i16)LEGOACT_SUPERCARRY_WALK] != NULL) {
                spd = AnimSpeedZ((CHARACTERMODEL_s *)OF(obj, void *, 0x50), (i16)LEGOACT_SUPERCARRY_WALK);
            } else {
                spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0x58) * 0.5f;
            }
        } else {
            spd = 0.0f;
        }
        if ((OF(obj, u32, 0x9cc) & 0x800000) != 0 && OF(obj, void *, 0x994) != NULL) {
            a = target;
        } else {
            a = OF(obj, u16, 0x58);
        }
        if (spd > 0.0f) {
            OF(obj, nuvec_s, 0x13a4).x = NuSinApprox(a) * spd;
            OF(obj, nuvec_s, 0x13a4).z = NuCosApprox(a) * spd;
        }
    } else if (s != NULL && s->busy != 0 && !(OF(obj, u8, 0x1fc) & 0x80)) {
        void *other = s->p[obj == s->p[0]];
        if (OF(other, GAMEPAD_s *, 0x1114)->input_magnitude != 0.0f) {
            OF(obj, nuvec_s, 0x13a4) = OF(other, nuvec_s, 0x13a4);
        }
    }
    return 0;
}

extern "C" u16 SeekRot(u16 current, u16 target, f32 rate);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);

// from lb1 gameapi/unk_00642690.cpp
i32 FUN_0061c210(GameObject_s *obj, i32 target) {
    u8 mode = OF(obj, u8, 0x9c3);
    if (mode == 0) {
        OF(obj, u16, 0x246) = OF(obj, u16, 0x58) = SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 12.0f);
    } else if (mode == 5) {
        void *o = OF(obj, void *, 0x994);
        if (o != 0) {
            OF(obj, u16, 0x5a) = NuAtan2D(OF(o, f32, 0x80) - OF(obj, f32, 0x80), OF(o, f32, 0x88) - OF(obj, f32, 0x88));
        }
        OF(obj, u16, 0x246) = OF(obj, u16, 0x58) = SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 8.0f);
    } else {
        if (mode != 2 && mode != 3 && mode != 6) {
            return 1;
        }
        Unk00ad1080 *s = (Unk00ad1080 *)(SuperCarry_FindCoopCarryByObj((GameObject_s *)obj));
        if (s != 0) {
            if (s->busy == 0) {
                return 1;
            }
            u32 k = (obj != s->p[0]);
            nuvec_s d;
            NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80), (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d);
            i32 a = NuAtan2D(-d.x, -d.z);
            OF(obj, u16, 0x58) = (u16)a;
            if (OF(OF(obj, void *, 0x1114), f32, 0x28) > 0.0f) {
                OF(obj, u16, 0x58) = TurnRot(a, target, (i32)(OF(obj, f32, 0x97c) * 16384.0 * 8.0), 0);
            }
            OF(obj, u16, 0x246) = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
            OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
            return 0;
        }
        void *o;
        if ((OF(obj, u32, 0x9cc) & 0x800000) != 0 && (o = OF(obj, void *, 0x994)) != 0) {
            u16 a = NuAtan2D(OF(o, f32, 0x5c) - OF(obj, f32, 0x5c), OF(o, f32, 0x64) - OF(obj, f32, 0x64));
            OF(obj, u16, 0x58) = TurnRot(OF(obj, u16, 0x58), a, (i32)(OF(obj, f32, 0x97c) * 16384.0 * 8.0), 0);
            OF(obj, u16, 0x246) = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
            OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
            return 1;
        } else {
            if (OF(OF(obj, void *, 0x1114), f32, 0x28) > 0.0f) {
                OF(obj, u16, 0x58) = TurnRot(OF(obj, u16, 0x58), target, (i32)(OF(obj, f32, 0x97c) * 16384.0 * 8.0), 0);
            }
        }
        OF(obj, u16, 0x246) = SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
        OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
    }
    return 1;
}

// from lb1 gameapi/unk_00642690.cpp
i32 SuperCarry_Carrying(GameObject_s *object) {
    if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY) {
        if (object->b9d9 == 2 || object->b9d9 == 3 || object->b9d9 == 6) {
            return 1;
        }
    }
    return 0;
}

extern "C" ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a90270;

extern "C" struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

extern i32 g_unk00ad1c98;

i32 Unk_0061c540(void) {
    return g_unk00ad1c98 != 0;
}

struct GIZMOBLOWUPTYPE_s;

// from lb1 gameapi/unk_00642690.cpp
GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object, GIZMOBLOWUPTYPE_s *type) {
    if (LEGOCONTEXT_SUPERCARRY != -1 && object->b9db == LEGOCONTEXT_SUPERCARRY && type != 0) {
        // 0x9bc holds the carried blowup while super-carrying.
        GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
        if (blowup != 0 && blowup->type == type && object->b9d9 != 4 && object->b9d9 != 1) {
            return blowup;
        }
    }
    return 0;
}

void *AddPulseGameMsg(void *position, f32 intensity) {
    ADDGAMEMSG msg;
    msg = AddGameMsg_Default;
    msg.scale = 2.5f;
    msg.text = g_unk00a90270;
    msg.position = (nuvec_s *)position;
    msg.flags = 0x87;
    msg.b4f = 4;
    msg.alpha =
        (u8)(i32)((f32)(u8)(i32)(NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) * 2.0f * 65536.0f)) * 48.0 +
                                 80.0) *
                  intensity);
    return AddGameMsg(&msg);
}

struct Unk646ee0Obj {
    u8 pad0[0x16];
    u8 b16;
};

extern GIZMOBLOWUPTYPE_s *g_unk00ac939c;

// from lb1 gameapi/unk_00642690.cpp
i32 FUN_0061def0(Unk646ee0Obj *obj) {
    if (obj->b16 == 0) {
        i32 context = LEGOCONTEXT_SUPERCARRY;
        if (context != -1) {
            GIZMOBLOWUPTYPE_s *type = g_unk00ac939c;
            for (i32 i = 0; i < 8; i++) {
                GameObject_s *o = (GameObject_s *)Player[i];
                if (o != NULL && (o->b1fc & 0x80) && o->b9db == context && SuperCarry_CarryingType(o, type) == NULL) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
