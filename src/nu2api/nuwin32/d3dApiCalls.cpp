// nu2api/nuwin32/d3dApiCalls.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nuwin32/d3dApiCalls.h"
#include "nu2api/nuwin32/d3dCalls.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The D3DX matrix type with its sixteen-float constructor (only the parts used here). */
struct D3DXMATRIX { // size 0x40
    FLOAT m11;      // 0x00
    FLOAT m12;      // 0x04
    FLOAT m13;      // 0x08
    FLOAT m14;      // 0x0c
    FLOAT m21;      // 0x10
    FLOAT m22;      // 0x14
    FLOAT m23;      // 0x18
    FLOAT m24;      // 0x1c
    FLOAT m31;      // 0x20
    FLOAT m32;      // 0x24
    FLOAT m33;      // 0x28
    FLOAT m34;      // 0x2c
    FLOAT m41;      // 0x30
    FLOAT m42;      // 0x34
    FLOAT m43;      // 0x38
    FLOAT m44;      // 0x3c

    D3DXMATRIX(FLOAT f11, FLOAT f12, FLOAT f13, FLOAT f14, FLOAT f21, FLOAT f22, FLOAT f23, FLOAT f24, FLOAT f31, FLOAT f32, FLOAT f33,
               FLOAT f34, FLOAT f41, FLOAT f42, FLOAT f43, FLOAT f44) {
        m11 = f11;
        m12 = f12;
        m13 = f13;
        m14 = f14;
        m21 = f21;
        m22 = f22;
        m23 = f23;
        m24 = f24;
        m31 = f31;
        m32 = f32;
        m33 = f33;
        m34 = f34;
        m41 = f41;
        m42 = f42;
        m43 = f43;
        m44 = f44;
    }
};

// FUNCTION: LEGOINDY 0x005213a0
i32 PC_DEVICE_BACKEND::IsMultisampled() {
    return multisample_index != 0;
}

extern "C" { // GLOBAL: LEGOINDY 0x009cc454
    PC_FRAME_STATS PcFrameStats = {0};
    // GLOBAL: LEGOINDY 0x009d0ccc
    i32 PCFrameCriticalSectionIndex = 0;
    /* set by the main thread, polled by the loader thread */
}

// FUNCTION: LEGOINDY 0x005214d0
extern "C" void PCDeviceSetMode(u32 width, u32 height, u32 refresh, i32 windowed, i32 reposition_window) {
    PCDeviceBackend.RequestDisplayMode(width, height, refresh);
    PCDeviceBackend.requested_windowed = windowed == 1;
    PCDeviceBackend.CreateOrResetDevice(reposition_window);
}

// FUNCTION: LEGOINDY 0x00521510
extern "C" void PcRequestDisplayMode(u32 width, u32 height, u32 refresh) {
    PCDeviceBackend.RequestDisplayMode(width, height, refresh);
}

// FUNCTION: LEGOINDY 0x00521530
extern "C" void PCDeviceRequestWindowed(i32 windowed) {
    PCDeviceBackend.requested_windowed = windowed == 1;
}

// FUNCTION: LEGOINDY 0x00521540
extern "C" i32 PCDeviceIsMultisampled(void) {
    return PCDeviceBackend.multisample_index != 0;
}

