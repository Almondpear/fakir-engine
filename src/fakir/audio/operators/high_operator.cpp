#include "high_operator.hpp"

void HighOperator::process(const AudioFrame& in, AudioState& out) {
    out.high = in.high;
}
