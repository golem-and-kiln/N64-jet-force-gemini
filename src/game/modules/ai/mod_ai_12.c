/* Girl magic fog/audio fades, runtime overlay display-list reallocation, and chest camera/object setup. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave7_mods_ai_b03.h"

void girlMagicUpdateFog(s32 delta_frames) {
    f32 target_fog = gMod029_girlmagicfog_data_5;
    s32 remaining_ticks = gMod029_girlmagicfog_data_7;
    f32 current_fog = target_fog;

    if (delta_frames < remaining_ticks) {
        remaining_ticks -= delta_frames;
        gMod029_girlmagicfog_data_7 = remaining_ticks;
        current_fog += (gMod029_girlmagicfog_data_4 - target_fog) *
                       ((f32)remaining_ticks / (f32)gMod029_girlmagicfog_data_6);
    }

    jfgB03WriteFogLevel(current_fog);
}

void girlMagicFog(BytePtr r_out, BytePtr g_out, BytePtr b_out, s16 *near_out, s16 *far_out, BytePtr a_out) {
    f32 fog_level = jfgB03ReadFogLevel();
    f32 inv_fog;
    s16 near_val;
    s16 far_val;

    if (fog_level == 0.0f) {
        return;
    }

    inv_fog = 1.0f - fog_level;
    *r_out = (u8)(s32)((f32)(*r_out) * inv_fog);
    *g_out = (u8)(s32)((f32)(*g_out) * inv_fog);
    *b_out = (u8)(s32)((f32)(*b_out) * inv_fog);

    near_val = *near_out;
    *near_out = (s16)(near_val + (s32)((f32)(JFG_GIRL_FOG_TARGET_NEAR - near_val) * fog_level));

    far_val = *far_out;
    *far_out = (s16)(far_val + (s32)((f32)(JFG_GIRL_FOG_TARGET_FAR - far_val) * fog_level));

    *a_out = (u8)(s32)((f32)(s8)(*a_out) * inv_fog);
}

void girlMagicTrackFade(s32 *ch0_vol, s32 *ch1_vol, s32 *ch2_vol) {
    f32 fog_level = jfgB03ReadFogLevel();
    s32 vol0;
    s32 vol1;
    s32 vol2;

    if (fog_level == 0.0f) {
        return;
    }

    vol0 = *ch0_vol;
    *ch0_vol = vol0 + (s32)((f32)(JFG_GIRL_TRACK_FADE_TARGET - vol0) * fog_level);

    vol1 = *ch1_vol;
    *ch1_vol = vol1 + (s32)((f32)(JFG_GIRL_TRACK_FADE_TARGET - vol1) * fog_level);

    vol2 = *ch2_vol;
    *ch2_vol = vol2 + (s32)((f32)(JFG_GIRL_TRACK_FADE_TARGET - vol2) * fog_level);
}

void mainInitRlo(void) {
    OpaquePtr gfx_bases_raw = &gfxBase;
    const s32 *gfx_bases = gfx_bases_raw;

    mainPreNMI();
    jfgB03AmInit(&sc);
    runlinkFreeCode(JFG_RLO_MOD_AUDIO_INIT);
    mainPreNMI();
    amInitAudioMap();
    joyfail = joyInit();
    texInitTextures();
    mainPreNMI();
    modInitModels();
    mainPreNMI();
    objInitObjects();
    runlinkFreeCode(JFG_RLO_MOD_OBJ_INIT);
    mainPreNMI();
    explosionFlushBlasts();
    arithmeticFunction(&gMod036_maininitrlo_data_9, &arithmeticSums);
    runlinkFreeCode(JFG_RLO_MOD_ARITHMETIC);
    mainPreNMI();
    diPrintfInit();
    mainPreNMI();
    partInitLib();
    runlinkFreeCode(JFG_RLO_MOD_PART_LIB);
    mainPreNMI();
    initWeather();
    mainPreNMI();
    maininitrlo_step_1();
    mainPreNMI();
    fxInitLines();
    fxInitLevelEffects();
    mainPreNMI();
    camlightInit();
    mainPreNMI();
    fontInit();
    runlinkFreeCode(JFG_RLO_MOD_FONT_INIT);
    mainPreNMI();
    packInit();
    mainPreNMI();
    initFront();
    mainPreNMI();
    animseqInit();
    fxInit();
    mainPreNMI();
    squadsInit();
    diRcpTraceInit();
    fmvInit();
    maininitrlo_step_2();

    osCreateMesgQueue(&resetMsgQueue, &resetMsgBuffer, 1);
    osScAddClient(&sc, &resetClient, &resetMsgQueue, JFG_RLO_RESET_CLIENT_PRIO);
    resetPressed = 0;
    mainPreNMI();

    tribaltable = jfgB03S32ToOpaque(objGetTable(JFG_RLO_TRIBAL_TABLE_ID));
    frame = 0;
    gfx = (u32)gfx_bases[0];
    jfgB03EmitDisplayListEnd();
    jfgB03OsSetTime(0, 0, &gfx);
    mathSeed(JFG_RLO_DEFAULT_MATH_SEED);
}

void maininitrlo_step_1(void) {
    OpaquePtr gameplay_ptr;

    levelGetCounts();
    Time = 0U;
    gameplay_ptr = mmAlloc(JFG_RLO_GAMEPLAY_BYTES, -1);
    gameplay = jfgB03OpaqueToU32(gameplay_ptr);
    mainSetDefaultGame(gameplay_ptr);
    mainInitMultiPlayer();
    load_save_flags = JFG_RLO_RESET_LOAD_SAVE_FLAG;
}

void listReallocate(s32 alloc_mode) {
    OpaquePtr gfx_bases_raw = &gfxBase;
    s32 *gfx_bases = gfx_bases_raw;

    if (alloc_mode != currentalloc) {
        OpaquePtr gfx_counts_raw = &gMod036_maininitrlo_data_1;
        OpaquePtr vtx_counts_raw = &gMod036_maininitrlo_data_3;
        OpaquePtr mtx_counts_raw = &gMod036_maininitrlo_data_5;
        OpaquePtr pol_counts_raw = &gMod036_maininitrlo_data_7;
        const s32 *gfx_counts = gfx_counts_raw;
        const s32 *vtx_counts = vtx_counts_raw;
        const s32 *mtx_counts = mtx_counts_raw;
        const s32 *pol_counts = pol_counts_raw;
        s32 gfx_count = gfx_counts[alloc_mode];
        s32 vtx_count = vtx_counts[alloc_mode];
        s32 mtx_count = mtx_counts[alloc_mode];
        s32 pol_count = pol_counts[alloc_mode];
        s32 alloc_size = (pol_count * (s32)JFG_RLO_REALLOC_POL_BYTES) +
                         (gfx_count * (s32)JFG_RLO_GFX_CMD_BYTES) +
                         (mtx_count * (s32)JFG_RLO_MTX_BYTES) +
                         (vtx_count * (s32)JFG_RLO_INIT_VTX_BYTES);
        s32 saved_delay = mmGetDelay();
        u32 buf0;
        u32 buf1;
        u32 mtx_buf1;
        u32 pol_buf1;
        u32 vtx_buf1;

        currentalloc = alloc_mode;
        mmSetDelay(0);

        /* TODO: binary passes gfx_bases[0] and gfx_bases[1] in $a0; game_api.h types mmFree(void). */
        mmFree();
        mmFree();

        buf0 = mmAllocAtAddr(alloc_size, (u32)gfx_bases[0], JFG_RLO_TAG_BUF0);
        buf1 = mmAllocAtAddr(alloc_size, (u32)gfx_bases[1], JFG_RLO_TAG_BUF1);
        gfx_bases[0] = (s32)buf0;
        gfx_bases[1] = (s32)buf1;

        if ((buf0 == 0U) || (buf1 == 0U)) {
            if (buf0 != 0U) {
                /* TODO: binary passes buf0 in $a0; game_api.h types mmFree(void). */
                mmFree();
                gfx_bases[0] = 0;
            }
            if (gfx_bases[1] != 0) {
                /* TODO: binary passes gfx_bases[1] in $a0; game_api.h types mmFree(void). */
                mmFree();
                gfx_bases[1] = 0;
            }
            maininitrlo_step_2();
            buf0 = (u32)gfx_bases[0];
            buf1 = (u32)gfx_bases[1];
        }

        mtxBase = buf0 + ((u32)gfx_count * JFG_RLO_GFX_CMD_BYTES);
        polBase = mtxBase + ((u32)mtx_count * JFG_RLO_MTX_BYTES);
        vtxBase = polBase + ((u32)pol_count * JFG_RLO_REALLOC_POL_BYTES);

        mtx_buf1 = buf1 + ((u32)gfx_count * JFG_RLO_GFX_CMD_BYTES);
        pol_buf1 = mtx_buf1 + ((u32)mtx_count * JFG_RLO_MTX_BYTES);
        vtx_buf1 = pol_buf1 + ((u32)pol_count * JFG_RLO_REALLOC_POL_BYTES);

        gMainExtData_162 = jfgB03U32ToOpaque(mtx_buf1);
        gMainExtData_164 = (s32)pol_buf1;
        gMainExtData_163 = (s32)vtx_buf1;

        MAX_gfx = gfx_count;
        MAX_mtx = mtx_count;
        MAX_pol = pol_count;
        MAX_vtx = vtx_count;
        mmSetDelay(saved_delay);
    }

    gfx = (u32)gfx_bases[frame];
    mtx = (frame == 0) ? mtxBase : jfgB03OpaqueToU32(gMainExtData_162);
    pol = (frame == 0) ? polBase : (u32)gMainExtData_164;
    vtx = (frame == 0) ? vtxBase : (u32)gMainExtData_163;
    jfgB03EmitDisplayListEnd();
}

