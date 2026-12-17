/* Manages particle triggers, pointstreams, lines, and per-frame emission updates. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave3b_menu_render_b12.h"

void partInitTrigger(s32 trig_type) {
    /*
     * Note: game_api.h omits pass-through $a0 (trig_inst) and $a2 (part_id);
     * partInitTriggerPos guards against NULL when invoked via this C prototype.
     */
    if (trig_type < notrigtypes) {
        const JfgPartTriggerDef *def = jfgPartTriggerDefTable()[trig_type];
        s16 offset_x = (s16)(s32)def->offset_x;
        s16 offset_y = (s16)(s32)def->offset_y;
        s16 offset_z = (s16)(s32)def->offset_z;

        partInitTriggerPos(NULL, trig_type, 0, offset_x, offset_y, offset_z);
    }
}

void partInitTriggerSPPos(OpaquePtr trig_raw, s32 trig_type, s32 sp_index) {
    JfgPartTriggerInst *trig = trig_raw;

    /* Note: game_api.h omits pass-through $a2 (part_id). */
    if (trig_type < notrigtypes) {
        partInitTriggerPos(trig_raw, trig_type, 0, 0, 0, 0);
        if (trig != NULL) {
            trig->bone_idx = (s8)sp_index;
        }
    }
}

void partInitTriggerPos(
    OpaquePtr trig_raw,
    s32 trig_type,
    s16 part_id,
    s16 origin_x,
    s16 origin_y,
    s16 origin_z
) {
    JfgPartTriggerInst *trig = trig_raw;
    const JfgPartTriggerDef *def;
    s32 def_flags;

    if (trig == NULL) {
        return;
    }

    def = jfgPartTriggerDefTable()[trig_type];
    trig->part_id = part_id;
    trig->timer = 0;
    trig->origin_x = origin_x;
    trig->def = def;
    trig->origin_y = origin_y;
    trig->reserved_20 = 0;
    trig->bone_idx = JFG_PART_NO_BONE;
    trig->origin_z = origin_z;

    def_flags = def->flags_00;
    if ((def_flags & JFG_TRIG_DEF_FLAG_LINE) != 0) {
        trig->flags_04 = JFG_TRIG_INST_FLAG_LINE;
        trig->sub_slot_idx = JFG_PART_NO_SLOT;
        return;
    }
    if ((def_flags & JFG_TRIG_DEF_FLAG_POINTSTREAM) != 0) {
        trig->flags_04 = JFG_TRIG_INST_FLAG_POINTSTREAM;
        trig->sub_slot_idx = JFG_PART_NO_SLOT;
        return;
    }

    trig->flags_04 = 0;
    trig->emit_angles.x = def->pos_x;
    trig->emit_angles.y = def->pos_y;
    trig->emit_angles.z = def->pos_z;
    trig->rot.x = def->rot_x;
    trig->rot.y = def->rot_y;
    trig->sub_slot_idx = 0;
    trig->rot.z = def->rot_z;
}

OpaquePtr render_helper_28(s32 trig_type, s32 part_id) {
    JfgChildTriggerInst *slots = jfgPartChildTriggerSlots();
    s32 i;

    for (i = 0; i < maxchildtriggerparticles; i++) {
        if (slots[i].in_use == 0U) {
            slots[i].in_use = 1U;
            slots[i].base.timer = 0;
            partInitTriggerPos(&slots[i].base, trig_type, (s16)part_id, 0, 0, 0);
            return &slots[i];
        }
    }

    return NULL;
}

