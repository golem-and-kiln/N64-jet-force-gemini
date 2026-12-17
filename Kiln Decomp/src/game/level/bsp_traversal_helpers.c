/* Companion activation and player projectile/debris spawn helpers. */

#include "game_api.h"
#include "subsystems/wave3a_cam_lvl_b05.h"

void level_helper_29(OpaquePtr owner_raw, s16 *player_raw, s32 unused_mode) {
    OpaquePtr player_opaque = player_raw;
    JfgCharRigState *player = player_opaque;
    JfgSpawnObj *companion = player->companion_obj;
    JfgCompanionSubState *comp_state;

    (void)unused_mode;

    if (companion == NULL) {
        JfgSetupTypeB6 setup = {0};
        OpaquePtr obj_raw;

        setup.type_id = JFG_OBJ_TYPE_COMPANION;
        setup.def_size = 0x2C;
        setup.owner = owner_raw;
        setup.val_16 = 0x4000;
        setup.val_1A = 0x800;
        setup.val_1C = -0x1200;
        setup.val_1E = 0x800;
        setup.val_20 = 0x2000;
        setup.val_22 = 0x2000;
        setup.val_24 = -0x2000;
        setup.val_26 = 0x190;
        setup.val_28 = gEngineDataVar_112;

        obj_raw = objSetupObject(&setup.type_id, 1);
        player->companion_obj = obj_raw;
        companion = obj_raw;
        companion->init_word_3C = 0;
    }

    comp_state = companion->state_ptr;
    comp_state->active_flag = 1;

    if (player->sound_id != JFG_SND_COMPANION_STOP_ID) {
        if (player->sound_handle != 0) {
            amSndStop();
        }
        player->sound_id = JFG_SND_COMPANION_STOP_ID;
    }
}

void level_helper_30(
    OpaquePtr owner_raw,
    s16 *player_raw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed
) {
    JfgSetupTypeF0 setup = {0};
    s32 i;

    (void)owner_raw;
    (void)player_raw;

    setup.type_id = JFG_OBJ_TYPE_BURST_DEBRIS;
    setup.def_size = 0x14;
    setup.flags = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.speed = speed;

    for (i = 0; i < 2; i++) {
        OpaquePtr obj_raw;

        setup.rot_x = (s16)(mathRnd(-0x800, 0x800) + rot_x);
        setup.rot_y = (s16)(mathRnd(-0x800, 0x800) + rot_y);
        setup.rand_val = (s16)mathRnd(2, 4);

        obj_raw = objSetupObject(&setup.type_id, 1);
        if (obj_raw != NULL) {
            JfgSpawnObj *obj = obj_raw;
            obj->init_word_3C = 0;
        }
    }
}

void level_helper_31(
    OpaquePtr owner_raw,
    s16 *player_raw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed,
    s32 extra_a,
    s32 extra_b
) {
    JfgSetupType72 setup = {0};
    OpaquePtr obj_raw;

    (void)player_raw;

    mainIncreaseWeaponShots(JFG_WEAPON_STAT_SHOT_A);

    setup.type_id = JFG_OBJ_TYPE_SHOT_A;
    setup.def_size = 0x1C;
    setup.flags = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.extra_a = (s8)extra_a;
    setup.extra_b = (s8)extra_b;
    setup.rot_x = rot_x;
    setup.rot_y = rot_y;
    setup.speed = speed;
    setup.owner = owner_raw;
    setup.setup_flag_18 = 0;

    obj_raw = objSetupObject(&setup.type_id, 1);
    amSndPlay(JFG_SND_WEAPON_FIRE, NULL);
    charSpeak(owner_raw, 2U);

    if (obj_raw != NULL) {
        JfgSpawnObj *obj = obj_raw;
        obj->init_word_3C = 0;
    }
}

void level_helper_32(
    OpaquePtr owner_raw,
    s16 *player_raw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed
) {
    JfgSetupType39 setup = {0};
    OpaquePtr obj_raw;

    (void)player_raw;

    setup.type_id = JFG_OBJ_TYPE_SHOT_B;
    setup.def_size = 0x0A;
    setup.flags = 0;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;

    obj_raw = objSetupObject(&setup.type_id, 1);
    if (obj_raw != NULL) {
        JfgSpawnObj *obj = obj_raw;
        f32 sin_rx = Sinf((u32)(s32)rot_x);
        f32 cos_rx;

        obj->vel_x = (Cosf((s32)rot_y) * -sin_rx) * speed;
        obj->vel_y = Sinf((u32)(s32)rot_y) * speed;
        cos_rx = Cosf((s32)rot_x);
        obj->vel_z = (Cosf((s32)rot_y) * -cos_rx) * speed;

        amSndPlay(JFG_SND_WEAPON_FIRE, NULL);
        charSpeak(owner_raw, 2U);
        obj->init_word_3C = 0;
        mainIncreaseWeaponShots(JFG_WEAPON_STAT_SHOT_B);
    }
}

void level_helper_33(
    OpaquePtr owner_raw,
    s16 *player_raw,
    f32 pos_x,
    f32 pos_y,
    f32 pos_z,
    s16 rot_x,
    s16 rot_y,
    f32 speed,
    s32 extra_a,
    s32 extra_b,
    u8 mode_a,
    u8 mode_b
) {
    JfgSetupType127 setup = {0};
    s32 weapon_stat_id;
    OpaquePtr obj_raw;

    if (mode_a == 0) {
        setup.type_id = JFG_OBJ_TYPE_SHOT_C0;
        weapon_stat_id = JFG_WEAPON_STAT_SHOT_C01;
    } else if (mode_a == 1) {
        setup.type_id = JFG_OBJ_TYPE_SHOT_C1;
        weapon_stat_id = JFG_WEAPON_STAT_SHOT_C01;
    } else {
        setup.type_id = JFG_OBJ_TYPE_SHOT_C2;
        weapon_stat_id = JFG_WEAPON_STAT_SHOT_C2;
    }

    setup.def_size = 0x1C;
    setup.flags = 1;
    setup.pos_x = (s16)(s32)pos_x;
    setup.pos_y = (s16)(s32)pos_y;
    setup.pos_z = (s16)(s32)pos_z;
    setup.mode_a = mode_a;
    setup.mode_b = mode_b;
    setup.rot_x = rot_x;
    setup.rot_y = rot_y;
    setup.speed = speed;
    setup.owner = owner_raw;
    setup.extra_a = (s8)extra_a;
    setup.extra_b = (s8)extra_b;

    obj_raw = objSetupObject(&setup.type_id, 1);
    if (obj_raw != NULL) {
        JfgSpawnObj *obj = obj_raw;

        obj->init_word_3C = 0;
        if (mode_a == 2) {
            OpaquePtr player_opaque = player_raw;
            JfgCharRigState *player = player_opaque;

            player->weapon_obj = obj_raw;
        }
        mainIncreaseWeaponShots(weapon_stat_id);
    }

    amSndPlay(JFG_SND_WEAPON_FIRE, NULL);
    charSpeak(owner_raw, 2U);
}
