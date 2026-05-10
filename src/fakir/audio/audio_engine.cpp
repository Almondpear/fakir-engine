#include "fakir/audio/audio_engine.hpp"
#include "fakir/audio/audio_backend_miniaudio.hpp"   // Backend-Init
#include <algorithm>

namespace fakir::audio {

AudioEngine engine;

bool AudioEngine::init() {
    return backend_init();   // <- Backend starten
}

void AudioEngine::update(float dt) {
    auto& a = state;

    const float attack  = 0.05f;
    const float release = 0.90f;

    if (a.level_raw > a.level_smooth)
        a.level_smooth = a.level_smooth * (1.0f - attack) + a.level_raw * attack;
    else
        a.level_smooth = a.level_smooth * release + a.level_raw * (1.0f - release);

    const float holdTime = 0.20f;
    const float decay    = 0.92f;

    if (a.peak_raw > a.peak_hold) {
        a.peak_hold = a.peak_raw;
        a.peak_hold_timer = holdTime;
    } else {
        a.peak_hold_timer -= dt;
        if (a.peak_hold_timer <= 0.0f) {
            a.peak_hold *= decay;
        }
    }
}

void AudioEngine::shutdown() {
    backend_shutdown();
}

}
