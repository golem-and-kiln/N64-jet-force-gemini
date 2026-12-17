/* Jet Force Gemini shatterable glass pane initialization, fracture setup, and shard physics. */

#include "game_api.h"
#include "subsystems/wave8_mods_objects_b07.h"

static s16 clampShardRotVel(s16 rot_vel) {
    if (rot_vel > 0) {
        if (rot_vel < JFG_GLASS_ROT_VEL_MIN) {
            return JFG_GLASS_ROT_VEL_MIN;
        }
    } else if (rot_vel >= -(JFG_GLASS_ROT_VEL_MIN - 1)) {
        return -JFG_GLASS_ROT_VEL_MIN;
    }
    return rot_vel;
}

void glassdraw_step_1(OpaquePtr obj_raw, OpaquePtr glass_raw) {
    JfgGlassState *state = glass_raw;
    JfgGlassShardPool *pool = state->shard_tris;
    const JfgGlassShardTriSrc *src_tris = jfgGlassGetShardSources();
    JfgGlassTex *tex;
    JfgGlassShard *shards;
    JfgGlassTri *shard_tris;
    s32 u_scale;
    s32 u_bias;
    s32 v_scale;
    s32 v_bias;
    f32 centroid_scale;
    f32 vel_scale;
    s32 shard_idx;
    s32 vtx_cursor;
    s32 buf_idx;

    if (pool == NULL) {
        pool = mmAlloc((s32)sizeof(JfgGlassShardPool), 0xFFFF);
        state->shard_tris = pool;
    }
    if (pool == NULL) {
        return;
    }

    shards = pool->shards;
    state->shards = shards;
    state->shard_verts[0] = pool->verts[0];
    state->shard_verts[1] = pool->verts[1];

    tex = state->tex;
    if (tex != NULL) {
        u_scale = (s32)tex->width * 0x10;
        u_bias = (s32)tex->width * 8;
        v_scale = (s32)tex->height * 0x10;
        v_bias = (s32)tex->height * 8;
    } else {
        u_scale = 0;
        u_bias = 0;
        v_scale = 0;
        v_bias = 0;
    }

    centroid_scale = gMod101_glassdraw_data_4;
    vel_scale = gMod101_glassdraw_data_5;

    for (shard_idx = 0; shard_idx < JFG_GLASS_SHARD_COUNT; shard_idx++) {
        JfgGlassShard *shard = &shards[shard_idx];
        const JfgGlassShardTriSrc *src = &src_tris[shard_idx];
        f32 center_x;
        f32 center_y;
        f32 speed;
        s32 angle;
        s32 v_idx;

        for (v_idx = 0; v_idx < 3; v_idx++) {
            s32 raw_x = (s32)src->xy[v_idx][0];
            s32 raw_y = (s32)src->xy[v_idx][1];

            shard->verts[v_idx].x = (f32)((raw_x << 9) >> 7) - 256.0f;
            shard->verts[v_idx].y = 256.0f - (f32)((raw_y << 9) >> 7);
            shard->verts[v_idx].u = (s16)(((raw_x * u_scale) >> 7) + u_bias);
            shard->verts[v_idx].v = (s16)(v_bias - ((raw_y * v_scale) >> 7));
        }

        shard->rot_x = 0;
        shard->rot_y = 0;
        shard->rot_vel_x = clampShardRotVel((s16)mathRnd(-JFG_GLASS_ROT_VEL_RANGE, JFG_GLASS_ROT_VEL_RANGE));
        shard->rot_vel_y = clampShardRotVel((s16)mathRnd(-JFG_GLASS_ROT_VEL_RANGE, JFG_GLASS_ROT_VEL_RANGE));
        shard->rot_vel_z = clampShardRotVel((s16)mathRnd(-JFG_GLASS_ROT_VEL_RANGE, JFG_GLASS_ROT_VEL_RANGE));

        center_x = (shard->verts[0].x + shard->verts[1].x + shard->verts[2].x) * centroid_scale;
        center_y = (shard->verts[0].y + shard->verts[1].y + shard->verts[2].y) * centroid_scale;
        shard->pos.x = center_x;
        shard->pos.y = center_y;
        shard->pos.z = 0.0f;

        for (v_idx = 0; v_idx < 3; v_idx++) {
            shard->verts[v_idx].x -= center_x;
            shard->verts[v_idx].y -= center_y;
        }

        speed = (f32)mathRnd(5, 15) * vel_scale;
        angle = mathRnd(-0x8000, 0x7FFF);
        shard->vel.x = Sinf((u32)angle) * speed;
        shard->vel.y = (f32)mathRnd(0, 20) * vel_scale;
        shard->vel.z = Cosf(angle) * speed;
    }

    shard_tris = pool->tris;
    vtx_cursor = 0;
    for (shard_idx = 0; shard_idx < JFG_GLASS_SHARD_COUNT; shard_idx++) {
        shard_tris[shard_idx].flags = JFG_GLASS_TRI_DEFAULT_FLAG;
        shard_tris[shard_idx].vtx[0] = (u8)vtx_cursor;
        shard_tris[shard_idx].vtx[1] = (u8)(vtx_cursor + 1);
        shard_tris[shard_idx].vtx[2] = (u8)(vtx_cursor + 2);
        vtx_cursor += 3;
        if ((vtx_cursor + 3) >= JFG_GLASS_RSP_VTX_CACHE_LIMIT) {
            vtx_cursor = 0;
        }
    }

    for (buf_idx = 0; buf_idx < 2; buf_idx++) {
        JfgGlassVtx *verts = state->shard_verts[buf_idx];
        s32 v_idx;

        for (v_idx = 0; v_idx < JFG_GLASS_SHARD_VERTS; v_idx++) {
            verts[v_idx].r = 0xFFU;
            verts[v_idx].g = 0xFFU;
            verts[v_idx].b = 0xFFU;
            verts[v_idx].a = 0xFFU;
        }
    }

    glassdraw_step_2(obj_raw, glass_raw, 1);
}

