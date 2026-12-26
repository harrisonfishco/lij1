// legoapi/gizmopickups.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "batman.h"
#include "legoapi/characters/motion.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x006167a0
extern "C" i32 GizmoPickup_GetOutput(GIZMO *gizmo, i32 output, i32 mode) {
    return (gizmo->pickup->flags >> 3) & 1;
}

// GLOBAL: LEGOINDY 0x009386ec
char *GizmoPickup_OutputName = "Collected";

// FUNCTION: LEGOINDY 0x006167c0
extern "C" char *GizmoPickup_GetOutputName(GIZMO *gizmo, i32 output) {
    return GizmoPickup_OutputName;
}

// FUNCTION: LEGOINDY 0x006167d0
extern "C" i32 GizmoPickup_GetNumOutputs(GIZMO *unused) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00616930
extern "C" void *GizmoPickups_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
    return GizmoBufferAlloc(buffer, end, 0x100);
}

// FUNCTION: LEGOINDY 0x00616950
extern "C" void GizmoPickups_ClearProgress(void *owner, void *progress_ptr) {
    PICKUP_PROGRESS *progress = (PICKUP_PROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    memset(progress->visible, -1, sizeof(progress->visible));
    memset(progress->enabled, -1, sizeof(progress->enabled));
    memset(progress->collected, 0, sizeof(progress->collected));
    memset(progress->reserved, 0, sizeof(progress->reserved));
}

// FUNCTION: LEGOINDY 0x00616c90
extern "C" void GizmoPickup_SetVisibility(GIZMO *gizmo, i32 visible) {
    GIZMOPICKUP *pickup;
    if (gizmo != NULL) {
        pickup = (GIZMOPICKUP *)gizmo->object;
        pickup->state_visible = visible != 0;
    }
}

// FUNCTION: LEGOINDY 0x00616fd0
extern "C" NUVEC *GizmoPickup_GetPos(GIZMO *gizmo) {
    if (gizmo == NULL) {
        return NULL;
    }
    return &gizmo->pickup->position;
}

// FUNCTION: LEGOINDY 0x00617250
i32 GizmoPickup_BeenTurnedOn(GIZMOPICKUP *pickup) {
    return pickup != NULL ? pickup->flags >> 7 : 0;
}

// FUNCTION: LEGOINDY 0x00617270
void GizmoPickups_PostLoad(void *world, void *system) {
}

// FUNCTION: LEGOINDY 0x00617b50
extern "C" void MiniKitDetector(NUVEC *position) {
    ADD_GAME_MESSAGE message = AddGameMsg_Default;
    message.text = LEGOASCII_BIGARROW != NULL ? LEGOASCII_BIGARROW : txt_UNKNOWN;
    message.position = position;
    message.flags = GAMEMSG_WORLD_POSITION | GAMEMSG_FOLLOW | GAMEMSG_ONE_FRAME | GAMEMSG_BEHIND_CAMERA;
    message.scale = 0.6f;
    message.slot_flags = 4;
    message.draw_fn = (void *)(GameMsg_Draw_MiniKitDetector);
    AddGameMsg(&message);
}

// FUNCTION: LEGOINDY 0x00617bb0
void ResetCoinPacket(void *packet) {
    COIN_RESET_PACKET *view = (COIN_RESET_PACKET *)packet;
    if (packet != NULL) {
        view->scale = 1.0f;
        view->double_score_timer = 0.0f;
        view->active = 1;
    }
}

// FUNCTION: LEGOINDY 0x00617bd0
void UpdateCoinPacket(PLAYER_COIN_PACKET *packet, i32 active, i32 player_index) {
    u32 decrement;
    if (packet == NULL) {
        return;
    }
    if (active != 0) {
        packet->scale = SeekLinearF(packet->scale, 1.0f, FRAMETIME * 3.0);
        if ((DoubleScore & (1 << player_index)) != 0) {
            if (packet->multiplier_time > 0.0f) {
                packet->multiplier_time -= FRAMETIME;
                if (packet->multiplier_time <= 0.0f) {
                    packet->multiplier = 1;
                }
            }
        } else {
            packet->multiplier_time = 0.0f;
            packet->multiplier = 1;
        }
    } else {
        packet->multiplier = 1;
        packet->scale = 1.0f;
        packet->multiplier_time = 0.0f;
        if (BonusArea != 0) {
            if (packet->coins < 10) {
                packet->coins = 0;
                return;
            }
            decrement = (u32)((f64)FRAMETIME * 20000.0);
            decrement = (decrement / 10) * 10;
            if (decrement < 10) {
                decrement = 10;
            }
            if (decrement > packet->coins) {
                packet->coins = 0;
            } else {
                packet->coins -= decrement;
            }
        }
    }
}
