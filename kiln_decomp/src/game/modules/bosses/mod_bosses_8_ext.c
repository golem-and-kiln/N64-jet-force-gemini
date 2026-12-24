/* Jet Force Gemini modules/bosses module (mod_bosses_8_ext): implements MaggotBombControl, SlugBossMover, GetWaveAboutPosition, GetPushPosition. */

#include <string.h>
#include "game_api.h"
#include "subsystems/wave6a_mods_bosses_b14.h"

void MaggotBombControl(OpaquePtr obj_raw, s32 dt) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgMaggotBombState *bomb = obj->state;

    if (bomb->state_00 == 0U) {
        Vec3f prev_pos = obj->pos;
        Wave6aModsBossesJfgTrackHitResult hit;
        s32 step;

        for (step = 0; step < dt; step++) {
            obj->vel_y -= gMod149_maggotbombinit_data_7;
            obj->pos.x += obj->vel_x;
            obj->pos.y += obj->vel_y;
            obj->pos.z += obj->vel_z;
        }

        obj->block_id_2E = trackGetBlock(obj->pos.x, obj->pos.y, obj->pos.z);
        if (trackNearestIntersection(jfgBossObjWord(obj), &prev_pos, &obj->pos, &hit, 0x2000, 0) != 0) {
            objMoveXYZ(obj, hit.pos.x - obj->pos.x, hit.pos.y - obj->pos.y, hit.pos.z - obj->pos.z);
            bomb->state_00 = 1U;
            amSndPlayXYZ(
                (u16)(mathRnd(JFG_MAGGOT_SND_LAND_MIN, JFG_MAGGOT_SND_LAND_MAX) & 0xFFFF),
                jfgBossFloatBits(obj->pos.x),
                obj->pos.y,
                jfgBossFloatBits(obj->pos.z),
                4U,
                NULL
            );
        }
        return;
    }

    if (dt >= (s32)bomb->fuse_02) {
        JfgMaggotExplosionSetup setup;
        Wave6aModsBossesJfgBossActorObj *spawned;

        setup.type_id = JFG_MAGGOT_EXPLOSION_TYPE;
        setup.reserved_02 = 0;
        setup.pos_x = (s16)(s32)obj->pos.x;
        setup.pos_y = (s16)(s32)obj->pos.y;
        setup.pos_z = (s16)(s32)obj->pos.z;
        setup.rot_x = obj->rot_x;
        setup.rot_y = obj->rot_y;
        setup.reserved_0E = 0;
        setup.param_10 = 2;
        setup.param_11 = 0x64;
        setup.param_12 = 0;
        setup.param_13 = 1;
        setup.param_14 = 0;

        spawned = jfgBossObjFromS32Ptr(objSetupObject(jfgBossExplosionSetupS16(&setup), 1));
        if (spawned != NULL) {
            spawned->sub_data = NULL;
        }

        explosionAddBlast(obj->pos.x, obj->pos.y, obj->pos.z, 160.0f, 80.0f, 0.5f, 100.0f, 0);
        amSndPlayXYZ(
            JFG_MAGGOT_SND_EXPLODE,
            jfgBossFloatBits(obj->pos.x),
            obj->pos.y,
            jfgBossFloatBits(obj->pos.z),
            4U,
            NULL
        );
        objFreeObject(obj);
    } else {
        u16 remaining = (u16)((s32)bomb->fuse_02 - dt);
        s16 pulse_angle = (s16)(s32)(sqrtf((f32)remaining * 1600.0f) * 600.0f);

        bomb->fuse_02 = remaining;
        obj->scale = (Sinf((u32)(s32)pulse_angle) * gMod149_maggotbombinit_data_8) + gMod149_maggotbombinit_data_9;
        objAnimDframe(obj, JFG_MAGGOT_ANIM_RATE, (f32)dt);
    }
}

