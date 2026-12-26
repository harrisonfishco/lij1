// legoapi/credits.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/credits.h"
#include "legoapi/render/core/render.h"
#include "legoapi/world/levels/levels.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct credit_record_s { // size 0x18
    char *text;          // 0x00
    f32 x;               // 0x04
    f32 y;               // 0x08
    f32 scale;           // 0x0c
    u8 colour[4];        // 0x10
    u8 alignment;        // 0x14
    i8 type;             // 0x15
    u8 reserved[2];      // 0x16
};

typedef struct credit_type_s { // size 0x18
    char *name;                // 0x00
    f32 scale;                 // 0x04
    f32 width;                 // 0x08
    u8 default_colour[4];      // 0x0c
    u8 colour[4];              // 0x10
    u8 reserved[3];            // 0x14
    i8 type;                   // 0x17
} CREDIT_TYPE;

// GLOBAL: LEGOINDY 0x00938df4
static f32 Credits_Duration = 120.0f;
static f32 CreditsSize = 0;
extern "C" { // GLOBAL: LEGOINDY 0x00ad2598
    CREDIT_RECORD *CreditList = NULL;
    // GLOBAL: LEGOINDY 0x00ad25a8
    f32 CreditsFinishedTime = 0.0f;
    // GLOBAL: LEGOINDY 0x00ad25ac
    i32 CreditsFlag = 0;
    // GLOBAL: LEGOINDY 0x00ad25b0
    f32 CreditsAlpha = 0.0f;
}
extern "C" { // GLOBAL: LEGOINDY 0x00ad25a0
    f32 CreditsTime = 0.0f;
}
static CREDIT_TYPE CreditType[5] = {
    {"heading", 0.4f, 1.65f, {255, 255, 255, 128}, {0, 0, 0, 0}, {0, 0, 0}, 0},
    {"company", 0.6f, 1.65f, {255, 255, 255, 128}, {0, 0, 0, 0}, {0, 0, 0}, 0},
    {"title", 0.35f, 0.825f, {255, 255, 255, 128}, {0, 0, 0, 0}, {0, 0, 0}, 0},
    {"name", 0.4f, 0.825f, {255, 255, 255, 128}, {0, 0, 0, 0}, {0, 0, 0}, 0},
    {"credit", 0.45f, 1.65f, {255, 255, 255, 128}, {0, 0, 0, 0}, {0, 0, 0}, 0},
};

// FUNCTION: LEGOINDY 0x00625710
void Credits_Init(WORLDINFO *world) {
    CreditsAlpha = 1.0f;
    CreditsTime = 0.0f;
    CreditsFinishedTime = 0.0f;
    CreditsFlag = 0;
    if (LastLData != STATUS_LDATA) {
        BackDrop_ResetColours();
    }
}

// FUNCTION: LEGOINDY 0x00625c60
void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha) {
    if (duration != NULL) {
        *duration = Credits_Duration;
    }
    if (flag != NULL) {
        *flag = CreditsFlag;
    }
    if (alpha != NULL) {
        *alpha = CreditsAlpha;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void CreditsDrawList(CREDIT_RECORD *credit, f32 time) {
    char percentage[32];
    f32 x;
    i32 alpha;
    i32 points;
    if (CreditsFlag == 0) {
        f32 offset = time / Credits_Duration * CreditsSize;
        while (credit->text != NULL) {
            if (offset >= credit->y && offset <= credit->y + (f64)2.2f) {
                alpha = (i32)(credit->colour[3] * CreditsAlpha);
                SmartTextEx(credit->text, credit->x, (f32)(-1.0 - (credit->y - offset)), 1.0f, credit->scale, credit->scale, credit->scale,
                            credit->alignment, credit->colour[0], credit->colour[1], credit->colour[2], CreditType[credit->type].width, 1,
                            NULL, 0, (u32)alpha);
            }
            ++credit;
        }
    } else {
        STATUSCOLLECT_s *completion = CustomiserCompletionSave;
        points = completion != NULL ? completion->completion_points : 0;
        sprintf(percentage, "%.1f%%", (f64)(points * 100) / HubCompletionPoints);
        x = 0.0f;
        if (CreditsFlag == 1) {
            x = (f32)((f64)0.1f + (x - (f64)0.1f) * CreditsAlpha);
        } else if (CreditsFlag == 3) {
            x = (f32)(x - (1.0 - CreditsAlpha) * (f64)0.1f);
        }
        alpha = (i32)((i32)(CreditsAlpha * 128.0) * 0.25);
        SmartTextEx(percentage, x, 0.0f, 1.0f, 1.75f, 1.75f, 1.75f, 0, 255, 191, 0, 1.7f, 1, NULL, 0, (u32)alpha);
    }
}

// FUNCTION: LEGOINDY 0x006259b0
void Credits_DrawPanel(WORLDINFO *world) {
    CreditsDrawList(CreditList, CreditsTime);
}
