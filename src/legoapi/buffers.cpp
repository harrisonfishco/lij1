// legoapi/buffers.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/world/world.h"
#include "legogame/pcbatman.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    // GLOBAL: LEGOINDY 0x00a90308
    VARIPTR permbuffer_base = {0};
    // GLOBAL: LEGOINDY 0x00a9030c
    VARIPTR permbuffer_ptr = {0};
    // GLOBAL: LEGOINDY 0x00a90310
    VARIPTR permbuffer_end = {0};
    // GLOBAL: LEGOINDY 0x00a90340
    VARIPTR superbuffer_end = {0};

    // FUNCTION: LEGOINDY 0x00594bf0
    void StartPerm(void) {
        permbuffer_ptr.addr = permbuffer_base.addr;
        permbuffer_end.addr = superbuffer_end.addr;
    }

    // GLOBAL: LEGOINDY 0x00a90300
    i32 permbuffer_size = 0;
    // GLOBAL: LEGOINDY 0x00a90320
    VARIPTR characterbuffer_base = {0};
    // GLOBAL: LEGOINDY 0x00a90324
    VARIPTR characterbuffer_ptr = {0};
    // GLOBAL: LEGOINDY 0x00a90328
    VARIPTR characterbuffer_end = {0};
    // GLOBAL: LEGOINDY 0x00a90338
    VARIPTR superbuffer_base = {0};
    // GLOBAL: LEGOINDY 0x00a9033c
    VARIPTR superbuffer_ptr = {0};
    // GLOBAL: LEGOINDY 0x00a90344
    VARIPTR editbuffer_end = {0};
    // GLOBAL: LEGOINDY 0x00a90348
    i32 EDITBUFFERENDSIZE = 0;

    // FUNCTION: LEGOINDY 0x00594c10
    void EndPerm(void) {
        u32 aligned = (permbuffer_ptr.addr + 3U) & ~3U;
        u32 world_start;
        u32 world_mid;

        permbuffer_end.addr = aligned;
        permbuffer_size = (i32)(aligned - permbuffer_base.addr);

        characterbuffer_ptr.addr = aligned;
        characterbuffer_base.addr = aligned;
        world_start = aligned + (u32)CHARACTERBUFFERSIZE;
        characterbuffer_end.addr = world_start;
        superbuffer_ptr.addr = world_start;
        superbuffer_base.addr = world_start;

        world_mid = world_start + ((superbuffer_end.addr - world_start) >> 1);
        WorldInfo[0].giz_buffer.addr = world_start;
        WorldInfo[0].buffer_start = (void *)world_start;
        WorldInfo[0].buffer_end.addr = world_mid;
        WorldInfo[1].giz_buffer.addr = world_mid;
        WorldInfo[1].buffer_start = (void *)world_mid;
        WorldInfo[1].buffer_end.addr = superbuffer_end.addr;
        editbuffer_end.addr = superbuffer_end.addr - (u32)EDITBUFFERENDSIZE;
    }
}
