/* Mr. Hints dialogue/movement helpers, floating object init/control, object pool init, and font system init. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b36.h"

s32 mrhintsinit_step_3(OpaquePtr state_raw) {
    const JfgMrHintsState *state = state_raw;
    s32 player_char = (s32)(mainGetPlayerCharacter(0) & 3U);
    const JfgMrHintsGameChar *char_state = mainGetGameCharacter(0, player_char);
    const JfgMrHintsGameState *game = mainGetGame();

    switch ((s32)state->hint_flag_id) {
    case 1:
        return ((player_char == 1) && (state->already_spoken_flag != 0)) ? 1 : 0;
    case 2:
        return ((player_char == 1) && (game->state_236 == 0x400U)) ? 1 : 0;
    case 3:
        return ((mainGetGameFlag(0x17) == 0) && (state->already_spoken_flag != 0)) ? 1 : 0;
    case 4:
    case 10:
        /* TODO: binary passes (0, player_char, 1); game_api.h types mainPlayerHas(s32). */
        return (mainPlayerHas(0) == 0) ? 1 : 0;
    case 5:
        return (state->already_spoken_flag != 0) ? 1 : 0;
    case 6:
        return (mainGetGameFlag(0) == 0) ? 1 : 0;
    case 7:
        return (mainAnyoneHas(0x15) == 0) ? 1 : 0;
    case 9:
        return (mainAnyoneHas(0x11) == 0) ? 1 : 0;
    case 11:
        return ((player_char == 1) && (mainGetGameFlag(0x5F) == 0)) ? 1 : 0;
    case 12:
        return (mainGetGameFlag(3) == 0) ? 1 : 0;
    case 14:
        return (mainGetGameFlag(0x20) == 0) ? 1 : 0;
    case 16:
        return (mainGetGameFlag(0x22) == 0) ? 1 : 0;
    case 17:
        return (mainGetGameFlag(0x23) == 0) ? 1 : 0;
    case 18:
        return (mainGetGameFlag(0x63) == 0) ? 1 : 0;
    case 19:
        return ((player_char == 0) && ((char_state->flags_0A & 0x20U) == 0U)) ? 1 : 0;
    case 20:
        return (mainGetGameFlag(0x24) == 0) ? 1 : 0;
    case 8:
    case 13:
    case 15:
    case 21:
    default:
        return 1;
    }
}

s16 mrhintsinit_step_4(s16 cur_angle, s16 target_angle, s16 steps) {
    s32 i;

    for (i = 0; i < (s32)steps; i++) {
        s32 diff_cw = ((s32)target_angle - (s32)cur_angle) & 0xFFFF;
        s32 diff_ccw = ((s32)cur_angle - (s32)target_angle) & 0xFFFF;
        s32 step;

        if (diff_ccw < diff_cw) {
            step = (-diff_ccw) >> 3;
            if (step < -JFG_MRHINTS_TURN_STEP_MAX) {
                step = -JFG_MRHINTS_TURN_STEP_MAX;
            }
        } else {
            step = diff_cw >> 3;
            if (step > JFG_MRHINTS_TURN_STEP_MAX) {
                step = JFG_MRHINTS_TURN_STEP_MAX;
            }
        }
        cur_angle = (s16)((s32)cur_angle + step);
    }

    return cur_angle;
}

void floatingInit(OpaquePtr obj_raw, OpaquePtr def_raw) {
    JfgFloatingObj *obj = obj_raw;
    const JfgFloatingSetup *def = def_raw;
    JfgFloatingState *state = obj->state;
    const JfgFloatingParent *parent = obj->parent;

    state->base_y = obj->pos.y;
    state->bob_amp = (f32)def->amplitude;
    state->phase = 0;
    state->rise_amp = (s16)def->rise_amp;
    if (state->rise_amp != 0) {
        state->phase = JFG_FLOATING_RISE_INIT_PHASE;
    }

    if (parent != NULL) {
        state->base_y -= (f32)parent->offset_y;
    }

    obj->fade_active = 0;
    obj->alpha = JFG_FLOATING_ALPHA_INIT;
    obj->scale = obj->def_40->base_scale * def->scale_mult;
}

