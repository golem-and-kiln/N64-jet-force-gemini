#ifndef JFG_PORT_RT64_CONTEXT_HPP
#define JFG_PORT_RT64_CONTEXT_HPP

#include "port/settings.h"
#include <ultramodern/renderer_context.hpp>

#include <cstdint>
#include <vector>

void JfgRenderer_SetVideoSettings(const JfgVideoSettings *vs);
void JfgRenderer_SetFastForward(bool enabled);
void JfgRenderer_GetLiveClientSize(int *out_w, int *out_h);
void JfgRenderer_SetDataDir(const char *dir);
const char *JfgRenderer_GetChosenApiName(void);
uint64_t JfgRenderer_GetDlCount(void);
uint64_t JfgRenderer_GetFrameCount(void);
uint32_t JfgRenderer_GetScreenUpdates(void);
uint32_t JfgRenderer_GetScreenFb(void);
bool JfgRenderer_CaptureScreenshot(std::vector<uint8_t> &out_rgba, int &out_w, int &out_h, int &out_pitch);
ultramodern::renderer::callbacks_t jfg_get_renderer_callbacks(void);

#endif /* JFG_PORT_RT64_CONTEXT_HPP */
