#include "fakir/audio/audio_operator_graph.hpp"

namespace fakir::audio {
void AudioOperatorGraph::add(std::unique_ptr<AudioOperator> op) {
    ops.push_back(std::move(op));
}

void AudioOperatorGraph::process(const AudioFrame& frame, AudioState& state) {
    for (auto& op : ops) {
        op->process(frame, state);
    }
};
};
