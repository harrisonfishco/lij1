// gameapi/message.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "gamelib/util/gamelib_util_types.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* AI script network replication. AINet is abstract: the game derives from it
 * to map AI packets to network ids. No class derives from it, so
 * AINet::sm_instance stays NULL and replication is a no-op. */

typedef i32 (*AINETFILTERFN)(void);

// FUNCTION: LEGOINDY 0x005cddc0
i32 NETMESSAGE::MessageData::IsReferenced() const {
    return references > 0;
}

// FUNCTION: LEGOINDY 0x005cf060
NETMESSAGE::MessageData *NETMESSAGE::MessageData::AcquireFirstReference() {
    references = 1;
    return this;
}

// FUNCTION: LEGOINDY 0x005cf0c0
void NETMESSAGE::MessageData::ResetReferences() {
    references = 0;
}
