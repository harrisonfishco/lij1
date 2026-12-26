// legoapi/tagging.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/actions/character/tagging.h"
#include "legoapi/gizmo/object/takeoverobjects.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00ad0eb8
TAKEOVEROBJECT takeoverobjects[8] = {0};
// GLOBAL: LEGOINDY 0x00ad1088
i32 num_takeoverobjects = 0;

// FUNCTION: LEGOINDY 0x0060d990
void ClearTakeOverObjectSys(void) {
    memset(takeoverobjects, 0, sizeof(takeoverobjects));
    num_takeoverobjects = 0;
}

// GLOBAL: LEGOINDY 0x00ad1018
TAG_TRANSFER TagTransfers[2];

// FUNCTION: LEGOINDY 0x0060de30
void Tag_ResetTransfers(void) {
    TagTransfers[0].elapsed = 0.5f;
    TagTransfers[1].elapsed = 0.5f;
}
