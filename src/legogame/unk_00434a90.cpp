// legogame/unk_00434a90.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockrot_s { // size 0x4
    u16 x;                 // 0x0
    u16 y;                 // 0x2
} SOCKROT;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockposition_s { // size 0x38
    u8 unknown_00;              // 0x00
    i8 sock_index;              // 0x01
    i16 segment;                // 0x02
    f32 ratio;                  // 0x04
    NUVEC midpoint;             // 0x08
    NUVEC camera_position;      // 0x14
    SOCKROT camera_rotation;    // 0x20

    union { // size 0x4
        SOCKROT midpoint_rotation;

        struct {                // size 0x4
            u16 midpoint_pitch; // 0x24
            u16 heading;        // 0x26
        };
    }; // 0x24

    i16 next_segment;        // 0x28
    i8 candidate_count;      // 0x2a
    u8 flags;                // 0x2b
    f32 distance;            // 0x2c
    f32 normalized_distance; // 0x30
    u32 candidate_mask;      // 0x34
} SOCKPOSITION;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct gamecamera_s { // size 0x230

    union { // size 0x38
        SOCKPOSITION sock_position;

        struct {           // size 0x2
            u8 unknown_00; // 0x000
            u8 sock;       // 0x001
        };
    }; // 0x000

    NUMTX mtx;                        // 0x038
    NUMTX target_mtx;                 // 0x078
    NUMTX render_mtx;                 // 0x0b8
    NUVEC shaken_right;               // 0x0f8
    NUVEC shaken_up;                  // 0x104
    NUVEC dir;                        // 0x110
    NUVEC position;                   // 0x11c
    NUVEC target;                     // 0x128
    NUVEC blend_start_position;       // 0x134
    NUVEC desired_position;           // 0x140
    NUVEC blend_end_position;         // 0x14c
    NUVEC blend_destination_position; // 0x158
    NUVEC blend_start_target;         // 0x164
    u8 unknown_170[0xc];              // 0x170
    NUVEC blend_end_target;           // 0x17c
    NUVEC blend_destination_target;   // 0x188
    NUVEC shake_offset;               // 0x194
    NUVEC shake_direction;            // 0x1a0
    NUVEC shake_target;               // 0x1ac
    i32 seek_override;                // 0x1b8
    f32 blend_time;                   // 0x1bc
    f32 blend_duration;               // 0x1c0
    f32 blend_curve;                  // 0x1c4
    f32 judder_time;                  // 0x1c8
    f32 judder_duration;              // 0x1cc
    f32 shake_amplitude;              // 0x1d0
    f32 shake_intensity;              // 0x1d4
    f32 shake_decay;                  // 0x1d8
    f32 shake_freq;                   // 0x1dc
    f32 position_seek;                // 0x1e0
    f32 angle_seek;                   // 0x1e4
    f32 pullback_target;              // 0x1e8
    f32 pullback;                     // 0x1ec
    f32 lateral_target;               // 0x1f0
    f32 lateral;                      // 0x1f4
    i32 pitch;                        // 0x1f8

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    i32 roll;                  // 0x200
    f32 look_pitch_target;     // 0x204
    f32 look_yaw_target;       // 0x208
    f32 look_pitch;            // 0x20c
    f32 look_yaw;              // 0x210
    f32 adjusted_pitch_offset; // 0x214
    f32 adjusted_yaw_offset;   // 0x218
    u16 blend_start_pitch;     // 0x21c
    u16 desired_pitch;         // 0x21e
    u16 blend_start_yaw;       // 0x220
    u16 desired_yaw;           // 0x222
    u16 blend_start_roll;      // 0x224
    u16 desired_roll;          // 0x226
    u8 judder_reverse;         // 0x228
    u8 judder_axis;            // 0x229
    u8 reset_blend;            // 0x22a
    u8 blend_mode;             // 0x22b
    i8 mode;                   // 0x22c
    i8 previous_mode;          // 0x22d
    u8 previous_camera_mode;   // 0x22e
} GAMECAMERA;

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);
extern "C" GAMECAMERA *GameCam;

