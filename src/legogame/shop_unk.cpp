// legogame/shop_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/legogame/leveldata_unk.h"

struct NUANGVEC {
    i32 x;
    i32 y;
    i32 z;
};

extern "C" void PlaySfx(char *name, nuvec_s *pos);

extern "C" void GameCam_HitJudder(void);

extern "C" void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flag);

struct ShopArg {
    u8 pad0[0x532c - 0x0];
    char *p;
};

struct ShopSub {
    char pad0[0x1334];
    i32 mode;
};

struct Unk004e59a0Ent {
    i16 id;
    u8 b2;
    char pad3[5];
    u32 f8;
};

void Shop_BuyCheatFx() {
    PlaySfx("Shop_BuyCheat", 0);
    GameCam_HitJudder();
    NewRumbleAllPlayers(0.0f, 0.0f, 2, 1);
}

struct ShopSrc {
    u16 a;
    char pad2[2];
    u32 b;
    char pad8[0x1c - 8];
};

struct ShopDst {
    char pad0[0x60];
    u16 a;
    char pad62[2];
    u32 b;
    char pad68[0x74 - 0x68];
};

struct ShopObj {
    u8 pad0[0xb40 - 0x0];
    ShopDst *dst;
};

extern "C" i32 NuAtan2D(f32 dx, f32 dy);

extern "C" struct nugspline_s *NuSplineFind(struct nugscn_s *scene, char *name);

struct Unklb1x_4e5_b70Spline {
    i16 count;
    char pad2[6];
    nuvec_s *pts;
};

struct Unklb1x_4e5_b70Shop {
    char pad0[0xc90];
    Unklb1x_4e5_b70Spline *top;
    Unklb1x_4e5_b70Spline *bottom;
    Unklb1x_4e5_b70Spline *codes;
    char padc9c[0xfc0 - 0xc9c];
    nuvec_s shelf_pos[6];
    nuvec_s sub_pos[7];
    char pad105c[0x13f4 - 0x105c];
    u16 angle;
};

extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);

struct ShopCheatData {
    char pad0[4];
    i16 *text;
    u64 flags;
};

struct ShopCheat {
    ShopCheatData *data;
    u32 price;
    char pad8[7];
    i8 area;
    char *name;
    i16 *desc;
    char pad18;
    i8 brick;
    char pad1a[2];
};

struct ShopCheatSystem {
    ShopCheat *cheats;
    i32 count;
};

struct ShopListItem {
    char pad0[0x40];
    char name[0x20];
    u16 id;
    u8 type;
    u8 unlocked;
    u32 price;
    char special[0xc];
};

// from lb1 legogame/shop_unk.cpp
static void FUN_004ec060(struct nugscn_s *scene, char *name, i32 count, struct nugspline_s **out, u16 *angle) {
    *out = NuSplineFind(scene, name);
    if (*out != 0) {
        if (((Unklb1x_4e5_b70Spline *)*out)->count != count) {
            *out = 0;
            return;
        }
        nuvec_s *pts = ((Unklb1x_4e5_b70Spline *)*out)->pts;
        *angle = NuAtan2D(pts[5].x - pts[0].x, pts[5].z - pts[0].z) - 0x4000;
    }
}

void Unk_InlineUser_004ec060(struct nugscn_s *scene, char *name, i32 count, struct nugspline_s **out, u16 *angle) {
    FUN_004ec060(scene, name, count, out, angle);
    FUN_004ec060(scene, name, count, out + 1, angle + 1);
}

