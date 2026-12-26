// legoapi/gamemessages.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <stdio.h>
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/menus/core/gamemessages.h"

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x005b51d0
GAME_MESSAGE *AddGameMessage(char *text, NUVEC *position, f32 scale, NUVEC *target_position, f32 target_scale, u8 red, u8 green, u8 blue,
                             u32 flags, f32 duration) {
    ADD_GAME_MESSAGE message = AddGameMsg_Default;
    message.text = text;
    message.position = position;
    message.scale = scale;
    message.target_position = target_position;
    message.target_scale = target_scale;
    message.red = red;
    message.green = green;
    message.blue = blue;
    message.flags = flags;
    message.duration = duration;
    return AddGameMsg(&message);
}

// FUNCTION: LEGOINDY 0x005b5d50
void AddFancyMessage(char *text, float x, float y, float scale, float duration, i32 message_id, i32 colour_type) {
    u8 red;
    u8 green;
    u8 blue;
    red = 0xff;
    if (colour_type != 0) {
        blue = 0xff;
        green = 0xff;
    } else {
        green = 0xbf;
        blue = 0;
    }
    AddFancyMessageRGB(text, x, y, scale, duration, message_id, red, green, blue);
}
