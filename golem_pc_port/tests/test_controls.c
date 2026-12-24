#include "port/controls.h"
#include "port/menu_mouse.h"
#include "port/settings.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JFG_CHECK(cond)                                                          \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK FAILED (%s:%d): %s\n", __FILE__, __LINE__, #cond); \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

static void test_profile_parsing(void) {
    JFG_CHECK(JfgControls_ParseProfile(NULL) == JFG_PROFILE_MODERN);
    JFG_CHECK(JfgControls_ParseProfile("") == JFG_PROFILE_MODERN);
    JFG_CHECK(JfgControls_ParseProfile("Auto") == JFG_PROFILE_MODERN);
    JFG_CHECK(JfgControls_ParseProfile("Retro N64") == JFG_PROFILE_CLASSIC);
    JFG_CHECK(JfgControls_ParseProfile("Classic") == JFG_PROFILE_CLASSIC);
    JFG_CHECK(JfgControls_ParseProfile("Modern Twin Stick") == JFG_PROFILE_MODERN);
    JFG_CHECK(JfgControls_ParseProfile("modern_twin_stick") == JFG_PROFILE_MODERN);
    JFG_CHECK(JfgControls_ParseProfile("Modern") == JFG_PROFILE_MODERN);
    JFG_CHECK(JfgControls_ParseProfile("Mouse & Keyboard") == JFG_PROFILE_MKB);
    JFG_CHECK(JfgControls_ParseProfile("mkb") == JFG_PROFILE_MKB);
    JFG_CHECK(JfgControls_ParseProfile("Custom") == JFG_PROFILE_CUSTOM);
    JFG_CHECK(strcmp(JfgControls_ProfileDisplayName(JFG_PROFILE_MKB), "MKB") == 0);
}

static void test_retro_mapping_and_swaps(void) {
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    cfg.classic_controls = true;

    JfgXboxInput in;
    memset(&in, 0, sizeof(in));
    in.a = true;
    in.x = true;
    in.start = true;
    in.lt = 1.0f;         /* Default Z */
    in.back_select = true;/* Default L */
    in.rt = 1.0f;         /* R */
    in.rx = 1.0f;         /* C-Right */
    in.lx = 1.0f;
    in.dpad_up = true;

    JfgN64Pad pad;
    JfgControls_MapXboxToN64(&in, &cfg, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_A) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_B) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_START) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_Z) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_L) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_R) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_C_RIGHT) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_DPAD_UP) != 0);
    JFG_CHECK(pad.stick_x == JFG_N64_STICK_MAX);
    JFG_CHECK(pad.stick_y == 0);

    /* swap_z_and_l flips LT->L and Select->Z */
    memset(&in, 0, sizeof(in));
    in.lt = 1.0f;
    cfg.swap_z_and_l = true;
    JfgControls_MapXboxToN64(&in, &cfg, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_L) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_Z) == 0);

    memset(&in, 0, sizeof(in));
    in.back_select = true;
    JfgControls_MapXboxToN64(&in, &cfg, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_Z) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_L) == 0);

    /* swap_left_stick_and_dpad swaps Left Stick <-> N64 D-Pad and D-Pad <-> N64 Analog Stick */
    cfg.swap_z_and_l = false;
    cfg.swap_left_stick_and_dpad = true;
    memset(&in, 0, sizeof(in));
    in.dpad_right = true;
    in.dpad_up = true;
    in.ly = -1.0f;
    JfgControls_MapXboxToN64(&in, &cfg, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_DPAD_DOWN) != 0);
    JFG_CHECK(pad.stick_x > 50 && pad.stick_y > 50);
}