void FUN_004ec7f0(char *obj) {
    char *sp = obj + 0x104;
    void *spline;
    for (char c = 'a'; c <= 'z'; c++, sp += 12) {
        char name[16];
        memset(name, 0, sizeof(name));
        NuSPrintf(name, "shop_%c", c);
        if (NuSpecialFind(WORLD->scn140, (nuhspecial_s *)sp, name, 1)) {
            NuSpecialSetVisibility(sp, 0);
        }
    }
    sp = obj + 0x23c;
    for (char c = '0'; c <= '9'; c++, sp += 12) {
        char name[16];
        memset(name, 0, sizeof(name));
        NuSPrintf(name, "shop_%c", c);
        if (NuSpecialFind(WORLD->scn140, (nuhspecial_s *)sp, name, 1)) {
            NuSpecialSetVisibility(sp, 0);
        }
    }
    spline = NuSplineFind(WORLD->scn140, "codes_spline");
    *(void **)(obj + 0xfc) = spline;
    if (spline != 0) {
        if (*(i16 *)spline != 6) {
            *(void **)(obj + 0xfc) = 0;
        } else {
            f32 *pts = *(f32 **)((char *)spline + 8);
            *(i16 *)(obj + 0x2b4) = NuAtan2D(pts[15] - pts[0], pts[17] - pts[2]) - 0x4000;
        }
    }
    WORLDINFO_s *world = WORLD;
    *(void **)(obj + 0x100) = NuSplineFind(world->scn140, "codes_cam");
}

void FUN_004ec9e0(char *obj) {
    char *sp = obj + 0x84;
    for (char c = '0'; c <= '9'; c++, sp += 0xc) {
        char name[16];
        memset(name, 0, sizeof(name));
        NuSPrintf(name, "cutscene_%c", c);
        if (NuSpecialFind(WORLD->scn140, (nuhspecial_s *)sp, name, 1)) {
            NuSpecialSetVisibility(sp, 0);
        }
    }
}

struct Unk004ecaa0Shop {
    u8 pad0[0x11c0 - 0x0];
    char *cheat_name;
    f32 cheat_timer;
};

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern f32 HubEpisodeTitleY;
extern f32 HubEpisodeSubtitleY;
extern "C" f32 FRAMETIME;

// from lb1 legogame/shop_unk.cpp
void Unk004ecaa0() {
    Unk004ecaa0Shop *s = (Unk004ecaa0Shop *)WORLD->shop;
    if (s != 0 && s->cheat_timer > 0.0f) {
        if (s->cheat_name != 0 && s->cheat_timer < 3.1499998569488525 && NuFmod(s->cheat_timer, 0.35f) < 0.175f) {
            SmartTextEx(s->cheat_name, 0.0f, (f32)((HubEpisodeTitleY + HubEpisodeSubtitleY) * 0.5), 1.0f, 0.8f, 0.8f, 0.8f, 0, 0, 255, 0,
                        1.7f, 1, 0, 0, 128);
        }
        s->cheat_timer -= FRAMETIME;
    }
}

struct Unklb1x004e68c0Shop {
    char pad0[0x1320];
    char *cheat_name;
    f32 cheat_timer;
};

struct Unklb1x_4e7_0a0V3 {
    u32 x, y, z;
};

struct ShopRecord {
    char name[0x40];
    char special_name[0x20];
    u16 id;
    u8 type;
    u8 unlocked;
    i32 price;
    Unklb1x_4e7_0a0V3 special;
};

