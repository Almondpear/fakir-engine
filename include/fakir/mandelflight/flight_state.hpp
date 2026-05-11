#pragma once
#include "flight_layer.hpp"

namespace fakir::mandelflight {

struct FlightState
{
    FlightLayer current;
    FlightLayer deeper;
    FlightLayer flatter;
    int oldCamPixelWidth = 0;
    int oldCamPixelHeight = 0;
};

} // namespace fakir::mandelflight
