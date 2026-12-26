// legoapi/control_setup.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "gameapi/apitext.h"
#include "legogame/startup.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00404810
i32 PC_CONTROL_SCREEN::ItemAllowsBinding(PC_CONTROL_ROW *row, i32 index, i32 player) {
    PC_CONTROL_ITEM *item = &row->items[index];
    const i32 kind = item->kind;
    const u8 flags = item->flags;
    if (!(flags & 0x10) && (kind == 0 || kind == 2)) {
        i32 blocked = 0;
        if (player == 0) {
            if (flags & PC_CONTROL_ITEM_UNBOUND_PLAYER1) {
                blocked = 1;
            }
        } else if (player == 1) {
            if (flags & PC_CONTROL_ITEM_UNBOUND_PLAYER2) {
                blocked = 1;
            }
        }
        if (blocked) {
            return 0;
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x004040c0
i32 PC_CONTROL_SCREEN::GetSavedPort(i32 player) {
    return saved_ports[player];
}

// FUNCTION: LEGOINDY 0x004040d0
void PC_CONTROL_SCREEN::SetPlaySoundFn(void (*callback)(i32)) {
    play_sound = callback;
}

// FUNCTION: LEGOINDY 0x004042b0
void PC_CONTROL_SCREEN::BeginFadeOut(i32) {
    phase = PC_CONTROL_FADE_OUT;
}

// FUNCTION: LEGOINDY 0x00404380
i32 PC_CONTROL_SCREEN::WaitForRelease(void) {
    if (release_frames == 0) {
        return 1;
    }
    PcInputResetMouseMotion();
    i32 kind;
    i32 value;
    if (PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 0) < 0) {
        release_frames -= 1;
    } else {
        release_frames = release_reset;
    }
    return release_frames == 0;
}

// FUNCTION: LEGOINDY 0x004043f0
void PC_CONTROL_SCREEN::PlaySoundCallback(i32 sound) {
    if (play_sound) {
        play_sound(sound);
    }
}

// FUNCTION: LEGOINDY 0x00404410
void PC_CONTROL_SCREEN::ResetReleaseFrames(void) {
    release_frames = release_reset = 3;
    PcInputResetMouseMotion();
}

extern "C" { // GLOBAL: LEGOINDY 0x00904230
    PC_CONTROL_SCREEN PcControlScreen = {0,
                                         0,
                                         0,
                                         0,
                                         0,
                                         0,
                                         0.0f,
                                         0.0f,
                                         0.0f,
                                         0,
                                         0,
                                         0,
                                         0,
                                         0,
                                         0,
                                         0.9f,
                                         0.8f,
                                         0,
                                         {0, 0, 0, 0},
                                         {0, 0, 0, 0},
                                         {-1, -1, -1, -1},
                                         0,
                                         0,
                                         {0, 0, 0},
                                         NULL,
                                         {32.0f, 32.0f, 32.0f, 32.0f},
                                         {0, 0, 0, 0},
                                         5.0f,
                                         0.0f,
                                         NULL,
                                         {{0}},
                                         {0},
                                         {{0}},
                                         0.0f,
                                         NULL,
                                         NULL};

    /* Original source name unknown. PlayersDropInOut calls it rather than inlining it. */
    // FUNCTION: LEGOINDY 0x004058e0
    i32 PC_CtrlConfigGetPlayerPort(i32 player_index) {
        if (player_index < 0) {
            return -1;
        }
        return PlayerDevicePorts[player_index];
    }

    // FUNCTION: LEGOINDY 0x00408040
    i32 PcControlUpdate(FRAME_PAD *first, FRAME_PAD *second, f32 elapsed) {
        return PcControlScreen.Update(first, second, elapsed);
    }
}

/* Native421720; append to ControlSetup source after API declarations. */

extern "C" {}

// FUNCTION: LEGOINDY 0x00404170
extern "C" void fun_00420210() {
}

// FUNCTION: LEGOINDY 0x00405770
i32 PC_CONTROL_SCREEN::CountPlayerRows(PC_CONTROL_ROW *row) {
    i32 result = 0;
    PC_CONTROL_ITEM *item = row->items;
    for (i32 i = 0; i < row->count; ++i, ++item) {
        if ((item->kind == 2 || item->kind == 0) &&
            (!(item->flags & PC_CONTROL_ITEM_UNBOUND_PLAYER1) || !(item->flags & PC_CONTROL_ITEM_UNBOUND_PLAYER2))) {
            ++result;
        }
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00404ae0
u32 PC_CONTROL_SCREEN::ScaleAlpha(f32 alpha, u32 colour) {
    f32 scaled = (colour >> 24) * alpha;
    if (scaled > 255.0) {
        scaled = 255.0f;
    }
    return ((u32)scaled << 24) | (colour & 0xffffff);
}

// FUNCTION: LEGOINDY 0x00404980
u32 PC_CONTROL_SCREEN::ScaleColour(f32 brightness, f32 alpha, u32 colour) {
    f32 a = (colour >> 24) * alpha;
    if (a > 255.0) {
        a = 255.0f;
    }
    f32 r = (colour & 0xff) * brightness;
    if (r > 255.0) {
        r = 255.0f;
    }
    f32 g = ((colour >> 8) & 0xff) * brightness;
    if (g > 255.0) {
        g = 255.0f;
    }
    f32 b = ((colour >> 16) & 0xff) * brightness;
    if (b > 255.0) {
        b = 255.0f;
    }
    return (((i32)b & 0xff) << 16) | ((i32)a << 24) | (((i32)g & 0xff) << 8) | ((i32)r & 0xff);
}

// FUNCTION: LEGOINDY 0x00405410
void PC_CONTROL_SCREEN::ClearTextKeys(void) {
    for (i32 i = 0; i < 12; ++i) {
        text[i].key = 0;
    }
}

// FUNCTION: LEGOINDY 0x00405440
u32 PC_CONTROL_SCREEN::HashString(const char *string) {
    i32 count = NuStrLen(string);
    if (!count) {
        return 0;
    }
    i32 prefix = (u32)string & 3;
    if (prefix > count) {
        prefix = count;
    }
    u32 hash = 0;
    for (i32 i = 0; i < prefix; ++i) {
        hash = (hash << 8) | (i8)*string++;
    }
    count -= prefix;
    i32 tail = count & 3;
    count -= tail;
    for (i32 i = 0; i < count; i += 4) {
        hash = (hash & 0x80000000) ? (hash << 1) | 1 : hash << 1;
        hash ^= *(const u32 *)string;
        string += 4;
    }
    if (tail) {
        u32 value = 0;
        for (i32 i = 0; i < tail; ++i) {
            value = (value << 8) | (i8)*string++;
        }
        hash = ((hash & 0x80000000) ? (hash << 1) | 1 : hash << 1) ^ value;
    }
    return hash;
}

// FUNCTION: LEGOINDY 0x004048e0
extern "C" void PcControlFontScale(VUFNT *font, f32 width, f32 height, f32 *sx, f32 *sy) {
    if (!font) {
        font = system_qfont;
    }
    if (!font) {
        return;
    }
    u16 glyph = NuQFntEncodeUnicodeChar(font, 'M');
    if (glyph != 0xffff) {
        *sx = (f32)(width * 7.0 / font->glyphs[glyph].width);
        *sy = (f32)(height * 18.0 / font->height);
    } else {
        f32 scale = (f32)(height * 18.0 / font->height);
        *sy = scale;
        *sx = scale / height;
    }
}

extern "C" {}

// FUNCTION: LEGOINDY 0x00406dd0
void PC_CONTROL_SCREEN::DrawQueuedText(f32 delta) {
    delta += delta;
    PC_CONTROL_TEXT *entry = text;
    for (i32 i = 0; i < 12; ++i, ++entry) {
        if (!entry->key) {
            continue;
        }
        f32 x = entry->x;
        f32 y = entry->y;
        u32 colour = entry->colour;
        f32 sx = entry->x_scale;
        f32 sy = entry->y_scale;
        i32 alignment = entry->alignment;
        if (!entry->refreshed) {
            entry->fade -= delta;
            if (entry->fade < 0.0f) {
                entry->key = 0;
                continue;
            }
        } else {
            entry->refreshed = 0;
            entry->fade += delta;
            if (entry->fade > 1.0f) {
                entry->fade = 1.0f;
            }
        }
        colour = ScaleAlpha(entry->fade, colour);
        if (entry->wrap_width > 0.0f) {
            NuQFntSetPointSize(font, x_scale * sx, y_scale * sy);
            f32 spacing = (f32)(NuQFntHeight(font) * 0.800000011920929);
            i32 lines = PcControlWrapText(entry->text, entry->wrap_width);
            f32 line_y = (f32)(y - lines * spacing * 0.5);
            char *line = entry->text;
            for (i32 j = 0; j < lines; ++j) {
                char *end = NuStrChr(line, '\n');
                if (end) {
                    *end = 0;
                }
                DrawText(line, x, line_y, 0.0f, alignment, sx, sy, colour, 1, 0.0f);
                if (end) {
                    *end = ' ';
                    line_y += spacing;
                    line = end + 1;
                }
            }
        } else {
            DrawText(entry->text, x, y, 0.0f, alignment, sx, sy, colour, 1, 0.0f);
        }
    }
}
