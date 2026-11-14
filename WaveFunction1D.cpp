#include "include/WaveFunction1D.hpp"
#include "include/raylib.h"
#include <algorithm>
#include <cmath>

WaveFunction1D::WaveFunction1D(int sampleCount, float extent, double mass)
    : sampleCount(sampleCount), extent(extent), mass(mass),
      firstInterior(1), lastInterior(sampleCount - 2) {
    samples.resize(sampleCount);
    real.resize(sampleCount);
    imag.resize(sampleCount);
    probabilityDensity.resize(sampleCount);
    probabilityDensity[0] = 0;
    probabilityDensity[sampleCount - 1] = 0;
    dx = 2.0 * extent / (sampleCount - 1);
}

double WaveFunction1D::GetPosition(int x) {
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

void WaveFunction1D::InitializeGaussian(double sigma, double center, double momentum) {
    std::vector<std::complex<double>> values(sampleCount);
    double probability = 0.0;
    for (int x = firstInterior; x <= lastInterior; x++) {
        double distance = (GetPosition(x) - center) / sigma;
        double amplitude = std::exp(-distance * distance / 4.0);
        double phase = momentum * (GetPosition(x) - center);
        values[x] = std::polar(amplitude, phase); // Problem Set 4, Exercise 4.2.3!!!

        probability += amplitude * amplitude;
    }
    probability *= dx;
    for (auto& value : values) value /= std::sqrt(probability);
    SetSamples(values);
}

void WaveFunction1D::SetSamples(const std::vector<std::complex<double>>& values) {
    samples = values;
    for (int i = 0; i < sampleCount; i++) {
    	probabilityDensity[i] = std::norm(samples[i]);
    }
}

std::vector<std::complex<double>>& WaveFunction1D::GetSamples() {
    return samples;
}

// Hamiltonian approximation and algorithm for solving TDSE is from https://www.researchgate.net/publication/253168396_A_fast_explicit_algorithm_for_the_time-dependent_Schrodinger_equation
// Used in the three functions below (ApplyHamiltonian, InitializeSimultion, and Update)

double WaveFunction1D::ApplyHamiltonian(const std::vector<double>& component, int j, const std::vector<double>& potential) {
	double secondDeriv = (component[j+1] - 2. * component[j] + component[j-1]) / (dx * dx);
	return -secondDeriv / (2*mass) + potential[j] * component[j];
}

void WaveFunction1D::InitializeEvolution(double dt, const std::vector<double>& potential) {
	// Boundary conditions
	for (int j = 0; j < sampleCount; j++) {
		if (j < firstInterior || j > lastInterior) samples[j] = 0.0;
		probabilityDensity[j] = std::norm(samples[j]);
		real[j] = samples[j].real();
		imag[j] = samples[j].imag();
	}
	// Stagger real parts by taking half a step back in time (according to dR/dt = HI)
	for (int j = firstInterior; j <= lastInterior; j++) {
		real[j] -= 0.5 * dt * ApplyHamiltonian(imag, j, potential);
	}
}

void WaveFunction1D::Update(double dt, const std::vector<double>& potential) {
	for (int i = firstInterior; i <= lastInterior; i++) {
		double realBeforeUpdate = real[i];
		real[i] += dt * ApplyHamiltonian(imag, i, potential);
		probabilityDensity[i] = realBeforeUpdate * real[i] + imag[i] * imag[i]; // E.q. 8b
	}
	for (int i = firstInterior; i <= lastInterior; i++) {
		imag[i] -= dt * ApplyHamiltonian(real, i, potential);
	}
}

void WaveFunction1D::Draw(float heightScale, float thickness) {
    double peak = *max_element(probabilityDensity.begin(), probabilityDensity.end());
    for (int x = 0; x < sampleCount - 1; x++) {
        double left = probabilityDensity[x];
        double right = probabilityDensity[x+1];
        float fraction = peak > 0.0 ? static_cast<float>((left + right) / (2.0 * peak)) : 0.0f;
        // Color color = ColorFromHSV(230.f * (1 - fraction), 0.7f, 0.45f + 0.55f * fraction);
        Color color = WHITE;
        Vector2 a = {static_cast<float>(GetPosition(x)), -static_cast<float>(left) * heightScale};
        Vector2 b = {static_cast<float>(GetPosition(x + 1)), -static_cast<float>(right) * heightScale};
        DrawLineEx(a, b, thickness, color);
    }
}
