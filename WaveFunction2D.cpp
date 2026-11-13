#include "include/WaveFunction2D.hpp"
#include "include/rlgl.h"
#include <algorithm>
#include <cmath>

WaveFunction2D::WaveFunction2D(int columns, int rows, float extent)
    : columns(columns), rows(rows), extent(extent) {
    samples.resize(static_cast<size_t>(columns) * rows);
}

WaveFunction2D::~WaveFunction2D() {
    if (meshLoaded) UnloadModel(model);
}

Vector2 WaveFunction2D::GetPosition(int x, int y) {
    return {-extent + 2.0f * extent * x / (columns - 1), -extent + 2.0f * extent * y / (rows - 1)};
}

void WaveFunction2D::InitializeGaussian() {
	InitializeGaussian(1.2, {0.f, 0.f});
}

void WaveFunction2D::InitializeGaussian(double sigma) {
	InitializeGaussian(sigma, {0.f, 0.f});
}

void WaveFunction2D::InitializeGaussian(double sigma, Vector2 center) {
    std::vector<std::complex<double>> values(samples.size());
    double probability = 0.0;
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < columns; x++) {
        	// gaussian values
            Vector2 position = GetPosition(x, y);
            double distanceX = (position.x - static_cast<double>(center.x)) / sigma;
            double distanceY = (position.y - static_cast<double>(center.y)) / sigma;
            double amplitude = std::exp(-(distanceX * distanceX + distanceY * distanceY) / 4.0);
            values[y * columns + x] = {amplitude, 0.0};

            // trapezoidal integration for normalization later
            double weightX = (x == 0 || x == columns - 1) ? 0.5 : 1.0;
            double weightY = (y == 0 || y == rows - 1) ? 0.5 : 1.0;
            probability += weightX * weightY * amplitude * amplitude;
        }
    }
    double dx = 2.0 * extent / (columns - 1);
    double dy = 2.0 * extent / (rows - 1);
    probability *= dx * dy;
    for (auto& value : values) value /= std::sqrt(probability);
    SetSamples(values);
}

void WaveFunction2D::SetSamples(const std::vector<std::complex<double>>& values) {
    samples = values;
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
    for (const auto& value : samples) peak = std::max(peak, std::norm(value));
    Mesh& mesh = model.meshes[0];
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < columns; x++) {
            int i = y * columns + x;
            Vector2 position = GetPosition(x, y);
            double waveValue = std::norm(samples[i]);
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