// FUNCTION: LEGOINDY 0x00521550
extern "C" i32 fun_006df220(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521560
extern "C" i32 fun_006df230(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521570
extern "C" i32 fun_006df240(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00521580
extern "C" i32 PCDeviceIsFullscreen(void) {
    return PCDeviceBackend.parameters.windowed == 0;
}

// FUNCTION: LEGOINDY 0x005215a0
extern "C" u32 PCDeviceGetAspectMode(void) {
    u32 mode = PcWindowOptions.aspect_mode;
    if (mode == PC_ASPECT_AUTO) {
        mode = PCDeviceBackend.active_aspect_mode;
    }
    return mode;
}

// FUNCTION: LEGOINDY 0x005215b0
extern "C" f32 PcInputAspectRatio(void) {
    f32 value;
    switch (PcWindowOptions.aspect_mode) {
        case PC_ASPECT_4_3:
            value = 1.3333334f;
            break;
        case PC_ASPECT_16_9:
            value = 1.7777778f;
            break;
        case PC_ASPECT_16_10:
            value = 1.6f;
            break;
        case PC_ASPECT_AUTO:
            value = PCDeviceBackend.active_aspect;
            break;
        default:
            value = 1.3333334f;
            break;
    }
    return value;
}

// FUNCTION: LEGOINDY 0x00521610
extern "C" u32 PCDeviceGetBackBufferHeight(void) {
    return PCDeviceBackend.parameters.height;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00521620
    void NudxFw_D3DBeginCriticalSection(void) {
        NuThreadCriticalSectionBegin(PCFrameCriticalSectionIndex);
    }

    // FUNCTION: LEGOINDY 0x00521630
    void NudxFw_D3DEndCriticalSection(void) {
        NuThreadCriticalSectionEnd(PCFrameCriticalSectionIndex);
    }

    // FUNCTION: LEGOINDY 0x00521670
    void PcDrawDebugTextf(u32 colour, f32 x, f32 y, i32 align, const char *format, ...) {
        va_list args;
        f32 width;
        va_start(args, format);
        width = NuQFntPrintLenV(system_qfont, format, args);
        x += NuQFntGetLengthScale();
        y = y - NuQFntGetHeightScale() * 0.5;
        switch (align) {
            case 0x10:
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x20:
                x -= width;
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x40:
                x -= width * 0.5;
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
        }
        NuQFntSetColour(system_qfont, colour);
        NuQFntPrintV(system_qfont, format, args);
    }

    // FUNCTION: LEGOINDY 0x005217a0
    void PCDebugPrintAligned(u32 colour, f32 x, f32 y, i32 align, const char *format, ...) {
        va_list args;
        f32 width;
        va_start(args, format);
        width = NuQFntPrintLenV(system_qfont, format, args);
        switch (align) {
            case 0x10:
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x20:
                NuQFntMove(system_qfont, x - width, y, 0.0f);
                break;
            case 0x40:
                NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
                break;
        }
        NuQFntSetColour(system_qfont, 0x80000000);
        NuQFntPrintV(system_qfont, format, args);
        x += NuQFntGetLengthScale();
        y = y - NuQFntGetHeightScale() * 0.5;
        switch (align) {
            case 0x10:
                NuQFntMove(system_qfont, x, y, 0.0f);
                break;
            case 0x20:
                NuQFntMove(system_qfont, x - width, y, 0.0f);
                break;
            case 0x40:
                NuQFntMove(system_qfont, x - width * 0.5, y, 0.0f);
                break;
        }
        NuQFntSetColour(system_qfont, colour);
        NuQFntPrintV(system_qfont, format, args);
    }

    // FUNCTION: LEGOINDY 0x005219a0
    void PCDebugDrawFrameStats(f32 x, f32 y) {
        f32 line_height;
        f32 fps;
        NuQFntPushPrintMode(NUQFNT_MODE_2D);
        NuQFntPushCoordinateSystem(NUQFNT_CS_SIXTEENTHS);
        NuQFntSet(system_qfont);
        NuQFntSetPointSize(system_qfont, 1.0f, 1.0f);
        line_height = NuQFntHeight(system_qfont) * 0.800000011920929;
        if (nuapi.frame_time > 0.0f) {
            fps = 1.0f / nuapi.frame_time;
        } else {
            fps = 0.0f;
        }
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "FPS %3.1f", fps);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Scene Gobj drawn %d of %d", PcFrameStats.scene_gobjs_drawn, PcFrameStats.scene_gobjs);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Opaque Geoms drawn %d", PcFrameStats.opaque_geoms_drawn);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Trans Geoms drawn %d", PcFrameStats.trans_geoms_drawn);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total 3d geoms drawn %d", PcFrameStats.geoms_drawn);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DIP calls %d", PcFrameStats.indexed_primitive_calls);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Total DP calls %d", PcFrameStats.primitive_calls);
        y += line_height;
        PcDrawDebugTextf(0x80008080, x, y, 0x10, "Blank 3d Gobjs drawn %d", PcFrameStats.blank_gobjs_drawn);
        NuQFntPopPrintMode();
        NuQFntPopCoordinateSystem();
        PcFrameStatsReset();
    }
}

// FUNCTION: LEGOINDY 0x00521be0
extern "C" void PCDeviceSetWorldIdentity(void) {
    static D3DXMATRIX identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    PCDeviceSetTransform(D3DTS_WORLD, (const NUMTX *)&identity);
}

extern "C" {}

// FUNCTION: LEGOINDY 0x00521d40
extern "C" void PCDeviceResetSamplerDefaults(void) {
    u32 stage = 0;
    if (PCDeviceBackend.caps.sampler_count == 0) {
        return;
    }
    do {
        PCDeviceSetSamplerState(stage, D3DSAMP_MAGFILTER, 2);
        PCDeviceSetSamplerState(stage, D3DSAMP_MINFILTER, 2);
        PCDeviceSetSamplerState(stage, D3DSAMP_MIPFILTER, 2);
        PCDeviceSetSamplerState(stage, D3DSAMP_MAXMIPLEVEL, 0);
        ++stage;
    } while (stage != PCDeviceBackend.caps.sampler_count);
}

