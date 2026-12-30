// legoapi/hits.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/characters/core/character.h"
#include "legoapi/items/objects/gameobjects.h"
#include <stdlib.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" i32 CannotKill(GAMEOBJECT *object) {
    if ((CInfo[object->player.character_context].flags & 0x02000000) != 0) {
        return 1;
    }
    return (object->character_data->game_character->flags_094 & CHARACTER_OPTION_CANNOT_KILL) != 0 && object->player_index == -1;
}

struct Obj005dd0d0 {
    u8 gap0[0x80 - 0x0];
    nuvec_s v80;
    u8 gap8c[0x1498 - 0x8c];
    f32 f1498;
    u8 pad149c[0x14b0 - 0x149c];
    f32 f14b0;
    u8 pad14b4[0x1522 - 0x14b4];
    u8 b1522;
    signed char b1523;
};

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" f32 FRAMETIME;

// from lb1 gameapi/unk_005dfa40.cpp
void RegenerateHearts(Obj005dd0d0 *obj) {
    if (obj->b1523 > 0 && obj->b1523 < obj->b1522 && obj->f14b0 <= 0.0f && obj->f1498 <= 0.0f) {
        if (ParticlesPerSecond(1.0f, FRAMETIME) > 0) {
            obj->b1523++;
            GameAudio_PlaySfx(0x30, &obj->v80, 0, 0);
        }
    }
}

i32 NoLayerKill(GAMEOBJECT *object) {
    return (object->character_data->game_character->flags_094 & 0x2000000) != 0 && object->ground_layer == 6;
}

GAMEOBJECT *BossKilled(i32 character_id) {
    GAMEOBJECT *object = FindGameObject(character_id, APIOBJECT_SIDE_BADDIE, 1, 1, 0);
    if (object != NULL && (object->portal_flags & APIOBJECT_BOSS) != 0) {
        if (object->dead != 0 || object->current_hp == 0) {
            return object;
        }
    }
    return NULL;
}