static void test_deadzone_and_sensitivity(void) {
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    cfg.stick_deadzone = 0.20f;

    JfgXboxInput in;
    memset(&in, 0, sizeof(in));
    /* Circular radial deadzone: (0.10, -0.15) has mag ~0.180 < 0.20 -> silenced */
    in.lx = 0.10f;
    in.ly = -0.15f;
    JfgN64Pad pad;
    JfgControls_MapXboxToN64(&in, &cfg, &pad);
    JFG_CHECK(pad.stick_x == 0 && pad.stick_y == 0);

    in.lx = 0.60f;
    JfgControls_MapXboxToN64(&in, &cfg, &pad);
    JFG_CHECK(pad.stick_x > 35 && pad.stick_x < 50);

    float hip = JfgControls_ComputeEffectiveMouseSens(2.0f, false);
    float ads = JfgControls_ComputeEffectiveMouseSens(2.0f, true);
    JFG_CHECK(fabsf(hip - 2.0f) < 1e-4f);
    JFG_CHECK(fabsf(ads - 1.6f) < 1e-4f);
}

static void test_custom_bindings(void) {
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    snprintf(cfg.profile_name, sizeof(cfg.profile_name), "%s", "Custom");
    cfg.custom_bindings[JFG_KB_A] = (JfgCustomBinding){ JFG_BIND_KEY, 44, 0 }; /* Space */
    cfg.custom_bindings[JFG_KB_Z] = (JfgCustomBinding){ JFG_BIND_JOY_BUTTON, 7, 0 };

    JfgRawControllerSnapshot raw;
    memset(&raw, 0, sizeof(raw));
    raw.key_down[44] = 1;
    raw.joy_buttons[7] = 1;
    raw.gc_axes[1] = -1.0f; /* Up */

    JfgN64Pad pad;
    JfgControls_MapCustomToN64(&raw, &cfg, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_A) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_Z) != 0);
    JFG_CHECK(pad.stick_y == JFG_N64_STICK_MAX);
}

