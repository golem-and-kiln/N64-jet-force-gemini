#ifndef JFG_PORT_MENU_MOUSE_H
#define JFG_PORT_MENU_MOUSE_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Golem Universal 4:3-in-Widescreen Virtual UI Coordinate Projection (320x240 base) */
static inline void JfgMenuMouse_WindowToN64(
    float mx,
    float my,
    int win_w,
    int win_h,
    bool widescreen,
    float *out_nx,
    float *out_ny)
{
    (void)widescreen;
    float nx = 160.0f;
    float ny = 120.0f;
    if (win_w > 0 && win_h > 0) {
        const float fw = (float)win_w;
        const float fh = (float)win_h;
        const float aspect = fw / fh;
        const float base_aspect = 4.0f / 3.0f;
        if (aspect > (base_aspect + 0.001f)) {
            const float box_w = fh * base_aspect;
            const float box_x = (fw - box_w) * 0.5f;
            nx = ((mx - box_x) / box_w) * 320.0f;
            ny = (my / fh) * 240.0f;
        } else if (aspect < (base_aspect - 0.001f)) {
            const float box_h = fw / base_aspect;
            const float box_y = (fh - box_h) * 0.5f;
            nx = (mx / fw) * 320.0f;
            ny = ((my - box_y) / box_h) * 240.0f;
        } else {
            nx = (mx / fw) * 320.0f;
            ny = (my / fh) * 240.0f;
        }
    }
    if (out_nx) *out_nx = nx;
    if (out_ny) *out_ny = ny;
}

/* Maps an SDL2 scancode to Jet Force Gemini's 41-key Enter Game Label table (0..40),
 * -2 for Escape (Cancel/Back), or -1 if unmapped. Zero SDL header dependency. */
static inline int JfgMenuMouse_ScancodeToKbKey(int sdl_scancode)
{
    if (sdl_scancode >= 4 && sdl_scancode <= 29) {
        return 10 + (sdl_scancode - 4); /* SDL_SCANCODE_A..Z -> 10..35 ('A'..'Z') */
    }
    if (sdl_scancode >= 30 && sdl_scancode <= 38) {
        return sdl_scancode - 30;       /* SDL_SCANCODE_1..9 -> 0..8 ('1'..'9') */
    }
    if (sdl_scancode >= 89 && sdl_scancode <= 97) {
        return sdl_scancode - 89;       /* SDL_SCANCODE_KP_1..KP_9 -> 0..8 */
    }
    switch (sdl_scancode) {
    case 39: /* SDL_SCANCODE_0 */
    case 98: /* SDL_SCANCODE_KP_0 */
        return 9;
    case 45: /* SDL_SCANCODE_MINUS */
    case 86: /* SDL_SCANCODE_KP_MINUS */
        return 36; /* '-' */
    case 44: /* SDL_SCANCODE_SPACE */
        return 37; /* ' ' */
    case 55: /* SDL_SCANCODE_PERIOD */
    case 99: /* SDL_SCANCODE_KP_PERIOD */
        return 38; /* '.' */
    case 42: /* SDL_SCANCODE_BACKSPACE */
        return 39; /* Backspace */
    case 40: /* SDL_SCANCODE_RETURN */
    case 88: /* SDL_SCANCODE_KP_ENTER */
        return 40; /* END / Confirm */
    case 41: /* SDL_SCANCODE_ESCAPE */
        return -2; /* Cancel / Back */
    default:
        return -1;
    }
}

void JfgMenuMouse_Init(void);
void JfgMenuMouse_OnMotion(float mx, float my, int win_w, int win_h);
void JfgMenuMouse_OnButton(int sdl_button, bool pressed, float mx, float my, int win_w, int win_h);
void JfgMenuMouse_OnWheel(int wheel_y);
void JfgMenuMouse_OnKey(int sdl_scancode, bool is_repeat);
void JfgMenuMouse_ClearInput(void);

bool JfgMenuMouse_IsInMenu(const uint8_t *rdram);
bool JfgMenuMouse_IsInGameplay(const uint8_t *rdram);
bool JfgMenuMouse_IsTypingMode(const uint8_t *rdram);
bool JfgMenuMouse_ApplyToPad(
    uint8_t *rdram,
    bool widescreen,
    bool overlay_open,
    uint16_t *buttons,
    float *stick_x,
    float *stick_y);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_MENU_MOUSE_H */
