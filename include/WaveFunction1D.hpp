#pragma once

#include "raylib.h"
#include <complex>
#include <vector>

class WaveFunction1D {
public:
    WaveFunction1D(int sampleCount, float extent, double mass);

    void InitializeGaussian();
    void InitializeGaussian(double sigma);
    void InitializeGaussian(double sigma, double center);
    void SetSamples(const std::vector<std::complex<double>>& values);
    std::vector<std::complex<double>>& GetSamples();
    double GetPosition(int x);
    void Update(double deltaTime, const std::vector<double>& potential);
    void Draw(float heightScale = 6.0f, float thickness = 0.03f);

private:
    int sampleCount;
    float extent;
    double dx;
    double mass;
    std::vector<std::complex<double>> samples;
    std::complex<double> Hamiltonian(const std::vector<std::complex<double>>& component, int j, const std::vector<double>& potential);
};
