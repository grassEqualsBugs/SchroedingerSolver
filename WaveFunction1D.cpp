#include "include/WaveFunction1D.hpp"
#include "include/raylib.h"
#include <algorithm>
#include <cmath>

WaveFunction1D::WaveFunction1D(int sampleCount, float extent, double mass)
    : sampleCount(sampleCount), extent(extent), mass(mass) {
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

void WaveFunction1D::InitializeGaussian() {
    InitializeGaussian(1.2, 0.0);
}

void WaveFunction1D::InitializeGaussian(double sigma) {
    InitializeGaussian(sigma, 0.0);
}

void WaveFunction1D::InitializeGaussian(double sigma, double center) {
    std::vector<std::complex<double>> values(sampleCount);
    double probability = 0.0;
    for (int x = 0; x < sampleCount; x++) {
        double distance = (GetPosition(x) - center) / sigma;
        double amplitude = std::exp(-distance * distance / 4.0);
        values[x] = {amplitude, 0.0};

        double weight = (x == 0 || x == sampleCount - 1) ? 0.5 : 1.0;
        probability += weight * amplitude * amplitude;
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
	samples[0] = 0;
	samples[sampleCount - 1] = 0;
	for (int j = 0; j < sampleCount; j++) {
		real[j] = samples[j].real();
		imag[j] = samples[j].imag();
	}
	// Stagger real parts by taking half a step back in time (according to dR/dt = HI)
	for (int j = 1; j < sampleCount - 1; j++) {
		real[j] -= 0.5 * dt * ApplyHamiltonian(imag, j, potential);
	}
}

void WaveFunction1D::Update(double dt, const std::vector<double>& potential) {
	for (int i = 1; i < sampleCount - 1; i++) {
		double realBeforeUpdate = real[i];
		real[i] += dt * ApplyHamiltonian(imag, i, potential);
		probabilityDensity[i] = realBeforeUpdate * real[i] + imag[i] * imag[i]; // E.q. 8b
	}
	for (int i = 1; i < sampleCount - 1; i++) {
		imag[i] -= dt * ApplyHamiltonian(real, i, potential);
	}
}

void WaveFunction1D::Draw(float heightScale, float thickness) {
    double peak = *max_element(probabilityDensity.begin(), probabilityDensity.end());
    for (int x = 0; x < sampleCount - 1; x++) {
        double left = probabilityDensity[x];
        double right = probabilityDensity[x+1];
        float fraction = peak > 0.0 ? static_cast<float>((left + right) / (2.0 * peak)) : 0.0f;
        Color color = ColorFromHSV(230.f * (1 - fraction), 0.7f, 0.45f + 0.55f * fraction);
        Vector2 a = {static_cast<float>(GetPosition(x)), -static_cast<float>(left) * heightScale};
        Vector2 b = {static_cast<float>(GetPosition(x + 1)), -static_cast<float>(right) * heightScale};
        DrawLineEx(a, b, thickness, color);
    }
}
