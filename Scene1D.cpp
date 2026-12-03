#include "include/Scene1D.hpp"
#include "include/SimulationSettings1D.hpp"
#include <algorithm>
#include <cmath>

Scene1D::Scene1D(float extent, float heightScale, int sampleCount)
    : extent(extent), heightScale(heightScale), sampleCount(sampleCount) {
    potential.resize(sampleCount);
    SetBoxPotential(-extent, extent);
    font = LoadFontEx(TextFormat("%sassets/fonts/DejaVuSans.ttf", GetApplicationDirectory()), 48, nullptr, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
}

Scene1D::~Scene1D() {
    UnloadFont(font);
}

// ******does not account for interference yet******
WaveFunction1D& Scene1D::AddWaveFunction(double mass) {
    waveFunctions.push_back(std::make_unique<WaveFunction1D>(sampleCount, extent, mass));
    waveFunctions.back()->SetBounds(leftWall, rightWall);
    return *waveFunctions.back();
}

void Scene1D::ApplySettings(const SimulationSettings1D& settings, WaveFunction1D& waveFunction) {
    switch (settings.potential) {
    case PotentialType::Box:
        SetBoxPotential(settings.box.left, settings.box.right);
        break;
    case PotentialType::Harmonic:
        SetHarmonicPotential(settings.harmonicStrength);
        break;
    case PotentialType::SquareWell:
        SetSquareWellPotential(settings.well.center, settings.well.width, settings.well.height);
        break;
    case PotentialType::Barrier:
        SetBarrierPotential(settings.barrier.center, settings.barrier.width, settings.barrier.height);
        break;
    }
    waveFunction.InitializeGaussian(settings.sigma, settings.center, settings.momentum);
}

void Scene1D::SetPotential(const std::function<double(double)>& functionOfPosition, double leftWall, double rightWall) {
    this->leftWall = leftWall;
    this->rightWall = rightWall;
    for (const auto& wave : waveFunctions) wave->SetBounds(leftWall, rightWall);
    for (int j = 0; j < sampleCount; j++) {
        double x = -extent + 2.0 * extent * j / (sampleCount - 1);
        potential[j] = functionOfPosition(x);
    }
}

void Scene1D::SetBoxPotential(double left, double right) {
    SetPotential([](double) { return 0.0; }, left, right);
}

void Scene1D::SetSquareWellPotential(double center, double width, double height) {
    SetPotential([center, width, height](double x) {
        return std::abs(x - center) < width / 2.0 ? 0.0 : height;
    }, -extent, extent);
}

void Scene1D::SetHarmonicPotential(double strength) {
    SetPotential([strength](double x) { return 0.5 * strength * x * x; }, -extent, extent);
}

void Scene1D::SetBarrierPotential(double center, double width, double height) {
    SetPotential([center, width, height](double x) {
        return std::abs(x - center) < width / 2.0 ? height : 0.0;
    }, -extent, extent);
}

void Scene1D::Update(double dt, int steps) {
    camera.target = {0.0f, -heightScale / 2.0f};
    camera.offset = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    camera.zoom = std::min((GetScreenWidth() - 120.0f) / (2.0f * extent), (GetScreenHeight() - 120.0f) / heightScale);
    const bool wasStarted = simulationControls.IsStarted();
    if (!simulationControls.Update(waveFunctions)) return;

    if (!wasStarted) {
        for (const auto& waveFunction : waveFunctions) {
            waveFunction->InitializeEvolution(dt, potential);
        }
    }

    for (int step = 0; step < steps; step++) {
        for (const auto& waveFunction : waveFunctions) {
            waveFunction->Update(dt, potential);
        }
    }
}

void Scene1D::DrawGrid() {
    Color grid = {40, 40, 40, 255};
    Color axis = {40, 40, 40, 255};
    float thickness = 1.0f / camera.zoom;
    for (int x = static_cast<int>(std::ceil(-extent)); x <= extent; x++) {
        DrawLineEx({static_cast<float>(x), 0}, {static_cast<float>(x), -heightScale}, thickness, grid);
    }
    for (int i = 0; i <= 4; i++) {
        float y = -heightScale * i / 4.0f;
        DrawLineEx({-extent, y}, {extent, y}, thickness, grid);
    }
    DrawLineEx({-extent, 0}, {extent, 0}, 1.5f / camera.zoom, axis);
    DrawLineEx({0, 0}, {0, -heightScale}, 1.5f / camera.zoom, axis);
}

void Scene1D::DrawPotential() {
    double peak = 0.0;
    for (double value : potential) peak = std::max(peak, std::abs(value));

    const float plotHeight = 0.9f * heightScale;
    const float thickness = 1.0f / camera.zoom;
    const Color color = {255, 0, 0, 180};
    for (int j = 0; j < sampleCount - 1; j++) {
        float x1 = -extent + 2.0f * extent * j / (sampleCount - 1);
        float x2 = -extent + 2.0f * extent * (j + 1) / (sampleCount - 1);
        float y1 = peak > 0.0 ? -plotHeight * static_cast<float>(potential[j] / peak) : 0.0f;
        float y2 = peak > 0.0 ? -plotHeight * static_cast<float>(potential[j + 1] / peak) : 0.0f;
        DrawLineEx({x1, y1}, {x2, y2}, thickness, color);
    }
    if (peak == 0.0) {
        DrawLineEx({static_cast<float>(leftWall), 0.0f},
                   {static_cast<float>(leftWall), -heightScale}, thickness, color);
        DrawLineEx({static_cast<float>(rightWall), 0.0f},
                   {static_cast<float>(rightWall), -heightScale}, thickness, color);
    }
}

void Scene1D::Draw(bool displayAveragePosition) {
    BeginMode2D(camera);
    DrawGrid();
    for (auto& waveFunction : waveFunctions) waveFunction->Draw(heightScale, 2.5f / camera.zoom);
    DrawPotential();
    if (displayAveragePosition) {
        for (const auto& wave : waveFunctions) {
            float x = static_cast<float>(wave->GetAveragePosition());
            DrawLineEx({x, 0}, {x, -heightScale}, 2.0f / camera.zoom, GREEN);
        }
    }
    EndMode2D();

    Color label = {115, 115, 115, 255};
    for (int x = static_cast<int>(std::ceil(-extent / 2.0f)) * 2; x <= extent; x += 2) {
        Vector2 p = GetWorldToScreen2D({static_cast<float>(x), 0}, camera);
        const char* text = TextFormat("%d", x);
        DrawTextEx(font, text, {p.x - MeasureTextEx(font, text, 16, 0).x / 2, p.y + 10}, 16, 0, label);
    }
    for (int i = 1; i <= 4; i++) {
        Vector2 p = GetWorldToScreen2D({-extent, -heightScale * i / 4.0f}, camera);
        const char* text = TextFormat("%.2f", i / 4.0f);
        DrawTextEx(font, text, {p.x - MeasureTextEx(font, text, 16, 0).x - 12, p.y - 8}, 16, 0, label);
    }

    simulationControls.Draw(font);
}
