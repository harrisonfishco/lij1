// gameapi/unk_00628a50.cpp: the grabber, the grab machine some levels have.

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/legogame/leveldata_unk.h"

#include <stddef.h>

struct APICHARACTERMODEL;
struct APIDEBRISSYS_s;
struct EXPLOSION;
struct GAMECAMERA_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct GameObject_s;
struct PART_s;
struct nugscn_s;

struct GRABBER_s {       // size 0x688
    numtx_s matrix;      // 0x000
    numtx_s grab_matrix; // 0x040
    u8 pad080[0x580 - 0x80];
    NUVEC initial_position; // 0x580
    NUVEC grab_position;    // 0x58c
    u8 pad598[0x5b0 - 0x598];
    APICHARACTERMODEL *character_model; // 0x5b0
    u8 pad5b4[0x5fc - 0x5b4];
    nuhspecial_s special;        // 0x5fc
    nuhspecial_s shadow_special; // 0x608
    u8 pad614[0x630 - 0x614];
    f32 scale;  // 0x630
    f32 speed;  // 0x634
    f32 radius; // 0x638
    u8 pad63c[0x640 - 0x63c];
    f32 shadow_height; // 0x640
    u8 pad644[0x648 - 0x644];
    f32 floor_height; // 0x648
    u8 pad64c[0x654 - 0x64c];
    i32 grab_effect;    // 0x654
    u16 shadow_x_angle; // 0x658
    u16 shadow_z_angle; // 0x65a
    i16 character;      // 0x65c
    i16 platform_id;    // 0x65e
    i16 min_rot;        // 0x660
    i16 max_rot;        // 0x662
    i16 rot_min_cur;    // 0x664
    i16 rot_max_cur;    // 0x666
    u8 pad668[0x66c - 0x668];
    i16 start_ang; // 0x66c
    u8 pad66e;
    u8 move;     // 0x66f, 1 = the "move_xy" keyword
    u8 invert_x; // 0x670
    u8 pad671;
    u8 active;       // 0x672
    u8 show_grabber; // 0x673

    union {
        u32 flags; // 0x674

        struct {
            u32 drawn : 1; // 0x1
            u32 : 3;
            u32 rotate : 1; // 0x10
        } bits;
    };

    i16 sfx[7]; // 0x678: idle, move, down, grab, drop, up, magnetattach
};

struct WORLDINFO_s {
    u8 pad0[0x104];
    VARIPTR buffer_ptr; // 0x104
    u8 pad108[0x12c - 0x108];
    LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    APIDEBRISSYS_s *debris_sys; // 0x138
    u8 pad13c[0x140 - 0x13c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x2ad8 - 0x144];
    GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x47cc - 0x2adc];
    GRABBER_s *grabber; // 0x47cc
    u8 pad47d0[0x51c0 - 0x47d0];
    GIZMOBLOWUP_s *gizmo_blowups; // 0x51c0
    u8 pad51c4[0x5280 - 0x51c4];
    void *plug_sys; // 0x5280
};

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

extern "C" {
    extern i32 VehicleArea;
    extern i32 blowup_gizmotype_id;
    extern GAMECAMERA_s *GameCam;
    extern WORLDINFO_s *WORLD;
    extern nuvec_s ShadNorm;
    WORLDINFO_s *WorldInfo_CurrentlyActive(void);
    i32 NuFParGetWord(NUFPAR *parser);
    i32 NuFParGetInt(NUFPAR *parser);
    f32 NuFParGetFloat(NUFPAR *parser);
    i32 NuFParGetLine(NUFPAR *parser);
    i32 NuFParInterpretWord(NUFPAR *parser);
    i32 NuFParPushCom(NUFPAR *parser, void *commands);
    NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
    void NuFParDestroy(NUFPAR *parser);
    i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
    i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
    void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
    numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
    void PCByteCopy(void *destination, const void *source, u32 count);
    void Player_ClearContext(GameObject_s *obj, i32 mode);
    void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
    void Hint_SetComplete(i32 id);
    i32 ShadowInfo(void);
    void NewTerrPlatformsOff(void);
    f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
    void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
    GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
    void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
    i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a, GameObject_s *b, i32 c);
    void PlaySfx(char *name, nuvec_s *position);
    void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);
    void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
    void KillPart(PART_s *part, i32 reason);
    void PushAway(nuvec_s *pos, f32 radius, nuvec_s *b, nuvec_s *c, GameObject_s *d, GameObject_s *e, f32 f, u32 g);
}

extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
EXPLOSION *AddExplosion(nuvec_s *position, f32 radius, f32 strength, GameObject_s *object, i32 effect, i32 flags);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
i32 Plug_Plug(void *p, i32 a, i32 b);
char *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter, u32 mask, void *only);
extern i32 (*g_unk00ad785c)(char *name);
i32 GameAudio_GetSfxId(i32 id);

void Grab_radius(NUFPAR *parser);
void Grab_speed(NUFPAR *parser);
void Grab_rotate(NUFPAR *parser);
void Grab_scale(NUFPAR *parser);
void Grab_move_xy(NUFPAR *parser);
void Grab_character(NUFPAR *parser);
void Grab_invert_x(NUFPAR *parser);
void Grab_shadow(NUFPAR *parser);
void Grab_min_rot(NUFPAR *parser);
void Grab_max_rot(NUFPAR *parser);
void Grab_start_ang(NUFPAR *parser);
void Grab_not_active(NUFPAR *parser);
void Grab_hide_grabber(NUFPAR *parser);
void Grab_can_drop(NUFPAR *parser);
void Grab_can_bounce_heavy(NUFPAR *parser);
void Grab_seek_to_plug(NUFPAR *parser);
void Grab_magnet(NUFPAR *parser);
void Grab_crane(NUFPAR *parser);
void Grab_grab_effect(NUFPAR *parser);
void Grab_swap_blowup(NUFPAR *parser);
void Grab_sfx(NUFPAR *parser);
void Grab_drop_when_disabled(NUFPAR *parser);

f32 g_unk009392d4 = 1.0f;

nufpcomjmp_s g_unk009392d8[23] = {
    {"radius", Grab_radius},
    {"speed", Grab_speed},
    {"rotate", Grab_rotate},
    {"scale", Grab_scale},
    {"move_xy", Grab_move_xy},
    {"character", Grab_character},
    {"invert_x", Grab_invert_x},
    {"shadow", Grab_shadow},
    {"min_rot", Grab_min_rot},
    {"max_rot", Grab_max_rot},
    {"start_ang", Grab_start_ang},
    {"not_active", Grab_not_active},
    {"hide_grabber", Grab_hide_grabber},
    {"can_drop", Grab_can_drop},
    {"can_bounce_heavy", Grab_can_bounce_heavy},
    {"seek_to_plug", Grab_seek_to_plug},
    {"magnet", Grab_magnet},
    {"crane", Grab_crane},
    {"grab_effect", Grab_grab_effect},
    {"swap_blowup", Grab_swap_blowup},
    {"sfx", Grab_sfx},
    {"drop_when_disabled", Grab_drop_when_disabled},
    {0, 0},
};

static f32 g_unk00939430 = 0.5f;
GRABBER_s *Grab_grabber;

// from lb1 gameapi/grabber_unk.cpp
void Grab_radius(NUFPAR *parser) {
    Grab_grabber->radius = NuFParGetFloat(parser);
}

void Grab_speed(NUFPAR *parser) {
    Grab_grabber->speed = NuFParGetFloat(parser);
}

void Grab_rotate(NUFPAR *parser) {
    Grab_grabber->bits.rotate = NuFParGetInt(parser);
}

void Grab_scale(NUFPAR *parser) {
    Grab_grabber->scale = NuFParGetFloat(parser);
}

