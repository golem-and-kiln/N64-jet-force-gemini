/* Weather (snow/rain/lightning/thunder) update and display-list emitters plus particle library teardown. */

#include "game_api.h"
#include "subsystems/wave3b_menu_render_b11.h"

void render_helper_10(void) {
    JfgWeatherCam *cam = gEngineStateVar_460;
    JfgSnowConfig *snow_cfg = jfgGetSnowConfig();
    JfgSnowClipBounds *clip = jfgGetSnowClipBounds();
    JfgSnowParticle *particles = jfgGetSnowParticles();
    JfgWeatherVtx *vtx = jfgVtxCursorFromOpaque(gEngineDataVar_357);
    s16 *indices = jfgGetSnowIndices();
    s16 half_w = snow_cfg->half_width;
    s16 half_h = snow_cfg->half_height;
    s32 cam_y_fp = (s32)(cam->pos.y * JFG_WEATHER_FIXED_SCALE);
    s32 cam_z_fp = (s32)(cam->pos.z * JFG_WEATHER_FIXED_SCALE);
    s32 cam_x_fp;
    s32 i;

    gEngineDataVar_358 = 0;
    if (gEngineStateVar_450 <= 0) {
        return;
    }

    cam_x_fp = (s32)(cam->pos.x * JFG_WEATHER_FIXED_SCALE);
    for (i = 0; i < gEngineStateVar_450; i++) {
        Vec3f pt;
        s16 z_i;

        pt.x = (f32)(((particles[i].x - cam_x_fp) & snow_cfg->mask_x) + snow_cfg->origin_x) * JFG_WEATHER_FIXED_INV;
        pt.y = (f32)(((particles[i].y - cam_y_fp) & snow_cfg->mask_y) + snow_cfg->origin_y) * JFG_WEATHER_FIXED_INV;
        pt.z = (f32)(((particles[i].z - cam_z_fp) & snow_cfg->mask_z) + snow_cfg->origin_z) * JFG_WEATHER_FIXED_INV;

        mathMtxFastXFMF(jfgWordToOpaque(gEngineStateVar_461), &pt, &pt);

        z_i = (s16)(s32)pt.z;
        if ((z_i < clip->max_z) && (clip->min_z < (s32)z_i)) {
            s32 x_i = (s32)pt.x;
            s32 y_i = (s32)pt.y;
            s16 x_left = (s16)(x_i - half_w);
            s16 x_right = (s16)(x_i + half_w);
            s16 y_top = (s16)(y_i + half_h);
            s16 y_bot = (s16)(y_i - half_h);

            vtx[0].x = x_left;
            vtx[0].y = y_top;
            vtx[0].z = z_i;
            vtx[1].x = x_right;
            vtx[1].y = y_top;
            vtx[1].z = z_i;
            vtx[2].x = x_right;
            vtx[2].y = y_bot;
            vtx[2].z = z_i;
            vtx[3].x = x_left;
            vtx[3].y = y_bot;
            vtx[3].z = z_i;

            vtx += 4;
            gEngineDataVar_358 += 4;
            indices[gEngineDataVar_358 >> 2] = (s16)i;
        }
    }
}

