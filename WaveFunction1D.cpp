#include "include/WaveFunction1D.hpp"
#include "include/raylib.h"

WaveFunction1D::WaveFunction1D(int sampleCount, float extent, double mass)
    : WaveEvolution(sampleCount), sampleCount(sampleCount), extent(extent), mass(mass),
      firstInterior(1), lastInterior(sampleCount - 2) {
    dx = 2.0 * extent / (sampleCount - 1);
}

double WaveFunction1D::GetPosition(int x) const {
    return -extent + 2.0 * extent * x / (sampleCount - 1);
}

void WaveFunction1D::SetBounds(double left, double right) {
    int first = 1;
    int last = sampleCount - 2;
    while (first <= last && GetPosition(first) <= left) ++first;
    while (last >= first && GetPosition(last) >= right) --last;
    firstInterior = first;
    lastInterior = last;
}

void WaveFunction1D::InitializeGaussians(const std::vector<Gaussian>& packets) {
    std::vector<std::complex<double>> values(sampleCount);
    for (int i=firstInterior; i<=lastInterior; i++) {
        double x = GetPosition(i);
        for (const auto& packet : packets) values[i] += packet.Value(x);
    }
    SetNormalizedSamples(values, dx);
}

double WaveFunction1D::ApplyHamiltonian(const std::vector<double>& component, int j, const std::vector<double>& potential) const {
	double secondDeriv = (component[j+1] - 2. * component[j] + component[j-1]) / (dx * dx);
	return -secondDeriv / (2*mass) + potential[j] * component[j];
}

double WaveFunction1D::GetAveragePosition() const {
    double total = 0.0, weightedX = 0.0;
    for (int i = 0; i < sampleCount; i++) {
        total += probabilityDensity[i];
        weightedX += GetPosition(i) * probabilityDensity[i];
    }
    return total == 0.0 ? 0.0 : weightedX / total;
}

void WaveFunction1D::Draw(float heightScale, float thickness) {
    for (int x = 0; x < sampleCount - 1; x++) {
        double left = probabilityDensity[x];
        double right = probabilityDensity[x+1];
        Color color = WHITE;
        Vector2 a = {static_cast<float>(GetPosition(x)), -static_cast<float>(left) * heightScale};
        Vector2 b = {static_cast<float>(GetPosition(x + 1)), -static_cast<float>(right) * heightScale};
        DrawLineEx(a, b, thickness, color);
    }
}
