/* Implements laser beam per-frame control and shaded UI window rectangle rendering. */

#include "game_api.h"
#include "subsystems/wave5_mods_small_b11.h"

/* Window border and interior template (16 soft-edge border strips + 1 center fill + sentinel). */
static const JfgWindowRectEntry sWindowStyle0[] = {
    {  0, -4,  0, -4,  1,  4,  0, -3, 0x1A },
    {  0, -3,  0, -3,  1,  3,  0, -2, 0x33 },
    {  0, -2,  0, -2,  1,  2,  0, -1, 0x4D },
    {  0, -1,  0, -1,  1,  1,  0,  0, 0x66 },
    {  0, -4,  0, -3,  0, -3,  1,  3, 0x1A },
    {  0, -3,  0, -2,  0, -2,  1,  2, 0x33 },
    {  0, -2,  0, -1,  0, -1,  1,  1, 0x4D },
    {  0, -1,  0,  0,  0,  0,  1,  0, 0x66 },
    {  1,  0,  0,  0,  1,  1,  1,  0, 0x66 },
    {  1,  1,  0, -1,  1,  2,  1,  1, 0x4D },
    {  1,  2,  0, -2,  1,  3,  1,  2, 0x33 },
    {  1,  3,  0, -3,  1,  4,  1,  3, 0x1A },
    {  0, -1,  1,  0,  1,  1,  1,  1, 0x66 },
    {  0, -2,  1,  1,  1,  2,  1,  2, 0x4D },
    {  0, -3,  1,  2,  1,  3,  1,  3, 0x33 },
    {  0, -4,  1,  3,  1,  4,  1,  4, 0x1A },
    {  0,  0,  0,  0,  1,  0,  1,  0, 0x7F },
    { -1, -1, -1, -1, -1, -1, -1, -1, 0x00 }
};

static const JfgWindowRectEntry *const sWindowStyles[] = {
    sWindowStyle0
};

void LaserBeamControl(OpaquePtr obj_raw, s32 delta_frames) {
    JfgLaserBeamObj *obj = obj_raw;
    JfgLaserBeamState *state = obj->state;
    JfgLaserColBounds *col_bounds;
    JfgLaserIntersectHit hit_info;

    if (state->snd_handle == 0) {
        amSndPlayXYZ(
            JFG_LASER_SFX_ID,
            jfgLaserF32Bits(obj->pos.x),
            obj->pos.y,
            jfgLaserF32Bits(obj->pos.z),
            JFG_LASER_SFX_PRIORITY,
            &state->snd_handle
        );
    } else {
        amSndSetXYZ(
            jfgLaserSndHandleAsOpaque(state->snd_handle),
            obj->pos.x,
            obj->pos.y,
            obj->pos.z
        );
    }

    col_bounds = obj->def->col_bounds;
    trackMakePolylist(
        1.0f,
        &state->target_pos,
        &obj->pos,
        &col_bounds->radius,
        JFG_LASER_POLY_EXCLUDE_FLAGS,
        0,
        NULL,
        0,
        0,
        0,
        0,
        0,
        0
    );

    col_bounds = obj->def->col_bounds;
    trackGetIntersect(
        jfgLaserObjAsS32Word(obj_raw),
        &state->target_pos,
        &state->start_pos,
        col_bounds->radius,
        (u16)col_bounds->poly_mask,
        &hit_info
    );

    obj->runtime_flags = 1;
    partUpdateTriggers(obj_raw, delta_frames);
}

void fxDrawWindow(
    s32 dl_cursor_addr,
    s32 style_id,
    s32 x,
    s32 y,
    s32 width,
    s32 height,
    s32 color
) {
    JfgWindowRect rects[JFG_WINDOW_MAX_RECTS];
    u32 style_idx = (u32)style_id & 0xFFU;
    const JfgWindowRectEntry *entry = (style_idx < ARRAY_COUNT(sWindowStyles)) ? sWindowStyles[style_idx] : NULL;
    u32 base_alpha = (u32)color & 0xFFU;
    u32 rgb_mask = (u32)color & ~0xFFU;
    s32 rect_count = 0;

    if (entry != NULL) {
        while ((entry->x0_mode >= 0) && (rect_count < JFG_WINDOW_MAX_RECTS)) {
            JfgWindowRect *rect = &rects[rect_count];
            s32 scaled_alpha;

            rect->x0 = (s16)(entry->x0_off + x);
            if (entry->x0_mode != 0) {
                rect->x0 = (s16)(rect->x0 + width);
            }

            rect->y0 = (s16)(entry->y0_off + y);
            if (entry->y0_mode != 0) {
                rect->y0 = (s16)(rect->y0 + height);
            }

            rect->x1 = (s16)(entry->x1_off + x);
            if (entry->x1_mode != 0) {
                rect->x1 = (s16)(rect->x1 + width);
            }

            rect->y1 = (s16)(entry->y1_off + y);
            if (entry->y1_mode != 0) {
                rect->y1 = (s16)(rect->y1 + height);
            }

            scaled_alpha = ((s32)entry->alpha_scale * (s32)base_alpha) >> 7;
            rect->color = (u32)scaled_alpha | rgb_mask;

            rect_count++;
            entry++;
        }
    }

    frontDrawRectangles(
        jfgWindowWordAsByteCursor(dl_cursor_addr),
        jfgWindowCountAsS16Ptr(rect_count),
        rects,
        0
    );
}