struct ShopData {
    u8 pad0[0x2c - 0x0];
    Unklb1x_4e7_0a0V3 letters[(0x628 - 0x104) / 0xc];
    u8 pad548[0x550 - 0x548];
    i32 cheat_count;                   // 0x550
    Unklb1x_4e5_b70Spline *characters; // 0x554
    void *character_cam;               // 0x558
    void *character_spline;            // 0x55c
    u16 character_angle;               // 0x560
    u8 pad562[0x564 - 0x562];
    i32 character_count;   // 0x564
    void *cutscene_spline; // 0x568
    void *cutscene_cam;    // 0x56c
    u8 pad570[0x7fc - 0x570];
    i32 suit_count;             // 0x7fc
    Unklb1x_4e5_b70Spline *cam; // 0x800
    nuvec_s *cam_from;          // 0x804
    nuvec_s *cam_to;            // 0x808
    ShopRecord categories[6];   // 0x80c
    u8 padac4[0xb38 - 0xac4];
    ShopRecord *cheats;          // 0xb38
    u16 *cheat_angles;           // 0xb3c
    ShopRecord *character_items; // 0xb40
    ShopRecord *hints;           // 0xb44
    void *pc84;                  // 0xb48
    ShopRecord *cutscenes;       // 0xb4c
    ShopRecord *suits;           // 0xb50
    u8 padb54[0xb64 - 0xb54];
    u32 codes[199]; // 0xb64
    u8 pade80[0xe90 - 0xe80];
    Unklb1x_4e7_0a0V3 sub_pos[7]; // 0xe90
    f32 f0ee4, f0ee8, f0eec, f0ef0, f0ef4, f0ef8, f0efc, f0f00;
    f32 f0f04, f0f08, f0f0c, f0f10, f0f14, f0f18;
    u8 padf1c[0xf20 - 0xf1c];
    f32 f0f20[6]; // 0xf20
    f32 f0f38[6]; // 0xf38
    u8 padf50[0xf58 - 0xf50];
    f32 f0f58[6]; // 0xf58
    f32 f0f70[6]; // 0xf70
    u8 padf88[0xf90 - 0xf88];
    f32 f0f90[6]; // 0xf90
    u8 padfa8[0xfac - 0xfa8];
    f32 f0fac[6];                       // 0xfac
    Unklb1x_4e7_0a0V3 hint_pos[7];      // 0xfc4
    Unklb1x_4e7_0a0V3 character_pos[7]; // 0x1018
    Unklb1x_4e7_0a0V3 cheat_pos[7];     // 0x106c
    Unklb1x_4e7_0a0V3 letter_pos[7];    // 0x10c0
    Unklb1x_4e7_0a0V3 cutscene_pos[7];  // 0x1114
    Unklb1x_4e7_0a0V3 suit_pos[7];      // 0x1168
    void *cutscene_player;              // 0x11bc
    u8 pad11c0[0x11d8 - 0x11c0];
    i32 hint_ring[7];      // 0x11d8
    i32 character_ring[7]; // 0x11f4
    i32 cheat_ring[7];     // 0x1210
    i32 letter_ring[7];    // 0x122c
    i32 cutscene_ring[7];  // 0x1248
    i32 suit_ring[7];      // 0x1264
    u8 pad1280[0x1298 - 0x1280];
    i32 character_codes; // 0x1298
    i32 cheat_codes;     // 0x129c
};

struct Unklb1x_4e8_3f0Obj {
    char pad0[0x60];
    u16 f60;
};

typedef int (*Unk4ecaa0Fn)(int);
extern i32 g_unk0091a584;
static i32 g_unk009c49a0 = 0;

struct Unklb1x004e8b70Item {
    char pad0[0x60];
    u16 id;
    char pad62[6];
    char name[0xc];
};

struct Unklb1x004e8b70Shop {
    char pad0[0xc74];
    Unklb1x004e8b70Item *items2;
    char padc78[4];
    Unklb1x004e8b70Item *items1;
    Unklb1x004e8b70Item *items0;
    char padc84[4];
    Unklb1x004e8b70Item *items4;
    Unklb1x004e8b70Item *items5;
};

typedef int (*Unk4ecaa0Fn)(int);
static i32 g_unk009c49a4 = 0, g_unk009c49a8 = 0, g_unk009c49ac = 0;

struct Unklb1x004e8d90Item {
    char pad0[0x60];
    u16 id;
    u8 type;
    u8 unlocked;
    i32 price;
    char pad68[0xc];
};

