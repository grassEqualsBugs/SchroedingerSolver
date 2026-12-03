#include "include/WaveFunction2D.hpp"
#include "include/rlgl.h"
#include <algorithm>
#include <cmath>

WaveFunction2D::WaveFunction2D(int columns, int rows, float extent)
    : WaveEvolution(columns * rows), columns(columns), rows(rows), extent(extent),
      dx(2.0 * extent / (columns - 1)), dy(2.0 * extent / (rows - 1)),
      leftWall(-extent), rightWall(extent), potential(columns * rows) {}

WaveFunction2D::~WaveFunction2D() {
    if (meshLoaded) UnloadModel(model);
}

Vector2 WaveFunction2D::GetPosition(int x, int y) {
    return {-extent + 2.0f * extent * x / (columns - 1), -extent + 2.0f * extent * y / (rows - 1)};
}

void WaveFunction2D::SetBounds(double left, double right) {
    leftWall = left;
    rightWall = right;
}

bool WaveFunction2D::IsInterior(int i) const {
    int x = i % columns, y = i / columns;
    double px = -extent + x * dx, py = -extent + y * dy;
    return x > 0 && x < columns - 1 && y > 0 && y < rows - 1 &&
           leftWall < px && px < rightWall && leftWall < py && py < rightWall;
}

void WaveFunction2D::SetPotential(const std::function<double(double, double)>& functionOfPosition) {
    maxPotential = 0.0;
    for (int i = 0; i < potential.size(); i++) {
        Vector2 p = GetPosition(i % columns, i / columns);
        potential[i] = functionOfPosition(p.x, p.y);
        maxPotential = std::max(maxPotential, std::abs(potential[i]));
    }
}

double WaveFunction2D::ApplyHamiltonian(const std::vector<double>& component, int i,
                                        const std::vector<double>& potential) const {
    double dxx = (component[i-1] - 2.0 * component[i] + component[i+1]) / (dx * dx);
    double dyy = (component[i-columns] - 2.0 * component[i] + component[i+columns]) / (dy * dy);
    return -0.5 * (dxx + dyy) + potential[i] * component[i];
}

int WaveFunction2D::Substeps(double dt) const {
    double energyBound = 2.0 / (dx * dx) + 2.0 / (dy * dy) + maxPotential;
    return std::max(1, static_cast<int>(std::ceil(dt * energyBound / 1.9)));
}

void WaveFunction2D::InitializeEvolution(double dt) {
    WaveEvolution::InitializeEvolution(dt, potential);
    evolving = true;
    meshDirty = true;
}

void WaveFunction2D::Update(double dt) {
    WaveEvolution::Update(dt, potential);
    meshDirty = true;
}

void WaveFunction2D::InitializeGaussian(double sigma, Vector2 center, Vector2 momentum) {
    std::vector<std::complex<double>> values(samples.size());
    double probability = 0.0;
    for (int i = 0; i < values.size(); i++) {
        if (!IsInterior(i)) continue;
        Vector2 p = GetPosition(i % columns, i / columns);
        double x = p.x - center.x, y = p.y - center.y;
        double amplitude = std::exp(-(x*x + y*y) / (4.0 * sigma * sigma));
        values[i] = std::polar(amplitude, momentum.x * x + momentum.y * y);
        probability += amplitude * amplitude;
    }
    probability *= dx * dy;
    for (auto& value : values) value /= std::sqrt(probability);
    SetSamples(values);
}

void WaveFunction2D::SetSamples(const std::vector<std::complex<double>>& values) {
    WaveEvolution::SetSamples(values);
    evolving = false;
    meshDirty = true;
}

std::vector<std::complex<double>>& WaveFunction2D::GetSamples() {
    meshDirty = true;
    return samples;
}

void WaveFunction2D::LoadMesh() {
	Mesh mesh = {};
    mesh.vertexCount = columns * rows;
    mesh.triangleCount = 2 * (columns - 1) * (rows - 1);
    mesh.vertices = static_cast<float*>(MemAlloc(mesh.vertexCount * 3 * sizeof(float)));
    mesh.colors = static_cast<unsigned char*>(MemAlloc(mesh.vertexCount * 4));
    mesh.indices = static_cast<unsigned short*>(MemAlloc(mesh.triangleCount * 3 * sizeof(unsigned short)));

    int index = 0;
    for (int y = 0; y < rows - 1; y++) {
        for (int x = 0; x < columns - 1; x++) {
            unsigned short a = y * columns + x;
            unsigned short b = a + 1;
            unsigned short c = a + columns;
            unsigned short d = c + 1;
            for (unsigned short vertex : {a, b, c, b, d, c}) mesh.indices[index++] = vertex;
        }
    }
    std::fill(mesh.vertices, mesh.vertices + mesh.vertexCount * 3, 0.0f);
    std::fill(mesh.colors, mesh.colors + mesh.vertexCount * 4, 255);
    UploadMesh(&mesh, true);
    model = LoadModelFromMesh(mesh);
    meshLoaded = true;
}

void WaveFunction2D::UpdateMesh() {
    if (!meshLoaded) LoadMesh();

    double peak = 0.0;
    auto density = [&](int i) { return evolving ? probabilityDensity[i] : std::norm(samples[i]); };
    for (int i = 0; i < samples.size(); i++) peak = std::max(peak, density(i));
    Mesh& mesh = model.meshes[0];
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < columns; x++) {
            int i = y * columns + x;
            Vector2 position = GetPosition(x, y);
            double waveValue = std::max(0.0, density(i));
            mesh.vertices[3 * i] = position.x;
            mesh.vertices[3 * i + 1] = position.y;
            mesh.vertices[3 * i + 2] = static_cast<float>(waveValue);
            float fraction = peak > 0.0 ? static_cast<float>(waveValue / peak) : 0.0f;
            Color color = ColorFromHSV(230.f * (1-fraction), 0.7f, 0.45f + 0.55f * fraction);
            mesh.colors[4 * i] = color.r;
            mesh.colors[4 * i + 1] = color.g;
            mesh.colors[4 * i + 2] = color.b;
            mesh.colors[4 * i + 3] = 255;
        }
    }
    UpdateMeshBuffer(mesh, 0, mesh.vertices, mesh.vertexCount * 3 * sizeof(float), 0);
    UpdateMeshBuffer(mesh, 3, mesh.colors, mesh.vertexCount * 4, 0);
    meshDirty = false;
}

Vector2 WaveFunction2D::GetAveragePosition() const {
    double total = 0.0, weightedX = 0.0, weightedY = 0.0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < columns; x++) {
            double weight = probabilityDensity[y * columns + x];
            total += weight;
            weightedX += weight * (-extent + x * dx);
            weightedY += weight * (-extent + y * dy);
        }
    }
    if (total == 0.0) return {};
    return Vector2{float(weightedX / total), float(weightedY / total)};
}

void WaveFunction2D::Draw(float heightScale, bool wireframe) {
    if (meshDirty) UpdateMesh();
    rlDisableBackfaceCulling();
    if (wireframe) {
        DrawModelWiresEx(model, {0, 0, 0}, {0, 0, 1}, 0.0f, {1, 1, heightScale}, WHITE);
    } else {
        DrawModelEx(model, {0, 0, 0}, {0, 0, 1}, 0.0f, {1, 1, heightScale}, WHITE);
    }
    rlEnableBackfaceCulling();
}
