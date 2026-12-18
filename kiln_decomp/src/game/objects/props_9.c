/* Jet Force Gemini animation sequence path control, group/level lifecycle, and per-frame sequence update. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b15.h"

static void animseqResetStateArrays(void) {
    JfgAnimseqScrollSlot *scrolls = jfgAnimseqGetScrollSlots();
    JfgAnimseqLockonSlot *lockons = jfgAnimseqGetLockonSlots();
    JfgAnimseqLightSlot *lights = jfgAnimseqGetLightSlots();
    s32 i;

    jfgAnimseqClearCameras();
    jfgAnimseqClearSndSlots();

    for (i = 0; i < JFG_ANIMSEQ_SCROLL_SLOTS; i++) {
        scrolls[i].tex_idx = (s8)-1;
        scrolls[i].u_cur = 0;
        scrolls[i].v_cur = 0;
    }

    for (i = 0; i < JFG_ANIMSEQ_LOCKON_SLOTS; i++) {
        lockons[i].state_00 = (s8)-1;
    }
    numanimlockons = 0;

    for (i = 0; i < JFG_ANIMSEQ_LIGHT_SLOTS; i++) {
        lights[i].slot_word_00 = 0;
        lights[i].slot_word_10 = 0;
        lights[i].slot_word_20 = 0;
        lights[i].slot_word_30 = 0;
    }

    fadeA = 0;
    fadeCount = 0;
    animTemp = 0;
    trackFadeEnd = (s16)0xFF;
    trackFade = trackFadeEnd;
    trackFadeCount = 0;
}

void animseqResetPath(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    u8 flags;
    JfgAnimseqObj *obj;

    if (path == NULL) {
        return;
    }

    flags = path->flags_16;
    if ((flags & JFG_ANIM_PATH_FLAG_LOCKED) != 0U) {
        return;
    }

    path->flags_16 = (u8)(flags & JFG_ANIM_PATH_FLAG_LOOP);
    path->progress_10 = 1.0f;
    path->timer_1C = 0.0f;
    path->remaining_nodes = path->param_00;
    path->cur_06 = path->param_06;
    path->cur_07 = path->param_07;
    path->rate_0C = (f32)path->param_04 / 16384.0f;
    path->cur_node = path->nodes;

    obj = path->obj;
    if (obj != NULL) {
        obj->flags_06 |= JFG_ANIM_OBJ_FLAG_HIDDEN;
        path->prev_anim_id = 0xFFU;
        path->cur_anim_id = 0xFFU;
        path->blend_duration = 0U;
        path->blend_timer = 0U;
        path->path_state_2A = 0;
        path->anim_speed = 1.0f;
        path->anim_frame = 0.0f;

        if ((obj->has_hitbox != 0) && (obj->hitbox != NULL)) {
            obj->hitbox->flags_0A &= (u16)~JFG_ANIM_HITBOX_FLAG_ACTIVE;
        }

        jfgAnimseqTrapUpdatePath(path, 0.0f, 0, 0);

        if (obj->snd_handle != 0) {
            amSndStopXYZ(obj->snd_handle);
            obj->snd_handle = 0;
        }
    }
}

void animseqStartPath(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    u8 flags;
    JfgAnimseqObj *obj;

    if (path == NULL) {
        return;
    }

    flags = path->flags_16;
    if (((flags & JFG_ANIM_PATH_FLAG_LOCKED) != 0U) ||
        ((flags & JFG_ANIM_PATH_FLAG_ACTIVE) != 0U)) {
        return;
    }

    path->flags_16 = (u8)((flags | JFG_ANIM_PATH_FLAG_ACTIVE) & (u8)~JFG_ANIM_PATH_FLAG_HOLD);

    obj = path->obj;
    if (obj != NULL) {
        obj->flags_06 &= (s16)~JFG_ANIM_OBJ_FLAG_HIDDEN;
        if ((obj->has_hitbox != 0) && (obj->hitbox != NULL)) {
            obj->hitbox->flags_0A |= JFG_ANIM_HITBOX_FLAG_ACTIVE;
        }
    }
}

void animseqStopPath(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    u8 flags;
    JfgAnimseqObj *obj;

    if (path == NULL) {
        return;
    }

    flags = path->flags_16;
    if (((flags & JFG_ANIM_PATH_FLAG_LOCKED) != 0U) ||
        ((flags & JFG_ANIM_PATH_FLAG_PLAYING_MASK) == 0U)) {
        return;
    }

    path->flags_16 = (u8)(flags & (u8)~JFG_ANIM_PATH_FLAG_PLAYING_MASK);

    obj = path->obj;
    if (obj != NULL) {
        obj->flags_06 |= JFG_ANIM_OBJ_FLAG_HIDDEN;
        if ((obj->has_hitbox != 0) && (obj->hitbox != NULL)) {
            obj->hitbox->flags_0A &= (u16)~JFG_ANIM_HITBOX_FLAG_ACTIVE;
        }
    }
}

void animseqHoldPath(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    u8 flags;

    if (path == NULL) {
        return;
    }

    flags = path->flags_16;
    if ((flags & JFG_ANIM_PATH_FLAG_LOCKED) != 0U) {
        return;
    }

    if ((flags & JFG_ANIM_PATH_FLAG_ACTIVE) != 0U) {
        path->flags_16 = (u8)(flags & (u8)~JFG_ANIM_PATH_FLAG_ACTIVE);
    } else {
        JfgAnimseqObj *obj = path->obj;
        if (obj != NULL) {
            obj->flags_06 &= (s16)~JFG_ANIM_OBJ_FLAG_HIDDEN;
            if ((obj->has_hitbox != 0) && (obj->hitbox != NULL)) {
                obj->hitbox->flags_0A |= JFG_ANIM_HITBOX_FLAG_ACTIVE;
            }
        }
    }

    path->flags_16 |= JFG_ANIM_PATH_FLAG_HOLD;
}

void animseqLockPath(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);

    if (path != NULL) {
        path->flags_16 |= JFG_ANIM_PATH_FLAG_LOCKED;
    }
}

void animseqUnLockPath(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);

    if (path != NULL) {
        path->flags_16 &= (u8)~JFG_ANIM_PATH_FLAG_LOCKED;
    }
}

void animseqSndPlay(s32 path_id, u16 snd_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    JfgAnimseqObj *obj;

    if (path == NULL) {
        return;
    }

    obj = path->obj;
    if ((obj != NULL) && (obj->snd_handle == 0)) {
        jfgAnimseqSndPlayXYZ(snd_id, obj->pos, 1U, &obj->snd_handle);
    }
}

void animseqSndStop(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    JfgAnimseqObj *obj;

    if (path == NULL) {
        return;
    }

    obj = path->obj;
    if ((obj != NULL) && (obj->snd_handle != 0)) {
        amSndStopXYZ(obj->snd_handle);
    }
}

void animseqLinkNodes(s32 path_id) {
    JfgAnimseqPath *path = jfgAnimseqGetPath(path_id);
    s32 count;
    JfgAnimseqNode *nodes;
    s32 i;

    if (path == NULL) {
        return;
    }

    count = (s32)path->node_count;
    if (count >= 2) {
        s32 last_idx = count - 1;

        for (i = 0; i < (s32)path->node_count; i++) {
            nodes = path->nodes;
            if (i > 0) {
                nodes[i].prev = &nodes[i - 1];
            }
            if (i < last_idx) {
                nodes[i].next = &nodes[i + 1];
            }
            last_idx = (s32)path->node_count - 1;
        }
    }

    nodes = path->nodes;
    count = (s32)path->node_count;
    if ((path->flags_16 & JFG_ANIM_PATH_FLAG_LOOP) != 0U) {
        nodes[0].prev = &nodes[count - 1];
        nodes[count - 1].next = &nodes[0];
    } else {
        nodes[0].prev = &nodes[0];
        nodes[count - 1].next = &nodes[count - 1];
    }
}

void animseqInit(void) {
    jfgAnimseqSetRomTable(piRomLoad(JFG_ANIMSEQ_ROM_TABLE_FILE));
    animpath = mmAlloc(JFG_ANIMSEQ_PATH_COUNT * 4, (s32)JFG_ANIMSEQ_MM_TAG);
    jfgAnimseqClearPathTable();
    animseqResetStateArrays();
    jfgAnimseqTrapInitCaptions();
}

void animseqFreeLevelData(void) {
    if (gEngineDataVar_495 != NULL) {
        jfgAnimseqMmFree(gEngineDataVar_495);
        gEngineDataVar_495 = NULL;
        gEngineDataVar_497 = -1;
        animseqFreeGroup();
    }
}

void animseqLoadLevelData(s32 level_id) {
    const u32 *rom_table;
    u32 rom_offset;
    s32 data_size;
    u32 *buf;

    if ((level_id == -1) || (level_id == gEngineDataVar_497)) {
        return;
    }

    animseqFreeLevelData();
    rom_table = jfgAnimseqGetRomTable();
    rom_offset = rom_table[level_id];
    data_size = (s32)(rom_table[level_id + 1] - rom_offset);
    gEngineDataVar_496 = data_size;

    if (data_size > 0) {
        buf = mmAlloc(data_size, (s32)JFG_ANIMSEQ_MM_TAG);
        gEngineDataVar_495 = buf;
        if (buf != NULL) {
            jfgAnimseqPiRomLoadSection(JFG_ANIMSEQ_ROM_DATA_FILE, buf, rom_offset, data_size);
            gEngineDataVar_497 = level_id;
        }
    }
}

void animseqFreeGroup(void) {
    s32 i;

    if (gEngineDataVar_498 == NULL) {
        return;
    }

    if (gEngineDataVar_500 != 0) {
        /* TODO: binary passes gEngineDataVar_500 in $a0; game_api.h types mmFree(void). */
        mmFree();
        gEngineDataVar_500 = 0;
    }

    gEngineDataVar_498 = NULL;
    gEngineDataVar_499 = (u32)-1;
    menu_helper_7();

    for (i = 0; i < JFG_ANIMSEQ_PATH_COUNT; i++) {
        menu_helper_11(i & 0xFF);
    }

    animseqResetStateArrays();
    menu_helper_13();
    jfgAnimseqTrapInitCaptions();
}

