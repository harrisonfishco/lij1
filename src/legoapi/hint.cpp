// legoapi/hint.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00acce94
HINTSYS hintsys = {0};

// FUNCTION: LEGOINDY 0x005f7e50
i32 Hint_CurrentId(void) {
    return hintsys.active_hint != NULL ? hintsys.active_hint->id : -1;
}

// FUNCTION: LEGOINDY 0x005f7f40
extern "C" void HintSys_Dismiss(void) {
    hintsys.state = 2;
    hintsys.display_elapsed = 0.0f;
    hintsys.active_hint = NULL;
}

// FUNCTION: LEGOINDY 0x005f7f60
void RegisterWithHintSys(void (*draw_fn)(HINT *, i32), HINT *hints, u32 *save_bits, i32 save_word_count) {
    hintsys.display_elapsed = 0.0f;
    hintsys.draw_fn = draw_fn;
    hintsys.hints = hints;
    hintsys.save_bits = save_bits;
    hintsys.save_word_count = save_word_count;
    hintsys.state = 2;
    hintsys.active_hint = NULL;
}

// FUNCTION: LEGOINDY 0x005f7fa0
void Hint_CancelCurrent(void) {
    HINT *hint = hintsys.active_hint;
    if (hint != NULL) {
        if (hint->display_duration != 0.0f && (f64)hint->display_duration - 0.5 > hintsys.display_elapsed) {
            hintsys.display_elapsed = (f32)((f64)hint->display_duration - 0.5);
        }
        hint->cooldown = 0.0f;
    }
}

// FUNCTION: LEGOINDY 0x005f7fe0
void Hint_Reset(void) {
    HINT *hint = hintsys.hints;
    if (hint == NULL) {
        return;
    }
    while (hint->id != -1) {
        hint->cooldown = 0.0f;
        ++hint;
    }
    hintsys.display_elapsed = 0.0f;
    hintsys.state = 2;
    hintsys.alpha = 0.0f;
    hintsys.active_hint = NULL;
}

// FUNCTION: LEGOINDY 0x005f80e0
extern "C" void Hint_SaveBits(i32 index, i32 set) {
    i32 word = index / 32;
    if (word < hintsys.save_word_count) {
        if (set == 1) {
            hintsys.save_bits[word] |= 1 << (index & 31);
        } else {
            hintsys.save_bits[word] &= ~(1 << (index & 31));
        }
    }
}

// FUNCTION: LEGOINDY 0x005f8120
void Hint_SaveGameState(HINT *hint) {
    HINT *candidate;
    i32 index;
    if (hintsys.hints == NULL || hintsys.save_bits == NULL) {
        return;
    }
    for (candidate = hintsys.hints, index = 0; candidate->id != -1; ++candidate, ++index) {
        if ((u16)candidate->id == (u16)hint->id) {
            if (index / 32 < hintsys.save_word_count) {
                hintsys.save_bits[index / 32] |= 1u << (index & 31);
            }
            return;
        }
    }
}

// FUNCTION: LEGOINDY 0x005f8280
void Hint_Draw(i32 viewport) {
    if (hintsys.active_hint != NULL && hintsys.draw_fn != NULL) {
        hintsys.draw_fn(hintsys.active_hint, viewport);
    }
}

// FUNCTION: LEGOINDY 0x005f8370
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed) {
    HINT *hint;
    if (hintsys.active_hint != NULL && hintsys.active_hint->id == hint_id) {
        return;
    }
    if (hint_id < 0 || TTab[hint_id] == NULL) {
        hintsys.active_hint = NULL;
        return;
    }
    hint = Hint_FindHint(hint_id);
    if (hint != NULL) {
        Hint_SetHint(hint, force, allow_completed);
    }
}
