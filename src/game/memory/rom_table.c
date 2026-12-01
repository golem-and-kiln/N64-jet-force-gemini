/* Memory slot splitting/alignment helpers, rumble pak state machine, and checksum/pack stubs. */

#include "game_api.h"
#include "subsystems/wave2_mem_ai_hud_aud_b02.h"

static void rumbleStopMotorHardware(JfgPfsState *pfs, s32 ctrl) {
    osMotorInit(gEngineStateVar_281, pfs, ctrl);
    osMotorStop(pfs);
    osMotorStop(pfs);
    osMotorStop(pfs);
}

static void rumbleSetMode(JfgRumbleChannel *ch, u8 mode) {
    ch->flags = (u8)((ch->flags & JFG_RUMBLE_LOW_NIBBLE_MASK) | (mode << JFG_RUMBLE_MODE_SHIFT));
}

static u8 rumbleGetMode(const JfgRumbleChannel *ch) {
    return (u8)(ch->flags >> JFG_RUMBLE_MODE_SHIFT);
}

s32 mmGetDelay(void) {
    return gEngineStateVar_278;
}

s16 memory_helper_7(s32 region_idx, s16 slot_idx, s32 size, s16 state, s32 rem_state, s32 tag) {
    JfgMmRegion *regions = mmGetRegions();
    s32 *region_free_bytes = mmGetRegionFreeBytes();
    JfgMmRegion *region = &regions[region_idx];
    JfgMmSlot *slots = region->slots;
    JfgMmSlot *slot = &slots[slot_idx];
    s32 orig_size;

    if (state == JFG_MM_STATE_ALLOCATED) {
        if (region_idx == 0) {
            mmSetFreeRamBytes(mmGetFreeRamBytes() - size);
        }
        region_free_bytes[region_idx] -= size;
    }

    orig_size = slot->size;
    slot->state = state;
    slot->size = size;
    slot->tag = (u32)tag;

    if (size < orig_size) {
        s16 new_slot_idx = slots[region->active_slot_count].free_slot_idx;
        JfgMmSlot *new_slot = &slots[new_slot_idx];
        s16 next_idx = slot->next_idx;

        region->active_slot_count += 1;
        new_slot->addr = slot->addr + (u32)size;
        new_slot->size = orig_size - size;
        new_slot->state = (s16)rem_state;
        new_slot->prev_idx = slot_idx;
        new_slot->next_idx = next_idx;
        slot->next_idx = new_slot_idx;
        if (next_idx != -1) {
            slots[next_idx].prev_idx = new_slot_idx;
        }
        return new_slot_idx;
    }

    return slot_idx;
}

s32 mmAlign16(s32 value) {
    s32 rem = value & 0xF;

    if (rem > 0) {
        value = (value - rem) + 0x10;
    }
    return value;
}

s32 mmAlign4(s32 value) {
    s32 rem = value & 3;

    if (rem > 0) {
        value = (value - rem) + 4;
    }
    return value;
}

void mmSlotPrint(void) {
    JfgMmRegion *regions = mmGetRegions();
    s32 region_idx;

    for (region_idx = 0; region_idx <= gEngineStateVar_274; region_idx++) {
        JfgMmSlot *slots = regions[region_idx].slots;
        s16 slot_idx = 0;

        do {
            slot_idx = slots[slot_idx].next_idx;
        } while (slot_idx != -1);
    }
}

s32 memory_helper_8(void) {
    if (gEngineDataVar_269 == 0U) {
        return 0;
    }
    return mainGetPauseMode() == 0;
}

void rumbleRumbles(u8 enabled) {
    gEngineDataVar_269 = enabled;
}

void rumbleProcessing(s32 active) {
    if ((active != 0) && (gEngineDataVar_268 == 0U)) {
        gEngineDataVar_266 = 1U;
        gEngineDataVar_268 = 1U;
        return;
    }
    gEngineDataVar_268 = 0U;
}

void rumbleStart(s32 player_idx, s32 strength, f32 duration) {
    JfgRumbleChannel *channels = rumbleGetChannels();
    JfgRumbleChannel *ch;

    if ((memory_helper_8() == 0) || (player_idx < 0) || (player_idx >= JFG_MAX_CONTROLLERS)) {
        return;
    }

    ch = &channels[joyGetController(player_idx)];
    if (rumbleGetMode(ch) != JFG_RUMBLE_MODE_COOLDOWN) {
        rumbleSetMode(ch, JFG_RUMBLE_MODE_ACTIVE);
        ch->intensity = (s16)(s32)((f32)(strength * strength) * gEngineDataVar_792);
        ch->accumulator = ch->intensity;
        ch->timer = (s16)(s32)(duration * JFG_RUMBLE_TICKS_PER_SEC);
    }
}

