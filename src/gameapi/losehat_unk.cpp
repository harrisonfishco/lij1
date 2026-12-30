// gameapi/losehat_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 NuAngSub(i32 a, i32 b);

void PartRandomizeSeedsUnk(char *p);

void FUN_00490920(char *p) {
    *(u32 *)(p + 0x10c) |= 0x80;
    PartRandomizeSeedsUnk(p);
    i32 ang = NuAngSub(0xa000, qrand() / 4);
    f32 *v = (f32 *)(p + 0x80);
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
    f64 q = 0.25;
    ((f32 *)(p + 0x80))[0] *= q;
    *(u32 *)(p + 0x1c0) = 0;
    *(f32 *)(p + 0x88) *= q;
    *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}

struct HatPartDraw {
    u8 pad0[0x30];
    nuvec_s pos; // 0x30
    u8 pad3c[0x148 - 0x3c];
    u32 flags;    // 0x148
    u32 hasLight; // 0x14c
    u8 special[0x21a - 0x150];
    u8 f21a;
};

extern "C" i32 PartDraw_Flickerer(PART_s *part);
extern "C" PART_s *Part;
void SetLevelLights(void *set, f32 scale);
extern f32 g_unk00938994[];
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern i32 g_unk0093620c;
struct GAMECAMERA_s;
extern "C" GAMECAMERA_s *GameCam;

// from lb1 gameapi/losehat_unk.cpp
// Part draw callback: lights the part, draws its special, and draws the
// level object marker rotating beside it.
i32 FUN_00490e00(HatPartDraw *p) {
    numtx_s m;
    f32 sign;
    i32 r = PartDraw_Flickerer((PART_s *)p);
    if (r != 0 && (p->flags & 2) != 0 && (p->f21a & 0x20) != 0) {
        p->flags &= ~0x200;
        if (p->hasLight != 0) {
            u16 t;
            u32 idx = (u32)((char *)p - ((char *)Part)) / 0x250;
            m = *(numtx_s *)p;
            SetLevelLights(WORLD->rtl_set, g_unk00938994[(i32)(idx & 3)]);
            if (NuSpecialDrawAt((nuhspecial_s *)p->special, &m) != 0) {
                p->flags |= 0x600;
                if (g_unk0093620c != -1 && WORLD->lev_objs[g_unk0093620c].active != 0) {
                    sign = (idx & 1) ? 1.0f : -1.0f;
                    t = (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0);
                    i32 ang = (i32)((((i32)(idx & 3) << 14) - t) * sign);
                    NuMtxSetRotationZ(&m, ang);
                    NuMtxMulR(&m, &m, (numtx_s *)((u8 *)GameCam + 0xb8));
                    NuMtxTranslate(&m, &p->pos);
                    NuSpecialDrawAt(&WORLD->lev_objs[g_unk0093620c].special, &m);
                }
            }
            SetLevelLights(WORLD->rtl_set, 1.0f);
        }
        r = 0;
    }
    return r;
}

struct HatPartView {
    char pad0[0x100];
    f32 f100;
    char pad104[0x240 - 0x104];
    u32 f240;
};

struct HatObjView {
    u8 pad0[0x8 - 0x0];
    char packet[0x50 - 8];
    void *model;
    u8 pad54[0x98c - 0x54];
    f32 timer;
    u8 pad990[0x9bc - 0x990];
    HatPartView *part;
    u8 pad9c0[0x9d0 - 0x9c0];
    short anim;
    u8 pad9d2[0x9d8 - 0x9d2];
    unsigned char flag;
    u8 pad9d9[0x9db - 0x9d9];
    signed char slot;
    u8 pad9dc[0x14d8 - 0x9dc];
    u32 f14d8;
};

