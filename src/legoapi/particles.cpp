// legoapi/particles.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "gameapi/edptl.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x0093991c
i32 DEBPAGE_AREA = -1;

// FUNCTION: LEGOINDY 0x00631730
void Particles_LoadAreaPage(char *path) {
    DEBPAGE_AREA = -1;
    if (NuFileExists(path) != 0) {
        DEBPAGE_AREA = edppLoadPage(path, 1, 0);
    }
}

// FUNCTION: LEGOINDY 0x00631760
void Particles_DumpAreaPage() {
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)(DEBPAGE_AREA));
        edppClearPage((i8)(DEBPAGE_AREA));
        DEBPAGE_AREA = -1;
    }
}
