#include "include/WaveEvolution.hpp"
#include <cmath>

WaveEvolution::WaveEvolution(int sampleCount)
    : samples(sampleCount), probabilityDensity(sampleCount), real(sampleCount), imag(sampleCount) {}

void WaveEvolution::SetSamples(const std::vector<std::complex<double>>& values) {
    samples = values;
    hasWave = false;
    for (int i=0; i<samples.size(); i++) {
        probabilityDensity[i] = std::norm(samples[i]);
        if (probabilityDensity[i]>0) hasWave = true;
    }
}

void WaveEvolution::SetNormalizedSamples(std::vector<std::complex<double>>& values, double cellSize) {
    double probability = 0;
    for (auto value : values) probability += std::norm(value)*cellSize;

    // avoid dividing by 0
    double scale = probability>1e-24 ? 1/std::sqrt(probability) : 0;
    for (auto& value : values) value *= scale;
    SetSamples(values);
}

// Visscher's staggered time step: https://www.researchgate.net/publication/253168396_A_fast_explicit_algorithm_for_the_time-dependent_Schrodinger_equation
void WaveEvolution::InitializeEvolution(double dt, const std::vector<double>& potential) {
    interior.clear();
    for (int i = 0; i < samples.size(); i++) {
        if (IsInterior(i)) interior.push_back(i);
        else samples[i] = 0.0;
        real[i] = samples[i].real();
        imag[i] = samples[i].imag();
        probabilityDensity[i] = std::norm(samples[i]);
    }
    for (int i : interior) real[i] -= 0.5 * dt * ApplyHamiltonian(imag, i, potential);
}

void WaveEvolution::Update(double dt, const std::vector<double>& potential) {
    for (int i : interior) {
        double realBeforeUpdate = real[i];
        real[i] += dt * ApplyHamiltonian(imag, i, potential);
        probabilityDensity[i] = realBeforeUpdate * real[i] + imag[i] * imag[i];
    }
    for (int i : interior) imag[i] -= dt * ApplyHamiltonian(real, i, potential);
}
