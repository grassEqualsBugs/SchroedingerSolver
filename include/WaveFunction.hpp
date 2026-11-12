#pragma once

#include "raylib.h"
#include <complex>
#include <vector>

class WaveFunction {
public:
    WaveFunction(int columns, int rows, float extent);
    ~WaveFunction();
    WaveFunction(const WaveFunction&) = delete;
    WaveFunction& operator=(const WaveFunction&) = delete;

    void InitializeGaussian(Vector2 center = {0.0f, 0.0f}, double sigma = 1.2);
    void SetSamples(const std::vector<std::complex<double>>& values);
    std::vector<std::complex<double>>& GetSamples();
    Vector2 GetPosition(int x, int y);

    void Draw(float heightScale = 12.0f, bool wireframe = false);

private:
	void LoadMesh();
    void UpdateMesh();

    int columns;
    int rows;
    float extent;
    std::vector<std::complex<double>> samples;
    Model model = {};
    bool meshLoaded = false;
    bool meshDirty = true;
};