void rumbleStop(s32 player_idx, s32 force) {
    JfgRumbleChannel *channels = rumbleGetChannels();
    JfgRumbleChannel *ch;

    if ((player_idx < 0) || (player_idx >= JFG_MAX_CONTROLLERS)) {
        return;
    }

    ch = &channels[joyGetController(player_idx)];
    if (force == 0) {
        u8 mode = rumbleGetMode(ch);
        if ((mode == JFG_RUMBLE_MODE_IDLE) || (mode == JFG_RUMBLE_MODE_STOPPING)) {
            return;
        }
    }

    rumbleSetMode(ch, JFG_RUMBLE_MODE_STOPPING);
    ch->stop_retries = 1;
}

void rumbleAlter(s32 player_idx, s32 strength, f32 duration) {
    JfgRumbleChannel *channels = rumbleGetChannels();
    JfgRumbleChannel *ch;

    if ((memory_helper_8() == 0) || (player_idx < 0) || (player_idx >= JFG_MAX_CONTROLLERS)) {
        return;
    }

    ch = &channels[joyGetController(player_idx)];
    if (strength != 0) {
        ch->intensity = (s16)(s32)((f32)(strength * strength) * gEngineDataVar_793);
    }
    if ((rumbleGetMode(ch) != JFG_RUMBLE_MODE_COOLDOWN) && (duration != 0.0f)) {
        rumbleSetMode(ch, JFG_RUMBLE_MODE_ACTIVE);
        ch->timer = (s16)(s32)(duration * JFG_RUMBLE_TICKS_PER_SEC);
    }
}

s32 rumbleMax(s32 player_idx, s32 strength, f32 duration) {
    JfgRumbleChannel *channels = rumbleGetChannels();
    JfgRumbleChannel *ch;

    if ((memory_helper_8() != 0) && (player_idx >= 0) && (player_idx < JFG_MAX_CONTROLLERS)) {
        ch = &channels[joyGetController(player_idx)];
        if (ch->timer <= 0) {
            ch->intensity = 0;
        }
        if (strength != 0) {
            s32 scaled_strength = (s32)((f32)(strength * strength) * gEngineDataVar_794);
            if (ch->intensity < scaled_strength) {
                ch->intensity = (s16)scaled_strength;
            }
        }
        if (rumbleGetMode(ch) != JFG_RUMBLE_MODE_COOLDOWN) {
            s32 scaled_ticks = (s32)(duration * JFG_RUMBLE_TICKS_PER_SEC);
            rumbleSetMode(ch, JFG_RUMBLE_MODE_ACTIVE);
            if (ch->timer < scaled_ticks) {
                ch->timer = (s16)scaled_ticks;
            }
        }
    }

    return 0;
}

s32 rumbleKill(s32 force) {
    s32 player_idx;

    for (player_idx = JFG_MAX_CONTROLLERS - 1; player_idx >= 0; player_idx--) {
        rumbleStop(player_idx, force);
    }
    return 0;
}

void rumbleUpdate(void) {
    gEngineDataVar_266 = 1U;
}

static void rumbleProbeControllers(JfgRumbleChannel *channels, JfgPfsState *pfs_states) {
    u8 plug_mask = 0U;
    s32 ctrl;
    u32 bit = 1U;

    osPfsIsPlug(gEngineStateVar_281, &plug_mask);
    for (ctrl = 0; ctrl < JFG_MAX_CONTROLLERS; ctrl++, bit <<= 1) {
        JfgRumbleChannel *ch = &channels[ctrl];

        ch->intensity = 0;
        ch->flags &= (u8)~JFG_RUMBLE_FLAG_PRESENT;
        ch->accumulator = 0;
        ch->timer = 0;
        ch->active_ticks = 0;
        gEngineDataVar_267 &= (u8)~bit;

        if ((plug_mask & bit) != 0U) {
            if (osMotorInit(gEngineStateVar_281, &pfs_states[ctrl], ctrl) == 0) {
                ch->flags |= JFG_RUMBLE_FLAG_PRESENT;
                gEngineDataVar_267 |= (u8)bit;
            }
        }
    }
    gEngineDataVar_266 = 0U;
}

