#pragma once
#include <cstdint>

namespace fakir::audio {

struct AudioState {
    float amplitude = 0.f;
    float bass      = 0.f;
    float mid       = 0.f;
    float high      = 0.f;
    float energy    = 0.f;
    float beat      = 0.f;

    float level_raw = 0.0f;
    float peak_raw  = 0.0f;

    float level_smooth = 0.0f;
    float peak_hold = 0.0f;
    float peak_hold_timer = 0.0f;
};
}
