#include "energy_operator.hpp"

void EnergyOperator::process(const AudioFrame& in, AudioState& out) {
    out.energy = in.energy;
}
