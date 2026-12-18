#pragma once

#include <complex>
#include <vector>

class WaveEvolution {
public:
    virtual ~WaveEvolution() = default;
    virtual void SetSamples(const std::vector<std::complex<double>>& values);
    bool HasWave() const { return hasWave; }
    std::vector<std::complex<double>>& GetSamples() { return samples; }
    const std::vector<double>& GetProbabilityDensity() const { return probabilityDensity; }
    void InitializeEvolution(double dt, const std::vector<double>& potential);
    void Update(double dt, const std::vector<double>& potential);

protected:
    explicit WaveEvolution(int sampleCount);
    void SetNormalizedSamples(std::vector<std::complex<double>>&values, double cellSize);
    std::vector<std::complex<double>> samples;
    std::vector<double> probabilityDensity;

private:
    bool hasWave = false;
    virtual bool IsInterior(int i) const = 0;
    virtual double ApplyHamiltonian(const std::vector<double>& component, int i,
                                    const std::vector<double>& potential) const = 0;
    std::vector<double> real;
    std::vector<double> imag;
    std::vector<int> interior;
};
