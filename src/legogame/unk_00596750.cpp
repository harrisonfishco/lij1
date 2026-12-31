// legogame/unk_00596750.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/legogame/windowoptions_unk.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Unk_lb1x00408730_s {
    u8 unk_00[0x430];
    i32 value; // 0x430
    i32 Get();
};

struct Unk_lb1x00408760_s {
    u8 unk_00[0x448];
    i32 value; // 0x448
    i32 Get();
};

struct Unk_lb1x00408770_s {
    u8 unk_00[0x44c];
    u8 value; // 0x44c
    u8 Get();
};

struct PC_DEVICE_BACKEND {
    u8 unk_00[0x62c];
    u32 aspect_mode; // 0x62c
    u32 GetAspectMode();
};

struct OPTIONSSAVE_s {
    u8 pad0[0x3 - 0x0];
    u8 sound_volume;  // 0x03
    u8 music_volume;  // 0x04
    u8 master_volume; // 0x05
    u8 music_enabled; // 0x06
    u8 pad7[0xb - 0x7];
    u8 widescreen; // 0x0b
};

struct Unklb1x_408_900Game {
    u8 pad0[4];
    OPTIONSSAVE_s options_save; // 0x04
};

// View of the PCSettingsManager fields InitOnce reads.
struct Unklb1x_408_900Settings {
    u8 pad0[0x430];
    i32 widescreen; // 0x430
    u8 pad434[0x440 - 0x434];
    i32 sfxvolume;     // 0x440
    i32 music_volume;  // 0x444
    i32 master_volume; // 0x448
    u8 music_enabled;  // 0x44c

    i32 GetSfxVolume() {
        return sfxvolume;
    }

    i32 GetMusicVolume() {
        return music_volume;
    }

    i32 GetMasterVolume() {
        return master_volume;
    }
};

typedef struct vufnt_s VUFNT;

#include "lb1/nu2api/numath/nuinline_unk.h"

// TCS layout, from saga-pc legoapi/menus/core/text.h
typedef struct textcrawl_s {   // size 0x10
    i16 *heading_text;         // 0x0
    i16 *vehicle_bonus_text;   // 0x4
    i16 *character_bonus_text; // 0x8
    u8 paragraph_count;        // 0xc
    i8 area;                   // 0xd
    u8 unknown_0e[2];          // 0xe
} TEXTCRAWL;

struct TextCrawlArea {
    u8 pad0[0x78 - 0x0];
    i16 name_id; // 0x78
    u8 pad7a[0x7c - 0x7a];
    i32 flags; // 0x7c
    u8 pad80[0x8a - 0x80];
    i8 episode_index; // 0x8a
    i8 area_index;    // 0x8b
    u8 pad8c[0x98 - 0x8c];
    i16 text_id;        // 0x98
    u8 paragraph_count; // 0x9a
    u8 pad9b[0xac - 0x9b];
};

struct TextCrawlEpisode { // size 0x20
    i16 name_id;          // 0x0
    i16 text_id;          // 0x2
    char pad4[0x20 - 4];
};

struct TextCrawlMission {
    char pad0[4];
    i16 name_id; // 0x4
    i16 text_id; // 0x6
};

struct TextViewPad {
    u32 pad0;
    u32 buttons_held; // 0x04
};

struct TextViewPlayer {
    u8 pad0[0x1114 - 0x0];
    TextViewPad *pad; // 0x1114
};

struct MENU_s {
    u8 pad0[0x0a];
    i16 selected_row; // 0x0a
    u8 pad0c[2];
    i16 first_row; // 0x0e
    u8 pad10[2];
    i16 last_row; // 0x12
    u8 pad14[0x34 - 0x14];
    i32 selected_item; // 0x34
    u8 pad38[0x68 - 0x38];
    i32 cancel_pressed; // 0x68
    i32 up_held;        // 0x6c
    i32 down_held;      // 0x70
    u8 pad74[0x90 - 0x74];
    f32 item_scale; // 0x90
    f32 draw_x;     // 0x94
    f32 draw_y;     // 0x98
    u8 pad9c[0xa4 - 0x9c];
    f32 centre_offset; // 0xa4
};

struct TextResetView {
    u8 pad0[0x5328 - 0x0];
    i32 enabled;
};

struct TextFontView {
    u8 pad0[0x5328 - 0x0];
    VUFNT *font;
};

#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nurand.h"

struct TEXTENTRY {
    i16 *text_id;
    i16 value;
    i16 pad;
};

// from saga legoapi/core/input/timer.cpp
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

f32 Unk_InlineUser_00596750(i32 angle) {
    return NuSinApprox(angle);
}

