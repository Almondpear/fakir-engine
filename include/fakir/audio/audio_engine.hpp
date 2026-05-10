#pragma once
#include "fakir/audio/audio_state.hpp"

namespace fakir::audio {

class AudioEngine {
public:
    bool init();
    void update(float dt);
    void shutdown();

    const AudioState& getState() const { return state; }
    AudioState& getState() { return state; }

private:
    AudioState state;
};

extern AudioEngine engine;

}
