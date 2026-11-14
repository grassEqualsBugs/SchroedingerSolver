#pragma once

#include <complex>
#include <vector>

class WaveFunction1D {
public:
    WaveFunction1D(int sampleCount, float extent, double mass);

    void SetBounds(double left, double right);
    void InitializeEvolution(double dt, const std::vector<double>& potential);
    void InitializeGaussian(double sigma = 1.0, double center = 0.0, double momentum = 0.f);
    void SetSamples(const std::vector<std::complex<double>>& values);
    std::vector<std::complex<double>>& GetSamples();
    double GetPosition(int x);
    void Update(double dt, const std::vector<double>& potential);
    void Draw(float heightScale = 10.f, float thickness = 0.03f);

private:
    int sampleCount;
    float extent;
    double dx;
    double mass;
    int firstInterior;
    int lastInterior;
    std::vector<std::complex<double>> samples;
    std::vector<double> real;
    std::vector<double> imag;
    std::vector<double> probabilityDensity;
    double ApplyHamiltonian(const std::vector<double>& component, int j, const std::vector<double>& potential);
};