static void test_menu_mouse_projection_and_suppression(void) {
    float nx = 0.0f, ny = 0.0f;

    /* 4:3 (1280x960) full-frame mapping */
    JfgMenuMouse_WindowToN64(640.0f, 480.0f, 1280, 960, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);

    /* 16:9 (1920x1080) centered 4:3 box spans x=[240..1680] */
    JfgMenuMouse_WindowToN64(960.0f, 540.0f, 1920, 1080, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(240.0f, 0.0f, 1920, 1080, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 0.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(1680.0f, 1080.0f, 1920, 1080, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 240.0f) < 1e-3f);

    /* JFG Start Screen OPTIONS icon at (232, 172) in 1280x720 (box x=[160..1120]) */
    const float opts_mx = 160.0f + (232.0f / 320.0f) * 960.0f;
    const float opts_my = (172.0f / 240.0f) * 720.0f;
    JfgMenuMouse_WindowToN64(opts_mx, opts_my, 1280, 720, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 232.0f) < 1e-3f && fabsf(ny - 172.0f) < 1e-3f);

    /* 21:9 (2560x1080) centered 4:3 box spans x=[560..2000] */
    JfgMenuMouse_WindowToN64(560.0f, 540.0f, 2560, 1080, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(2000.0f, 540.0f, 2560, 1080, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);

    /* Non-widescreen (Original 4:3 pillarboxed inside 16:9 / 21:9) uses the same centered 4:3 box */
    JfgMenuMouse_WindowToN64(240.0f, 0.0f, 1920, 1080, false, &nx, &ny);
    JFG_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 0.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(1680.0f, 1080.0f, 1920, 1080, false, &nx, &ny);
    JFG_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 240.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(560.0f, 540.0f, 2560, 1080, false, &nx, &ny);
    JFG_CHECK(fabsf(nx - 0.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(2000.0f, 540.0f, 2560, 1080, false, &nx, &ny);
    JFG_CHECK(fabsf(nx - 320.0f) < 1e-3f && fabsf(ny - 120.0f) < 1e-3f);

    /* Tall / portrait window (1080x1920, aspect < 4/3) letterboxes 4:3 box into y=[555..1365] */
    JfgMenuMouse_WindowToN64(540.0f, 555.0f, 1080, 1920, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 0.0f) < 1e-3f);
    JfgMenuMouse_WindowToN64(540.0f, 1365.0f, 1080, 1920, true, &nx, &ny);
    JFG_CHECK(fabsf(nx - 160.0f) < 1e-3f && fabsf(ny - 240.0f) < 1e-3f);

    /* Menu mode suppresses LMB->Z and RMB->R in Mouse & Keyboard profile */
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    snprintf(cfg.profile_name, sizeof(cfg.profile_name), "%s", "Mouse & Keyboard");
    JfgControls_Init();
    JfgControls_FeedMouseButton(1, true);
    JfgControls_FeedMouseButton(3, true);

    JfgControls_SetMenuMode(true);
    JFG_CHECK(JfgControls_IsMenuMode() == true);
    JfgControls_Poll(&cfg);
    JfgN64Pad pad;
    JfgControls_GetN64Pad(0, &pad);
    JFG_CHECK((pad.buttons & (JFG_N64_Z | JFG_N64_R)) == 0);

    JfgControls_SetMenuMode(false);
    JFG_CHECK(JfgControls_IsMenuMode() == false);
    JfgControls_Poll(&cfg);
    JfgControls_GetN64Pad(0, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_Z) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_R) != 0);
    JfgControls_Shutdown();

    /* Scancode-to-keyboard-key table mapping ('1'..'9','0','A'..'Z','-',' ','.',BS,Enter,Esc) */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(30) == 0);   /* '1' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(38) == 8);   /* '9' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(39) == 9);   /* '0' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(4) == 10);   /* 'A' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(29) == 35);  /* 'Z' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(45) == 36);  /* '-' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(44) == 37);  /* ' ' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(55) == 38);  /* '.' */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(42) == 39);  /* Backspace */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(40) == 40);  /* Return -> END */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(88) == 40);  /* KP_Enter -> END */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(41) == -2);  /* Escape -> Back */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(89) == 0);   /* KP_1 */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(97) == 8);   /* KP_9 */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(98) == 9);   /* KP_0 */
    JFG_CHECK(JfgMenuMouse_ScancodeToKbKey(58) == -1);  /* F1 -> unmapped */
}

static void test_smart_control_filter(void) {
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    JfgControls_Init();
    JfgControls_SetOverlayOpen(false);
    JfgControls_SetActiveInputDevice(JFG_INPUT_DEVICE_CONTROLLER);

    JFG_CHECK(JfgControls_GetEffectiveProfile(&cfg) == JFG_PROFILE_MODERN);
    cfg.classic_controls = true;
    JFG_CHECK(JfgControls_GetEffectiveProfile(&cfg) == JFG_PROFILE_CLASSIC);
    cfg.classic_controls = false;

    JfgControls_SetKeyScancode(58, true); /* F1 */
    JfgControls_SetKeyScancode(65, true); /* F8 */
    JfgControls_SetKeyScancode(226, true); /* LAlt */
    JFG_CHECK(JfgControls_GetActiveInputDevice() == JFG_INPUT_DEVICE_CONTROLLER);

    JfgControls_SetOverlayOpen(true);
    JfgControls_SetKeyScancode(26, true);
    JfgControls_FeedMouseButton(1, true);
    JfgControls_SetOverlayOpen(false);
    JFG_CHECK(JfgControls_GetActiveInputDevice() == JFG_INPUT_DEVICE_CONTROLLER);
    JfgControls_SetKeyScancode(26, false);
    JfgControls_FeedMouseButton(1, false);

    JfgControls_SetKeyScancode(26, true); /* W */
    JFG_CHECK(JfgControls_GetEffectiveProfile(&cfg) == JFG_PROFILE_MKB);
    JfgControls_SetKeyScancode(26, false);
    JfgControls_NoteControllerActivity();
    JFG_CHECK(JfgControls_GetEffectiveProfile(&cfg) == JFG_PROFILE_MODERN);

    cfg.custom_controls = true;
    JFG_CHECK(JfgControls_GetEffectiveProfile(&cfg) == JFG_PROFILE_CUSTOM);
    JfgControls_Shutdown();
}

