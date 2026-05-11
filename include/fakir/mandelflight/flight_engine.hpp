#pragma once
#include "flight_state.hpp"
#include "flight_camera.hpp"
#include "flight_config.hpp"
#include "flight_math.hpp"
#include <vector>

namespace fakir::mandelflight {

class FlightEngine
{
public:
    FlightEngine() = default;

    void init(const FlightConfig& cfg, const FlightCamera& cam);
    void update(const FlightCamera& cam);

    const FlightState& state() const { return m_state; }

private:
    FlightState m_state;
    FlightConfig m_cfg;


    int maxIterForScale(double scale) const;
    FlightLayer computeLayer(int level, double centerX, double centerY,
                              int w, int h);
};

} // namespace fakir::mandelflight
