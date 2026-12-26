// legoapi/specialsfx.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/audio/specialsfx.h"
#include "nu2api/nugscn_gen.h"
#include "nu2api/numusic/sfx.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    // FUNCTION: LEGOINDY 0x0064e8d0
    void LoadSpecialSfxFile(void *world_ptr) {
        SPECIAL_RESOURCE_WORLD *world = (SPECIAL_RESOURCE_WORLD *)world_ptr;
        char path[256];
        sprintf(path, "%s.sfx", world->config_file);
        if (NuFileExists(path)) {
            SpecialSfxLoad(path, world);
        }
    }
}
