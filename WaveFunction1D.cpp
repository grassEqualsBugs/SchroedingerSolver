#include "include/WaveFunction1D.hpp"
#include <algorithm>
#include <cmath>

WaveFunction1D::WaveFunction1D(int sampleCount, float extent, double mass)
    : sampleCount(sampleCount), extent(extent), mass(mass) {
    samples.resize(sampleCount);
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
}

std::vector<std::complex<double>>& WaveFunction1D::GetSamples() {
    return samples;
}

// Hamiltonian approximation and algorithm for solving TDSE is from https://www.researchgate.net/publication/253168396_A_fast_explicit_algorithm_for_the_time-dependent_Schrodinger_equation
// Used in the two functions below (Hamiltonian and Update)

std::complex<double> WaveFunction1D::Hamiltonian(const std::vector<std::complex<double>>& component, int j, const std::vector<double>& potential) {
	std::complex<double> secondDeriv = (component[j+1] - 2. * component[j] + component[j-1]) / (dx * dx);
	return -secondDeriv / (2*mass) + potential[j] * component[j];
}

void WaveFunction1D::Update(double dt, const std::vector<double>& potential) {
	// std::vector<double> real(sampleCount);
	// std::vector<double> imag(sampleCount);
	// real[0] = samples[0].real - 0.5 * dt * Hamiltonian(samples, 0, potential) * samples[0].imag;
	for (int x = 0; x < sampleCount; x++) {
		samples[x] = samples[x] * 0.99;
	}
}

void WaveFunction1D::Draw(float heightScale, float thickness) {
    double peak = 0.0;
    for (const auto& value : samples) peak = std::max(peak, std::norm(value));

    for (int x = 0; x < sampleCount - 1; x++) {
        double left = std::norm(samples[x]);
        double right = std::norm(samples[x + 1]);
        float fraction = peak > 0.0 ? static_cast<float>((left + right) / (2.0 * peak)) : 0.0f;
        Color color = ColorFromHSV(230.f * (1 - fraction), 0.7f, 0.45f + 0.55f * fraction);
        Vector2 a = {static_cast<float>(GetPosition(x)), -static_cast<float>(left) * heightScale};
        Vector2 b = {static_cast<float>(GetPosition(x + 1)), -static_cast<float>(right) * heightScale};
        DrawLineEx(a, b, thickness, color);
    }
}
