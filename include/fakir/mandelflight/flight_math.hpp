#pragma once
#include <cmath>

namespace fakir::mandelflight
{

    inline double aspect(int w, int h)
    {
        return double(h) / double(w);
    }

    inline double log2(double x)
    {
        return std::log(x) / std::log(2.0);
    } // namespace fakir::mandelflight::FlightMath

    inline double logk(double x, double k)
    {
        return std::log(x) / std::log(k);
    }

    template <typename T>
    void clamp(T&& x, T minVal, T maxVal)
    {
        x = (x < minVal) ? minVal : ((x > maxVal) ? maxVal : x);
    }

} // namespace fakir::mandelflight