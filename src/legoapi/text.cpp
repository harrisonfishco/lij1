// legoapi/text.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "gameapi/apitext.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/gamemenuall.h"
#include "legoapi/world/area.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x00a90268
char **TTab = 0;
// GLOBAL: LEGOINDY 0x00932cb0
LANGUAGEDATA *Text_LanguageList = Text_LanguageList_Default;
// GLOBAL: LEGOINDY 0x00932cb4
i32 LANGUAGECOUNT = 6;
// GLOBAL: LEGOINDY 0x00932cb8
i32 INTROTEXT_ID = -1;
// GLOBAL: LEGOINDY 0x00932cbc
f32 INTROTEXT_SCALE = 0.79f;
// GLOBAL: LEGOINDY 0x00932cc0
f32 INTROTEXT_Y = 0.175f;
// GLOBAL: LEGOINDY 0x00a90280
static i32 Text_MaxStrings_Overall = 0;
// GLOBAL: LEGOINDY 0x00a90284
static u32 *Text_StringBits = 0;

// FUNCTION: LEGOINDY 0x005932d0
void Text_InitLanguageList(LANGUAGEDATA *language_list) {
    if (language_list != NULL) {
        Text_LanguageList = language_list;
    }
    LANGUAGECOUNT = 0;
    while (Text_LanguageList[LANGUAGECOUNT].language != -1) {
        ++LANGUAGECOUNT;
    }
}

// FUNCTION: LEGOINDY 0x005933e0
void *Text_IsFontLoaded(void) {
    return Text_AppFont;
}

// FUNCTION: LEGOINDY 0x00593470
i32 Text_GetMaxOverallStrings(void) {
    return Text_MaxStrings_Overall;
}

// FUNCTION: LEGOINDY 0x00593780
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last) {
    i32 index = 0;
    u32 *bits;
    if (entry == NULL) {
        return;
    }
    bits = Text_StringBits;
    do {
        if (entry->text_id != NULL && entry->value != -1) {
            index = entry->value;
            if (index >= first && index <= last) {
                entry->value = (i16)index;
                *entry->text_id = (i16)index;
            }
            ++index;
            ++entry;
        }
        while (entry->text_id != NULL && entry->value == -1) {
            if (index >= first && index <= last) {
                entry->value = (i16)index;
                *entry->text_id = (i16)index;
                bits[index / 32] |= 1U << (index & 31);
            } else {
                entry->value = 0;
                *entry->text_id = 0;
            }
            ++entry;
            ++index;
        }
    } while (entry->text_id != NULL);
}

// FUNCTION: LEGOINDY 0x005938e0
void Text_MakeScore(u32 score, char *text) {
    char digits[64];
    char *end = &digits[63];
    char *first = end - 1;
    *end = '\0';
    *first = (char)('0' + score % 10);
    score /= 10;
    while (score != 0) {
        *--first = (char)('0' + score % 10);
        score /= 10;
    }

    Text_InsertCommasIntoNumber(first, text, end - first);
}

// FUNCTION: LEGOINDY 0x00593c20
i32 Text_StripComments(char *text, char *dest, i32 separators) {
    i32 count = 0;
    char *end = text + NuStrLen(text);

    while (text <= end) {
        char character = *text;
        if (character == ';' || character == '#' || (character == '/' && *++text == '/')) {
            ++text;
            while ((character = *text) != '\r' && character != '\n' && character != '\0') {
                ++text;
            }
        }
        character = *text++;
        if (separators != 0 && (character == '=' || character == ',')) {
            character = ' ';
        }
        *dest++ = character;
        ++count;
    }
    *dest = '\0';
    return count;
}

// FUNCTION: LEGOINDY 0x00593cb0
void IntroText_SetTextID(i32 id) {
    if (id > 0 && TTab[id] != NULL) {
        INTROTEXT_ID = id;
    }
}

// FUNCTION: LEGOINDY 0x00593970
void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_centiseconds, char *text) {
    i32 hours;
    i32 minutes;
    i32 seconds;
    i32 centiseconds;
    if (time < 0.0f) {
        time = 0.0f;
    }
    if (show_hours != 0) {
        hours = (i32)(time / 3600.0);
        minutes = (i32)NuFmod((f32)(time / 60.0), 60.0f);
    } else {
        hours = 0;
        minutes = (i32)(time / 60.0);
    }
    if (show_hours != 0 || show_minutes != 0) {
        seconds = (i32)NuFmod(time, 60.0f);
    } else {
        seconds = (i32)time;
    }
    centiseconds = (i32)(NuFmod(time, 1.0f) * 100.0);
    if (text == NULL) {
        return;
    }
    if (show_hours != 0) {
        if (show_centiseconds != 0) {
            sprintf(text, "%i:%.2i:%.2i.%.2i", hours, minutes, seconds, centiseconds);
        } else {
            sprintf(text, "%i:%.2i:%.2i", hours, minutes, seconds);
        }
    } else if (show_minutes != 0) {
        if (show_centiseconds != 0) {
            sprintf(text, "%i:%.2i.%.2i", minutes, seconds, centiseconds);
        } else {
            sprintf(text, "%i:%.2i", minutes, seconds);
        }
    } else if (show_centiseconds != 0) {
        sprintf(text, "%i.%.2i", seconds, centiseconds);
    } else {
        sprintf(text, "%i", seconds);
    }
}

