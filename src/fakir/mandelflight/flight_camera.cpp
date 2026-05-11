#include "fakir/mandelflight/flight_camera.hpp"
#include <GLFW/glfw3.h>
#include <iostream>

using namespace std;

namespace fakir::mandelflight
{

    bool FlightCamera::handleInput(GLFWwindow *win, double dt)
    {
        double old_centerX = centerX;
        double old_centerY = centerY;
        double old_scale = scale;

        double pan = moveSpeed * scale * dt;

        // -------------------------
        // Keyboard movement
        // -------------------------
        if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
            centerY -= pan;
        if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
            centerY += pan;
        if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS)
            centerX += pan;
        if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
            centerX -= pan;

        // -------------------------
        // Mouse drag (right button)
        // -------------------------
        static double lastX = 0, lastY = 0;
        double x, y;
        glfwGetCursorPos(win, &x, &y);

        if (glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
        {

            double dx = (x - lastX)/double(pixelWidth);
            double dy = (y - lastY)/double(pixelHeight);

            centerX -= dx * scale;
            centerY -= dy * scale;
        }

        lastX = x;
        lastY = y;

        // -------------------------
        // Scroll zoom
        // -------------------------
        extern double g_scroll;
        if (g_scroll != 0.0)
        {
            double factor = (g_scroll > 0) ? (1.0 / zoomSpeed) : zoomSpeed;
            scale *= factor;
            g_scroll = 0.0;
        }

        
        
    
        bool cameraUpdated = old_centerX != centerX || old_centerY != centerY || old_scale != scale;
        if (cameraUpdated) 
            cout << "===> cam.handleInput: cx=" << centerX << ", cy=" << centerY << ", scale=" << scale << endl;
        return cameraUpdated;
    }

} // namespace fakir::mandelflight
