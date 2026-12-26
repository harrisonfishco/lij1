// gameapi/objectsall.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <stdio.h>
#include <string.h>
#include "gameapi/edtools/edanim_internal.h"
#include "legoapi/render/fx/parts.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nugscn_gen.h"
#include "legoapi/render/fx.h"
#include "nu2api/nucore/nuapi.h"
#include "legoapi/render/core/terrain.h"
#include <float.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00a30c24
    static NUVEC PartImpactNormalPrivate = {0};

    // FUNCTION: LEGOINDY 0x00579af0
    i32 PartRayCast(NUVEC *position, NUVEC *movement, f32 radius, i32 flags) {
        i32 hit = NewRayCast(position, movement, radius, flags);
        NewRayCastGetImpactNormal(&PartImpactNormalPrivate);
        return hit;
    }

    // GLOBAL: LEGOINDY 0x00a30cf0
    PART_EMIT part_emits[40] = {0};
    // GLOBAL: LEGOINDY 0x00a31e84
    i32 part_emits_used = 0;
    // GLOBAL: LEGOINDY 0x00a24000
    i32 part_page_on[8] = {0};
    // GLOBAL: LEGOINDY 0x00932288
    char PartNullInstanceName[14] = "NULL instance";

    // FUNCTION: LEGOINDY 0x0057b0d0
    i32 edpartLookupObjectInScene(char *name, NUGSCN *scene) {
        nuhspecial_s special;
        i32 count;
        i32 i;
        char *special_name;
        if (name[0] == 0) {
            return -1;
        }
        if (NuStrNCmp(name, PartNullInstanceName, 16) == 0) {
            return 9999;
        }
        if (scene == NULL) {
            return -1;
        }
        count = NuGScnNumSpecials(scene);
        for (i = 0; i < count; ++i) {
            NuGScnGetSpecial(&special, scene, i);
            if (NuSpecialExistsFn(&special)) {
                special_name = NuSpecialGetName(&special);
                if (NuStrNCmp(name, special_name, 16) == 0) {
                    return i;
                }
            }
        }
        return -1;
    }

    // GLOBAL: LEGOINDY 0x00932284
    i32 edpart_load_particle_page = -1;

    // FUNCTION: LEGOINDY 0x0057b190
    i32 LookupDebrisEffectOnLoadPage(char *name) {
        if (edpart_load_particle_page == -1) {
            return LookupDebrisEffect(name);
        }
        return LookupDebrisEffectPageOnly(name, edpart_load_particle_page);
    }

    // FUNCTION: LEGOINDY 0x0057b1b0
    void edpartSetParticlePage(i32 page) {
        edpart_load_particle_page = page;
    }

    // FUNCTION: LEGOINDY 0x0057b1c0
    i32 edpartLookupObject(char *name) {
        if (edbits_base_scene == NULL) {
            return -1;
        }
        return edpartLookupObjectInScene(name, edbits_base_scene);
    }

    // FUNCTION: LEGOINDY 0x0057bf30
    void edpartStartPage(u8 page) {
        i32 i;
        i8 signed_page = (i8)page;

        for (i = 0; i < 40; ++i) {
            if (part_emits[i].effect_id != -1 && part_emits[i].page == signed_page) {
                part_emits[i].camera_distance = 9999.9f;
            }
        }
        part_page_on[signed_page] = 1;
    }

    // FUNCTION: LEGOINDY 0x0057bf70
    void edpartStopPage(u8 page) {
        part_page_on[(i8)page] = 0;
    }

    // FUNCTION: LEGOINDY 0x0057c8e0
    void edpartDestroy(i32 index) {
        if (part_emits[index].effect_id != -1) {
            --part_emits_used;
            part_emits[index].effect_id = -1;
        }
    }

    // FUNCTION: LEGOINDY 0x0057eda0
    void AddScaledVariableShotPARTEffect(i32 effect, NUVEC *position, f32 rate, f32 time, NUMTX *orientation, f32 scale) {
        i32 scaled = CreateScaledPARTEffect(effect, scale);
        if (scaled != -1) {
            AddVariableShotPARTEffect(scaled, position, rate, time, orientation);
        }
    }
}