void animseqSetupGroup(s32 group_id) {
    const u32 *entry_cursor;
    u32 entry;
    u32 entry_tag;

    if ((group_id < 0) || (group_id >= JFG_ANIMSEQ_PATH_COUNT)) {
        return;
    }
    if ((u32)group_id == gEngineDataVar_499) {
        return;
    }

    animseqFreeGroup();
    entry_cursor = gEngineDataVar_495;

    do {
        entry = *entry_cursor++;
        entry_tag = entry >> 24;
    } while ((entry_tag != (u32)group_id) && (entry_tag != JFG_ANIMSEQ_GROUP_END));

    if (entry_tag == (u32)group_id) {
        u32 byte_offset = entry & JFG_ANIMSEQ_GROUP_INVALID_OFF;

        if (byte_offset != JFG_ANIMSEQ_GROUP_INVALID_OFF) {
            const JfgAnimseqLevelHeader *level_hdr;

            gEngineDataVar_499 = entry_tag;
            gEngineDataVar_498 = jfgAnimseqGroupAtByteOffset(gEngineDataVar_495, byte_offset);
            menu_helper_14();
            animseqInitGroup();
            animseqResetGroup();

            level_hdr = jfgAnimseqGetLevelHeader();
            gEngineDataVar_506 = (f32)level_hdr->env_param_AC;
            gEngineDataVar_507 = 0.0f;
            gEngineDataVar_508 = 0;
            playing = 1;
        }
    }
}

