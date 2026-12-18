#pragma once

#include "Gaussian.hpp"
#include "raylib.h"
#include "WaveEvolution.hpp"
#include <functional>

class WaveFunction2D : public WaveEvolution {
public:
    WaveFunction2D(int columns, int rows, float extent);
    ~WaveFunction2D();
    WaveFunction2D(const WaveFunction2D&) = delete;
    WaveFunction2D& operator=(const WaveFunction2D&) = delete;

    void InitializeGaussians(const std::vector<Gaussian>& packets);
    void SetBounds(double left, double right);
    void SetPotential(const std::function<double(double, double)>& functionOfPosition);
    int Substeps(double dt) const;
    void InitializeEvolution(double dt);
    void Update(double dt);
    void SetSamples(const std::vector<std::complex<double>>& values) override;
    std::vector<std::complex<double>>& GetSamples();
    Vector2 GetPosition(int x, int y);

    Vector2 GetAveragePosition() const;
    void Draw(float heightScale, bool wireframe = false);

private:
	void LoadMesh();
    void UpdateMesh();

    int columns;
    int rows;
    float extent;
    double dx, dy;
    double leftWall, rightWall;
    std::vector<double> potential;
    double maxPotential = 0.0;
    bool evolving = false;
    bool IsInterior(int i) const override;
    double ApplyHamiltonian(const std::vector<double>& component, int i,
                            const std::vector<double>& potential) const override;
    Model model = {};
    bool meshLoaded = false;
    bool meshDirty = true;
};
