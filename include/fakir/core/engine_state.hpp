#pragma once
#include <cstdint>

namespace fakir::core {

struct TimeState {
    float dt = 0.0f;     // Delta-Time pro Frame
    float time = 0.0f;   // Gesamtlaufzeit
};

struct RenderState {
    int width = 320;
    int height = 200;
    float zoom = 1.0f;
};

struct EngineState {
    TimeState time;
    RenderState render;
};

} // namespace fakir::core
