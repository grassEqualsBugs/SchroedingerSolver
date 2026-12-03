#include "include/Scene2D.hpp"
#include "include/rlgl.h"
#include <algorithm>
#include <cmath>

Scene2D::Scene2D(float extent, float heightScale)
    : extent(extent), heightScale(heightScale), settings(extent) {
    font = LoadFontEx(TextFormat("%sassets/fonts/DejaVuSans.ttf", GetApplicationDirectory()), 48, nullptr, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
}

Scene2D::~Scene2D() {
    UnloadFont(font);
}

// ******does not account for interference yet******
WaveFunction2D& Scene2D::AddWaveFunction(int columns, int rows) {
    waveFunctions.push_back(std::make_unique<WaveFunction2D>(columns, rows, extent));
    return *waveFunctions.back();
}

void Scene2D::ApplySettings(const SimulationSettings2D& settings, WaveFunction2D& wave) {
    this->settings = settings;
    const auto& x = settings.x;
    wave.SetBounds(-extent, extent);
    switch (x.potential) {
    case PotentialType::Box:
        wave.SetBounds(x.box.left, x.box.right);
        wave.SetPotential([](double, double) { return 0.0; });
        break;
    case PotentialType::Harmonic:
        wave.SetPotential([&](double px, double py) { return 0.5 * x.harmonicStrength * (px*px + py*py); });
        break;
    case PotentialType::SquareWell:
        wave.SetPotential([&](double px, double py) {
            return std::abs(px - x.well.center) < x.well.width / 2 &&
                   std::abs(py - settings.wellCenterY) < x.well.width / 2 ? 0.0 : x.well.height;
        });
        break;
    case PotentialType::Barrier:
        const auto y = settings.BarrierYBounds();
        wave.SetPotential([&](double px, double py) {
            return std::abs(px - x.barrier.center) < x.barrier.width / 2 &&
                   y.left < py && py < y.right ? x.barrier.height : 0.0;
        });
        break;
    }
    wave.InitializeGaussian(x.sigma, {float(x.center), float(settings.centerY)},
                           {float(x.momentum), float(settings.momentumY)});
}

void Scene2D::Update(double dt, int steps) {
    orbit.Update();
    if (IsKeyPressed(KEY_W)) wireframe = !wireframe;
    bool wasStarted = simulationControls.IsStarted();
    if (!simulationControls.Update(waveFunctions)) return;
    for (const auto& wave : waveFunctions) {
        int substeps = wave->Substeps(dt);
        double stepSize = dt / substeps;
        if (!wasStarted) wave->InitializeEvolution(stepSize);
        for (int i = 0; i < steps * substeps; i++) wave->Update(stepSize);
    }
}

void Scene2D::DrawGrid() {
    const Color plane = {30, 30, 30, 255};
    const Color grid = {40, 40, 40, 255};
    const Color border = {40, 40, 40, 255};
    const Color axis = {230, 230, 230, 255};
    Vector3 a = {-extent, -extent, -0.01f};
    Vector3 b = { extent, -extent, -0.01f};
    Vector3 c = { extent,  extent, -0.01f};
    Vector3 d = {-extent,  extent, -0.01f};
    DrawTriangle3D(a, b, c, plane);
    DrawTriangle3D(a, c, d, plane);

    for (int i = -extent; i <= extent; i++) {
        float p = static_cast<float>(i);
        DrawLine3D({p, -extent, 0}, {p, extent, 0}, grid);
        DrawLine3D({-extent, p, 0}, {extent, p, 0}, grid);
    }
    DrawLine3D({-extent, -extent, 0}, {extent, -extent, 0}, border);
    DrawLine3D({extent, -extent, 0}, {extent, extent, 0}, border);
    DrawLine3D({extent, extent, 0}, {-extent, extent, 0}, border);
    DrawLine3D({-extent, extent, 0}, {-extent, -extent, 0}, border);
    DrawLine3D({-extent, 0, 0.01f}, {extent, 0, 0.01f}, axis);
    DrawLine3D({0, -extent, 0.01f}, {0, extent, 0.01f}, axis);
}

void Scene2D::DrawPotential() const {
    const Color color = {255, 0, 0, 180};
    const float base = 0.025f;
    const float height = 0.3f * extent;
    auto walls = [&](float cx, float cy, float width, float depth) {
        DrawCubeWires({cx, cy, base + height / 2}, width, depth, height, color);
    };

    const auto& x = settings.x;
    switch (x.potential) {
    case PotentialType::Box: {
        float center = (x.box.left + x.box.right) / 2;
        float width = x.box.right - x.box.left;
        walls(center, center, width, width);
        break;
    }
    case PotentialType::SquareWell: {
        if (x.well.height == 0) break;
        walls(x.well.center, settings.wellCenterY, x.well.width, x.well.width);
        float top = base + height;
        DrawLine3D({-extent, -extent, top}, {extent, -extent, top}, color);
        DrawLine3D({extent, -extent, top}, {extent, extent, top}, color);
        DrawLine3D({extent, extent, top}, {-extent, extent, top}, color);
        DrawLine3D({-extent, extent, top}, {-extent, -extent, top}, color);
        break;
    }
    case PotentialType::Barrier: {
        if (x.barrier.height == 0) break;
        const auto y = settings.BarrierYBounds();
        float lower = std::max<double>(-extent, y.left);
        float upper = std::min<double>(extent, y.right);
        walls(x.barrier.center, (lower + upper) / 2, x.barrier.width, upper - lower);
        break;
    }
    case PotentialType::Harmonic:
        break;
    }
}

void Scene2D::Draw(bool displayAveragePosition) {
    Camera3D camera = orbit.GetCamera();
    BeginMode3D(camera);
    DrawGrid();
    for (auto& waveFunction : waveFunctions) waveFunction->Draw(heightScale, wireframe);
    DrawPotential();
    if (displayAveragePosition) {
        rlDrawRenderBatchActive();
        rlDisableDepthTest();
        for (const auto& wave : waveFunctions) {
            Vector2 mean = wave->GetAveragePosition();
            DrawLine3D({mean.x, mean.y, 0}, {mean.x, mean.y, heightScale}, GREEN);
        }
        rlDrawRenderBatchActive();
        rlEnableDepthTest();
    }
    EndMode3D();

    Vector2 xLabel = GetWorldToScreen({extent + 0.35f, 0, 0}, camera);
    Vector2 yLabel = GetWorldToScreen({0, extent + 0.35f, 0}, camera);
    Color textColor = {115, 115, 115, 255};
    DrawTextEx(font, "x", xLabel, 20, 0, textColor);
    DrawTextEx(font, "y", yLabel, 20, 0, textColor);

    simulationControls.Draw(font);
}
