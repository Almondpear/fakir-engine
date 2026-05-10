#pragma message("BACKEND WIRD KOMPILIERT")

#define NOMINMAX
#include <algorithm>
#include "fakir/audio/audio_engine.hpp"
#include "fakir/audio/audio_backend_miniaudio.hpp"
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

namespace fakir::audio {

static ma_device device;

void audio_callback(ma_device*, void*, const void* input, ma_uint32 frameCount)
{
    const float* samples = (const float*)input;
    if (!samples) return;

    float sum = 0.0f;
    float peak = 0.0f;

    for (uint32_t i = 0; i < frameCount; i++) {
        float v = samples[i];
        sum += v * v;
        peak = std::max(peak, fabsf(v));
    }

    auto& s = engine.getState();
    s.level_raw = sqrtf(sum / frameCount);
    s.peak_raw  = peak;
}

bool backend_init()
{
    ma_device_config config = ma_device_config_init(ma_device_type_capture);
    config.capture.format = ma_format_f32;
    config.capture.channels = 1;
    config.sampleRate = 48000;
    config.dataCallback = audio_callback;

    if (ma_device_init(NULL, &config, &device) != MA_SUCCESS)
        return false;

    ma_device_start(&device);
    return true;
}

void backend_shutdown()
{
    ma_device_uninit(&device);
}

}