#include <stddef.h>
#include "lb1/nu2api/nucore/nupad.h"
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nurand.h"

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {           // size 0xc
    f32 superstory_time_limit;   // 0x0
    i32 superstory_score_target; // 0x4

    union { // size 0x4
        u32 flags;

        struct {                    // size 0x4
            u8 superstory_complete; // 0x8
            u8 reserved_0x9[3];     // 0x9
        };
    }; // 0x8
};

extern "C" void ReCalculateCompletionPoints(void);
extern struct EPISODESAVE_s *EpisodeSave;

struct GameObject_s;
extern "C" GameObject_s *Player[8];
void NewBuzz(nupad_s *pad, f32 duration, i32 a);
extern "C" void NewRumble(struct nupad_s *pad, float strength, i32);

// from lb1 legogame/unk_00431950.cpp
void Game_KillPart(char *obj, i32 mode) {
    if (mode == 1) {
        u8 flags = obj[0x216];
        if (flags != 0xff) {
            if (flags & 1) {
                if ((char *)Player[0] != 0) {
                    NewBuzz((nupad_s *)(**(void ***)((char *)Player[0] + 0x1114)), 0.2f, 0);
                    NewRumble((nupad_s *)(**(void ***)((char *)Player[0] + 0x1114)), 0.8f, 0);
                }
            }
            if (obj[0x216] & 2) {
                if ((char *)Player[1] != 0) {
                    NewBuzz((nupad_s *)(**(void ***)((char *)Player[1] + 0x1114)), 0.2f, 0);
                    NewRumble((nupad_s *)(**(void ***)((char *)Player[1] + 0x1114)), 0.8f, 0);
                }
            }
        }
    }
}

// from saga-pc legogame/game.cpp
void Episodes_CompleteAllSuperStories(void) {
    i32 i;

    if (EpisodeSave != NULL) {
        for (i = 0; i < EPISODECOUNT; i++) {
            EpisodeSave[i].superstory_complete = 1;
            if (EpisodeSave[i].superstory_score_target == 0) {
                EpisodeSave[i].superstory_score_target = 1234560;
            }
            if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
                EpisodeSave[i].superstory_time_limit = 3598.76f;
            }
        }
        ReCalculateCompletionPoints();
    }
}

extern i32 g_unklb1x009c5a64;
struct SplashWorldView;

struct BLOWUPOBJ_s {
    u8 pad0[0x54 - 0x0];

    struct {
        char pad0[0x3c];
        f32 model_scale;
    } *character_data;

    u8 pad58[0xa8 - 0x58];
    f32 origin_scale;
    u8 padac[0x1490 - 0xac];
    f32 collision_scale;
    u8 pad1494[0x14c4 - 0x1494];
    f32 collision_scale_override;
};
struct GameObject_s;

void FUN_00431fc0() {
    g_unklb1x009c5a64 = 0;
}

i32 Unk_00431fd0(void) {
    return 0;
}

i32 Unk_00431fe0(void) {
    return 0;
}

i32 Unk_00431ff0(void) {
    return 0;
}

// from lb1 legogame/unk_00431950.cpp
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
    if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
        obstacle->sfx[0] = (i16)GetSfxId("SwPPad");
    }
}
struct nuvec_s;

// from saga-pc legogame/game.cpp
void SpeedBlur_Update(void) {
    static NUMTX cameraMtxs[2];
    static i32 lastCameraMtx = -1;
    if (lastCameraMtx < 0) {
        cameraMtxs[0] = cameraMtxs[1] = GameCam->render_mtx;
        lastCameraMtx = 0;
    }
    NuLightSpeedBlurOldCameraPos(&cameraMtxs[lastCameraMtx]);
    lastCameraMtx = 1 - lastCameraMtx;
    cameraMtxs[lastCameraMtx] = GameCam->render_mtx;
}

void Unk00432480(void) {
}

extern i32 g_unk00936660;

i32 Unk_00432490(void) {
    return g_unk00936660;
}

