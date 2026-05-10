#include "fakir/utils/utils.hpp"
#include <chrono>
#include <iostream>
#include <functional>

namespace fakir {
namespace util {

double measure(const std::string& label, const std::function<void()>& func)
{
    using namespace std::chrono;

    auto t0 = high_resolution_clock::now();
    func();   // <-- deine Funktion wird hier ausgeführt
    auto t1 = high_resolution_clock::now();

    auto us = duration_cast<microseconds>(t1 - t0).count();
    double ms = us / 1000.0;

    std::cout << label << " took " << ms << " ms (" 
              << us << " µs)" << std::endl;

    return ms;
}

} // namespace util
} // namespace fakir
