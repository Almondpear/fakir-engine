#pragma once

namespace fakir::mandelflight {

struct FlightConfig
{
    double baseIter = 200.0;
    double slopeIter = 600.0;
    double refScale = 3.5;

    double r_deepestE = 1e-6; // Referenzpunkt für r_cam() der Kamera
    double k = 2.0;              // Zoomfaktor
    double overscan = 2.0;

    double deeperStart = 0.3;
    double deeperPromote = 0.1;
    double flatterStart = 0.7;
    double flatterPromote = 0.9;
};

} // namespace fakir::mandelflight
