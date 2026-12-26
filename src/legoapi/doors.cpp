// legoapi/doors.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/props/doors/door.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x005f6a60
void Door_Reset(void) {
    DoorExitName[0] = '\0';
    Door_Start = 0;
    Door_NextSock = -1;
}

// FUNCTION: LEGOINDY 0x005f7160
char *Door_GetGizmoName(GIZMO *gizmo) {
    struct DOOR_s *door;
    if (gizmo == NULL || gizmo->object == NULL) {
        return NULL;
    }
    door = (DOOR_s *)gizmo->object;
    return door->gizmo_name;
}

// FUNCTION: LEGOINDY 0x005f71a0
i32 Door_GetNumOutputs(GIZMO *unused0) {
    return 1;
}

// FUNCTION: LEGOINDY 0x005f71b0
char *Door_GetOutputName(GIZMO *unused0, i32 unused1) {
    return ((char *)("Active"));
}

// GLOBAL: LEGOINDY 0x00accd90
char DoorExitName[64] = {0};
// GLOBAL: LEGOINDY 0x00accdf0
i32 Door_Start = 0;
// GLOBAL: LEGOINDY 0x00acce10
void *LastDoorPointer = 0;
// GLOBAL: LEGOINDY 0x00accd70
static DOOR_s *D_door = 0;
// GLOBAL: LEGOINDY 0x00accd88
struct DOOR_s *Door_Last = 0;

// FUNCTION: LEGOINDY 0x005f65c0
void D_cam_blend_time(NUFPAR *parser) {
    D_door->camera_blend_time = NuFParGetFloat(parser);
}

// GLOBAL: LEGOINDY 0x009367e4
i32 Door_NextSock = -1;

// FUNCTION: LEGOINDY 0x005f77f0
void Doors_SetLastDoor(DOOR_s *door) {
    if (door != NULL && door != LastDoorPointer) {
        NuStrCpy(DoorExitName, door->name);
        StartDoorPositions();
        LastDoorPointer = door;
        Door_Last = door;
    }
}
