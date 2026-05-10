#include <fakir/core/engine.hpp>
#include <fakir/core/engine_state.hpp>

#include <iostream>
#include <chrono>
#include <thread>

namespace fakir::core {

void Engine::init() {
    std::cout << "[Engine] init()\n";

    // Framebuffer initialisieren
    framebuffer.resize(state.render.width * state.render.height);
}

void Engine::shutdown() {
    std::cout << "[Engine] shutdown()\n";
}

void Engine::update(float dt) {
    // Zeit aktualisieren
    state.time.dt = dt;
    state.time.time += dt;

    // Beispiel: Zoom animieren
    state.render.zoom += dt * 0.1f;
}

void Engine::render() {
    int w = state.render.width;
    int h = state.render.height;
    float zoom = state.render.zoom;

    // Dummy-Render: Farbverlauf abhängig von Zoom und Zeit
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            uint8_t r = (x + int(zoom * 10)) % 255;
            uint8_t g = (y + int(zoom * 20)) % 255;
            uint8_t b = (x + y + int(state.time.time * 50)) % 255;

            framebuffer[y * w + x] =
                (r << 16) | (g << 8) | b;
        }
    }
}

void Engine::run() {
    using clock = std::chrono::high_resolution_clock;

    auto last = clock::now();

    while (true) {
        auto now = clock::now();
        std::chrono::duration<float> delta = now - last;
        last = now;

        float dt = delta.count();

        update(dt);
        render();

        // CPU entlasten
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

} // namespace fakir::core