void maininitrlo_step_2(void) {
    OpaquePtr gfx_bases_raw = &gfxBase;
    s32 *gfx_bases = gfx_bases_raw;
    s32 gfx_count = gMod036_maininitrlo_data_2;
    s32 vtx_count = gMod036_maininitrlo_data_4;
    s32 mtx_count = gMod036_maininitrlo_data_6;
    s32 pol_count = gMod036_maininitrlo_data_8;
    s32 alloc_size = (pol_count * (s32)JFG_RLO_REALLOC_POL_BYTES) +
                     (gfx_count * (s32)JFG_RLO_GFX_CMD_BYTES) +
                     (mtx_count * (s32)JFG_RLO_MTX_BYTES) +
                     (vtx_count * (s32)JFG_RLO_INIT_VTX_BYTES);
    OpaquePtr buf0_ptr;
    OpaquePtr buf1_ptr;
    u32 buf0;
    u32 buf1;
    u32 mtx_buf1;
    u32 vtx_buf1;
    u32 pol_buf1;

    currentalloc = JFG_RLO_DEFAULT_ALLOC_MODE;

    buf0_ptr = mmAlloc(alloc_size, JFG_RLO_TAG_BUF0);
    buf0 = jfgB03OpaqueToU32(buf0_ptr);
    gfx_bases[0] = jfgB03OpaqueToS32(buf0_ptr);

    mtxBase = buf0 + ((u32)gMod036_maininitrlo_data_2 * JFG_RLO_GFX_CMD_BYTES);
    vtxBase = mtxBase + ((u32)gMod036_maininitrlo_data_6 * JFG_RLO_MTX_BYTES);
    polBase = vtxBase + ((u32)gMod036_maininitrlo_data_4 * JFG_RLO_INIT_VTX_BYTES);

    buf1_ptr = mmAlloc(alloc_size, JFG_RLO_TAG_BUF1);
    buf1 = jfgB03OpaqueToU32(buf1_ptr);
    gfx_bases[1] = jfgB03OpaqueToS32(buf1_ptr);

    gfx_count = gMod036_maininitrlo_data_2;
    vtx_count = gMod036_maininitrlo_data_4;
    mtx_count = gMod036_maininitrlo_data_6;

    mtx_buf1 = buf1 + ((u32)gfx_count * JFG_RLO_GFX_CMD_BYTES);
    vtx_buf1 = mtx_buf1 + ((u32)mtx_count * JFG_RLO_MTX_BYTES);
    pol_buf1 = vtx_buf1 + ((u32)vtx_count * JFG_RLO_INIT_VTX_BYTES);

    gMainExtData_162 = jfgB03U32ToOpaque(mtx_buf1);
    gMainExtData_163 = (s32)vtx_buf1;
    gMainExtData_164 = (s32)pol_buf1;

    MAX_gfx = gfx_count;
    MAX_mtx = mtx_count;
    MAX_pol = gMod036_maininitrlo_data_8;
    MAX_vtx = vtx_count;
}

