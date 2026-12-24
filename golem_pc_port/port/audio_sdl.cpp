#include "port/settings.h"

#include <SDL.h>
#include <ultramodern/ultramodern.hpp>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <vector>

namespace {
SDL_AudioDeviceID g_audio_dev = 0;
uint32_t g_sample_rate = 32000;
std::atomic<uint64_t> g_audio_calls{0};
std::atomic<uint64_t> g_audio_frames_queued{0};
std::atomic<int> g_master_volume{80};
std::atomic<bool> g_muted{false};
std::atomic<bool> g_audio_paused{false};

constexpr size_t kRingMaxFrames = 48000u * 22u; /* >20 seconds @ 48kHz stereo */
std::mutex g_audio_mutex;
std::vector<int16_t> g_ring_pcm(kRingMaxFrames * 2u, 0);
std::vector<int16_t> g_scratch_pcm;
std::vector<int16_t> g_scratch_out;
size_t g_ring_write_frame = 0;
size_t g_ring_filled_frames = 0;

void open_audio_device_locked(uint32_t freq) {
    if (freq < 8000 || freq > 96000) {
        freq = 32000;
    }
    if (g_audio_dev != 0 && g_sample_rate == freq) {
        return;
    }
    if (g_audio_dev != 0) {
        SDL_ClearQueuedAudio(g_audio_dev);
        SDL_CloseAudioDevice(g_audio_dev);
        g_audio_dev = 0;
    }

    SDL_AudioSpec desired{};
    SDL_AudioSpec obtained{};
    desired.freq = static_cast<int>(freq);
    desired.format = AUDIO_S16SYS;
    desired.channels = 2;
    desired.samples = 256;
    desired.callback = nullptr;

    g_audio_dev = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, 0);
    if (g_audio_dev != 0) {
        g_sample_rate = static_cast<uint32_t>(obtained.freq);
        SDL_PauseAudioDevice(g_audio_dev, g_audio_paused.load(std::memory_order_acquire) ? 1 : 0);
    } else {
        g_sample_rate = freq;
    }
}
} // namespace

void JfgAudio_SetPaused(bool paused) {
    std::lock_guard<std::mutex> lock(g_audio_mutex);
    g_audio_paused.store(paused, std::memory_order_release);
    if (g_audio_dev != 0) {
        SDL_PauseAudioDevice(g_audio_dev, paused ? 1 : 0);
    }
}

void JfgAudio_SetControls(int master_volume, bool mute) {
    if (master_volume < 0) master_volume = 0;
    if (master_volume > 100) master_volume = 100;
    g_master_volume.store(master_volume);
    g_muted.store(mute);
}

uint32_t JfgAudio_GetSampleRate(void) {
    std::lock_guard<std::mutex> lock(g_audio_mutex);
    return g_sample_rate;
}

uint64_t JfgAudio_GetCallCount(void) {
    return g_audio_calls.load();
}

uint64_t JfgAudio_GetTotalFramesQueued(void) {
    return g_audio_frames_queued.load();
}

extern "C" size_t JfgAudio_CopyRecentPcm(int16_t *out_interleaved,
                                        size_t max_frames,
                                        uint32_t *out_sample_rate,
                                        uint32_t *out_channels) {
    std::lock_guard<std::mutex> lock(g_audio_mutex);
    if (out_sample_rate) *out_sample_rate = g_sample_rate;
    if (out_channels) *out_channels = 2;
    if (!out_interleaved || max_frames == 0) return 0;

    const size_t avail = std::min(g_ring_filled_frames, max_frames);
    if (avail == 0) return 0;

    const size_t start_frame = (g_ring_write_frame + kRingMaxFrames - avail) % kRingMaxFrames;
    const size_t first_chunk = std::min(avail, kRingMaxFrames - start_frame);
    memcpy(out_interleaved, g_ring_pcm.data() + start_frame * 2u, first_chunk * 2u * sizeof(int16_t));
    if (avail > first_chunk) {
        const size_t rem = avail - first_chunk;
        memcpy(out_interleaved + first_chunk * 2u, g_ring_pcm.data(), rem * 2u * sizeof(int16_t));
    }
    return avail;
}

static void jfg_audio_set_frequency(uint32_t freq) {
    std::lock_guard<std::mutex> lock(g_audio_mutex);
    open_audio_device_locked(freq);
}

