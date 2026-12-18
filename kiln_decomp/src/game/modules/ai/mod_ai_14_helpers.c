/* Jet Force Gemini AI module: light, lens-flare, flare-switch, and wave-swell object initializers. */

#include "game_api.h"
#include "subsystems/wave7_mods_ai_b06.h"

void rgbalightInit(OpaquePtr obj_raw, s32 romdef_arg) {
    JfgLightModObj *obj = obj_raw;

    obj->light_ptr = jfgRgbaLightAddRomdef(obj_raw, romdef_arg);
}

void lensflareInit(OpaquePtr obj_raw, OpaquePtr setup_raw) {
    JfgLightModObj *obj = obj_raw;
    const JfgLensFlareSetup *setup = setup_raw;
    JfgLensFlareCamLightDesc desc;

    desc.flags = (setup->alt_flag_0E != 0) ? JFG_LENSFLARE_FLAG_ALT : JFG_LENSFLARE_FLAG_BASE;
    if (setup->light_enable_0F != 0) {
        desc.flags |= JFG_LENSFLARE_FLAG_EXTRA;
    }
    desc.sprite_id = (setup->sprite_enable_10 != 0) ? JFG_LENSFLARE_SPRITE_ACTIVE : -1;

    desc.size_byte = JFG_LENSFLARE_SIZE_BYTE;
    desc.rot_x = setup->rot_x;
    desc.rot_y = setup->rot_y;
    desc.rot_z = 0;
    desc.offset.x = 0.0f;
    desc.offset.y = 0.0f;
    desc.offset.z = 0.0f;
    desc.r = setup->r;
    desc.g = setup->g;
    desc.b = setup->b;
    desc.a = setup->a;
    desc.vis_dist = JFG_LENSFLARE_VIS_DIST;
    desc.flash_dist = JFG_LENSFLARE_FLASH_DIST;
    desc.joint_idx = -1;
    desc.init_visible = 1U;

    obj->camlight_ptr = jfgLensFlareAddCamlight(obj, &desc);
}

void flareswitchInit(OpaquePtr obj_raw, OpaquePtr setup_raw, s32 unused_arg) {
    JfgLightModObj *obj = obj_raw;
    const JfgLensFlareSetup *setup = setup_raw;

    (void)unused_arg;
    obj->scale = (f32)setup->rot_y / 40.0f;
}

void waveswellInit(s32 unused_arg0, s32 unused_arg1, s32 unused_arg2) {
    (void)unused_arg0;
    (void)unused_arg1;
    (void)unused_arg2;
}