void render_helper_11(void) {
    OpaquePtr snow_tex = jfgWordToOpaque(gEngineDataVar_356);
    JfgGfxCommand *dl;
    JfgWeatherVtx *vtx_base;
    u32 tri_phys;
    u32 vtx_phys;
    s32 vtx_idx;
    s32 rem_vtx;
    s32 rem_quads;

    if (snow_tex == NULL) {
        return;
    }

    gEngineStateVar_453 = 4;
    gEngineStateVar_454 = 2;
    if (gEngineDataVar_358 < 4) {
        return;
    }

    dl = jfgGfxCursorFromWord(gEngineStateVar_456);
    dl->word0 = JFG_GFX_CMD_MTX_NOPUSH;
    dl->word1 = jfgKseg0ToPhys(camGetProjOrgMtx());
    dl++;

    dl->word0 = JFG_GFX_MOVEWORD_LIGHTCOL;
    dl->word1 = 0U;
    dl++;

    gEngineStateVar_456 = jfgGfxWordFromCursor(dl);
    texDPTextureX(jfgGfxCursorAddr(&gEngineStateVar_456), snow_tex, 2, 0);

    dl = jfgGfxCursorFromWord(gEngineStateVar_456);
    dl->word0 = JFG_GFX_CMD_SETPRIMCOLOR;
    dl->word1 = JFG_GFX_SNOW_PRIM_COLOR;
    dl++;
    dl->word0 = JFG_GFX_CMD_SETENVCOLOR;
    dl->word1 = JFG_GFX_SNOW_ENV_COLOR;
    dl++;

    vtx_base = jfgVtxCursorFromOpaque(gEngineDataVar_357);
    tri_phys = jfgKseg0ToPhys(gEngineDataVar_359);
    vtx_idx = 0;

    if (gEngineStateVar_453 < gEngineDataVar_358) {
        do {
            vtx_phys = jfgKseg0ToPhys(&vtx_base[vtx_idx]);
            dl->word0 = JFG_GFX_VTX_CMD(gEngineStateVar_453, vtx_phys);
            dl->word1 = vtx_phys;
            dl++;

            dl->word0 = JFG_GFX_TRI_CMD(gEngineStateVar_454);
            dl->word1 = tri_phys;
            dl++;

            vtx_idx += gEngineStateVar_453;
        } while ((vtx_idx + gEngineStateVar_453) < gEngineDataVar_358);
    }

    rem_vtx = gEngineDataVar_358 - vtx_idx;
    vtx_phys = jfgKseg0ToPhys(&vtx_base[vtx_idx]);
    dl->word0 = JFG_GFX_VTX_CMD(rem_vtx, vtx_phys);
    dl->word1 = vtx_phys;
    dl++;

    rem_quads = rem_vtx >> 1;
    dl->word0 = JFG_GFX_TRI_CMD(rem_quads);
    dl->word1 = tri_phys;
    dl++;

    dl->word0 = JFG_GFX_CMD_SETPRIMCOLOR;
    dl->word1 = JFG_GFX_COLOR_WHITE;
    dl++;
    dl->word0 = JFG_GFX_CMD_SETENVCOLOR;
    dl->word1 = JFG_GFX_COLOR_WHITE;
    dl++;

    gEngineStateVar_456 = jfgGfxWordFromCursor(dl);
}

void render_helper_12(s32 intensity, s32 density) {
    /* TODO: binary receives (unused_a0, intensity, density); game_api.h types render_helper_12(s32, s32). */
    gEngineDataVar_374 = intensity;
    gEngineDataVar_375 = 0;
    gEngineDataVar_376 = gEngineDataVar_374;
    gEngineDataVar_377 = density;
    gEngineDataVar_378 = 0;
    gEngineDataVar_379 = gEngineDataVar_377;
    gEngineDataVar_380 = 0;
    gEngineDataVar_381 = 0;
    gEngineDataVar_382 = 0;
    gEngineDataVar_383 = 0;
    gEngineDataVar_386 = 0;

    jfgEmitRainInitOverlay(JFG_RAIN_OVERLAY_PARAM);
    gEngineDataVar_384 = jfgOpaqueToWord(texLoadSprite(JFG_RAIN_DROP_SPRITE_ID, 0));
    gEngineDataVar_385 = jfgOpaqueToWord(texLoadTexture(JFG_RAIN_RIPPLE_TEX_ID));
    gEngineDataVar_373 = 1;
    gEngineStateVar_462 = 0;
}

void render_helper_13(void) {
    if (gEngineDataVar_384 != 0) {
        texFreeSprite(jfgWordToOpaque(gEngineDataVar_384));
        gEngineDataVar_384 = 0;
    }
    if (gEngineDataVar_385 != 0) {
        texFreeTexture(jfgWordToOpaque(gEngineDataVar_385));
        gEngineDataVar_385 = 0;
    }
    if (gEngineDataVar_387 != 0) {
        amSndStopXYZ(gEngineDataVar_387);
        gEngineDataVar_387 = 0;
    }
    TrapDanglingJump(NULL, NULL, 0.0f);
    gEngineDataVar_373 = 0;
}

