#pragma once

#include "SimulationControls.hpp"
#include "WaveFunction1D.hpp"
#include <functional>
#include <memory>
#include <vector>

class Scene1D {
public:
    Scene1D(float extent = 8.0f, float heightScale = 6.0f, int sampleCount = 513);
    ~Scene1D();
    WaveFunction1D& AddWaveFunction(double mass = 1);
    void SetPotential(const std::function<double(double)>& functionOfPosition);
    void SetSquareWellPotential(double center, double width, double wallHeight);
    // V(x) = strength * (x - center)^2 / 2
    void SetHarmonicPotential(double center, double strength);
    void SetFreePotential(); // particle in a box
    bool IsSimulationStarted() const { return simulationControls.IsStarted(); }
    void StartSimulation() { simulationControls.RequestStart(); }
    void RestartSimulation() { simulationControls.RequestRestart(); }
    void Update(double dt);
    void Draw();

private:
    void DrawGrid();
    void DrawPotential();

    Font font = {};
    float extent;
    float heightScale;
    int sampleCount;
    std::vector<double> potential;
    Camera2D camera = {};
    SimulationControls simulationControls;
    std::vector<std::unique_ptr<WaveFunction1D>> waveFunctions;
};
