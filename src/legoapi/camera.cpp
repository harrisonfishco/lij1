// legoapi/camera.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
// Not paired with a LIJ1 address: the functions here need it.
static f32 LegoapiCameraFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

// Not paired with a LIJ1 address: the functions here need it.
void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *source) {
    union {
        f32 value;
        u32 bits;
    } magnitude;

    f32 distance;
    f32 maximum_distance;
    if (camera == NULL) {
        camera = GameCam;
    }
    magnitude.value = LegoapiCameraFabs(amount);
    if (magnitude.value > camera->judder_time) {
        if (source != NULL) {
            distance = NuVecDist(&camera->position, source, NULL);
            maximum_distance = (f32)WORLD->current_level->reflection_range;
            if (distance < maximum_distance) {
                magnitude.value *= (maximum_distance - distance) / maximum_distance;
                if (magnitude.value > camera->judder_time) {
                    camera->judder_duration = magnitude.value;
                    camera->judder_time = magnitude.value;
                    if (amount < 0.0f) {
                        camera->judder_reverse = 1;
                    } else {
                        camera->judder_reverse = 0;
                    }
                }
            }
        } else {
            camera->judder_duration = magnitude.value;
            camera->judder_time = magnitude.value;
            if (amount < 0.0f) {
                camera->judder_reverse = 1;
            } else {
                camera->judder_reverse = 0;
            }
        }
        camera->judder_axis = (u8)axis;
    }
}

// FUNCTION: LEGOINDY 0x00597d40
void GameCam_Blend(GAMECAMERA *camera, f32 duration, f32 curve, i32 mode) {
    if (camera == NULL) {
        camera = GameCam;
    }
    if (!(duration > 0.0f) || camera->mode == GAMECAM_MODE_NONE) {
        return;
    }
    camera->blend_start_pitch = camera->desired_pitch;
    camera->blend_curve = curve;
    camera->blend_time = 0.0f;
    camera->blend_duration = duration;
    camera->blend_start_yaw = camera->desired_yaw;
    camera->blend_start_roll = camera->desired_roll;
    camera->blend_mode = mode != 0 ? 2 : 1;
    camera->previous_camera_mode = camera->previous_mode;
    camera->blend_start_position = camera->desired_position;
    camera->blend_start_target = camera->target;
    camera->blend_end_position = camera->desired_position;
    camera->reset_blend = 1;
    camera->blend_end_target = camera->target;
}

// FUNCTION: LEGOINDY 0x00597e70
u16 GameCam_GetAdjustedYRot(GAMECAMERA *camera) {
    if (camera == NULL) {
        camera = GameCam;
    }
    return (u16)(camera->input_yaw + (u16)camera->adjusted_yaw_offset);
}

// FUNCTION: LEGOINDY 0x00597930
void GameCam_HitRoll(void) {
    f32 amount = qrand() < 0x8000 ? -0.25f : 0.25f;
    GameCam_Judder(GameCam, amount, 2, NULL);
}

// GLOBAL: LEGOINDY 0x00a90fa8
static NARROWSOCKEXCEPTION *NarrowSockException = 0;

// FUNCTION: LEGOINDY 0x00597ae0
void NarrowSockExceptions_Init(NARROWSOCKEXCEPTION *exceptions) {
    i32 level_index;
    if (exceptions == NULL) {
        return;
    }
    NarrowSockException = exceptions;
    for (; exceptions->level_name != NULL; ++exceptions) {
        Level_FindByName(exceptions->level_name, &level_index);
        exceptions->level_index = level_index;
    }
}

// FUNCTION: LEGOINDY 0x00597870
void GameCam_HitJudder(void) {
    f32 amount = VehicleArea != 0 ? -0.3f : -0.2f;
    if (qrand() < 0x8000) {
        amount = -amount;
    }
    GameCam_Judder(GameCam, amount, qrand() / 0x5556, NULL);
}

