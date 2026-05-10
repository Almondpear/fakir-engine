#pragma once
#include <string>
#include <functional>
namespace fakir
{
    namespace util
    {

        double measure(const std::string &label, const std::function<void()> &func);

        template <typename T>
        inline void clamp(T &x, T minVal, T maxVal)
        {
            x = (x < minVal) ? minVal : ((x > maxVal) ? maxVal : x);
        }
    } // namespace util
} // namespace fakir
