#pragma once
#include "flight_engine.hpp"
#include "flight_camera.hpp"
#include <vector>

namespace fakir::mandelflight {

class FlightRenderer
{
public:
    std::vector<unsigned char> render(
        const FlightState& state,
        const FlightCamera& cam,
        int outWidth,
        int outHeight
    );
};

} // namespace fakir::mandelflight