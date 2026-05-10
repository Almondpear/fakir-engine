#pragma once
#include <GLFW/glfw3.h>
#include "flight_config.hpp"

namespace fakir::mandelflight {

struct FlightCamera {
    double centerX;
    double centerY;
    double scale;
    int pixelWidth;
    int pixelHeight;

    double moveSpeed = 1.0;
    double zoomSpeed = 1.1;

    bool handleInput(GLFWwindow* win, double dt);
    double r_cam() const { return scale; }
};


} // namespace fakir::mandelflight
