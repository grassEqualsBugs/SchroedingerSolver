#pragma once

#include "raylib.h"
#include <complex>
#include <memory>
#include <vector>

class SimulationControls {
public:
    template <typename WaveFunction>
    bool Update(const std::vector<std::unique_ptr<WaveFunction>>& waveFunctions) {
        const bool start = startRequested || (IsWindowFocused() && IsKeyPressed(KEY_SPACE));
        const bool restart = restartRequested || (IsWindowFocused() && IsKeyPressed(KEY_R));
        startRequested = false;
        restartRequested = false;
        if (simulationStarted && restart) {
            for (size_t i = 0; i < initialSamples.size(); i++) {
                waveFunctions[i]->SetSamples(initialSamples[i]);
            }
            simulationStarted = false;
            return false;
        }
        if (!simulationStarted && start) {
            initialSamples.clear();
            for (const auto& waveFunction : waveFunctions) {
                initialSamples.push_back(waveFunction->GetSamples());
            }
            simulationStarted = true;
        }
        if (!simulationStarted) return false;
        return true;
    }

    void RequestStart() { startRequested = true; }
    void RequestRestart() { restartRequested = true; }
    bool IsStarted() const { return simulationStarted; }
    void Draw(Font font) const;

private:
    bool simulationStarted = false;
    bool startRequested = false;
    bool restartRequested = false;
    std::vector<std::vector<std::complex<double>>> initialSamples;
};
