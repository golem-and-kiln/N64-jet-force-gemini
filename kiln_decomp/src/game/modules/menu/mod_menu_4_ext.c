/* Weapon selection screen initialization, cleanup, D-pad slot freeing, and weapon cycling helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b05.h"

void weaponScreenFreeDpad(void) {
    s16 *dpad_slots = jfgWeaponDpadSlots();
    s32 i;

    for (i = 0; i < JFG_WEAPON_DPAD_SLOTS; i++) {
        s16 item_id = dpad_slots[i];

        if (item_id != -1) {
            s32 j;

            freeFrontEndItem(item_id);
            for (j = i + 1; j < JFG_WEAPON_DPAD_SLOTS; j++) {
                if (dpad_slots[j] == item_id) {
                    dpad_slots[j] = -1;
                }
            }
        }
    }
}

void weaponScreenInit(void) {
    JfgHudPlayerObj *player = jfgHudGetPlayerNo(0);
    Wave6bModsMenuJfgHudPlayerState *player_state = player->state;
    const f32 *weapon_scales = jfgWeaponScaleTable();
    Wave6bModsMenuJfgHudObjSlot *slots = jfgHudObjSlots();
    s16 *dpad_slots = jfgWeaponDpadSlots();
    JfgHudSaveChar *save_char;
    s8 character_id;
    s32 i;

    loadFrontEndList(jfgHudDataAsS16Ptr(&gMod018_frontmenupodiumgettiltli_data_5));
    setupFrontEndList(jfgHudDataAsS16Ptr(&gMod018_frontmenupodiumgettiltli_data_6));

    character_id = frontmenupodiumgettiltlist_step_6(jfgHudPlayerStateAsBytes(player_state));
    save_char = jfgHudSaveCharFromOpaque(
        mainGetGameCharacter((s32)player_state->player_idx, (s32)character_id)
    );
    frontmenupodiumgettiltlist_step_2(save_char->selected_weapon);

    jfgWeaponSetFadeZero();
    gMod018_frontmenupodiumgettiltli_bss_47 = weapon_scales[save_char->selected_weapon];
    jfgWeaponSetTimer(JFG_WEAPON_INIT_TIMER);
    gMod018_frontmenupodiumgettiltli_bss_4 = 0;

    if ((frontGetScreenMode() & JFG_WEAPON_SCREEN_PAL_BIT) != 0) {
        slots[JFG_WEAPON_SLOT_MODEL_IDX].pos.x *= gMod018_frontmenupodiumgettiltli_data_53;
    }

    gMod018_frontmenupodiumgettiltli_bss_38 = JFG_HUD_ALPHA_MAX;
    gMod018_frontmenupodiumgettiltli_bss_39 = 0;
    gMod018_frontmenupodiumgettiltli_bss_40 = 0;

    for (i = 0; i < JFG_WEAPON_DPAD_SLOTS; i++) {
        dpad_slots[i] = -1;
    }

    gMod018_frontmenupodiumgettiltli_bss_41 = 0;
}

void weaponScreenCleanup(void) {
    JfgHudPlayerObj *player;

    weaponScreenFreeDpad();
    player = jfgHudGetPlayerNo(0);
    if (player != NULL) {
        player->state->weapon_585 = gMod018_frontmenupodiumgettiltli_data_8;
    }

    freeFrontEndList(jfgHudDataAsS16Ptr(&gMod018_frontmenupodiumgettiltli_data_5));
    frontmenupodiumgettiltlist_step_3();
}

void frontmenupodiumgettiltlist_step_2(u8 weapon_id) {
    u8 item_id = (u8)(weapon_id + JFG_WEAPON_FRONTEND_ITEM_BASE);

    jfgWeaponSetCurrentItemId(item_id);
    gMod018_frontmenupodiumgettiltli_data_8 = weapon_id;
    loadFrontEndItem((s32)item_id);
    gMainExtData_254 = (s16)item_id;
    viFrameRateReset();
}

void frontmenupodiumgettiltlist_step_3(void) {
    u8 item_id = jfgWeaponGetCurrentItemId();

    if (item_id != 0U) {
        freeFrontEndItem((s16)item_id);
        jfgWeaponSetCurrentItemId(0U);
    }
}

void frontmenupodiumgettiltlist_step_4(OpaquePtr save_char_raw) {
    const JfgHudSaveChar *save_char = save_char_raw;
    const u16 *weapon_masks = jfgWeaponMaskTable();
    u8 start_weapon = gMod018_frontmenupodiumgettiltli_data_8;
    u8 next_weapon = start_weapon;

    do {
        next_weapon++;
        if ((s32)next_weapon >= JFG_WEAPON_MAX_SLOTS) {
            next_weapon = 0U;
        }
    } while ((weapon_masks[next_weapon] & save_char->weapon_flags_0A) == 0U);

    if (next_weapon != start_weapon) {
        frontmenupodiumgettiltlist_step_3();
        frontmenupodiumgettiltlist_step_2(next_weapon);
    }
}