void chestcameraInit(OpaquePtr chest_raw) {
    JfgChestObj *chest = chest_raw;
    JfgChestState *state = chest->state;
    OpaquePtr cam_raw = camGetPtr();
    JfgChestCamView *cam = cam_raw;
    f32 dx;
    f32 dz;

    gMod082_chestinit_bss_1 = chest->pos.x;
    gMod082_chestinit_bss_2 = chest->pos.y + ((JFG_CHEST_CAM_HEIGHT_SCALE * chest->scale) + JFG_CHEST_CAM_HEIGHT_BIAS);
    gMod082_chestinit_bss_3 = chest->pos.z;

    dx = cam->pos.x - chest->pos.x;
    dz = cam->pos.z - chest->pos.z;
    gMod082_chestinit_bss_4 = sqrtf((dx * dx) + (dz * dz));
    gMod082_chestinit_bss_5 = cam->pos.y - gMod082_chestinit_bss_2;
    gMod082_chestinit_bss_6 = (s16)(JFG_CHEST_CAM_YAW_FLIP - Arctanf(dx, dz));
    gMod082_chestinit_bss_7 = state->cam_dist;
    gMod082_chestinit_bss_8 = state->cam_height;
    gMod082_chestinit_bss_9 = (s16)(state->cam_yaw_offset - chest->rot_x);
}

