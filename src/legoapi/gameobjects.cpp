// legoapi/gameobjects.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/items/objects/gameobjects.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x005afcb0
i32 GameObjectNearFloor(GAMEOBJECT *object, f32 height, f32 *distance) {
    f32 tolerance;
    f32 floor_distance;

    if (!(height > 0.0f)) {
        height = 0.0f;
    }
    tolerance = height * NuTimeBarSlotWidth;
    if ((f64)object->floor_height != GameObjectNearFloorNoFloorHeight) {
        height = (f32)(((f64)object->collision_radius / 0.22499999403953552) * tolerance);
        if (height < tolerance) {
            height = tolerance;
        }
        floor_distance = object->collision_min.y - object->floor_height;
        if (distance != NULL) {
            *distance = floor_distance;
        }
        return height > floor_distance;
    }
    if (distance != NULL) {
        *distance = LevelConfigFarDistance;
    }
    return 0;
}