extern "C" void ResetTimer(TIMER *timer, f32 reset_time) {
    timer->last_time_elapsed = reset_time;
    timer->time_elapsed = reset_time;
    timer->time_elapsed_mod_seconds = NuFmod(reset_time, 1.0f);
    timer->update_count = 0;
}

extern "C" f32 FRAMETIME;

// from saga-pc legoapi/timing.cpp
void UpdateTimer(TIMER *timer) {
    timer->last_time_elapsed = timer->time_elapsed;
    timer->time_elapsed += FRAMETIME;
    timer->time_elapsed_mod_seconds += FRAMETIME;

    while (timer->time_elapsed_mod_seconds >= 1.0f) {
        timer->time_elapsed_mod_seconds -= 1.0f;
    }

    if (timer->update_count >= 0xffffffffu) {
        return;
    }

    timer->update_count++;
}

struct GameTimingLevel {
    char pad0[0x64];
    i32 flags;
};

struct GameTimingArea {
    char pad0[0x7c];
    u8 flags;
};

struct GameTimingWorld {
    char pad0[0x124];
    i32 area_index;
    char pad128[4];
    GameTimingLevel *current_level;
    GameTimingArea *area;
};

i32 GetMenuID();
extern f32 g_unk00aca83c;
extern f32 g_unk00aca890;
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern i32 g_unk009630cc;
i32 MenuAutosaveBusyCheck(void);
extern i32 g_unk00aca458;
extern f32 g_unk00acb078;
extern f32 g_unk00acb07c;
extern i32 screendump;
extern TIMER PauseTimer;
extern f32 DoubleScoreTime;
extern struct TIMER_s g_unk00a90ca8;
extern TIMER g_unk00a96040;
extern TIMER_s JoinInTimer;
extern i32 g_unk00a97d34;
extern GameObject_s *Player[8];
extern TIMER g_unk00a95fa4;
extern TIMER g_unk00a96050;
extern TIMER g_unk00a95fd0;
extern TIMER SuperStoryTimer;
extern i32 ChallengeMode;
extern TIMER ChallengeTimer;
extern AREASAVE_s *Game_AreaSave;

struct GameTimingAreaSave {
    i32 pad0[2];
    f32 challenge_time;
};

void EndChallenge(i32 mode, i32 b);
typedef struct MISSIONSYS_s MISSIONSYS;
i32 Mission_CurrentState(MISSIONSYS_s *ms);

struct GameTimingMission {
    char pad0[0x10];
    u16 time;
};

struct GameTimingMissionSys {
    i32 pad0;
    GameTimingMission *active_mission;
    TIMER timer;
};

extern MISSIONSYS *MissionSys;
struct Unk4b7890Obj;
void FUN_004b7890(Unk4b7890Obj *obj, i32 mode, i32 b);
void UpdateGameMessages(void);
extern i32 g_unk009cca68;
extern struct TIMER_s g_unk00a90c38;
extern i32 menu_flash;
extern f32 g_unk00a90cc0;
extern f32 g_unk00a9607c;
extern f32 MainRenderTime;
extern f32 MainRenderTargetTime;

// TCS layout, from saga-pc legoapi/core/input/timing.h
typedef struct main_frame_counters_s { // size 0x5
    i8 warmup_frame;                   // 0x0
    i8 every_frame;                    // 0x1
    i8 alternate_frame;                // 0x2
    i8 third_frame;                    // 0x3
    i8 fourth_frame;                   // 0x4
} MAINFRAMECOUNTERS;

extern MAINFRAMECOUNTERS MainFrameCounters;

// from saga-pc legoapi/timing.cpp
void ResetFrameCounters(void) {
    MainFrameCounters.warmup_frame = 0;
    MainFrameCounters.every_frame = -1;
    MainFrameCounters.alternate_frame = -1;
    MainFrameCounters.third_frame = -1;
    MainFrameCounters.fourth_frame = -1;
}

extern i32 do_multiframe_update;

// from saga-pc legoapi/timing.cpp
void UpdateFrameCounters(void) {
    if (do_multiframe_update != 0) {
        if (MainFrameCounters.warmup_frame > 0) {
            MainFrameCounters.every_frame = 1;
            MainFrameCounters.alternate_frame = (MainFrameCounters.alternate_frame + 1) & 1;
            if (++MainFrameCounters.third_frame == 3) {
                MainFrameCounters.third_frame = 0;
            }
            MainFrameCounters.fourth_frame = (MainFrameCounters.fourth_frame + 1) & 3;
        } else {
            ++MainFrameCounters.warmup_frame;
        }
        return;
    }

    ResetFrameCounters();
}