void chestcameraUpdate(OpaquePtr cam_raw, s32 ticks) {
    JfgChestCamView *cam = cam_raw;
    f32 dist_lerp = 1.0f - Powerf(gMod082_chestinit_data_8, ticks);
    f32 cur_dist = gMod082_chestinit_bss_4;
    f32 cur_height = gMod082_chestinit_bss_5;
    s16 cur_yaw;
    s32 step;
    f32 off_x;
    f32 off_z;
    s16 target_rot_x;
    s16 target_rot_y;
    f32 rot_lerp;

    gMod082_chestinit_bss_4 = cur_dist + ((gMod082_chestinit_bss_7 - cur_dist) * dist_lerp);
    gMod082_chestinit_bss_5 = cur_height + ((gMod082_chestinit_bss_8 - cur_height) * dist_lerp);

    for (step = 0; step < ticks; step++) {
        s32 delta_yaw = mathDiffAngle((s16)gMod082_chestinit_bss_6, (s16)gMod082_chestinit_bss_9) >> 4;

        if (delta_yaw < -JFG_CHEST_CAM_YAW_STEP_MAX) {
            gMod082_chestinit_bss_6 = (s16)((s16)gMod082_chestinit_bss_6 - JFG_CHEST_CAM_YAW_STEP_MAX);
        } else if (delta_yaw > JFG_CHEST_CAM_YAW_STEP_MAX) {
            gMod082_chestinit_bss_6 = (s16)((s16)gMod082_chestinit_bss_6 + JFG_CHEST_CAM_YAW_STEP_MAX);
        } else {
            gMod082_chestinit_bss_6 = (s16)((s16)gMod082_chestinit_bss_6 + delta_yaw);
        }
    }

    cur_yaw = (s16)gMod082_chestinit_bss_6;
    off_x = Sinf((u32)(s32)cur_yaw) * gMod082_chestinit_bss_4;
    off_z = -Cosf((s32)cur_yaw) * gMod082_chestinit_bss_4;

    cam->pos.x = gMod082_chestinit_bss_1 + off_x;
    cam->pos.y = gMod082_chestinit_bss_2 + gMod082_chestinit_bss_5;
    cam->pos.z = gMod082_chestinit_bss_3 + off_z;

    target_rot_x = (s16)(JFG_CHEST_CAM_YAW_FLIP - Arctanf(off_x, off_z));
    target_rot_y = (s16)Arctanf(gMod082_chestinit_bss_5, gMod082_chestinit_bss_4);
    rot_lerp = 1.0f - Powerf(gMod082_chestinit_data_9, ticks);

    cam->rot_x = dAngle(cam->rot_x, target_rot_x, rot_lerp);
    cam->rot_y = dAngle(cam->rot_y, target_rot_y, rot_lerp);
}

