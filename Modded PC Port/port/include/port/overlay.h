#ifndef JFG_PORT_OVERLAY_H
#define JFG_PORT_OVERLAY_H

#include "port/settings.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SDL_Window SDL_Window;
typedef union SDL_Event SDL_Event;

typedef struct {
    JfgN64Pad pad0;
    const char *rom_id;
    const char *rom_title;
    const char *graphics_api;
    uint64_t dl_count;
    uint64_t frame_count;
    uint32_t sample_rate;
    uint64_t audio_calls;
    bool fast_forward;
} JfgOverlayStats;

bool JfgOverlay_Init(void);
void JfgOverlay_SetMainWindow(void *sdl_window);
void JfgOverlay_Shutdown(void);
void JfgOverlay_SetOpen(bool open);
bool JfgOverlay_IsOpen(void);
void JfgOverlay_OpenBugReportModal(void);
void JfgOverlay_SetBugReportThumbRgba(const uint8_t *rgba, int w, int h, int pitch);
bool JfgOverlay_IsBugReportOpen(void);
bool JfgOverlay_IsOverlayWindowId(unsigned window_id);
bool JfgOverlay_ProcessSdlEvent(const SDL_Event *ev);
unsigned JfgOverlay_Render(JfgPortSettings *settings,
                           const JfgOverlayStats *stats,
                           const char *settings_path,
                           const char *reports_dir,
                           char *status_msg,
                           size_t status_cap);

/* F12 Bug-Report staging + ZIP packager (implemented in port/overlay/bug_report.c) */
void JfgBugReport_Init(const char *reports_dir, const char *settings_path);
bool JfgBugReport_Begin(const uint8_t *rgba,
                        int shot_w,
                        int shot_h,
                        int shot_pitch,
                        const JfgPortSettings *settings,
                        const JfgOverlayStats *stats);
bool JfgBugReport_Save(const char *note,
                       bool include_shot,
                       bool include_audio,
                       char *out_zip_path,
                       size_t out_zip_cap);
void JfgBugReport_Cancel(void);
bool JfgBugReport_IsActive(void);
const char *JfgBugReport_ActiveId(void);
bool JfgBugReport_HasShot(void);
bool JfgBugReport_HasAudio(void);
uint64_t JfgBugReport_ShotBytes(void);
uint64_t JfgBugReport_AudioBytes(void);
uint64_t JfgBugReport_BaseBytes(void);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_OVERLAY_H */
