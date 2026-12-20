#include "port/settings.h"
#include "port/controls.h"
#include "port/overlay.h"
#include "port/savestate.h"
#include "port/menu_mouse.h"
#include "port/modern_camera.h"
#include "port/cursor.h"
#include "port/hotkeys.h"
#include "port/bug_media.h"
#include "rt64_context.hpp"

#include "../recomp/generated/funcs.h"

#include "librecomp/game.hpp"
#include "librecomp/rsp.hpp"
#include "ultramodern/ultramodern.hpp"
#include "ultramodern/config.hpp"
#include "ultramodern/events.hpp"
#include "ultramodern/error_handling.hpp"
#include "ultramodern/threads.hpp"
#include "xxHash/xxh3.h"

#include <SDL.h>
#include <SDL_syswm.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#else
#include <unistd.h>
#endif

extern "C" int Jfg_SemanticBridge_Verify(void);
extern "C" void JfgShims_SetTargetFps(int fps);
extern "C" void JfgShims_SetWidescreen(bool widescreen);
void jfg_overlays_register(void);
void jfg_overlays_ensure_main_loaded(void);
extern "C" uint32_t jfg_overlays_find_ram_by_rom(uint32_t rom_addr);
void JfgAudio_SetControls(int master_volume, bool mute);
void JfgAudio_SetPaused(bool paused);
uint32_t JfgAudio_GetSampleRate(void);
uint64_t JfgAudio_GetCallCount(void);
uint64_t JfgAudio_GetTotalFramesQueued(void);
void JfgAudio_Shutdown(void);
ultramodern::audio_callbacks_t jfg_get_audio_callbacks(void);
void JfgInputBridge_SetConfig(const JfgControlConfig *cfg);
void JfgInputBridge_SetRuntimeState(uint8_t *rdram, bool widescreen, bool overlay_open);
ultramodern::input::callbacks_t jfg_get_input_callbacks(void);
RspExitReason rsp_n_aspmain(uint8_t *rdram, uint32_t ucode_addr);

namespace RT64 {
namespace GBI_F3DJFG {
void requestDiagFrame(void);
}
}

namespace {
JfgPortSettings g_settings{};
std::string g_userdata_dir = "userdata";
std::string g_settings_path = "userdata/settings.json";
std::string g_memcard_dir = "userdata/memcard";
std::string g_savestate_dir = "userdata/savestates";
std::string g_reports_dir = "userdata/reports";
std::string g_rt64_dir = "userdata/rt64";
std::string g_rom_id = "NJFE";
std::string g_rom_title = "Jet Force Gemini";
char g_status_msg[512] = "";

SDL_Window *g_window = nullptr;
std::atomic<uint8_t *> g_rdram_ptr{nullptr};
std::atomic<bool> g_game_started_called{false};
std::atomic<bool> g_fast_forward{false};
std::atomic<bool> g_reset_requested{false};
std::atomic<uint64_t> g_vi_count{0};

int g_smoke_seconds = 0;
bool g_test_savestate = false;
bool g_test_bug_report = false;
bool g_test_menu_mouse = false;
bool g_test_file_select = false;
bool g_test_enter_name = false;
bool g_test_intro_and_typing = false;
bool g_test_opening_cutscene = false;
bool g_test_start_screen = false;
bool g_test_gameplay_pause = false;
int g_cli_win_w = 0;
int g_cli_win_h = 0;
bool g_ss_saved = false;
bool g_ss_loaded = false;
bool g_bug_saved = false;
bool g_menu_mouse_ok = false;
bool g_intro_typing_ok = false;
bool g_opening_cutscene_ok = false;
bool g_start_screen_ok = false;
bool g_gameplay_pause_ok = false;
std::string g_shot_tag = "run";
std::string g_shot_dir;
std::string g_cli_rom_override;
std::chrono::steady_clock::time_point g_boot_time;

#ifdef _WIN32
static void enable_per_monitor_dpi_awareness(void) {
    typedef BOOL(WINAPI *PFN_SetProcessDpiAwarenessContext)(HANDLE);
    HMODULE user32 = GetModuleHandleA("user32.dll");
    if (user32) {
        auto fn = reinterpret_cast<PFN_SetProcessDpiAwarenessContext>(
            GetProcAddress(user32, "SetProcessDpiAwarenessContext"));
        if (fn && fn(reinterpret_cast<HANDLE>(static_cast<intptr_t>(-4)))) {
            return;
        }
    }
    SetProcessDPIAware();
}
#endif

static void get_window_client_size(SDL_Window *win, int *out_w, int *out_h) {
    int w = 1280;
    int h = 720;
    if (win) {
        bool got_win32 = false;
#ifdef _WIN32
        SDL_SysWMinfo wm{};
        SDL_VERSION(&wm.version);
        if (SDL_GetWindowWMInfo(win, &wm) && wm.info.win.window) {
            RECT rc{};
            if (GetClientRect(wm.info.win.window, &rc)) {
                const int cw = rc.right - rc.left;
                const int ch = rc.bottom - rc.top;
                if (cw > 0 && ch > 0) {
                    w = cw;
                    h = ch;
                    got_win32 = true;
                }
            }
        }
#endif
        if (!got_win32) {
            SDL_GetWindowSize(win, &w, &h);
        }
    }
    if (out_w) *out_w = w;
    if (out_h) *out_h = h;
}

static void resolve_userdata_paths(const char *argv0) {
    namespace fs = std::filesystem;
    std::error_code ec;

    fs::path exe_path;
#ifdef _WIN32
    wchar_t exe_buf[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, exe_buf, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        exe_path = fs::path(exe_buf);
    }
#endif
    if (exe_path.empty() && argv0 && argv0[0]) {
        exe_path = fs::weakly_canonical(fs::path(argv0), ec);
        if (ec || exe_path.empty()) {
            ec.clear();
            exe_path = fs::absolute(fs::path(argv0), ec);
        }
    }

    ec.clear();
    fs::path cwd = fs::current_path(ec);
    fs::path exe_dir = exe_path.empty() ? cwd : exe_path.parent_path();
    fs::path parent_ud = exe_dir.parent_path() / "userdata";
    fs::path local_ud  = exe_dir / "userdata";
    fs::path cwd_ud    = cwd / "userdata";

    fs::path chosen;
    ec.clear();
    if (!exe_dir.parent_path().empty() && fs::exists(parent_ud, ec) && !ec) {
        chosen = parent_ud;
    } else {
        ec.clear();
        if (!cwd.empty() && fs::exists(cwd_ud, ec) && !ec) {
            chosen = cwd_ud;
        } else {
            ec.clear();
            if (fs::exists(local_ud, ec) && !ec) {
                chosen = local_ud;
            } else {
                chosen = !exe_dir.parent_path().empty() ? parent_ud : fs::path("userdata");
            }
        }
    }

    const auto u8 = chosen.lexically_normal().u8string();
    g_userdata_dir.assign(reinterpret_cast<const char *>(u8.data()), u8.size());
    g_settings_path = (fs::path(g_userdata_dir) / "settings.json").string();
    g_memcard_dir   = (fs::path(g_userdata_dir) / "memcard").string();
    g_savestate_dir = (fs::path(g_userdata_dir) / "savestates").string();
    g_reports_dir   = (fs::path(g_userdata_dir) / "reports").string();
    g_rt64_dir      = (fs::path(g_userdata_dir) / "rt64").string();

    port_ensure_dir(g_userdata_dir.c_str());
    port_ensure_dir(g_memcard_dir.c_str());
    port_ensure_dir(g_savestate_dir.c_str());
    port_ensure_dir(g_reports_dir.c_str());
    port_ensure_dir(g_rt64_dir.c_str());
}

static std::filesystem::path resolve_exe_dir_path(const char *argv0) {
    namespace fs = std::filesystem;
    std::error_code ec;
#ifdef _WIN32
    wchar_t exe_buf[4096]{};
    DWORD n = GetModuleFileNameW(nullptr, exe_buf, 4095);
    if (n > 0 && n < 4095) {
        exe_buf[n] = L'\0';
        return fs::path(exe_buf).parent_path();
    }
#endif
    if (argv0 && argv0[0]) {
        fs::path exe = fs::weakly_canonical(fs::path(reinterpret_cast<const char8_t *>(argv0)), ec);
        if (ec || exe.empty()) {
            ec.clear();
            exe = fs::absolute(fs::path(argv0), ec);
        }
        if (!ec && exe.has_parent_path()) {
            return exe.parent_path();
        }
    }
    return fs::current_path(ec);
}

static void append_drop_rom_here_candidates(const std::filesystem::path &exe_dir,
                                            const std::filesystem::path &port_root,
                                            std::vector<std::filesystem::path> &candidates) {
    namespace fs = std::filesystem;
    std::vector<fs::path> search_dirs;
    auto add_dir = [&](const fs::path &base) {
        if (base.empty()) return;
        std::error_code ec;
        fs::path dir = base / "drop rom here";
        fs::path norm = fs::weakly_canonical(dir, ec);
        if (ec || norm.empty()) {
            norm = dir.lexically_normal();
        }
        for (const fs::path &existing : search_dirs) {
            if (existing == norm) return;
        }
        search_dirs.push_back(std::move(norm));
    };
    add_dir(exe_dir);
    add_dir(port_root);

    for (const fs::path &dir : search_dirs) {
        std::error_code ec;
        if (!fs::exists(dir, ec) || ec || !fs::is_directory(dir, ec) || ec) {
            continue;
        }
        std::vector<fs::path> found;
        for (fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied, ec);
             !ec && it != fs::directory_iterator();
             it.increment(ec)) {
            std::error_code file_ec;
            const fs::path p = it->path();
            if (!fs::is_regular_file(p, file_ec) || file_ec) {
                continue;
            }
            const auto fname_u8 = p.filename().u8string();
            if (fname_u8.empty() || fname_u8[0] == u8'.') {
                continue;
            }
            const auto ext_u8 = p.extension().u8string();
            std::string ext(reinterpret_cast<const char *>(ext_u8.data()), ext_u8.size());
            for (char &c : ext) {
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }
            if (ext == ".z64" || ext == ".v64" || ext == ".n64") {
                found.push_back(p);
            }
        }
        std::sort(found.begin(), found.end(), [](const fs::path &a, const fs::path &b) {
            const auto au8 = a.filename().u8string();
            const auto bu8 = b.filename().u8string();
            std::string sa(reinterpret_cast<const char *>(au8.data()), au8.size());
            std::string sb(reinterpret_cast<const char *>(bu8.data()), bu8.size());
            for (char &c : sa) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            for (char &c : sb) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (sa != sb) return sa < sb;
            return au8 < bu8;
        });
        candidates.insert(candidates.end(), found.begin(), found.end());
    }
}

static bool load_and_byteswap_rom_readonly(const char *path, std::vector<uint8_t> &out_z64, uint64_t &out_hash) {
    if (!path || !path[0]) return false;
    std::ifstream ifs(std::filesystem::path(reinterpret_cast<const char8_t *>(path)), std::ios::binary | std::ios::ate);
#ifdef _WIN32
    if (!ifs.is_open()) {
        ifs.open(std::filesystem::path(path), std::ios::binary | std::ios::ate);
    }
#endif
    if (!ifs.is_open()) {
        fprintf(stderr, "[ROM] Cannot open read-only retail ROM: %s\n", path);
        return false;
    }
    std::streamsize sz = ifs.tellg();
    if (sz < 0x1000) {
        fprintf(stderr, "[ROM] File too small: %s\n", path);
        return false;
    }
    ifs.seekg(0, std::ios::beg);
    out_z64.resize(static_cast<size_t>((sz + 3) & ~3));
    if (!ifs.read(reinterpret_cast<char *>(out_z64.data()), sz)) {
        return false;
    }

    if (out_z64[0] == 0x80 && out_z64[1] == 0x37 && out_z64[2] == 0x12 && out_z64[3] == 0x40) {
        /* .z64 big-endian already */
    } else if (out_z64[0] == 0x37 && out_z64[1] == 0x80 && out_z64[2] == 0x40 && out_z64[3] == 0x12) {
        /* .v64 byteswapped pairs */
        for (size_t i = 0; i < out_z64.size(); i += 2) {
            std::swap(out_z64[i], out_z64[i + 1]);
        }
    } else if (out_z64[0] == 0x40 && out_z64[1] == 0x12 && out_z64[2] == 0x37 && out_z64[3] == 0x80) {
        /* .n64 little-endian 32-bit words */
        for (size_t i = 0; i < out_z64.size(); i += 4) {
            std::swap(out_z64[i + 0], out_z64[i + 3]);
            std::swap(out_z64[i + 1], out_z64[i + 2]);
        }
    } else {
        fprintf(stderr, "[ROM] Unrecognized N64 ROM magic: %02X %02X %02X %02X\n",
                out_z64[0], out_z64[1], out_z64[2], out_z64[3]);
        return false;
    }

    char code[5] = {
        static_cast<char>(out_z64[0x3B]),
        static_cast<char>(out_z64[0x3C]),
        static_cast<char>(out_z64[0x3D]),
        static_cast<char>(out_z64[0x3E]),
        '\0'
    };
    g_rom_id = code;

    char title[21]{};
    memcpy(title, out_z64.data() + 0x20, 20);
    for (int i = 19; i >= 0 && (title[i] == ' ' || title[i] == '\0'); i--) {
        title[i] = '\0';
    }
    if (title[0]) g_rom_title = title;

    out_hash = XXH3_64bits(out_z64.data(), out_z64.size());
    fprintf(stderr, "[ROM] Loaded read-only '%s' in-memory as .z64 (%zu MB, ID=%s, Title=%s, XXH3=0x%016llX)\n",
            path, out_z64.size() / (1024u * 1024u), g_rom_id.c_str(), g_rom_title.c_str(),
            static_cast<unsigned long long>(out_hash));
    return true;
}