struct AreaViewlb1x004374e0 {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct WorldViewlb1x004374e0 {
    u8 pad0[0x130];
    AreaViewlb1x004374e0 *area; // 0x130
    u8 pad134[0x13c - 0x134];
    PARTDEBRISSYS *part_debris_sys; // 0x13c
};

struct BuildItViewlb1x004374e0 {
    u8 pad0[0x34];
    NUVEC position; // 0x34
};

void FUN_005f4a20();

void FUN_00432570() {
    if (g_unk00936660 != 0) {
        FUN_005f4a20();
    }
}

// only the fields this file uses
struct LEVELDATA {
    u8 pad0[0x60 - 0x0];
    i16 title_text_id; // 0x60
    u8 pad62[0x64 - 0x62];
    u32 flags; // 0x64
    u8 pad68[0xaa - 0x68];
    i8 episode;    // 0xaa
    i8 area_index; // 0xab
    u8 padac[0xd8 - 0xac];
    u8 area_level_index; // 0xd8
    u8 padd9[0xdd - 0xd9];
    u8 reflection_range; // 0xdd
    u8 raycast_step;     // 0xde
    u8 paddf[0x148 - 0xdf];
};

typedef struct DETONATORTYPE_s {
    f32 f00;
    f32 f04;
    i16 u08;
    i16 u0a;
    i16 light; // 0x0c
    i16 u0e;
    nuvec_s v10;
    i16 pad1c;
    i16 u1e;
    i16 u20;
    i16 u22;
    i16 u24;
    i16 u26;
    i16 u28;
    i16 u2a;
    char name[0x10]; // 0x2c
    void *callback;  // 0x3c
} DETONATORTYPE;

struct CHEATENTRY {
    CHEAT_s *cheat;
    u8 pad04[0x1c - 4];
};

struct CHEATSYSTEM_s {
    CHEATENTRY *entries;
    i32 count;
};

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern i16 temp_xrot;
extern "C" i16 temp_yrot;

extern "C" void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

struct SplashPadView {
    void *pad;
};

struct SplashObjView {
    char pad0[0x80];
    nuvec_s pos80;
    char pad1[0x1e0 - 0x8c];
    f32 f1e0;
    char pad2[0x21c - 0x1e4];
    f32 f21c;
    f32 f220;
    char pad3[0x112c - 0x224];
    SplashPadView *p112c;
};
struct ShadowEd00439fd0;

struct SplashWorldView {
    char pad0[0x138];
    void *debris;
    char pad13c[0x2aec - 0x13c];
    void *burnset;
    char pad3338[0x5284 - 0x2af0];
    ShadowEd00439fd0 *shadow_editor;
};

struct Funlb1x_439_6c0Inner {
    char pad0[0x24];

    struct {
        char pad[0x13c];
        u32 f13c;
    } *c;
};

struct Funlb1x_439_6c0Obj {
    char pad0[0x54];
    Funlb1x_439_6c0Inner *a;
    char pad1[0x80 - 0x58];
    nuvec_s pos;
    char pad2[0xac - 0x8c];
    f32 f0ac;
    char pad3[0x1fc - 0xb0];
    u32 f1fc;
    char pad4[0x257 - 0x200];
    u8 f257;
    char pad5[0x1410 - 0x258];
    u32 f1410;
    char pad6[0x1534 - 0x1414];
    f32 f1534;
    f32 f1538;
    char pad7[0x154c - 0x153c];
    f32 f154c;
};

struct Unk_00434ba0_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    u8 Get();
};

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

f32 Unk_InlineUser_00434a90(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuSinApprox_434b70(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox_434b70(angle + 0x4000);
}

void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from lb1 legogame/unk_00434a90.cpp
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

void Unk_InlineUser_00434b70(f32 *v, f32 a, i32 i) {
    v[0] = NuSinApprox_434b70(i);
    v[1] = NuCosApprox(i);
    NuVec4Set(v, a, a, a, a);
}

u8 Unk_00434ba0_s::Get() {
    return value;
}

extern TERRSURFACE_s LayerTypes[17];
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  NUMTX *particle_orientation);
extern "C" f32 FRAMETIME;
extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);

