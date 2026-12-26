// legoapi/shovesys.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef struct shove_object_s { // size 0x18
    nuhspecial_s *special;      // 0x00
    NUVEC position;             // 0x04
    f32 radius;                 // 0x10
    i16 platform_id;            // 0x14
    i16 padding;                // 0x16
} SHOVE_OBJECT;

typedef struct shove_system_s { // size 0x184
    SHOVE_OBJECT objects[16];   // 0x000
    i32 count;                  // 0x180
} SHOVE_SYSTEM;

// GLOBAL: LEGOINDY 0x00ad08e8
static SHOVE_SYSTEM ShoveSystem = {0};

// FUNCTION: LEGOINDY 0x0060c920
void AddShoveObject(nuhspecial_s *special, i16 platform_id) {
    NUMTX *matrix;
    if (NuSpecialExistsFn(special) && ShoveSystem.count < 16) {
        ShoveSystem.objects[ShoveSystem.count].special = special;
        ShoveSystem.objects[ShoveSystem.count].platform_id = platform_id;
        NuSpecialGetRadius(special, &ShoveSystem.objects[ShoveSystem.count].position, &ShoveSystem.objects[ShoveSystem.count].radius);
        matrix = NuSpecialGetDrawMtx(special);
        NuVecMtxTransform(&ShoveSystem.objects[ShoveSystem.count].position, &ShoveSystem.objects[ShoveSystem.count].position, matrix);
        ++ShoveSystem.count;
    }
}