void chestinit_step_1(OpaquePtr chest_raw, OpaquePtr state_raw, u32 character_id) {
    const JfgChestObj *chest = chest_raw;
    JfgChestState *state = state_raw;
    OpaquePtr offset_raw = NULL;
    const JfgChestCharOffset *char_offset;

    switch ((JfgChestCharId)character_id) {
    case JFG_CHEST_CHAR_JUNO:
        offset_raw = &gMod082_chestinit_data_2;
        break;
    case JFG_CHEST_CHAR_VELA:
        offset_raw = &gMod082_chestinit_data_3;
        break;
    case JFG_CHEST_CHAR_LUPUS:
        offset_raw = &gMod082_chestinit_data_4;
        break;
    case JFG_CHEST_CHAR_4:
        offset_raw = &gMod082_chestinit_data_5;
        break;
    case JFG_CHEST_CHAR_5:
        offset_raw = &gMod082_chestinit_data_6;
        break;
    case JFG_CHEST_CHAR_6:
        offset_raw = &gMod082_chestinit_data_7;
        break;
    default:
        offset_raw = NULL;
        break;
    }

    char_offset = offset_raw;
    if (char_offset != NULL) {
        f32 dist = char_offset->forward_dist + (JFG_CHEST_CHAR_FORWARD_SCALE * chest->scale);

        state->interact_radius = char_offset->interact_radius;
        state->interact_max_y = char_offset->interact_max_y;
        state->interact_offset.x = Sinf((u32)(s32)chest->rot_x) * dist;
        state->interact_offset.y = 0.0f;
        state->interact_offset.z = Cosf((s32)chest->rot_x) * dist;
        return;
    }

    state->interact_offset.x = 0.0f;
    state->interact_offset.y = 0.0f;
    state->interact_offset.z = 0.0f;
    state->interact_radius = JFG_CHEST_DEFAULT_RADIUS;
    state->interact_max_y = JFG_CHEST_DEFAULT_MAX_Y;
}

void chestInit(OpaquePtr chest_raw, OpaquePtr def_raw) {
    JfgChestObj *chest = chest_raw;
    const JfgChestDef *def = def_raw;
    JfgChestState *state = chest->state;
    u8 item_type;

    state->flags_00 = 0;
    chest->scale = (f32)def->scale_param * chest->type_info->base_scale * gMod082_chestinit_data_10;
    chest->rot_x = def->rot_x;

    chestinit_step_1(chest, state, 0U);

    item_type = def->item_type;
    state->item_type = item_type;
    if (chestinit_step_4((u32)item_type) != 0) {
        state->state = JFG_CHEST_STATE_COLLECTED;
    } else {
        state->state = JFG_CHEST_STATE_CLOSED;
    }

    state->cam_height = (f32)def->cam_height;
    state->cam_dist = (f32)def->cam_dist;
    state->cam_yaw_offset = def->cam_yaw_offset;

    objAnimSetMove(chest, 0, 0.0f);
    jfgB03InitObjectHit(
        chest,
        -1,
        0,
        JFG_CHEST_HIT_GROUP,
        0,
        0,
        0,
        JFG_CHEST_HIT_RADIUS_XZ,
        JFG_CHEST_HIT_RADIUS_XZ,
        JFG_CHEST_HIT_RADIUS_Y_MIN,
        JFG_CHEST_HIT_RADIUS_Y_MAX,
        JFG_CHEST_HIT_FLAGS
    );
}
