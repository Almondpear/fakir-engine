#pragma once
#include <vector>
#include <cstdint>

namespace fakir::mandelflight {

struct FlightLayer
{
    int level = 0;          // Layer-Index (0 = tiefster Layer)
    double scale = 1.0;     // Welt-Scale dieses Layers
    double centerX = 0.0;   // Welt-Zentrum
    double centerY = 0.0;

    int pixelWidth = 0;     // Pixel-Auflösung
    int pixelHeight = 0;

    bool valid = false;     // Ist der Layer berechnet?

    int maxIter = 0;         // Maximale Iterations
    std::vector<int> iterBuffer; // RGBA oder Iterationswerte
};

} // namespace fakir::mandelflight
