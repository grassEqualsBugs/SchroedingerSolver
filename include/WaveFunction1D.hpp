#pragma once

#include "WaveEvolution.hpp"

class WaveFunction1D : public WaveEvolution {
public:
    WaveFunction1D(int sampleCount, float extent, double mass);

    void SetBounds(double left, double right);
    void InitializeGaussian(double sigma = 1.0, double center = 0.0, double momentum = 0.f);
    double GetPosition(int x) const;
    double GetAveragePosition() const;
    void Draw(float heightScale = 10.f, float thickness = 0.03f);

private:
    int sampleCount;
    float extent;
    double dx;
    double mass;
    int firstInterior;
    int lastInterior;
    bool IsInterior(int i) const override { return i >= firstInterior && i <= lastInterior; }
    double ApplyHamiltonian(const std::vector<double>& component, int j, const std::vector<double>& potential) const override;
};
