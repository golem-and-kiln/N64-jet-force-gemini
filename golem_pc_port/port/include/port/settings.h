#ifndef JFG_PORT_SETTINGS_H
#define JFG_PORT_SETTINGS_H

#include "port/controls.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define JFG_SETTINGS_VERSION 8

typedef struct {
    char graphics_api[16];   /* "auto", "vulkan", "d3d12" */
    int display_mode;        /* 0 = Windowed, 1 = Borderless, 2 = Fullscreen */
    bool widescreen;
    bool enhanced_visuals;
    bool native_res;         /* true -> Desktop Native */
    int width;               /* 0 -> auto / desktop native */
    int height;              /* 0 -> auto / desktop native */
    int internal_scale;      /* 1..4 */
    bool vsync;
    int fps_cap;             /* 0 = uncapped/native, else 30..240 */
    int msaa;                /* 1, 2, 4, 8 */
    int texture_filter;      /* 0 = Smooth, 1 = Sharp */
    float sharpen;           /* 0.0 .. 1.0 */
    float fov;               /* Vertical FOV in degrees (45..90, default 60.0f) */
    bool first_person;       /* First-Person Perspective ("hand shows weapon") */
} JfgVideoSettings;

typedef struct {
    int master_volume;       /* 0 .. 100 */
    bool mute;
} JfgAudioSettings;

typedef struct {
    int version;
    char rom_path[512];
    float fast_forward_speed;
    bool pause_while_open;
    JfgVideoSettings video;
    JfgAudioSettings audio;
    JfgControlConfig controls;
} JfgPortSettings;

const char *port_default_rom_path(void);
void port_settings_default(JfgPortSettings *out);
bool port_settings_load(const char *path, JfgPortSettings *out);
bool port_settings_save(const char *path, const JfgPortSettings *in);
void port_ensure_dir(const char *dir_path);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_SETTINGS_H */