void floatingControl(s16 *obj_raw, s32 dt) {
    OpaquePtr obj_opaque = obj_raw;
    JfgFloatingObj *obj = obj_opaque;
    JfgFloatingState *state = obj->state;
    JfgMrHintsModelSlot *slot = obj->models[0];
    f32 amp;
    f32 dy;

    obj->rot_x = (s16)(obj->rot_x + (dt << 8));
    state->phase = (s16)(state->phase + (dt << 7));

    if ((slot != NULL) && (slot->model != NULL) && (slot->model->has_bones_4E != 0)) {
        objAnimDframe(obj_opaque, JFG_FLOATING_ANIM_RATE, (f32)dt);
    }

    amp = state->bob_amp;
    if (state->rise_amp != 0) {
        if (state->phase >= 0) {
            state->rise_amp = 0;
        } else {
            amp = (f32)state->rise_amp;
        }
    }

    dy = ((Sinf((u32)(s32)state->phase) * amp) + state->base_y) - obj->pos.y;
    objMoveXYZ(obj_opaque, 0.0f, dy, 0.0f);

    obj->flags_84 = 1;
    partUpdateTriggers(obj_opaque, dt);

    if (obj->fade_active != 0) {
        obj->flags_06 = (s16)(obj->flags_06 | JFG_FLOATING_FLAG_FADE);
        obj->alpha -= (dt * 4);
    }

    if (obj->alpha <= 0) {
        objFreeObject(obj_opaque);
        return;
    }

    if ((obj->light_slot != NULL) && (*obj->light_slot != NULL)) {
        JfgFloatingLight *light = *obj->light_slot;
        const JfgFloatingParent *parent = obj->parent;

        light->dir.x = 0.0f;
        light->dir.y = 0.0f;
        light->dir.z = JFG_FLOATING_LIGHT_BASE_Z;

        if (parent != NULL) {
            s16 rel_angles[3];

            rel_angles[0] = (s16)(parent->rot_x - obj->rot_x);
            rel_angles[1] = parent->rot_y;
            rel_angles[2] = 0;
            mathOneFloatPY(rel_angles, &light->dir);

            light->dir.x += (f32)parent->offset_x;
            light->dir.y += (f32)parent->offset_y;
            light->dir.z += (f32)parent->offset_z;
        }

        changeLightIntensity(light, obj->alpha & 0xFF);
    }
}

void mrHintsSpeak(OpaquePtr obj_raw, s16 sfx_id, s8 rand_count) {
    JfgMrHintsObj *obj = obj_raw;
    JfgMrHintsState *state = obj->state;

    if (state->snd_handle != 0) {
        amSndStopXYZ(state->snd_handle);
    }

    if (rand_count >= 2) {
        sfx_id = (s16)(sfx_id + mathRnd(0, (s32)rand_count - 1));
    }

    amSndPlayXYZ(
        (u16)sfx_id,
        Jfg_BitwiseS32(obj->pos.x),
        obj->pos.y,
        Jfg_BitwiseS32(obj->pos.z),
        JFG_MRHINTS_SFX_PRIORITY,
        &state->snd_handle
    );
}

void mrHintsEventHandler(OpaquePtr obj_raw, s8 event_id) {
    JfgMrHintsObj *obj = obj_raw;
    const JfgMrHintsConfig *config = jfgMrHintsLookupConfig(obj->obj_type);
    const JfgMrHintsSpeakEntry *speak = &config->speak_table[(s32)event_id - 1];

    mrHintsSpeak(obj_raw, speak->sfx_id, speak->rand_count);
}

void mrHintsTalk(void) {
    OpaquePtr obj_raw = gMod032_mrhintsinit_data_29;
    JfgMrHintsObj *obj = obj_raw;
    const JfgMrHintsConfig *config;
    const JfgMrHintsState *state;
    const JfgMrHintsSpeakEntry *speak;

    if (obj == NULL) {
        return;
    }

    config = jfgMrHintsLookupConfig(obj->obj_type);
    state = obj->state;
    if (state->mode == JFG_MRHINTS_MODE_TALK_FIRST) {
        speak = &config->speak_table[JFG_MRHINTS_SPEAK_FIRST_SLOT];
    } else {
        speak = &config->speak_table[JFG_MRHINTS_SPEAK_REPEAT_SLOT];
    }

    mrHintsSpeak(obj_raw, speak->sfx_id, speak->rand_count);
}

void mrhintsinit_step_5(s16 *obj_raw, OpaquePtr state_raw, s16 *anim_table_raw) {
    OpaquePtr obj_opaque = obj_raw;
    OpaquePtr anim_opaque = anim_table_raw;
    JfgMrHintsObj *obj = obj_opaque;
    JfgMrHintsState *state = state_raw;
    const JfgMrHintsAnimEntry *anim_table = anim_opaque;

    state->mode = JFG_MRHINTS_MODE_TURN;
    state->next_state = JFG_MRHINTS_MODE_IDLE;
    state->target_yaw = (s16)Arctanf(state->home_x - obj->pos.x, state->home_z - obj->pos.z);
    state->target_speed = anim_table[JFG_MRHINTS_MODE_TURN].move_speed;
    objAnimSetMove(obj_opaque, (s8)anim_table[JFG_MRHINTS_MODE_TURN].anim_id, obj->anim_frame);
}

