// gamelib/net/NetworkObjectManager.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "nu2api/nucore/NuNetEmu.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The engine's VuAngleDifference: signed difference of two 16-bit angles, in -0x8000..0x7fff. */
extern "C" {}

// FUNCTION: LEGOINDY 0x0076b780
i32 NetworkObjectManager::NetPeerPush::GetNextObject() const {
    return next_object;
}

// FUNCTION: LEGOINDY 0x0076b7a0
void NetworkObjectManager::NetPeerPush::SetNextObject(i32 index) {
    next_object = index;
}

#pragma push_macro("GetObject")
#undef GetObject

#pragma pop_macro("GetObject")

#pragma push_macro("GetMessage")
#undef GetMessage

#pragma pop_macro("GetMessage")

#pragma push_macro("GetMessage")
#undef GetMessage

#pragma pop_macro("GetMessage")
