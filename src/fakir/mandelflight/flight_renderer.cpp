#include "fakir/mandelflight/flight_renderer.hpp"
#include "fakir/mandelflight/flight_math.hpp"
#include <algorithm>
#include <iostream>

namespace fakir::mandelflight
{

    struct RGB
    {
        unsigned char r, g, b;
    };

    RGB colorize(int it, int maxIter)
    {
        if (it == maxIter)
            return {0, 0, 0}; // Mandelbrot-Menge = schwarz

        // Zyklische Farbbänder (256 Stufen, wiederholt sich)
        double t = (it % 256) / 255.0;

        // Klassische Palette: blau → cyan → gelb → rot
        unsigned char r = (unsigned char)(9 * (1 - t) * t * t * t * 255);
        unsigned char g = (unsigned char)(15 * (1 - t) * (1 - t) * t * t * 255);
        unsigned char b = (unsigned char)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);

        return {r, g, b};
    }

    std::vector<unsigned char> FlightRenderer::render(
        const FlightState &state,
        const FlightCamera &cam,
        int outWidth,
        int outHeight)
    {
        std::vector<unsigned char> out(outWidth * outHeight * 3, 0);

        const FlightLayer &L = state.current;
        if (!L.valid || L.iterBuffer.empty())
            return out;

        // Zoom-Verhältnis Kamera zu Layer
        // uvScale < 1 → Kamera ist tiefer (reinzoomen)
        // uvScale > 1 → Kamera ist weiter raus (rauszoomen)
        double layerOverscan = double(L.pixelWidth) / outWidth;
        double uvScale = (cam.scale / L.scale) / layerOverscan;

        // Kamera-Versatz relativ zum Layer-Zentrum (in UV-Einheiten)
        double camOffsetX = (cam.centerX - L.centerX) / L.scale;
        double camOffsetY = (cam.centerY - L.centerY) / L.scale;

        for (int py = 0; py < outHeight; py++)
        {
            for (int px = 0; px < outWidth; px++)
            {
                // Ausgabe-UV: 0..1
                double u = (px + 0.5) / outWidth;
                double v = (py + 0.5) / outHeight;

                // In Layer-UV umrechnen
                double lu = (u - 0.5) * uvScale + 0.5 + camOffsetX;
                double lv = (v - 0.5) * uvScale + 0.5 - camOffsetY; // Y invertiert

                // Layer-Pixelkoordinaten
                int lx = int(lu * L.pixelWidth);
                int ly = int(lv * L.pixelHeight);

                int idx = (py * outWidth + px) * 3;

                if (lx >= 0 && lx < L.pixelWidth &&
                    ly >= 0 && ly < L.pixelHeight)
                {
                    int it = L.iterBuffer[ly * L.pixelWidth + lx];
                    auto col = colorize(it, L.maxIter);
                    out[idx + 0] = col.r;
                    out[idx + 1] = col.g;
                    out[idx + 2] = col.b;
                }
                else
                {
                    // Außerhalb des Layers: gelb (Debug)
                    out[idx + 0] = 255;
                    out[idx + 1] = 255;
                    out[idx + 2] = 0;
                }
            }
        }

        return out;
    }

} // namespace fakir::mandelflight