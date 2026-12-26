// legoapi/players.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/players.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00aae210
GAMEOBJECT *player = 0;
// GLOBAL: LEGOINDY 0x00aae214
GAMEOBJECT *player2 = 0;

// FUNCTION: LEGOINDY 0x005b2260
void SetPlayer(void) {
    if (Player[0] != NULL && (Player[0]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        player = Player[0];
        if (Player[1] != NULL && (Player[1]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
            player2 = Player[1];
            return;
        }
    } else if (Player[1] != NULL && (Player[1]->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        player = Player[1];
    } else {
        player = NULL;
        return;
    }
    player2 = NULL;
}

// FUNCTION: LEGOINDY 0x005b31e0
i32 Arcade_BothPlayersActive(void) {
    return Player[0] != NULL && (Player[0]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0 && Player[1] != NULL &&
           (Player[1]->flags_1fc & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0;
}
