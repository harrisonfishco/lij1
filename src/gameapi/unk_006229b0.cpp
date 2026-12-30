// gameapi/unk_006229b0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include <stdio.h>

struct Unk0064cdd0Entry {
    char pad0[0xc];
    i32 id;
    char pad1[0x2c - 0x10];
};

struct RumbleSlot621300 {
    f32 f0; // amount
    f32 f1; // time left
    f32 f2; // duration
    f32 f3; // buzz time
    u8 b;   // buzz frames
    u8 pad[3];
};

extern RumbleSlot621300 g_unk00ad2424[];
extern u8 g_unk00ad24a4[];

struct STATUS_STAGE_s {                                                                          // size 0x20
    void (*draw_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, i32 arg2);   // 0x00
    void (*update_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, f32 arg2); // 0x04
    void (*skip_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1);             // 0x08
    i32 type;                                                                                    // 0x0c
    i16 panel_object;  // 0x10 level object drawn on the background grid
    u8 shown;          // 0x12
    u8 pad_13;         // 0x13
    i32 step;          // 0x14
    f32 step_time;     // 0x18
    f32 step_duration; // 0x1c
};

extern struct STATUS_STAGE_s *StatusStages;

extern struct STATUS_STAGE_s *StatusStages;

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

/* STATUS_STAGE_s.step: StatusStage_Reset sets STATUS_STEP_WAITING until the status background starts the stage
 * (DrawStatusBG_*); each update callback sets itself up in STATUS_STEP_START. The stages with one timed step run
 * it as STATUS_STEP_RUNNING; the others name their steps in gamestatus.c and status_alternate.cpp. The prompt
 * stage waits for the choice in PROMPT_STEP_CHOOSE. */
#define STATUS_STEP_WAITING -1

static void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 buzz, i32 priority) {
    RumbleSlot621300 *r = g_unk00ad2424;
    for (i32 i = 0; i < 2; i++, r++) {
        if (g_unk00ad24a4[i] != 0 && (pad == -1 || pad == i)) {
            if (duration > 0.0f) {
                if (r->f1 <= 0.0f || r->f1 / r->f2 * r->f0 < duration) {
                    r->f1 = r->f2 = r->f0 = duration;
                }
            }
            if (buzz > r->f3) {
                r->f3 = buzz;
            }
            if (priority > 0 && ++priority > r->b) {
                r->b = (u8)priority;
            }
        }
    }
}
// Status stage and packet, at the offsets this file's functions use.
struct StatusPacket64;

struct StatusStage64 {
    void (*draw_callback)(StatusStage64 *stage, StatusPacket64 *packet, i32 current);
    u8 pad4[0xc - 0x4];
    i32 type;
    u8 pad10[0x12 - 0x10];
    u8 shown;
    u8 pad13[0x14 - 0x13];
    i32 step;
    f32 step_time;
    f32 f1c;
};

struct StatusPacket64 {
    u8 pad0[0x10 - 0x0];
    void (*draw_background_callback)(StatusPacket64 *packet);
    u8 pad14[0x20 - 0x14];
    void *area;
    u8 pad24[0x2c - 0x24];
    char rumble0[0x14];
    char rumble1[0x14];
    u8 pad54[0x64 - 0x54];
    f32 previous_best;
    f32 new_best;
    f32 elapsed;
    f32 stage_delay;
    u8 pad74[0xae - 0x74];
    u8 challenge;
    u8 mission;
    u8 padb0[0xb8 - 0xb0];
    u32 flags;
    u8 status_flags;    // 0xbc
    u8 minikit_current; // 0xbd
    u8 minikit_max;
    u8 minikit_count; // 0xbf
    i8 current;
    u8 padc1[0xc3 - 0xc1];
    u8 newly_completed;
    u8 padc4[0xd0 - 0xc4];
    i8 stage_types[0x128 - 0xd6];
    i16 area_id;
    i16 next_area;
    u8 pad126[0x128 - 0x126];
    StatusStage64 *previous2;
    StatusStage64 *previous;
    StatusStage64 *stage;
    StatusStage64 *next;
};

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/nucore/nustring.h"

// The status screen packet, as InitStatusScreen (saga name) fills it.
struct StatusAreaData64d2c0 {
    u8 pad0[0x7c - 0x0];
    u32 flags;
    u8 pad80[0x82 - 0x80];
    i8 cheat;
    u8 pad83[0x88 - 0x83];
    u16 trial_time;
    i8 episode_index;
    i8 area_index;
    u8 pad8c[0x94 - 0x8c];
    u32 true_hero_targets[2];
    u8 pad9c[0xac - 0x9c];
};

struct StatusEpisode64d2c0 {
    char pad0[4];
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    char pad1a[0x20 - 0x1a];
};

