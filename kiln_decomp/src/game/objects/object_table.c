/* Object table lifecycle, closest-object queries, objdef cache, PAL timing, and squad-type lookup. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b07.h"

void objFreeAll(void) {
    s32 obj_count;
    s32 noadd_count;
    JfgTableObject **noadd_list = jfgGetNoAddObjList();
    s32 i;

    gEngineStateVar_93 = NULL;
    objDoFrees();

    obj_count = gEngineStateVar_73;
    for (i = 0; i < obj_count; i++) {
        objects_helper_12(ObjList[i], 1);
    }

    noadd_count = gEngineStateVar_75;
    for (i = 0; i < noadd_count; i++) {
        JfgTableObject *obj = noadd_list[i];

        if (obj->obj_type == JFG_OBJ_TYPE_VEHICLE_24) {
            objects_helper_12(obj, 1);
        }
    }

    gEngineStateVar_91 = 0;
    gEngineStateVar_73 = 0;
    gEngineStateVar_74 = 0;
    resetVars();
    /* TODO: binary passes &gEngineStateVar_89[0] and [1] in $a0; game_api.h types mmFree(void). */
    mmFree();
    mmFree();
}

s32 * objGetClosestControlType(f32 x, f32 y, f32 z, s32 control_type) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 target_type = control_type & 0xFF;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    f32 best_dist_sq = gEngineDataVar_579;
    JfgTableObject *closest = NULL;
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        OpaquePtr obj_raw = obj_list[idx];
        JfgTableObject *obj = obj_raw;
        f32 dist_sq;

        if (obj->queued_for_removal != 0U) {
            continue;
        }
        if (obj == gEngineDataVar_38) {
            continue;
        }
        if (target_type != (s32)obj->obj_type) {
            continue;
        }
        if ((target_type == JFG_OBJ_TYPE_VEHICLE_24) && ((*obj->state_ptr & JFG_OBJ_VEHICLE_SKIP_FLAG) != 0)) {
            continue;
        }

        dist_sq = GetRangeSquared(obj->pos.x, obj->pos.y, obj->pos.z, x, y, z);
        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            closest = obj;
        }
    }

    return jfgObjAsS32Handle(closest);
}

s32 * objGetClosestClass(f32 x, f32 y, f32 z, s32 obj_class) {
    s32 start_idx = 0;
    s32 end_idx = 0;
    s32 target_class = obj_class & 0xFF;
    BytePtr *obj_list = objGetObjList(&start_idx, &end_idx);
    f32 best_dist_sq = gEngineDataVar_580;
    JfgTableObject *closest = NULL;
    s32 idx;

    for (idx = start_idx; idx < end_idx; idx++) {
        OpaquePtr obj_raw = obj_list[idx];
        JfgTableObject *obj = obj_raw;
        f32 dist_sq;

        if (obj->queued_for_removal != 0U) {
            continue;
        }
        if (obj == gEngineDataVar_38) {
            continue;
        }
        if (target_class != (s32)obj->obj_def->obj_class) {
            continue;
        }

        dist_sq = GetRangeSquared(obj->pos.x, obj->pos.y, obj->pos.z, x, y, z);
        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            closest = obj;
        }
    }

    return jfgObjAsS32Handle(closest);
}

void objSetObjRegionOverflow(s8 overflow) {
    gEngineDataVar_39 = overflow;
}

