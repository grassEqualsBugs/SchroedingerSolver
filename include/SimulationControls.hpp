#pragma once

#include "raylib.h"
#include <complex>
#include <memory>
#include <vector>

class SimulationControls {
public:
    template <typename WaveFunction>
    bool Update(const std::vector<std::unique_ptr<WaveFunction>>& waveFunctions) {
        const bool spacePressed = IsWindowFocused() && IsKeyPressed(KEY_SPACE);
        const bool restart = restartRequested || (IsWindowFocused() && IsKeyPressed(KEY_R));
        const bool start = startRequested || spacePressed;
        const bool togglePause = pauseRequested || spacePressed;
        startRequested = false;
        pauseRequested = false;
        restartRequested = false;
        if (simulationStarted && restart) {
            for (size_t i = 0; i < initialSamples.size(); i++) {
                waveFunctions[i]->SetSamples(initialSamples[i]);
            }
            simulationStarted = false;
            paused = false;
            return false;
        }
        if (!simulationStarted && start) {
            initialSamples.clear();
            for (const auto& waveFunction : waveFunctions) {
                if (!waveFunction->HasWave()) return false;
                initialSamples.push_back(waveFunction->GetSamples());
            }
            simulationStarted = true;
        } else if (simulationStarted && togglePause) {
            paused = !paused;
        }
        return simulationStarted && !paused;
    }

    void RequestStart() { startRequested = true; }
    void RequestTogglePause() { pauseRequested = true; }
    bool IsPaused() const { return paused; }
    void RequestRestart() { restartRequested = true; }
    bool IsStarted() const { return simulationStarted; }
    void Draw(Font font) const;

private:
    bool simulationStarted = false;
    bool paused = false;
    bool pauseRequested = false;
    bool startRequested = false;
    bool restartRequested = false;
    std::vector<std::vector<std::complex<double>>> initialSamples;
};
