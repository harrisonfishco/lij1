// legogame/unk_0046cd40.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include "lb1/gameapi/sfx_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legogame/gamehint.cpp
f32 CurrentHintAlpha(void) {
    f32 alpha;
    f32 fade_start;
    if (hintsys.active_hint == NULL) {
        return 0.0f;
    }
    alpha = 1.0f;
    if (hintsys.active_hint->display_duration > 0.0f) {
        fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
        if (hintsys.display_elapsed >= fade_start) {
            alpha = 1.0f - (hintsys.display_elapsed - fade_start) / (hintsys.active_hint->display_duration - fade_start);
            if (alpha <= 0.0f) {
                alpha = 0.0f;
            }
        }
    }
    return alpha * hintsys.alpha;
}

extern i32 TerrShapeAdjCnt;

// from lb1 gameapi/gamelib/terrain.c
void Unk_0046d0e0(void) {
    TerrShapeAdjCnt = 0;
}

// from lb1 legogame/unk_004782f0.cpp
i32 Unk_0046d9f0(void) {
    return 0;
}

struct Unk47e300State {
    u8 pad0[0x14 - 0x0];
    i32 state;
    f32 time;
    f32 duration;
};

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad0[0x14 - 0x0];
    u8 *area; // 0x14
    u8 pad18[0x1c - 0x18];
    u32 *score; // 0x1c
    u8 pad20[0x84 - 0x20];
    u32 remaining[2]; // 0x84
    u32 collected[2]; // 0x8c
    u8 pad94[0xae - 0x94];
    u8 challenge; // 0xae
    u8 mission;   // 0xaf
    u8 padb0[0xb8 - 0xb0];
    u32 flags; // 0xb8
    u8 padbc[0xbd - 0xbc];
    u8 count_c1; // 0xbd
    u8 padbe[0x134 - 0xbe];
    Unk47c410Kind *kind; // 0x134
};

extern "C" void NextStatusStage(StatusPacket64 *packet);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

// from lb1 legogame/unk_004782f0.cpp
void FUN_004702a0(Unk47e300State *stage, void *packet, f32 elapsed) {
    switch (stage->state) {
        case 0:
            stage->state = 1;
            stage->time = 0.0f;
            stage->duration = 6.5f;
            break;
        case 1: {
            f32 previous = stage->time;
            stage->time = stage->time + elapsed;
            if (stage->time >= stage->duration) {
                NextStatusStage((StatusPacket64 *)packet);
            } else if (previous < 0.5f && stage->time >= 0.5f) {
                GameAudio_PlaySfx(0x34, 0, 0, 0);
                NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
            } else if (previous < 4.0f && stage->time >= 4.0f) {
                PlaySfx("Char_Icon_App", 0);
            }
            break;
        }
    }
}

extern "C" void NextStatusStage(StatusPacket64 *packet);

// from lb1 legogame/unk_004782f0.cpp
void FUN_00470720(i32 unused, StatusPacket64 *packet) {
    NextStatusStage(packet);
}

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

typedef struct STATUSPACKET_s STATUSPACKET_s;

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

#define STATUS_STEP_RUNNING 1

#define STATUS_STEP_START 0