static void sync_ultramodern_gfx_config(void) {
    ultramodern::renderer::GraphicsConfig gc{};
    gc.developer_mode = false;
    gc.res_option = ultramodern::renderer::Resolution::Auto;
    gc.wm_option = (g_settings.video.display_mode == 2)
        ? ultramodern::renderer::WindowMode::Fullscreen
        : ultramodern::renderer::WindowMode::Windowed;
    gc.hr_option = g_settings.video.widescreen
        ? ultramodern::renderer::HUDRatioMode::Clamp16x9
        : ultramodern::renderer::HUDRatioMode::Original;
    gc.api_option = (strcmp(g_settings.video.graphics_api, "d3d12") == 0)
        ? ultramodern::renderer::GraphicsApi::D3D12
        : (strcmp(g_settings.video.graphics_api, "auto") == 0
            ? ultramodern::renderer::GraphicsApi::Auto
            : ultramodern::renderer::GraphicsApi::Vulkan);
    gc.ar_option = g_settings.video.widescreen
        ? ultramodern::renderer::AspectRatio::Expand
        : ultramodern::renderer::AspectRatio::Original;
    gc.msaa_option = (g_settings.video.msaa == 2) ? ultramodern::renderer::Antialiasing::MSAA2X
                   : (g_settings.video.msaa == 4) ? ultramodern::renderer::Antialiasing::MSAA4X
                   : (g_settings.video.msaa == 8) ? ultramodern::renderer::Antialiasing::MSAA8X
                   : ultramodern::renderer::Antialiasing::None;
    gc.rr_option = ultramodern::renderer::RefreshRate::Original;
    gc.rr_manual_value = 0;
    gc.hpfb_option = g_settings.video.enhanced_visuals
        ? ultramodern::renderer::HighPrecisionFramebuffer::On
        : ultramodern::renderer::HighPrecisionFramebuffer::Off;
    gc.ds_option = 1;
    ultramodern::renderer::set_graphics_config(gc);
}

static void resolve_desktop_display_mode(int disp_idx, int *out_w, int *out_h) {
    if (const char *dw = std::getenv("GOLEM_DISPLAY_WIDTH")) {
        if (const char *dh = std::getenv("GOLEM_DISPLAY_HEIGHT")) {
            const int ew = std::atoi(dw);
            const int eh = std::atoi(dh);
            if (ew >= 320 && eh >= 240) {
                if (out_w) *out_w = ew;
                if (out_h) *out_h = eh;
                return;
            }
        }
    }
    SDL_DisplayMode dm{};
    if (SDL_GetDesktopDisplayMode(disp_idx, &dm) == 0 && dm.w > 0 && dm.h > 0) {
        if (out_w) *out_w = dm.w;
        if (out_h) *out_h = dm.h;
        return;
    }
    if (out_w) *out_w = 1280;
    if (out_h) *out_h = 720;
}

