// legoapi/startup_dats.c: from saga-pc's file of that name (tools/mapping/port.py).
#include "nu2api/nuwin32/d3dCore.h"
// GLOBAL: LEGOINDY 0x009cc49c
NUDATHDR *StartupDatList[7] = {0};
// GLOBAL: LEGOINDY 0x009cc4cc
i32 StartupDatCount = 0;

// FUNCTION: LEGOINDY 0x0051e840
void StartupOpenDats(const char **names, i32 count, VARIPTR *arena) {
    i32 index;

    StartupDatCount = count;
    if (names != NULL && count > 0) {
        for (index = 0; index < StartupDatCount; index++) {
            StartupDatList[index] = NuDatOpen(names[index], arena, NULL);
        }
        NuDatSet(StartupDatList[0]);
        NuSound3SetDat(StartupDatList[0]);
    }
}

// FUNCTION: LEGOINDY 0x0051e8c0
void NuWin32SetDFS(i32 index) {
    if (StartupDatCount > 0 && StartupDatList[0] != NULL) {
        NuDatSet(StartupDatList[index]);
    }
}

// FUNCTION: LEGOINDY 0x0051e8f0
void StartupDats_SelectFirst(void) {
    if (PcWindowOptions.usehires != 0 && StartupDatCount > 0 && StartupDatList[0] != NULL) {
        NuDatSet(StartupDatList[0]);
    }
}

// FUNCTION: LEGOINDY 0x0051e920
void StartupDats_SelectSecond(void) {
    if (PcWindowOptions.usehires != 0 && StartupDatCount > 0 && StartupDatList[0] != NULL) {
        NuDatSet(StartupDatList[1]);
    }
}