// GLOBAL: LEGOINDY 0x00933038
extern "C" NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f}, {0.85f, 0.85f, 1.0f}, {-0.85f, -0.85f, 1.0f}, {0.85f, -0.85f, 1.0f}};
// GLOBAL: LEGOINDY 0x00933068
extern "C" f32 PP_dist = 5.0f;
// GLOBAL: LEGOINDY 0x0093306c
extern "C" f32 GameCamShakeRadius = 0.1f;
// GLOBAL: LEGOINDY 0x00933070
extern "C" f32 GameCamShakeRetarget = 0.025f;
// GLOBAL: LEGOINDY 0x00933074
extern "C" f32 GameCamShakeDirSeek = 10.0f;
// GLOBAL: LEGOINDY 0x00933078
extern "C" f32 GameCamShakeOffsetSeek = 2.0f;

// FUNCTION: LEGOINDY 0x00596ed0
void GameCam_ResetLookRot(GAMECAMERA *camera) {
    if (camera == NULL) {
        camera = GameCam;
    }
    camera->adjusted_pitch_offset = 0.0f;
    camera->adjusted_yaw_offset = 0.0f;
    camera->look_pitch = 0.0f;
    camera->look_yaw = 0.0f;
    camera->look_pitch_target = 0.0f;
    camera->look_yaw_target = 0.0f;
}

typedef struct PLAY_CORNER {
    NUVEC near_point;
    NUVEC far_point;
} PLAY_CORNER;

// FUNCTION: LEGOINDY 0x00597310
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b, NUVEC *c, NUVEC *d) {
    NUVEC first_edge;
    NUVEC second_edge;
    plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
    plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
    plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
    NuVecSub(&first_edge, b, a);
    NuVecSub(&second_edge, c, a);
    NuVecCross(&plane->normal, &first_edge, &second_edge);
    NuVecNorm(&plane->normal, &plane->normal);
}

// GLOBAL: LEGOINDY 0x00a90fa4
i32 PlayPlanesUseRenderMtx = 0;

// FUNCTION: LEGOINDY 0x00597390
void MakePlayPlanes(GAMECAMERA *camera) {
    NUVEC ray;
    PLAY_CORNER corners[4];
    i32 i;
    for (i = 0; i < 4; i++) {
        ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
        ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
        ray.z = PlayPlaneCorners[i].z;
        NuVecMtxRotate(&ray, &ray, PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx : &camera->target_mtx);
        NuVecAdd(&corners[i].near_point, &ray, &camera->position);
        NuVecNorm(&ray, &ray);
        corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
        corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
        corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
    }
    // Plane order is near, left, right, top, bottom, far.
    MakePlayPlane(&PlayPlane[1], &corners[0].near_point, &corners[0].far_point, &corners[2].far_point, &corners[2].near_point);
    MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point, &corners[3].near_point, &corners[3].far_point);
    MakePlayPlane(&PlayPlane[3], &corners[0].near_point, &corners[1].near_point, &corners[1].far_point, &corners[0].far_point);
    MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point, &corners[3].far_point, &corners[3].near_point);
    MakePlayPlane(&PlayPlane[0], &corners[0].near_point, &corners[2].near_point, &corners[3].near_point, &corners[1].near_point);
    MakePlayPlane(&PlayPlane[5], &corners[0].far_point, &corners[1].far_point, &corners[3].far_point, &corners[2].far_point);
}

// FUNCTION: LEGOINDY 0x00597510
extern "C" void GameCam_NewShake(GAMECAMERA *camera, f32 intensity, f32 decay, f32 freq) {
    if (camera == NULL) {
        camera = GameCam;
    }
    camera->shake_intensity = intensity;
    camera->shake_decay = decay;
    camera->shake_freq = freq;
}