static s32 rumbleTickActiveChannel(JfgRumbleChannel *ch, JfgPfsState *pfs, s32 tick_delta) {
    s32 motor_err = 0;

    ch->timer = (s16)(ch->timer - tick_delta);
    ch->active_ticks = (s16)(ch->active_ticks + tick_delta);
    if (memory_helper_8() == 0) {
        ch->timer = 0;
    }

    if (ch->timer <= 0) {
        ch->stop_retries = 1;
        rumbleSetMode(ch, JFG_RUMBLE_MODE_STOPPING);
        return 0;
    }

    if (ch->active_ticks >= JFG_RUMBLE_MAX_ACTIVE_TICKS) {
        ch->active_ticks = JFG_RUMBLE_MAX_ACTIVE_TICKS;
        rumbleSetMode(ch, JFG_RUMBLE_MODE_COOLDOWN);
        ch->stop_retries = 1;
        return 0;
    }

    {
        f32 intensity_f = (f32)ch->intensity;

        if (intensity_f > JFG_RUMBLE_FORCE_START_THRESH) {
            if ((ch->flags & JFG_RUMBLE_FLAG_ACTIVE) == 0U) {
                motor_err = osMotorStart(pfs);
                ch->flags |= JFG_RUMBLE_FLAG_ACTIVE;
            }
        } else if (intensity_f < gEngineDataVar_795) {
            if ((ch->flags & JFG_RUMBLE_FLAG_ACTIVE) != 0U) {
                motor_err = osMotorStop(pfs);
                ch->flags &= (u8)~JFG_RUMBLE_FLAG_ACTIVE;
            }
        } else if (ch->accumulator >= JFG_RUMBLE_PWM_THRESHOLD) {
            if ((ch->flags & JFG_RUMBLE_FLAG_ACTIVE) == 0U) {
                motor_err = osMotorStart(pfs);
                ch->flags |= JFG_RUMBLE_FLAG_ACTIVE;
            }
            ch->accumulator = (s16)(ch->accumulator - JFG_RUMBLE_PWM_THRESHOLD);
        } else {
            if ((ch->flags & JFG_RUMBLE_FLAG_ACTIVE) != 0U) {
                motor_err = osMotorStop(pfs);
                ch->flags &= (u8)~JFG_RUMBLE_FLAG_ACTIVE;
            }
            ch->accumulator = (s16)(ch->accumulator + ch->intensity + JFG_RUMBLE_PWM_STEP);
        }
    }

    return motor_err;
}

void rumbleTick(s32 tick_delta) {
    JfgRumbleChannel *channels = rumbleGetChannels();
    JfgPfsState *pfs_states = packGetPfsStates();
    s32 ctrl;
    u32 bit = 1U;

    if (gEngineDataVar_268 == 0U) {
        return;
    }

    if (gEngineDataVar_266 != 0U) {
        rumbleProbeControllers(channels, pfs_states);
    }

    for (ctrl = 0; ctrl < JFG_MAX_CONTROLLERS; ctrl++, bit <<= 1) {
        JfgRumbleChannel *ch = &channels[ctrl];
        JfgPfsState *pfs = &pfs_states[ctrl];
        s32 motor_err = 0;

        if ((ch->flags & JFG_RUMBLE_FLAG_PRESENT) == 0U) {
            continue;
        }

        switch (rumbleGetMode(ch)) {
            case JFG_RUMBLE_MODE_ACTIVE:
                motor_err = rumbleTickActiveChannel(ch, pfs, tick_delta);
                break;

            case JFG_RUMBLE_MODE_COOLDOWN:
                if (ch->stop_retries != 0) {
                    rumbleStopMotorHardware(pfs, ctrl);
                    ch->timer = 0;
                    ch->flags &= (u8)~JFG_RUMBLE_FLAG_ACTIVE;
                    ch->stop_retries = (s8)(ch->stop_retries - 1);
                }
                ch->active_ticks = (s16)(ch->active_ticks - tick_delta);
                if (ch->active_ticks <= 0) {
                    ch->active_ticks = 0;
                    ch->flags &= JFG_RUMBLE_LOW_NIBBLE_MASK;
                }
                break;

            case JFG_RUMBLE_MODE_STOPPING:
                rumbleStopMotorHardware(pfs, ctrl);
                ch->stop_retries = (s8)(ch->stop_retries - 1);
                ch->flags &= (u8)~JFG_RUMBLE_FLAG_ACTIVE;
                ch->timer = 0;
                ch->active_ticks = 0;
                if (ch->stop_retries == 0) {
                    ch->flags &= JFG_RUMBLE_LOW_NIBBLE_MASK;
                }
                break;

            default:
                break;
        }

        if (motor_err != 0) {
            ch->flags &= (u8)~JFG_RUMBLE_FLAG_PRESENT;
            gEngineDataVar_267 &= (u8)~bit;
        }
    }
}

void rumbleGetRumble(s32 preset_idx, s32 *out_strength, f32 *out_duration) {
    JfgRumblePreset *presets = rumbleGetPresets();

    *out_strength = 0;
    *out_duration = 0.0f;
    if ((preset_idx >= 0) && (preset_idx < JFG_RUMBLE_PRESET_COUNT)) {
        *out_strength = presets[preset_idx].strength;
        *out_duration = presets[preset_idx].duration;
    }
}

s32 memory_helper_9(BytePtr data, s32 len) {
    s32 sum = 7;
    s32 idx;

    for (idx = 0; idx < len; idx++) {
        sum += data[idx];
    }
    return sum;
}

s32 packLoadCharacter(s32 char_id, s32 slot, s32 unused_c, s32 unused_d) {
    (void)char_id;
    (void)slot;
    (void)unused_c;
    (void)unused_d;
    return 1;
}