void Grab_move_xy(NUFPAR *parser) {
    if (NuFParGetInt(parser) != 0) {
        Grab_grabber->move = 1;
    }
}

void Grab_invert_x(NUFPAR *parser) {
    Grab_grabber->invert_x = 1;
}

void Grab_character(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->character = g_unk00ad785c(parser->word_buf);
    }
}

void Grab_shadow(NUFPAR *parser) {
    Grab_grabber->flags |= 0x20;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        Grab_grabber->flags &= ~0x20;
    }
}

void Grab_min_rot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->min_rot = (NuAToI(parser->word_buf) << 16) / 360;
        Grab_grabber->rot_min_cur = Grab_grabber->min_rot;
    }
}

void Grab_max_rot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->max_rot = (NuAToI(parser->word_buf) << 16) / 360;
        Grab_grabber->rot_max_cur = Grab_grabber->max_rot;
    }
}

void Grab_start_ang(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->start_ang = (NuAToI(parser->word_buf) << 16) / 360;
    }
}

void Grab_hide_grabber(NUFPAR *parser) {
    Grab_grabber->show_grabber = 0;
}

void Grab_can_drop(NUFPAR *parser) {
    Grab_grabber->flags |= 0x40;
}

void Grab_can_bounce_heavy(NUFPAR *parser) {
    Grab_grabber->flags |= 0x100;
}

void Grab_seek_to_plug(NUFPAR *parser) {
    Grab_grabber->flags |= 0x80;
}

void Grab_magnet(NUFPAR *parser) {
    Grab_grabber->flags |= 0x800;
}

void Grab_crane(NUFPAR *parser) {
    Grab_grabber->flags |= 0x200;
}

void Grab_not_active(NUFPAR *parser) {
    Grab_grabber->active = 0;
}

void Grab_swap_blowup(NUFPAR *parser) {
    Grab_grabber->flags |= 0x400;
}

void Grab_grab_effect(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->grab_effect = FindGameDebris(WORLD->debris_sys, parser->word_buf);
    }
}

void Grab_sfx(NUFPAR *parser) {
    i16 *sfx = 0;
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "idle") == 0) {
            sfx = &Grab_grabber->sfx[0];
        } else if (NuStrICmp(parser->word_buf, "move") == 0) {
            sfx = &Grab_grabber->sfx[1];
        } else if (NuStrICmp(parser->word_buf, "down") == 0) {
            sfx = &Grab_grabber->sfx[2];
        } else if (NuStrICmp(parser->word_buf, "grab") == 0) {
            sfx = &Grab_grabber->sfx[3];
        } else if (NuStrICmp(parser->word_buf, "drop") == 0) {
            sfx = &Grab_grabber->sfx[4];
        } else if (NuStrICmp(parser->word_buf, "up") == 0) {
            sfx = &Grab_grabber->sfx[5];
        } else if (NuStrICmp(parser->word_buf, "magnetattach") == 0) {
            sfx = &Grab_grabber->sfx[6];
        }
        if (sfx != 0 && NuFParGetWord(parser) != 0) {
            *sfx = GetSfxId(parser->word_buf);
        }
    }
}

void Grab_drop_when_disabled(NUFPAR *parser) {
    Grab_grabber->flags |= 0x1000;
}