static void test_radial_deadzone(void) {
    float ox = 1.0f, oy = 1.0f;

    /* Inside deadzone -> exact silence */
    JfgControls_ApplyRadialDeadzone(0.10f, -0.10f, 0.20f, &ox, &oy);
    JFG_CHECK(ox == 0.0f && oy == 0.0f);

    /* Outer-cap saturation at 0.96 -> 1.0 */
    JfgControls_ApplyRadialDeadzone(0.96f, 0.0f, 0.15f, &ox, &oy);
    JFG_CHECK(fabsf(ox - 1.0f) < 1e-4f && fabsf(oy) < 1e-4f);

    /* Circular diagonal normalization: (1, 1) -> magnitude <= 1.0 */
    JfgControls_ApplyRadialDeadzone(1.0f, 1.0f, 0.15f, &ox, &oy);
    const float mag = sqrtf(ox * ox + oy * oy);
    JFG_CHECK(mag <= 1.0001f && mag > 0.99f);
    JFG_CHECK(fabsf(ox - oy) < 1e-4f);
}

static void test_twin_stick_camera_curve(void) {
    JfgTwinStickCamState st;
    memset(&st, 0, sizeof(st));
    float yv = 0.0f, pv = 0.0f;

    /* Deadzoned tiny input returns 0 */
    float dzx = 1.0f, dzy = 1.0f;
    JfgControls_ApplyRadialDeadzone(0.05f, -0.05f, 0.15f, &dzx, &dzy);
    JfgControls_StepTwinStickCameraVel(dzx, dzy, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv, &pv);
    JFG_CHECK(yv == 0.0f && pv == 0.0f);

    /* Progressive cubic curve: 0.5 deflection < 0.5 * full deflection */
    memset(&st, 0, sizeof(st));
    float yv_half = 0.0f, yv_full = 0.0f;
    JfgControls_StepTwinStickCameraVel(0.5f, 0.0f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv_half, &pv);
    memset(&st, 0, sizeof(st));
    JfgControls_StepTwinStickCameraVel(1.0f, 0.0f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv_full, &pv);
    JFG_CHECK(yv_half > 0.0f && yv_full > 0.0f);
    JFG_CHECK(yv_half < yv_full * 0.5f);

    /* Sustained outer-rim boost (mag >= 0.72) ramps velocity up over frames */
    memset(&st, 0, sizeof(st));
    float yv_f1 = 0.0f, yv_later = 0.0f;
    JfgControls_StepTwinStickCameraVel(0.95f, 0.0f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv_f1, &pv);
    for (int i = 0; i < 40; i++) {
        JfgControls_StepTwinStickCameraVel(0.95f, 0.0f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv_later, &pv);
    }
    JFG_CHECK(yv_later > yv_f1);
    JFG_CHECK(st.accel_ramp > 0.0f);

    /* Direction reversal resets accel_ramp */
    JfgControls_StepTwinStickCameraVel(-0.95f, 0.0f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv, &pv);
    JFG_CHECK(st.accel_ramp < 0.1f);

    /* Stick release decays velocity back to 0.0f */
    for (int i = 0; i < 120; i++) {
        JfgControls_StepTwinStickCameraVel(0.0f, 0.0f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv, &pv);
    }
    JFG_CHECK(fabsf(yv) < 1e-4f && fabsf(pv) < 1e-4f);

    /* Independent invert_x / invert_y */
    float yv_n = 0.0f, pv_n = 0.0f, yv_ix = 0.0f, pv_ix = 0.0f, yv_iy = 0.0f, pv_iy = 0.0f;
    memset(&st, 0, sizeof(st));
    JfgControls_StepTwinStickCameraVel(0.6f, 0.6f, 1.0f, false, 1.0f, false, false, 1.0f, &st, &yv_n, &pv_n);
    memset(&st, 0, sizeof(st));
    JfgControls_StepTwinStickCameraVel(0.6f, 0.6f, 1.0f, false, 1.0f, true, false, 1.0f, &st, &yv_ix, &pv_ix);
    memset(&st, 0, sizeof(st));
    JfgControls_StepTwinStickCameraVel(0.6f, 0.6f, 1.0f, false, 1.0f, false, true, 1.0f, &st, &yv_iy, &pv_iy);
    JFG_CHECK(fabsf(yv_ix + yv_n) < 1e-4f && fabsf(pv_ix - pv_n) < 1e-4f);
    JFG_CHECK(fabsf(yv_iy - yv_n) < 1e-4f && fabsf(pv_iy + pv_n) < 1e-4f);

    /* ADS and zoom > 1.0f scale velocity down */
    float yv_ads = 0.0f, yv_zoom = 0.0f;
    memset(&st, 0, sizeof(st));
    JfgControls_StepTwinStickCameraVel(0.6f, 0.0f, 1.0f, true, 1.0f, false, false, 1.0f, &st, &yv_ads, &pv);
    memset(&st, 0, sizeof(st));
    JfgControls_StepTwinStickCameraVel(0.6f, 0.0f, 1.0f, true, 2.0f, false, false, 1.0f, &st, &yv_zoom, &pv);
    JFG_CHECK(fabsf(yv_ads) < fabsf(yv_n));
    JFG_CHECK(fabsf(yv_zoom) < fabsf(yv_ads));
}

