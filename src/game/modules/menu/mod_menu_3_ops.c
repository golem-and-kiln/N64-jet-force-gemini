/* Weapon targeting reticle, instrument initialization, and off-angle target arrow indicator. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6b_mods_menu_b04.h"

static void frontUpdateChargeBarColors(JfgHudLine *lines, s32 bar_count, s32 set_lock_bit) {
    s32 i;

    for (i = bar_count - 1; i >= 0; i--) {
        if (set_lock_bit != 0) {
            lines[i].color = (u8)(lines[i].color | JFG_HUD_TARGET_COLOR_LOCK_BIT);
        } else {
            lines[i].color = (u8)(lines[i].color & (u8)~JFG_HUD_TARGET_COLOR_LOCK_BIT);
        }
    }
}

void frontDrawTarget(
    OpaquePtr player_state_raw,
    s16 center_x,
    s16 center_y,
    s16 *mtx_rot_raw,
    f32 lock_value
) {
    JfgHudPlayerState *player_state = player_state_raw;
    JfgHudCharState *char_state = mainGetGameCharacter(
        (s32)player_state->player_id,
        (s32)player_state->char_slot
    );
    u8 weapon_id = char_state->active_weapon;
    JfgTargetWeaponConfig *weapon_cfg = &jfgHudTargetWeaponConfigs()[weapon_id];
    JfgHudLine *lines = jfgHudTargetWeaponLines(weapon_cfg);
    s32 max_charge = controlGetMaxCharge(char_state, weapon_id);
    u8 player_idx = (u8)player_state->player_id;
    u16 line_count = weapon_cfg->line_count;
    s32 is_locked = (s32)(player_state->flags_540 & 1U);
    f32 charge_ratio = 0.0f;
    u8 num_buf[16];
    s32 i;

    switch ((JfgTargetWeaponId)weapon_id) {
    case JFG_HUD_WEAPON_5: {
        s16 print_x = (s16)(center_x + 0x14);
        fxInttostr(num_buf, (s32)(lock_value * gMod013_frontinittarget_data_16), 1);
        fxTinyPrint(print_x, (s16)(center_y - 0x10), num_buf);
        fxInttostr(num_buf, (s32)((f32)player_state->range_1d0 * gMod013_frontinittarget_data_17), 1);
        fxTinyPrint(print_x, (s16)(center_y - 8), num_buf);
        break;
    }
    case JFG_HUD_WEAPON_1: {
        s16 print_x = (s16)(center_x + 0x1B);
        if (is_locked != 0) {
            fxTinyPrint(print_x, (s16)(center_y - 0x0F), jfgHudTargetLockedStrLine1());
            fxTinyPrint(print_x, (s16)(center_y - 8), jfgHudTargetLockedStrLine2());
        } else {
            fxInttostr(num_buf, (s32)(lock_value * gMod013_frontinittarget_data_18), 1);
            fxTinyPrint(print_x, (s16)(center_y - 0x0F), num_buf);
            fxInttostr(num_buf, (s32)((f32)player_state->range_1d0 * gMod013_frontinittarget_data_19), 1);
            fxTinyPrint(print_x, (s16)(center_y - 8), num_buf);
        }
        break;
    }
    case JFG_HUD_WEAPON_3:
        charge_ratio = (f32)(player_state->charge_53e - 0x20) / ((f32)max_charge - 32.0f);
        frontUpdateChargeBarColors(jfgHudTargetChargeLinesWpn3(), (s32)(5.0f * charge_ratio), 1);
        break;
    case JFG_HUD_WEAPON_6:
        charge_ratio = (f32)player_state->charge_53e / (f32)max_charge;
        frontUpdateChargeBarColors(jfgHudTargetChargeLinesWpn6(), (s32)(5.0f - (5.0f * charge_ratio)), 0);
        break;
    case JFG_HUD_WEAPON_4:
        charge_ratio = (f32)player_state->charge_53e / (f32)max_charge;
        frontUpdateChargeBarColors(jfgHudTargetChargeLinesWpn4(), (s32)(5.0f - (5.0f * charge_ratio)), 0);
        break;
    case JFG_HUD_WEAPON_11: {
        f32 power_pct = (f32)((s32)(player_state->charge_53e - 0x20) >> 4) * 100.0f;
        fxInttostr(num_buf, (s32)power_pct, 1);
        fxTinyPrint((s16)(center_x + 0x14), (s16)(center_y - 0x10), num_buf);
        break;
    }
    case JFG_HUD_WEAPON_7: {
        f32 zoom_pct = ((player_state->zoom_factor - 1.0f) * 225.0f) + 100.0f;
        fxInttostr(num_buf, (s32)zoom_pct, 1);
        fxTinyPrint(0x20, (s16)(center_y - 8), num_buf);
        break;
    }
    default:
        break;
    }

    for (i = 0; i < (s32)line_count; i++) {
        const JfgHudLine *line = &lines[i];
        u8 line_flags = line->flags;
        s32 skip_unlocked = ((line_flags & JFG_HUD_TARGET_FLAG_REQ_LOCK) != 0U) && (is_locked == 0);
        s32 skip_locked = ((line_flags & JFG_HUD_TARGET_FLAG_HIDE_LOCK) != 0U) && (is_locked != 0);

        if (!skip_unlocked && !skip_locked) {
            u8 color = line->color;
            JfgTargetSymmetryMode sym_mode = (JfgTargetSymmetryMode)(line_flags >> 3);

            if (((line_flags & JFG_HUD_TARGET_FLAG_ALT_ALPHA) != 0U) && (is_locked != 0)) {
                color = (u8)(color + JFG_HUD_TARGET_ALPHA_LOCK_ADD);
            }

            if (sym_mode == JFG_TARGET_SYM_SCREEN_X) {
                if (multiPlayerGame == 0U) {
                    fxDrawLineInWindow(
                        line->x0,
                        (s16)(line->y0 + center_y),
                        line->x1,
                        (s16)(line->y1 + center_y),
                        color,
                        (s32)player_idx
                    );
                    fxDrawLineInWindow(
                        (s16)(JFG_HUD_SCREEN_WIDTH - line->x1),
                        (s16)(line->y0 + center_y),
                        (s16)(JFG_HUD_SCREEN_WIDTH - line->x0),
                        (s16)(line->y1 + center_y),
                        color,
                        (s32)player_idx
                    );
                }
            } else if (sym_mode == JFG_TARGET_SYM_SCREEN_Y) {
                if (multiPlayerGame == 0U) {
                    fxDrawLineInWindow(
                        (s16)(line->x0 + center_x),
                        line->y0,
                        (s16)(line->x1 + center_x),
                        line->y1,
                        color,
                        (s32)player_idx
                    );
                    fxDrawLineInWindow(
                        (s16)(line->x0 + center_x),
                        (s16)(JFG_HUD_SCREEN_HEIGHT - line->y1),
                        (s16)(line->x1 + center_x),
                        (s16)(JFG_HUD_SCREEN_HEIGHT - line->y0),
                        color,
                        (s32)player_idx
                    );
                }
            } else {
                fxDrawLineInWindow(
                    (s16)(center_x + line->x0),
                    (s16)(center_y + line->y0),
                    (s16)(center_x + line->x1),
                    (s16)(center_y + line->y1),
                    color,
                    (s32)player_idx
                );

                switch (sym_mode) {
                case JFG_TARGET_SYM_MIRROR_X:
                    fxDrawLineInWindow(
                        (s16)(center_x - line->x0),
                        (s16)(center_y + line->y0),
                        (s16)(center_x - line->x1),
                        (s16)(center_y + line->y1),
                        (u8)(color | JFG_HUD_TARGET_MIRROR_COLOR),
                        (s32)player_idx
                    );
                    break;
                case JFG_TARGET_SYM_MIRROR_Y:
                    fxDrawLineInWindow(
                        (s16)(center_x + line->x0),
                        (s16)(center_y - line->y0),
                        (s16)(center_x + line->x1),
                        (s16)(center_y - line->y1),
                        color,
                        (s32)player_idx
                    );
                    break;
                case JFG_TARGET_SYM_MIRROR_XY:
                    fxDrawLineInWindow(
                        (s16)(center_x - line->x0),
                        (s16)(center_y - line->y0),
                        (s16)(center_x - line->x1),
                        (s16)(center_y - line->y1),
                        (u8)(color | JFG_HUD_TARGET_MIRROR_COLOR),
                        (s32)player_idx
                    );
                    break;
                case JFG_TARGET_SYM_QUAD_ROTATE: {
                    u8 mirror_color = (u8)(color | JFG_HUD_TARGET_MIRROR_COLOR);
                    fxDrawLineInWindow(
                        (s16)(center_x - line->x0),
                        (s16)(center_y - line->y0),
                        (s16)(center_x - line->x1),
                        (s16)(center_y - line->y1),
                        mirror_color,
                        (s32)player_idx
                    );
                    fxDrawLineInWindow(
                        (s16)(center_x - line->y0),
                        (s16)(center_y + line->x0),
                        (s16)(center_x - line->y1),
                        (s16)(center_y + line->x1),
                        mirror_color,
                        (s32)player_idx
                    );
                    fxDrawLineInWindow(
                        (s16)(center_x + line->y0),
                        (s16)(center_y - line->x0),
                        (s16)(center_x + line->y1),
                        (s16)(center_y - line->x1),
                        color,
                        (s32)player_idx
                    );
                    break;
                }
                default:
                    break;
                }
            }
        }
    }

    switch ((JfgTargetWeaponId)weapon_id) {
    case JFG_HUD_WEAPON_3:
        frontUpdateChargeBarColors(jfgHudTargetChargeLinesWpn3(), (s32)(5.0f * charge_ratio), 0);
        break;
    case JFG_HUD_WEAPON_6:
        frontUpdateChargeBarColors(jfgHudTargetChargeLinesWpn6(), (s32)(5.0f - (5.0f * charge_ratio)), 1);
        break;
    case JFG_HUD_WEAPON_4:
        frontUpdateChargeBarColors(jfgHudTargetChargeLinesWpn4(), (s32)(5.0f - (5.0f * charge_ratio)), 1);
        break;
    default:
        break;
    }

    if (weapon_cfg->model_mode == JFG_TARGET_MODEL_ROTATE_Z) {
        mtx_rot_raw[2] = (s16)(mtx_rot_raw[2] + JFG_HUD_TARGET_ROT_Z_STEP);
    }

    if (weapon_cfg->model_mode != JFG_TARGET_MODEL_NONE) {
        u32 vtx_addr = jfgHudAddrWord(&gMod013_frontinittarget_data_1);
        u32 prim_color = (is_locked == 0) ? weapon_cfg->prim_color_normal : weapon_cfg->prim_color_locked;
        u32 vtx_cmd = JFG_HUD_DL_VTX_TARGET_RETICLE | ((((vtx_addr & 6U) | 0x60U) & 0xFFU) << 16);

        jfgHudCamPushModelMtx(mtx_rot_raw, 1.0f, 0.0f);
        jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, prim_color);
        jfgHudEmitGfxCmd(vtx_cmd, vtx_addr);
        jfgHudEmitGfxCmd(JFG_HUD_DL_TRI2_RETICLE, jfgHudAddrWord(&gMod013_frontinittarget_data_2));
        camPopModelMtx(jfgHudGlobalGfxCursor());
    }

    if (weapon_cfg->model_mode == JFG_TARGET_MODEL_ROTATE_Z) {
        mtx_rot_raw[2] = (s16)(mtx_rot_raw[2] - JFG_HUD_TARGET_ROT_Z_STEP);
    }
}

void frontInitInstruments(void) {
    frontInitTarget();
    rcpSetBorderColour(0, 0, 0);
    loadFrontEndList(jfgHudFrontEndListLoad());
    setupFrontEndList(jfgHudFrontEndListSetup());
    frontdisplayregion_step_3();
    instInitHealthMeter();
    instInitMsgQueues();
    *jfgHudBearBarTimerPtr() = 0;
    gMod014_frontdisplayregion_bss_3 = 0;
    *jfgHudFadeAlphaPtr() = 0;
}

void frontdisplayregion_step_1(s16 *heading_ptr, OpaquePtr player_state_raw, s32 delta_ticks) {
    JfgHudPlayerState *player_state = player_state_raw;
    s32 blink_timer = gMod014_frontdisplayregion_data_23 + delta_ticks;
    s16 yaw_diff;
    u32 vtx_addr;
    u32 vtx_cmd;

    gMod014_frontdisplayregion_data_23 = blink_timer;
    if (((player_state->aim_flash_541 & 0x0FU) == 0U) || ((blink_timer & 0x10) == 0)) {
        return;
    }

    yaw_diff = (s16)(*heading_ptr - player_state->aim_yaw_1ca);
    if ((yaw_diff >= -0xA00) && (yaw_diff <= 0xA00)) {
        return;
    }

    texDPInit(jfgHudGlobalGfxCursor());
    texDPTextureX(jfgHudGlobalGfxCursor(), NULL, 7, 0);
    jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETENVCOLOR, 0xFFFFFF00U);
    jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, 0xFFFFFF80U);

    if (yaw_diff < -0x800) {
        vtx_addr = jfgHudAddrWord(&gMod014_frontdisplayregion_data_21);
    } else {
        vtx_addr = jfgHudAddrWord(&gMod014_frontdisplayregion_data_22);
    }
    vtx_cmd = JFG_HUD_DL_VTX_ARROW_IND | ((((vtx_addr & 6U) | 0x18U) & 0xFFU) << 16);
    jfgHudEmitGfxCmd(vtx_cmd, vtx_addr);
    jfgHudEmitGfxCmd(JFG_HUD_DL_TRI_ARROW_IND, jfgHudAddrWord(&gMod014_frontdisplayregion_data_20));
    jfgHudEmitGfxCmd(JFG_HUD_DL_OP_RDPPIPESYNC, 0U);
    jfgHudEmitGfxCmd(JFG_HUD_DL_OP_SETPRIMCOLOR, 0xFFFFFFFFU);
}
