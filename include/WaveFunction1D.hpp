#pragma once

#include "raylib.h"
#include <complex>
#include <vector>

class WaveFunction1D {
public:
    WaveFunction1D(int sampleCount, float extent);

    void InitializeGaussian();
    void InitializeGaussian(double sigma);
    void InitializeGaussian(double sigma, double center);
    void SetSamples(const std::vector<std::complex<double>>& values);
    std::vector<std::complex<double>>& GetSamples();
    double GetPosition(int x);
    void Update(float deltaTime);
    void Draw(float heightScale = 6.0f, float thickness = 0.03f);

private:
    int sampleCount;
    float extent;
    std::vector<std::complex<double>> samples;
};
