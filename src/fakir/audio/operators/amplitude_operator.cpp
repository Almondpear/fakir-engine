#include "fakir/audio/operators/amplitude_operator.hpp"

namespace fakir::audio::operators {
void AmplitudeOperator::process(const AudioFrame& in, AudioState& out) {
    out.amplitude = in.amplitude;
};
};
