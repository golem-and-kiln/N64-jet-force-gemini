/* FatBob boss shockwave ring update, player collision damage, and radial audio control. */

#include <math.h>
#include "game_api.h"
#include "subsystems/wave8_mods_objects_b14.h"

void FatBobShockWaveControl(OpaquePtr obj_raw, s32 delta_time) {
    JfgB14ShockwaveObj *obj = obj_raw;
    JfgB14ShockwaveState *state = obj->state;
    JfgB14ShockwaveVtx *ring_verts = &state->verts[state->buf_idx * JFG_B14_FATBOB_RING_VTX_STRIDE];
    JfgB14ShockwavePlayer *player = jfgB14PlayerFromWord(squadsGetClosestPlayer());
    s32 angle_acc = 0;
    s32 pair_idx = 0;
    s32 new_radius;

    while (angle_acc != JFG_B14_FATBOB_RING_ANGLE_END) {
        s16 angle = (s16)angle_acc;
        f32 outer_r = (f32)(state->radius + 10);
        f32 inner_r = (f32)(state->radius - 10);
        f32 sin_a = Sinf((u32)(s32)angle);
        f32 cos_a = Cosf((s32)angle);
        JfgB14ShockwaveVtx *inner_vtx = &ring_verts[pair_idx * 2];
        JfgB14ShockwaveVtx *outer_vtx = &ring_verts[(pair_idx * 2) + 1];

        outer_vtx->x = (s16)(s32)(sin_a * outer_r);
        outer_vtx->z = (s16)(s32)(cos_a * outer_r);
        outer_vtx->y = 0;

        inner_vtx->x = (s16)(s32)(sin_a * inner_r);
        inner_vtx->z = (s16)(s32)(cos_a * inner_r);
        inner_vtx->y = 0x32;

        angle_acc += JFG_B14_FATBOB_RING_ANGLE_STEP;
        pair_idx++;
    }

    if (state->hit_player == 0U) {
        f32 dx = player->pos.x - obj->pos.x;
        f32 dz = player->pos.z - obj->pos.z;
        f32 radial_dist = sqrtf((dx * dx) + (dz * dz)) - (f32)state->radius;

        if (radial_dist < 0.0f) {
            radial_dist = -radial_dist;
        }
        if ((radial_dist < 30.0f) && ((player->pos.y - obj->pos.y) < 50.0f)) {
            player->hitbox->health = (s16)(player->hitbox->health - JFG_B14_FATBOB_PLAYER_DAMAGE);
            state->hit_player = 1U;
        }
    }

    state->buf_idx ^= 1U;
    new_radius = state->radius + (delta_time * 5);
    state->radius = new_radius;

    if (new_radius >= JFG_B14_FATBOB_SHOCKWAVE_MAX_R) {
        objFreeObject(obj_raw);
        new_radius = state->radius;
    }

    if ((new_radius >= JFG_B14_FATBOB_SFX_MIN_R) &&
        (new_radius < JFG_B14_FATBOB_SFX_MAX_R) &&
        (gMod143_fatbobdrawshockwave_data_2 == 0)) {
        amSndPlay(JFG_B14_FATBOB_SHOCKWAVE_SFX, &gMod143_fatbobdrawshockwave_data_2);
    }

    if (gMod143_fatbobdrawshockwave_data_2 != 0) {
        s32 vol = ((state->radius * JFG_B14_FATBOB_VOL_SCALE) / JFG_B14_FATBOB_VOL_DIV) + JFG_B14_FATBOB_VOL_BASE;

        if (vol > JFG_B14_FATBOB_VOL_MAX) {
            vol = JFG_B14_FATBOB_VOL_MAX;
        }
        if (vol < 0) {
            vol = JFG_B14_FATBOB_VOL_BASE;
        }
        amSndSetVol(JFG_B14_FATBOB_SHOCKWAVE_SFX, gMod143_fatbobdrawshockwave_data_2, vol & 0xFF);
    }
}
