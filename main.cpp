#include "include/raylib.h"
#include "include/OrbitCamera.hpp"
#include "include/WaveFunction.hpp"
#include <cstring>

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Window";
constexpr float extent = 8.f;

void DrawScene() {
    const Color plane = {30, 36, 47, 255};
    const Color grid = {61, 69, 83, 255};
    const Color border = {117, 130, 151, 255};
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
    DrawLine3D({-extent, 0, 0.01f}, {extent, 0, 0.01f}, {229, 115, 115, 255});
    DrawLine3D({0, -extent, 0.01f}, {0, extent, 0.01f}, {117, 201, 154, 255});
    DrawSphere({0, 0, 0.02f}, 0.065f, RAYWHITE);
}

int main(int argc, char** argv) {
    const char* screenshot = (argc == 3 && std::strcmp(argv[1], "--screenshot") == 0)
                                 ? argv[2] : nullptr;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetWindowMinSize(640, 400);
    SetTargetFPS(60);
    bool screenshotSaved = true;
    {
        WaveFunction waveFunction(129, 129, extent);
        waveFunction.InitializeGaussian();
        bool wireframe = true;
        OrbitCamera orbit;
        int frames = 0;

        while (!WindowShouldClose()) {
            orbit.Update();
            if (IsKeyPressed(KEY_W)) wireframe = !wireframe;
            Camera3D camera = orbit.GetCamera();

            BeginDrawing();
            ClearBackground({18, 22, 29, 255});
            BeginMode3D(camera);
            DrawScene();
            waveFunction.Draw(6.0f, wireframe);
            EndMode3D();
            Vector2 xLabel = GetWorldToScreen({extent + 0.35f, 0, 0}, camera);
            Vector2 yLabel = GetWorldToScreen({0, extent + 0.35f, 0}, camera);
            DrawText("x", static_cast<int>(xLabel.x), static_cast<int>(xLabel.y), 20, {229, 115, 115, 255});
            DrawText("y", static_cast<int>(yLabel.x), static_cast<int>(yLabel.y), 20, {117, 201, 154, 255});
            EndDrawing();

            if (screenshot && ++frames == 3) {
                Image frame = LoadImageFromScreen();
                screenshotSaved = ExportImage(frame, screenshot);
                UnloadImage(frame);
                break;
            }
        }
    }
    CloseWindow();
    return screenshotSaved ? 0 : 1;
}
