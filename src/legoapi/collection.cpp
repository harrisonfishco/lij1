// legoapi/collection.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/items/base/collection.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00ad1740
static i32 CollectCount = 0;
// GLOBAL: LEGOINDY 0x00ad1744
static COLLECTID *CollectList = 0;

#ifdef __cplusplus
#endif

// FUNCTION: LEGOINDY 0x00615450
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
    i32 i;

    for (i = 0; i < collection->count_y; i++) {
        if (collection->list[i].id == id) {
            *x = ((float *)&collection->list[i].cheat_code[8])[0];
            *y = ((float *)&collection->list[i].cheat_code[8])[1];
            return;
        }
    }
}

// FUNCTION: LEGOINDY 0x00615750
extern "C" void CollectAllCharacters(i32 only_story) {
    i32 i;

    for (i = 0; i < CollectCount; i++) {
        if (only_story == 0 || CollectList[i].type == 1) {
            AddToCollection(CollectList[i].id);
        }
    }
}

extern "C" {}