// FUNCTION: LEGOINDY 0x00597540
void GameCam_UpdateShake(GAMECAMERA *camera, f32 ambient_amount) {
    NUVEC offset;
    f32 amount;
    f32 rate;
    if (camera == NULL) {
        camera = GameCam;
    }
    if (camera->shake_decay > 0.0f) {
        camera->shake_decay -= FRAMETIME;
    }
    if (camera->shake_decay > 0.0f) {
        amount = camera->shake_intensity;
    } else {
        amount = ambient_amount > 0.0f ? ambient_amount : 0.0f;
    }
    camera->shake_amplitude = SeekLinearF(camera->shake_amplitude, amount, FRAMETIME * 2.0f);
    if (NuVecDistSqr(&camera->shake_direction, &camera->shake_target, NULL) < GameCamShakeRetarget * GameCamShakeRetarget) {
        camera->shake_target.x = 0.0f;
        camera->shake_target.y = qrand() * (1.0f / 65535.0f) * GameCamShakeRadius;
        camera->shake_target.z = 0.0f;
        NuVecRotateZ(&camera->shake_target, &camera->shake_target, qrand());
        camera->shake_target.x *= 4.0f / 3.0f;
    }
    rate = GameCamShakeDirSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeDirSeek * camera->shake_freq;
    }
    SeekVec(&camera->shake_direction, &camera->shake_direction, &camera->shake_target, rate);
    rate = GameCamShakeOffsetSeek;
    if (camera->shake_decay > 0.0f) {
        rate = GameCamShakeOffsetSeek * camera->shake_freq;
    }
    SeekVec(&camera->shake_offset, &camera->shake_offset, &camera->shake_direction, rate);
    NuVecScale(&offset, &camera->shake_offset, camera->shake_amplitude);
    NuMtxPreRotateX(&camera->render_mtx, (i32)(offset.y / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
    NuMtxPreRotateY(&camera->render_mtx, (i32)(offset.x / GameCamShakeRadius * (camera->shake_amplitude * 910.0f)));
}

// FUNCTION: LEGOINDY 0x00597a60
void CentreTwoPlayerCamera(NUVEC *center, NUVEC *player_a, NUVEC *player_b, NUVEC *reference) {
    f32 distances[2];
    f32 blend;
    distances[0] = NuVecDist(reference, player_a, NULL);
    distances[1] = NuVecDist(reference, player_b, NULL);
    blend = distances[0] / (distances[1] + distances[0]);
    center->x = (player_b->x - player_a->x) * blend + player_a->x;
    center->y = (player_b->y - player_a->y) * blend + player_a->y;
    center->z = (player_b->z - player_a->z) * blend + player_a->z;
}

// FUNCTION: LEGOINDY 0x005979c0
static void SetCameraEffectMatrix(void) {
    NUMTX effect_matrix;
    NUVEC scale;
    scale.x = 0.5f;
    scale.y = 0.5f;
    scale.z = 0.5f;
    NuMtxInvR(&effect_matrix, &global_camera.mtx);
    NuMtxScale(&effect_matrix, &scale);
    effect_matrix.m30 = 0.5f;
    effect_matrix.m31 = 0.5f;
    effect_matrix.m32 = 0.0f;
    effect_matrix.m33 = 1.0f;
    effect_matrix.m23 = 0.0f;
    effect_matrix.m13 = 0.0f;
    effect_matrix.m03 = 0.0f;
    NuRndrSetFxMtx(&effect_matrix);
}

/* The specular light both in the PC lighting state and in the pixel shader constants; NULL turns a part off. */
// Not paired with a LIJ1 address: the functions here need it.
static void CameraSetSpecularLight(NUVEC *direction, NUVEC4 *intensity) {
    if (direction != NULL) {
        PCGlobalLightingState.specular_direction = *direction;
        PCGlobalLightingState.specular_direction_missing = 0;
    } else {
        PCGlobalLightingState.specular_direction_missing = 1;
    }
    if (intensity != NULL) {
        PCGlobalLightingState.specular_intensity = *intensity;
        PCGlobalLightingState.specular_intensity_present = 1;
    } else {
        PCGlobalLightingState.specular_intensity_present = 0;
    }
    NuRndrSetSpecularLightPS(direction, intensity);
}

// FUNCTION: LEGOINDY 0x00597a30
void SetCameraMatrices(void) {
    CameraSetSpecularLight(NULL, NULL);
    SetCameraEffectMatrix();
}
