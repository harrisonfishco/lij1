// nu2api/nu3d_includes.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

// saga-pc's per-font render data, trimmed to what NuQFntSetColourRS proves:
// the colour word at 0x00.
struct nuqfnt_render_data_s {
    u32 colour; // 0x00
};

// saga-pc's font struct (0x4c bytes there), trimmed to what these functions
// prove: the mode word at 0x20 and the platform_data pointer at 0x48. The
// rest comes with the functions that need them.
struct vufnt_s {
    unsigned char pad_00[0x20];
    i32 mode; // 0x20
    unsigned char pad_24[0x24];
    struct nuqfnt_render_data_s *platform_data; // 0x48
};
typedef struct vufnt_s VUFNT;

// saga-pc's font space-width global (nu3d_includes.cpp), at 0x29f3b88 in
// the zeroed part of .data: 0.0 until the font system sets it
// GLOBAL: LEGOINDY 0x029f3b88
static f32 nuqfnt_space_width = 0.0f;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006e7c60
void NuQFntSetSpaceWidth(VUFNT *font, f32 width) {
    nuqfnt_space_width = width;
}

// GLOBAL: LEGOINDY 0x00978248
extern f32 g_unk00978248;

// FUNCTION: LEGOINDY 0x006e7c70
f32 Unk_006e7c70(void) {
    return g_unk00978248;
}

// GLOBAL: LEGOINDY 0x0097824c
extern f32 g_unk0097824c;