static void jfg_audio_queue_samples(int16_t *samples, size_t num_samples) {
    g_audio_calls.fetch_add(1);
    const size_t usable_count = num_samples & ~size_t(1);
    if (!samples || usable_count == 0) return;

    std::lock_guard<std::mutex> lock(g_audio_mutex);
    if (g_audio_dev == 0) {
        open_audio_device_locked(g_sample_rate);
    }

    const size_t frames = usable_count / 2u;
    g_scratch_pcm.resize(usable_count);
    for (size_t i = 0; i < usable_count; i++) {
        /* N64Recomp RDRAM stores 32-bit words host-little-endian: s16 lane index is i ^ 1 */
        g_scratch_pcm[i] = samples[i ^ 1];
    }

    size_t out_frames = frames;
    const uint32_t speed = std::max<uint32_t>(1u, ultramodern::get_speed_multiplier());
    if (speed > 1u && frames >= speed) {
        out_frames = frames / speed;
        for (size_t of = 0; of < out_frames; ++of) {
            int32_t sum_l = 0;
            int32_t sum_r = 0;
            const size_t base = of * speed;
            for (uint32_t k = 0; k < speed; ++k) {
                sum_l += g_scratch_pcm[(base + k) * 2u + 0u];
                sum_r += g_scratch_pcm[(base + k) * 2u + 1u];
            }
            g_scratch_pcm[of * 2u + 0u] = static_cast<int16_t>(sum_l / static_cast<int32_t>(speed));
            g_scratch_pcm[of * 2u + 1u] = static_cast<int16_t>(sum_r / static_cast<int32_t>(speed));
        }
    }
    const size_t out_samples = out_frames * 2u;

    /* Record stereo PCM into 20s ring buffer for F12 bug reports */
    if (out_frames > 0) {
        size_t pos = 0;
        while (pos < out_frames) {
            const size_t chunk = std::min(out_frames - pos, kRingMaxFrames - g_ring_write_frame);
            memcpy(g_ring_pcm.data() + g_ring_write_frame * 2u,
                   g_scratch_pcm.data() + pos * 2u,
                   chunk * 2u * sizeof(int16_t));
            g_ring_write_frame = (g_ring_write_frame + chunk) % kRingMaxFrames;
            g_ring_filled_frames = std::min(kRingMaxFrames, g_ring_filled_frames + chunk);
            pos += chunk;
        }
        g_audio_frames_queued.fetch_add(out_frames);
    }

    if (g_audio_dev == 0) return;

    /* Skip excess bursts on stalls instead of wiping live queued audio */
    const uint32_t max_queued_bytes = g_sample_rate * 2u * sizeof(int16_t) / 4u;
    if (SDL_GetQueuedAudioSize(g_audio_dev) > max_queued_bytes) {
        return;
    }

    const int vol = g_muted.load() ? 0 : g_master_volume.load();
    if (vol >= 99) {
        SDL_QueueAudio(g_audio_dev, g_scratch_pcm.data(), static_cast<uint32_t>(out_samples * sizeof(int16_t)));
    } else if (vol <= 0) {
        g_scratch_out.assign(out_samples, 0);
        SDL_QueueAudio(g_audio_dev, g_scratch_out.data(), static_cast<uint32_t>(out_samples * sizeof(int16_t)));
    } else {
        g_scratch_out.resize(out_samples);
        const float gain = static_cast<float>(vol) / 100.0f;
        for (size_t i = 0; i < out_samples; i++) {
            float v = static_cast<float>(g_scratch_pcm[i]) * gain;
            if (v > 32767.0f) v = 32767.0f;
            if (v < -32768.0f) v = -32768.0f;
            g_scratch_out[i] = static_cast<int16_t>(v);
        }
        SDL_QueueAudio(g_audio_dev, g_scratch_out.data(), static_cast<uint32_t>(out_samples * sizeof(int16_t)));
    }
}

static size_t jfg_audio_get_frames_remaining(void) {
    std::lock_guard<std::mutex> lock(g_audio_mutex);
    if (g_audio_dev == 0) return 0;
    const size_t queued_frames = static_cast<size_t>(SDL_GetQueuedAudioSize(g_audio_dev)) / (2u * sizeof(int16_t));
    const size_t cushion_frames = std::max<size_t>(256u, (static_cast<size_t>(g_sample_rate) * 2u) / 60u);
    return (queued_frames > cushion_frames) ? (queued_frames - cushion_frames) : 0u;
}

ultramodern::audio_callbacks_t jfg_get_audio_callbacks(void) {
    ultramodern::audio_callbacks_t cb{};
    cb.queue_samples = jfg_audio_queue_samples;
    cb.get_frames_remaining = jfg_audio_get_frames_remaining;
    cb.set_frequency = jfg_audio_set_frequency;
    return cb;
}

void JfgAudio_Shutdown(void) {
    std::lock_guard<std::mutex> lock(g_audio_mutex);
    if (g_audio_dev != 0) {
        SDL_ClearQueuedAudio(g_audio_dev);
        SDL_CloseAudioDevice(g_audio_dev);
        g_audio_dev = 0;
    }
}