// from lb1 legogame/unk_004395a0.cpp
void FUN_00434d40(char *obj) {
    char *world = (char *)WorldInfo_CurrentlyActive();
    if (*(i8 *)(obj + 0x257) != 0 || *(i8 *)(obj + 0x9c5) == 0x2b) {
        return;
    }
    i8 c = *(i8 *)(obj + 0x24f);
    if (c != -1 && (LayerTypes[c].flags & 1) != 0) {
        return;
    }
    if (*(f32 *)(obj + 0x21c) == 2000000.0 || c != 4 || !(*(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220))) {
        return;
    }
    nuvec_s pos;
    f32 amount = *(f32 *)(obj + 0x22c);
    f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50), 0xe7);
    f32 zero = 0.0f;
    if (speed <= zero) {
        speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x58) * 0.5;
    }
    f32 top = *(f32 *)(obj + 0x220);
    if (*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0xdac) == -1) {
        return;
    }
    if (!(speed <= zero)) {
        f32 scale = 1.0f;
        f32 rate = (amount / speed) * 50.0;
        if (rate < zero) {
            rate = zero;
        }
        rate *= scale;
        if (2000000.0 != top) {
            pos.x = *(f32 *)(obj + 0x5c);
            pos.y = *(f32 *)(obj + 0x220);
            pos.z = *(f32 *)(obj + 0x64);
            AddVariableShotDebrisEffectTimed1(*(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0xdac), (nuvec_s *)&pos,
                                              (i32)rate, FRAMETIME, 0, 0, 0);
            return;
        }
        nuvec_s a;
        nuvec_s b;
        a.x = *(f32 *)(obj + 0x5c);
        a.y = *(f32 *)(obj + 0x21c);
        a.z = *(f32 *)(obj + 0x64);
        if (*(f32 *)(obj + 0x218) != 2000000.0) {
            b.x = *(f32 *)(obj + 0x8c);
            b.y = *(f32 *)(obj + 0x218);
            b.z = *(f32 *)(obj + 0x94);
        } else {
            b = a;
        }
        i32 n = ParticlesPerSecond(rate, FRAMETIME);
        if (n > 0) {
            f64 dx = a.x - b.x;
            f64 dz = a.z - b.z;
            do {
                f32 r = qrand() * (f64)(1.0f / 65535.0f);
                pos.x = dx * r + b.x;
                if (top == 2000000.0) {
                    pos.y = b.y + r * (a.y - b.y);
                } else {
                    pos.y = top;
                }
                pos.z = dz * r + b.z;
                AddVariableShotDebrisEffect(*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0xdac), (nuvec_s *)&pos, 1, 0, 0);
                n--;
            } while (n > 0);
        }
    }
}
struct GameObject_s;
struct CHEAT_s;

void PlayFootStepSfx(GameObject_s *object_);

void FUN_00435240(i32 unused, GameObject_s **object) {
    PlayFootStepSfx(*object);
}

struct MtlView435260 {
    u8 pad0[0x40];
    u32 f40;
    u8 pad44[0x70 - 0x44];
    f32 f70;
    u16 s74;
};

numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);

extern "C" void NuMtlUpdate(numtl_s *mtl);

extern "C" void NuMtlDestroy(MtlView435260 *mtl);

extern "C" i32 NuTexRead(char *path, i32 *cursor, void *tex);

extern "C" void InitRippleMtl(char *name, MtlView435260 **out, i32 *cursor, void **tex) {
    char path[0x40] = "stuff\\";
    if (name != NULL) {
        *out = (MtlView435260 *)NuMtlCreateEx3D(1, 1);
        (*out)->f40 &= 0xfffffcff;
        (*out)->f40 &= 0xfffff3ff;
        (*out)->f70 = 1.0f;
        (*out)->f40 = ((*out)->f40 & 0xffff7fff) | 0x4000;
        (*out)->f40 = ((*out)->f40 & 0xfffffff2) | 2;
        (*out)->f40 = ((*out)->f40 & 0xffffffdf) | 0x10;
        (*out)->f40 = ((*out)->f40 & 0xfffeffff) | 0x20000;
        NuStrCat(path, name);
        *cursor = (*cursor + 0xf) & 0xfffffff0;
        (*out)->s74 = (u16)NuTexRead(path, cursor, *tex);
        if ((*out)->s74 == 0) {
            NuMtlDestroy(*out);
            *out = NULL;
        } else {
            NuMtlUpdate((numtl_s *)(*out));
        }
        return;
    }
    *out = NULL;
}

