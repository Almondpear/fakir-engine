#include "beat_operator.hpp"

void BeatOperator::process(const AudioFrame& in, AudioState& out) {
    out.beat = in.beat ? 1.f : 0.f;
}
