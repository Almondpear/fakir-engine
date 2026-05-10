#include "bass_operator.hpp"

void BassOperator::process(const AudioFrame& in, AudioState& out) {
    out.bass = in.bass;
}
