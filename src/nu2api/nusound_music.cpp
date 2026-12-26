// nu2api/nusound_music.cpp: placed by tools/new.py; file name from saga-pc.

#include "nucore/common.h"
#include <stddef.h>

struct NUFPAR; // the parser struct; the functions below do not touch it

// The music system, from saga-pc's numusic.h (same engine tree): these are
// its ClassToName, the three flag setters the script parser calls, and the
// three xs wrappers that forward to them.
// The layout declares only what these functions prove - Track::flags at
// 0x38 and NuMusic::current_track at 0x20, saga-pc's own offsets agree -
// and pads the rest; the full class (0x1e4 bytes there) is unproven for
// LIJ1 until something else of it is matched.
class NuMusic {
  public:
    struct Track {
        unsigned char pad_00[0x38];
        u32 flags; // 0x38: bit 1 = no-duck, bit 2 = looping
    };

    const char *ClassToName(u32 class_mask);
    void xNoDuck(NUFPAR *parser);
    void xLooping(NUFPAR *parser);
    void xNonLooping(NUFPAR *parser);
    // the xs wrappers: static (the disassembly is cdecl and the body works
    // through the ctx argument, not this), forwarding to the x* setters
    static void xsNoDuck(NUFPAR *p, void *ctx);
    static void xsLooping(NUFPAR *p, void *ctx);
    static void xsNonLooping(NUFPAR *p, void *ctx);

    unsigned char pad_00[0x20];
    Track *current_track; // 0x20
};

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052cb70
const char *NuMusic::ClassToName(u32 class_mask) {
    return "UNKNOWN";
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052d1f0
void NuMusic::xNoDuck(NUFPAR *parser) {
    current_track->flags |= 1;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052d200
void NuMusic::xLooping(NUFPAR *parser) {
    current_track->flags |= 2;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052d210
void NuMusic::xNonLooping(NUFPAR *parser) {
    current_track->flags &= ~2u;
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052ee50
void NuMusic::xsNoDuck(NUFPAR *p, void *ctx) {
    ((NuMusic *)ctx)->xNoDuck(p);
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052ee60
void NuMusic::xsLooping(NUFPAR *p, void *ctx) {
    ((NuMusic *)ctx)->xLooping(p);
}

// from saga-pc nu2api/nusound_music.cpp
// FUNCTION: LEGOINDY 0x0052ee70
void NuMusic::xsNonLooping(NUFPAR *p, void *ctx) {
    ((NuMusic *)ctx)->xNonLooping(p);
}
