/* Jet Force Gemini on-screen keyboard screen cleanup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b13.h"

void frontKeyboardCleanup(void) {
    freeFrontEndList(jfgMod042InitList());
    gMod042_frontkeyboardgettiltlist_data_3 = 0;
}