struct StatusAreaSave64d2c0 {
    u8 true_hero[2];  // 0x0
    u8 complete;      // 0x2
    u8 area_complete; // 0x3
    u8 minikits;      // 0x4
    u8 minikit_count; // 0x5
    u8 minikit_done;  // 0x6
    u8 flags;         // 0x7
    f32 best_time;    // 0x8
};
struct StatusPacketlb1x_64d_2c0;

struct StatusPacketlb1x_64d_2c0 {
    void *lsw_packet;
    i32 (*init_callback)(void *world, StatusPacketlb1x_64d_2c0 *p);
    char pad8[0x14 - 8];
    void (*area_callback)(StatusAreaData64d2c0 *area);       // 0x14
    void (*completed_callback)(StatusPacketlb1x_64d_2c0 *p); // 0x18
    void (*final_callback)(StatusPacketlb1x_64d_2c0 *p);     // 0x1c
    StatusAreaData64d2c0 *area;                              // 0x20
    StatusEpisode64d2c0 *episode;                            // 0x24
    u32 *score;                                              // 0x28
    struct MISSIONDATA_s *mission;                           // 0x2c
    char rumble0[0x14];                                      // 0x30
    char rumble1[0x14];                                      // 0x44
    f32 area_time;                                           // 0x58
    f32 collected_score;                                     // 0x5c
    f32 true_hero_target;                                    // 0x60
    f32 true_hero_percent;                                   // 0x64
    f32 previous_best_time;                                  // 0x68
    f32 new_best_time;                                       // 0x6c
    f32 elapsed_time;                                        // 0x70
    f32 f74;
    u32 previous_best_score; // 0x78
    u32 new_best_score;      // 0x7c
    u32 original_score;      // 0x80
    u32 reward_score;        // 0x84
    u32 time_reward_score;   // 0x88
    u32 final_reward_score;  // 0x8c
    u32 coins_remaining[2];  // 0x90
    u32 coins_collected[2];  // 0x98
    i32 new_minikits;        // 0xa0
    i32 fa4;                 // 0xa4
    i32 fa8;
    i16 player_models[2]; // 0xac
    u8 player_active[2];  // 0xb0
    u8 challenge_state;   // 0xb2
    u8 mission_state;     // 0xb3
    f32 superstory_time;  // 0xb4
    u32 superstory_score; // 0xb8

    struct { // 0xbc
        u32 init : 1;
        u32 f1 : 1;
        u32 true_hero : 1;
        u32 next_in_chapter : 1;
        u32 minikit_gold : 1;
        u32 bonus_winner : 1;
        u32 free_play : 1;
        u32 vehicle : 1;
        u32 bonus : 1;
        u32 super_bonus : 1;
        u32 super_story : 1;
        u32 paused : 1;
        u32 f12 : 1;
    } flags;

    u8 status_flags;  // 0xc0
    u8 minikit_count; // 0xc1
    u8 fc2;           // 0xc2
    u8 minikit_max;   // 0xc3
    u8 fc4;           // 0xc4
    u8 stage_count;   // 0xc5
    i8 current;       // 0xc6
    char padc7[0xc9 - 0xc7];
    u8 newly_completed;       // 0xc9
    u8 previous_completion;   // 0xca
    u8 previous_gold_bricks;  // 0xcb
    u8 displayed_gold_bricks; // 0xcc
    u8 completion_shown;      // 0xcd
    i8 pending_area;          // 0xce
    char padcf[0xd6 - 0xcf];
    i8 stage_types[0x28];   // 0xd6
    u8 stage_enabled[0x28]; // 0xfe
    i8 chapter;             // 0x126
    char pad127;
    i16 area_id;   // 0x128
    i16 next_area; // 0x12a
    i8 episode_id; // 0x12c
    char pad12d[0x13c - 0x12d];
    Unk0064cdd0Entry *next_stage; // 0x13c
};

struct StatusWorld64d2c0 {
    char pad0[0x114];
    i32 loaded;
    char pad118[0x12c - 0x118];
    i32 current_level;
    StatusAreaData64d2c0 *area;
};

struct StatusInitObjectlb1x_64d_2c0 {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0xb88 - 0x200];
    u32 *coin_packet;
    char padb8c[0x15b0 - 0xb8c];
    i16 id;
};
struct MISSIONSYS;

typedef struct MISSIONDATA_s MISSIONDATA;
struct StatusWorld64;
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;
struct StatusArea64;