void render_helper_14(s32 target_intensity, s32 target_density, f32 duration_secs) {
    if (gOsTvType == 0U) {
        gEngineDataVar_380 = (s32)(50.0f * duration_secs);
    } else {
        gEngineDataVar_380 = (s32)(60.0f * duration_secs);
    }
    gEngineDataVar_376 = target_intensity;
    gEngineDataVar_375 = (target_intensity - gEngineDataVar_374) / gEngineDataVar_380;
    gEngineDataVar_379 = target_density;
    gEngineDataVar_378 = (target_density - gEngineDataVar_377) / gEngineDataVar_380;
}

void rainSetFog(void) {
    if ((gEngineDataVar_373 != 0) && (camGetMode() == 0)) {
        JfgWeatherLevelDesc *lvl = jfgGetWeatherLevelDesc();
        if ((lvl->weather_flags & 1U) == 0U) {
            s16 near_dist = (s16)(((gEngineDataVar_374 * -0x26) >> 16) + 0x3FA);
            s16 far_dist = (s16)(((gEngineDataVar_374 * -0x14) >> 16) + 0x3FF);
            trackSetFog(0, near_dist, far_dist, near_dist, 0x1CU, 0x0FU, 0x24U, 0);
        }
    }
}

f32 rainDensity(void) {
    f32 density = (f32)(((gEngineDataVar_377 >> 2) * gEngineDataVar_374) >> 14) / JFG_WEATHER_FIXED_SCALE;

    if (density < 0.0f) {
        density = 0.0f;
    }
    if (density > 1.0f) {
        density = 1.0f;
    }
    return density;
}

void render_helper_15(s32 delta_frames) {
    JfgWeatherWindState *wind = jfgGetWeatherWindState();

    if ((camGetMode() != 0) || (gEngineDataVar_373 == 0)) {
        return;
    }

    if (gEngineDataVar_380 > 0) {
        if (delta_frames < gEngineDataVar_380) {
            gEngineDataVar_380 -= delta_frames;
            gEngineDataVar_374 += gEngineDataVar_375 * delta_frames;
            gEngineDataVar_377 += gEngineDataVar_378 * delta_frames;
        } else {
            gEngineDataVar_380 = 0;
            gEngineDataVar_374 = gEngineDataVar_376;
            gEngineDataVar_377 = gEngineDataVar_379;
        }
    }

    jfgEmitRainTickOverlay(
        (f32)wind->wind_x / JFG_WEATHER_FIXED_SCALE,
        ((f32)wind->wind_y / JFG_WEATHER_FIXED_SCALE) - 5.0f,
        (f32)wind->wind_z / JFG_WEATHER_FIXED_SCALE,
        delta_frames
    );

    render_helper_18(delta_frames);
    render_helper_16(delta_frames);
    render_helper_17(delta_frames);
}

