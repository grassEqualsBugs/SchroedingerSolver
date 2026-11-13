#include "include/Scene2D.hpp"

Scene2D::Scene2D(float extent, float heightScale)
    : extent(extent), heightScale(heightScale) {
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

void Scene2D::Update(double dt) {
    orbit.Update();
    if (IsKeyPressed(KEY_W)) wireframe = !wireframe;
    if (!simulationControls.Update(waveFunctions)) return;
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

void Scene2D::Draw() {
    Camera3D camera = orbit.GetCamera();
    BeginMode3D(camera);
    DrawGrid();
    for (auto& waveFunction : waveFunctions) waveFunction->Draw(heightScale, wireframe);
    EndMode3D();

    Vector2 xLabel = GetWorldToScreen({extent + 0.35f, 0, 0}, camera);
    Vector2 yLabel = GetWorldToScreen({0, extent + 0.35f, 0}, camera);
    Color textColor = {115, 115, 115, 255};
    DrawTextEx(font, "x", xLabel, 20, 0, textColor);
    DrawTextEx(font, "y", yLabel, 20, 0, textColor);

    simulationControls.Draw(font);
}
