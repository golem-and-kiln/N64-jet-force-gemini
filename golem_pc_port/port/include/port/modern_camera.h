#ifndef JFG_PORT_MODERN_CAMERA_H
#define JFG_PORT_MODERN_CAMERA_H

#include "port/controls.h"
#include "recomp.h"

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void JfgModernCamera_SetConfig(const JfgControlConfig *cfg);
void JfgModernCamera_SetRuntimeState(bool overlay_open, bool relative_mouse_active);
void JfgModernCamera_SetInGameplay(bool in_gameplay);
void JfgModernCamera_SetBackpedalHeld(bool held);
bool JfgModernCamera_ShouldDrawCrosshairDot(void);
void JfgModernCamera_SetFirstPerson(bool enabled);
bool JfgModernCamera_IsFirstPersonEnabled(void);
bool JfgModernCamera_IsFirstPersonActive(void);
void JfgModernCamera_ResetState(void);

void jfg_hook_modern_player_cam_entry(uint8_t *rdram, recomp_context *ctx);
int  jfg_hook_modern_free_camera(uint8_t *rdram, recomp_context *ctx);
int  jfg_hook_modern_manual_aim(uint8_t *rdram, recomp_context *ctx);
void jfg_hook_modern_aim_camera_post(uint8_t *rdram, recomp_context *ctx);
void jfg_hook_modern_sidekick_input(uint8_t *rdram, recomp_context *ctx);
int  jfg_hook_modern_player_alpha(uint8_t *rdram, recomp_context *ctx);
void jfg_hook_modern_body_mask_pre(uint8_t *rdram, recomp_context *ctx);
void jfg_hook_modern_body_mask_post(uint8_t *rdram, recomp_context *ctx);
void jfg_hook_modern_viewmodel_pre(uint8_t *rdram, recomp_context *ctx);
void jfg_hook_modern_viewmodel_post(uint8_t *rdram, recomp_context *ctx);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_MODERN_CAMERA_H */