struct HatAddPart {
    void *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc_0;
    u32 padc_1;
    f32 f14;
    f32 f18;
    f32 gravity;
    u32 pad20;
    char *special;
    u32 pad28;
    u32 flags;
    u32 pad30_0;
    u32 pad30_1;
    u32 pad30_2;
    void (*f3c)(void *);
    void (*f40)(void *);
    u32 pad44;
    void (*f48)(void *);
    u32 pad4c;
    void (*f50)(void *);
    u32 pad54;
    void (*f58)(void *);
    u32 pad5c_0;
    u32 pad5c_1;
    u32 pad5c_2;
    u32 pad5c_3;
    u32 pad5c_4;
    u32 pad5c_5;
    u32 pad5c_6;
    u32 pad5c_7;
    u32 pad5c_8;
    u32 pad5c_9;
    u32 pad5c_10;
    u32 pad5c_11;
    u32 pad5c_12;
    u32 pad5c_13;
    u32 pad5c_14;
    u32 pad5c_15;
    f32 time_step;
    u32 owner_byte;
    u32 pada4_0;
    u32 pada4_1;
    u32 pada4_2;
    u32 pada4_3;
    u32 pada4_4;
    u32 pada4_5;
    u32 pada4_6;
    u32 pada4_7;
    u32 pada4_8;
    u32 pada4_9;
    u32 pada4_10;
    u32 pada4_11;
    u8 fd4;
    u8 padd5a;
    u8 padd5b;
    u8 padd5c;
};

extern "C" AddPartParams Default_ADDPART;
extern "C" f32 FRAMETIME;
void FUN_004909c0(void *);
extern "C" void PartStop_Flickerer(PART_s *part);
i32 FUN_00490e00(HatPartDraw *p);
extern "C" void PartImpact_Brick(PART_s *part);
extern "C" void PartCollide_3D(PART_s *part);
PART_s *AddPart(AddPartParams *p);

// from lb1 gameapi/losehat_unk.cpp
void Unk00491050(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
    HatObjView *o = (HatObjView *)object;
    nuvec_s dir;
    if (mtx == 0 || o == 0 || o->f14d8 == 0) {
        return;
    }
    if (vel == 0) {
        dir.z = 0.0f;
        dir.x = 0.0f;
        dir.y = 1.0f;
        NuVecRotateZ(&dir, &dir, qrand());
        NuVecRotateX(&dir, &dir, qrand());
        vel = &dir;
    }
    HatAddPart params = (*(HatAddPart *)&Default_ADDPART);
    params.f14 = 0.1f;
    params.f18 = 0.1f;
    params.gravity = -5.0f;
    params.matrix = mtx;
    params.velocity = vel;
    params.flags = 0x42d2;
    params.special = *(char **)(o->f14d8 + 0x24) + 0x14;
    params.time_step = FRAMETIME;
    params.f48 = (void (*)(void *))FUN_004909c0;
    params.owner_byte = *(u8 *)((char *)o + 0x259);
    params.fd4 = 0x22;
    params.f50 = ((void (*)(void *))PartStop_Flickerer);
    params.f58 = (void (*)(void *))FUN_00490e00;
    params.f3c = ((void (*)(void *))PartImpact_Brick);
    params.f40 = (void (*)(void *))PartCollide_3D;
    char *r = (char *)AddPart((AddPartParams *)&params);
    if (r != 0) {
        *(u32 *)(r + 0x240) = o->f14d8;
    }
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_00491370(i32 angle) {
    return NuSinApprox(angle);
}

extern u32 g_unk009207e0;

// TCS layout, from saga-pc nu2api/nuwin32/d3dCore.h; only the custom aspect is
// kept.
struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x630];       // 0x000
    f32 custom_aspect;     // 0x630

    f32 GetActiveAspect();
};

// 0: 4:3, 1: 16:9, 2: 16:10, 3: custom.
f32 PC_DEVICE_BACKEND::GetActiveAspect() {
    switch (g_unk009207e0) {
        case 0:
            return 4.0f / 3.0f;
        case 1:
            return 16.0f / 9.0f;
        case 2:
            return 1.6f;
        case 3:
            return custom_aspect;
        default:
            return 4.0f / 3.0f;
    }
}