// FUNCTION: LEGOINDY 0x00521d90
extern "C" void PcSetGammaPower(f32 gamma) {
    u16 ramp[3][256];
    i32 i;
    for (i = 0; i != 256; ++i) {
        f32 level = i / 255.0;
        i32 value = NuPow(level, gamma) * 65535.0;
        if (value >= 0xffff) {
            value = 0xffff;
        }
        value = value <= 0 ? 0 : value;
        ramp[0][i] = value;
        ramp[1][i] = value;
        ramp[2][i] = value;
    }
    PCDeviceSetGammaRamp(ramp);
}

// FUNCTION: LEGOINDY 0x00521e50
extern "C" void PcSetGammaContrast(f32 gamma) {
    u16 ramp[3][256];
    i32 i;
    for (i = 0; i != 256; ++i) {
        f32 level = i / 255.0;
        i32 value;
        level = (level - 0.5) * gamma + 0.5;
        value = level * 65535.0;
        if (value >= 0xffff) {
            value = 0xffff;
        }
        value = value <= 0 ? 0 : value;
        ramp[0][i] = value;
        ramp[1][i] = value;
        ramp[2][i] = value;
    }
    PCDeviceSetGammaRamp(ramp);
}

// FUNCTION: LEGOINDY 0x00521ff0
extern "C" void PCTextureLock(PC_TEXTURE_RESOURCE *texture, u32 level, const void *rect, u32 flags, PC_LOCKED_RECT *locked) {
    if (texture != NULL) {
        texture->LockRect(level, locked, rect, flags);
    }
}

// FUNCTION: LEGOINDY 0x00522020
extern "C" void PCTextureUnlock(PC_TEXTURE_RESOURCE *texture, u32 level) {
    if (texture != NULL) {
        texture->UnlockRect(level);
    }
}

// FUNCTION: LEGOINDY 0x00522040
extern "C" void PCTextureGetSurface(PC_TEXTURE_RESOURCE *texture, u32 level, PC_TEXTURE_RESOURCE **surface) {
    if (texture != NULL) {
        texture->GetSurfaceLevel(level, surface);
    }
}

// FUNCTION: LEGOINDY 0x00522060
extern "C" u32 PCTextureGetLevelCount(PC_TEXTURE_RESOURCE *texture) {
    return texture->GetLevelCount();
}

// FUNCTION: LEGOINDY 0x00522070
extern "C" void PCTextureCreate(i32 format, u32 width, u32 height, u32 levels, i32 render_target, PC_TEXTURE_RESOURCE **texture) {
    if (render_target == 0) {
        PCDeviceCreateTexture(width, height, levels, 0, format, 1, texture);
    } else {
        PCDeviceCreateTexture(width, height, 1, 1, format, 0, texture);
    }
}

// FUNCTION: LEGOINDY 0x005220c0
extern "C" PC_TEXTURE_LEVEL_DESC *PCTextureGetLevelDesc(PC_TEXTURE_RESOURCE *texture, u32 level) {
    static PC_TEXTURE_LEVEL_DESC description;
    if (texture != NULL) {
        return FAILED(texture->GetLevelDesc(level, &description)) ? NULL : &description;
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x00522100
extern "C" void fun_006dfd20(void) {
}

// FUNCTION: LEGOINDY 0x00522110
extern "C" i32 PCFrameBeginScene(i32 begin) {
    PCDeviceBeginScene();
    return 0;
}

extern "C" { // GLOBAL: LEGOINDY 0x009d0cd8
    i32 PcApiCallBufferCount = 0;
}

// FUNCTION: LEGOINDY 0x00522170
extern "C" i32 PcApiGetCallBufferCount(void) {
    return PcApiCallBufferCount;
}

extern "C" { // GLOBAL: LEGOINDY 0x009d0cd4
    void *PcApiCallBuffer = NULL;
}

// FUNCTION: LEGOINDY 0x00522180
extern "C" void *PcApiGetCallBuffer(void) {
    return PcApiCallBuffer;
}

// FUNCTION: LEGOINDY 0x005221c0
extern "C" void PcDestroyPlatform(void) {
    PCNativeWarningDebugState.Shutdown();
    nu_keyboard_owner.Shutdown();
    PcRendererShutdown(0);
    PCDeviceBackend.Shutdown();
}

// FUNCTION: LEGOINDY 0x00522280
extern "C" void PCDebugDrawFrameStatsDefault(void) {
    PCDebugDrawFrameStats(0.0f, 160.0f);
}
