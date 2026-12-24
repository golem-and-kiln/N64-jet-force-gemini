/* Weapon pickup control tick handling respawn fade-in and player weapon/ammo grant. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave5_mods_small_b01.h"

void weaponPickupControl(OpaquePtr obj_raw, s32 delta_ticks) {
    JfgWeaponObj *obj = obj_raw;
    JfgWeaponPickupData *pickup = &obj->extra.pickup;
    OpaquePtr hit_player_raw = NULL;
    s32 hit_count;

    runlinkSetDestructTimer(gMod132_weaponpickupinit_data_1, 2, 2);
    obj->rot_x = (s16)(obj->rot_x + (delta_ticks << 7));
    hit_count = jfgHitPlayer(obj->pos, 40.0f, 0, &hit_player_raw);

    if (pickup->fade_alpha == 0) {
        pickup->timer = (s16)(pickup->timer - delta_ticks);
        if (pickup->timer <= 0) {
            pickup->timer = 0;
            if (hit_count == 0) {
                pickup->fade_alpha = (s16)delta_ticks;
            }
        }
        return;
    }

    pickup->fade_alpha = (s16)(pickup->fade_alpha + (delta_ticks * 4));
    if (pickup->fade_alpha >= (JFG_WPN_PICKUP_MAX_ALPHA + 1)) {
        pickup->fade_alpha = JFG_WPN_PICKUP_MAX_ALPHA;
    }

    if (hit_count != 0) {
        JfgWeaponObj *player_obj = hit_player_raw;
        JfgWeaponPlayerState *player_state = player_obj->state_ptr;
        JfgGameCharWeapons *char_data = mainGetGameCharacter(player_state->char_id, player_state->player_index);
        const Wave5ModsSmallJfgWeaponDef *weapon_def = controlGetWeaponDef(pickup->weapon_id);
        s16 weapon_id = pickup->weapon_id;
        u16 owned_mask = char_data->owned_weapons_mask;
        u16 weapon_bit = (u16)(1U << (weapon_id & 31));
        s32 msg_id;

        if ((owned_mask & weapon_bit) == 0U) {
            char_data->owned_weapons_mask = (u16)(owned_mask | weapon_bit);
            char_data->weapon_count = (u8)(char_data->weapon_count + 1);
            char_data->max_ammo[weapon_id] = (u16)weapon_def->default_max_ammo;
            char_data->ammo[weapon_id] = (u16)weapon_def->initial_ammo;
            char_data->weapon_flags[weapon_id] = weapon_def->default_flag;
            msg_id = weapon_id + 0x39;
        } else {
            u16 max_cap;

            char_data->ammo[weapon_id] = (u16)(char_data->ammo[weapon_id] + weapon_def->pickup_ammo);
            max_cap = char_data->max_ammo[weapon_id];
            if ((s32)max_cap < (s32)char_data->ammo[weapon_id]) {
                char_data->ammo[weapon_id] = max_cap;
            }
            msg_id = weapon_id + 0x48;
        }

        if (pickup->respawn_time != 0) {
            pickup->timer = pickup->respawn_time;
            pickup->fade_alpha = 0;
        } else {
            objFreeObject(obj);
        }

        amSndPlay(JFG_WPN_SFX_WEAPON_PICKUP, NULL);
        instQueueMsg(jfgPlayerStateAsBytes(player_state), (s16)msg_id);
    }
}
