// legoapi/screen.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "batman.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/core/screen.h"
#include "legoapi/render/light/fade.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/numath/numath_includes.h"

#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00ac157c
static NUMTL *pause_rndr_mtl = 0;
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00ac1690
    f32 pause_fade = 0;
}
// GLOBAL: LEGOINDY 0x00ac1618
extern "C" NUMTL *FadeMtl;
// GLOBAL: LEGOINDY 0x00ac161c
extern "C" NUMTL *FadeMtl2;
// GLOBAL: LEGOINDY 0x00ac1620
extern "C" NUMTL *ScreenFadeMtl;
// GLOBAL: LEGOINDY 0x00ac1618
extern "C" NUMTL *FadeMtl;
// GLOBAL: LEGOINDY 0x00ac165c
extern "C" u8 ScreenGrabNeeded;
// GLOBAL: LEGOINDY 0x00ac1690
extern "C" f32 pause_fade;
// GLOBAL: LEGOINDY 0x00934330
extern "C" i32 ScreenStillX;
// GLOBAL: LEGOINDY 0x00934334
extern "C" i32 ScreenStillY;
// GLOBAL: LEGOINDY 0x00934338
extern "C" i32 ScreenStillWidth;
// GLOBAL: LEGOINDY 0x0093433c
extern "C" i32 ScreenStillHeight;
// GLOBAL: LEGOINDY 0x00934164
extern "C" f32 ScreenPauseFadeSpeed;

extern "C" {
    // FUNCTION: LEGOINDY 0x005b9560
    void FadeLoop_SetObj(NUGSCN *scene, char *name) {
        FadeLoop_ObjScene = scene;
        if (scene != NULL && NuSpecialFind(scene, &FadeLoop_ObjHSpecial, name, 1) == 0) {
            FadeLoop_ObjScene = NULL;
        }
    }

    // FUNCTION: LEGOINDY 0x005b9590
    i32 FadeLoop_UsingObj() {
        return FadeLoop_ObjScene != NULL;
    }

    // FUNCTION: LEGOINDY 0x005b95a0
    void FadeLoop_DrawObj(float alpha) {
        if (FadeLoop_ObjScene != NULL && NuSpecialExistsFn(&FadeLoop_ObjHSpecial)) {
            NUVEC scale = {0.125f, 0.125f, 0.125f};
            NUMTX matrix;
            NuMtxSetScale(&matrix, &scale);
            matrix.m32 = 1.0f;
            NuSpecialDrawAtAlpha(&FadeLoop_ObjHSpecial, &matrix, alpha);
        }
    }
}

// FUNCTION: LEGOINDY 0x005b9610
extern "C" void CreateFadeMaterials(void) {
    FadeMtl = NuMtlCreate(1);
    FadeMtl->attribs.z_mode = NUMTL_ZMODE_OFF;
    FadeMtl->attribs.filter_mode = 1;
    FadeMtl->attribs.lighting = NUMTL_LIGHTING_NONE;
    FadeMtl->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl->attribs.vertex_colour = 1;
    FadeMtl->attribs.alpha_mode = NUMTL_ALPHA_SUBTRACTIVE;
    NuMtlUpdate(FadeMtl);

    FadeMtl2 = NuMtlCreate(1);
    FadeMtl2->attribs.z_mode = NUMTL_ZMODE_OFF;
    FadeMtl2->attribs.filter_mode = 1;
    FadeMtl2->attribs.lighting = NUMTL_LIGHTING_NONE;
    FadeMtl2->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl2->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl2->attribs.vertex_colour = 1;
    FadeMtl2->attribs.alpha_mode = NUMTL_ALPHA_BLEND;
    NuMtlUpdate(FadeMtl2);

    ScreenFadeMtl = NuMtlCreate(1);
    ScreenFadeMtl->attribs.z_mode = NUMTL_ZMODE_OFF;
    ScreenFadeMtl->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    ScreenFadeMtl->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    ScreenFadeMtl->attribs.filter_mode = 1;
    ScreenFadeMtl->attribs.lighting = NUMTL_LIGHTING_NONE;
    ScreenFadeMtl->attribs.vertex_colour = 1;
    ScreenFadeMtl->opacity = 1.0f;
    ScreenFadeMtl->attribs.alpha_mode = NUMTL_ALPHA_BLEND;
    ScreenFadeMtl->texture_id = 0;
    ScreenFadeMtl->sort_priority = 0x7ffe;
    NuMtlUpdate(ScreenFadeMtl);
}

