#pragma once

#include "OrbitCamera.hpp"
#include "SimulationControls.hpp"
#include "WaveFunction2D.hpp"
#include <memory>
#include <vector>

class Scene2D {
public:
    Scene2D(float extent = 8.0f, float heightScale = 10.f);
    ~Scene2D();
    WaveFunction2D& AddWaveFunction(int columns = 129, int rows = 129);
    void Update(double dt);
    void Draw();

private:
    void DrawGrid();

    Font font = {};
    float extent;
    float heightScale;
    bool wireframe = false;
    OrbitCamera orbit;
    SimulationControls simulationControls;
    std::vector<std::unique_ptr<WaveFunction2D>> waveFunctions;
};