s32 * objGetObjdef(s16 def_id) {
    u16 *ref_counts = jfgGetObjDefRefCounts();
    Wave4bObjectsJfgObjDef **def_list = jfgGetObjDefList();
    const s32 *rom_tab = jfgGetRomTab();
    s32 rom_start;
    s32 rom_size;
    Wave4bObjectsJfgObjDef *def;
    s32 extra_count;
    s32 i;

    if (ref_counts[def_id] != 0U) {
        ref_counts[def_id] += 1U;
        return jfgObjDefAsS32Handle(def_list[def_id]);
    }

    rom_start = rom_tab[def_id];
    rom_size = rom_tab[def_id + 1] - rom_start;
    def = jfgAllocObjRegion(rom_size);
    if ((def == NULL) && (gEngineDataVar_39 != 0)) {
        def = mmAlloc(rom_size, JFG_OBJ_ALLOC_FALLBACK_TAG);
    }
    if (def == NULL) {
        return NULL;
    }

    jfgRomLoadObjDef(def, rom_start, rom_size);

    def->reloc_48 = jfgRelocateDefOffset(def, def->reloc_48);
    def->reloc_4C = jfgRelocateDefOffset(def, def->reloc_4C);
    def->reloc_40 = jfgRelocateDefOffset(def, def->reloc_40);
    def->reloc_B0 = jfgRelocateDefOffset(def, def->reloc_B0);
    def->sub_obj_ids = jfgRelocateDefOffset(def, def->sub_obj_ids);
    def->reloc_38 = jfgRelocateDefOffset(def, def->reloc_38);
    def->sprite_defs = jfgRelocateDefOffset(def, def->sprite_defs);
    def->model_ids = jfgRelocateDefOffset(def, def->model_ids);
    def->extra_asset_ids = jfgRelocateDefOffset(def, def->extra_asset_ids);
    def->extra_asset_ptrs = jfgRelocateDefOffset(def, def->extra_asset_ptrs);
    def->reloc_50 = jfgRelocateDefOffset(def, def->reloc_50);
    if (def->extra_D0 != NULL) {
        def->extra_D0 = jfgRelocateDefOffset(def, def->extra_D0);
    }

    extra_count = (s32)def->extra_asset_count;
    for (i = 0; i < extra_count; i++) {
        u16 asset_id = def->extra_asset_ids[i];

        if ((asset_id & JFG_OBJDEF_ASSET_TEX_MASK) == JFG_OBJDEF_ASSET_TEX_MASK) {
            def->extra_asset_ptrs[i] = texLoadTexture((s32)(asset_id & JFG_OBJDEF_ASSET_ID_MASK));
        } else if ((asset_id & JFG_OBJDEF_ASSET_SPRITE_MASK) != 0U) {
            def->extra_asset_ptrs[i] = texLoadSprite((s32)(asset_id & JFG_OBJDEF_ASSET_ID_MASK), 1);
        } else {
            def->extra_asset_ptrs[i] = modLoadModel((s32)asset_id, 0);
        }
    }

    if (def->anim_event_id != -1) {
        def->anim_events = modLoadAnimEvents(def->anim_event_id);
    } else {
        def->anim_events = NULL;
    }

    def_list[def_id] = def;
    ref_counts[def_id] = 1U;
    return jfgObjDefAsS32Handle(def);
}

void objFreeObjdef(s16 def_id) {
    u16 *ref_counts = jfgGetObjDefRefCounts();
    Wave4bObjectsJfgObjDef **def_list = jfgGetObjDefList();

    if (ref_counts[def_id] == 0U) {
        return;
    }

    ref_counts[def_id] -= 1U;
    if (ref_counts[def_id] == 0U) {
        Wave4bObjectsJfgObjDef *def = def_list[def_id];
        s32 extra_count = (s32)def->extra_asset_count;
        s32 i;

        for (i = 0; i < extra_count; i++) {
            u16 asset_id = def->extra_asset_ids[i];
            OpaquePtr asset_ptr = def->extra_asset_ptrs[i];

            if ((asset_id & JFG_OBJDEF_ASSET_TEX_MASK) == JFG_OBJDEF_ASSET_TEX_MASK) {
                texFreeTexture(asset_ptr);
            } else if ((asset_id & JFG_OBJDEF_ASSET_SPRITE_MASK) != 0U) {
                texFreeSprite(asset_ptr);
            } else {
                modFreeModel(asset_ptr);
            }
        }

        if (def->anim_events != NULL) {
            modFreeAnimEvents(def->anim_events);
        }

        /* TODO: binary passes def in $a0; game_api.h types mmFree(void). */
        mmFree();
    }
}

s32 objTvTimes(s32 frames) {
    if ((gOsTvType != 0U) || (frames < 0)) {
        return frames;
    }
    return (frames * JFG_OBJ_TV_PAL_NUM) / JFG_OBJ_TV_PAL_DEN;
}

s32 objects_helper_1(s16 obj_type) {
    static const s16 squad_obj_types[] = {
        0x0029, 0x002A, 0x002B, 0x002D, 0x0054, 0x0149, 0x0150, 0x0151,
        0x0152, 0x0153, 0x0166, 0x005F, 0x0067, 0x00DF, 0x00E0, 0x00E1,
        0x0078, 0x008C, 0x0083, 0x0066, 0x011C, 0x011D, 0x011E, 0x011F,
        0x0120, 0x0070, 0x0090, 0x00A5, 0x0097, 0x0157, 0x0068, 0x006D,
        0x00BE, 0x00BD, 0x0269, 0x00EE, 0x00EF, 0x008D, 0x0099, 0x009C,
        0x012F, 0x00E6, 0x00F2, 0x00F3, 0x0121, 0x00F1, 0x00F5, 0x00F6,
        0x0122, 0x0143, 0x0144, 0x0112, 0x01E5
    };
    s32 i;

    for (i = 0; i < (s32)ARRAY_COUNT(squad_obj_types); i++) {
        if (obj_type == squad_obj_types[i]) {
            return 1;
        }
    }
    return 0;
}