void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16, u16) {
    FindAnglesXY(normal, NULL, NULL);
    NuMtxSetRotationX(matrix, (u16)temp_xrot);
    NuMtxRotateY(matrix, (u16)temp_yrot);
    NuMtxTranslate(matrix, position);
}

struct BurnParams00435430 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStop00435430 {
    char pad0[0x50];
    u32 flags;
};
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00ace880;

struct BurnWorld00439fd0 {
    u8 pad0[0x2abc - 0x0];
    void *burnset;
};
struct BURN_SET;
void edrtlCalculateBurnoutEx(struct BURN_SET *set, BURN_PARAMETERS *parameters, NUVEC *camera_position, f32 frame_time);
extern "C" NUCAMERA global_camera;
extern "C" f32 FRAMETIME;
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src);
i32 Players_AveragePos(struct nuvec_s *position, SOCKPOSITION *socket_position);

struct Light00435430 {
    char pad0[4];
    u8 enabled;
};

extern "C" nulight_s *PCShadowCurrentLight;
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);

struct ShadowEd00439fd0 {
    char pad0[0x28];
    f32 c0, c1, c2;
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowWorld_s {
    u8 pad0[0x12c - 0x0];
    ShadowLevel_s *current_level;
    ShadowArea_s *area;
    u8 pad134[0x5214 - 0x134];
    ShadowEditor_s *shadow_editor;
};

void UpdateShadowFlag(void);

// from lb1 legogame/unk_004395a0.cpp
void Unk_00435c00(void) {
}

extern "C" i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
extern "C" void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *source);
extern "C" void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);

struct BurnParamslb1x00439fd0 {
    i32 enabled;
    i32 w1, w2, w3, w4;
    f32 intensity;
    i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};

struct CutStoplb1x00439fd0 {
    char pad0[0x50];
    u32 flags;
};

struct Lightlb1x00439fd0 {
    char pad0[4];
    u8 enabled;
};

// 0x28 bytes, the array at world+0x4808
union RippleColorlb1x0043a110 {
    u32 value;

    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    };
};

struct RippleType0043a110 {
    RippleColorlb1x0043a110 start_color;
    RippleColorlb1x0043a110 end_color;
    f32 lifetime;
    f32 initial_size;
    f32 end_size;
    char pad14[0x24 - 0x14];
    void *material;
};

struct World0043a110 {
    u8 pad0[0x47d4 - 0x0];
    RippleType0043a110 *ripple_effects;
    i32 ripple_effect_count;

    union {
        struct {
            i32 water_ripple_effect;
            i32 sabre_ripple_effect;
        };

        i32 ripple_effect_of_type[2];
    };
};

struct Objlb1x0043a110 {
    char pad0[0x54];

    struct {
        char pad0[0x24];

        struct {
            char pad0[0xb0];
            f32 run_speed;
        } *game_character;
    } *character_data;

    char pad58[0x68 - 0x58];
    nuvec_s velocity;
    char pad74[0x80 - 0x74];
    nuvec_s collision_position;
    char pad8c[0x1dc - 0x8c];
    f32 bounds_radius;
    char pad1e0[0x220 - 0x1e0];
    f32 water_height;
    char pad224[0x246 - 0x224];
    u16 angle;
    char pad248[0x253 - 0x248];
    u8 water_intersects;
    u8 model_draw_result;
    char pad255[0x257 - 0x255];
    u8 dead;
    char pad258[0x8a8 - 0x258];
    nuvec_s contact_position;
    nuvec_s contact_normal;
    u8 contact_material;
    char pad8c1[0x112c - 0x8c1];

    struct {
        char pad0[0x28];
        f32 input_magnitude;
    } *pad;

    char pad1130[0x15c0 - 0x1130];
    u8 contact_count;
};