void SlugBossMover(OpaquePtr obj_raw, f32 dt) {
    Wave6aModsBossesJfgBossActorObj *obj = obj_raw;
    JfgSlugBossState *boss = obj->state;
    JfgSlugMoveState *move = boss->move_A8;

    if ((move == NULL) || ((boss->flags_5A & 4U) == 0U)) {
        return;
    }

    if (move->mode_01 == 5U) {
        f32 damp = gMod149_maggotbombinit_data_10;

        obj->vel_x *= damp;
        obj->vel_y *= damp;
        obj->vel_z *= damp;
        objMoveXYZ(obj, obj->vel_x * dt, obj->vel_y * dt, obj->vel_z * dt);
        return;
    }

    if (move->phase_1C == 0) {
        s32 rnd_a;
        s32 rnd_b;

        if (move->speed_22 < 0x400) {
            move->speed_22 = (s16)(move->speed_22 + 2);
        }

        rnd_a = mathRnd(-0x32, 0x32);
        rnd_b = mathRnd(-0x14, 0x14);
        gMod149_maggotbombinit_data_1 = (s16)(rnd_b + move->speed_22 + rnd_a);

        if (move->mode_01 == 4U) {
            f32 target_x = boss->target_64->pos.x;
            f64 target_xd = (f64)target_x;
            f64 min_x = jfgBossF64FromWords(gMod149_maggotbombinit_data_11, gMod149_maggotbombinit_data_12);
            f64 max_x = jfgBossF64FromWords(gMod149_maggotbombinit_data_13, gMod149_maggotbombinit_data_14);

            if ((min_x < target_xd) && (target_xd < max_x)
                && ((gMod149_maggotbombinit_bss_5 != 0) || (mathRnd(1, 4) == 1))) {
                move->target_pos.x = boss->target_64->pos.x;
                move->target_pos.y = gMod149_maggotbombinit_data_15;
                move->target_pos.z = gMod149_maggotbombinit_data_16;
                TryToSetAnimByIndex(6, 8);
                gMod149_maggotbombinit_data_1 = 0x18D;
                gMod149_maggotbombinit_bss_5 ^= 1;
            } else {
                move->target_pos.x = (f32)mathRnd(-0x2FC, 0x272);
                move->target_pos.y = (f32)mathRnd(0x4F, 0x177);
                move->target_pos.z = (f32)mathRnd(-0xEF, 0x47E);
            }
        } else if (mathRnd(1, 6) == 1) {
            move->target_pos.x = gMod149_maggotbombinit_data_17;
            move->target_pos.y = gMod149_maggotbombinit_data_18;
            move->target_pos.z = gMod149_maggotbombinit_data_19;
        } else {
            move->target_pos.x = (f32)mathRnd(-0x2FC, 0x272);
            move->target_pos.y = (f32)mathRnd(0x4F, 0x177);
            move->target_pos.z = (f32)mathRnd(-0xEF, 0x47E);
        }

        move->start_pos = obj->pos;
        move->phase_1C = (s32)((f32)gMod149_maggotbombinit_data_1 * dt);
        return;
    }

    {
        f32 t = (Cosf(move->phase_1C + 0x8000) + 1.0f) * 0.5f;
        f32 next_x = move->start_pos.x + ((move->target_pos.x - move->start_pos.x) * t);
        f32 next_y = move->start_pos.y + ((move->target_pos.y - move->start_pos.y) * t);
        f32 next_z = move->start_pos.z + ((move->target_pos.z - move->start_pos.z) * t);
        s32 next_phase;

        obj->vel_x = (next_x - obj->pos.x) / dt;
        obj->vel_y = (next_y - obj->pos.y) / dt;
        obj->vel_z = (next_z - obj->pos.z) / dt;

        next_phase = (s32)((f32)move->phase_1C + ((f32)gMod149_maggotbombinit_data_1 * dt));
        move->phase_1C = (next_phase >= 0x8001) ? 0 : next_phase;

        objMoveXYZ(obj, obj->vel_x * dt, obj->vel_y * dt, obj->vel_z * dt);
    }
}

