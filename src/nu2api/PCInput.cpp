// nu2api/PCInput.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

// FUNCTION: LEGOINDY 0x00519750
extern "C" i32 NuPad_Interface_GetMaxDevices(void) {
    return 14;
}

// saga-pc's key queue pointers (PCInput.cpp), adjacent volatile bytes in
// .data: the head at 0x9cb398, the tail at 0x9cb399, both zero until the
// keyboard handler runs
// GLOBAL: LEGOINDY 0x009cb398
static volatile u8 PcKeyQueueHead = 0;
// GLOBAL: LEGOINDY 0x009cb399
static volatile u8 PcKeyQueueTail = 0;

typedef struct FRAME_PAD {        // size 0xa4
    i32 device;                   // 0x00
    i32 slot;                     // 0x04
    i32 stage;                    // 0x08
    i32 id;                       // 0x0c
    i32 digital_left_x;           // 0x10
    i32 digital_left_y;           // 0x14
    i32 digital_right_x;          // 0x18
    i32 digital_right_y;          // 0x1c
    f32 left_x_normal;            // 0x20
    f32 left_y_normal;            // 0x24
    f32 left_x_unknown;           // 0x28
    f32 left_y_unknown;           // 0x2c
    f32 left_x_unknown2;          // 0x30
    f32 left_y_unknown2;          // 0x34
    f32 right_x_normal;           // 0x38
    f32 right_y_normal;           // 0x3c
    f32 right_x_unknown;          // 0x40
    f32 right_y_unknown;          // 0x44
    f32 right_x_unknown2;         // 0x48
    f32 right_y_unknown2;         // 0x4c
    u8 reserved_50[0x20];         // 0x50
    u32 digital_buttons;          // 0x70
    u32 digital_buttons_prev;     // 0x74
    u32 digital_buttons_pressed;  // 0x78
    u32 digital_buttons_released; // 0x7c

    union { // size 0x4
        u32 flags;

        struct {                             // size 0x4
            i32 has_analog_sticks : 1;       // 0x80:0
            i32 has_analog_buttons : 1;      // 0x80:1
            i32 is_valid : 1;                // 0x80:2
            i32 must_have_analog_sticks : 1; // 0x80:3
        };
    }; // 0x80

    u8 reserved_84[4];        // 0x84
    u8 deadzone;              // 0x88
    u8 deadzone_max;          // 0x89
    u8 button_threshold;      // 0x8a
    u8 reserved_8b[5];        // 0x8b
    u8 analog_right_x;        // 0x90
    u8 analog_right_y;        // 0x91
    u8 analog_left_x;         // 0x92
    u8 analog_left_y;         // 0x93
    u8 analog_left_pad_right; // 0x94
    u8 analog_left_pad_left;  // 0x95
    u8 analog_left_pad_up;    // 0x96
    u8 analog_left_pad_down;  // 0x97
    u8 analog_triangle;       // 0x98
    u8 analog_circle;         // 0x99
    u8 analog_cross;          // 0x9a
    u8 analog_square;         // 0x9b
    u8 analog_l1;             // 0x9c
    u8 analog_r1;             // 0x9d
    u8 analog_l2;             // 0x9e
    u8 analog_r2;             // 0x9f
    u8 extra_axis_x;          // 0xa0
    u8 extra_axis_y;          // 0xa1
    u8 reserved_a2[2];        // 0xa2
} FRAME_PAD;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOINDY 0x00519760
extern "C" void NuPadOpenPS(FRAME_PAD *pad) {
    pad->flags |= 4;
}

// FUNCTION: LEGOINDY 0x00519770
void Unk_00519770(void) {
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOINDY 0x00519780
extern "C" void NuPadClosePS(FRAME_PAD *pad) {
    pad->flags &= ~4;
}

// FUNCTION: LEGOINDY 0x00519850
void Unk_00519850(void) {
}

// FUNCTION: LEGOINDY 0x00519930
void Unk_00519930(void) {
}

// FUNCTION: LEGOINDY 0x00519960
void Unk_00519960(void) {
}

// GLOBAL: LEGOINDY 0x009cb38c
extern i32 g_unk009cb38c;

// FUNCTION: LEGOINDY 0x00519a80
i32 Unk_00519a80(void) {
    return g_unk009cb38c;
}

// GLOBAL: LEGOINDY 0x009cb35c
extern i32 g_unk009cb35c;

// FUNCTION: LEGOINDY 0x00519a90
i32 Unk_00519a90(void) {
    return g_unk009cb35c;
}

// GLOBAL: LEGOINDY 0x009cb358
extern i32 g_unk009cb358;

// FUNCTION: LEGOINDY 0x00519be0
void Unk_00519be0(void) {
    g_unk009cb358 = 7;
}

// FUNCTION: LEGOINDY 0x00519bf0
void Unk_00519bf0(void) {
    g_unk009cb358 = 3;
}

// FUNCTION: LEGOINDY 0x00519c00
void Unk_00519c00(void) {
    g_unk009cb358 = 0;
}

// FUNCTION: LEGOINDY 0x0051a220
void Unk_0051a220(void) {
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOINDY 0x0051a420
extern "C" void NuKeyFlush(void) {
    PcKeyQueueHead = PcKeyQueueTail;
}
