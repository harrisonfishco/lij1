// legogame/gamestatus.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include <stdio.h>
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/menus/core/gamemessage.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/utilities.h"
#include "legogame/gamestatus.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

f32 getFinishedStatusAlpha(STATUSPACKET_s *packet) {
    if (packet->stage->type == STATUS_STAGE_FADE || packet->stage->type == STATUS_STAGE_SAVE) {
        return 0.0f;
    }
    if (packet->stage->type == STATUS_STAGE_EXIT) {
        if (packet->stage->step_time < 1.0f) {
            f32 alpha = 1.0 - (f64)packet->stage->step_time;
            return alpha;
        }
        return 0.0f;
    }
    if (packet->stage->type == STATUS_STAGE_GOLD_BRICK) {
        if (packet->stage->step == STATUS_STEP_START) {
            return 1.0f;
        }
        if (packet->stage->step_time < 1.0f) {
            f32 alpha = 1.0 - (f64)packet->stage->step_time;
            return alpha;
        } else {
            f32 fade_start = (f64)packet->stage->step_duration - 1.0;
            if (packet->stage->step_time >= fade_start) {
                f32 alpha = ((f64)packet->stage->step_time - (f64)fade_start) / ((f64)packet->stage->step_duration - (f64)fade_start);
                return alpha;
            }
            return 0.0f;
        }
    }
    if (packet->stage == NULL) {
        return 0.0f;
    }
    return 1.0f;
}

f32 iconalphaoverride = 0;
f32 StatusAllMiniKitsY = -0.5f;
f32 StatusIconY = 0;

// from lb1 legogame/unk_00679840.cpp
extern char g_unk00ad33c0[];

const char *FUN_004751e0() {
    return g_unk00ad33c0;
}

// from lb1 legogame/unk_00431950.cpp
i32 Unk_00475230(void) {
    return 0;
}

// from lb1 legogame/unk_00431950.cpp
i32 Unk_00475240(void) {
    return 0;
}

void Coins_LSW_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    u32 remaining;
    StatusIconY = StatusIconsOnOff(1.0f);
    remaining = packet->coins_remaining[0] + packet->coins_remaining[1];
    IncreaseScore(packet->score, remaining, 0);
    packet->coins_remaining[0] = 0;
    packet->coins_remaining[1] = 0;
    NextStatusStage(packet);
}

void CollectCharcters_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (stage->step == 0) {
        stage->step = 1;
    }
    while (StatusNewCharacterIds[(i32)((u32)stage->step - 1u)] != -1) {
        AddToCollection(StatusNewCharacterIds[(i32)((u32)stage->step - 1u)]);
        stage->step = (i32)((u32)stage->step + 1u);
    }
    NextStatusStage(packet);
    NextStatusStage(packet);
}

f32 StatusCollectionY = -0.5f;

void CollectCharactersOff_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
}

void CollectCharactersOff_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case STATUS_STEP_START:
            stage->step = STATUS_STEP_RUNNING;
            stage->step_time = 0.0f;
            stage->step_duration = 1.0f;
            break;
        case STATUS_STEP_RUNNING: {
            f32 accumulated = stage->step_time;
            accumulated += elapsed;
            stage->step_time = accumulated;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
            }
            break;
        }
    }
}

void CollectCharactersOff_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    f32 alpha;
    COLLECTION_BUILD *collection = (packet->result_flags & STATUSPACKET_VEHICLE_AREA) != 0 ? &VehicleCollection : &CharacterCollection;
    if (current == 0) {
        return;
    }
    if (stage->step <= STATUS_STEP_START) {
        alpha = 1.0f;
    } else {
        f32 time = stage->step_time;
        f32 duration = stage->step_duration;
        f32 ratio;
        if (time != 0.0f && duration != 0.0f) {
            ratio = time / duration;
        } else {
            ratio = 0.0f;
        }
        alpha = 1.0f - ratio;
    }
    Collection_Draw(collection, 0.0f, StatusCollectionY, collection->scale, NULL, alpha, 0);
}

struct Unk47c410Kind {
    u8 pad0[0xc];
    i32 type;
};

struct StatusPacket64 {
    u8 pad0[0x14 - 0x0];
    u8 *area;
    u8 pad18[0x1c - 0x18];
    u32 *score;
    u8 pad20[0x84 - 0x20];
    u32 remaining[2];
    u32 collected[2];
    u8 pad94[0xae - 0x94];
    u8 challenge;
    u8 mission;
    u8 padb0[0xb8 - 0xb0];
    u32 flags;
    u8 padbc[0xbd - 0xbc];
    u8 count_c1;
    u8 padbe[0x134 - 0xbe];
    Unk47c410Kind *kind;
};

// from lb1 legogame/unk_004782f0.cpp
void Unk_0047ade0(void *stage, STATUSPACKET_s *packet) {
    NextStatusStage((STATUSPACKET_s *)((struct StatusPacket64 *)packet));
}

void Unk_0047b140(void) {
}

void Unk_0047c150(void) {
}

void Unk_0047c6d0(void) {
}

void ChallangeCash_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
    NUVEC position = {0.0f, StatusAllMiniKitsY, 1.0f};
    if (current == 0) {
        return;
    }
    if (stage->step == STATUS_STEP_START) {
        iconalphaoverride = 0.0f;
        return;
    }
    if (stage->step_time >= 0.5f) {
        iconalphaoverride = 1.0f;
    } else {
        iconalphaoverride = stage->step_time + stage->step_time;
    }
    if (stage->step_time < 2.0f && NuFmod(stage->step_time, 0.2f) >= (f64)0.1f) {
        i32 second_player = (packet->flags_word >> 5) & 1;
        f32 winner_x = second_player == 0 ? -0.675f : 0.675f;
        SmartTextEx(TTab[g_unk009c5140], winner_x, STATSPOSY, 1.0f, 0.7f, 0.7f, 0.7f, second_player != 0 ? 8 : 2, 0, 255, 0, 0.35f, 1, NULL,
                    0, (i32)(iconalphaoverride * 128.0));
    }
    if (stage->step == CHALLENGE_CASH_STEP_COUNT) {
        AddGameMessage(TTab[dat_008806e8], &position, 0.7f, &position, 0.7f, 255, 0, 127, GAMEMSG_DRAW_SCALE | GAMEMSG_FADE, 2.0f);
    }
}