void GetWaveAboutPosition(OpaquePtr boss_obj_raw, f32 *segment_raw, s32 idx, f32 *out_x, f32 *out_y, f32 *out_z) {
    Wave6aModsBossesJfgBossActorObj *boss_obj = boss_obj_raw;
    JfgWaterBossBss *wb = jfgBossWaterBss();
    JfgWaterBossSeg *seg = jfgBossWaterSegFromF32(segment_raw);
    s32 seg_index = (s32)(seg - wb->segments);
    s32 wave_t = wb->wave_timer_410 - (idx * JFG_WATERBOSS_WAVE_STEP);
    s16 pitch;
    f32 radius;
    f32 cos_pitch;

    if (wave_t < 0) {
        wave_t = 0;
    }
    if (wave_t >= 0x10000) {
        wave_t = 0xFFFF;
    }

    seg->yaw_88 = (s16)(s32)SmoothValue(wb->wave_start_angle_41A, wb->wave_end_angle_41C, (u16)(wave_t & 0xFFFF));
    seg->yaw_88 = (s16)(seg->yaw_88 + (s16)(seg_index * JFG_WATERBOSS_ANGLE_STEP));

    pitch = (s16)(s32)((Sinf((u32)(s32)(seg->phase_84 + (idx * JFG_WATERBOSS_PITCH_STEP))) * 2000.0f)
        + gMod152_waterbossdrawsprites_data_1);
    radius = (f32)(idx * JFG_WATERBOSS_RADIUS_STEP) * gMod152_waterbossdrawsprites_bss_14;

    cos_pitch = Cosf((s32)pitch);
    *out_x = (Sinf((u32)(s32)seg->yaw_88) * cos_pitch * radius) + boss_obj->pos.x;
    *out_y = (Sinf((u32)(s32)pitch) * radius) + boss_obj->pos.y;
    cos_pitch = Cosf((s32)pitch);
    *out_z = (Cosf((u32)(s32)seg->yaw_88) * cos_pitch * radius) + boss_obj->pos.z;
}

void GetPushPosition(OpaquePtr boss_obj_raw, f32 *segment_raw, s32 idx, f32 *out_x, f32 *out_y, f32 *out_z) {
    Wave6aModsBossesJfgBossActorObj *boss_obj = boss_obj_raw;
    JfgWaterBossState *boss_state = boss_obj->state;
    JfgWaterBossInnerState *inner_state = boss_state->inner_obj_24->state;
    JfgWaterBossBss *wb = jfgBossWaterBss();
    JfgWaterBossSeg *seg = jfgBossWaterSegFromF32(segment_raw);
    Wave6aModsBossesJfgBossActorObj *target_obj = gMod152_waterbossdrawsprites_bss_16;
    s16 base_yaw = (s16)(inner_state->yaw_byte_1B << 8);
    s16 perp_yaw = (s16)(base_yaw + 0x4000);
    f32 dx = (Sinf((u32)(s32)perp_yaw) * 0.0f) + (target_obj->pos.x - boss_obj->pos.x);
    f32 dy = target_obj->pos.y - boss_obj->pos.y;
    f32 dz = (Cosf((s32)perp_yaw) * 0.0f) + (target_obj->pos.z - boss_obj->pos.z);
    s16 aim_yaw = (s16)Arctanf(dx, dz);
    f32 horiz_sq = (dx * dx) + (dz * dz);
    s16 aim_pitch = (s16)Arctanf(dy, sqrtf(horiz_sq));
    f32 dist = sqrtf((dy * dy) + horiz_sq);
    f32 max_dist = 720.0f * gMod152_waterbossdrawsprites_bss_14;
    f32 cos_pitch;
    f32 off_x;
    f32 off_y;
    f32 off_z;
    f32 seg_offset;
    f32 frac;

    if (max_dist < dist) {
        dist = max_dist;
    }

    cos_pitch = Cosf((s32)aim_pitch);
    off_x = Sinf((u32)(s32)aim_yaw) * cos_pitch * dist;
    off_y = Sinf((u32)(s32)aim_pitch) * dist;
    cos_pitch = Cosf((s32)aim_pitch);
    off_z = Cosf((s32)aim_yaw) * cos_pitch * dist;

    seg_offset = (f32)((s32)(seg - wb->segments) - 2);
    off_x += Sinf((u32)(s32)base_yaw) * seg_offset * 56.0f;
    off_z += Cosf((s32)base_yaw) * seg_offset * 56.0f;
    frac = (f32)idx / 8.0f;

    *out_x = boss_obj->pos.x + (off_x * frac);
    *out_y = boss_obj->pos.y + (off_y * frac);
    *out_z = boss_obj->pos.z + (off_z * frac);
}
