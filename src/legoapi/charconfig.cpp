// legoapi/charconfig.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/charconfig.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00ace9b8
CHARCONFIG charconfig = {0};

/* Defined at the end of this file; called with and without a path. */
/* MATCH-EXCEPTION: it is also called with no arguments or with a number first; those calls go through a type
 * without a prototype, as C allows no other way. */
#define CHARCONFIG_PAK_DIAGNOSTIC_UNPROTOTYPED ((void (*)(...))CharConfigPakDiagnostic)

// Not paired with a LIJ1 address: the functions here need it.
static void CC_SetTimebase(NUFPAR *parser, i32 index) {
    if (NuFParGetWord(parser) != 0) {
        f32 distance = NuAToF(parser->word_buffer_ptr);
        if (NuFParGetWord(parser) != 0) {
            i32 frames = NuAToI(parser->word_buffer_ptr);
            charconfig.runtime->ai_update_distances[index] = distance;
            charconfig.runtime->ai_update_intervals[index] = (u8)frames;
            charconfig.flags |= CHARCONFIG_TIMEBASE;
        }
    }
}

// FUNCTION: LEGOINDY 0x00601ee0
void CC_name_id(NUFPAR *parser) {
    charconfig.character->name_id = NuFParGetInt(parser);
}

// FUNCTION: LEGOINDY 0x00601f00
void CC_mass(NUFPAR *parser) {
    charconfig.character->scaled_radius = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f20
void CC_radius(NUFPAR *parser) {
    charconfig.character->collision_radius = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f40
void CC_miny(NUFPAR *parser) {
    charconfig.character->bottom = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f60
void CC_maxy(NUFPAR *parser) {
    charconfig.character->top = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00601f80
void CC_scale(NUFPAR *parser) {
    charconfig.character->model_scale = NuFParGetFloat(parser);
}

/* Reads the next word as a locator index; zero when the line has no more words. */
// MATCH-EXCEPTION: the original inlines this reader into both callers with no out-of-line copy and without
// rotating the loop; a static inline function leaves a COMDAT in the object, so it is written as a macro.
#define CC_READ_LOCATOR_INDEX(parser, locator) (NuFParGetWord(parser) == 0 ? 0 : (*(locator) = NuAToI((parser)->word_buffer_ptr), 1))

// FUNCTION: LEGOINDY 0x00605bc0
void CC_heardistance(NUFPAR *parser) {
    charconfig.runtime->heardistance = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00605c00
void CC_slow_down_time(NUFPAR *parser) {
    charconfig.runtime->slow_down_time = NuFParGetFloat(parser);
}

// FUNCTION: LEGOINDY 0x00607bb0
void CC_set_timebaseupdate1(NUFPAR *parser) {
    CC_SetTimebase(parser, 0);
}

// FUNCTION: LEGOINDY 0x00607bc0
void CC_set_timebaseupdate2(NUFPAR *parser) {
    CC_SetTimebase(parser, 0);
}

// FUNCTION: LEGOINDY 0x00607bd0
void CC_set_timebaseupdate3(NUFPAR *parser) {
    CC_SetTimebase(parser, 0);
}

// FUNCTION: LEGOINDY 0x00607be0
void CC_set_timebaseupdate4(NUFPAR *parser) {
    CC_SetTimebase(parser, 0);
}

// Not paired with a LIJ1 address: the functions here need it.
static f32 CharConfigFdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// FUNCTION: LEGOINDY 0x006087d0
void CharConfig_CalculateJumpStats(float jump_speed, float gravity, float *duration, float *height) {
    f32 ascent_time = CharConfigFdiv(0.0f - jump_speed, gravity);
    if (duration != NULL) {
        *duration = ascent_time * 2.0f;
    }
    if (height != NULL) {
        *height = jump_speed * ascent_time + gravity * 0.5 * ascent_time * ascent_time;
    }
}

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif
