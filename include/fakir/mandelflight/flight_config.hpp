#pragma once

namespace fakir::mandelflight {

struct FlightConfig
{
    double baseIter = 200.0;
    double slopeIter = 600.0;
    double refScale = 3.5;

    double r_deepestE = 1e-6; // Referenzpunkt für r_cam() der Kamera
    double k = 2.0;              // Zoomfaktor
    double overscan = 1;

    double deeperStart = 0.1;
    double deeperPromote = 0.0;
    double flatterStart = 0.9;
    double flatterPromote = 1.0;
};

} // namespace fakir::mandelflight