extern "C" { // GLOBAL: LEGOINDY 0x00ac162c
    static f32 RenderBackdropTargetTopR = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1630
    static f32 RenderBackdropTargetTopG = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1634
    static f32 RenderBackdropTargetTopB = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1638
    static f32 RenderBackdropTargetBottomR = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac163c
    static f32 RenderBackdropTargetBottomG = 0.0f;
    // GLOBAL: LEGOINDY 0x00933028
    i32 LEGOCAMMODE_DOORCUT = -1;
    // GLOBAL: LEGOINDY 0x0093302c
    i32 LEGOCAMMODE_OBSTACLE = -1;
    // GLOBAL: LEGOINDY 0x00ac1640
    f32 RenderBackdropTopR = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1644
    f32 RenderBackdropTopG = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1648
    f32 RenderBackdropTopB = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac164c
    f32 RenderBackdropBottomR = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1650
    f32 RenderBackdropBottomG = 0.0f;
    // GLOBAL: LEGOINDY 0x00934158
    static f32 RenderBackdropTargetBottomB = 24.0f;
    // GLOBAL: LEGOINDY 0x0093415c
    f32 RenderBackdropBottomB = 24.0f;

    // FUNCTION: LEGOINDY 0x005b97f0
    void BackDrop_ClearColourTargets(void) {
        RenderBackdropTargetTopR = 0.0f;
        RenderBackdropTargetTopG = 0.0f;
        RenderBackdropTargetTopB = 0.0f;
        RenderBackdropTargetBottomR = 0.0f;
        RenderBackdropTargetBottomG = 0.0f;
        RenderBackdropTargetBottomB = 0.0f;
    }

    // GLOBAL: LEGOINDY 0x00ac1654
    static f32 RenderBackdropWait = 0.0f;
    // GLOBAL: LEGOINDY 0x00ac1658
    i32 RenderBackdropBlack = 0;
    // GLOBAL: LEGOINDY 0x00ac165c
    static u8 ScreenGrabNeeded = 0;
    // GLOBAL: LEGOINDY 0x00ac1660
    i32 screendump = 0;
    // GLOBAL: LEGOINDY 0x00ac167c
    f32 CutBorderScale = 0;
    // GLOBAL: LEGOINDY 0x00ac1684
    static i32 old_pause_state = 0;

    // FUNCTION: LEGOINDY 0x005b9820
    void BackDrop_ResetColours(void) {
        RenderBackdropTopR = 0.0f;
        RenderBackdropTopG = 0.0f;
        RenderBackdropTopB = 0.0f;
        RenderBackdropBottomR = 0.0f;
        RenderBackdropBottomG = 0.0f;
        RenderBackdropBottomB = 0.0f;
        RenderBackdropWait = 0.0001f;
        BackDrop_ClearColourTargets();
    }

    // FUNCTION: LEGOINDY 0x005b9880
    void BackDrop_UpdateColours(i32 instant) {
        if (RenderBackdropBlack) {
            RenderBackdropTopR = 0.0f;
            RenderBackdropTopG = 0.0f;
            RenderBackdropTopB = 0.0f;
            RenderBackdropBottomR = 0.0f;
            RenderBackdropBottomG = 0.0f;
            RenderBackdropBottomB = 0.0f;
            return;
        }
        if (RenderBackdropWait > 0.0f) {
            RenderBackdropWait -= FRAMETIME;
            if (!(RenderBackdropWait <= 0.0f)) {
                return;
            }
            if (instant) {
                RenderBackdropTargetTopB = 0.0f;
                RenderBackdropTargetTopG = 0.0f;
                RenderBackdropTargetTopR = 0.0f;
                RenderBackdropTargetBottomB = 0.0f;
                RenderBackdropTargetBottomG = 0.0f;
                RenderBackdropTargetBottomR = 0.0f;
            } else {
                BackDrop_ClearColourTargets();
            }
            return;
        }
        if (RenderBackdropTopR == RenderBackdropTargetTopR && RenderBackdropTopG == RenderBackdropTargetTopG &&
            RenderBackdropTopB == RenderBackdropTargetTopB && RenderBackdropBottomR == RenderBackdropTargetBottomR &&
            RenderBackdropBottomG == RenderBackdropTargetBottomG && RenderBackdropBottomB == RenderBackdropTargetBottomB) {
            RenderBackdropWait = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 2.5 + 2.5);
            return;
        }
        {
            f32 step = (f32)(FRAMETIME * 10.0);
            RenderBackdropTopR = SeekLinearF(RenderBackdropTopR, RenderBackdropTargetTopR, step);
            RenderBackdropTopG = SeekLinearF(RenderBackdropTopG, RenderBackdropTargetTopG, step);
            RenderBackdropTopB = SeekLinearF(RenderBackdropTopB, RenderBackdropTargetTopB, step);
            RenderBackdropBottomR = SeekLinearF(RenderBackdropBottomR, RenderBackdropTargetBottomR, step);
            RenderBackdropBottomG = SeekLinearF(RenderBackdropBottomG, RenderBackdropTargetBottomG, step);
            RenderBackdropBottomB = SeekLinearF(RenderBackdropBottomB, RenderBackdropTargetBottomB, step);
        }
    }

    // FUNCTION: LEGOINDY 0x005b9ac0
    void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end) {
        NUGSCN *scene = backdrop_scene;
        if (scene == NULL) {
            scene = NuGScnRead(buffer, *end, path);
            backdrop_scene = scene;
        }
        memset(RenderBackdropSpecials, 0, sizeof(RenderBackdropSpecials));
        if (scene == NULL) {
            return;
        }
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[0], "ball1", 1);
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[1], "ball2", 1);
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[2], "ball3", 1);
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[3], "ball4", 1);
    }

    // FUNCTION: LEGOINDY 0x005b9b60
    void BackDrop_Update(f32 dt) {
        if (backdrop_scene != NULL) {
            NuGScnUpdate(backdrop_scene, (f32)(dt * 60.0));
        }
    }

    // FUNCTION: LEGOINDY 0x005b9cb0
    void BackDrop_Dump(void) {
        if (backdrop_scene != NULL) {
            NuGScnRemove(backdrop_scene);
        }
    }

    // GLOBAL: LEGOINDY 0x00a90d6c
    NUCAMERA *pNuCam = 0;
    // GLOBAL: LEGOINDY 0x00ac1540
    static f32 GameFogDuration = 0;
    // GLOBAL: LEGOINDY 0x00ac153c
    static void *GameFogSet = 0;
    // GLOBAL: LEGOINDY 0x00ac1584
    static i32 GameFogSnap = 0;
    // GLOBAL: LEGOINDY 0x00ac1508
    nuhspecial_s RenderBackdropSpecials[4] = {0};
    // GLOBAL: LEGOINDY 0x00ac1588
    nuhspecial_s FadeLoop_ObjHSpecial = {0};
    // GLOBAL: LEGOINDY 0x00ac1594
    f32 MainRenderTime = 0;
    // GLOBAL: LEGOINDY 0x00ac1538
    static f32 GameFogTime = 0;

    // FUNCTION: LEGOINDY 0x005b9d70
    void GameFog_Reset() {
        GameFogSnap = 1;
        GameFogDuration = 0.0f;
        GameFogSet = 0;
        GameFogTime = 0.0f;
    }

    // GLOBAL: LEGOINDY 0x00934164
    f32 ScreenPauseFadeSpeed = 2.0f;
    // GLOBAL: LEGOINDY 0x00934330
    i32 ScreenStillX = -32;
    // GLOBAL: LEGOINDY 0x00934334
    i32 ScreenStillY = -12;
    // GLOBAL: LEGOINDY 0x00934338
    i32 ScreenStillWidth = 10260;
    // GLOBAL: LEGOINDY 0x0093433c
    i32 ScreenStillHeight = 3592;
    // GLOBAL: LEGOINDY 0x00ac160c
    i32 back_rgba[2] = {0};
    // GLOBAL: LEGOINDY 0x00ac1624
    struct NUGSCN_s *FadeLoop_ObjScene = 0;
    // GLOBAL: LEGOINDY 0x00ac1628
    NUGSCN *backdrop_scene = 0;
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005ba700
    void KeepPointOnScreen(NUVEC *position, NUVEC *velocity) {
        if ((f64)position->x < (f64)-0.85f) {
            position->x = -0.85f;
            if (velocity != NULL) {
                velocity->x = 0.0f;
            }
        } else if ((f64)position->x > (f64)0.85f) {
            position->x = 0.85f;
            if (velocity != NULL) {
                velocity->x = 0.0f;
            }
        }
        if ((f64)position->y < (f64)-0.85f) {
            position->y = -0.85f;
            if (velocity != NULL) {
                velocity->y = 0.0f;
            }
        } else if ((f64)position->y > (f64)0.85f) {
            position->y = 0.85f;
            if (velocity != NULL) {
                velocity->y = 0.0f;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x005ba7a0
extern "C" void UpdateCutBorders(void) {
    f32 target_scale;
    if (CUTSTOPGAME != 0 || (LEGOCAMMODE_DOORCUT != -1 && GameCam->mode == LEGOCAMMODE_DOORCUT) ||
        (LEGOCAMMODE_OBSTACLE != -1 && GameCam->mode == LEGOCAMMODE_OBSTACLE && ObstacleCamBorders != 0)) {
        target_scale = 1.0f;
    } else {
        target_scale = 0.0f;
    }
    CutBorderScale = SeekLinearF(CutBorderScale, target_scale, FRAMETIME + FRAMETIME);
}

// FUNCTION: LEGOINDY 0x005baa10
extern "C" void DrawPauseScreenWipe(void) {
    i32 x;
    i32 y;
    i32 width;
    i32 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;

    NuRndrBeginScene(1);
    x = -0x20;
    u0 = 0.0f;
    v0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    y = -0xc;
    width = 0x2814;
    height = 0xe08;
    {
        u32 colours_left[4];
        u32 colours_right[4];
        u32 colours_top[4];
        u32 colours_bottom[4];
        if ((FadeSys.direction & 3) != 0) {
            if ((FadeSys.direction & 1) != 0) {
                colours_left[0] = 0x808080;
                colours_left[1] = 0x80808080;
                colours_left[2] = 0x808080;
                colours_left[3] = 0x80808080;
                x = (i32)((1.0f - FadeSys.fade) * 10260.0f);
                u0 = 1.0f - FadeSys.fade;
                width -= x;
                NuRndrGradRectUV2di(x - 0x402, y, 0x402, height, u0 - 0.1f, 0.0f, u0, 1.0f, colours_left, pause_rndr_mtl);
            } else {
                colours_right[0] = 0x80808080;
                colours_right[1] = 0x808080;
                colours_right[2] = 0x80808080;
                colours_right[3] = 0x808080;
                width = (i32)(FadeSys.fade * 10260.0f);
                u1 = FadeSys.fade;
                NuRndrGradRectUV2di(width - 0x20, -0xc, 0x402, 0xe08, u1, 0.0f, u1 + 0.1f, 1.0f, colours_right, pause_rndr_mtl);
            }
        } else if ((FadeSys.direction & 0xc) != 0) {
            if ((FadeSys.direction & 4) != 0) {
                colours_top[0] = 0x808080;
                colours_top[1] = 0x808080;
                colours_top[2] = 0x80808080;
                colours_top[3] = 0x80808080;
                y = (i32)((1.0f - FadeSys.fade) * 3592.0f);
                v0 = 1.0f - FadeSys.fade;
                height -= y;
                NuRndrGradRectUV2di(-0x20, y - 0x167, 0x2814, 0x167, 0.0f, v0 - 0.1f, 1.0f, v0, colours_top, pause_rndr_mtl);
            } else {
                colours_bottom[0] = 0x80808080;
                colours_bottom[1] = 0x80808080;
                colours_bottom[2] = 0x808080;
                colours_bottom[3] = 0x808080;
                height = (i32)(FadeSys.fade * 3592.0f);
                v1 = FadeSys.fade;
                NuRndrGradRectUV2di(-0x20, height - 0xc, 0x2814, 0x167, 0.0f, v1, 1.0f, v1 + 0.1f, colours_bottom, pause_rndr_mtl);
            }
        }
    }
    NuRndrRectUV2di(x, y, width, height, u0, v0, u1, v1, (i32)0x80808080, pause_rndr_mtl);
    NuRndrEndScene();
}

// FUNCTION: LEGOINDY 0x005bacc0
extern "C" void StillMemRestore() {
}

// FUNCTION: LEGOINDY 0x005bae70
extern "C" void NeedScreenGrab(i32 needed) {
    ScreenGrabNeeded = needed != 0;
}

// FUNCTION: LEGOINDY 0x005bae80
extern "C" u8 IsGrabbingScreen(void) {
    return ScreenGrabNeeded;
}

// FUNCTION: LEGOINDY 0x005bae90
extern "C" void DrawStillScreen(i32 clear) {
    NuRndrBeginScene(1);
    NuVpGetCurrentViewport();
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    if (MainRenderTime < 1.0f) {
        const i32 colour = (((i32)(MainRenderTime * 128.0f)) << 24) | 0x00808080;
        u32 colours[4] = {colour, colour, colour, colour};
        NuRndrGradRectUV2di(ScreenStillX, ScreenStillY, ScreenStillWidth, ScreenStillHeight, 0.0f, 0.0f, 1.0f, 1.0f, colours,
                            pause_rndr_mtl);
    } else {
        NuRndrRectUV2di(ScreenStillX, ScreenStillY, ScreenStillWidth, ScreenStillHeight, 0.0f, 0.0f, 1.0f, 1.0f, 0x80808080u,
                        pause_rndr_mtl);
    }
    NuRndrEndScene();
}

// FUNCTION: LEGOINDY 0x005bafa0
extern "C" void DrawPauseFade(void) {
    if (editor_active != 0 || screendump != 0) {
        return;
    }
    if (Paused == 0 && NetPaused == 0) {
        pause_fade = MAX(pause_fade - FRAMETIME * ScreenPauseFadeSpeed, 0.0f);
    } else {
        pause_fade = MIN(FRAMETIME * ScreenPauseFadeSpeed + pause_fade, 1.0f);
    }
}

// FUNCTION: LEGOINDY 0x005bb020
extern "C" void PauseStateClear() {
    Paused = 0;
    old_pause_state = 0;
}

extern "C" {}

// FUNCTION: LEGOINDY 0x005bb490
extern "C" void NoRender(void) {
    pNuCam->mtx = NuMtxSetIdentityTemplate;
    NuCameraSet(pNuCam);
    NuRndrBeginScene(1);
    if (back_rgba[0] == back_rgba[1]) {
        NuRndrClear(0xf00, back_rgba[0], 1.0f);
    } else {
        NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
    }
    if (MainRenderTime != 1.0f) {
        BackDrop_Draw(1.0f - MainRenderTime, 0);
    }
    NuRndrEndScene();
}

extern "C" {}
