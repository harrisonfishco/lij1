// legoapi/lighting.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/render/light/lighting.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}

extern "C" {
    // Not paired with a LIJ1 address: the functions here need it.
    static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0, NUVEC *direction1, NUVEC *colour1, NUVEC *direction2,
                                      NUVEC *colour2) {
        PCGlobalLightingState.direction[0] = *direction0;
        PCGlobalLightingState.direction[1] = *direction1;
        PCGlobalLightingState.direction[2] = *direction2;
        PCGlobalLightingState.intensity[0] = *colour0;
        PCGlobalLightingState.intensity[1] = *colour1;
        PCGlobalLightingState.intensity[2] = *colour2;
        NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1, direction2, colour2);
    }

    /* The ambient colour both in the PC lighting state and in the pixel shader constants. */
    // Not paired with a LIJ1 address: the functions here need it.
    static i32 LightingSetAmbientLight(NUVEC *ambient) {
        PCGlobalLightingState.ambient = *ambient;
        return NuRndrSetAmbientLightPS(ambient);
    }
}

// FUNCTION: LEGOINDY 0x00612b30
void VuVec::NormaliseXYZ() {
    NuVecNorm(&this->xyz, &this->xyz);
    w = 1.0f;
}

// FUNCTION: LEGOINDY 0x00612da0
extern "C" void fun_005954e0() {
}

extern "C" {
    // FUNCTION: LEGOINDY 0x00612db0
    void SetLights(NUVEC *colour0, NUVEC *direction0, NUVEC *colour1, NUVEC *direction1, NUVEC *colour2, NUVEC *direction2,
                   NUVEC *ambient) {
        ZeroLightSetupPrivate(direction0, colour0, direction1, colour1, direction2, colour2);
        LightingSetAmbientLight(ambient);
    }

    // FUNCTION: LEGOINDY 0x00613260
    char *rtlGetEnvPath(void) {
        return "";
    }

    // FUNCTION: LEGOINDY 0x00613270
    char *rtlGetEnvSceneName(void) {
        VARIPTR address;
        address.void_ptr = WORLD;
        address.addr += offsetof(WORLDINFO, config_file);
        return address.char_ptr;
    }

    // FUNCTION: LEGOINDY 0x00613290
    void SetZeroLights(void) {
        NUVEC black = {0, 0, 0};
        ZeroLightSetupPrivate(&LightingUnitDirection, &black, &LightingUnitDirection, &black, &LightingUnitDirection, &black);
        LightingSetAmbientLight(&APIObjectZeroMomentumPC);
    }
    // GLOBAL: LEGOINDY 0x00ad1734
    struct PC_SPECIAL_SHADOW_LIGHT *PCShadowCurrentLight = 0;
}

// FUNCTION: LEGOINDY 0x006146d0
void EnableShadowMapRendering(i32 unused) {
    if (PcWindowOptions.shadowsenabled != 0 && PcWindowOptions.shadowmethod == 2) {
        ShadowMapEnable(PCShadowCurrentLight);
    }
}

// FUNCTION: LEGOINDY 0x00614700
void ResetShadowMapRendering(void) {
    NuSpecialClearShadowLights();
}

// FUNCTION: LEGOINDY 0x00614710
extern "C" void SetSpotLightMode(void) {
    NuLightSpotFadeSet(0x80808080);
}

// FUNCTION: LEGOINDY 0x00614720
void ResetShadowMapRenderingFn(void) {
    ResetShadowMapRendering();
}

// FUNCTION: LEGOINDY 0x00614730
void EnableShadowMapRenderingFn(void) {
    EnableShadowMapRendering(0);
}

// FUNCTION: LEGOINDY 0x00614750
extern "C" f32 LightLerp(f32 *from, f32 *to, f32 *t) {
    return (*to - *from) * *t + *from;
}

extern "C" {}
