#include <iostream>
#include <fakir/core/engine.hpp>
#include <fakir/core/engine_state.hpp>

int main() {
    std::cout << "Fakir TestApp startet...\n";

    fakir::core::Engine engine;
    engine.init();

    // Simulierter Mini-Loop (3 Frames), damit du EngineState siehst
    for (int i = 0; i < 3; ++i) {
        float dt = 0.016f; // 60 FPS
        engine.update(dt);
        engine.render();

        std::cout << "Frame " << i
                  << " | dt=" << dt
                  << " | time=" << engine.getState().time.time
                  << " | zoom=" << engine.getState().render.zoom
                  << "\n";
    }

    engine.shutdown();
    return 0;
}
