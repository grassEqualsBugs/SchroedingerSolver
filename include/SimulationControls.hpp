#pragma once

#include "raylib.h"
#include <complex>
#include <memory>
#include <vector>

class SimulationControls {
public:
    // Returns true when the scene should advance its wavefunctions.
    template <typename WaveFunction>
    bool Update(const std::vector<std::unique_ptr<WaveFunction>>& waveFunctions) {
        if (!simulationStarted && IsKeyPressed(KEY_SPACE)) {
            initialSamples.clear();
            for (const auto& waveFunction : waveFunctions) {
                initialSamples.push_back(waveFunction->GetSamples());
            }
            simulationStarted = true;
        }
        if (!simulationStarted) return false;

        if (IsKeyPressed(KEY_R)) {
            for (int i = 0; i < initialSamples.size(); i++) {
                waveFunctions[i]->SetSamples(initialSamples[i]);
            }
            simulationStarted = false;
            return false;
        }
        return true;
    }

    bool IsStarted() const { return simulationStarted; }
    void Draw(Font font) const;

private:
    bool simulationStarted = false;
    std::vector<std::vector<std::complex<double>>> initialSamples;
};