void render_helper_29(OpaquePtr owner_raw, s32 trig_index) {
    JfgPartObject *owner = owner_raw;
    JfgPartTriggerInst *trig = &owner->triggers[trig_index];
    JfgParticleDef *part_def = jfgPartDefTable()[trig->part_id];
    const JfgPartTriggerDef *trig_def = trig->def;

    trig->timer = 0;
    if ((trig->flags_04 & JFG_TRIG_INST_FLAG_LINE) != 0) {
        trig->sub_slot_idx = (u8)render_helper_31(
            jfgPartDefAsS32Ptr(part_def),
            jfgPartTrigDefAsS32Ptr(trig_def)
        );
    } else {
        if ((trig_def->flags_00 & JFG_TRIG_DEF_SPAWN_OFFSET) != 0) {
            trig->state_08 = 0;
            trig->emit_angles.x = trig_def->pos_x;
            trig->emit_angles.y = trig_def->pos_y;
            trig->emit_angles.z = trig_def->pos_z;
        }
        if ((trig_def->flags_00 & JFG_TRIG_DEF_VEL_DIR) != 0) {
            trig->state_09 = 0;
            trig->rot.x = trig_def->rot_x;
            trig->rot.y = trig_def->rot_y;
            trig->rot.z = trig_def->rot_z;
        }
    }

    if ((trig->flags_04 & JFG_TRIG_INST_FLAG_POINTSTREAM) != 0) {
        trig->sub_slot_idx = (u8)render_helper_30(
            jfgPartDefAsS32Ptr(part_def),
            jfgPartTrigDefAsS32Ptr(trig_def),
            trig
        );
    }

    trig->flags_04 |= JFG_TRIG_INST_FLAG_ACTIVE;
    owner->active_trigger_count = (s16)(owner->active_trigger_count + 1);
}

s8 render_helper_30(s32 *part_def_raw, s32 *trig_def_raw, OpaquePtr trig_raw) {
    const JfgParticleDef *part_def = jfgPartS32PtrAsPartDef(part_def_raw);
    const JfgPartTriggerDef *trig_def = jfgPartS32PtrAsTrigDef(trig_def_raw);
    JfgPointStream *streams;
    JfgPointStream *stream;
    const JfgPointStreamInitEntry *init_entries;
    u32 sample_idx;
    s32 slot_idx = (s32)JFG_PART_NO_SLOT;
    s32 i;

    if (pointstreams == NULL) {
        return (s8)JFG_PART_NO_SLOT;
    }

    streams = jfgPartPointStreams();
    for (i = 0; i < maxpointstreams; i++) {
        if ((streams[i].trigger_inst == trig_raw) && (streams[i].state == JFG_STREAM_STATE_RELEASING)) {
            streams[i].state = JFG_STREAM_STATE_ACTIVE;
            return (s8)i;
        }
    }

    for (i = 0; i < maxpointstreams; i++) {
        if (streams[i].state == JFG_STREAM_STATE_FREE) {
            slot_idx = i;
            break;
        }
    }

    if (slot_idx == (s32)JFG_PART_NO_SLOT) {
        return (s8)slot_idx;
    }

    stream = &streams[slot_idx];
    stream->state = JFG_STREAM_STATE_ACTIVE;
    stream->sample_count = (u32)part_def->packed_count_05 >> 4;
    init_entries = jfgPartPointStreamInitTable()[stream->sample_count];

    for (sample_idx = 0; sample_idx < stream->sample_count; sample_idx++) {
        stream->samples[sample_idx].sample_flags_00 = init_entries[sample_idx].sample_flags_00;
        stream->samples[sample_idx].param_08 = 0.0f;
        stream->samples[sample_idx].param_04 = init_entries[sample_idx].param_04;
    }

    stream->part_flags = part_def->flags_00;
    stream->trig_flags = trig_def->flags_00;

    if (part_def->tex_id == -1) {
        stream->tex_ptr = NULL;
        stream->tex_param = 0;
        stream->tex_frame = 0.0f;
    } else {
        JfgPartTexture *tex = texLoadTexture(part_def->tex_id);
        s32 frame_count;

        stream->tex_ptr = tex;
        stream->tex_param = part_def->tex_param_08;
        frame_count = (s32)(tex->frame_count_packed >> 8);
        if ((trig_def->flags_00 & JFG_TRIG_DEF_FLAG_RAND_FRAME) != 0) {
            stream->tex_frame = (f32)mathRnd(0, frame_count - 1);
        } else if (jfgPartIsStreamReverseMode(stream->part_flags)) {
            stream->tex_frame = (f32)frame_count - gEngineDataVar_832;
        } else {
            stream->tex_frame = 0.0f;
        }
    }

    stream->trigger_inst = trig_raw;
    return (s8)slot_idx;
}