void render_helper_16(s32 delta_frames) {
    JfgRainDrop *drops = jfgGetRainDrops();
    JfgGfxCommand *dl;
    s32 rain_strength;
    s32 i;

    if ((gEngineDataVar_384 == 0) || (gEngineDataVar_385 == 0)) {
        return;
    }

    rain_strength = ((gEngineDataVar_377 >> 2) * gEngineDataVar_374) >> 14;
    if (rain_strength >= JFG_RAIN_SPAWN_THRESHOLD) {
        JfgObject *player = jfgGetPlayerObj(0);

        if (player != NULL) {
            gEngineDataVar_383 -= delta_frames;
            if (gEngineDataVar_383 <= 0) {
                do {
                    JfgRainDrop *free_drop = NULL;

                    for (i = 0; i < JFG_RAIN_MAX_DROPS; i++) {
                        if (drops[i].state == JFG_RAIN_DROP_STATE_NONE) {
                            free_drop = &drops[i];
                            break;
                        }
                    }

                    if (free_drop != NULL) {
                        s32 angle = mathRnd(0, 0x10000);
                        f32 radius = (f32)mathRnd(0x1E, 0x12C);
                        f32 spawn_x = (Sinf((u32)angle) * radius) + player->pos.x;
                        f32 spawn_z = (Cosf(angle) * radius) + player->pos.z;
                        BytePtr track_hits = NULL;
                        BytePtr obj_hits = NULL;
                        s32 on_track = trackGetHeights(spawn_x, spawn_z, 0x400, &track_hits);
                        s32 on_obj = hitGetHeights(spawn_x, spawn_z, 0x400, &obj_hits);

                        if ((on_track != 0) || (on_obj != 0)) {
                            free_drop->pos.x = spawn_x;
                            free_drop->pos.z = spawn_z;
                            free_drop->state = JFG_RAIN_DROP_STATE_SPLASH;
                            free_drop->age = 0.0f;
                            free_drop->alpha = (s16)mathRnd(0x40, (rain_strength >> 10) + 0x60);

                            if ((on_track != 0) && (on_obj != 0)) {
                                on_track = 0;
                            }
                            if (on_track != 0) {
                                JfgTrackHeightHit *hit = jfgGetFirstTrackHit(track_hits);
                                free_drop->pos.y = hit->height;
                                if (hit->surface_type == 2) {
                                    free_drop->state++;
                                }
                            } else {
                                free_drop->pos.y = jfgReadFirstHitHeight(obj_hits);
                            }
                        }
                    }

                    gEngineDataVar_383 += 2;
                    if (gEngineDataVar_383 >= 0) {
                        gEngineDataVar_383 = (gEngineDataVar_383 - (rain_strength >> 10)) + 0x40;
                        if (gEngineDataVar_383 < 0) {
                            gEngineDataVar_383 = 0;
                        }
                    }
                } while (gEngineDataVar_383 <= 0);
            }
        }
    }

    dl = jfgGfxCursorFromWord(gEngineStateVar_456);
    dl->word0 = JFG_GFX_CMD_SETENVCOLOR;
    dl->word1 = JFG_GFX_RAIN_ENV_COLOR;
    dl++;
    gEngineStateVar_456 = jfgGfxWordFromCursor(dl);

    for (i = 0; i < JFG_RAIN_MAX_DROPS; i++) {
        JfgRainDrop *drop = &drops[i];

        if (drop->state == JFG_RAIN_DROP_STATE_NONE) {
            continue;
        }

        drop->age += (f32)delta_frames * gEngineDataVar_831;
        if (drop->age >= JFG_RAIN_DROP_LIFETIME) {
            drop->state = JFG_RAIN_DROP_STATE_NONE;
            continue;
        }

        if (drop->state == JFG_RAIN_DROP_STATE_SPLASH) {
            dl = jfgGfxCursorFromWord(gEngineStateVar_456);
            dl->word0 = JFG_GFX_CMD_SETPRIMCOLOR;
            dl->word1 = JFG_GFX_RAIN_ENV_COLOR | ((u32)drop->alpha & 0xFFU);
            dl++;
            gEngineStateVar_456 = jfgGfxWordFromCursor(dl);

            camDoSprite(
                jfgGfxCursorAddr(&gEngineStateVar_456),
                &gEngineStateVar_457,
                jfgGfxCursorAddr(&gEngineStateVar_458),
                drop,
                gEngineDataVar_384,
                0x0E,
                0U
            );
        } else {
            JfgWeatherVtx *vtx;
            u32 vtx_phys;
            s16 y_pos;

            texDPTextureX(jfgGfxCursorAddr(&gEngineStateVar_456), jfgWordToOpaque(gEngineDataVar_385), 0x0E, 0);

            vtx = jfgVtxCursorFromWord(gEngineStateVar_458);
            vtx_phys = jfgKseg0ToPhys(vtx);

            dl = jfgGfxCursorFromWord(gEngineStateVar_456);
            dl[0].word0 = JFG_GFX_CMD_SETPRIMCOLOR;
            dl[0].word1 = JFG_GFX_RAIN_RIPPLE_COLOR;
            dl[1].word0 = JFG_GFX_CMD_VTX_BASE | (((vtx_phys & 6U) | 0x20U) << 16) | 0x30U;
            dl[1].word1 = vtx_phys;
            dl[2].word0 = JFG_GFX_RAIN_QUAD_TRI_CMD;
            dl[2].word1 = JFG_RAIN_QUAD_TRI_DATA_PHYS;
            gEngineStateVar_456 = jfgGfxWordFromCursor(&dl[3]);

            y_pos = (s16)(s32)drop->pos.y;

            vtx[0].x = (s16)(s32)((gEngineDataVar_365 * drop->age) + drop->pos.x);
            vtx[0].y = y_pos;
            vtx[0].z = (s16)(s32)((gEngineDataVar_369 * drop->age) + drop->pos.z);
            vtx[0].r = 0xFFU;
            vtx[0].g = 0xFFU;
            vtx[0].b = 0xFFU;
            vtx[0].a = 0xFFU;

            vtx[1].x = (s16)(s32)((gEngineDataVar_366 * drop->age) + drop->pos.x);
            vtx[1].y = y_pos;
            vtx[1].z = (s16)(s32)((gEngineDataVar_370 * drop->age) + drop->pos.z);
            vtx[1].r = 0xFFU;
            vtx[1].g = 0xFFU;
            vtx[1].b = 0xFFU;
            vtx[1].a = 0xFFU;

            vtx[2].x = (s16)(s32)((gEngineDataVar_367 * drop->age) + drop->pos.x);
            vtx[2].y = y_pos;
            vtx[2].z = (s16)(s32)((gEngineDataVar_371 * drop->age) + drop->pos.z);
            vtx[2].r = 0xFFU;
            vtx[2].g = 0xFFU;
            vtx[2].b = 0xFFU;
            vtx[2].a = 0xFFU;

            vtx[3].x = (s16)(s32)((gEngineDataVar_368 * drop->age) + drop->pos.x);
            vtx[3].y = y_pos;
            vtx[3].z = (s16)(s32)((gEngineDataVar_372 * drop->age) + drop->pos.z);
            vtx[3].r = 0xFFU;
            vtx[3].g = 0xFFU;
            vtx[3].b = 0xFFU;
            vtx[3].a = 0xFFU;

            gEngineStateVar_458 = jfgVtxWordFromCursor(&vtx[4]);
        }
    }

    dl = jfgGfxCursorFromWord(gEngineStateVar_456);
    dl->word0 = JFG_GFX_CMD_SETPRIMCOLOR;
    dl->word1 = JFG_GFX_COLOR_WHITE;
    dl++;
    gEngineStateVar_456 = jfgGfxWordFromCursor(dl);
}

