#include "include/raylib.h"
#include "include/Scene1D.hpp"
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

        Scene1D scene(extent, 12.f);
        scene.AddWaveFunction().InitializeGaussian(0.9, -2., 3.);
        scene.SetFreePotential();

        while (!WindowShouldClose()) {
        	for (int i = 0; i < 30; i++) {
        		scene.Update(1.f/1100);
         	}

            BeginDrawing();
            ClearBackground({20, 20, 20, 255});
            scene.Draw();
            EndDrawing();
        }

    }
    CloseWindow();
}
