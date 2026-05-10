#pragma once
#include <vector>
#include <memory>
#include "fakir/audio/audio_operator.hpp"
#include "fakir/audio/audio_operator_graph.hpp"

namespace fakir::audio {
class AudioOperatorGraph {
public:
    void add(std::unique_ptr<AudioOperator> op);
    void process(const AudioFrame& frame, AudioState& state);

private:
    std::vector<std::unique_ptr<AudioOperator>> ops;
};
};