// legogame/gameaiscript.cpp: placed by tools/new.py; file name from saga-pc.

#include "../nu2api/nucore/common.h"
#include <stddef.h>

struct AISYS;
struct AISCRIPTPROCESS;

// saga-pc's AIPACKET (it calls this type AIPACKET), trimmed to what
// Condition_NumForceObjects proves: the first member, pd0 at 0x00. The other
// conditions take it as a parameter they do not read.
struct AIPACKET_s {
    void *pd0; // 0x00
};

// saga-pc's GIZAIMESSAGE (the script's message argument), trimmed to what
// Condition_Message proves: the value float at 0x28.
struct GIZAIMESSAGE {
    unsigned char pad_00[0x28];
    f32 value; // 0x28
};

// saga-pc's NUINSTANIM (the rigid anim instance argument), trimmed to what
// Condition_RigidAnimFrame proves: ltime at 0x4c.
struct NUINSTANIM {
    unsigned char pad_00[0x4c];
    f32 ltime; // 0x4c
};

// saga-pc's Game (game.h: GAMESAVE with options_save at 0x0004; audio.h:
// OPTIONSSAVE with music_enabled at 0x0006). Condition_MusicOn reads
// Game.options_save.music_enabled, which the disassembly places at 0x9a5692;
// with saga-pc's offsets (0x4 + 0x6 = 0xa) that puts Game at 0x9a5688, in
// the zeroed part of .data - consistent with saga-pc's `GAMESAVE Game = {0}`.
// LIJ1's Game base and the rest of the layout are unproven beyond this; the
// offsets come with the functions that read them.
struct OPTIONSSAVE {
    unsigned char pad_00[0x6];
    u8 music_enabled; // 0x06
};

struct GAMESAVE {
    unsigned char pad_00[0x4];
    OPTIONSSAVE options_save; // 0x04
};

// GLOBAL: LEGOINDY 0x009a5688
static GAMESAVE Game = {0};

// from lb1 batman/aiconditions_unk.cpp 0x0044fd60: byte-identical in LIJ1
// (lb1-map.tsv, class exact). lb1's OWNER(packet) is ((packet)->pd0); VC8
// loads the packet for the comparison, folds the two equal arms, and leaves
// the load in - hence 7 bytes for what reads like a constant return.
// FUNCTION: LEGOINDY 0x0044b680
f32 Condition_NumForceObjects(AISYS *sys, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *str, void *data) {
    if (packet->pd0 == NULL) {
        return 0.0f;
    }
    return 0.0f;
}

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x0044b870
extern "C" f32 Condition_Message(AISYS *system, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *name, void *argument) {
    GIZAIMESSAGE *message = (GIZAIMESSAGE *)argument;
    if (message != NULL) {
        return message->value;
    }
    return 0.0f;
}

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x0044ba40
extern "C" f32 Condition_RigidAnimFrame(AISYS *system, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *name, void *argument) {
    if (argument != NULL) {
        return ((NUINSTANIM *)argument)->ltime;
    }
    return 1.0f;
}

// GLOBAL: LEGOINDY 0x009bc38c
extern f32 g_unk009bc38c;

// FUNCTION: LEGOINDY 0x0044c2b0
f32 Unk_0044c2b0(void) {
    return g_unk009bc38c;
}

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOINDY 0x0044dad0
extern "C" f32 Condition_MusicOn(AISYS *system, AISCRIPTPROCESS *process, AIPACKET_s *packet, char *name, void *argument) {
    if (Game.options_save.music_enabled != 0) {
        return 1.0f;
    }
    return 0.0f;
}
