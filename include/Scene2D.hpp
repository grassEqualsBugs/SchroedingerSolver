#pragma once

#include "OrbitCamera.hpp"
#include "SimulationSettings2D.hpp"
#include "SimulationControls.hpp"
#include "WaveFunction2D.hpp"
#include <memory>
#include <vector>

class Scene2D {
public:
    Scene2D(float extent = defaultExtent, float heightScale = 10.f);
    ~Scene2D();
    WaveFunction2D& AddWaveFunction(int columns = 129, int rows = 129);
    void ApplySettings(const SimulationSettings2D& settings, WaveFunction2D& waveFunction);
    bool IsSimulationStarted() const { return simulationControls.IsStarted(); }
    bool IsPaused() const { return simulationControls.IsPaused(); }
    void TogglePause() { simulationControls.RequestTogglePause(); }
    void StartSimulation() { simulationControls.RequestStart(); }
    void RestartSimulation() { simulationControls.RequestRestart(); }
    void Update(double dt, int steps = 1);
    void Draw(bool displayAveragePosition = false);

private:
    void DrawGrid();
    void DrawPotential() const;

    Font font = {};
    float extent;
    float heightScale;
    SimulationSettings2D settings;
    bool wireframe = false;
    OrbitCamera orbit;
    SimulationControls simulationControls;
    std::vector<std::unique_ptr<WaveFunction2D>> waveFunctions;
};