void Grabber_Configure(WORLDINFO_s *world, char *config) {
    nuhspecial_s special;
    NUFPAR *parser;
    u8 active;
    if (VehicleArea != 0 || (world->current_level->flags & 0xe0) != 0 || world->grabber != 0) {
        return;
    }
    if (NuSpecialFind(world->current_gscn, &special, "grabber", 1) == 0) {
        return;
    }
    world->grabber = (GRABBER_s *)((world->buffer_ptr.addr + 15) & ~15u);
    world->buffer_ptr.void_ptr = world->grabber + 1;
    Grab_grabber = world->grabber;
    Grab_grabber->special = special;
    parser = NuFParCreateMem("grabbers", config, 0xffff);
    if (parser == 0) {
        return;
    }
    NuFParPushCom(parser, g_unk009392d8);
    active = 0;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "grabber_start") == 0) {
                Grab_grabber->move = 0;
                Grab_grabber->radius = 0.5f;
                Grab_grabber->speed = 1.0f;
                Grab_grabber->flags &= ~0x10;
                Grab_grabber->scale = 1.0f;
                Grab_grabber->invert_x = 0;
                Grab_grabber->flags |= 0x20;
                active = 1;
                Grab_grabber->character = g_unk00ad785c("grabbercontrol");
                Grab_grabber->min_rot = 0;
                Grab_grabber->max_rot = 0;
                Grab_grabber->rot_min_cur = 0;
                Grab_grabber->rot_max_cur = 0;
                Grab_grabber->start_ang = 0;
                Grab_grabber->show_grabber = 1;
                Grab_grabber->active = 1;
                Grab_grabber->grab_effect = -1;
                Grab_grabber->flags &= ~0x800;
                Grab_grabber->flags &= ~0x200;
                Grab_grabber->sfx[0] = GameAudio_GetSfxId(0x72);
                Grab_grabber->sfx[1] = GameAudio_GetSfxId(0x73);
                Grab_grabber->sfx[2] = GameAudio_GetSfxId(0x74);
                Grab_grabber->sfx[3] = GameAudio_GetSfxId(0x75);
                Grab_grabber->sfx[4] = GameAudio_GetSfxId(0x76);
                Grab_grabber->sfx[5] = GameAudio_GetSfxId(0x77);
                Grab_grabber->sfx[6] = GameAudio_GetSfxId(0x78);
            } else if (NuStrICmp(parser->word_buf, "grabber_end") == 0) {
                break;
            } else if (active != 0) {
                NuFParInterpretWord(parser);
            }
        }
    }
    NuFParDestroy(parser);
    if (Grab_grabber->character != -1) {
        Grab_grabber->character_model = APICharacterLoaded(Grab_grabber->character);
    } else {
        Grab_grabber->character_model = 0;
    }
    if (Grab_grabber->character_model != 0) {
        NuSpecialSetVisibility(&Grab_grabber->special, 0);
    } else {
        NuSpecialSetVisibility(&Grab_grabber->special, 1);
        Grab_grabber->character = -1;
    }
    Grab_grabber->matrix = *NuSpecialGetDrawMtx(&Grab_grabber->special);
    PCByteCopy(&Grab_grabber->initial_position, &Grab_grabber->matrix.m30, sizeof(NUVEC));
    NuSpecialFind(world->current_gscn, &Grab_grabber->shadow_special, "grabber_shadow", 1);
    world->grabber->platform_id = -1;
}

struct GRAB_OBJECT_CHAR {
    u8 pad0[0xfc];
    u32 flags; // 0xfc
};

struct GRAB_OBJECT_CDATA {
    u8 pad0[0x24];
    GRAB_OBJECT_CHAR *character; // 0x24
};

struct GRAB_OBJECT_MODEL {
    u8 pad0[0xc];
    void **anims; // 0xc
};

struct GameObject_s {
    u8 pad0[0x50];
    GRAB_OBJECT_MODEL *model; // 0x50
    GRAB_OBJECT_CDATA *cdata; // 0x54
    u8 pad58[0x8c - 0x58];
    nuvec_s start_pos; // 0x8c
    u8 pad98[0x94c - 0x98];
    nuvec_s context_pos; // 0x94c
    u8 pad958[0x980 - 0x958];
    f32 context_timer; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x9ba - 0x98c];
    i16 context_anim; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    u8 context; // 0x9c5
};

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

extern ClimbType_s ClimbTypes[32];
extern i32 g_unk00933cc8;
extern i16 g_unk00934b3c;
extern "C" i16 LEGOACT_FALL;
extern i32 g_unk00936978;

