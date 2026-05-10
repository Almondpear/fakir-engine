#pragma once
#include "engine_state.hpp"
#include <vector>
#include <cstdint>

namespace fakir::core {

class Engine {
public:
    void init();
    void shutdown();
    void update(float dt);
    void render();
    void run();

    // Zugriff für TestApp, Desktop-App, WASM
    const EngineState& getState() const { return state; }
    const std::vector<uint32_t>& getFrameBuffer() const { return framebuffer; }

private:
    EngineState state;
    std::vector<uint32_t> framebuffer;
};

} // namespace fakir::core