static void test_capture_predicate_and_click_through(void) {
    /* True ONLY when MKB && !overlay && focused && in_gameplay && !in_menu */
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_MKB, false, true, true, false) == true);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_MODERN, false, true, true, false) == false);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_CLASSIC, false, true, true, false) == false);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_CUSTOM, false, true, true, false) == false);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_MKB, true, true, true, false) == false);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_MKB, false, false, true, false) == false);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_MKB, false, true, false, false) == false);
    JFG_CHECK(JfgControls_ShouldCaptureRelativeMouse(JFG_PROFILE_MKB, false, true, true, true) == false);

    /* Click-through latch across gameplay resume */
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    snprintf(cfg.profile_name, sizeof(cfg.profile_name), "%s", "Mouse & Keyboard");
    JfgControls_Init();
    JfgControls_SetOverlayOpen(false);
    JfgControls_SetMenuMode(false);
    JfgControls_FeedMouseButton(1, true);
    JfgControls_OnGameplayResume();
    JfgControls_Poll(&cfg);
    JfgN64Pad pad;
    JfgControls_GetN64Pad(0, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_Z) == 0);

    /* Still held before release -> still latched */
    JfgControls_Poll(&cfg);
    JfgControls_GetN64Pad(0, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_Z) == 0);

    /* Release and press again -> fires Z */
    JfgControls_FeedMouseButton(1, false);
    JfgControls_Poll(&cfg);
    JfgControls_FeedMouseButton(1, true);
    JfgControls_Poll(&cfg);
    JfgControls_GetN64Pad(0, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_Z) != 0);
    JfgControls_FeedMouseButton(1, false);
    JfgControls_Shutdown();
}

