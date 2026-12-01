/* Particle library allocation/setup and model collision-hull initialization entry points. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b34.h"

void partSetupLib(
    s32 tri_count,
    s32 rect_count,
    s32 point_count,
    s32 line_count,
    s32 stream_count,
    s32 extra_count,
    s32 trigger_count
) {
    s32 total_verts;
    JfgPartB34Vtx *vtx_buf;
    JfgPartB34TrigSlot *trig_slots;
    s32 i;

    partFreeLib();

    if (tri_count < 0) {
        tri_count = JFG_PART_DEFAULT_TRIS;
    }
    if (rect_count < 0) {
        rect_count = JFG_PART_DEFAULT_RECTS;
    }
    if (point_count < 0) {
        point_count = JFG_PART_DEFAULT_POINTS;
    }
    if (extra_count < 0) {
        extra_count = JFG_PART_DEFAULT_EXTRAS;
    }
    if (line_count < 0) {
        line_count = JFG_PART_DEFAULT_LINES;
    }
    if (stream_count < 0) {
        stream_count = JFG_PART_DEFAULT_STREAMS;
    }
    if (trigger_count < 0) {
        trigger_count = JFG_PART_DEFAULT_TRIGGERS;
    }

    total_verts = (tri_count * 3) +
                  (rect_count * 4) +
                  point_count +
                  (line_count * 0x12) +
                  (stream_count * 0x78);

    maxlines = line_count;
    maxpointstreams = stream_count;

    vtx_buf = jfgB34AllocPartVertices(total_verts);
    jfgB34SetPartVertexBuffers(vtx_buf, total_verts);

    jfgB34SetPartList(0, partsetuplib_step_2(&trivlut, &tripartpolys, 3, 1, tri_count));
    jfgB34SetPartList(1, partsetuplib_step_2(&rectvlut, &rectpartpolys, 4, 2, rect_count));
    jfgB34SetPartList(2, partsetuplib_step_2(NULL, NULL, 0, 0, point_count));
    jfgB34SetPartList(3, partsetuplib_step_2(NULL, NULL, 0, 0, extra_count));

    pointstreams = jfgB34S32ToBytePtrPtr(partsetuplib_step_4(stream_count));
    lines = jfgB34S32ToS16(partsetuplib_step_3(maxlines));
    partsetuplib_step_1();

    if (partgraphics == NULL) {
        const s16 *rom_table = jfgB34LoadPartLibTable();
        OpaquePtr *graphics_table;
        s32 count = 0;

        while (rom_table[count] != JFG_PART_LIB_END_MARKER) {
            count += 1;
        }
        partlistsize = count;
        graphics_table = jfgB34AllocPartGraphics(count);

        for (i = 0; i < partlistsize; i++) {
            s16 entry = rom_table[i];

            switch (entry & JFG_PART_TYPE_MASK) {
            case JFG_PART_TYPE_SPRITE:
                graphics_table[i] = texLoadSprite(entry & JFG_PART_ID_MASK, 1);
                break;
            case JFG_PART_TYPE_TEXTURE:
                graphics_table[i] = texLoadTexture(entry & JFG_PART_ID_MASK);
                break;
            case JFG_PART_TYPE_MODEL:
                graphics_table[i] = modLoadModel(entry, 0);
                break;
            default:
                break;
            }
        }

        /* TODO: binary passes rom_table in $a0; game_api.h types mmFree(void). */
        mmFree();
    }

    trig_slots = jfgB34AllocTrigBuffers(trigger_count);
    for (i = 0; i < trigger_count; i++) {
        trig_slots[i].active = 0U;
    }
    maxchildtriggerparticles = trigger_count;
}

s32 *partsetuplib_step_2(s32 *vlut, s32 *polys, s32 verts_per_part, s32 poly_flag, s32 capacity) {
    s32 mask_words = capacity >> 5;
    s32 rem_bits = capacity & 0x1F;
    s32 entries_bytes;
    s32 aligned_offset;
    BytePtr base;
    JfgPartB34ListHeader *list;
    s32 i;

    if (rem_bits != 0) {
        mask_words += 1;
    }

    entries_bytes = (capacity * JFG_PART_ENTRY_STRIDE) + JFG_PART_LIST_HDR_SIZE;
    aligned_offset = (entries_bytes - (entries_bytes & 3)) + 4;

    base = jfgB34AllocListBuffer(aligned_offset + (mask_words * 4));
    list = jfgB34ListFromBytes(base);

    list->capacity = capacity;
    list->free_mask = jfgB34U32FromBytes(base + aligned_offset);
    list->entries = jfgB34EntriesFromBytes(base + JFG_PART_LIST_HDR_SIZE);
    list->last_mask_idx = mask_words - 1;
    list->alloc_hint = 0;
    list->active_count = 0;
    list->poly_flag = poly_flag;
    list->verts_per_part = verts_per_part;
    list->vlut = vlut;

    if (polys != NULL) {
        BytePtr polys_bytes = jfgB34S32ToBytes(polys);
        s32 poly_stride = (0x18 / verts_per_part) * poly_flag;

        if (poly_stride > JFG_PART_POLY_STRIDE_CAP) {
            poly_stride = JFG_PART_POLY_STRIDE_CAP;
        }
        list->polys_base = polys;
        list->polys_buf0 = polys_bytes + (poly_stride * 0x10);
        list->polys_buf1 = polys_bytes + (poly_stride * 0x20);
    } else {
        list->polys_base = NULL;
        list->polys_buf0 = NULL;
        list->polys_buf1 = NULL;
    }

    for (i = 0; i < capacity; i++) {
        list->entries[i].graphic = NULL;
        list->entries[i].list_type = JFG_PART_ENTRY_INACTIVE_TYPE;
    }

    for (i = 0; i <= list->last_mask_idx; i++) {
        list->free_mask[i] = 0xFFFFFFFFU;
    }

    if (rem_bits != 0) {
        u32 bit = 1U;

        list->free_mask[list->last_mask_idx] = 0U;
        for (i = 0; i < rem_bits; i++) {
            list->free_mask[list->last_mask_idx] |= bit;
            bit <<= 1;
        }
    }

    return jfgB34ListToS32(list);
}