void objInitObjects(void) {
    s16 *index_table;
    u32 *rom_tab;
    s16 *def_counts;
    u32 *f_tables;
    u32 *f_index;
    s32 type_count = 0;
    s32 f_count = 0;
    s32 i;
    s32 start_idx;
    s32 end_idx;

    lightDefaultObjectLight(
        JFG_OBJ_DEFAULT_LIGHT_R,
        JFG_OBJ_DEFAULT_LIGHT_G,
        JFG_OBJ_DEFAULT_LIGHT_B,
        JFG_OBJ_DEFAULT_LIGHT_YAW,
        0
    );
    objregion = mmAllocRegion(JFG_OBJ_REGION_SIZE, JFG_OBJ_REGION_ALIGN);
    deletelist = mmAlloc(0x320, JFG_OBJ_MM_TAG_PERM);
    hitInit();
    playerlist = mmAlloc(0x10, JFG_OBJ_MM_TAG_PERM);
    animplayerlist = mmAlloc(0x40, JFG_OBJ_MM_TAG_PERM);

    objindex = piRomLoad(JFG_OBJ_ROM_INDEX_FILE);
    index_table = objindex;
    objindex_max = (piRomGetFileSize(JFG_OBJ_ROM_INDEX_FILE) >> 1) - 1;
    while (index_table[objindex_max] == 0) {
        objindex_max--;
    }

    objTempBufSize = 0x2000;
    objTempBuf = mmAlloc(0x2000, JFG_OBJ_MM_TAG_PERM);

    rom_tab = piRomLoad(JFG_OBJ_ROM_TABLE_FILE);
    RomTab = rom_tab;
    while (rom_tab[type_count] != 0xFFFFFFFFU) {
        type_count++;
    }
    MaxTypes = type_count - 1;

    objdeflist = mmAlloc(MaxTypes * 4, JFG_OBJ_MM_TAG_ALL);
    objdefno = mmAlloc(MaxTypes * 2, JFG_OBJ_MM_TAG_ALL);
    def_counts = objdefno;
    for (i = 0; i < MaxTypes; i++) {
        def_counts[i] = 0;
    }

    Ftables = piRomLoad(JFG_OBJ_ROM_FTABLES_FILE);
    f_index = piRomLoad(JFG_OBJ_ROM_FINDEX_FILE);
    Findex = f_index;
    while (f_index[f_count] != 0xFFFFFFFFU) {
        f_count++;
    }
    Fmax = f_count;

    f_tables = Ftables;
    start_idx = (s32)f_index[JFG_OBJ_FINDEX_START_WORD];
    end_idx = (s32)f_index[JFG_OBJ_FINDEX_END_WORD];
    objinitobjects_step_1(&f_tables[start_idx], (end_idx - start_idx) * 4);

    ObjList = mmAlloc(0x800, JFG_OBJ_MM_TAG_PERM);
    NoAddObjList = mmAlloc(0x100, JFG_OBJ_MM_TAG_PERM);
    obj_olddt = 2.0f;

    resetVars();
    objInitExplosions();
    runlinkFreeCode(JFG_OBJ_RUNLINK_INIT_MOD);
}

void objinitobjects_step_1(OpaquePtr data_raw, s32 size_bytes) {
    u8 *bytes = data_raw;
    s32 word_count = size_bytes >> 2;
    s32 i;

    for (i = 0; i < word_count; i++) {
        u8 b0 = bytes[0];
        u8 b1 = bytes[1];
        u8 b2 = bytes[2];
        u8 b3 = bytes[3];
        u8 t0 = (u8)((b0 & 0xC0U) | ((b1 & 0xC0U) >> 2) | ((b2 & 0xC0U) >> 4) | ((b3 & 0xC0U) >> 6));
        u8 t1 = (u8)(((b0 & 0x30U) << 2) | (b1 & 0x30U) | ((b2 & 0x30U) >> 2) | ((b3 & 0x30U) >> 4));
        u8 t2 = (u8)(((b0 & 0x0CU) << 4) | ((b1 & 0x0CU) << 2) | (b2 & 0x0CU) | ((b3 & 0x0CU) >> 2));
        u8 t3 = (u8)(((b0 & 0x03U) << 6) | ((b1 & 0x03U) << 4) | ((b2 & 0x03U) << 2) | (b3 & 0x03U));

        bytes[0] = (u8)(((t0 & 0x55U) << 1) | ((t0 & 0xAAU) >> 1));
        bytes[1] = (u8)(((t1 & 0x55U) << 1) | ((t1 & 0xAAU) >> 1));
        bytes[2] = (u8)(((t2 & 0x55U) << 1) | ((t2 & 0xAAU) >> 1));
        bytes[3] = (u8)(((t3 & 0x55U) << 1) | ((t3 & 0xAAU) >> 1));
        bytes += 4;
    }
}

