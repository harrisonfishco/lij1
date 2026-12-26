// legoapi/menus.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "legoapi/world/levels/levels.h"
#include <stdio.h>

#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" { // GLOBAL: LEGOINDY 0x00acc8a4
    i32 PauseMenus_Align = 0;
    // GLOBAL: LEGOINDY 0x00acc8a8
    f32 PauseMenus_X = 0;
}

// FUNCTION: LEGOINDY 0x005efbb0
extern "C" void GameDrawMenuEntry(MENU *menu, char *text) {
    if (Paused != 0) {
        dme_align = PauseMenus_Align;
        menu->draw_x = PauseMenus_X;
    }
    DrawMenuEntryEx(menu, text, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x0096f864
i32 GameMenuLevel = -1;

// FUNCTION: LEGOINDY 0x005efbf0
i32 GetMenuID(void) {
    i16 menu = GameMenu[GameMenuLevel].menu;
    return menu == -1 ? -1 : MenuInfo[menu].id;
}

// FUNCTION: LEGOINDY 0x005efc20
i32 GetParentMenuID(void) {
    i32 level = GameMenuLevel;
    if (level <= 1) {
        return -1;
    }
    --level;
    if (GameMenu[level].menu == -1) {
        return -1;
    }
    return MenuInfo[GameMenu[level].menu].id;
}
