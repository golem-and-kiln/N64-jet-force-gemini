/* Animated sequence weapon fire, muzzle flash, debris emission, captions, and motion-blur lifecycle. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b03.h"

void animseqFireBullet(
    OpaquePtr obj_raw,
    s32 bone_idx,
    s32 bullet_type,
    s32 speed,
    s32 yaw,
    s32 pitch,
    s32 fire_flags
) {
    JfgAnimseqActor *actor = obj_raw;
    Wave8ModsObjectsJfgAnimseqModelInst *model_inst = actor->model_insts_6C[actor->model_idx_3A];
    JfgAnimseqBulletSetup bullet_setup;
    JfgAnimseqMuzzleSetup muzzle_setup;
    JfgAnimseqSpawnedObj *spawned = NULL;

    if (model_inst == NULL) {
        return;
    }

    memset(&bullet_setup, 0, sizeof(bullet_setup));
    memset(&muzzle_setup, 0, sizeof(muzzle_setup));

    bullet_setup.type_id = JFG_ANIMSEQ_BULLET_TYPE_ID;
    bullet_setup.sub_type = JFG_ANIMSEQ_BULLET_SUBTYPE;
    bullet_setup.reserved_03 = 0;

    if (actor->obj_type_48 == JFG_ANIMSEQ_ACTOR_SPECIAL_TYPE) {
        const JfgAnimseqExtraBonePos *extra = actor->extra_68;

        bullet_setup.pos_x = (s16)(s32)extra->bone_pos_40.x;
        bullet_setup.pos_y = (s16)(s32)extra->bone_pos_40.y;
        bullet_setup.pos_z = (s16)(s32)extra->bone_pos_40.z;
    } else if (bone_idx < (s32)model_inst->model_data_00->attach_count_2D) {
        const Vec3f *attach = &model_inst->attach_points_68[bone_idx];

        bullet_setup.pos_x = (s16)(s32)attach->x;
        bullet_setup.pos_y = (s16)(s32)attach->y;
        bullet_setup.pos_z = (s16)(s32)attach->z;
    } else {
        bullet_setup.pos_x = (s16)(s32)actor->pos.x;
        bullet_setup.pos_y = (s16)(s32)actor->pos.y;
        bullet_setup.pos_z = (s16)(s32)actor->pos.z;
    }

    bullet_setup.bullet_type = (s8)bullet_type;
    bullet_setup.flags_byte = (s8)fire_flags;
    bullet_setup.yaw = (s16)yaw;
    bullet_setup.pitch = (s16)pitch;
    bullet_setup.zero_10 = 0;
    bullet_setup.zero_11 = 0;
    bullet_setup.zero_12 = 0;
    bullet_setup.owner_flag_13 = -1;
    bullet_setup.speed = (f32)speed;
    bullet_setup.owner = actor;
    bullet_setup.zero_1C = 0;
    bullet_setup.zero_20 = 0;

    spawned = jfgB03SetupObject(&bullet_setup);
    if (spawned != NULL) {
        spawned->state_3C = 0;
    }

    muzzle_setup.type_id = JFG_ANIMSEQ_MUZZLE_TYPE_ID;
    muzzle_setup.sub_type = JFG_ANIMSEQ_MUZZLE_SUBTYPE;
    muzzle_setup.pos_x = bullet_setup.pos_x;
    muzzle_setup.pos_y = bullet_setup.pos_y;
    muzzle_setup.pos_z = bullet_setup.pos_z;
    muzzle_setup.bone_idx = (s8)bone_idx;
    muzzle_setup.flash_mode = ((actor->obj_type_48 != JFG_ANIMSEQ_ACTOR_SPECIAL_TYPE) || (bullet_type == 1))
                                  ? JFG_ANIMSEQ_MUZZLE_MODE_NONE
                                  : JFG_ANIMSEQ_MUZZLE_MODE_ALT;

    spawned = jfgB03SetupObject(&muzzle_setup);
    if (spawned != NULL) {
        spawned->state_3C = 0;
        spawned->owner_88 = actor;
        spawned->active_8C = 1;
    }
}

void animseqMuzzleFlash(s32 dl_ptr_word, s32 mtx_ptr_word, OpaquePtr obj_raw) {
    JfgAnimseqMuzzleObj *obj = obj_raw;
    BytePtr *dl_ptr = jfgB03WordToBytePtrPtr(dl_ptr_word);
    s32 *mtx_ptr = jfgB03WordToS32Ptr(mtx_ptr_word);
    s32 *model_inst = obj->model_inst_68;
    const s32 *angles_sym = NULL;
    const JfgMuzzleAngles *angles = NULL;
    JfgAnimseqTransform xform;
    Mtx44 out_mtx;

    switch ((s32)obj->model_id_4A) {
    case JFG_SW_675:
        angles_sym = &gMod047_animseqmuzzleflash_data_6;
        break;
    case JFG_SW_674:
        angles_sym = &gMod047_animseqmuzzleflash_data_5;
        break;
    case JFG_SW_673:
        angles_sym = &gMod047_animseqmuzzleflash_data_4;
        break;
    case JFG_SW_196:
    case JFG_SW_282:
    case JFG_SW_438:
    case JFG_SW_502:
    case JFG_SW_698:
        angles_sym = &gMod047_animseqmuzzleflash_data_3;
        break;
    case JFG_SW_198:
    case JFG_SW_281:
    case JFG_SW_437:
    case JFG_SW_500:
    case JFG_SW_516:
    case JFG_SW_697:
        angles_sym = &gMod047_animseqmuzzleflash_data_2;
        break;
    default:
        angles_sym = &gMod047_animseqmuzzleflash_data_1;
        break;
    }

    angles = jfgB03MuzzleAnglesFromGlobal(angles_sym);
    camPushFloatModelMtx(dl_ptr, mtx_ptr, model_inst);

    xform.rot_x = angles->rx;
    xform.rot_y = angles->ry;
    xform.rot_z = angles->rz;
    xform.reserved_06 = 0;
    xform.scale = 1.0f;
    xform.pos.x = 0.0f;
    xform.pos.y = 0.0f;
    xform.pos.z = 0.0f;

    memset(&out_mtx, 0, sizeof(out_mtx));
    mathRpyXyzMtx(jfgB03OpaqueToWord(&out_mtx), &xform.rot_x);
    camPushMuzzleMtx(
        dl_ptr,
        mtx_ptr,
        jfgB03OffsetBytes(model_inst, 0x40),
        jfgB03MtxAsS32Ptr(&out_mtx)
    );
}

OpaquePtr animseqReleaseBits(
    s32 path_idx,
    OpaquePtr count_raw,
    u32 bit_type,
    s32 yaw_base,
    s32 pitch_base,
    s32 yaw_rand,
    s32 pitch_rand,
    s32 speed_base,
    s32 speed_rand
) {
    Wave8ModsObjectsJfgAnimPathEntry *path = jfgB03GetAnimPathEntry(path_idx);
    JfgAnimseqActor *actor = NULL;
    s32 count = jfgB03OpaqueToWord(count_raw);
    s32 i = 0;

    if (path == NULL) {
        return NULL;
    }

    actor = path->actor_08;
    if (actor == NULL) {
        return path;
    }

    if (bit_type == JFG_ANIMSEQ_BITS_HOOVERGEM) {
        f32 gem_scale = (mainGetGameFlag(JFG_ANIMSEQ_GAMEFLAG_SMALL_GEMS) != 0)
                            ? JFG_ANIMSEQ_GEM_SCALE_SMALL
                            : JFG_ANIMSEQ_GEM_SCALE_LARGE;

        for (i = 0; i < count; i++) {
            s32 yaw_off = mathRnd(-yaw_rand, yaw_rand);
            s32 pitch_off = mathRnd(-pitch_rand, pitch_rand);
            s32 spd_off = mathRnd(-speed_rand, speed_rand);
            f32 speed = (f32)(spd_off + speed_base) * gMod047_animseqmuzzleflash_data_23;

            hoovergemCreate(
                actor->pos.x,
                actor->pos.y,
                actor->pos.z,
                (s16)(yaw_off + yaw_base),
                (s16)(pitch_off + pitch_base),
                speed,
                gem_scale
            );
        }
    } else {
        f32 spurt_scale = 1.0f;
        u32 spurt_type = 2U;
        s32 alpha = 0xFF;

        switch ((s32)bit_type) {
        case JFG_SW_0:
            spurt_type = 0U;
            break;
        case JFG_SW_1:
            spurt_type = 1U;
            break;
        case JFG_SW_2:
            spurt_scale = 0.5f;
            spurt_type = 1U;
            break;
        case JFG_SW_3:
            spurt_scale = 0.75f;
            spurt_type = 5U;
            break;
        case JFG_SW_4:
            spurt_type = 4U;
            break;
        default:
            spurt_type = 2U;
            break;
        }

        if (actor->alpha_ptr_54 != NULL) {
            alpha = (s32)(*actor->alpha_ptr_54 * 255.0f);
        }

        for (i = 0; i < count; i++) {
            s16 rot[2];
            Vec3f vel;
            s32 spd_off = 0;

            rot[0] = (s16)(mathRnd(-yaw_rand, yaw_rand) + yaw_base);
            rot[1] = (s16)(mathRnd(-pitch_rand, pitch_rand) + pitch_base);
            spd_off = mathRnd(-speed_rand, speed_rand);

            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = (f32)(spd_off + speed_base) * gMod047_animseqmuzzleflash_data_24;
            mathOneFloatPY(rot, &vel);

            bloodSpurtAdd(
                actor->pos.x,
                actor->pos.y,
                actor->pos.z,
                vel.x,
                vel.y,
                vel.z,
                alpha,
                (s32)spurt_type,
                spurt_scale
            );
        }
    }

    return NULL;
}

void animseqInitCaptions(void) {
    JfgAnimseqCaption *captions = jfgB03CaptionSlots();
    s32 i = 0;

    for (i = 0; i < JFG_ANIMSEQ_CAPTION_COUNT; i++) {
        captions[i].timer = 0;
        captions[i].alpha = 0U;
    }
}

void animseqStartCaption(
    s16 text_id,
    s16 duration,
    s16 pos_x,
    s16 pos_y,
    s32 r,
    s32 g,
    s32 b
) {
    JfgAnimseqCaption *captions = jfgB03CaptionSlots();
    s32 i = 0;

    for (i = 0; i < JFG_ANIMSEQ_CAPTION_COUNT; i++) {
        JfgAnimseqCaption *slot = &captions[i];

        if ((slot->alpha == 0U) && (slot->timer <= 0)) {
            slot->text_id = (u16)text_id;
            slot->timer = duration;
            slot->x = (u16)pos_x;
            slot->y = (u16)pos_y;
            slot->r = (u8)r;
            slot->g = (u8)g;
            slot->b = (u8)b;
            slot->alpha = 0U;
            return;
        }
    }
}

void animseqUpdateCaptions(s32 dt) {
    JfgAnimseqCaption *captions = jfgB03CaptionSlots();
    s32 i = 0;

    for (i = 0; i < JFG_ANIMSEQ_CAPTION_COUNT; i++) {
        JfgAnimseqCaption *slot = &captions[i];

        if ((slot->timer > 0) || (slot->alpha > 0U)) {
            if (slot->timer > 0) {
                s32 new_alpha = (s32)slot->alpha + (dt * JFG_ANIMSEQ_CAPTION_FADE_RATE);

                slot->timer = (s16)(slot->timer - dt);
                slot->alpha = (new_alpha >= 0x100) ? 0xFFU : (u8)new_alpha;
            } else if (slot->alpha > 0U) {
                s32 new_alpha = (s32)slot->alpha - (dt * JFG_ANIMSEQ_CAPTION_FADE_RATE);

                slot->alpha = (new_alpha < 0) ? 0U : (u8)new_alpha;
            }
        }
    }
}

void animseqPrintCaptions(s32 dl_word) {
    JfgAnimseqCaption *captions = jfgB03CaptionSlots();
    s32 i = 0;

    fontUseFont(JFG_ANIMSEQ_CAPTION_FONT_ID);
    fontBackground(0, 0, 0, 0);

    for (i = 0; i < JFG_ANIMSEQ_CAPTION_COUNT; i++) {
        const JfgAnimseqCaption *slot = &captions[i];

        if (slot->alpha > 0U) {
            s32 text_str_word = front_text[slot->text_id];
            s32 win_w = fontStringWidth(jfgB03WordToBytePtr(text_str_word), JFG_ANIMSEQ_CAPTION_FONT_ID, 1) +
                        JFG_ANIMSEQ_CAPTION_WIN_PAD_W;
            s32 win_x = (s32)slot->x - (win_w >> 1);
            s32 win_y = (s32)slot->y - JFG_ANIMSEQ_CAPTION_WIN_Y_OFF;

            fontColour(0, 0, 0, -1, (s32)slot->alpha);
            fxDrawWindow(
                dl_word,
                0,
                win_x,
                win_y,
                win_w,
                JFG_ANIMSEQ_CAPTION_WIN_HEIGHT,
                (s32)slot->alpha >> 1
            );

            /* TODO: binary passes BytePtr *dl_ptr and 5th arg 0xC to fontPrintXY;
             * game_api.h types fontPrintXY(s16, s32, s32, s32). */
            fontPrintXY((s16)dl_word, (s32)slot->x + 1, (s32)slot->y + 1, text_str_word);
            fontColour((s8)slot->r, (s8)slot->g, (s8)slot->b, -1, (s32)slot->alpha);
            fontPrintXY((s16)dl_word, (s32)slot->x, (s32)slot->y, text_str_word);
        }
    }
}

void blurInit(void) {
    blurFree();
    gMod048_blurinit_data_1 = jfgB03OpaqueToWord(mmAlloc(JFG_BLUR_DL_BUF_SIZE, -1));
    gMod048_blurinit_data_2 = jfgB03OpaqueToWord(mmAlloc(JFG_BLUR_DL_BUF_SIZE, -1));
    gMod048_blurinit_data_3 = 0;
    blurOn = 1;
}

void blurFree(void) {
    /* TODO: game_api.h types mmFree(void); binary passes gMod048_blurinit_data_1
     * and gMod048_blurinit_data_2 in $a0. */
    if (gMod048_blurinit_data_1 != 0) {
        mmFree();
    }
    if (gMod048_blurinit_data_2 != 0) {
        mmFree();
    }
    gMod048_blurinit_data_1 = 0;
    gMod048_blurinit_data_2 = 0;
    gMod048_blurinit_bss_1 = NULL;
    gMod048_blurinit_bss_2 = NULL;
    blurOn = 0;
    blurTaskActive = 0;
}

void _AutoExit00048(void) {
    blurFree();
}
