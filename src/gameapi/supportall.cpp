// gameapi/supportall.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/legoapi_types.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* ThingManager's unit. */

/* A set flag bit switches the action off. */
// FUNCTION: LEGOINDY 0x00586b20
i32 BaseThing::IsActionEnabled(i32 action) {
    return (flags & (1 << action)) == 0;
}

extern "C" {}
extern "C" {}
/* The timings editor module. Nothing registers it in the PC build. */
extern "C" {}
