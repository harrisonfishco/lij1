// legoapi/charpivot.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00ad2a3c
static CHARPIVOT *CharPivot = 0;

// FUNCTION: LEGOINDY 0x006336a0
void CharPivot_Init(CHARPIVOT *table) {
    CharPivot = table;
    if (table != NULL) {
        for (; table->name != NULL; ++table) {
            table->character_id = (i16)CharIDFromName(table->name);
        }
    }
}