// FUNCTION: LEGOINDY 0x006e7c80
f32 Unk_006e7c80(void) {
    return g_unk0097824c;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006e8280
void NuQFntSetRS(void *stream, VUFNT *font) {
    font->mode = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006e82f0
void NuQFntSetColourRS(void *stream, VUFNT *font, u32 colour) {
    font->platform_data->colour = colour;
}

// saga-pc's scene struct. Its full layout (0x20c bytes there) nests
// portal_info (at 0x6c) inside a NUPORTALINFO whose portal_depth sits at
// 0x78 - 0x6c + 0x78 = 0xe4, the offset the disassembly reads - and pulls in
// over a dozen other types. Trimmed to what this function proves: the
// portal_depth at 0xe4, flattened.
struct NUGSCN {
    unsigned char pad_00[0xe4];
    i32 portal_depth; // 0xe4
};

// FUNCTION: LEGOINDY 0x006e89f0
void Unk_006e89f0(void) {
}

// FUNCTION: LEGOINDY 0x006e8a00
void Unk_006e8a00(void) {
}

// FUNCTION: LEGOINDY 0x006e8a10
u8 Unk_006e8a10(void) {
    return 32;
}

// FUNCTION: LEGOINDY 0x006e8a20
u8 Unk_006e8a20(void) {
    return 32;
}

// FUNCTION: LEGOINDY 0x006e8a30
void Unk_006e8a30(void) {
}

// FUNCTION: LEGOINDY 0x006e8a40
void Unk_006e8a40(void) {
}

// FUNCTION: LEGOINDY 0x006e8a50
void Unk_006e8a50(void) {
}

// FUNCTION: LEGOINDY 0x006e8a60
i32 Unk_006e8a60(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8a70
i32 Unk_006e8a70(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8a80
i32 Unk_006e8a80(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8a90
void Unk_006e8a90(void) {
}

// FUNCTION: LEGOINDY 0x006e8aa0
void Unk_006e8aa0(void) {
}

// FUNCTION: LEGOINDY 0x006e8ab0
i32 Unk_006e8ab0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8ac0
void Unk_006e8ac0(void) {
}

// FUNCTION: LEGOINDY 0x006e8ad0
void Unk_006e8ad0(void) {
}

// FUNCTION: LEGOINDY 0x006e8ae0
void Unk_006e8ae0(void) {
}

// FUNCTION: LEGOINDY 0x006e8af0
void Unk_006e8af0(void) {
}

// FUNCTION: LEGOINDY 0x006e8b00
i32 Unk_006e8b00(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8b10
i32 Unk_006e8b10(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8b20
i32 Unk_006e8b20(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8b30
i32 Unk_006e8b30(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8b40
i32 Unk_006e8b40(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006e8b50
void Unk_006e8b50(void) {
}

// FUNCTION: LEGOINDY 0x006e8b60
void Unk_006e8b60(void) {
}

// FUNCTION: LEGOINDY 0x006e8b70
i32 Unk_006e8b70(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006e8b80
void Unk_006e8b80(void) {
}

// FUNCTION: LEGOINDY 0x006e8b90
void Unk_006e8b90(void) {
}

// FUNCTION: LEGOINDY 0x006e8ba0
i32 Unk_006e8ba0(void) {
    return 0;
}

// GLOBAL: LEGOINDY 0x029f3ba4
extern i32 g_unk029f3ba4;

// FUNCTION: LEGOINDY 0x006e8c20
void Unk_006e8c20(void) {
    g_unk029f3ba4 = 0;
}

// GLOBAL: LEGOINDY 0x00978324
extern i32 g_unk00978324;

// FUNCTION: LEGOINDY 0x006eb3a0
void Unk_006eb3a0(i32 value) {
    g_unk00978324 = value;
}

// FUNCTION: LEGOINDY 0x006eb3b0
i32 Unk_006eb3b0(void) {
    return g_unk00978324;
}

// GLOBAL: LEGOINDY 0x029f27d4
extern i32 g_unk029f27d4;

// FUNCTION: LEGOINDY 0x006eb460
void Unk_006eb460(void) {
    g_unk029f27d4 = 1;
}

// GLOBAL: LEGOINDY 0x029f3be4
extern i32 g_unk029f3be4;

// FUNCTION: LEGOINDY 0x006eb830
i32 Unk_006eb830(void) {
    return g_unk029f3be4;
}

// GLOBAL: LEGOINDY 0x029f3bec
extern i32 g_unk029f3bec;

// FUNCTION: LEGOINDY 0x006eb840
i32 Unk_006eb840(void) {
    return g_unk029f3bec;
}

// GLOBAL: LEGOINDY 0x029f3be8
extern i32 g_unk029f3be8;

// FUNCTION: LEGOINDY 0x006eb850
void Unk_006eb850(void) {
    g_unk029f3be8 = 1;
}

// FUNCTION: LEGOINDY 0x006eb860
void Unk_006eb860(void) {
    g_unk029f3be8 = 0;
}

// FUNCTION: LEGOINDY 0x006eb870
i32 Unk_006eb870(void) {
    return g_unk029f3be8;
}

// FUNCTION: LEGOINDY 0x006eb8c0
void Unk_006eb8c0(void) {
}

// FUNCTION: LEGOINDY 0x006eb8d0
i32 Unk_006eb8d0(void) {
    return 0;
}

// GLOBAL: LEGOINDY 0x029f3bdc
extern i32 g_unk029f3bdc;

// FUNCTION: LEGOINDY 0x006ebb50
i32 Unk_006ebb50(void) {
    return g_unk029f3bdc;
}

// GLOBAL: LEGOINDY 0x029f3be0
extern i32 g_unk029f3be0;

// FUNCTION: LEGOINDY 0x006ebb60
void Unk_006ebb60(i32 value) {
    g_unk029f3be0 = value;
}

// GLOBAL: LEGOINDY 0x029f29ec
extern i32 g_unk029f29ec;

// FUNCTION: LEGOINDY 0x006ec800
void Unk_006ec800(i32 value) {
    g_unk029f29ec = value;
}

// GLOBAL: LEGOINDY 0x00978320
extern i32 g_unk00978320;

// FUNCTION: LEGOINDY 0x006ec810
void Unk_006ec810(i32 value) {
    g_unk00978320 = value;
}

// GLOBAL: LEGOINDY 0x029f3bd8
extern f32 g_unk029f3bd8;

// FUNCTION: LEGOINDY 0x006ec820
void Unk_006ec820(f32 value) {
    g_unk029f3bd8 = value;
}

// GLOBAL: LEGOINDY 0x029f3c20
extern i32 g_unk029f3c20;

// FUNCTION: LEGOINDY 0x006edc70
void Unk_006edc70(i32 value) {
    g_unk029f3c20 = value;
}

// GLOBAL: LEGOINDY 0x029f3980
extern u8 g_unk029f3980[];

// FUNCTION: LEGOINDY 0x006edd20
u8 *Unk_006edd20(void) {
    return g_unk029f3980;
}

// FUNCTION: LEGOINDY 0x006edd30
void *Unk_006edd30(void) {
    return (void *)&g_unk029f3980;
}

// GLOBAL: LEGOINDY 0x00978350
extern u8 g_unk00978350[];

// FUNCTION: LEGOINDY 0x006edd40
u8 *Unk_006edd40(void) {
    return g_unk00978350;
}

// GLOBAL: LEGOINDY 0x00978390
extern u8 g_unk00978390[];

// FUNCTION: LEGOINDY 0x006edd50
u8 *Unk_006edd50(void) {
    return g_unk00978390;
}

// GLOBAL: LEGOINDY 0x009783d0
extern u8 g_unk009783d0[];

// FUNCTION: LEGOINDY 0x006edd60
u8 *Unk_006edd60(void) {
    return g_unk009783d0;
}

// GLOBAL: LEGOINDY 0x00978410
extern u8 g_unk00978410[];

// FUNCTION: LEGOINDY 0x006edd70
u8 *Unk_006edd70(void) {
    return g_unk00978410;
}

// GLOBAL: LEGOINDY 0x00978550
extern u8 g_unk00978550[];

// FUNCTION: LEGOINDY 0x006edd80
u8 *Unk_006edd80(void) {
    return g_unk00978550;
}

// GLOBAL: LEGOINDY 0x009784d0
extern u8 g_unk009784d0[];

// FUNCTION: LEGOINDY 0x006edd90
u8 *Unk_006edd90(void) {
    return g_unk009784d0;
}

// GLOBAL: LEGOINDY 0x00978450
extern u8 g_unk00978450[];

// FUNCTION: LEGOINDY 0x006edda0
u8 *Unk_006edda0(void) {
    return g_unk00978450;
}

// GLOBAL: LEGOINDY 0x00978510
extern u8 g_unk00978510[];

// FUNCTION: LEGOINDY 0x006eddb0
u8 *Unk_006eddb0(void) {
    return g_unk00978510;
}

// GLOBAL: LEGOINDY 0x009785d0
extern u8 g_unk009785d0[];

// FUNCTION: LEGOINDY 0x006eddf0
u8 *Unk_006eddf0(void) {
    return g_unk009785d0;
}

// GLOBAL: LEGOINDY 0x029f3c10
extern i32 g_unk029f3c10;

// FUNCTION: LEGOINDY 0x006ede40
void Unk_006ede40(void) {
    g_unk029f3c10 = 0;
}

// GLOBAL: LEGOINDY 0x029f3c34
extern i32 g_unk029f3c34;

// FUNCTION: LEGOINDY 0x006ef430
void Unk_006ef430(void) {
    g_unk029f3c34 = 1;
}

// FUNCTION: LEGOINDY 0x006ef440
void Unk_006ef440(void) {
}

// FUNCTION: LEGOINDY 0x006ef450
void Unk_006ef450(void) {
}

// FUNCTION: LEGOINDY 0x006ef460
void Unk_006ef460(void) {
}

// GLOBAL: LEGOINDY 0x029f3c2c
extern i32 g_unk029f3c2c;

// FUNCTION: LEGOINDY 0x006ef470
void Unk_006ef470(i32 value) {
    g_unk029f3c2c = value;
}

// GLOBAL: LEGOINDY 0x029f3c30
extern i32 g_unk029f3c30;

// FUNCTION: LEGOINDY 0x006ef480
void Unk_006ef480(i32 value) {
    g_unk029f3c30 = value;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006efed0
void NuPortalMaxDepth(NUGSCN *scene, i32 depth) {
    scene->portal_depth = depth;
}
