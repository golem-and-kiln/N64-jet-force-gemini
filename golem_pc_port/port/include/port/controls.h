#ifndef JFG_PORT_CONTROLS_H
#define JFG_PORT_CONTROLS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define JFG_MAX_PADS 4
#define JFG_N64_STICK_MAX 85

/* N64 controller button bitmasks (OSContPad.button) */
#define JFG_N64_C_RIGHT    0x0001u
#define JFG_N64_C_LEFT     0x0002u
#define JFG_N64_C_DOWN     0x0004u
#define JFG_N64_C_UP       0x0008u
#define JFG_N64_R          0x0010u
#define JFG_N64_L          0x0020u
#define JFG_N64_DPAD_RIGHT 0x0100u
#define JFG_N64_DPAD_LEFT  0x0200u
#define JFG_N64_DPAD_DOWN  0x0400u
#define JFG_N64_DPAD_UP    0x0800u
#define JFG_N64_START      0x1000u
#define JFG_N64_Z          0x2000u
#define JFG_N64_B          0x4000u
#define JFG_N64_A          0x8000u

typedef enum {
    JFG_PROFILE_CLASSIC = 0,
    JFG_PROFILE_RETRO_N64 = 0,
    JFG_PROFILE_MODERN = 1,
    JFG_PROFILE_MODERN_TWIN_STICK = 1,
    JFG_PROFILE_MKB = 2,
    JFG_PROFILE_MOUSE_KEYBOARD = 2,
    JFG_PROFILE_CUSTOM = 3,
    JFG_PROFILE_COUNT = 4
} JfgControlProfile;

typedef enum {
    JFG_INPUT_DEVICE_CONTROLLER = 0,
    JFG_INPUT_DEVICE_MKB = 1
} JfgInputDevice;

typedef enum {
    JFG_KB_STICK_UP = 0,
    JFG_KB_STICK_DOWN = 1,
    JFG_KB_STICK_LEFT = 2,
    JFG_KB_STICK_RIGHT = 3,
    JFG_KB_A = 4,
    JFG_KB_B = 5,
    JFG_KB_C_UP = 6,
    JFG_KB_C_DOWN = 7,
    JFG_KB_C_LEFT = 8,
    JFG_KB_C_RIGHT = 9,
    JFG_KB_Z = 10,
    JFG_KB_R = 11,
    JFG_KB_L = 12,
    JFG_KB_START = 13,
    JFG_KB_DPAD_UP = 14,
    JFG_KB_DPAD_DOWN = 15,
    JFG_KB_DPAD_LEFT = 16,
    JFG_KB_DPAD_RIGHT = 17,
    JFG_KB_COUNT = 18
} JfgKbAction;

typedef enum {
    JFG_BIND_NONE = 0,
    JFG_BIND_GC_BUTTON = 1,
    JFG_BIND_GC_AXIS = 2,
    JFG_BIND_JOY_BUTTON = 3,
    JFG_BIND_JOY_AXIS = 4,
    JFG_BIND_JOY_HAT = 5,
    JFG_BIND_KEY = 6
} JfgBindSourceType;

typedef struct {
    uint8_t source_type;
    int16_t index;
    int8_t direction;
} JfgCustomBinding;

typedef struct {
    char profile_name[32];
    bool classic_controls;
    bool custom_controls;
    char input_api[16];
    bool swap_z_and_l;
    bool swap_left_stick_and_dpad;
    float stick_deadzone;
    float c_stick_threshold;
    float trigger_threshold;
    float dpad_axis_threshold;
    float twin_stick_sensitivity;
    float mouse_sensitivity;
    bool invert_look_x;
    bool invert_look_y;
    bool rumble_enabled;
    JfgCustomBinding custom_bindings[JFG_KB_COUNT];
} JfgControlConfig;

typedef struct {
    float lx;
    float ly;
    float rx;
    float ry;
    float lt;
    float rt;
    bool a;
    bool b;
    bool x;
    bool y;
    bool lb;
    bool rb;
    bool start;
    bool back_select;
    bool dpad_up;
    bool dpad_down;
    bool dpad_left;
    bool dpad_right;
    bool l3;
    bool r3;
} JfgXboxInput;

typedef struct {
    uint16_t buttons;
    int8_t stick_x;
    int8_t stick_y;
    uint8_t errnum;
} JfgN64Pad;

typedef struct {
    uint8_t gc_buttons[24];
    float gc_axes[8];
    uint8_t joy_buttons[32];
    float joy_axes[16];
    uint8_t joy_hats[4];
    uint8_t key_down[512];
} JfgRawControllerSnapshot;

typedef struct {
    float yaw_vel;
    float pitch_vel;
    float accel_ramp;
    float last_dir_x;
    float last_dir_y;
} JfgTwinStickCamState;