s8 render_helper_31(s32 *part_def_raw, s32 *trig_def_raw) {
    const JfgParticleDef *part_def = jfgPartS32PtrAsPartDef(part_def_raw);
    const JfgPartTriggerDef *trig_def = jfgPartS32PtrAsTrigDef(trig_def_raw);
    JfgLineEffect *line_arr;
    JfgLineEffect *line;
    s32 slot_idx = (s32)JFG_PART_NO_SLOT;
    s32 i;

    if (lines == NULL) {
        return (s8)JFG_PART_NO_SLOT;
    }

    line_arr = jfgPartLines();
    for (i = 0; i < maxlines; i++) {
        if (line_arr[i].state == JFG_STREAM_STATE_FREE) {
            line_arr[i].state = JFG_STREAM_STATE_ACTIVE;
            line_arr[i].trig_def = trig_def;
            line_arr[i].line_state_130 = 0;
            slot_idx = i;
            break;
        }
    }

    if (slot_idx == (s32)JFG_PART_NO_SLOT) {
        return (s8)slot_idx;
    }

    line = &line_arr[slot_idx];
    line->part_flags = part_def->flags_00;
    line->trig_flags = trig_def->flags_00;

    if (part_def->tex_id == -1) {
        line->tex_ptr = NULL;
        line->tex_param = 0;
        line->tex_frame = 0.0f;
    } else {
        JfgPartTexture *tex = texLoadTexture(part_def->tex_id);
        s32 frame_count;

        line->tex_ptr = tex;
        line->tex_param = part_def->tex_param_08;
        frame_count = (s32)(tex->frame_count_packed >> 8);
        if ((trig_def->flags_00 & JFG_TRIG_DEF_FLAG_RAND_FRAME) != 0) {
            line->tex_frame = (f32)mathRnd(0, frame_count - 1);
        } else if (jfgPartIsStreamReverseMode(line->part_flags)) {
            line->tex_frame = (f32)frame_count - gEngineDataVar_833;
        } else {
            line->tex_frame = 0.0f;
        }
    }

    return (s8)slot_idx;
}

void render_helper_32(OpaquePtr owner_raw, s32 trig_index) {
    JfgPartObject *owner = owner_raw;
    JfgPartTriggerInst *trig = &owner->triggers[trig_index];

    trig->flags_04 &= ~JFG_TRIG_INST_FLAG_ACTIVE;
    owner->active_trigger_count = (s16)(owner->active_trigger_count - 1);

    if ((trig->flags_04 & JFG_TRIG_INST_FLAG_LINE) != 0) {
        u8 line_idx = trig->sub_slot_idx;
        trig->sub_slot_idx = JFG_PART_NO_SLOT;
        jfgPartLines()[line_idx].state = JFG_STREAM_STATE_RELEASING;
        return;
    }

    if ((trig->flags_04 & JFG_TRIG_INST_FLAG_POINTSTREAM) != 0) {
        u8 stream_idx = trig->sub_slot_idx;
        trig->sub_slot_idx = JFG_PART_NO_SLOT;
        jfgPartPointStreams()[stream_idx].state = JFG_STREAM_STATE_RELEASING;
    }
}

