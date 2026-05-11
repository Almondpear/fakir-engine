
#include "fakir/mandelflight/flight_engine.hpp"
#include "fakir/mandelflight/flight_math.hpp"
#include <iostream>
#include <cmath>
#include <omp.h>

using namespace std;

namespace fakir::mandelflight
{

    void FlightEngine::init(const FlightConfig &cfg, const FlightCamera &cam)
    {
        m_cfg = cfg;
        m_state.current.valid = false;
        m_state.deeper.valid = false;
        m_state.flatter.valid = false;

        cout << "FlightEngine initialized with baseIter=" << m_cfg.baseIter
             << ", slopeIter=" << m_cfg.slopeIter
             << ", refScale=" << m_cfg.refScale
             << ", r_deepestE=" << m_cfg.r_deepestE
             << ", k=" << m_cfg.k
             << ", overscan=" << m_cfg.overscan
             << endl;

        update(cam);
    }

    void FlightEngine::update(const FlightCamera &cam)
    {
        cout << "===> engine.update(cam):" << endl;
        FlightLayer &cur = m_state.current;
        FlightLayer &deep = m_state.deeper;
        FlightLayer &flat = m_state.flatter;

        // r_engine = relative Position Kamera ↔ currentLayer

        double r_deepestE = m_cfg.r_deepestE;
        double r_cam = cam.r_cam();
        double logRel = logk(r_cam / r_deepestE, m_cfg.k);
        int level = int(std::ceil(logRel));

        if (r_cam < r_deepestE)
        {
            cerr << "Warning: Camera is inside the deepest layer! r_cam = " << r_cam
                 << ", r_deepestE = " << r_deepestE << endl;
        }

        if (!cur.valid)
        {
            // Erster Frame: aktuellen Layer berechnen

            cout << "   -> start current: level=" << level << endl;
            cur = computeLayer(level, cam.centerX, cam.centerY, cam.pixelWidth, cam.pixelHeight);
        }

        if (cam.pixelWidth != m_state.oldCamPixelWidth || cam.pixelHeight != m_state.oldCamPixelHeight)
        {
            cout << "   -> resize current: " << cam.pixelWidth << "x" << cam.pixelHeight << endl;
            cur = computeLayer(level, cam.centerX, cam.centerY, cam.pixelWidth, cam.pixelHeight);
        }

        double r_engine = cam.scale / cur.scale; // wie weit ist die Kamera relativ zum aktuellen Layer
        double d = logk(r_engine, m_cfg.k);      // logarithmische Distanz der Kamera zum aktuellen Layer (negativ = tiefer, positiv = flacher)

        cout << "cur.level" << cur.level
             << "  cur.scale=" << cur.scale
             << "  cam.scale=" << cam.scale
             << "  r_engine=" << r_engine
             << "  d=" << d
             << endl;

        // -----------------------------
        // 1. Start deeper
        // -----------------------------
        if (d < m_cfg.deeperStart && !deep.valid)
        {
            cout << "   -> start deeper: scale=" << deep.scale << endl;
            deep = computeLayer(level - 1, cam.centerX, cam.centerY, cam.pixelWidth, cam.pixelHeight);
        }

        // -----------------------------
        // 2. Start flatter
        // -----------------------------
        if (d > m_cfg.flatterStart && !flat.valid)
        {
            cout << "   -> start flatter: scale=" << flat.scale << endl;
            flat = computeLayer(level + 1, cam.centerX, cam.centerY, cam.pixelWidth, cam.pixelHeight);
        }

        // -----------------------------
        // 3. Promote deeper
        // -----------------------------
        if (d <= -1 && deep.valid)
        {
            cout << "   -> PROMOTE DEEPER" << endl;
            cur = deep;
            deep.valid = false;
        }

        // -----------------------------
        // 4. Promote flatter
        // -----------------------------
        if (d >= 1 && flat.valid)
        {
            cout << "   -> PROMOTE FLATTER" << endl;
            cur = flat;
            flat.valid = false;
        }
    }

    FlightLayer FlightEngine::computeLayer(int level, double cx, double cy,
                                           int w, int h)
    {
        m_state.oldCamPixelWidth = w;
        m_state.oldCamPixelHeight = h;
        
        double scale = m_cfg.r_deepestE * pow(m_cfg.k, level);

        int maxIter = maxIterForScale(scale);

        cout << "   -> computeLayer{ level=" << level
             << ", cx=" << cx
             << ", cy=" << cy
             << ", scale=" << scale
             << ", maxIter=" << maxIter
             << " }" << endl;

        FlightLayer L;
        L.level = level;
        L.centerX = cx;
        L.centerY = cy;
        L.scale = scale;
        L.pixelWidth = w * m_cfg.overscan;
        L.pixelHeight = h * m_cfg.overscan;
        L.valid = true;
        L.maxIter = maxIter;

        // Weltkoordinaten
        double halfW = 0.5 * scale * m_cfg.overscan;
        double halfH = halfW * double(h) / w;

        double x0 = cx - halfW;
        double y0 = cy - halfH;

        double dx = 2 * halfW / L.pixelWidth;
        double dy = 2 * halfH / L.pixelHeight;

        L.iterBuffer.resize(L.pixelWidth * L.pixelHeight);

// ------------------------------------------------------------
// OpenMP Mandelbrot
// ------------------------------------------------------------
#pragma omp parallel for schedule(dynamic, 16)
        for (int py = 0; py < L.pixelHeight; ++py)
        {
            double y = y0 + py * dy;
            for (int px = 0; px < L.pixelWidth; ++px)
            {
                double x = x0 + px * dx;

                double zx = 0.0;
                double zy = 0.0;

                int iter = 0;
                while (zx * zx + zy * zy <= 4.0 && iter < maxIter)
                {
                    double zx2 = zx * zx - zy * zy + x;
                    double zy2 = 2.0 * zx * zy + y;
                    zx = zx2;
                    zy = zy2;
                    iter++;
                }
                L.iterBuffer[py * L.pixelWidth + px] = iter; // für Testzwecke: nur Werte über 50 anzeigen
                // 255.0*rand() / double(RAND_MAX); // Testweise: Zufallswerte
            }
        }

        return L;
    }

    int FlightEngine::maxIterForScale(double scale) const
    {
        // depth = baseIter + slopeIter * log_k(refScale / scale)
        double depth = m_cfg.baseIter + m_cfg.slopeIter * logk(m_cfg.refScale / scale, m_cfg.k);

        if (depth < 10.0)
            depth = 10.0;
        if (depth > 20000.0)
            depth = 20000.0;

        return int(depth);
    }
} // namespace fakir::mandelflight