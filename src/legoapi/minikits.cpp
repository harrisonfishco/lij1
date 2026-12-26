// legoapi/minikits.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

#ifdef __cplusplus
#endif
// GLOBAL: LEGOINDY 0x00ad1d38
MINIKIT **Char_MiniKit = 0;

// FUNCTION: LEGOINDY 0x0061e030
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
    buffer->addr = (buffer->addr + 3) & ~3u;
    Char_MiniKit = (MINIKIT **)buffer->void_ptr;
    buffer->addr += (u32)CHARCOUNT * 4u;
}

// FUNCTION: LEGOINDY 0x0061e310
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis, f32 reflection_plane, f32 reflection_height) {
    MINIKIT *kit;
    i32 i;
    if (Char_MiniKit == NULL) {
        return;
    }
    kit = Char_MiniKit[id];
    if (kit == NULL) {
        return;
    }
    for (i = 0; i < kit->piece_count; ++i) {
        NUMTX draw_matrix;
        NUMTX reflected;
        if (NuSpecialExistsFn(&kit->pieces[i].special) == 0) {
            continue;
        }
        draw_matrix = kit->pieces[i].matrix;
        NuMtxMul(&draw_matrix, &draw_matrix, matrix);
        NuSpecialDrawAt(&kit->pieces[i].special, &draw_matrix);
        if (reflection_axis != 0 && reflection_plane != 2000000.0f &&
            MatrixReflection(&draw_matrix, reflection_axis, reflection_plane, reflection_height, &reflected) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt(&kit->pieces[i].special, &reflected);
            NuRndrEndReflectionRender();
        }
    }
}