void render_helper_17(s32 delta_frames) {
    if (gEngineDataVar_382 > 0) {
        gEngineDataVar_382 -= delta_frames;
        if (gEngineDataVar_382 <= 0) {
            if ((gEngineDataVar_377 >= JFG_RAIN_LIGHTNING_THRESHOLD) && (fxFadeOn() == 0)) {
                setupClearScreen(jfgGetClearScreenDesc());
                gEngineDataVar_416 = 0;
            }
            amSndPlay(JFG_RAIN_SFX_THUNDER, NULL);
            gEngineDataVar_382 = 0;
        }
    } else if (gEngineDataVar_374 >= JFG_RAIN_THUNDER_THRESHOLD) {
        s32 delay;

        if (gEngineDataVar_381 > 0) {
            gEngineDataVar_381 -= delta_frames;
            return;
        }

        delay = ((gEngineDataVar_374 - 0xC000) * 0x258) >> 14;
        amSndPlay(JFG_RAIN_SFX_LIGHTNING, NULL);
        gEngineDataVar_382 = delay + 0x3C;
        gEngineDataVar_381 = mathRnd(0x4B0, 0x5DC) - delay;
    }
}

void render_helper_18(s32 unused_delta) {
    JfgWeatherCam *cam = gEngineStateVar_460;
    f32 dist = 1152.0f - (f32)(gEngineDataVar_374 >> 6);
    s32 yaw = -0x8000 - (s32)cam->rot_x;
    Vec3f snd_pos;

    (void)unused_delta;

    snd_pos.x = cam->pos.x - (dist * Sinf((u32)yaw));
    snd_pos.y = cam->pos.y;
    snd_pos.z = cam->pos.z - (dist * Cosf(yaw));

    if (gEngineDataVar_387 != 0) {
        jfgSndSetXYZPos(gEngineDataVar_387, snd_pos);
    } else {
        jfgSndPlayXYZPos(JFG_RAIN_SFX_AMBIENT, snd_pos, 1U, &gEngineDataVar_387);
    }
}

