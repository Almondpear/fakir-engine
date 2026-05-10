#pragma once
#include <vector>

namespace fakir::audio {
struct AudioFrame {
    float amplitude;              // 0..1
    float bass;                   // 0..1
    float mid;                    // 0..1
    float high;                   // 0..1
    float energy;                 // 0..1
    bool  beat;                   // true wenn Beat erkannt

    std::vector<float> fft;       // optional
};
};