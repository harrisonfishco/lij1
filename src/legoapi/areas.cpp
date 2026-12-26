// legoapi/areas.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/world/levels/levels.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00acc7b8
    APICHARACTERMODELLIST *CurrentCList = NULL;
    // GLOBAL: LEGOINDY 0x00acc7bc
    APICHARACTERMODELLIST *CurrentStoryCList = NULL;
}

// FUNCTION: LEGOINDY 0x005eb0c0
extern "C" i8 Area_CharIDInCurrentList(i32 character_id) {
    i32 index;
    if (CurrentCList != NULL) {
        for (index = 0; CurrentStoryCList[index].model_id != -1; ++index) {
            if (index >= 64) {
                break;
            }
            if (CurrentStoryCList[index].model_id == character_id) {
                return (i8)index;
            }
        }
    }
    return -1;
}

extern "C" {}
extern "C" {}

extern "C" {}
