#pragma once

#include "WaveFunction1D.hpp"
#include <memory>
#include <vector>

class Scene1D {
public:
    Scene1D(float extent = 8.0f, float heightScale = 6.0f);
    ~Scene1D();
    WaveFunction1D& AddWaveFunction(int sampleCount = 513);
    void Update(float deltaTime);
    void Draw();

private:
    void DrawGrid();

    Font font = {};
    float extent;
    float heightScale;
    Camera2D camera = {};
    std::vector<std::unique_ptr<WaveFunction1D>> waveFunctions;
};
