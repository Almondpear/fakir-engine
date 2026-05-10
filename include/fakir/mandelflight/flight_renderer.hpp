#pragma once
#include "flight_engine.hpp"
#include "flight_camera.hpp"

namespace fakir::mandelflight {

class FlightRenderer
{
public:
    void render(const FlightEngine& engine, const FlightCamera& cam);
};

} // namespace fakir::mandelflight