i32 Grabber_IsActiveGrabber(GameObject_s *object) {
    GRABBER_s *sys = WorldInfo_CurrentlyActive()->grabber;
    if (sys == 0) {
        return -1;
    }
    if ((object->cdata->character->flags & 0x80000) == 0) {
        return -1;
    }
    return sys->active != 0;
}

struct GRAB_MODEL {
    u8 pad0[0x14];
    i32 loaded; // 0x14
};

void *FUN_00629490(GRABBER_s *grabber, numtx_s *out) {
    if (grabber->character_model != 0 && grabber->bits.drawn && ((GRAB_MODEL *)grabber->character_model)->loaded != 0) {
        if (out != 0) {
            *out = grabber->grab_matrix;
        }
        return &grabber->grab_matrix.m30;
    }
    if (out != 0) {
        *out = numtx_identity;
    }
    return &grabber->grab_position;
}

struct GRAB_BLOWUP_TYPE {
    u8 pad0[0xa4];
    i16 particle_types[7]; // 0xa4
    u8 padb2[0xdc - 0xb2];
    char name[0x20]; // 0xdc
};

struct GIZMOBLOWUP_s { // size 0x128
    numtx_s mtx;       // 0x00
    u8 pad40[0xa0 - 0x40];
    u32 flags; // 0xa0
    u8 pada4[0xaa - 0xa4];
    u16 plug_mask; // 0xaa
    u8 padac[0xb0 - 0xac];
    GRAB_BLOWUP_TYPE *type; // 0xb0
    u8 padb4[0x11e - 0xb4];
    u8 pad11e;   // 0x11e
    u8 flags11f; // 0x11f
    u8 pad120[0x128 - 0x120];
};

struct GIZMO_s {
    GIZMOBLOWUP_s *blowup; // 0x00
};

struct PART_s {
    numtx_s mtx; // 0x00
    u8 pad40[0x80 - 0x40];
    nuvec_s velocity; // 0x80
    u8 pad8c[0xa4 - 0x8c];
    nuvec_s start; // 0xa4
    u8 padb0[0xe8 - 0xb0];
    f32 gravity; // 0xe8
    u8 padec[0x21a - 0xec];
    u8 flags21a; // 0x21a
    u8 pad21b[0x220 - 0x21b];
    GIZMOBLOWUP_s *blowup; // 0x220
};

void PartStop_Grabber(PART_s *part) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMOBLOWUP_s *blowup = part->blowup;
    if (blowup != 0) {
        u32 swap = part->flags21a & 1;
        numtx_s mtx = part->mtx;
        if (swap) {
            char name[32] = {0};
            NuStrCpy(name, blowup->type->name);
            NuStrCat(name, "_swap1");
            GIZMO_s *gizmo = GizmoFindByName(world->gizmo_sys, blowup_gizmotype_id, name);
            if (gizmo != 0) {
                GIZMOBLOWUP_s *swapped = gizmo->blowup;
                GizmoActivate(world->gizmo_sys, gizmo, 1, 0);
                GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
                GizmoBlowup_SetVisibility(blowup, 0);
                mtx.m30 = part->start.x;
                mtx.m31 = part->start.y;
                mtx.m32 = part->start.z;
                blowup = swapped;
            }
        }
        blowup->mtx = mtx;
        blowup->flags |= 0x10000;
        u32 flags = world->grabber->flags;
        if (!(flags & 0x40) && !(flags & 0x100)) {
            blowup->flags |= 0x800000;
        }
        GizmoBlowup_SetVisibility(blowup, 1);
    }
}

