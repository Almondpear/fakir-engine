#include "mid_operator.hpp"

void MidOperator::process(const AudioFrame& in, AudioState& out) {
    out.mid = in.mid;
}
