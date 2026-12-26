// gameapi/shop_persistence.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/items/collect/bolts.h"
#include <stdio.h>
#include <string.h>

extern "C" { // GLOBAL: LEGOINDY 0x009cc728
    u8 PcSaveHeaderMetadata[16] = {0};

    // FUNCTION: LEGOINDY 0x005200b0
    void PcRegisterSaveMetadata(const void *metadata) {
        if (metadata != NULL) {
            PCByteCopy(PcSaveHeaderMetadata, metadata, 16);
        }
    }
}
