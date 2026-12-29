// legoapi/charpivot.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static CHARPIVOT *CharPivot = 0;

void CharPivot_Init(CHARPIVOT *table) {
    CharPivot = table;
    if (table != NULL) {
        for (; table->name != NULL; ++table) {
            table->character_id = (i16)CharIDFromName(table->name);
        }
    }
}

struct Unk675ab0B {
    char pad0[0x24];
    char *p24;
};

struct Unk675ab0Obj {
    char pad0[0x50];
    int *p50;
    Unk675ab0B *p54;
};

// from lb1 gameapi/unk_006754a0.cpp
int FUN_00633aa0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals, int count) {
    int n = 0;
    int j = 0;
    int off = 0x38;
    do {
        if (n >= count) {
            break;
        }
        char *d = obj->p54->p24;
        int idx = d[j + 0x30];
        if (idx == -1) {
            break;
        }
        if (obj->p50[idx + 5] != 0) {
            out[n] = (char *)obj + idx * 64 + 0xbb0;
            if (flags) {
                flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
            }
            if (vals) {
                vals[n] = *(f32 *)(obj->p54->p24 + off);
            }
            n++;
        }
        j++;
        off += 4;
    } while (off < 0x48);
    return n;
}