typedef struct {
    float move_x;
    float move_y;
    float right_stick_x;
    float right_stick_y;
    float mouse_dx;
    float mouse_dy;
    float mouse_norm_x;
    float mouse_norm_y;
    bool fire_held;
    bool aim_held;
    bool jump_held;
    bool crouch_held;
    bool use_held;
    bool reload_held;
    bool pause_held;
    bool switch_weapon_gadget_edge;
    bool objectives_edge;
    bool menu_accept_edge;
    bool menu_back_edge;
    bool recenter_edge;
    bool mouse_lmb_held;
    bool mouse_rmb_held;
    int weapon_cycle_delta;
    int gadget_cycle_delta;
    int zoom_delta;
} JfgModernInputState;

void JfgControls_Init(void);
void JfgControls_Shutdown(void);
void JfgControls_InitDefaultConfig(JfgControlConfig *cfg);
void JfgControls_InitDefaultCustomBindings(JfgCustomBinding bindings[JFG_KB_COUNT]);

JfgControlProfile JfgControls_ParseProfile(const char *profile_name);
const char *JfgControls_ProfileDisplayName(JfgControlProfile profile);
void JfgControls_SetOverlayOpen(bool open);
void JfgControls_SetActiveInputDevice(JfgInputDevice device);
JfgInputDevice JfgControls_GetActiveInputDevice(void);
void JfgControls_NoteControllerActivity(void);
void JfgControls_NoteMkbActivity(void);
JfgControlProfile JfgControls_GetEffectiveProfile(const JfgControlConfig *cfg);
const char *JfgControls_ActiveModeDisplayName(const JfgControlConfig *cfg);
void JfgControls_FlushMouseDelta(void);
const char *JfgControls_GetN64ActionName(int kb_action);
const char *JfgControls_BindSourceTypeToStr(uint8_t source_type);
uint8_t JfgControls_ParseBindSourceType(const char *str);
void JfgControls_FormatBinding(const JfgCustomBinding *b, char *buf, int buf_size);

float JfgControls_ComputeEffectiveMouseSens(float base_sensitivity, bool aiming);
void JfgControls_ApplyRadialDeadzone(float x, float y, float deadzone, float *out_x, float *out_y);
void JfgControls_StepTwinStickCameraVel(float rx,
                                        float ry,
                                        float sensitivity,
                                        bool aiming,
                                        float zoom,
                                        bool invert_x,
                                        bool invert_y,
                                        float dt_scale,
                                        JfgTwinStickCamState *state,
                                        float *out_yaw_vel,
                                        float *out_pitch_vel);
bool JfgControls_ShouldCaptureRelativeMouse(JfgControlProfile profile,
                                            bool overlay_open,
                                            bool window_focused,
                                            bool in_gameplay,
                                            bool in_any_menu);
void JfgControls_OnGameplayResume(void);
bool JfgControls_ConsumeRecenterEdge(void);
bool JfgControls_MapXboxToN64WithMenu(const JfgXboxInput *in,
                                      const JfgControlConfig *cfg,
                                      bool menu_mode,
                                      JfgN64Pad *out);
void JfgControls_MapXboxToN64(const JfgXboxInput *in, const JfgControlConfig *cfg, JfgN64Pad *out);
void JfgControls_MapCustomToN64(const JfgRawControllerSnapshot *raw, const JfgControlConfig *cfg, JfgN64Pad *out);

void JfgControls_SetKeyboardBit(int key_action, bool pressed);
void JfgControls_SetKeyScancode(int scancode, bool pressed);
void JfgControls_FeedMouseMotion(float dx, float dy, float norm_x, float norm_y);
void JfgControls_FeedMouseButton(int button, bool pressed);
void JfgControls_FeedMouseWheel(int wheel_y);
void JfgControls_SetMenuMode(bool in_menu);
bool JfgControls_IsMenuMode(void);

void JfgControls_BeginCapture(int kb_action);
void JfgControls_CancelCapture(void);
bool JfgControls_IsCapturing(int *out_kb_action);
bool JfgControls_PollCapture(JfgControlConfig *cfg);

void JfgControls_Poll(const JfgControlConfig *cfg);
void JfgControls_GetN64Pad(int port, JfgN64Pad *out);
void JfgControls_GetLastXboxInput(int port, JfgXboxInput *out);
void JfgControls_PeekModernInput(JfgModernInputState *out);
void JfgControls_ConsumeModernInput(JfgModernInputState *out);
bool JfgControls_HasAnyConnectedController(void);
bool JfgControls_CheckQuickMenuChord(void);
bool JfgControls_CheckFastForwardChord(void);
bool JfgControls_CheckSaveStateChord(void);
bool JfgControls_CheckLoadStateChord(void);
void JfgControls_PromoteControllerByInstanceId(int instance_id);
void JfgControls_GetControllerName(int port, char *buf, int buf_size);
void JfgControls_SetRumble(int port, float low_freq, float high_freq, uint32_t duration_ms);

#ifdef __cplusplus
}
#endif

#endif /* JFG_PORT_CONTROLS_H */