#define STATUS_AREA(i) (((StatusAreaData64d2c0 *)g_unklb1x00aca554)[i])
#define STATUS_EPISODE(i) (((StatusEpisode64d2c0 *)g_unklb1x00ad11c0)[i])
#define STATUS_SAVE ((StatusAreaSave64d2c0 *)g_unklb1x00aca594)
#define STATUS_WORLD ((StatusWorld64d2c0 *)WORLD)
#define STATUS_PLAYER(i) ((StatusInitObjectlb1x_64d_2c0 *)Player[i])
extern "C" void *PCInputInstance;
extern i32(__stdcall *g_unk02a17b60)(void *, i32, i32, i32);

// name is a pairing hint (saga-pc-guess): verify
void fun_lb1x00485010(void) {
    g_unk02a17b60(PCInputInstance, 0x10, 0, 0);
}

extern f32 g_unk00918a64;

extern "C" f32 StatusIconsOnOff(f32 blend) {
    i32 angle = (i32)((f64)blend * 16384.0);
    f32 position = (STATSPOSY - g_unk00918a64) * NuSinApprox(angle) + g_unk00918a64;
    return position;
}
struct StatusWorld64;

extern i32 g_unk00939940;
struct StatusWorld64;

extern "C" i32 AddGameDebris(void *system, i32 type, NUVEC *position);

void FUN_00623150(void *message);

f32 slidetime = 0.25f;

extern f32 jibberlen;

extern f32 slideseek;

f32 pop_timer = 0.0f;

i32 currentminikit = 0;

i32 UpdateNewMiniKits(STATUSPACKET_s *packet, STATUS_STAGE_s *stage) {
    if (stage->step_time > stage->step_duration) {
        stage->step_time = 0.0f;
        currentminikit = (i32)((u32)currentminikit + 1u);
        pop_timer = 0.5f;
        slideseek = 1.0f;
        return 1;
    }
    if (stage->step_time > stage->step_duration - jibberlen - slidetime && stage->step_time <= stage->step_duration - jibberlen) {
        slideseek = (stage->step_duration - stage->step_time - jibberlen) / slidetime;
    }
    return 0;
}

void FUN_00623150(void *message) {
    NewStatusRumbleBuzz(-1, 0.0f, 0.0f, 1);
    AddGameDebris(*(void **)((char *)WORLD + 0x138), g_unk00939940, (NUVEC *)((char *)message + 0x7c));
}

extern f32 g_unk00938d24;
extern i16 *g_unk00a902b4;
extern "C" char **TTab;
extern i16 *g_unk00a902bc;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);
extern "C" void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_seconds, char *out);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void FUN_00623c00(StatusPacket64 *packet, f32 position, i32 alpha) {
    f32 y = g_unk00938d24 * position;
    char time[256];
    char previous[256];
    char *title;
    i32 red;
    i32 green;
    if (packet->new_best != 0.0f) {
        title = g_unk00a902b4 ? TTab[*g_unk00a902b4] : TTab[-1];
        red = 0;
        green = 255;
    } else {
        title = g_unk00a902bc ? TTab[*g_unk00a902bc] : TTab[-1];
        red = 255;
        green = 0;
    }
    {
        f32 title_y = (f64)y + (f64)0.15f;
        SmartTextEx(title, 0.0f, title_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, 0, 1.7f, 1, 0, 0, (u8)alpha);
    }
    {
        f32 value = packet->new_best != 0.0f ? packet->new_best : packet->elapsed;
        Text_MakeTime(value, 1, 1, 1, time);
    }
    {
        f32 time_y = (f64)y + 0.0;
        Text3DEx(time, 0.0f, time_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255, alpha);
    }
    Text_MakeTime(packet->previous_best, 1, 1, 1, time);
    NuStrCpy(previous, "(");
    NuStrCat(previous, time);
    NuStrCat(previous, ")");
    {
        f32 previous_y = (f64)y - (f64)0.15f;
        Text3DEx(previous, 0.0f, previous_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255, (u8)alpha >> 1);
    }
}

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void Unk_00624830(void) {
}

// from lb1 gameapi/gamestatus_lsw_unk.cpp
void Unk_00624ca0(char *unused) {
}

struct StatusArea64 {
    u8 pad0[0x60 - 0x0];
    i16 level;
    u8 pad62[0x7c - 0x62];
    u8 flags;
    u8 pad7d[0x80 - 0x7d];
    u8 index;
    u8 pad81[0x8a - 0x81];
    u8 episode;
    u8 area_index;
    u8 pad8c[0xac - 0x8c];
};
struct StatusWorld64;
struct WORLDINFO_s;

struct StatusWorld64 {
    char pad0[0x12c];
    i32 f12c;
};

struct StatusMission64 {
    char pad0[2];
    i16 level;
    char pad4[0x12 - 4];
    i8 index;
};

struct MISSIONSYS {
    char pad0[4];
    StatusMission64 *active;
};