static void apply_window_mode(void) {
    if (!g_window) return;
    int desk_w = 1280, desk_h = 720;
    resolve_desktop_display_mode(0, &desk_w, &desk_h);

    if (g_cli_win_w > 0 && g_cli_win_h > 0) {
        SDL_SetWindowFullscreen(g_window, 0);
        SDL_SetWindowBordered(g_window, SDL_TRUE);
        SDL_SetWindowSize(g_window, g_cli_win_w, g_cli_win_h);
        SDL_SetWindowPosition(g_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        return;
    }
    if (g_settings.video.display_mode == 2) {
        SDL_SetWindowFullscreen(g_window, SDL_WINDOW_FULLSCREEN_DESKTOP);
    } else if (g_settings.video.display_mode == 1) {
        SDL_SetWindowFullscreen(g_window, 0);
        SDL_SetWindowBordered(g_window, SDL_FALSE);
        const int w = (!g_settings.video.native_res && g_settings.video.width > 0) ? g_settings.video.width : desk_w;
        const int h = (!g_settings.video.native_res && g_settings.video.height > 0) ? g_settings.video.height : desk_h;
        SDL_SetWindowSize(g_window, w, h);
        SDL_SetWindowPosition(g_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    } else {
        SDL_SetWindowFullscreen(g_window, 0);
        SDL_SetWindowBordered(g_window, SDL_TRUE);
        const int w = (!g_settings.video.native_res && g_settings.video.width > 0) ? g_settings.video.width : (desk_w * 3) / 4;
        const int h = (!g_settings.video.native_res && g_settings.video.height > 0) ? g_settings.video.height : (desk_h * 3) / 4;
        SDL_SetWindowSize(g_window, w, h);
        SDL_SetWindowPosition(g_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
}

static RspUcodeFunc *jfg_get_rsp_microcode(const OSTask *task) {
    if (!task) return nullptr;
    if (task->t.type == M_AUDTASK) {
        return rsp_n_aspmain;
    }
    fprintf(stderr, "[RSP] Unhandled non-audio RSP task type=%u ucode=0x%08X\n",
            task->t.type, static_cast<unsigned>(task->t.ucode));
    return nullptr;
}

static void jfg_enable_mips3_float_mode(uint8_t *rdram, recomp_context *ctx) {
    (void)rdram;
    if (ctx) {
        ctx->status_reg |= 0x04000000u; /* CP0 Status SR_FR = 1 (32 independent FPRs) */
        ctx->f_odd = &ctx->f1.u32l;
        ctx->mips3_float_mode = 1;
    }
}

static void jfg_on_game_init(uint8_t *rdram, recomp_context *ctx) {
    jfg_enable_mips3_float_mode(rdram, ctx);
    g_rdram_ptr.store(rdram);
    jfg_overlays_ensure_main_loaded();

    /* CIC-6105 boot signature values inspected by early anti-tamper checks */
    MEM_W(static_cast<int32_t>(0x802FB1F4u), 0) = 0xAD090010u;
    MEM_W(static_cast<int32_t>(0x802FE1C0u), 0) = 0xAD170014u;
}

static void *jfg_create_gfx(void) {
    SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
    SDL_SetHint("SDL_GAMECONTROLLER_ALLOW_STEAM_VIRTUAL_GAMEPAD", "1");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK | SDL_INIT_HAPTIC) != 0) {
        fprintf(stderr, "[SDL] SDL_Init failed: %s\n", SDL_GetError());
        return nullptr;
    }
    JfgControls_Init();
    JfgMenuMouse_Init();
    JfgOverlay_Init();
    return reinterpret_cast<void *>(1);
}

static ultramodern::renderer::WindowHandle jfg_create_window(void *gfx_data) {
    (void)gfx_data;
    int desk_w = 1280, desk_h = 720;
    resolve_desktop_display_mode(0, &desk_w, &desk_h);

    int win_w = (g_cli_win_w > 0) ? g_cli_win_w : ((!g_settings.video.native_res && g_settings.video.width > 0) ? g_settings.video.width : desk_w);
    int win_h = (g_cli_win_h > 0) ? g_cli_win_h : ((!g_settings.video.native_res && g_settings.video.height > 0) ? g_settings.video.height : desk_h);
    Uint32 flags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;
    if (g_cli_win_w <= 0 || g_cli_win_h <= 0) {
        if (g_settings.video.display_mode == 1) {
            flags |= SDL_WINDOW_BORDERLESS;
        } else if (g_settings.video.display_mode == 2) {
            flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
        }
    }

    g_window = SDL_CreateWindow("Jet Force Gemini (U) [!] — PC Port",
                                SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                win_w, win_h, flags);
    if (!g_window) {
        fprintf(stderr, "[SDL] SDL_CreateWindow failed: %s\n", SDL_GetError());
        ultramodern::quit();
        return {};
    }

    JfgOverlay_SetMainWindow(g_window);
    JfgCursor_Init(desk_h);
    {
        int actual_w = 0, actual_h = 0;
        SDL_GetWindowSize(g_window, &actual_w, &actual_h);
        fprintf(stderr, "[Window] Desktop=%dx%d, Requested=%dx%d, SDL_GetWindowSize=%dx%d, Mode=%d\n",
                desk_w, desk_h, win_w, win_h, actual_w, actual_h, g_settings.video.display_mode);
    }
    g_boot_time = std::chrono::steady_clock::now();

    ultramodern::renderer::WindowHandle wh{};
#ifdef _WIN32
    SDL_SysWMinfo wm{};
    SDL_VERSION(&wm.version);
    if (SDL_GetWindowWMInfo(g_window, &wm)) {
        wh.window = wm.info.win.window;
        wh.thread_id = GetCurrentThreadId();
    }
#endif
    return wh;
}

static void save_diag_jpeg(const char *tag, const char *stage) {
    std::vector<uint8_t> shot_rgba;
    int sw = 0, sh = 0, spitch = 0;
    if (!JfgRenderer_CaptureScreenshot(shot_rgba, sw, sh, spitch) || shot_rgba.empty() || sw <= 0 || sh <= 0) {
        fprintf(stderr, "[SmokeCutscene] Screenshot capture failed (%s_%s)\n", tag, stage);
        return;
    }
    const char *dir = !g_shot_dir.empty() ? g_shot_dir.c_str() : g_reports_dir.c_str();
    port_ensure_dir(dir);
    char path[512]{};
    snprintf(path, sizeof(path), "%s/cutscene_%s_%s.jpg", dir, tag, stage);
    int ok = port_bug_write_jpeg(path, reinterpret_cast<const uint32_t *>(shot_rgba.data()),
                                 static_cast<uint32_t>(sw), static_cast<uint32_t>(sh),
                                 static_cast<uint32_t>(sw), static_cast<uint32_t>(sh),
                                 92, 2u * 1024u * 1024u);
    fprintf(stderr, "[SmokeCutscene] Saved %s (%dx%d, ok=%d)\n", path, sw, sh, ok);
}

static bool g_pending_bug_capture = false;
static uint64_t g_pending_bug_start_frame = 0;
static uint32_t g_pending_bug_start_ms = 0;

static void trigger_bug_report_capture(bool headless_autosave) {
    std::vector<uint8_t> shot_rgba;
    int sw = 0, sh = 0, spitch = 0;
    JfgRenderer_CaptureScreenshot(shot_rgba, sw, sh, spitch);

    JfgOverlayStats stats{};
    JfgControls_GetN64Pad(0, &stats.pad0);
    stats.rom_id = g_rom_id.c_str();
    stats.rom_title = g_rom_title.c_str();
    stats.graphics_api = JfgRenderer_GetChosenApiName();
    stats.dl_count = JfgRenderer_GetDlCount();
    stats.frame_count = JfgRenderer_GetFrameCount();
    stats.sample_rate = JfgAudio_GetSampleRate();
    stats.audio_calls = JfgAudio_GetCallCount();

    JfgBugReport_Begin(shot_rgba.empty() ? nullptr : shot_rgba.data(),
                       sw, sh, spitch, &g_settings, &stats);
    if (headless_autosave) {
        char zip_path[768] = {0};
        if (JfgBugReport_Save("Automated smoke bug-report bundle test.",
                              true, true, zip_path, sizeof(zip_path))) {
            std::error_code ec;
            const auto sz = std::filesystem::file_size(zip_path, ec);
            if (!ec && sz > 0) {
                g_bug_saved = true;
                std::filesystem::remove(zip_path, ec);
                fprintf(stderr, "[Smoke] BugReport Save OK (%llu bytes, auto-cleaned)\n",
                        static_cast<unsigned long long>(sz));
            } else {
                fprintf(stderr, "[Smoke] BugReport Save FAIL (missing/empty ZIP: %s)\n", zip_path);
            }
        } else {
            fprintf(stderr, "[Smoke] BugReport Save FAIL\n");
        }
    } else {
        JfgOverlay_OpenBugReportModal();
        if (!shot_rgba.empty() && sw > 0 && sh > 0 && spitch > 0) {
            JfgOverlay_SetBugReportThumbRgba(shot_rgba.data(), sw, sh, spitch);
        } else {
            JfgOverlay_SetBugReportThumbRgba(nullptr, 0, 0, 0);
        }
    }
}

static void request_deferred_bug_capture(void) {
    if (JfgOverlay_IsOpen()) {
        JfgOverlay_SetOpen(false);
    }
    ultramodern::set_paused(false);
    JfgAudio_SetPaused(false);
    g_pending_bug_capture = true;
    g_pending_bug_start_frame = JfgRenderer_GetFrameCount();
    g_pending_bug_start_ms = SDL_GetTicks();
}

static void jfg_update_gfx(void *gfx_data) {
    (void)gfx_data;
    if (!g_game_started_called.exchange(true)) {
        recomp::start_game(u8"jfg", "");
    }

    SDL_Event ev{};
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            ultramodern::set_paused(false);
            JfgAudio_SetPaused(false);
            ultramodern::quit();
            return;
        }
        if (ev.type == SDL_WINDOWEVENT && ev.window.event == SDL_WINDOWEVENT_CLOSE) {
            if (JfgOverlay_IsOverlayWindowId(ev.window.windowID)) {
                JfgOverlay_SetOpen(false);
            } else {
                ultramodern::set_paused(false);
                JfgAudio_SetPaused(false);
                ultramodern::quit();
                return;
            }
        } else if (ev.type == SDL_WINDOWEVENT &&
                   (ev.window.event == SDL_WINDOWEVENT_ENTER || ev.window.event == SDL_WINDOWEVENT_FOCUS_GAINED ||
                    ev.window.event == SDL_WINDOWEVENT_SHOWN || ev.window.event == SDL_WINDOWEVENT_RESIZED)) {
            JfgCursor_Reapply();
        }

        const bool ovl_now = JfgOverlay_IsOpen();
        const bool is_ovl_win_event =
            ((ev.type == SDL_WINDOWEVENT) && JfgOverlay_IsOverlayWindowId(ev.window.windowID)) ||
            ((ev.type == SDL_KEYDOWN || ev.type == SDL_KEYUP) && JfgOverlay_IsOverlayWindowId(ev.key.windowID)) ||
            ((ev.type == SDL_TEXTINPUT || ev.type == SDL_TEXTEDITING) && JfgOverlay_IsOverlayWindowId(ev.text.windowID)) ||
            ((ev.type == SDL_MOUSEMOTION) && JfgOverlay_IsOverlayWindowId(ev.motion.windowID)) ||
            ((ev.type == SDL_MOUSEBUTTONDOWN || ev.type == SDL_MOUSEBUTTONUP) && JfgOverlay_IsOverlayWindowId(ev.button.windowID)) ||
            ((ev.type == SDL_MOUSEWHEEL) && JfgOverlay_IsOverlayWindowId(ev.wheel.windowID));
        const bool is_ovl_pad_event = ovl_now &&
            (ev.type == SDL_CONTROLLERAXISMOTION || ev.type == SDL_CONTROLLERBUTTONDOWN ||
             ev.type == SDL_CONTROLLERBUTTONUP || ev.type == SDL_CONTROLLERDEVICEADDED ||
             ev.type == SDL_CONTROLLERDEVICEREMOVED);
        if (ev.type == SDL_CONTROLLERDEVICEADDED || ev.type == SDL_CONTROLLERDEVICEREMOVED) {
            JfgOverlay_ProcessSdlEvent(&ev);
        }
        if (ovl_now && (is_ovl_win_event || is_ovl_pad_event || ev.type == SDL_TEXTINPUT)) {
            JfgOverlay_ProcessSdlEvent(&ev);
            if (is_ovl_win_event || is_ovl_pad_event) {
                continue;
            }
        }

        if (ev.type == SDL_KEYDOWN || ev.type == SDL_KEYUP) {
            const bool down = (ev.type == SDL_KEYDOWN);
            const SDL_Scancode sc = ev.key.keysym.scancode;
            const bool typing_now = !JfgOverlay_IsOpen() && JfgMenuMouse_IsTypingMode(g_rdram_ptr.load());
            const bool is_arrow = (sc == SDL_SCANCODE_UP || sc == SDL_SCANCODE_DOWN ||
                                   sc == SDL_SCANCODE_LEFT || sc == SDL_SCANCODE_RIGHT);
            if (down && !JfgOverlay_IsOpen()) {
                JfgMenuMouse_OnKey(static_cast<int>(sc), ev.key.repeat != 0);
            }
            if (!down || !typing_now || is_arrow) {
                JfgControls_SetKeyScancode(static_cast<int>(sc), down);
                switch (sc) {
                case SDL_SCANCODE_W: case SDL_SCANCODE_UP:    JfgControls_SetKeyboardBit(JFG_KB_STICK_UP, down); break;
                case SDL_SCANCODE_S: case SDL_SCANCODE_DOWN:  JfgControls_SetKeyboardBit(JFG_KB_STICK_DOWN, down); break;
                case SDL_SCANCODE_A: case SDL_SCANCODE_LEFT:  JfgControls_SetKeyboardBit(JFG_KB_STICK_LEFT, down); break;
                case SDL_SCANCODE_D: case SDL_SCANCODE_RIGHT: JfgControls_SetKeyboardBit(JFG_KB_STICK_RIGHT, down); break;
                case SDL_SCANCODE_Z: case SDL_SCANCODE_SPACE: JfgControls_SetKeyboardBit(JFG_KB_A, down); break;
                case SDL_SCANCODE_X: case SDL_SCANCODE_F:     JfgControls_SetKeyboardBit(JFG_KB_B, down); break;
                case SDL_SCANCODE_RETURN:                     JfgControls_SetKeyboardBit(JFG_KB_START, down); break;
                case SDL_SCANCODE_LSHIFT:                     JfgControls_SetKeyboardBit(JFG_KB_Z, down); break;
                case SDL_SCANCODE_RSHIFT:                     JfgControls_SetKeyboardBit(JFG_KB_R, down); break;
                case SDL_SCANCODE_Q:                          JfgControls_SetKeyboardBit(JFG_KB_L, down); break;
                case SDL_SCANCODE_I:                          JfgControls_SetKeyboardBit(JFG_KB_C_UP, down); break;
                case SDL_SCANCODE_K:                          JfgControls_SetKeyboardBit(JFG_KB_C_DOWN, down); break;
                case SDL_SCANCODE_J:                          JfgControls_SetKeyboardBit(JFG_KB_C_LEFT, down); break;
                case SDL_SCANCODE_L:                          JfgControls_SetKeyboardBit(JFG_KB_C_RIGHT, down); break;
                default: break;
                }
            }
        } else if (ev.type == SDL_CONTROLLERBUTTONDOWN || ev.type == SDL_JOYBUTTONDOWN ||
                   (ev.type == SDL_CONTROLLERAXISMOTION && std::abs(ev.caxis.value) > 12000) ||
                   (ev.type == SDL_JOYAXISMOTION && std::abs(ev.jaxis.value) > 16000)) {
            int inst_id = -1;
            if (ev.type == SDL_CONTROLLERBUTTONDOWN) inst_id = ev.cbutton.which;
            else if (ev.type == SDL_JOYBUTTONDOWN) inst_id = ev.jbutton.which;
            else if (ev.type == SDL_CONTROLLERAXISMOTION) inst_id = ev.caxis.which;
            else if (ev.type == SDL_JOYAXISMOTION) inst_id = ev.jaxis.which;
            if (inst_id >= 0) {
                JfgControls_PromoteControllerByInstanceId(inst_id);
            }
            if (!JfgOverlay_IsOpen() && !JfgControls_IsCapturing(nullptr)) {
                JfgControls_NoteControllerActivity();
                JfgCursor_HideImmediate();
            }
        } else if (ev.type == SDL_MOUSEMOTION) {
            int ww = 1280, wh = 720;
            get_window_client_size(g_window, &ww, &wh);
            const bool rel_now = (SDL_GetRelativeMouseMode() == SDL_TRUE);
            if (!rel_now && (std::abs(ev.motion.xrel) > 1 || std::abs(ev.motion.yrel) > 1)) {
                JfgCursor_NoteActivity();
            }
            JfgControls_FeedMouseMotion(static_cast<float>(ev.motion.xrel),
                                        static_cast<float>(ev.motion.yrel),
                                        (ww > 0) ? static_cast<float>(ev.motion.x) / ww : 0.5f,
                                        (wh > 0) ? static_cast<float>(ev.motion.y) / wh : 0.5f);
            if (!JfgOverlay_IsOpen() && !rel_now) {
                JfgMenuMouse_OnMotion(static_cast<float>(ev.motion.x),
                                      static_cast<float>(ev.motion.y), ww, wh);
            }
        } else if (ev.type == SDL_MOUSEBUTTONDOWN || ev.type == SDL_MOUSEBUTTONUP) {
            const bool down = (ev.type == SDL_MOUSEBUTTONDOWN);
            int ww = 1280, wh = 720;
            get_window_client_size(g_window, &ww, &wh);
            const bool rel_now = (SDL_GetRelativeMouseMode() == SDL_TRUE);
            if (!rel_now) {
                JfgCursor_NoteActivity();
            }
            JfgControls_FeedMouseButton(ev.button.button, down);
            if (!JfgOverlay_IsOpen() && !rel_now) {
                JfgMenuMouse_OnButton(ev.button.button, down,
                                      static_cast<float>(ev.button.x),
                                      static_cast<float>(ev.button.y), ww, wh);
            }
        } else if (ev.type == SDL_MOUSEWHEEL) {
            const bool rel_now = (SDL_GetRelativeMouseMode() == SDL_TRUE);
            if (!rel_now) {
                JfgCursor_NoteActivity();
            }
            JfgControls_FeedMouseWheel(ev.wheel.y);
            if (!JfgOverlay_IsOpen() && !rel_now) {
                JfgMenuMouse_OnWheel(ev.wheel.y);
            }
        }
    }

    bool toggle_ovl = false, toggle_ff = false, toggle_fs = false, open_bug = false;
    JfgHotkeys_Process(JfgOverlay_IsOpen(), &toggle_ovl, &toggle_ff, &toggle_fs, &open_bug);
    if (!JfgControls_IsCapturing(nullptr) && JfgControls_CheckQuickMenuChord()) {
        toggle_ovl = true;
    }
    if (!JfgControls_IsCapturing(nullptr) && !JfgOverlay_IsOpen()) {
        if (JfgControls_CheckFastForwardChord()) {
            toggle_ff = true;
        }
        if (JfgControls_CheckSaveStateChord()) {
            JfgSaveState_RequestSave();
            snprintf(g_status_msg, sizeof(g_status_msg), "%s", "Quicksave requested (Select+R1)...");
        }
        if (JfgControls_CheckLoadStateChord()) {
            JfgSaveState_RequestLoad();
            snprintf(g_status_msg, sizeof(g_status_msg), "%s", "Quickload requested (Select+L1)...");
        }
    }

    if (toggle_ovl) {
        JfgOverlay_SetOpen(!JfgOverlay_IsOpen());
    }
    if (toggle_ff) {
        const bool ff = !g_fast_forward.load();
        g_fast_forward.store(ff);
        const uint32_t mult = ff ? static_cast<uint32_t>(std::max(2.0f, g_settings.fast_forward_speed)) : 1u;
        ultramodern::set_speed_multiplier(mult);
        JfgRenderer_SetFastForward(ff);
        sync_ultramodern_gfx_config();
        ultramodern::trigger_config_action();
        fprintf(stderr, "[FastForward] %s (%ux)\n", ff ? "ON" : "OFF", mult);
    }
    if (toggle_fs) {
        g_settings.video.display_mode = (g_settings.video.display_mode == 2) ? 0 : 2;
        apply_window_mode();
        port_settings_save(g_settings_path.c_str(), &g_settings);
    }
    if (open_bug) {
        if (JfgOverlay_IsBugReportOpen()) {
            JfgOverlay_SetOpen(false);
        } else if (JfgOverlay_IsOpen()) {
            request_deferred_bug_capture();
        } else {
            trigger_bug_report_capture(false);
        }
    }

    uint8_t *const runtime_rdram = g_rdram_ptr.load();
    static bool s_prev_ovl_open = false;
    static uint32_t s_pad_absorb_until_ms = 0;
    const bool ovl_open = JfgOverlay_IsOpen();
    if (s_prev_ovl_open && !ovl_open) {
        s_pad_absorb_until_ms = SDL_GetTicks() + 240u;
    }
    s_prev_ovl_open = ovl_open;
    const bool absorb_pad = ovl_open || (s_pad_absorb_until_ms != 0u && (int32_t)(s_pad_absorb_until_ms - SDL_GetTicks()) > 0);
    JfgControls_SetOverlayOpen(absorb_pad);
    if (ovl_open) {
        JfgMenuMouse_ClearInput();
    }
    const bool want_pause = ovl_open && g_settings.pause_while_open && (g_smoke_seconds <= 0);
    static bool s_game_paused = false;
    if (want_pause != s_game_paused) {
        s_game_paused = want_pause;
        ultramodern::set_paused(want_pause);
        JfgAudio_SetPaused(want_pause);
    }
    static bool s_prev_typing_mode = false;
    const bool typing_mode_now = !ovl_open && JfgMenuMouse_IsTypingMode(runtime_rdram);
    if (typing_mode_now && !s_prev_typing_mode) {
        for (int b = 0; b < JFG_KB_COUNT; b++) {
            JfgControls_SetKeyboardBit(b, false);
        }
    }
    s_prev_typing_mode = typing_mode_now;
    const bool in_menu = JfgMenuMouse_IsInMenu(runtime_rdram);
    const bool in_gameplay = JfgMenuMouse_IsInGameplay(runtime_rdram);
    JfgControls_SetMenuMode(in_menu);
    JfgInputBridge_SetRuntimeState(runtime_rdram, g_settings.video.widescreen, ovl_open);

    const JfgControlProfile cur_prof = JfgControls_GetEffectiveProfile(&g_settings.controls);
    const Uint32 win_flags = g_window ? SDL_GetWindowFlags(g_window) : 0u;
    const bool window_focused = (((win_flags & SDL_WINDOW_INPUT_FOCUS) != 0u) && ((win_flags & SDL_WINDOW_MINIMIZED) == 0u)) || g_test_gameplay_pause;
    const bool want_relative = JfgControls_ShouldCaptureRelativeMouse(cur_prof, ovl_open, window_focused, in_gameplay, in_menu);

    static bool s_prev_want_relative = false;
    if (want_relative != s_prev_want_relative) {
        s_prev_want_relative = want_relative;
        if (want_relative) {
            JfgControls_FlushMouseDelta();
            JfgControls_OnGameplayResume();
        } else if (g_window) {
            int mx = 0, my = 0, ww = 1280, wh = 720;
            SDL_GetMouseState(&mx, &my);
            get_window_client_size(g_window, &ww, &wh);
            JfgMenuMouse_OnMotion(static_cast<float>(mx), static_cast<float>(my), ww, wh);
        }
    }

    JfgModernCamera_SetRuntimeState(ovl_open, want_relative);
    JfgModernCamera_SetInGameplay(in_gameplay);
    JfgCursor_Update(g_window, want_relative, in_menu || ovl_open);

    if (JfgOverlay_IsOpen()) {
        JfgOverlayStats stats{};
        JfgControls_GetN64Pad(0, &stats.pad0);
        stats.rom_id = g_rom_id.c_str();
        stats.rom_title = g_rom_title.c_str();
        stats.graphics_api = JfgRenderer_GetChosenApiName();
        stats.dl_count = JfgRenderer_GetDlCount();
        stats.frame_count = JfgRenderer_GetFrameCount();
        stats.sample_rate = JfgAudio_GetSampleRate();
        stats.audio_calls = JfgAudio_GetCallCount();
        stats.fast_forward = g_fast_forward.load();

        unsigned rflags = JfgOverlay_Render(&g_settings, &stats, g_settings_path.c_str(),
                                            g_reports_dir.c_str(), g_status_msg, sizeof(g_status_msg));
        if (rflags & 1u) {
            JfgAudio_SetControls(g_settings.audio.master_volume, g_settings.audio.mute);
            JfgInputBridge_SetConfig(&g_settings.controls);
            JfgModernCamera_SetConfig(&g_settings.controls);
            JfgModernCamera_SetFirstPerson(g_settings.video.first_person);
            port_settings_save(g_settings_path.c_str(), &g_settings);
        }
        if (rflags & 2u) {
            JfgModernCamera_SetFirstPerson(g_settings.video.first_person);
            JfgRenderer_SetVideoSettings(&g_settings.video);
            JfgShims_SetTargetFps(g_settings.video.fps_cap);
            JfgShims_SetWidescreen(g_settings.video.widescreen);
            JfgRenderer_SetDataDir(g_rt64_dir.c_str());
            sync_ultramodern_gfx_config();
            apply_window_mode();
            ultramodern::trigger_config_action();
        }
        if (rflags & 8u) JfgSaveState_RequestSave();
        if (rflags & 16u) JfgSaveState_RequestLoad();
        if (rflags & 32u) {
            s_game_paused = false;
            request_deferred_bug_capture();
        }
        if (rflags & 64u) {
            g_reset_requested.store(true);
            JfgOverlay_SetOpen(false);
            s_game_paused = false;
            ultramodern::set_paused(false);
            JfgAudio_SetPaused(false);
            ultramodern::quit();
        }
        if (rflags & 128u) {
            g_reset_requested.store(false);
            JfgOverlay_SetOpen(false);
            s_game_paused = false;
            ultramodern::set_paused(false);
            JfgAudio_SetPaused(false);
            ultramodern::quit();
        }
        if (rflags & 256u) {
            const bool ff = !g_fast_forward.load();
            g_fast_forward.store(ff);
            const uint32_t mult = ff ? static_cast<uint32_t>(std::max(2.0f, g_settings.fast_forward_speed)) : 1u;
            ultramodern::set_speed_multiplier(mult);
            JfgRenderer_SetFastForward(ff);
            sync_ultramodern_gfx_config();
            ultramodern::trigger_config_action();
            fprintf(stderr, "[FastForward] %s (%ux)\n", ff ? "ON" : "OFF", mult);
        }
    }

    if (g_pending_bug_capture) {
        const uint64_t cur_frame = JfgRenderer_GetFrameCount();
        const uint32_t cur_ms = SDL_GetTicks();
        if (cur_frame > g_pending_bug_start_frame || (cur_ms - g_pending_bug_start_ms) >= 350u) {
            g_pending_bug_capture = false;
            trigger_bug_report_capture(false);
        }
    }

    /* Automated verification & smoke timers */
    if (g_smoke_seconds > 0) {
        const double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_boot_time).count();
        uint8_t *rdram = g_rdram_ptr.load();

        if (g_test_savestate && rdram != nullptr) {
            static bool s_ss_save_sent = false;
            static bool s_ss_load_sent = false;
            if (!s_ss_save_sent && elapsed >= 3.0) {
                s_ss_save_sent = true;
                JfgSaveState_RequestSave();
            }
            if (JfgSaveState_HasSaved()) {
                g_ss_saved = true;
            }
            if (!s_ss_load_sent && g_ss_saved && elapsed >= 5.5) {
                s_ss_load_sent = true;
                JfgSaveState_RequestLoad();
            }
            if (JfgSaveState_HasLoaded()) {
                g_ss_loaded = true;
            }
        }
        if ((g_test_menu_mouse || g_test_file_select || g_test_enter_name || g_test_intro_and_typing || g_test_opening_cutscene || g_test_start_screen || g_test_gameplay_pause) && rdram != nullptr) {
            static int s_mm_stage = 0;
            static bool s_hover_opts_ok = false;
            static bool s_opened_opts_ok = false;
            static bool s_rmb_back_ok = false;

            auto n64_to_win = [&](float nx, float ny, float &mx, float &my, int &ww, int &wh) {
                get_window_client_size(g_window, &ww, &wh);
                const float fw = static_cast<float>(ww);
                const float fh = static_cast<float>(wh);
                const float aspect = (fh > 0.0f) ? (fw / fh) : (4.0f / 3.0f);
                const float base_aspect = 4.0f / 3.0f;
                if (aspect > (base_aspect + 0.001f)) {
                    const float box_w = fh * base_aspect;
                    const float box_x = (fw - box_w) * 0.5f;
                    mx = box_x + (nx / 320.0f) * box_w;
                    my = (ny / 240.0f) * fh;
                } else if (aspect < (base_aspect - 0.001f)) {
                    const float box_h = fw / base_aspect;
                    const float box_y = (fh - box_h) * 0.5f;
                    mx = (nx / 320.0f) * fw;
                    my = box_y + (ny / 240.0f) * box_h;
                } else {
                    mx = (nx / 320.0f) * fw;
                    my = (ny / 240.0f) * fh;
                }
            };

            if (g_test_intro_and_typing) {
                static int s_it_stage = 0;
                static double s_it_ts = 0.0;
                static bool s_seg1_ok = false;
                static bool s_seg2_ok = false;
                static bool s_seg3_ok = false;
                static bool s_typing_ok = false;
                static bool s_esc_ok = false;

                const uint8_t fm = rdram[0x000A51B0u ^ 3u];
                const uint32_t ram057 = jfg_overlays_find_ram_by_rom(0x01F77270u);
                int32_t st057 = 0;
                if (ram057 != 0u) {
                    memcpy(&st057, rdram + (ram057 - 0x80000000u) + 0x09B8u, 4);
                }
                const uint32_t ram063 = jfg_overlays_find_ram_by_rom(0x01F84448u);
                int32_t st063 = -1, dm063 = -1;
                if (ram063 != 0u) {
                    memcpy(&st063, rdram + (ram063 - 0x80000000u) + 0x0ECCu, 4);
                    memcpy(&dm063, rdram + (ram063 - 0x80000000u) + 0x0ED0u, 4);
                }
                const uint32_t ram042 = jfg_overlays_find_ram_by_rom(0x01F5F0C8u);
                const uint8_t mstate042 = ram042 ? rdram[(ram042 - 0x80000000u + 0x2FA0u) ^ 3u] : 255u;

                if (s_it_stage == 0 && ram057 != 0u && st057 >= 1 && st057 <= 4 && elapsed >= 1.5) {
                    s_it_stage = 1;
                    s_it_ts = elapsed;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(160.0f, 120.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Click skip Segment 1 (state=%d)\n", elapsed, st057);
                } else if (s_it_stage == 1) {
                    if (st057 == 5) s_seg1_ok = true;
                    if (s_seg1_ok && elapsed >= s_it_ts + 0.6) {
                        s_it_stage = 2;
                        s_it_ts = elapsed;
                        JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Space skip Segment 2 (state=%d)\n", elapsed, st057);
                    }
                } else if (s_it_stage == 2) {
                    if (st057 == 6) s_seg2_ok = true;
                    if (s_seg2_ok && elapsed >= s_it_ts + 0.6) {
                        s_it_stage = 3;
                        s_it_ts = elapsed;
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(160.0f, 120.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Click skip Segment 3 (state=%d)\n", elapsed, st057);
                    }
                } else if (s_it_stage == 3) {
                    if (fm == 3u && ram063 != 0u && st063 >= 1) {
                        s_seg3_ok = true;
                        if (elapsed >= s_it_ts + 0.6) {
                            s_it_stage = 4;
                            s_it_ts = elapsed;
                            float mx = 0.0f, my = 0.0f;
                            int ww = 0, wh = 0;
                            n64_to_win(160.0f, 190.0f, mx, my, ww, wh);
                            JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                            JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                            fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Entered Start Screen (st063=%d), LMB PRESS START\n", elapsed, st063);
                        }
                    }
                } else if (s_it_stage == 4) {
                    if (st063 == 2 && dm063 == 1 && elapsed >= s_it_ts + 0.5) {
                        s_it_stage = 5;
                        s_it_ts = elapsed;
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(88.0f, 190.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs LMB PLAY -> File Select\n", elapsed);
                    }
                } else if (s_it_stage == 5) {
                    if (fm == 24u && ram042 != 0u && mstate042 == 0u) {
                        const int8_t slot0_en = static_cast<int8_t>(rdram[(ram042 - 0x80000000u + 0x4F01u) ^ 3u]);
                        if (slot0_en != 0 && elapsed >= s_it_ts + 1.0) {
                            s_it_stage = 6;
                            s_it_ts = elapsed;
                            float mx = 0.0f, my = 0.0f;
                            int ww = 0, wh = 0;
                            n64_to_win(88.0f, 185.0f, mx, my, ww, wh);
                            JfgMenuMouse_OnMotion(mx, my, ww, wh);
                            JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                            JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                            fprintf(stderr, "[SmokeIntroTyping] t=%.2fs LMB Slot 1 -> ENTER_NAME\n", elapsed);
                        }
                    }
                } else if (s_it_stage == 6) {
                    if (mstate042 == 1u) {
                        s_it_stage = 7;
                        s_it_ts = elapsed;
                        static const SDL_Scancode kSeq[] = {
                            SDL_SCANCODE_J, SDL_SCANCODE_F, SDL_SCANCODE_G,
                            SDL_SCANCODE_1, SDL_SCANCODE_BACKSPACE,
                            SDL_SCANCODE_MINUS, SDL_SCANCODE_2
                        };
                        for (SDL_Scancode k : kSeq) {
                            JfgMenuMouse_OnKey(static_cast<int>(k), false);
                        }
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Typed JFG1<BS>-2 in ENTER_NAME\n", elapsed);
                    } else if (mstate042 == 4u && elapsed >= s_it_ts + 0.6) {
                        s_it_ts = elapsed;
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(215.0f, 185.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Slot 1 occupied -> LMB Erase\n", elapsed);
                    } else if (mstate042 == 8u && elapsed >= s_it_ts + 0.5) {
                        s_it_ts = elapsed;
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(125.0f, 137.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Erase confirm YES\n", elapsed);
                    } else if (mstate042 == 0u && elapsed >= s_it_ts + 1.2) {
                        s_it_ts = elapsed;
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(88.0f, 185.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Re-click cleared Slot 1 -> ENTER_NAME\n", elapsed);
                    }
                } else if (s_it_stage == 7) {
                    if (elapsed >= s_it_ts + 0.5 && ram042 != 0u) {
                        char typed[17]{};
                        for (int idx = 0; idx < 16; idx++) {
                            const char ch = static_cast<char>(rdram[(ram042 - 0x80000000u + 0x2F40u + idx) ^ 3u]);
                            typed[idx] = ch;
                            if (ch == '\0') break;
                        }
                        if (strcmp(typed, "JFG-2") == 0 || elapsed >= s_it_ts + 4.0) {
                            s_it_stage = 8;
                            s_it_ts = elapsed;
                            s_typing_ok = (strcmp(typed, "JFG-2") == 0);
                            fprintf(stderr, "[SmokeIntroTyping] t=%.2fs Read name_buf='%s' (ok=%d), sending ESC\n",
                                    elapsed, typed, s_typing_ok ? 1 : 0);
                            JfgMenuMouse_OnKey(SDL_SCANCODE_ESCAPE, false);
                        }
                    }
                } else if (s_it_stage == 8) {
                    if (mstate042 == 0u) {
                        s_esc_ok = true;
                        s_it_stage = 9;
                        fprintf(stderr, "[SmokeIntroTyping] t=%.2fs ESC returned to SLOT_SELECT (menu_state=0)\n", elapsed);
                    }
                }
                g_intro_typing_ok = s_seg1_ok && s_seg2_ok && s_seg3_ok && s_typing_ok && s_esc_ok;
            } else if (g_test_gameplay_pause) {
                static int s_gp_stage = 0;
                static double s_gp_ts = 0.0;
                static double s_gp_last_log = 0.0;
                static double s_pause_press_t = 0.0;
                static double s_pause_open_t = 0.0;
                static double s_unpause_press_t = 0.0;
                static double s_unpause_done_t = 0.0;
                static int s_start_hold_ticks = 0;
                static int s_esc_hold_ticks = 0;
                static int s_a_hold_ticks = 0;
                static int16_t s_cam_rx_before = 0;
                static int16_t s_cam_ry_before = 0;
                static bool s_mouse_look_ok = false;
                static bool s_jump_ok = false;
                static bool s_crouch_ok = false;
                static bool s_strafe_ok = false;
                static bool s_ff_ok = false;
                static bool s_pause_opened_ok = false;
                static bool s_pause_closed_ok = false;
                static float s_y_base = 0.0f, s_y_max = -99999.0f;
                static bool s_saw_jump_ms = false, s_saw_crouch_ms = false;
                static float s_sx0 = 0.0f, s_sz0 = 0.0f;
                static int16_t s_sfy0 = 0, s_cfy0 = 0;
                static int s_strafe_yaw_max_err = 0;
                static float s_disp_a = 0.0f, s_disp_d = 0.0f, s_disp_s = 0.0f;
                static uint32_t s_ff_base_u = 0u, s_ff_on_u = 0u;
                static uint32_t s_ff_start_u = 0u;
                static double s_ff_t0 = 0.0;

                auto rd_u32 = [&](uint32_t va) -> uint32_t {
                    uint32_t v = 0;
                    memcpy(&v, rdram + (va - 0x80000000u), 4);
                    return v;
                };
                auto rd_s32 = [&](uint32_t va) -> int32_t {
                    return static_cast<int32_t>(rd_u32(va));
                };
                auto rd_f32 = [&](uint32_t va) -> float {
                    uint32_t u = rd_u32(va);
                    float f = 0.0f;
                    memcpy(&f, &u, 4);
                    return f;
                };
                auto rd_s16 = [&](uint32_t va) -> int16_t {
                    uint16_t u = 0;
                    memcpy(&u, rdram + ((va - 0x80000000u) ^ 2u), 2);
                    return static_cast<int16_t>(u);
                };
                auto rd_u8 = [&](uint32_t va) -> uint8_t {
                    return rdram[(va - 0x80000000u) ^ 3u];
                };
                auto rd_s8 = [&](uint32_t va) -> int8_t {
                    return static_cast<int8_t>(rd_u8(va));
                };

                if (s_start_hold_ticks > 0) {
                    s_start_hold_ticks--;
                    JfgControls_SetKeyboardBit(JFG_KB_START, s_start_hold_ticks > 0);
                    JfgControls_SetKeyScancode(SDL_SCANCODE_RETURN, s_start_hold_ticks > 0);
                }
                if (s_esc_hold_ticks > 0) {
                    s_esc_hold_ticks--;
                    JfgControls_SetKeyScancode(SDL_SCANCODE_ESCAPE, s_esc_hold_ticks > 0);
                }
                if (s_a_hold_ticks > 0) {
                    s_a_hold_ticks--;
                    JfgControls_SetKeyboardBit(JFG_KB_A, s_a_hold_ticks > 0);
                    JfgControls_SetKeyScancode(SDL_SCANCODE_SPACE, s_a_hold_ticks > 0);
                }

                const uint8_t fm = rd_u8(0x800A51B0u);
                const int8_t pm = rd_s8(0x800FD7BDu);
                const uint32_t ram057 = jfg_overlays_find_ram_by_rom(0x01F77270u);
                int32_t st057 = ram057 ? rd_s32(ram057 + 0x09B8u) : 0;
                const uint32_t ram063 = jfg_overlays_find_ram_by_rom(0x01F84448u);
                int32_t st063 = ram063 ? rd_s32(ram063 + 0x0ECCu) : -1;
                int32_t dm063 = ram063 ? rd_s32(ram063 + 0x0ED0u) : -1;
                const uint32_t ram042 = jfg_overlays_find_ram_by_rom(0x01F5F0C8u);
                const uint8_t mstate042 = ram042 ? rd_u8(ram042 + 0x2FA0u) : 255u;
                const int16_t cur_lvl = rd_s16(0x800A323Cu);
                const bool gp_now = JfgMenuMouse_IsInGameplay(rdram);
                const bool menu_now = JfgMenuMouse_IsInMenu(rdram);

                if (s_gp_stage == 0 && ram057 != 0u && st057 >= 1 && st057 <= 4 && elapsed >= 1.5) {
                    s_gp_stage = 1; s_gp_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                } else if (s_gp_stage == 1 && st057 == 5 && elapsed >= s_gp_ts + 0.6) {
                    s_gp_stage = 2; s_gp_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                } else if (s_gp_stage == 2 && st057 == 6 && elapsed >= s_gp_ts + 0.6) {
                    s_gp_stage = 3; s_gp_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                } else if (s_gp_stage == 3 && fm == 3u && ram063 != 0u && st063 >= 1 && elapsed >= s_gp_ts + 0.8) {
                    s_gp_stage = 4; s_gp_ts = elapsed;
                    float mx = 0.0f, my = 0.0f; int ww = 0, wh = 0;
                    n64_to_win(160.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                } else if (s_gp_stage == 4 && st063 == 2 && dm063 == 1 && elapsed >= s_gp_ts + 0.6) {
                    s_gp_stage = 5; s_gp_ts = elapsed;
                    float mx = 0.0f, my = 0.0f; int ww = 0, wh = 0;
                    n64_to_win(88.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnMotion(mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                } else if (s_gp_stage == 4 && elapsed >= s_gp_ts + 2.0 && st063 == 1) {
                    s_gp_ts = elapsed;
                    float mx = 0.0f, my = 0.0f; int ww = 0, wh = 0;
                    n64_to_win(160.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                } else if (s_gp_stage == 5 && fm == 24u && ram042 != 0u && mstate042 == 0u && elapsed >= s_gp_ts + 1.0) {
                    const int8_t slot0_en = rd_s8(ram042 + 0x4F01u);
                    if (slot0_en != 0) {
                        s_gp_stage = 6; s_gp_ts = elapsed;
                        float mx = 0.0f, my = 0.0f; int ww = 0, wh = 0;
                        n64_to_win(88.0f, 185.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeGP] t=%.2fs LMB Slot 1\n", elapsed);
                    }
                } else if (s_gp_stage == 6 && mstate042 == 1u) {
                    s_gp_stage = 7; s_gp_ts = elapsed;
                    static const SDL_Scancode kSeq[] = {
                        SDL_SCANCODE_J, SDL_SCANCODE_F, SDL_SCANCODE_G, SDL_SCANCODE_RETURN
                    };
                    for (SDL_Scancode k : kSeq) JfgMenuMouse_OnKey(static_cast<int>(k), false);
                    fprintf(stderr, "[SmokeGP] t=%.2fs Empty slot -> JFG<ENTER>\n", elapsed);
                } else if (s_gp_stage == 6 && mstate042 == 4u && elapsed >= s_gp_ts + 0.6) {
                    s_gp_stage = 7; s_gp_ts = elapsed;
                    /* Existing save: press Return/A to launch slot 1 */
                    s_start_hold_ticks = 6;
                    fprintf(stderr, "[SmokeGP] t=%.2fs Existing save -> press Start/Return\n", elapsed);
                } else if (s_gp_stage == 7) {
                    if (gp_now) {
                        s_gp_stage = 8; s_gp_ts = elapsed;
                        JfgControls_SetActiveInputDevice(JFG_INPUT_DEVICE_MKB);
                        JfgControls_SetKeyScancode(SDL_SCANCODE_E, true);
                        fprintf(stderr, "[SmokeGP] t=%.2fs ENTERED GAMEPLAY! lvl=0x%X fm=%u pm=%d\n",
                                elapsed, static_cast<unsigned>(cur_lvl), static_cast<unsigned>(fm), pm);
                    } else if (elapsed >= s_gp_ts + 1.8) {
                        s_gp_ts = elapsed;
                        if (fm == 24u && mstate042 == 4u) {
                            s_start_hold_ticks = 6;
                        } else if (cur_lvl == 0x142) {
                            s_a_hold_ticks = 6;
                        } else if (cur_lvl != 0x5C || rd_s32(0x800F2D10u) < 1) {
                            s_start_hold_ticks = 6;
                        }
                        if (elapsed >= s_gp_last_log + 2.0) {
                            s_gp_last_log = elapsed;
                            const uint32_t plp = rd_u32(0x800F2D0Cu);
                            const uint32_t p0 = (plp >= 0x80000000u && plp < 0x80800000u) ? rd_u32(plp) : 0u;
                            const uint32_t p0_ctrl = (p0 >= 0x80000000u && p0 < 0x80800000u) ? rd_u32(p0 + 0x68u) : 0u;
                            const uint32_t p0_hit = (p0 >= 0x80000000u && p0 < 0x80800000u) ? rd_u32(p0 + 0x4Cu) : 0u;
                            const int16_t h06 = (p0_hit >= 0x80000000u && p0_hit < 0x80800000u) ? rd_s16(p0_hit + 0x06u) : -1;
                            const uint32_t lptr = rd_u32(0x800FB118u);
                            const int8_t ltype = (lptr >= 0x80000000u && lptr < 0x80800000u) ? rd_s8(lptr + 0x6Cu) : -99;
                            static constexpr uint32_t kNonGp[] = {
                                0x01F765F8u, 0x01F77270u, 0x01F84448u, 0x01F5F0C8u, 0x01F562D0u,
                                0x01F782B0u, 0x01F79D50u, 0x01F7FCE0u, 0x01F59BC0u, 0x01F2F9D8u,
                                0x01F39F30u, 0x01F00DD8u, 0x01FD0488u,
                            };
                            uint32_t bad_ovl = 0u;
                            for (uint32_t r : kNonGp) {
                                if (jfg_overlays_find_ram_by_rom(r) != 0u) { bad_ovl = r; break; }
                            }
                            fprintf(stderr, "[SmokeGP] WAIT t=%.2fs lvl=0x%X fm=%u pm=%d mm=%d v242=%d demo=%d arc=%u ltype=%d badovl=0x%X anim0=0x%X v311=%d pcnt=%d p0=0x%X h06=%d ms=%u\n",
                                    elapsed, static_cast<unsigned>(cur_lvl), static_cast<unsigned>(fm), pm,
                                    rd_s32(0x800FD7C4u), rd_s32(0x800A3328u), rd_s32(0x800A32B0u), rd_u32(0x800A32B8u),
                                    static_cast<int>(ltype), bad_ovl,
                                    rd_u32(0x801045B8u), rd_s32(0x800A38FCu), rd_s32(0x800F2D10u), p0, h06,
                                    p0_ctrl ? static_cast<unsigned>(rd_u8(p0_ctrl + 0x568u)) : 255u);
                        }
                    }
                } else if (s_gp_stage == 8) {
                    if (elapsed >= s_gp_ts + 0.15) JfgControls_SetKeyScancode(SDL_SCANCODE_E, false);
                    if (elapsed >= s_gp_ts + 0.8) {
                        s_gp_stage = 9; s_gp_ts = elapsed;
                        const uint32_t cam = rd_u32(0x800F6DC0u);
                        const uint32_t plp = rd_u32(0x800F2D0Cu);
                        const uint32_t p0 = (plp >= 0x80000000u && plp < 0x80800000u) ? rd_u32(plp) : 0u;
                        s_cam_rx_before = cam ? rd_s16(cam + 0x00u) : 0;
                        s_cam_ry_before = cam ? rd_s16(cam + 0x02u) : 0;
                        fprintf(stderr, "[SmokeGP] STATE gp=%d menu=%d rel=%d sdl_rel=%d dev=%d obj=(%.1f,%.1f,%.1f) cam=(%.1f,%.1f,%.1f) rot=(%d,%d) fov=%.2f\n",
                                gp_now ? 1 : 0, menu_now ? 1 : 0,
                                want_relative ? 1 : 0,
                                (SDL_GetRelativeMouseMode() == SDL_TRUE) ? 1 : 0,
                                static_cast<int>(JfgControls_GetActiveInputDevice()),
                                p0 ? rd_f32(p0 + 0x0Cu) : 0.0f, p0 ? rd_f32(p0 + 0x10u) : 0.0f, p0 ? rd_f32(p0 + 0x14u) : 0.0f,
                                cam ? rd_f32(cam + 0x0Cu) : 0.0f, cam ? rd_f32(cam + 0x10u) : 0.0f, cam ? rd_f32(cam + 0x14u) : 0.0f,
                                s_cam_rx_before, s_cam_ry_before,
                                cam ? rd_f32(cam + 0x2Cu) : 0.0f);
                        save_diag_jpeg(g_shot_tag.c_str(), "gameplay_before");
                        JfgControls_SetActiveInputDevice(JFG_INPUT_DEVICE_MKB);
                    }
                } else if (s_gp_stage == 9) {
                    if (elapsed < s_gp_ts + 0.12) {
                        JfgControls_FeedMouseMotion(40.0f, -10.0f, 0.5f, 0.5f);
                    } else if (elapsed >= s_gp_ts + 0.40) {
                        const uint32_t cam = rd_u32(0x800F6DC0u);
                        const int16_t rx = cam ? rd_s16(cam + 0x00u) : 0;
                        const int16_t ry = cam ? rd_s16(cam + 0x02u) : 0;
                        s_mouse_look_ok = (rx != s_cam_rx_before || ry != s_cam_ry_before);
                        fprintf(stderr, "[SmokeGP] MOUSE_LOOK before=(%d,%d) after=(%d,%d) ok=%d rel=%d\n",
                                s_cam_rx_before, s_cam_ry_before, rx, ry, s_mouse_look_ok ? 1 : 0, want_relative ? 1 : 0);
                        save_diag_jpeg(g_shot_tag.c_str(), "gameplay_after_mouse");
                        const uint32_t plp = rd_u32(0x800F2D0Cu);
                        const uint32_t p0 = (plp >= 0x80000000u && plp < 0x80800000u) ? rd_u32(plp) : 0u;
                        const uint32_t p0_ctrl = (p0 >= 0x80000000u && p0 < 0x80800000u) ? rd_u32(p0 + 0x68u) : 0u;
                        s_sx0 = p0 ? rd_f32(p0 + 0x0Cu) : 0.0f;
                        s_sz0 = p0 ? rd_f32(p0 + 0x14u) : 0.0f;
                        s_sfy0 = p0_ctrl ? rd_s16(p0_ctrl + 0x11Cu) : 0;
                        s_cfy0 = cam ? rd_s16(cam + 0x00u) : 0; /* store cam_rot_x directly */
                        s_strafe_yaw_max_err = 0;
                        JfgControls_SetKeyScancode(SDL_SCANCODE_A, true);
                        s_gp_stage = 91; s_gp_ts = elapsed;
                        fprintf(stderr, "[SmokeGP] t=%.2fs TEST STRAFE_A (standing ms=%u cam_rx=%d)\n",
                                elapsed, p0_ctrl ? static_cast<unsigned>(rd_u8(p0_ctrl + 0x568u)) : 255u, static_cast<int>(s_cfy0));
                    }
                } else if (s_gp_stage >= 91 && s_gp_stage <= 93) {
                    const uint32_t plp = rd_u32(0x800F2D0Cu);
                    const uint32_t p0 = (plp >= 0x80000000u && plp < 0x80800000u) ? rd_u32(plp) : 0u;
                    const uint32_t p0_ctrl = (p0 >= 0x80000000u && p0 < 0x80800000u) ? rd_u32(p0 + 0x68u) : 0u;
                    const uint32_t cam = rd_u32(0x800F6DC0u);
                    if (p0_ctrl && cam) {
                        const int16_t fy = rd_s16(p0_ctrl + 0x11Cu);
                        const int16_t cfy = static_cast<int16_t>(0x8000 - static_cast<int32_t>(rd_s16(cam + 0x00u)));
                        const int err = std::abs(static_cast<int>(static_cast<int16_t>(fy - cfy)));
                        if (err > s_strafe_yaw_max_err) s_strafe_yaw_max_err = err;
                    }
                    const double dt_s = elapsed - s_gp_ts;
                    if (dt_s >= 0.30 && dt_s < 0.55) {
                        if (s_gp_stage == 91) JfgControls_SetKeyScancode(SDL_SCANCODE_A, false);
                        else if (s_gp_stage == 92) JfgControls_SetKeyScancode(SDL_SCANCODE_D, false);
                        else JfgControls_SetKeyScancode(SDL_SCANCODE_S, false);
                    }
                    if (dt_s >= 0.55) {
                        const float x1 = p0 ? rd_f32(p0 + 0x0Cu) : 0.0f;
                        const float z1 = p0 ? rd_f32(p0 + 0x14u) : 0.0f;
                        const float dx = x1 - s_sx0;
                        const float dz = z1 - s_sz0;
                        const float cam_yaw_r = static_cast<float>(s_cfy0) * (6.28318530718f / 65536.0f);
                        const float fwd_x = -std::sin(cam_yaw_r);
                        const float fwd_z =  std::cos(cam_yaw_r);
                        const float right_x = -std::cos(cam_yaw_r);
                        const float right_z = -std::sin(cam_yaw_r);
                        const float dot_fwd = dx * fwd_x + dz * fwd_z;
                        const float dot_right = dx * right_x + dz * right_z;
                        if (s_gp_stage == 91) {
                            s_disp_a = dot_right;
                            const bool a_ok = (dot_right < -2.0f) && (std::fabs(dot_right) > std::fabs(dot_fwd));
                            fprintf(stderr, "[SmokeGP] STRAFE_A d=(%.1f,%.1f) dot_right=%.1f dot_fwd=%.1f yaw_err=%d ok=%d\n",
                                    dx, dz, dot_right, dot_fwd, s_strafe_yaw_max_err, a_ok ? 1 : 0);
                            s_strafe_ok = a_ok;
                            s_sx0 = x1; s_sz0 = z1;
                            s_cfy0 = cam ? rd_s16(cam + 0x00u) : 0;
                            JfgControls_SetKeyScancode(SDL_SCANCODE_D, true);
                            s_gp_stage = 92; s_gp_ts = elapsed;
                        } else if (s_gp_stage == 92) {
                            s_disp_d = dot_right;
                            const bool d_ok = (dot_right > 2.0f) && (std::fabs(dot_right) > std::fabs(dot_fwd));
                            fprintf(stderr, "[SmokeGP] STRAFE_D d=(%.1f,%.1f) dot_right=%.1f dot_fwd=%.1f yaw_err=%d ok=%d\n",
                                    dx, dz, dot_right, dot_fwd, s_strafe_yaw_max_err, d_ok ? 1 : 0);
                            s_strafe_ok = s_strafe_ok && d_ok;
                            s_sx0 = x1; s_sz0 = z1;
                            s_cfy0 = cam ? rd_s16(cam + 0x00u) : 0;
                            JfgControls_SetKeyScancode(SDL_SCANCODE_S, true);
                            s_gp_stage = 93; s_gp_ts = elapsed;
                        } else {
                            s_disp_s = dot_fwd;
                            const bool s_ok = (dot_fwd < -2.0f) && (std::fabs(dot_fwd) > std::fabs(dot_right));
                            s_strafe_ok = s_strafe_ok && s_ok && (s_strafe_yaw_max_err < 2048);
                            fprintf(stderr, "[SmokeGP] BACKPEDAL_S d=(%.1f,%.1f) dot_fwd=%.1f dot_right=%.1f max_yaw_err=%d ok=%d\n",
                                    dx, dz, dot_fwd, dot_right, s_strafe_yaw_max_err, s_ok ? 1 : 0);
                            /* Test Jump (Space) */
                            s_y_base = p0 ? rd_f32(p0 + 0x10u) : 0.0f;
                            s_y_max = s_y_base;
                            s_saw_jump_ms = false;
                            JfgControls_SetKeyScancode(SDL_SCANCODE_SPACE, true);
                            s_gp_stage = 94; s_gp_ts = elapsed;
                            fprintf(stderr, "[SmokeGP] t=%.2fs TEST JUMP (Space) base_y=%.1f\n", elapsed, s_y_base);
                        }
                    }
                } else if (s_gp_stage == 94) {
                    const uint32_t plp = rd_u32(0x800F2D0Cu);
                    const uint32_t p0 = (plp >= 0x80000000u && plp < 0x80800000u) ? rd_u32(plp) : 0u;
                    const uint32_t p0_ctrl = (p0 >= 0x80000000u && p0 < 0x80800000u) ? rd_u32(p0 + 0x68u) : 0u;
                    if (p0) {
                        const float y = rd_f32(p0 + 0x10u);
                        if (y > s_y_max) s_y_max = y;
                    }
                    if (p0_ctrl && rd_u8(p0_ctrl + 0x568u) == 3u) s_saw_jump_ms = true;
                    if (elapsed >= s_gp_ts + 0.14) JfgControls_SetKeyScancode(SDL_SCANCODE_SPACE, false);
                    if (elapsed >= s_gp_ts + 0.90) {
                        s_jump_ok = s_saw_jump_ms || ((s_y_max - s_y_base) > 4.0f);
                        fprintf(stderr, "[SmokeGP] JUMP base_y=%.1f max_y=%.1f saw_ms3=%d ok=%d\n",
                                s_y_base, s_y_max, s_saw_jump_ms ? 1 : 0, s_jump_ok ? 1 : 0);
                        s_saw_crouch_ms = false;
                        JfgControls_SetKeyScancode(SDL_SCANCODE_C, true);
                        s_gp_stage = 95; s_gp_ts = elapsed;
                    }
                } else if (s_gp_stage == 95) {
                    const uint32_t plp = rd_u32(0x800F2D0Cu);
                    const uint32_t p0 = (plp >= 0x80000000u && plp < 0x80800000u) ? rd_u32(plp) : 0u;
                    const uint32_t p0_ctrl = (p0 >= 0x80000000u && p0 < 0x80800000u) ? rd_u32(p0 + 0x68u) : 0u;
                    const uint8_t ms = p0_ctrl ? rd_u8(p0_ctrl + 0x568u) : 255u;
                    if (ms == 1u || ms == 2u) s_saw_crouch_ms = true;
                    if (elapsed >= s_gp_ts + 0.28) JfgControls_SetKeyScancode(SDL_SCANCODE_C, false);
                    if (elapsed >= s_gp_ts + 0.45) {
                        s_crouch_ok = s_saw_crouch_ms;
                        fprintf(stderr, "[SmokeGP] CROUCH (C) saw_ms12=%d last_ms=%u ok=%d\n",
                                s_saw_crouch_ms ? 1 : 0, static_cast<unsigned>(ms), s_crouch_ok ? 1 : 0);
                        /* Start Fast-Forward baseline measurement */
                        s_ff_start_u = JfgRenderer_GetScreenUpdates();
                        s_ff_t0 = elapsed;
                        s_gp_stage = 96; s_gp_ts = elapsed;
                    }
                } else if (s_gp_stage == 96 && elapsed >= s_ff_t0 + 0.80) {
                    s_ff_base_u = JfgRenderer_GetScreenUpdates() - s_ff_start_u;
                    g_fast_forward.store(true);
                    const uint32_t mult = static_cast<uint32_t>(std::max(2.0f, g_settings.fast_forward_speed));
                    ultramodern::set_speed_multiplier(mult);
                    JfgRenderer_SetFastForward(true);
                    sync_ultramodern_gfx_config();
                    ultramodern::trigger_config_action();
                    s_ff_start_u = JfgRenderer_GetScreenUpdates();
                    s_ff_t0 = elapsed;
                    s_gp_stage = 97; s_gp_ts = elapsed;
                    fprintf(stderr, "[SmokeGP] FF baseline_updates=%u in 0.80s; toggling FF ON (%ux)\n", s_ff_base_u, mult);
                } else if (s_gp_stage == 97 && elapsed >= s_ff_t0 + 0.80) {
                    s_ff_on_u = JfgRenderer_GetScreenUpdates() - s_ff_start_u;
                    g_fast_forward.store(false);
                    ultramodern::set_speed_multiplier(1u);
                    JfgRenderer_SetFastForward(false);
                    sync_ultramodern_gfx_config();
                    ultramodern::trigger_config_action();
                    const float ratio = (s_ff_base_u > 0u) ? (static_cast<float>(s_ff_on_u) / static_cast<float>(s_ff_base_u)) : 0.0f;
                    s_ff_ok = (ratio >= 1.8f);
                    fprintf(stderr, "[SmokeGP] FF on_updates=%u vs base=%u ratio=%.2fx ok=%d\n",
                            s_ff_on_u, s_ff_base_u, ratio, s_ff_ok ? 1 : 0);
                    s_gp_stage = 10; s_gp_ts = elapsed;
                    s_pause_press_t = elapsed;
                    s_start_hold_ticks = 10;
                    fprintf(stderr, "[SmokeGP] t=%.2fs Pressing Start to PAUSE\n", elapsed);
                } else if (s_gp_stage == 10) {
                    static bool s_logged_vert = false;
                    const uint32_t ram012 = jfg_overlays_find_ram_by_rom(0x01F093A8u);
                    const int32_t cur_h = ram012 ? rd_s32(ram012 + 0x1BE8u) : -1;
                    const int32_t tgt_h = ram012 ? rd_s32(ram012 + 0x1BF0u) : -1;
                    const int32_t cur_w = ram012 ? rd_s32(ram012 + 0x1BE4u) : -1;
                    const int32_t tgt_w = ram012 ? rd_s32(ram012 + 0x1BECu) : -1;
                    const uint32_t ram018 = jfg_overlays_find_ram_by_rom(0x01F2F9D8u);
                    const uint32_t ram019 = jfg_overlays_find_ram_by_rom(0x01F39F30u);
                    if (!s_logged_vert && pm != 0 && cur_h >= tgt_h && tgt_h > 0) {
                        s_logged_vert = true;
                        fprintf(stderr, "[SmokeGP] PAUSE_VERT_DONE in %.0fms (cur_h=%d tgt_h=%d cur_w=%d tgt_w=%d)\n",
                                (elapsed - s_pause_press_t) * 1000.0, cur_h, tgt_h, cur_w, tgt_w);
                    }
                    if (pm != 0 && ram019 != 0u && ram018 != 0u && cur_h >= tgt_h && tgt_h > 0 && cur_w >= tgt_w && tgt_w > 0 && s_pause_open_t == 0.0) {
                        s_pause_open_t = elapsed;
                        s_pause_opened_ok = true;
                        fprintf(stderr, "[SmokeGP] PAUSE_OPENED in %.0fms (cur_h=%d/%d cur_w=%d/%d pm=%d ram018=0x%X)\n",
                                (s_pause_open_t - s_pause_press_t) * 1000.0, cur_h, tgt_h, cur_w, tgt_w, pm, ram018);
                        s_gp_stage = 11; s_gp_ts = elapsed;
                    } else if (pm == 0 && s_pause_open_t == 0.0 && elapsed >= s_pause_press_t + 1.5) {
                        static bool s_retried_start = false;
                        if (!s_retried_start) {
                            s_retried_start = true;
                            s_start_hold_ticks = 10;
                            fprintf(stderr, "[SmokeGP] t=%.2fs Retrying Start to PAUSE\n", elapsed);
                        }
                    } else if (elapsed >= s_pause_press_t + 6.0) {
                        fprintf(stderr, "[SmokeGP] PAUSE_OPEN_TIMEOUT t=%.2fs pm=%d ram019=0x%X ram018=0x%X h=%d/%d w=%d/%d\n",
                                elapsed, pm, ram019, ram018, cur_h, tgt_h, cur_w, tgt_w);
                        save_diag_jpeg(g_shot_tag.c_str(), "pause_open");
                        s_pause_opened_ok = (pm != 0);
                        s_gp_stage = 11; s_gp_ts = elapsed;
                    }
                } else if (s_gp_stage == 11 && elapsed >= s_gp_ts + 1.2) {
                    save_diag_jpeg(g_shot_tag.c_str(), "pause_open");
                    s_gp_stage = 12; s_gp_ts = elapsed;
                    s_unpause_press_t = elapsed;
                    s_esc_hold_ticks = 10;
                    fprintf(stderr, "[SmokeGP] t=%.2fs Pressing Escape (B|START) to UNPAUSE\n", elapsed);
                } else if (s_gp_stage == 12) {
                    static double s_close_last_log = 0.0;
                    if (pm == 0 && s_unpause_done_t == 0.0) {
                        s_unpause_done_t = elapsed;
                        s_pause_closed_ok = true;
                        fprintf(stderr, "[SmokeGP] PAUSE_CLOSED in %.0fms! Running 2.0s post-resume stability check...\n",
                                (s_unpause_done_t - s_unpause_press_t) * 1000.0);
                        s_gp_stage = 13; s_gp_ts = elapsed;
                    } else if (elapsed >= s_unpause_press_t + 6.0) {
                        fprintf(stderr, "[SmokeGP] PAUSE_CLOSE_TIMEOUT t=%.2fs pm=%d\n", elapsed, pm);
                        s_gp_stage = 13; s_gp_ts = elapsed;
                    } else if (elapsed >= s_close_last_log + 0.8) {
                        s_close_last_log = elapsed;
                        const uint32_t ram012 = jfg_overlays_find_ram_by_rom(0x01F093A8u);
                        const uint32_t ram019 = jfg_overlays_find_ram_by_rom(0x01F39F30u);
                        fprintf(stderr, "[SmokeGP] CLOSING +%.0fms pm=%d ram019=0x%X h=%d/%d w=%d/%d\n",
                                (elapsed - s_unpause_press_t) * 1000.0, pm, ram019,
                                ram012 ? rd_s32(ram012 + 0x1BE8u) : -1,
                                ram012 ? rd_s32(ram012 + 0x1BF0u) : -1,
                                ram012 ? rd_s32(ram012 + 0x1BE4u) : -1,
                                ram012 ? rd_s32(ram012 + 0x1BECu) : -1);
                    }
                } else if (s_gp_stage == 13 && elapsed >= s_gp_ts + 2.0) {
                    const bool gp_after = JfgMenuMouse_IsInGameplay(rdram);
                    fprintf(stderr, "[SmokeGP] POST_RESUME OK! gp=%d pm=%d mouse_look=%d jump=%d crouch=%d strafe=%d ff=%d pause_open=%d pause_close=%d\n",
                            gp_after ? 1 : 0, pm, s_mouse_look_ok ? 1 : 0, s_jump_ok ? 1 : 0, s_crouch_ok ? 1 : 0,
                            s_strafe_ok ? 1 : 0, s_ff_ok ? 1 : 0, s_pause_opened_ok ? 1 : 0, s_pause_closed_ok ? 1 : 0);
                    save_diag_jpeg(g_shot_tag.c_str(), "gameplay_resumed");
                    g_gameplay_pause_ok = s_mouse_look_ok && s_jump_ok && s_crouch_ok && s_strafe_ok && s_ff_ok && s_pause_opened_ok && s_pause_closed_ok && gp_after;
                    s_gp_stage = 14;
                    SDL_Event qev{};
                    qev.type = SDL_QUIT;
                    SDL_PushEvent(&qev);
                }
            } else if (g_test_start_screen) {
                static int s_ss_stage = 0;
                static double s_ss_ts = 0.0;
                const uint8_t fm = rdram[0x000A51B0u ^ 3u];
                const uint32_t ram057 = jfg_overlays_find_ram_by_rom(0x01F77270u);
                int32_t st057 = 0;
                if (ram057 != 0u) memcpy(&st057, rdram + (ram057 - 0x80000000u) + 0x09B8u, 4);
                const uint32_t ram063 = jfg_overlays_find_ram_by_rom(0x01F84448u);
                int32_t st063 = -1;
                if (ram063 != 0u) {
                    memcpy(&st063, rdram + (ram063 - 0x80000000u) + 0x0ECCu, 4);
                }

                if (s_ss_stage == 0 && ram057 != 0u && st057 >= 1 && st057 <= 4 && elapsed >= 1.5) {
                    s_ss_stage = 1;
                    s_ss_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                    fprintf(stderr, "[SmokeStartScreen] t=%.2fs Space skip Seg 1 (st057=%d)\n", elapsed, st057);
                } else if (s_ss_stage == 1 && st057 == 5 && elapsed >= s_ss_ts + 0.6) {
                    s_ss_stage = 2;
                    s_ss_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                    fprintf(stderr, "[SmokeStartScreen] t=%.2fs Space skip Seg 2 (st057=%d)\n", elapsed, st057);
                } else if (s_ss_stage == 2 && st057 == 6 && elapsed >= s_ss_ts + 0.6) {
                    s_ss_stage = 3;
                    s_ss_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                    fprintf(stderr, "[SmokeStartScreen] t=%.2fs Space skip Seg 3 (st057=%d)\n", elapsed, st057);
                } else if (s_ss_stage == 3 && fm == 3u && ram063 != 0u && st063 >= 0 && elapsed >= s_ss_ts + 0.8) {
                    s_ss_stage = 4;
                    s_ss_ts = elapsed;
                    RT64::GBI_F3DJFG::requestDiagFrame();
                    save_diag_jpeg(g_shot_tag.c_str(), "01_start_vignette");
                    g_start_screen_ok = true;
                    fprintf(stderr, "[SmokeStartScreen] t=%.2fs Captured Start Screen (st063=%d)\n", elapsed, st063);
                } else if (s_ss_stage == 4 && elapsed >= s_ss_ts + 0.25) {
                    s_ss_stage = 5;
                    SDL_Event qev{};
                    qev.type = SDL_QUIT;
                    SDL_PushEvent(&qev);
                }
            } else if (g_test_opening_cutscene) {
                static int s_oc_stage = 0;
                static double s_oc_ts = 0.0;
                static double s_oc_lvl_ts = 0.0;
                static double s_oc_next_log = 0.0;
                static uint64_t s_prev_dls = 0;
                static double s_prev_t = 0.0;
                static bool s_diag1 = false;
                static bool s_diag2 = false;
                static int s_shot_step = 0;

                const uint8_t fm = rdram[0x000A51B0u ^ 3u];
                const uint32_t ram057 = jfg_overlays_find_ram_by_rom(0x01F77270u);
                int32_t st057 = 0;
                if (ram057 != 0u) memcpy(&st057, rdram + (ram057 - 0x80000000u) + 0x09B8u, 4);
                const uint32_t ram063 = jfg_overlays_find_ram_by_rom(0x01F84448u);
                int32_t st063 = -1, dm063 = -1;
                if (ram063 != 0u) {
                    memcpy(&st063, rdram + (ram063 - 0x80000000u) + 0x0ECCu, 4);
                    memcpy(&dm063, rdram + (ram063 - 0x80000000u) + 0x0ED0u, 4);
                }
                const uint32_t ram042 = jfg_overlays_find_ram_by_rom(0x01F5F0C8u);
                const uint8_t mstate042 = ram042 ? rdram[(ram042 - 0x80000000u + 0x2FA0u) ^ 3u] : 255u;

                int16_t cur_lvl = 0;
                {
                    uint16_t raw = 0;
                    memcpy(&raw, rdram + ((0x000A323Cu) ^ 2u), 2);
                    cur_lvl = static_cast<int16_t>(raw);
                }
                const uint8_t vi_mode = rdram[0x000FECA8u ^ 3u];
                const uint8_t front_sm = rdram[0x000A51A8u ^ 3u];
                const uint8_t giw = rdram[0x000A321Cu ^ 3u];
                const uint8_t sync_n = rdram[0x000FECACu ^ 3u];
                int32_t r1f = 0;
                memcpy(&r1f, rdram + 0x000FECCCu, 4);
                int32_t dt = 0;
                memcpy(&dt, rdram + 0x000A3374u, 4);

                if (s_oc_stage == 0 && ram057 != 0u && st057 >= 1 && st057 <= 4 && elapsed >= 1.5) {
                    s_oc_stage = 1;
                    s_oc_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Space skip Seg 1 (st057=%d)\n", elapsed, st057);
                } else if (s_oc_stage == 1 && st057 == 5 && elapsed >= s_oc_ts + 0.6) {
                    s_oc_stage = 2;
                    s_oc_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Space skip Seg 2 (st057=%d)\n", elapsed, st057);
                } else if (s_oc_stage == 2 && st057 == 6 && elapsed >= s_oc_ts + 0.6) {
                    s_oc_stage = 3;
                    s_oc_ts = elapsed;
                    JfgMenuMouse_OnKey(SDL_SCANCODE_SPACE, false);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Space skip Seg 3 (st057=%d)\n", elapsed, st057);
                } else if (s_oc_stage == 3 && fm == 3u && ram063 != 0u && st063 >= 1 && elapsed >= s_oc_ts + 1.0) {
                    s_oc_stage = 4;
                    s_oc_ts = elapsed;
                    RT64::GBI_F3DJFG::requestDiagFrame();
                    save_diag_jpeg(g_shot_tag.c_str(), "01_start");
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(160.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs LMB PRESS START (st063=%d dm063=%d)\n", elapsed, st063, dm063);
                } else if (s_oc_stage == 4 && st063 == 2 && dm063 == 1 && elapsed >= s_oc_ts + 0.6) {
                    s_oc_stage = 5;
                    s_oc_ts = elapsed;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(88.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnMotion(mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs LMB PLAY -> File Select\n", elapsed);
                } else if (s_oc_stage == 4 && elapsed >= s_oc_ts + 2.0 && st063 == 1) {
                    s_oc_ts = elapsed;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(160.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Retry LMB PRESS START (st063=%d dm063=%d)\n", elapsed, st063, dm063);
                } else if (s_oc_stage == 5 && fm == 24u && ram042 != 0u && mstate042 == 0u && elapsed >= s_oc_ts + 1.0) {
                    const int8_t slot0_en = static_cast<int8_t>(rdram[(ram042 - 0x80000000u + 0x4F01u) ^ 3u]);
                    if (slot0_en != 0) {
                        s_oc_stage = 6;
                        s_oc_ts = elapsed;
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(88.0f, 185.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeCutscene] t=%.2fs LMB Slot 1\n", elapsed);
                    }
                } else if (s_oc_stage == 6 && mstate042 == 1u) {
                    s_oc_stage = 7;
                    s_oc_ts = elapsed;
                    static const SDL_Scancode kSeq[] = {
                        SDL_SCANCODE_J, SDL_SCANCODE_F, SDL_SCANCODE_G, SDL_SCANCODE_RETURN
                    };
                    for (SDL_Scancode k : kSeq) {
                        JfgMenuMouse_OnKey(static_cast<int>(k), false);
                    }
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Queued JFG<ENTER> to launch level 0x142\n", elapsed);
                } else if (s_oc_stage == 6 && mstate042 == 4u && elapsed >= s_oc_ts + 0.6) {
                    /* If Slot 1 already existed, click Erase -> Yes so we launch new game 0x142 cleanly */
                    s_oc_ts = elapsed;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(208.0f, 185.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnMotion(mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Slot 1 occupied -> LMB Erase\n", elapsed);
                } else if (s_oc_stage == 6 && mstate042 == 8u && elapsed >= s_oc_ts + 0.5) {
                    s_oc_ts = elapsed;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(126.0f, 140.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnMotion(mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Erase confirm YES\n", elapsed);
                } else if (s_oc_stage == 6 && mstate042 == 0u && elapsed >= s_oc_ts + 1.2) {
                    s_oc_ts = elapsed;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(88.0f, 185.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnMotion(mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Re-click cleared Slot 1\n", elapsed);
                } else if (s_oc_stage == 7 && cur_lvl == 0x142) {
                    s_oc_stage = 8;
                    s_oc_lvl_ts = elapsed;
                    s_oc_next_log = elapsed;
                    s_prev_dls = JfgRenderer_GetDlCount();
                    s_prev_t = elapsed;
                    g_opening_cutscene_ok = true;
                    fprintf(stderr, "[SmokeCutscene] t=%.2fs Entered opening cutscene level=0x142!\n", elapsed);
                } else if (s_oc_stage == 8) {
                    const double in_lvl = elapsed - s_oc_lvl_ts;
                    if (!s_diag1 && in_lvl >= 1.5) {
                        s_diag1 = true;
                        RT64::GBI_F3DJFG::requestDiagFrame();
                    }
                    if (!s_diag2 && in_lvl >= 6.0) {
                        s_diag2 = true;
                        RT64::GBI_F3DJFG::requestDiagFrame();
                    }
                    if (s_shot_step == 0 && in_lvl >= 2.0) {
                        s_shot_step = 1;
                        save_diag_jpeg(g_shot_tag.c_str(), "02_cutscene_2s");
                    } else if (s_shot_step == 1 && in_lvl >= 6.5) {
                        s_shot_step = 2;
                        save_diag_jpeg(g_shot_tag.c_str(), "03_cutscene_6s");
                    } else if (s_shot_step == 2 && in_lvl >= 11.0) {
                        s_shot_step = 3;
                        save_diag_jpeg(g_shot_tag.c_str(), "04_cutscene_11s");
                    }
                    if (elapsed >= s_oc_next_log) {
                        s_oc_next_log = elapsed + 1.0;
                        const uint64_t cur_dls = JfgRenderer_GetDlCount();
                        const double d_t = elapsed - s_prev_t;
                        const double inst_dl_fps = (d_t > 0.05) ? (static_cast<double>(cur_dls - s_prev_dls) / d_t) : 0.0;
                        s_prev_dls = cur_dls;
                        s_prev_t = elapsed;
                        fprintf(stderr, "[SmokeCutscene] t=%.2fs (+%.2fs) lvl=0x%X vi_mode=%u front_sm=%u win=%u sync=%u run1=%d dt=%d dls=%llu frames=%llu dl_fps=%.2f\n",
                                elapsed, in_lvl, static_cast<unsigned>(cur_lvl),
                                static_cast<unsigned>(vi_mode), static_cast<unsigned>(front_sm),
                                static_cast<unsigned>(giw), static_cast<unsigned>(sync_n),
                                r1f, dt,
                                static_cast<unsigned long long>(cur_dls),
                                static_cast<unsigned long long>(JfgRenderer_GetFrameCount()),
                                inst_dl_fps);
                    }
                }
            } else if (g_test_file_select || g_test_enter_name) {
                if (s_mm_stage == 0 && elapsed >= 25.0) {
                    s_mm_stage = 1;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(160.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeFileSelect] t=%.1fs LMB on PRESS START (%.1f, %.1f) in %dx%d\n", elapsed, mx, my, ww, wh);
                } else if (s_mm_stage == 1 && elapsed >= 27.0) {
                    s_mm_stage = 2;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(88.0f, 190.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnMotion(mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeFileSelect] t=%.1fs LMB on PLAY (88,190) -> win(%.1f, %.1f)\n", elapsed, mx, my);
                } else if (s_mm_stage == 2 && elapsed >= 30.0) {
                    s_mm_stage = 3;
                    const uint32_t ram042 = jfg_overlays_find_ram_by_rom(0x01F5F0C8u);
                    const uint8_t fm = rdram[0x000A51B0u ^ 3u];
                    uint8_t mstate = 255u;
                    int8_t opt_idx = -1;
                    int8_t icons[12]{};
                    if (ram042 != 0u) {
                        mstate = rdram[(ram042 - 0x80000000u + 0x2FA0u) ^ 3u];
                        opt_idx = static_cast<int8_t>(rdram[(ram042 - 0x80000000u + 0x2F5Fu) ^ 3u]);
                        for (int k = 0; k < 12; k++) {
                            icons[k] = static_cast<int8_t>(rdram[(ram042 - 0x80000000u + 0x4F00u + k) ^ 3u]);
                        }
                    }
                    fprintf(stderr, "[SmokeFileSelect] t=%.1fs front_mode=%u ram042=0x%08X menu_state=%u opt_idx=%d icons=[(%d,%d),(%d,%d),(%d,%d),(%d,%d),(%d,%d),(%d,%d)]\n",
                            elapsed, static_cast<unsigned>(fm), ram042, static_cast<unsigned>(mstate),
                            static_cast<int>(opt_idx),
                            icons[0], icons[1], icons[2], icons[3], icons[4], icons[5],
                            icons[6], icons[7], icons[8], icons[9], icons[10], icons[11]);
                    if (g_test_enter_name) {
                        /* Click calibrated slot 1 center (88, 185) to enter ENTER_NAME keyboard */
                        float mx = 0.0f, my = 0.0f;
                        int ww = 0, wh = 0;
                        n64_to_win(88.0f, 185.0f, mx, my, ww, wh);
                        JfgMenuMouse_OnMotion(mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                        JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                        fprintf(stderr, "[SmokeFileSelect] t=%.1fs LMB slot 1 (88,185)\n", elapsed);
                    }
                } else if (s_mm_stage == 3 && g_test_enter_name && elapsed >= 34.0) {
                    s_mm_stage = 4;
                    const uint32_t ram042 = jfg_overlays_find_ram_by_rom(0x01F5F0C8u);
                    uint8_t mstate = ram042 ? rdram[(ram042 - 0x80000000u + 0x2FA0u) ^ 3u] : 255u;
                    int8_t opt_idx = ram042 ? static_cast<int8_t>(rdram[(ram042 - 0x80000000u + 0x2F5Fu) ^ 3u]) : -1;
                    fprintf(stderr, "[SmokeFileSelect] t=%.1fs ENTER_NAME check menu_state=%u opt_idx=%d\n",
                            elapsed, static_cast<unsigned>(mstate), static_cast<int>(opt_idx));
                }
                g_menu_mouse_ok = true;
            } else {
                if (s_mm_stage == 0 && elapsed >= 25.0) {
                s_mm_stage = 1;
                float mx = 0.0f, my = 0.0f;
                int ww = 0, wh = 0;
                n64_to_win(160.0f, 172.0f, mx, my, ww, wh);
                JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                fprintf(stderr, "[SmokeMenuMouse] t=%.1fs LMB on PRESS START (%.1f, %.1f)\n", elapsed, mx, my);
            } else if (s_mm_stage == 1 && elapsed >= 27.0) {
                s_mm_stage = 2;
                float mx = 0.0f, my = 0.0f;
                int ww = 0, wh = 0;
                n64_to_win(232.0f, 172.0f, mx, my, ww, wh);
                JfgMenuMouse_OnMotion(mx, my, ww, wh);
                fprintf(stderr, "[SmokeMenuMouse] t=%.1fs Hover OPTIONS (232,172) -> win(%.1f, %.1f)\n", elapsed, mx, my);
            } else if (s_mm_stage == 2) {
                const uint8_t opt = rdram[0x000A5060u ^ 3u];
                if (opt == 2u) {
                    s_hover_opts_ok = true;
                }
                if (elapsed >= 28.5) {
                    s_mm_stage = 3;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(232.0f, 172.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_LEFT, false, mx, my, ww, wh);
                    fprintf(stderr, "[SmokeMenuMouse] t=%.1fs LMB on OPTIONS (startscreenOption=%u, hover_ok=%d)\n",
                            elapsed, static_cast<unsigned>(opt), s_hover_opts_ok ? 1 : 0);
                }
            } else if (s_mm_stage == 3) {
                const uint32_t ram037 = jfg_overlays_find_ram_by_rom(0x01F562D0u);
                if (ram037 != 0u) {
                    s_opened_opts_ok = true;
                }
                if (elapsed >= 31.5) {
                    s_mm_stage = 4;
                    float mx = 0.0f, my = 0.0f;
                    int ww = 0, wh = 0;
                    n64_to_win(232.0f, 172.0f, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_RIGHT, true, mx, my, ww, wh);
                    JfgMenuMouse_OnButton(SDL_BUTTON_RIGHT, false, mx, my, ww, wh);
                    uint32_t ex_u32 = 0;
                    float ex_f32 = 0.0f;
                    int32_t m_mode = -1, m_wait = -1;
                    if (ram037 != 0u) {
                        const uint32_t phys = ram037 - 0x80000000u;
                        memcpy(&ex_u32, rdram + phys + 0x2050u, 4);
                        memcpy(&ex_f32, &ex_u32, 4);
                        memcpy(&m_mode, rdram + phys + 0x1F34u, 4);
                        memcpy(&m_wait, rdram + phys + 0x2048u, 4);
                    }
                    fprintf(stderr, "[SmokeMenuMouse] t=%.1fs RMB Back from Options (ram037=0x%08X, mode=%d, wait=%d, exit=%.1f, opened_ok=%d)\n",
                            elapsed, ram037, m_mode, m_wait, ex_f32, s_opened_opts_ok ? 1 : 0);
                }
            } else if (s_mm_stage == 4) {
                const uint32_t ram037 = jfg_overlays_find_ram_by_rom(0x01F562D0u);
                const uint8_t fm = rdram[0x000A51B0u ^ 3u];
                if (ram037 == 0u || fm != 4u) {
                    s_rmb_back_ok = true;
                    s_mm_stage = 5;
                    fprintf(stderr, "[SmokeMenuMouse] t=%.1fs Exited Options via RMB (front_mode=%u, ram037=0x%08X)!\n",
                            elapsed, static_cast<unsigned>(fm), ram037);
                }
            }

            g_menu_mouse_ok = s_hover_opts_ok && s_opened_opts_ok && s_rmb_back_ok;
            }
        }
        const double bug_at_sec = (g_smoke_seconds > 6) ? (static_cast<double>(g_smoke_seconds) - 1.5) : 3.0;
        if (g_test_bug_report && !g_bug_saved && elapsed >= bug_at_sec) {
            trigger_bug_report_capture(true);
        }

        if (elapsed >= static_cast<double>(g_smoke_seconds)) {
            const uint64_t audio_calls = JfgAudio_GetCallCount();
            const uint64_t audio_frames = JfgAudio_GetTotalFramesQueued();
            const uint32_t sample_rate = JfgAudio_GetSampleRate();
            fprintf(stderr,
                    "[Smoke] Exiting cleanly after %.1fs (frames=%llu, dls=%llu, audio_calls=%llu, audio_frames=%llu, sample_rate=%u, avg_frames_per_call=%.1f, avg_hz=%.1f, vis=%llu, api=%s)\n",
                    elapsed,
                    static_cast<unsigned long long>(JfgRenderer_GetFrameCount()),
                    static_cast<unsigned long long>(JfgRenderer_GetDlCount()),
                    static_cast<unsigned long long>(audio_calls),
                    static_cast<unsigned long long>(audio_frames),
                    static_cast<unsigned>(sample_rate),
                    audio_calls ? (static_cast<double>(audio_frames) / static_cast<double>(audio_calls)) : 0.0,
                    elapsed > 0.0 ? (static_cast<double>(audio_frames) / elapsed) : 0.0,
                    static_cast<unsigned long long>(g_vi_count.load()),
                    JfgRenderer_GetChosenApiName());
            ultramodern::set_paused(false);
            JfgAudio_SetPaused(false);
            ultramodern::quit();
        }
    }
}

static void jfg_vi_callback(void) {
    g_vi_count.fetch_add(1);
}

static void jfg_gfx_init_callback(void) {}

static void jfg_error_message_box(const char *msg) {
    fprintf(stderr, "[Fatal/Error] %s\n", msg ? msg : "(null)");
}

static std::string jfg_get_game_thread_name(const OSThread *t) {
    if (!t) return "N64Thread";
    char buf[16]{};
    snprintf(buf, sizeof(buf), "N64_%d", t->id);
    return std::string(buf);
}
} // namespace

int main(int argc, char **argv) {
#ifdef _WIN32
    enable_per_monitor_dpi_awareness();
    timeBeginPeriod(1);
#endif
    setvbuf(stdout, nullptr, _IONBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
    resolve_userdata_paths(argc > 0 ? argv[0] : nullptr);

    port_settings_default(&g_settings);
    if (!port_settings_load(g_settings_path.c_str(), &g_settings)) {
        port_settings_save(g_settings_path.c_str(), &g_settings);
    }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--smoke-seconds") == 0 && i + 1 < argc) {
            g_smoke_seconds = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--test-savestate") == 0) {
            g_test_savestate = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 10;
        } else if (strcmp(argv[i], "--test-bug-report") == 0) {
            g_test_bug_report = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 6;
        } else if (strcmp(argv[i], "--test-menu-mouse") == 0) {
            g_test_menu_mouse = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 38;
        } else if (strcmp(argv[i], "--test-file-select") == 0) {
            g_test_file_select = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 32;
        } else if (strcmp(argv[i], "--test-enter-name") == 0) {
            g_test_enter_name = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 36;
        } else if (strcmp(argv[i], "--test-intro-and-typing") == 0) {
            g_test_intro_and_typing = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 22;
        } else if (strcmp(argv[i], "--test-opening-cutscene") == 0) {
            g_test_opening_cutscene = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 32;
        } else if (strcmp(argv[i], "--test-start-screen") == 0) {
            g_test_start_screen = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 25;
        } else if (strcmp(argv[i], "--test-gameplay-pause") == 0) {
            g_test_gameplay_pause = true;
            if (g_smoke_seconds <= 0) g_smoke_seconds = 75;
        } else if (strcmp(argv[i], "--win-w") == 0 && i + 1 < argc) {
            g_cli_win_w = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--win-h") == 0 && i + 1 < argc) {
            g_cli_win_h = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--shot-tag") == 0 && i + 1 < argc) {
            g_shot_tag = argv[++i];
        } else if (strcmp(argv[i], "--shot-dir") == 0 && i + 1 < argc) {
            g_shot_dir = argv[++i];
        } else if (strcmp(argv[i], "--rom") == 0 && i + 1 < argc) {
            g_cli_rom_override = argv[++i];
        }
    }

    if (!Jfg_SemanticBridge_Verify()) {
        return 1;
    }

    const char *rom_path = g_cli_rom_override.empty() ? g_settings.rom_path : g_cli_rom_override.c_str();
    std::vector<uint8_t> rom_bytes;
    uint64_t rom_hash = 0;
    bool rom_loaded = (rom_path && rom_path[0]) && load_and_byteswap_rom_readonly(rom_path, rom_bytes, rom_hash);
    if (!rom_loaded && g_cli_rom_override.empty()) {
        namespace fs = std::filesystem;
        std::vector<fs::path> candidates;
        const fs::path exe_dir = resolve_exe_dir_path(argc > 0 ? argv[0] : nullptr);
        fs::path port_root = fs::path(reinterpret_cast<const char8_t *>(g_userdata_dir.c_str())).parent_path();
        if (exe_dir.filename() == "out" || exe_dir.filename() == "OUT") {
            port_root = exe_dir.parent_path();
        }
        append_drop_rom_here_candidates(exe_dir, port_root, candidates);
        const char *default_rom = port_default_rom_path();
        if (default_rom && default_rom[0] && (!rom_path || strcmp(default_rom, rom_path) != 0)) {
            candidates.emplace_back(reinterpret_cast<const char8_t *>(default_rom));
        }
        const fs::path rel_n64_dir = port_root / ".." / ".." / "roms" / "n64";
        static const char *const kRomNames[] = {
            "Jet Force Gemini (U) [!].v64",
            "Jet Force Gemini (U) [!].z64",
            "Jet Force Gemini (U) [!].n64",
        };
        for (const char *name : kRomNames) {
            candidates.push_back(rel_n64_dir / name);
        }
        for (const fs::path &raw_cand : candidates) {
            std::error_code ec;
            fs::path norm = fs::weakly_canonical(raw_cand, ec);
            if (ec || norm.empty()) {
                norm = raw_cand.lexically_normal();
            }
            ec.clear();
            if (!fs::exists(norm, ec) || ec) {
                continue;
            }
            const auto u8 = norm.u8string();
            const std::string cand_str(reinterpret_cast<const char *>(u8.data()), u8.size());
            if (rom_path && cand_str == rom_path) {
                continue;
            }
            if (load_and_byteswap_rom_readonly(cand_str.c_str(), rom_bytes, rom_hash)) {
                snprintf(g_settings.rom_path, sizeof(g_settings.rom_path), "%s", cand_str.c_str());
                port_settings_save(g_settings_path.c_str(), &g_settings);
                fprintf(stderr, "[ROM] Auto-discovered ROM and updated settings.json: %s\n", g_settings.rom_path);
                rom_loaded = true;
                break;
            }
        }
    }
    if (!rom_loaded) {
        fprintf(stderr,
                "[FATAL] Failed to open read-only N64 ROM (%s). Drop your retail N64 ROM (.z64/.v64/.n64) into 'drop rom here', pass --rom <path>, or launch via Golem.\n",
                (rom_path && rom_path[0]) ? rom_path : "<none>");
        return 2;
    }
    recomp::set_rom_contents(std::move(rom_bytes));

    JfgRenderer_SetVideoSettings(&g_settings.video);
    JfgShims_SetTargetFps(g_settings.video.fps_cap);
    JfgShims_SetWidescreen(g_settings.video.widescreen);
    JfgRenderer_SetDataDir(g_rt64_dir.c_str());
    sync_ultramodern_gfx_config();
    JfgAudio_SetControls(g_settings.audio.master_volume, g_settings.audio.mute);
    JfgInputBridge_SetConfig(&g_settings.controls);
            JfgModernCamera_SetConfig(&g_settings.controls);
    JfgModernCamera_SetFirstPerson(g_settings.video.first_person);
    JfgSaveState_Init(g_savestate_dir.c_str());
    JfgBugReport_Init(g_reports_dir.c_str(), g_settings_path.c_str());

    recomp::register_config_path(std::filesystem::path(reinterpret_cast<const char8_t *>(g_memcard_dir.c_str())));
    jfg_overlays_register();

    recomp::GameEntry entry{};
    entry.rom_hash = rom_hash;
    entry.internal_name = "JET FORCE GEMINI";
    entry.display_name = "Jet Force Gemini (U) [!]";
    entry.game_id = u8"jfg";
    entry.save_type = recomp::SaveType::Flashram;
    entry.is_enabled = true;
    entry.entrypoint_address = static_cast<gpr>(static_cast<int32_t>(0x80000400u));
    entry.entrypoint = recomp_entrypoint;
    entry.thread_create_callback = jfg_enable_mips3_float_mode;
    entry.on_init_callback = jfg_on_game_init;
    recomp::register_game(entry);

    recomp::Configuration cfg{};
    cfg.argc = argc;
    cfg.argv = argv;
    cfg.project_version = recomp::Version{ 1, 0, 0, "" };
    cfg.rsp_callbacks.get_rsp_microcode = jfg_get_rsp_microcode;
    cfg.renderer_callbacks = jfg_get_renderer_callbacks();
    cfg.audio_callbacks = jfg_get_audio_callbacks();
    cfg.input_callbacks = jfg_get_input_callbacks();
    cfg.gfx_callbacks.create_gfx = jfg_create_gfx;
    cfg.gfx_callbacks.create_window = jfg_create_window;
    cfg.gfx_callbacks.update_gfx = jfg_update_gfx;
    cfg.events_callbacks.vi_callback = jfg_vi_callback;
    cfg.events_callbacks.gfx_init_callback = jfg_gfx_init_callback;
    cfg.error_handling_callbacks.message_box = jfg_error_message_box;
    cfg.threads_callbacks.get_game_thread_name = jfg_get_game_thread_name;
    cfg.message_queue_control.requeue_timer = true;
    cfg.message_queue_control.requeue_sp = true;
    cfg.message_queue_control.requeue_si = false; /* JFG holds 1 SI mesg; requeueing surplus SI starves VI retraces */
    cfg.message_queue_control.requeue_dp = true;

    fprintf(stderr, "[Port] Starting Jet Force Gemini PC Port (Graphics=%s, Profile=%s)\n",
            g_settings.video.graphics_api, g_settings.controls.profile_name);

    recomp::start(cfg);

    JfgOverlay_Shutdown();
    JfgCursor_Shutdown();
    JfgControls_Shutdown();
    JfgAudio_Shutdown();
    if (g_window) {
        SDL_DestroyWindow(g_window);
        g_window = nullptr;
    }
    SDL_Quit();
#ifdef _WIN32
    timeEndPeriod(1);
#endif

    if (g_reset_requested.load() && g_smoke_seconds <= 0) {
#ifdef _WIN32
        wchar_t exe_path[MAX_PATH] = {};
        if (GetModuleFileNameW(nullptr, exe_path, MAX_PATH) > 0) {
            STARTUPINFOW si{};
            PROCESS_INFORMATION pi{};
            si.cb = sizeof(si);
            std::wstring cmd_copy = GetCommandLineW();
            if (CreateProcessW(exe_path, cmd_copy.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
                WaitForSingleObject(pi.hProcess, INFINITE);
                DWORD exit_code = 0;
                GetExitCodeProcess(pi.hProcess, &exit_code);
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                return static_cast<int>(exit_code);
            }
        }
#else
        execvp(argv[0], argv);
#endif
    }

    if (g_smoke_seconds > 0) {
        const bool ok_frames = JfgRenderer_GetFrameCount() > 0;
        const bool ok_dls = JfgRenderer_GetDlCount() > 0;
        const bool ok_audio = JfgAudio_GetCallCount() > 0;
        const bool ok_ss = !g_test_savestate || (g_ss_saved && g_ss_loaded);
        const bool ok_bug = !g_test_bug_report || g_bug_saved;
        const bool ok_mm = !g_test_menu_mouse || g_menu_mouse_ok;
        const bool ok_it = !g_test_intro_and_typing || g_intro_typing_ok;
        const bool ok_oc = !g_test_opening_cutscene || g_opening_cutscene_ok;
        const bool ok_ss_scr = !g_test_start_screen || g_start_screen_ok;
        const bool ok_gp = !g_test_gameplay_pause || g_gameplay_pause_ok;
        if (g_test_menu_mouse) {
            fprintf(stderr, "[SmokeMenuMouse] %s\n", g_menu_mouse_ok ? "PASS" : "FAIL");
        }
        if (g_test_intro_and_typing) {
            fprintf(stderr, "[SmokeIntroTyping] %s\n", g_intro_typing_ok ? "PASS" : "FAIL");
        }
        if (g_test_opening_cutscene) {
            fprintf(stderr, "[SmokeOpeningCutscene] %s\n", g_opening_cutscene_ok ? "PASS" : "FAIL");
        }
        if (g_test_start_screen) {
            fprintf(stderr, "[SmokeStartScreen] %s\n", g_start_screen_ok ? "PASS" : "FAIL");
        }
        if (g_test_gameplay_pause) {
            fprintf(stderr, "[SmokeGameplayPause] %s\n", g_gameplay_pause_ok ? "PASS" : "FAIL");
        }
        if (!ok_frames || !ok_dls || !ok_audio || !ok_ss || !ok_bug || !ok_mm || !ok_it || !ok_oc || !ok_ss_scr || !ok_gp) {
            fprintf(stderr,
                    "[Smoke] FAILED checks: frames=%llu dls=%llu audio=%llu ss=%d/%d bug=%d mm=%d it=%d oc=%d\n",
                    static_cast<unsigned long long>(JfgRenderer_GetFrameCount()),
                    static_cast<unsigned long long>(JfgRenderer_GetDlCount()),
                    static_cast<unsigned long long>(JfgAudio_GetCallCount()),
                    g_ss_saved ? 1 : 0, g_ss_loaded ? 1 : 0, g_bug_saved ? 1 : 0,
                    g_menu_mouse_ok ? 1 : 0, g_intro_typing_ok ? 1 : 0, g_opening_cutscene_ok ? 1 : 0);
            return 3;
        }
        fprintf(stderr, "[Smoke] ALL CHECKS PASSED\n");
    }
    return 0;
}
