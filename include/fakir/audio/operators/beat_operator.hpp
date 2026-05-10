#pragma once
#include "../audio_operator.hpp"

class BeatOperator : public AudioOperator {
public:
    void process(const AudioFrame& in, AudioState& out) override;
};