s32 *partsetuplib_step_3(s32 count) {
    JfgPartB34LineState *line_buf = jfgB34AllocLineStates(count);
    s32 i;

    for (i = 0; i < count; i++) {
        s32 seg_idx;

        line_buf[i].count = 0;
        line_buf[i].active = 0U;
        for (seg_idx = 0; seg_idx < JFG_PART_LINE_SEG_COUNT; seg_idx++) {
            line_buf[i].segments[seg_idx] = &line_buf[i].seg_pool[seg_idx];
        }
    }

    return jfgB34LinesToS32(line_buf);
}

s32 *partsetuplib_step_4(s32 count) {
    JfgPartB34StreamState *stream_buf = jfgB34AllocStreamStates(count);
    s32 i;

    for (i = 0; i < count; i++) {
        s32 slot_idx;

        stream_buf[i].count = 0;
        stream_buf[i].active = 0U;
        for (slot_idx = 0; slot_idx < JFG_PART_STREAM_SLOT_COUNT; slot_idx++) {
            stream_buf[i].particles[slot_idx] = NULL;
        }
    }

    jfgB34SetPartList(4, partsetuplib_step_2(NULL, NULL, 0, 0, count * JFG_PART_STREAM_SLOT_COUNT));
    return jfgB34StreamsToS32(stream_buf);
}

void modPhitInit(OpaquePtr obj_raw, s32 flags) {
    JfgPhitActorObj *obj = obj_raw;
    JfgPhitObjDef *obj_def = obj->obj_def;
    s8 active_part = obj_def->active_part_idx;
    s32 part_idx;

    if (active_part >= 0) {
        JfgPhitModelPart *part = obj->parts[active_part];
        JfgPhitModelData *model = part->model;
        BytePtr *phit_slot = ((flags & JFG_PHIT_INIT_INSTANCED_FLAG) != 0) ? &part->phit_inst : &model->phit_data;

        modphitinit_step_1(jfgB34PhitModelPartToRaw(part), model, phit_slot);
        return;
    }

    for (part_idx = 0; part_idx < obj->obj_def->num_parts; part_idx++) {
        JfgPhitModelPart *part = obj->parts[part_idx];
        JfgPhitModelData *model = part->model;
        BytePtr *phit_slot = ((flags & JFG_PHIT_INIT_INSTANCED_FLAG) != 0) ? &part->phit_inst : &model->phit_data;

        modphitinit_step_1(jfgB34PhitModelPartToRaw(part), model, phit_slot);
    }
}

void modphitinit_step_1(BytePtr *model_part_raw, OpaquePtr model_raw, BytePtr *phit_slot) {
    JfgPhitModelData *model = model_raw;
    JfgPhitHeader *phit;
    BytePtr base;
    BytePtr tris_end;
    BytePtr flags_end;
    JfgPhitPlane *planes_ptr;
    s32 exact_bytes;
    s32 prev_delay;

    if ((model->has_bones != 0) || (*phit_slot != NULL)) {
        return;
    }

    phit = jfgB34AllocPhitScratch();
    if (phit == NULL) {
        return;
    }

    memset(phit, 0, JFG_PHIT_SCRATCH_BYTES);
    base = jfgB34PhitHeaderToBytes(phit);
    *phit_slot = base;

    phit->tris = jfgB34PhitTrisFromBytes(base + JFG_PHIT_HEADER_SIZE);
    tris_end = base + JFG_PHIT_HEADER_SIZE + (model->num_tris * (s32)sizeof(JfgPhitTri));
    phit->tri_grid_masks = jfgB34Align4U32(tris_end);
    phit->tri_flags = jfgB34U32EndBytes(phit->tri_grid_masks, model->num_tris);
    flags_end = phit->tri_flags + model->num_tris;
    planes_ptr = jfgB34Align4Planes(flags_end);

    modphitinit_step_3(model_part_raw, model_raw, jfgB34PhitHeaderToS16(phit));

    phit->planes = planes_ptr;
    exact_bytes = (s32)(jfgB34PlanesEndBytes(planes_ptr, phit->num_face_planes + phit->num_edge_planes) - base);
    if (exact_bytes >= (JFG_PHIT_SCRATCH_BYTES + 1)) {
        /* TODO: binary passes *phit_slot in $a0; game_api.h types mmFree(void). */
        mmFree();
        *phit_slot = NULL;
        return;
    }

    prev_delay = mmGetDelay();
    mmSetDelay(0);
    /* TODO: binary passes phit in $a0; game_api.h types mmFree(void). */
    mmFree();
    jfgB34PhitReallocExact(phit, exact_bytes);
    mmSetDelay(prev_delay);

    modphitinit_step_2(model_part_raw, model_raw, jfgB34PhitHeaderToS16(phit));
    modphitinit_step_6(model_part_raw, model_raw, jfgB34PhitHeaderToS16(phit));
}