void glassdraw_step_2(OpaquePtr obj_raw, OpaquePtr glass_raw, s32 step_frames) {
    JfgGlassObj *obj = obj_raw;
    JfgGlassState *state = glass_raw;
    JfgGlassTex *tex = state->tex;
    JfgGlassTri *shard_tris = state->shard_tris->tris;
    JfgGlassVtx *shard_verts = state->shard_verts[obj->buf_idx];
    JfgGlassShard *shards = state->shards;
    JfgGlassCamera *cam = camGetPtr();
    s32 tex_half_w;
    s32 tex_half_h;
    s32 shift_u;
    s32 shift_v;
    f32 sin_ry;
    f32 cos_ry;
    f32 sin_rz;
    f32 cos_rz;
    f32 gravity_scale;
    f32 accel_x;
    f32 accel_y;
    f32 accel_z;
    s32 cam_rot_x;
    s32 neg_cam_rot_y;
    s32 shard_idx;

    if (tex != NULL) {
        s32 tex_w = (s32)tex->width;
        s32 bits_u = 0;
        s32 bits_v = 0;

        tex_half_w = tex_w * 0x10;
        tex_half_h = (s32)tex->height * 0x10;
        if (tex_w != 0) {
            do {
                bits_u++;
            } while ((tex_w >> bits_u) != 0);
        }
        shift_u = 11 - bits_u;
        if (tex_w != 0) {
            do {
                bits_v++;
            } while ((tex_w >> bits_v) != 0);
        }
        shift_v = 11 - bits_v;
    } else {
        tex_half_w = 0;
        tex_half_h = 0;
        shift_u = 0;
        shift_v = 0;
    }

    sin_ry = Sinf((u32)(-(s32)obj->rot_y));
    cos_ry = Cosf(-(s32)obj->rot_y);
    sin_rz = Sinf((u32)(-(s32)obj->rot_z));
    cos_rz = Cosf(-(s32)obj->rot_z);
    gravity_scale = gMod101_glassdraw_data_6;
    accel_x = sin_rz * cos_ry * gMod101_glassdraw_data_7;
    accel_y = cos_rz * cos_ry * gravity_scale;
    accel_z = sin_ry * gravity_scale;

    if (multiPlayerGame != 0U) {
        cam_rot_x = 0;
        neg_cam_rot_y = 0;
    } else {
        cam_rot_x = (s32)cam->rot_x;
        neg_cam_rot_y = -(s32)cam->rot_y;
    }

    for (shard_idx = 0; shard_idx < JFG_GLASS_SHARD_COUNT; shard_idx++) {
        JfgGlassShard *shard = &shards[shard_idx];
        JfgGlassTri *tri = &shard_tris[shard_idx];
        JfgGlassVtx *out_vtx = &shard_verts[shard_idx * 3];
        f32 sx;
        f32 cx;
        f32 sy;
        f32 cy;
        f32 sz;
        f32 cz;
        s32 step;
        s32 v_idx;
        s32 u_off;
        s32 v_off;

        for (step = 0; step < step_frames; step++) {
            shard->pos.x += shard->vel.x;
            shard->pos.y += shard->vel.y;
            shard->pos.z += shard->vel.z;
            shard->rot_x = (s16)(shard->rot_x + shard->rot_vel_x);
            shard->rot_y = (s16)(shard->rot_y + shard->rot_vel_y);
            shard->rot_z = (s16)(shard->rot_z + shard->rot_vel_z);
            shard->vel.x += accel_x;
            shard->vel.y += accel_y;
            shard->vel.z += accel_z;
        }

        sx = Sinf((u32)(s32)shard->rot_x);
        cx = Cosf((s32)shard->rot_x);
        sy = Sinf((u32)(s32)shard->rot_y);
        cy = Cosf((s32)shard->rot_y);
        sz = Sinf((u32)(s32)shard->rot_z);
        cz = Cosf((s32)shard->rot_z);

        for (v_idx = 0; v_idx < 3; v_idx++) {
            f32 vx = shard->verts[v_idx].x;
            f32 vy = shard->verts[v_idx].y;
            f32 x1 = (vx * cz) - (vy * sz);
            f32 y1 = (vx * sz) + (vy * cz);
            f32 z1 = y1 * sy;

            out_vtx[v_idx].x = (s16)(s32)(shard->pos.x + (x1 * cx) + (z1 * sx));
            out_vtx[v_idx].y = (s16)(s32)(shard->pos.y + (y1 * cy));
            out_vtx[v_idx].z = (s16)(s32)(shard->pos.z + (z1 * cx) - (x1 * sx));
        }

        u_off = ((cam_rot_x - (s32)shard->rot_x - (s32)obj->rot_x) >> shift_u) + tex_half_w;
        v_off = ((neg_cam_rot_y - (s32)shard->rot_y - (s32)obj->rot_y) >> shift_v) + tex_half_h;
        tri->u0 = (s16)(shard->verts[0].u + u_off);
        tri->v0 = (s16)(shard->verts[0].v + v_off);
        tri->u1 = (s16)(shard->verts[1].u + u_off);
        tri->v1 = (s16)(shard->verts[1].v + v_off);
        tri->u2 = (s16)(shard->verts[2].u + u_off);
        tri->v2 = (s16)(shard->verts[2].v + v_off);
    }
}

void glassInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgGlassObj *obj = obj_raw;
    const JfgGlassSetup *setup = setup_raw;
    JfgGlassState *state = obj->state;
    s32 buf_idx;

    obj->rot_x = setup->rot_x;
    obj->rot_y = setup->rot_y;
    obj->rot_z = setup->rot_z;
    obj->scale = obj->def->base_scale * (f32)setup->scale_param * gMod101_glassdraw_data_8;

    obj->intact_timer = (s32)setup->health_param << 8;
    if (obj->intact_timer <= 0) {
        obj->intact_timer = JFG_GLASS_DEFAULT_HEALTH;
    }
    obj->buf_idx = 1;

    state->tex = obj->part_slots[0]->model->textures[0].tex;
    state->pane_tris[0] = state->pane_tri_data[0];
    state->pane_tris[1] = state->pane_tri_data[1];
    state->pane_verts = jfgGlassGetPaneVerts();

    for (buf_idx = 0; buf_idx < 2; buf_idx++) {
        JfgGlassTri *tris = state->pane_tris[buf_idx];

        tris[0].flags = JFG_GLASS_TRI_DEFAULT_FLAG;
        tris[0].vtx[0] = 0U;
        tris[0].vtx[1] = 1U;
        tris[0].vtx[2] = 2U;

        tris[1].flags = JFG_GLASS_TRI_DEFAULT_FLAG;
        tris[1].vtx[0] = 0U;
        tris[1].vtx[1] = 2U;
        tris[1].vtx[2] = 3U;
    }

    jfgGlassInitHitbox(
        obj,
        -1,
        0,
        8,
        JFG_GLASS_HITBOX_RADIUS,
        JFG_GLASS_HITBOX_RADIUS,
        -1.0f,
        1.0f,
        1U
    );
}
