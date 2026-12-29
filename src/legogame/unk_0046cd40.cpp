// legogame/unk_0046cd40.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>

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

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad0[0x20];
    u8 *area; // 0x20
    u8 pad24[0x28 - 0x24];
    u32 *score; // 0x28
    u8 pad2c[0x90 - 0x2c];
    u32 remaining[2]; // 0x90
    u32 collected[2]; // 0x98
    u8 pada0[0xb2 - 0xa0];
    u8 challenge; // 0xb2
    u8 mission;   // 0xb3
    u8 padb4[0xbc - 0xb4];
    u32 flags; // 0xbc
    u8 pad_c0;
    u8 count_c1; // 0xc1
    u8 padc2[0x138 - 0xc2];
    Unk47c410Kind *kind; // 0x138
};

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