static void test_modern_isolation_and_menu_dpad(void) {
    JfgControlConfig cfg;
    JfgControls_InitDefaultConfig(&cfg);
    cfg.classic_controls = false; /* Modern */

    JfgXboxInput in;
    memset(&in, 0, sizeof(in));
    in.rx = 1.0f;
    in.ry = 1.0f;
    in.a = true;
    in.b = true;

    JfgN64Pad pad;
    JfgControls_MapXboxToN64WithMenu(&in, &cfg, false, &pad);
    JFG_CHECK((pad.buttons & (JFG_N64_C_UP | JFG_N64_C_DOWN | JFG_N64_C_LEFT | JFG_N64_C_RIGHT)) == 0);

    /* Classic DOES map Right Stick -> C-buttons */
    cfg.classic_controls = true;
    JfgControls_MapXboxToN64WithMenu(&in, &cfg, false, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_C_RIGHT) != 0);

    /* Modern menu_mode maps Left Stick -> D-Pad and preserves Confirm/Cancel */
    cfg.classic_controls = false;
    memset(&in, 0, sizeof(in));
    in.lx = 0.9f;
    in.ly = 0.9f; /* up in canonical JfgXboxInput convention */
    in.a = true;
    in.b = true;
    JfgControls_MapXboxToN64WithMenu(&in, &cfg, true, &pad);
    JFG_CHECK((pad.buttons & JFG_N64_DPAD_RIGHT) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_DPAD_UP) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_A) != 0);
    JFG_CHECK((pad.buttons & JFG_N64_B) != 0);
}

static void test_settings_roundtrip_and_aliases(void) {
    const char *tmp_path = "test_jfg_settings_tmp.json";
    JfgPortSettings out_s, in_s;
    port_settings_default(&out_s);
    JFG_CHECK(out_s.video.first_person == false);
    out_s.video.first_person = true;
    out_s.controls.twin_stick_sensitivity = 1.75f;
    out_s.controls.mouse_sensitivity = 2.25f;
    out_s.controls.invert_look_x = true;
    out_s.controls.invert_look_y = true;

    JFG_CHECK(port_settings_save(tmp_path, &out_s));
    JFG_CHECK(port_settings_load(tmp_path, &in_s));
    JFG_CHECK(in_s.video.first_person == true);
    JFG_CHECK(fabsf(in_s.controls.twin_stick_sensitivity - 1.75f) < 1e-4f);
    JFG_CHECK(fabsf(in_s.controls.mouse_sensitivity - 2.25f) < 1e-4f);
    JFG_CHECK(in_s.controls.invert_look_x == true);
    JFG_CHECK(in_s.controls.invert_look_y == true);

    out_s.video.first_person = false;
    JFG_CHECK(port_settings_save(tmp_path, &out_s));
    JFG_CHECK(port_settings_load(tmp_path, &in_s));
    JFG_CHECK(in_s.video.first_person == false);

    /* Legacy alias keys */
    FILE *f = fopen(tmp_path, "wb");
    JFG_CHECK(f != NULL);
    const char *legacy_json =
        "{\n"
        "  \"controls\": {\n"
        "    \"stick_sensitivity\": 1.4,\n"
        "    \"invert_x\": true,\n"
        "    \"invert_y\": false\n"
        "  }\n"
        "}\n";
    JFG_CHECK(fwrite(legacy_json, 1, strlen(legacy_json), f) == strlen(legacy_json));
    fclose(f);

    JFG_CHECK(port_settings_load(tmp_path, &in_s));
    JFG_CHECK(fabsf(in_s.controls.twin_stick_sensitivity - 1.4f) < 1e-4f);
    JFG_CHECK(in_s.controls.invert_look_x == true);
    JFG_CHECK(in_s.controls.invert_look_y == false);
    remove(tmp_path);
}

int main(void) {
    test_profile_parsing();
    test_retro_mapping_and_swaps();
    test_deadzone_and_sensitivity();
    test_custom_bindings();
    test_menu_mouse_projection_and_suppression();
    test_smart_control_filter();
    test_radial_deadzone();
    test_twin_stick_camera_curve();
    test_capture_predicate_and_click_through();
    test_modern_isolation_and_menu_dpad();
    test_settings_roundtrip_and_aliases();
    printf("[test_controls] All JFG control mapping unit tests passed.\n");
    return 0;
}