struct Unklb1x004e8d90Shop {
    char pad0[0xc74];
    Unklb1x004e8d90Item *i74;
    i32 pad78;
    Unklb1x004e8d90Item *i7c;
    Unklb1x004e8d90Item *i80;
    i32 pad84;
    Unklb1x004e8d90Item *i88;
    Unklb1x004e8d90Item *i8c;
    char pad90[0x131c - 0xc90];
    i32 f131c;
    char pad1320[0x1344 - 0x1320];
    i32 f1344;
    char pad1348[0x13d0 - 0x1348];
    i32 f13d0;
};

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct Unklb1x004ec710Spline {
    i32 pad0[2];
    nuvec_s *pts;
};

struct Unklb1x004ec710Shop {
    char pad0[0x62c];
    Unklb1x004ec710Spline *spline;
    char pad630[0x638 - 0x630];
    u16 yrot;
    u16 pad63a;
    i32 num;
    char pad640[0xc7c - 0x640];
    Unklb1x004e8d90Item *items;
    char padc80[0x1328 - 0xc80];
    f32 time;
    f32 dur;
    i32 mode;
};

void (*ShopDrawPanelFn)(void) = 0;

i32 SHOPACTIVE = 0;

extern "C" void NuMtxSetRotateXYZVU0(numtx_s *matrix, NUANGVEC *angles);

extern "C" void NuMtxScaleVU0(numtx_s *matrix, nuvec_s *scale);

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" i32 NuSpecialDrawAtAlpha(void *sp, void *m, f32 alpha);

// from lb1 legogame/shop_unk.cpp

// from lb1 legogame/shop_unk.cpp
static void FUN_004ecf20(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot, f32 extra) {
    f32 s[3];
    i32 r[3];
    f32 m[16];
    if (pos != 0 && NuSpecialExistsFn((nuhspecial_s *)sp) != 0) {
        r[0] = xrot;
        r[1] = yrot;
        r[2] = zrot;
        NuMtxSetRotateXYZVU0((numtx_s *)m, (NUANGVEC *)r);
        s[0] = s[1] = s[2] = scale;
        if (extra != 0.0f) {
            s[0] = extra + scale;
        }
        NuMtxScaleVU0((numtx_s *)m, (nuvec_s *)s);
        *(nuvec_s *)(m + 12) = *(nuvec_s *)pos;
        m[13] = m[13] + ypush;
        NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)m);
    }
}

void Unk_InlineUser_004ecf20(void *sp, f32 *pos, f32 scale, f32 ypush, u16 xrot, u16 yrot, u16 zrot, f32 extra) {
    FUN_004ecf20(sp, pos, scale, ypush, xrot, yrot, zrot, extra);
}

static void Shop_DrawItem(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    f32 s[3];
    i32 r[3];
    f32 m[16];
    if (item != 0 && pos != 0 && NuSpecialExistsFn((nuhspecial_s *)(item + 0x68)) != 0) {
        r[0] = xrot;
        r[1] = yrot;
        r[2] = zrot;
        NuMtxSetRotateXYZVU0((numtx_s *)m, (NUANGVEC *)r);
        s[0] = s[1] = s[2] = scale;
        NuMtxScaleVU0((numtx_s *)m, (nuvec_s *)s);
        *(nuvec_s *)(m + 12) = *(nuvec_s *)pos;
        m[13] = m[13] + ypush;
        if (opaque != 0) {
            NuSpecialDrawAt((nuhspecial_s *)(item + 0x68), (numtx_s *)m);
        } else {
            NuSpecialDrawAtAlpha(item + 0x68, m, alpha);
        }
    }
}

extern i32 SHOPACTIVE;
extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

// from lb1 legogame/shop_unk.cpp
void FUN_004f3ee0(ShopArg *a) {
    char *p = a->p;
    if (p) {
        f32 *f;
        i32 i;
        for (i = 0, f = (f32 *)(p + 0xfac); i < 6; i++, f++) {
            f32 t = (SHOPACTIVE && i == g_unk009c49a0) ? 1.0f : 0.0f;
            f32 s = (*f < t) ? 10.0f : 5.0f;
            s = FRAMETIME * s;
            *f = SeekLinearF(*f, t, s);
        }
    }
}

