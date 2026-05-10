#pragma once
#include "flight_layer.hpp"

namespace fakir::mandelflight {

struct FlightState
{
    FlightLayer current;
    FlightLayer deeper;
    FlightLayer flatter;
};

} // namespace fakir::mandelflight
