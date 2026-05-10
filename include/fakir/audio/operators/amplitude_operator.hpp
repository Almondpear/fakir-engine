#pragma once
#include "../audio_operator.hpp"
namespace fakir::audio::operators {
class AmplitudeOperator : public AudioOperator {
public:
    void process(const AudioFrame& in, AudioState& out) override;
};
};