void partObjFreeTriggers(OpaquePtr owner_raw) {
    JfgPartObject *owner = owner_raw;
    const JfgPartObjTypeInfo *type_info = owner->type_info;
    s32 count;
    s32 i;

    if (type_info->kind_1C == JFG_PART_OBJ_KIND_SPECIAL) {
        count = (s32)owner->state_68->alt_info->trigger_count_30;
    } else {
        count = (s32)type_info->trigger_count;
    }

    for (i = 0; i < count; i++) {
        if ((owner->triggers[i].flags_04 & JFG_TRIG_INST_FLAG_ACTIVE) != 0) {
            render_helper_32(owner_raw, i);
        }
    }
}

void partAdjustScaling(f32 scale) {
    gEngineDataVar_392 = scale;
}

void partUpdateTriggers(OpaquePtr owner_raw, s32 dt) {
    JfgPartObject *owner = owner_raw;
    u32 mask = owner->active_trigger_mask;
    s32 count;
    s32 i;

    if (owner->obj_type == JFG_PART_OBJ_KIND_SPECIAL) {
        count = (s32)owner->state_68->alt_info->trigger_count_30;
    } else {
        count = (s32)owner->type_info->trigger_count;
    }

    for (i = 0; i < count; i++, mask >>= 1) {
        JfgPartTriggerInst *trig = &owner->triggers[i];

        if ((mask & 1U) != 0U) {
            if ((trig->flags_04 & JFG_TRIG_INST_FLAG_ACTIVE) == 0) {
                render_helper_29(owner_raw, i);
                trig = &owner->triggers[i];
            }

            if ((trig->flags_04 & JFG_TRIG_INST_FLAG_LINE) != 0) {
                trig->timer = (s16)(trig->timer + dt);
                render_helper_33(owner_raw, trig);
            } else if ((trig->flags_04 & JFG_TRIG_INST_FLAG_POINTSTREAM) != 0) {
                trig->timer = (s16)(trig->timer + dt);
                render_helper_33(owner_raw, trig);
            } else {
                trig->timer = (s16)(trig->timer + dt);
                if (trig->timer >= trig->def->emit_interval) {
                    render_helper_33(owner_raw, trig);
                }
            }
        } else if ((trig->flags_04 & JFG_TRIG_INST_FLAG_ACTIVE) != 0) {
            render_helper_32(owner_raw, i);
        }
    }

    gEngineDataVar_392 = 0.0f;
}

void render_helper_33(OpaquePtr owner_raw, OpaquePtr trig_raw) {
    JfgPartTriggerInst *trig = trig_raw;
    const JfgPartTriggerDef *def = trig->def;

    if ((trig->flags_04 & JFG_TRIG_INST_FLAG_LINE) != 0) {
        if (trig->timer >= def->emit_interval) {
            trig->timer = (s16)(trig->timer - def->emit_interval);
            render_helper_40(owner_raw, trig_raw);
        }
        return;
    }

    if ((trig->flags_04 & JFG_TRIG_INST_FLAG_POINTSTREAM) != 0) {
        if (trig->timer >= def->emit_interval) {
            trig->timer = (s16)(trig->timer - def->emit_interval);
            /* Note: game_api.h omits $a0 (owner_raw) and types single param as trig_raw ($a1). */
            render_helper_46(trig_raw);
        }
        return;
    }

    while (trig->timer >= def->emit_interval) {
        s32 i;

        trig->timer = (s16)(trig->timer - def->emit_interval);
        for (i = 0; i < (s32)def->emit_count; i++) {
            JfgParticle *part = render_helper_36(owner_raw, trig_raw, -1);

            if (part != NULL) {
                if (trig->timer != 0) {
                    part->vel.x -= gEngineStateVar_474;
                    part->vel.y -= gEngineStateVar_475;
                    part->vel.z -= gEngineStateVar_476;
                    render_helper_39(part, (s32)trig->timer);
                    part->vel.x += gEngineStateVar_474;
                    part->vel.y += gEngineStateVar_475;
                    part->vel.z += gEngineStateVar_476;
                }
                part->flags_50 |= JFG_PART_FLAG_EMITTED_STEP;
            }
        }
    }
}