void PartKill_Grabber(PART_s *part, i32 unused) {
    GIZMOBLOWUP_s *blowup = part->blowup;
    nuvec_s *position = (nuvec_s *)&part->mtx.m30;
    i32 i;
    PlaySfx("Explode2", position);
    GameCam_Judder(GameCam, 0.5f, 0, position);
    for (i = 4; i < 7; ++i) {
        if (blowup->type->particle_types[i] != -1) {
            AddGameDebris(WORLD->debris_sys, blowup->type->particle_types[i], position);
        }
    }
    for (i = 0; i < 2; ++i) {
        if (blowup->type->particle_types[i] != -1) {
            AddFiniteShotPART(blowup->type->particle_types[i], position, 1);
        }
    }
    AddExplosion(position, 0.6f, 0.3f, 0, -1, 0x27);
    GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

struct GRAB_PLUG {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x28 - 0x1c];
    i32 blowup_index; // 0x28
};

void PartMove_Grabber(PART_s *part, f32 dt) {
    GIZMOBLOWUP_s *blowup = part->blowup;
    nuvec_s *pos = (nuvec_s *)&part->mtx.m30;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    nuvec_s probe = *pos;
    f32 dist;
    nuvec_s tmp;
    probe.y -= 0.4f;
    PushAway(&probe, 0.4f, 0, 0, 0, 0, 5.5f, 1);
    f32 ground = GameShadow(0, pos, 1.0f, 0);
    nuvec_s probe2 = *pos;
    probe2.y = ground;
    GRAB_PLUG *plug = (GRAB_PLUG *)Plug_FindNearest(world->plug_sys, &probe2, &dist, 1, blowup->plug_mask, 0);
    if (plug != 0) {
        if (dist < g_unk009392d4 * 0.5625) {
            part->velocity.x += (plug->pos.x - pos->x) * g_unk00939430 * dt;
            part->velocity.z += dt * ((plug->pos.z - pos->z) * g_unk00939430);
            NuVecAdd(&tmp, &part->velocity, pos);
        }
    }
    pos->x += part->velocity.x * dt;
    part->mtx.m31 += dt * part->velocity.y;
    part->velocity.y += part->gravity * dt;
    part->mtx.m32 += part->velocity.z * dt;
}

void PartImpact_Grabber(PART_s *part) {
    GIZMOBLOWUP_s *blowup = part->blowup;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    f32 dist;
    GRAB_PLUG *plug = (GRAB_PLUG *)Plug_FindNearest(world->plug_sys, (nuvec_s *)&part->mtx.m30, &dist, 1, blowup->plug_mask, 0);
    if (plug != 0 && dist < g_unk009392d4 * 0.5625) {
        Plug_Plug(plug, 0, blowup->plug_mask);
        plug->blowup_index = blowup - world->gizmo_blowups;
        GizmoBlowup_SetVisibility(blowup, 1);
        GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
        blowup->flags11f &= ~0x20;
        KillPart(part, 0);
    }
}

struct Unk601ac0GameChar {
    u8 pad0[0xf0 - 0x0];
    u32 b0_14 : 15;
    u32 ghost : 1;
};

struct Unk601ac0CharData {
    char pad0[0x24];
    Unk601ac0GameChar *game_character;
};

struct Unk601ac0Obj {
    char pad0[0x54];
    Unk601ac0CharData *character_data;
};

// from lb1 gameapi/grabber_unk.cpp
i32 IsGrabbable(GameObject_s *object) {
    return !((Unk601ac0Obj *)object)->character_data->game_character->ghost;
}

// from lb1 gameapi/grabber_unk.cpp
void Unk00629eb0(char *a, char *b) {
    if (a && b) {
        char *p = *(char **)(a + 0x47cc);
        if (p) {
            *(f32 *)(b + 0x2810) = *(f32 *)(p + 0x58c);
            *(f32 *)(b + 0x2814) = *(f32 *)(p + 0x584);
            *(f32 *)(b + 0x2818) = *(f32 *)(p + 0x594);
            *(u8 *)(b + 0x281c) = *(u8 *)(p + 0x672);
            *(u8 *)(b + 0x281d) = *(u8 *)(p + 0x673);
        } else {
            *(f32 *)(b + 0x2814) = 2000000.0f;
        }
    }
}

// from lb1 gameapi/faders_unk.cpp
void Unk_0062b8d0(void) {
}