void fontInit(void) {
    s32 vi_width = 0;
    s32 vi_height = 0;
    JfgInitFontWindow *windows = jfgInitFontWindows();
    JfgInitFontString *strings = jfgInitFontStrings();
    JfgInitGlyphCacheLine *cache_lines;
    JfgInitGlyphRomHeader *combine_hdr;
    JfgInitFontInfo *font_info;
    u32 *dx_tables = jfgInitFontDxTables();
    s32 i;
    s32 font_id;

    viGetCurrentSize(&vi_width, &vi_height);

    for (i = 0; i < JFG_FONT_WINDOW_COUNT; i++) {
        JfgInitFontWindow *win = &windows[i];

        win->cursor_x = 0;
        win->cursor_y = 0;
        win->x1 = 0;
        win->y1 = 0;
        win->x2 = (s16)(vi_width - 1);
        win->y2 = (s16)(vi_height - 1);
        win->width = (s16)vi_width;
        win->height = (s16)vi_height;
        win->bg_r = 0U;
        win->bg_g = 0U;
        win->bg_b = 0U;
        win->bg_a = 0U;
        win->fg_r = 0xFFU;
        win->fg_g = 0xFFU;
        win->fg_b = 0xFFU;
        win->fg_a = 0U;
        win->shadow_r = 0xFFU;
        win->shadow_g = 0xFFU;
        win->shadow_b = 0xFFU;
        win->shadow_a = 0U;
        win->flags_1C = 0xFFU;
        win->font_id = 0U;
        win->flags_1E = 0U;
        win->origin_x = 0;
        win->origin_y = 0;
        win->strings = NULL;
    }

    for (i = 0; i < JFG_FONT_STRING_COUNT; i++) {
        JfgInitFontString *str = &strings[i];

        str->param = JFG_FONT_CHAR_FREE;
        str->text = NULL;
        str->fg_r = 0xFFU;
        str->fg_g = 0xFFU;
        str->fg_b = 0xFFU;
        str->fg_a = 0U;
        str->shadow_r = 0xFFU;
        str->shadow_g = 0xFFU;
        str->shadow_b = 0xFFU;
        str->shadow_a = 0U;
        str->next = NULL;
    }

    cache = jfgInitOpaqueToU32(mmAlloc(JFG_FONT_CACHE_ALLOC_SIZE, JFG_FONT_MM_TAG)) + JFG_FONT_CACHE_HEADER_PAD;
    cacheLine = mmAlloc(JFG_FONT_CACHE_LINE_ALLOC, JFG_FONT_MM_TAG);
    cache_lines = cacheLine;

    for (i = 0; i < JFG_FONT_CACHE_LINE_COUNT; i++) {
        cache_lines[i].font_id = JFG_FONT_CHAR_FREE;
        cache_lines[i].lru_ttl = 0U;
        cache_lines[i].cache_offset = (u16)(i * JFG_FONT_CACHE_STRIDE);
        cache_lines[i].span_rem = 0U;
    }

    Font = piRomLoad(JFG_FONT_ROM_INFO_FILE);
    combineBuffer = mmAlloc(JFG_FONT_WORK_BUF_SIZE, JFG_FONT_MM_TAG);
    convertBuffer = mmAlloc(JFG_FONT_WORK_BUF_SIZE, JFG_FONT_MM_TAG);
    printBuffer = mmAlloc(JFG_FONT_WORK_BUF_SIZE, JFG_FONT_MM_TAG);

    combine_hdr = combineBuffer;
    font_info = Font;

    for (font_id = 0; font_id < JFG_FONT_COUNT; font_id++) {
        u8 *dx_buf = mmAlloc(JFG_FONT_DX_TABLE_SIZE, JFG_FONT_MM_TAG);
        s32 char_idx;

        dx_tables[font_id] = jfgInitOpaqueToU32(dx_buf);
        for (char_idx = 0; char_idx < JFG_FONT_GLYPH_COUNT; char_idx++) {
            u32 rom_offset = font_info->rom_offset + (u32)(char_idx * (s32)font_info->char_data_size);

            /* TODO: binary passes (0x3B, combineBuffer, rom_offset, 0x20); game_api.h types piRomLoadSection(u32, s32, u32 *). */
            piRomLoadSection(JFG_FONT_ROM_GLYPH_FILE, jfgInitOpaqueToS32(combineBuffer), jfgInitRomOffsetPtr(rom_offset));
            dx_buf[char_idx] = combine_hdr->advance_x;
        }
        fontCreateDisplayList(font_info);
        font_info++;
    }

    fontInUse = 0U;
    squash = 0U;
    buttonMode = 0U;
}
