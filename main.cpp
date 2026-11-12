#include "include/raylib.h"
#include "include/Scene2D.hpp"
#include <cstring>

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Window";
constexpr float extent = 8.f;

int main() {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetWindowMinSize(640, 400);
    SetTargetFPS(60);
    bool screenshotSaved = true;
    {
        Scene2D scene(extent);
        scene.AddWaveFunction().InitializeGaussian(0.9);
        scene.AddWaveFunction().InitializeGaussian(0.9, {2, 0});
        int frames = 0;

        while (!WindowShouldClose()) {
            scene.Update();

            BeginDrawing();
            ClearBackground({20, 20, 20, 255});
            scene.Draw();
            EndDrawing();
        }
    }
    CloseWindow();
}
