#pragma once

#include "SimulationControls.hpp"
#include "SimulationSettings1D.hpp"
#include "WaveFunction1D.hpp"
#include <functional>
#include <memory>
#include <vector>

class Scene1D {
public:
    Scene1D(float extent = defaultExtent, float heightScale = 10.f, int sampleCount = 513);
    ~Scene1D();
    WaveFunction1D& AddWaveFunction(double mass = 1);
    void ApplySettings(const SimulationSettings1D& settings, WaveFunction1D& waveFunction);
    void SetBoxPotential(double left, double right);
    void SetSquareWellPotential(double center, double width, double height);
    void SetHarmonicPotential(double strength);
    void SetBarrierPotential(double center, double width, double height);
    bool IsSimulationStarted() const { return simulationControls.IsStarted(); }
    bool IsPaused() const { return simulationControls.IsPaused(); }
    void TogglePause() { simulationControls.RequestTogglePause(); }
    void StartSimulation() { simulationControls.RequestStart(); }
    void RestartSimulation() { simulationControls.RequestRestart(); }
    void Update(double dt, int steps = 1);
    void Draw(bool displayAveragePosition = false);

private:
    void SetPotential(const std::function<double(double)>& functionOfPosition, double leftWall, double rightWall);
    void DrawGrid();
    void DrawPotential();

    Font font = {};
    float extent;
    float heightScale;
    int sampleCount;
    std::vector<double> potential;
    double leftWall;
    double rightWall;
    Camera2D camera = {};
    SimulationControls simulationControls;
    std::vector<std::unique_ptr<WaveFunction1D>> waveFunctions;
};
