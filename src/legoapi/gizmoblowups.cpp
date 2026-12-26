// legoapi/gizmoblowups.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/motion.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct {       // size 0x100
    u32 triggered[16]; // 0x00
    u32 enabled[16];   // 0x40
    u32 visible[16];   // 0x80
    u32 completed[16]; // 0xc0
} BLOWUP_PROGRESS;

typedef struct {              // size 0x100
    u32 blown_up[16];         // 0x00
    u32 activated[16];        // 0x40
    u32 visible[16];          // 0x80
    u32 secondary_output[16]; // 0xc0
} BLOWUP_RESET_PROGRESS;

/* Pairs of (type flag, blowup flag) used to translate type flags into blowup flags. */
// GLOBAL: LEGOINDY 0x009345a0
extern "C" u32 flagremaptab[32][2] = {
    {0x00000001, 0x00000002}, {0x00000002, 0x00000040}, {0x00000004, 0x00000001}, {0x00000008, 0x00000004}, {0x00000010, 0x00000008},
    {0x00000020, 0x00000010}, {0x00000040, 0x00000020}, {0x00000080, 0x00000080}, {0x00000100, 0x00000100}, {0x00000200, 0x00000200},
    {0x00000400, 0x00000400}, {0x00000800, 0x00000800}, {0x00001000, 0x00001000}, {0x00002000, 0x20000000}, {0x00004000, 0x00008000},
    {0x00008000, 0x00010000}, {0x00010000, 0x00020000}, {0x00020000, 0x00040000}, {0x00040000, 0x00080000}, {0x00080000, 0x00100000},
    {0x00100000, 0x00200000}, {0x00200000, 0x00400000}, {0x00400000, 0x00800000}, {0x00800000, 0x01000000}, {0x01000000, 0x02000000},
    {0x02000000, 0x04000000}, {0x04000000, 0x10000000}, {0x08000000, 0x40000000}, {0x10000000, 0x00004000}, {0x20000000, 0x08000000},
    {0x40000000, 0x00002000}, {0x80000000, 0x80000000}};

// FUNCTION: LEGOINDY 0x005bedb0
extern "C" u32 RemapTypeFlagToBlowupFlag(u32 flag) {
    i32 i;
    for (i = 0; i < 32; ++i) {
        if (flagremaptab[i][0] == flag) {
            return flagremaptab[i][1];
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005bede0
extern "C" u32 RemapAllTypeFlagsToBlowupFlags(u32 flags) {
    u32 result = 0;
    i32 bit;
    for (bit = 0; bit < 32; ++bit) {
        u32 flag = flags & (1 << bit);
        if (flag != 0) {
            result |= RemapTypeFlagToBlowupFlag(flag);
        }
    }
    return result;
}

// FUNCTION: LEGOINDY 0x005bf3c0
extern "C" NUVEC *GizmoBlowup_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &gizmo->blowup->position;
}

// FUNCTION: LEGOINDY 0x005c1460
extern "C" void PlayAnim(NUINSTANIM *animation, f32 *playback, f32 speed, i32 backwards) {
    animation->flags |= NUINSTANIM_FLAG_PLAYING;
    if (speed >= 0.0f) {
        *playback = SeekLinearF(*playback, backwards != 0 ? 1.0f : -1.0f, speed);
    }
    animation->tfactor = animation->fparam1 * *playback;
}

// FUNCTION: LEGOINDY 0x005c1ac0
extern "C" i32 GizmoBlowupTypeNameBlank(char *name) {
    i32 i;
    for (i = 0; i < 8; ++i) {
        if (((i32 *)name)[i] != 0) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x005c4610
void GizmoBlowupResetNameTable(void) {
    memset(GizmoBlowupNameTable, 0, sizeof(GizmoBlowupNameTable));
    GizmoBlowupNameCount = 0;
}

// FUNCTION: LEGOINDY 0x005c4630
i32 GizmoBlowupGetNameTableId(char *name) {
    i32 i;
    for (i = 0; i < GizmoBlowupNameCount; ++i) {
        if (!NuStrICmp(GizmoBlowupNameTable[i], name)) {
            return i;
        }
    }
    if (GizmoBlowupNameCount < 32) {
        NuStrNCpy(GizmoBlowupNameTable[GizmoBlowupNameCount], name, sizeof(GizmoBlowupNameTable[GizmoBlowupNameCount]));
        GizmoBlowupNameCount++;
        return GizmoBlowupNameCount - 1;
    }
    return -1;
}

// GLOBAL: LEGOINDY 0x00ac8f70
i32 GizmoBlowupNameCount = 0;
// GLOBAL: LEGOINDY 0x00ac8f80
char GizmoBlowupNameTable[32][32] = {0};

// FUNCTION: LEGOINDY 0x005bfdd0
extern "C" void BlowupObjEmit_Stop(struct PART *part) {
}