void Unk_InlineUser_004ed010(char *item, f32 *pos, f32 scale, f32 alpha, i32 opaque, f32 ypush, u16 xrot, u16 yrot, u16 zrot) {
    Shop_DrawItem(item, pos, scale, alpha, opaque, ypush, xrot, yrot, zrot);
}

void DrawShopPanel(void) {
    if (SHOPACTIVE != 0 && ShopDrawPanelFn != NULL) {
        ShopDrawPanelFn();
    }
}

void Unk004f61a0() {
    g_unk009c49a0 = 0;
    g_unk009c49a4 = 0;
    g_unk009c49a8 = 0;
    g_unk009c49ac = 0;
    memset(&g_unk0091a584, 'A', 6);
}

// from lb1 legogame/shop_unk.cpp
void Unk004f6280(i32 index) {
    char *p = (char *)WORLD->shop;
    if (p != 0) {
        *(u8 *)(*(char **)(p + 0xb38) + index * 0x74 + 0x63) = 1;
    }
}

// from lb1 legogame/shop_unk.cpp
void Unk004f62b0(i32 index) {
    char *p = (char *)WORLD->shop;
    if (p != 0) {
        *(u8 *)(*(char **)(p + 0xb50) + index * 0x74 + 0x63) = 1;
    }
}

// from lb1 legogame/shop_unk.cpp
void FUN_004f62e0(i32 i) {
    char *p = (char *)WORLD->shop;
    if (p != 0) {
        (*(ShopListItem **)(p + 0xb44))[i].unlocked = 1;
    }
}

// from lb1 legogame/shop_unk.cpp
void Unk_004f63d0(void) {
}

typedef struct SIGNAL_s {
    u8 pad0[0x30 - 0x0];
    nuvec_s v30;
    u32 pad3c;
    char name[0x10];
    nuvec_s position;
    u32 special5c[3];
    i16 s68;
    u16 ang6a;
    u16 ang6c;
    u16 s6e, s70, s72;
    char b74;
    char b75;
    u8 pad76[0x77 - 0x76];
    u8 visible : 1;
    u8 active : 1;
    u8 b77_2 : 1;
    u8 has_platform : 1;
    u8 cnt : 2;
    u8 b77_6 : 1;
    f32 f78, f7c;
    nuvec_s v80;
    char *item8c;
    nuvec_s v90;
    nuvec_s v9c;
    i16 platform_id;
    u16 saa;
    u16 sac;
    i16 sae;
    struct GIZMOBLOWUP_s *blowups[(0x3d0 - 0xb0) / 4];
} SIGNAL;

// from lb1 legogame/unk_004efef0.cpp
void *Signals_ReserveBufferSpace(void *world_info) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_info;
    world->signals = NULL;
    world->signal_count = 0;
    if (world->current_level->max_signals > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->signals = (SIGNAL *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_signals * sizeof(SIGNAL);
    }
    return world->signals;
}

struct ShopStickEdges {
    u8 pressed[4];
    u8 held[4];
    u8 menu_a;
    u8 menu_b;
};

// The auto-repeat delay; its constructor gives the guarded static init.
struct ShopRepeatDelay {
    f32 time;

    ShopRepeatDelay() : time(0.0f) {
    }
};

struct Unklb1x_4e9_4e0Row {
    u32 w[21];
};

struct ShopStickIn {
    u8 p0, p1, p2, p3, h0, h1, h2, h3, a, b;
};
struct nuvec_s;

struct InteractiveDisplayManager {
    static void *IsDisplayOfClassRegistered(char const *name);
};

struct Unklb1x004efda0Obj {
    char pad0[8];
    nuvec_s *pos;
};

struct Unklb1x004efda0List {
    i16 count;
    char pad2[6];
    nuvec_s *points;
};
