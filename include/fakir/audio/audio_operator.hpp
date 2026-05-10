#pragma once
#include "audio_frame.hpp"
#include "audio_state.hpp"

namespace fakir::audio {
class AudioOperator {
public:
    virtual ~AudioOperator() = default;

    virtual void process(const AudioFrame& in, AudioState& out) = 0;
};
};
