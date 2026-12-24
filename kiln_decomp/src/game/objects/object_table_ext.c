/* Object asset cleanup, sub-object/sprite attachment setup, and polylist stub helpers. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave4b_objects_b07.h"

void objects_helper_3(s32 * obj_raw, s32 count, s32 asset_kind) {
    OpaquePtr raw = obj_raw;
    JfgTableObject *obj = raw;
    s32 i;

    if (asset_kind == JFG_OBJ_ASSET_KIND_MODEL) {
        for (i = 0; i < count; i++) {
            if (obj->models[i] != NULL) {
                modFreeModel(obj->models[i]);
            }
        }
    } else if (asset_kind == JFG_OBJ_ASSET_KIND_TEXTURE) {
        for (i = 0; i < count; i++) {
            if (obj->models[i] != NULL) {
                texFreeTexture(obj->models[i]);
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (obj->models[i] != NULL) {
                texFreeSprite(obj->models[i]);
            }
        }
    }
}

s32 objects_helper_4(s32 * obj_raw) {
    OpaquePtr raw = obj_raw;
    JfgTableObject *obj = raw;
    Wave4bObjectsJfgObjDef *def = obj->obj_def;
    JfgSubObjGroup *sub_group = NULL;
    JfgObjSprite *sprite_entries = NULL;
    s32 failed = 0;
    s32 sprite_count;
    s32 i;

    if ((def->sub_obj_count > 0) && (def->sub_obj_count < JFG_OBJDEF_MAX_SUB_OBJECTS)) {
        sub_group = obj->sub_obj_group;
        sub_group->count = (s32)def->sub_obj_count;
        for (i = 0; i < sub_group->count; i++) {
            OpaquePtr sub_raw = objects_helper_11(obj->obj_def->sub_obj_ids[i]);
            JfgTableObject *sub_obj = sub_raw;

            if (sub_obj != NULL) {
                sub_obj->scale *= obj->scale;
            }
            sub_group->entries[i] = sub_obj;
            if (sub_obj == NULL) {
                failed = 1;
            }
        }
        sub_group->param_2C = obj->obj_def->reloc_38;
        def = obj->obj_def;
    }

    obj->sprite_count = def->sprite_count;
    sprite_count = (s32)(u8)def->sprite_count;
    if ((sprite_count > 0) && (def->sprite_count < JFG_OBJDEF_MAX_SPRITES)) {
        JfgObjSpriteDef *sprite_defs = def->sprite_defs;

        sprite_entries = obj->sprites;
        for (i = 0; i < (s32)(u8)obj->sprite_count; i++) {
            JfgObjSprite *entry = &sprite_entries[i];
            JfgObjSpriteDef *sdef = &sprite_defs[i];
            OpaquePtr spr_raw = texLoadSprite((s32)sdef->sprite_id, 1);
            JfgSpriteHeader *spr = spr_raw;
            u32 flags = sdef->flags;
            u8 frame_count = (spr != NULL) ? spr->frame_count : 0U;
            u32 ref_idx = (flags >> JFG_OBJ_SPRITE_REF_SHIFT) & JFG_OBJ_SPRITE_FIELD_MASK;
            u32 frame_off = (flags >> JFG_OBJ_SPRITE_OFF_SHIFT) & JFG_OBJ_SPRITE_FIELD_MASK;
            f32 cur_frame;
            f32 max_frames;

            entry->sprite = spr;
            entry->param_04 = sdef->param_02;
            entry->flags = flags;
            entry->scale = ((f32)sdef->scale_raw / JFG_OBJ_SPRITE_SCALE_DIVISOR) * obj->scale;
            entry->param_05 = sdef->param_03;

            if ((flags & JFG_OBJ_SPRITE_RAND_FRAME_BIT) != 0U) {
                entry->frame = (f32)mathRnd(0, (s32)frame_count);
            } else if ((flags & JFG_OBJ_SPRITE_ADD_FRAME_BIT) != 0U) {
                entry->frame = obj->sprites[ref_idx].frame + (f32)frame_off;
            } else if ((flags & JFG_OBJ_SPRITE_SUB_FRAME_BIT) != 0U) {
                entry->frame = obj->sprites[ref_idx].frame - (f32)frame_off;
            }

            cur_frame = entry->frame;
            max_frames = (f32)frame_count;
            if (max_frames < cur_frame) {
                entry->frame = cur_frame - max_frames;
            } else if (cur_frame < 0.0f) {
                entry->frame = cur_frame + max_frames;
            }

            if (entry->sprite == NULL) {
                failed = 1;
            }
        }
    }

    if (failed != 0) {
        if (sub_group != NULL) {
            for (i = 0; i < sub_group->count; i++) {
                JfgTableObject *sub_obj = sub_group->entries[i];

                if (sub_obj != NULL) {
                    Wave4bObjectsJfgObjDef *sub_def = sub_obj->obj_def;

                    objects_helper_3(jfgObjAsS32Handle(sub_obj), (s32)sub_def->asset_count, (s32)sub_def->asset_kind);
                    objFreeObjdef(sub_obj->def_id);
                    /* TODO: binary passes sub_obj in $a0; game_api.h types mmFree(void). */
                    mmFree();
                }
            }
            sub_group->param_2C = NULL;
        }

        if (sprite_entries != NULL) {
            for (i = 0; i < (s32)(u8)obj->sprite_count; i++) {
                /* Matches binary: inspects and clears slot 0 pointer per iteration without advancing stride. */
                if (sprite_entries[0].sprite != NULL) {
                    texFreeSprite(sprite_entries[0].sprite);
                    sprite_entries[0].sprite = NULL;
                }
            }
        }
    }

    return failed;
}

s32 trackMakePolylistReturn0(void) {
    return 0;
}

s32 trackMakePolylistEpilogue(OpaquePtr polylist_ctx, s32 flags) {
    (void)polylist_ctx;
    (void)flags;
    return 1;
}
