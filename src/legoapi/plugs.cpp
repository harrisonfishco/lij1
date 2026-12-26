// legoapi/plugs.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/gizmos/door/plugs.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00632ec0
void Plug_MakeDrawMtx(CARRY_PLUG *plug, NUMTX *matrix) {
    NuMtxSetRotationY(matrix, plug->rotation_y);
    NuMtxRotateZ(matrix, plug->rotation_z);
    NuMtxRotateX(matrix, plug->rotation_x);
    NuMtxTranslate(matrix, &plug->position);
}