void animseqInitGroup(void) {
    s32 i;

    for (i = 0; i < JFG_ANIMSEQ_PATH_COUNT; i++) {
        animseqInitPath(i & 0xFF);
    }
}

void animseqResetGroup(void) {
    s32 i;

    if (gEngineDataVar_498 == NULL) {
        return;
    }

    for (i = 0; i < JFG_ANIMSEQ_PATH_COUNT; i++) {
        animseqResetPath(i & 0xFF);
    }

    gEngineDataVar_502 = jfgAnimseqCmdPtrFromU32(gEngineDataVar_501);
    gEngineDataVar_504 = 0U;
    gEngineDataVar_505 = 0.0f;
    menu_helper_13();
    jfgAnimseqTrapInitCaptions();
}

void animseqUpdate(s32 *delta_frames_raw) {
    s32 delta_frames = jfgAnimseqDecodeFrameDelta(delta_frames_raw);
    f32 frame_dt;
    s32 saved_delta;
    u32 new_tick;
    s32 i;

    if ((gEngineDataVar_498 == NULL) || (playing == 0)) {
        return;
    }

    frame_dt = (gOsTvType == 0U) ? gEngineDataVar_1001 : gEngineDataVar_1002;
    saved_delta = delta_frames;

    if (numanimlockons > 0) {
        jfgAnimseqTrapLockOnUpdate(delta_frames);
    }

    if ((gEngineDataVar_502 != NULL) && (playing == 1)) {
        u16 cmd_word = gEngineDataVar_502[1];

        if ((s32)(cmd_word >> 8) == JFG_ANIMSEQ_SYNC_OPCODE) {
            u16 target_cs = gEngineDataVar_502[0];

            if (((f32)target_cs / 100.0f) < ((f32)(gEngineDataVar_504 + (u32)delta_frames) * frame_dt)) {
                s32 target_frames;

                if (gOsTvType == 0U) {
                    target_frames = (s32)target_cs >> 1;
                } else {
                    target_frames = ((s32)target_cs * 6) / 10;
                }

                delta_frames = target_frames - (s32)gEngineDataVar_504;
                gEngineDataVar_502 += 2;
                playing = (s32)(s8)(cmd_word & 0xFFU);
                if (playing == 0) {
                    saved_delta = delta_frames;
                }
            }
        }
    }

    if (delta_frames <= 0) {
        return;
    }

    jfgAnimseqClearCameras();

    new_tick = gEngineDataVar_504 + (u32)delta_frames;
    if (gEngineDataVar_508 != 0) {
        if (delta_frames < gEngineDataVar_508) {
            gEngineDataVar_508 -= delta_frames;
            gEngineDataVar_506 += gEngineDataVar_507 * (f32)delta_frames;
        } else {
            s32 rem_frames = gEngineDataVar_508;
            gEngineDataVar_508 = 0;
            gEngineDataVar_506 += gEngineDataVar_507 * (f32)rem_frames;
        }
    }

    gEngineDataVar_504 = new_tick;
    gEngineDataVar_505 = (f32)new_tick * frame_dt;

    for (i = 0; i < JFG_ANIMSEQ_PATH_COUNT; i++) {
        JfgAnimseqPath *path = jfgAnimseqGetPath(i);

        if ((path != NULL) && ((path->flags_16 & JFG_ANIM_PATH_FLAG_PLAYING_MASK) != 0U)) {
            jfgAnimseqTrapUpdatePath(path, (f32)delta_frames * frame_dt, delta_frames, saved_delta);
        }
    }

    if (playing == 1) {
        animseqProcessCommandList();
    }

    jfgAnimseqTrapUpdateNoisyFade(delta_frames);
    jfgAnimseqTrapUpdateLightChangers(delta_frames);
    jfgAnimseqTrapUpdateCaptions(delta_frames);

    for (i = 0; i < JFG_ANIMSEQ_PATH_COUNT; i++) {
        JfgAnimseqPath *path = jfgAnimseqGetPath(i);
        JfgAnimseqObj *obj;

        if (path == NULL) {
            continue;
        }

        obj = path->obj;
        if ((obj == NULL) || (obj->snd_handle == 0)) {
            continue;
        }

        amSndSetXYZ(jfgAnimseqS32ToOpaque(obj->snd_handle), obj->pos.x, obj->pos.y, obj->pos.z);

        if ((path->pitch_base != JFG_ANIMSEQ_PITCH_DEFAULT) || (path->pitch_vel_scale != 0U)) {
            f32 vx = obj->vel.x;
            f32 vy = obj->vel.y;
            f32 vz = obj->vel.z;
            f32 speed = sqrtf((vx * vx) + (vy * vy) + (vz * vz));
            f32 pitch_f = (f32)path->pitch_base + ((f32)path->pitch_vel_scale * speed);
            s32 pitch_byte;

            if ((pitch_f < 0.0f) || (pitch_f >= 4294967296.0f)) {
                pitch_byte = 0xFF;
            } else {
                pitch_byte = (s32)(u32)pitch_f & 0xFF;
            }

            amSndSetPitchXYZ(jfgAnimseqS32ToOpaque(obj->snd_handle), pitch_byte);
        }
    }
}
