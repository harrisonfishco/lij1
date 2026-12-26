// legoapi/minicamcut.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/players.h"
#include "legoapi/cutscenes/minicamcut.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/world/levels/levels.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00accee8
MINICAM MiniCam = {0};
// GLOBAL: LEGOINDY 0x00aaaf9c
NUVEC v000 = {0};

// FUNCTION: LEGOINDY 0x005f87b0
void Minicam_AddCommand(i32 type, f32 duration, i32 argument, void *target, NUVEC position) {
    if (type == MINICAM_COMMAND_MODE || type == MINICAM_COMMAND_EASING) {
        i32 i;
        for (i = MiniCam.command_count; i >= 0; --i) {
            if (MiniCam.duplicate_search[i].type == type) {
                if (MiniCam.duplicate_search[i].argument == argument) {
                    return;
                }
                i = -1;
            }
        }
    }
    if (MiniCam.command_count == 32) {
        return;
    }
    switch (type) {
        case MINICAM_COMMAND_START:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_START;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_END_TIME:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_END_TIME;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_BLEND:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_BLEND;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_HOLD:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_HOLD;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_MODE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_MODE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_EASING:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_EASING;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_FOCUS:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_FOCUS;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
            break;
        case MINICAM_COMMAND_DISTANCE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_DISTANCE;
            MiniCam.commands[MiniCam.command_count].duration = duration;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_PITCH:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_YAW:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_ROLL:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_POSITION:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_POSITION;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = position;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_PITCH_RATE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH_RATE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_YAW_RATE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW_RATE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_ROLL_RATE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL_RATE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = argument;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = NULL;
            break;
        case MINICAM_COMMAND_SPLINE:
            MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_SPLINE;
            MiniCam.commands[MiniCam.command_count].duration = 0.0f;
            MiniCam.commands[MiniCam.command_count].argument = 0;
            MiniCam.commands[MiniCam.command_count].position = v000;
            MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
            break;
    }
    ++MiniCam.command_count;
}

// FUNCTION: LEGOINDY 0x005f8bb0
void MiniCam_ChangeMode(i32 mode) {
    if (mode == MINICAM_MODE_FOLLOW) {
        NUVEC delta;
        MiniCam.distance = NuVecDist(&MiniCam.target, &MiniCam.position, &delta);
        FindAnglesXY(&delta, &MiniCam.pitch, &MiniCam.yaw);
        MiniCam.yaw += 0x8000;
        MiniCam.pitch = -MiniCam.pitch;
        MiniCam.mode = MINICAM_MODE_FOLLOW;
    } else if (mode == MINICAM_MODE_STATIC) {
        MiniCam.mode = MINICAM_MODE_STATIC;
    } else if (mode == MINICAM_MODE_SPLINE) {
        MiniCam.mode = MINICAM_MODE_SPLINE;
    }
}

// FUNCTION: LEGOINDY 0x005f90b0
void Minicam_ClearDeltas(void) {
    MiniCam.start_distance = MiniCam.target_distance = MiniCam.distance;
    MiniCam.start_pitch = MiniCam.target_pitch = MiniCam.pitch;
    MiniCam.start_yaw = MiniCam.target_yaw = MiniCam.yaw;
    MiniCam.start_roll = MiniCam.target_roll = MiniCam.roll;
    MiniCam.focus_offset = MiniCam.focus_velocity = v000;
}

// FUNCTION: LEGOINDY 0x005f9130
void Minicam_ResetForNextCommand(void) {
    i32 i;
    Minicam_ClearDeltas();
    for (i = 0; MiniCam.current_command + i + 1 < MiniCam.command_count; i++) {
        MiniCam.commands[i] = MiniCam.commands[MiniCam.current_command + i + 1];
    }
    MiniCam.command_count = (u8)i;
    memset(&MiniCam.commands[MiniCam.command_count], 0, (32 - MiniCam.command_count) * sizeof(MINICAM_COMMAND));
    MiniCam.current_command = 0;
    MiniCam.delta_time = 0.0f;
}

// FUNCTION: LEGOINDY 0x005f91f0
extern "C" void MiniCam_Clear(void) {
    memset(&MiniCam, 0, sizeof(MiniCam));
}

// GLOBAL: LEGOINDY 0x00accec4
u16 ObstacleCamRotZ = 0;

// FUNCTION: LEGOINDY 0x005f9210
void Minicam_CalcCamPos(void) {
    if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
        MiniCam.position.y = MiniCam.position.x = 0.0f;
        MiniCam.position.z = MiniCam.distance;
        NuVecRotateX(&MiniCam.position, &MiniCam.position, MiniCam.pitch);
        NuVecRotateY(&MiniCam.position, &MiniCam.position, MiniCam.yaw);
        ObstacleCamRotZ = MiniCam.roll;
        NuVecAdd(&MiniCam.position, &MiniCam.position, &MiniCam.target);
    }
}

// GLOBAL: LEGOINDY 0x00accec0
f32 ObstacleCamBlendInTime = 0;
// GLOBAL: LEGOINDY 0x00accec6
u8 ObstacleCamAlwaysSnapAngles = 0;
// GLOBAL: LEGOINDY 0x00accec8
i32 ObstacleCamBorders = 0;
// GLOBAL: LEGOINDY 0x00accecc
NUGSPLINE *ObstacleCamSpl = 0;
// GLOBAL: LEGOINDY 0x00acced0
f32 ObstacleCamEnd = 0;
// GLOBAL: LEGOINDY 0x00acced4
f32 ObstacleCamBlendOutTime = 0;
// GLOBAL: LEGOINDY 0x00acd2fc
f32 ObstacleCamStart = 0;
// GLOBAL: LEGOINDY 0x00acd300
i32 ObstacleCamHoldUntilPlayersMove = 0;
// GLOBAL: LEGOINDY 0x00acd304
f32 ObstacleCamTime = 0;
// GLOBAL: LEGOINDY 0x00acd308
NUVEC *ObstacleCamCutTgtPtr = 0;
// GLOBAL: LEGOINDY 0x00acd30c
NUVEC *ObstacleCamCutCamPtr = 0;

// FUNCTION: LEGOINDY 0x005f9290
void GameCameraMakeMiniCut(NUGSPLINE *spline, f32 start, f32 end, f32 blend_in, f32 blend_out, i32 borders, i32 hold_until_players_move) {
    if (spline == NULL) {
        return;
    }
    ObstacleCamSpl = spline;
    ObstacleCamStart = start;
    ObstacleCamEnd = end;
    ObstacleCamTime = 0.0f;
    ObstacleCamRotZ = 0;
    ObstacleCamBlendInTime = blend_in;
    ObstacleCamBlendOutTime = blend_out;
    ObstacleCamCutTgtPtr = NULL;
    ObstacleCamCutCamPtr = NULL;
    ObstacleCamBorders = borders;
    ObstacleCamHoldUntilPlayersMove = VehicleArea == 0 ? hold_until_players_move : 0;
    if (borders != 0) {
        if (start == 0.0f && blend_in <= 0.0f) {
            CutBorderScale = 1.0f;
        }
    }
    if (start <= 0.0f && blend_in <= 0.0f) {
        GameCam->mode = GAMECAM_MODE_NONE;
        GameCam->blend_time = GameCam->blend_duration;
    }
    Hint_CancelCurrent();
    ObstacleCamAlwaysSnapAngles = 0;
}
