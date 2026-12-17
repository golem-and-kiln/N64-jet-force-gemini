/* Pause screen fullscreen clear quad, collectable pickup logic, and audio line auto-init. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b35.h"

void pauseClearScreen(void) {
    camStandardOrtho(jfgPauseClearGfxSlot(), jfgPauseClearMtxSlot());
    texDPInit(jfgPauseClearGfxSlot());
    texDPTextureX(jfgPauseClearGfxSlot(), NULL, 0, 0);

    jfgPauseClearEmitGfx(JFG_PAUSE_CLEAR_DL_SETPRIMCOLOR, JFG_PAUSE_CLEAR_PRIM_WHITE);
    jfgPauseClearEmitGfx(JFG_PAUSE_CLEAR_DL_SETENVCOLOR, JFG_PAUSE_CLEAR_ENV_ALPHA);
    jfgPauseClearEmitGfx(
        jfgPauseClearVtxCmdWord(&gMod038_pauseclearscreen_data_1),
        jfgPauseClearDataAddr(&gMod038_pauseclearscreen_data_1)
    );
    jfgPauseClearEmitGfx(
        JFG_PAUSE_CLEAR_DL_TRI,
        jfgPauseClearDataAddr(&gMod038_pauseclearscreen_data_2)
    );
}

void collectableInit(OpaquePtr obj_raw, s32 unused_arg) {
    JfgCollectableObj *obj = jfgCollectableObjFromOpaque(obj_raw);

    (void)unused_arg;
    obj->collected = 0;
    obj->check_initial_owned = 1;
}

static s32 collectableIsOwnedByType(
    u8 check_type,
    u8 item_id,
    const JfgCollectablePlayerState *player_state
) {
    switch ((JfgCollectableCheckType)check_type) {
    case JFG_COLLECT_TYPE_GAME_FLAG:
        return mainGetGameFlag((s32)item_id);
    case JFG_COLLECT_TYPE_PLAYER_ITEM:
        return jfgCollectablePlayerHas((s32)player_state->player_idx, (s32)player_state->char_id, (s32)item_id);
    case JFG_COLLECT_TYPE_PLAYER_WEAPON:
        return jfgCollectablePlayerHasWeapon((s32)player_state->player_idx, (s32)player_state->char_id, (s32)item_id);
    case JFG_COLLECT_TYPE_ANYONE_ITEM:
        return mainAnyoneHas((s32)item_id);
    default:
        return 0;
    }
}

void collectableControl(s16 *obj_raw, s32 dt) {
    JfgCollectableObj *obj = jfgCollectableObjFromS16(obj_raw);
    JfgCollectableObj *player;
    JfgCollectablePlayerState *player_state;
    const JfgCollectableDef *def;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_xz_sq;

    if (obj->collected != 0) {
        return;
    }

    player = jfgCollectableObjFromWord(objGetPlayerNo(0));
    if (player == NULL) {
        objFreeObject(obj);
        return;
    }

    player_state = player->state;
    def = jfgCollectableTable();
    while ((def->model_id != -1) && (def->model_id != obj->model_id)) {
        def++;
    }

    if (obj->check_initial_owned != 0) {
        s32 owned_primary;
        s32 owned_secondary;

        owned_secondary = collectableIsOwnedByType(def->check_types[1], def->check_ids[1], player_state);
        owned_primary = collectableIsOwnedByType(def->check_types[0], def->check_ids[0], player_state);
        if ((owned_primary != 0) || (owned_secondary != 0)) {
            if (def->keep_flag != 0) {
                obj->collected = 1;
            } else {
                objFreeObject(obj);
            }
        }
        obj->check_initial_owned = 0;
    }

    obj->rot_x = (s16)(obj->rot_x + (def->rot_speed * dt));
    dx = obj->pos.x - player->pos.x;
    dy = obj->pos.y - player->pos.y;
    dz = obj->pos.z - player->pos.z;
    dist_xz_sq = (dx * dx) + (dz * dz);

    if (def->part_trigger != 0U) {
        if (dist_xz_sq < def->part_radius_sq) {
            obj->part_flag = (s32)def->part_trigger;
        } else {
            obj->part_flag = 0;
        }
        partUpdateTriggers(obj, dt);
    }

    if ((dist_xz_sq < def->collect_radius_sq) && (def->min_dy < dy) && (dy < def->max_dy)) {
        switch ((JfgCollectableCheckType)def->check_types[0]) {
        case JFG_COLLECT_TYPE_GAME_FLAG:
            mainSetGameFlag((s32)def->check_ids[0], 1);
            break;
        case JFG_COLLECT_TYPE_PLAYER_ITEM:
        case JFG_COLLECT_TYPE_ANYONE_ITEM:
            jfgCollectablePlayerCollected(
                (s32)player_state->player_idx,
                (s32)player_state->char_id,
                (s32)def->check_ids[0]
            );
            break;
        default:
            break;
        }

        if (def->msg_id != -1) {
            instQueueMsg(jfgCollectablePlayerStateAsBytes(player_state), def->msg_id);
        }

        if (def->sfx_or_ditty != -1) {
            if ((def->sfx_or_ditty & JFG_COLLECT_SFX_FLAG) != 0) {
                amSndPlay((s32)(def->sfx_or_ditty & JFG_COLLECT_SFX_MASK), NULL);
            } else {
                amDittyPlay((s32)(def->sfx_or_ditty & JFG_COLLECT_DITTY_MASK));
            }
        } else if ((def->model_id >= JFG_COLLECT_SPECIAL_MODEL_MIN) &&
                   (def->model_id < JFG_COLLECT_SPECIAL_MODEL_MAX)) {
            s32 flag_b = mainGetGameFlag(JFG_COLLECT_FLAG_GEM_B);
            s32 flag_a = mainGetGameFlag(JFG_COLLECT_FLAG_GEM_A);
            s32 flag_c = mainGetGameFlag(JFG_COLLECT_FLAG_GEM_C);

            amDittyPlay((flag_c + flag_a + flag_b + JFG_COLLECT_GEM_DITTY_BASE) & JFG_COLLECT_DITTY_MASK);
        }

        if (def->keep_flag != 0) {
            obj->collected = 1;
        } else {
            objFreeObject(obj);
        }
    }
}

void _AutoInit00044(void) {
    gMod044_amaudiolinesreset_bss_3 = 0;
    gMod044_amaudiolinesreset_bss_4 = 0;
    gMod044_amaudiolinesreset_bss_5 = 0;
    gMod044_amaudiolinesreset_bss_6 = 0;
    amAudioLinesReset();
}