void render_helper_19(void) {
    const s32 *tex_ids = jfgGetSnowTexIds();

    gEngineStateVar_463 = 0;
    gEngineStateVar_464 = 0;
    gEngineStateVar_465 = 0;
    gEngineStateVar_466 = 0;
    gEngineDataVar_356 = jfgOpaqueToWord(texLoadTexture(tex_ids[0]));
}

void render_helper_20(s32 delta_frames) {
    JfgWeatherWindState *wind = jfgGetWeatherWindState();
    JfgSnowConfig *snow_cfg = jfgGetSnowConfig();
    JfgSnowParticle *particles = jfgGetSnowParticles();
    s32 vel_x;
    s32 vel_y;
    s32 vel_z;
    s32 acc_x = 0;
    s32 acc_y = 0;
    s32 acc_z = 0;
    s32 shift_x;
    s32 shift_y;
    s32 shift_z;
    s32 step;
    s32 i;

    gEngineStateVar_463 -= delta_frames;
    if (gEngineStateVar_463 <= 0) {
        s16 angles[2];
        Vec3f dir;

        gEngineStateVar_463 = mathRnd(0xB4, 0x12C);
        angles[0] = (s16)mathRnd(-0x8000, 0x7FFF);
        angles[1] = (s16)mathRnd(-0x800, -0x400);
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = -(f32)mathRnd(0x28000, 0x58000);
        mathOneFloatPY(angles, &dir);
        gEngineStateVar_467 = (s32)dir.x;
        gEngineStateVar_468 = (s32)dir.y;
        gEngineStateVar_469 = (s32)dir.z;
    }

    vel_x = gEngineStateVar_464;
    vel_y = gEngineStateVar_465;
    vel_z = gEngineStateVar_466;
    for (step = 0; step < delta_frames; step++) {
        vel_x += (gEngineStateVar_467 - vel_x) >> 6;
        vel_y += (gEngineStateVar_468 - vel_y) >> 6;
        vel_z += (gEngineStateVar_469 - vel_z) >> 6;
        acc_x += vel_x + wind->wind_x;
        acc_y += vel_y + wind->wind_y;
        acc_z += vel_z + wind->wind_z;
    }
    gEngineStateVar_464 = vel_x;
    gEngineStateVar_465 = vel_y;
    gEngineStateVar_466 = vel_z;

    shift_x = acc_x >> 1;
    shift_y = acc_y >> 1;
    shift_z = acc_z >> 1;
    for (i = 0; i < gEngineStateVar_449; i++) {
        particles[i].x = (particles[i].x + shift_x) & snow_cfg->mask_x;
        particles[i].y = (particles[i].y + shift_y) & snow_cfg->mask_y;
        particles[i].z = (particles[i].z + shift_z) & snow_cfg->mask_z;
    }
}

void partFreeLib(void) {
    render_helper_22();
    render_helper_23();
    render_helper_21();
}

void render_helper_21(void) {
    if (partgraphics != NULL) {
        const s16 *lib_types = jfgLoadPartLibTable();
        OpaquePtr *gfx_ptrs = jfgGetPartGraphicsArray();
        s32 i;

        for (i = 0; i < partlistsize; i++) {
            switch ((u32)(u16)lib_types[i] & JFG_PART_TYPE_MASK) {
            case JFG_PART_TYPE_SPRITE:
                texFreeSprite(gfx_ptrs[i]);
                break;
            case JFG_PART_TYPE_TEX:
                texFreeTexture(gfx_ptrs[i]);
                break;
            case JFG_PART_TYPE_MODEL:
                modFreeModel(gfx_ptrs[i]);
                break;
            default:
                break;
            }
        }

        /* TODO: binary passes lib_types and partgraphics in $a0; game_api.h types mmFree(void). */
        mmFree();
        mmFree();
        partgraphics = NULL;
    }
}