// FUNCTION: LEGOINDY 0x00593b00
void Text_ExpandAllButtonStrings(char *input, char *output) {
    char token[256];
    char expanded[64];

    *output = '\0';
    while (*input != '\0') {
        i32 token_length;
        if (*input == '[') {
            token[0] = *input;
            token_length = 1;
            while (input[token_length] != '\0' && input[token_length] != ']') {
                token[token_length] = input[token_length];
                ++token_length;
            }
            if (input[token_length] != '\0') {
                token[token_length++] = ']';
                token[token_length] = '\0';
                token_length = NuStrLen(token);
                if (token_length > 0 && Text_ExpandButtonString(token, expanded) != 0) {
                    char *character = expanded;
                    while (*character != '\0') {
                        *output = *character;
                        output[1] = '\0';
                        ++character;
                        ++output;
                    }
                    NuStrCat(output, expanded);
                    input += token_length;
                    continue;
                }
            }
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        } else {
            *output = *input;
            output[1] = '\0';
            ++output;
            ++input;
        }
    }
    *output = '\0';
}

// FUNCTION: LEGOINDY 0x00593cd0
void IntroText_Draw(f32 alpha) {
    u16 encoded[128];
    u32 colour;
    if (INTROTEXT_ID == -1) {
        return;
    }
    SetQFont2D();
    NuQFntSetSpaceWidth(QFont2D, 8.0f);
    Text3DStringEncode(TTab[INTROTEXT_ID], encoded);
    NuQFntSetJustifiedTolerances(1.0f, 1.0f);
    colour = ((u32)((f64)alpha * 128.0) << 24) | 0x7f5f00;
    NuQFntPrintJustifiedW(QFont2D, encoded, -0.85f, INTROTEXT_Y, 1.0f, INTROTEXT_SCALE, INTROTEXT_SCALE, 1.7f, 1.0f, colour, NULL);
}

// GLOBAL: LEGOINDY 0x00a902f0
static TEXTCRAWL *TextCrawlCurrent = 0;
// GLOBAL: LEGOINDY 0x00a902f4
u16 TextCrawlRotateY = 0;
// GLOBAL: LEGOINDY 0x00a902f8
u16 TextCrawlRotateZ = 0;
// GLOBAL: LEGOINDY 0x00a90220
static NUMTX TextCrawlMatrix = {0};
// GLOBAL: LEGOINDY 0x00a90260
void *Text_AppFont = 0;
// GLOBAL: LEGOINDY 0x00932cd4
static NUVEC TextCrawlOffset = {0.0f, -1.0f, 10.0f};
// GLOBAL: LEGOINDY 0x00932ce8
u16 TextCrawlRotateX = 13107;

// FUNCTION: LEGOINDY 0x00593de0
void TextCrawl_Init(TEXTCRAWL *crawl, i32 id, i32 reset) {
    if (crawl == NULL || QFont3DZ == NULL) {
        return;
    }
    TextCrawlCurrent = crawl;
    crawl->area = (i8)(id >= 0 && id < AREACOUNT ? id : -1);
    NuMtxSetRotationX(&TextCrawlMatrix, TextCrawlRotateX);
    NuMtxRotateY(&TextCrawlMatrix, TextCrawlRotateY);
    NuMtxRotateZ(&TextCrawlMatrix, TextCrawlRotateZ);
    NuMtxTranslate(&TextCrawlMatrix, &TextCrawlOffset);
    if (reset != 0) {
        TextCrawlTime = 0.0f;
    }
}

// GLOBAL: LEGOINDY 0x0096f8a4
f32 MenuTextScale = 0.5f;
// GLOBAL: LEGOINDY 0x0096f8ac
f32 MENUDY = -0.10664f;

// FUNCTION: LEGOINDY 0x00594740
extern "C" void MenuDrawViewTextStrings(MENU *menu) {
    char text[2048];
    i32 i;
    menu->item_scale = 2.0f;
    menu->centre_offset = MENUDY * 2.0f;
    menu->draw_x = -0.75f;
    menu->draw_y = (f32)-menu->selected_row * menu->centre_offset;
    for (i = 0; i < Text_MaxStrings_Overall; ++i) {
        f32 y;
        i32 red;
        i32 green;
        i32 blue;
        dme_sx = 0.6f;
        dme_sy = menu->item_scale;
        dme_align = 0;
        GameDrawMenuEntry(menu, " ");
        y = menu->draw_y - menu->centre_offset;
        if (MenuStopDraw != 0) {
            continue;
        }
        if (!(y >= -1.25f && y < 1.25f)) {
            continue;
        }
        if ((Text_StringBits[i / 32] & (1U << (i & 31))) != 0) {
            if (i == menu->selected_item) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                    green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
        } else {
            if (i == menu->selected_item) {
                if (menu_flash != 0) {
                    red = green = blue = 255;
                } else {
                    red = 255;
                    green = 191;
                    blue = 0;
                }
            } else {
                red = 255;
                green = blue = 0;
            }
        }
        dme_r = (u8)red;
        dme_g = (u8)green;
        dme_b = (u8)blue;
        dme_rgb = 1;
        sprintf(text, "%i", i);
        SmartTextEx(text, -0.76f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 8, red, green, blue, 0.09000003f, 1, NULL, 0,
                    MenuA);
        if (TTab[i] != NULL) {
            dme_rgb = 1;
            Text_ExpandAllButtonStrings(TTab[i], text);
            SmartTextEx(text, -0.74f, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 2, red, green, blue, 1.59f, 2, NULL, 0, MenuA);
        }
    }
}
