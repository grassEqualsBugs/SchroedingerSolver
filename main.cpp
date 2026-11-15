#include "include/ControlsWindow.hpp"
#include "include/Scene1D.hpp"
#include "include/raylib.h"

static int RunSimulation() {
    constexpr float extent = 8.f;
    constexpr double dt = 1.f / 1100;
    constexpr int steps = 30;

    ControlsWindow controls(extent);
    if (!controls.IsReady()) return 1;

    Scene1D scene(extent);
    auto& waveFunction = scene.AddWaveFunction();
    scene.ApplySettings(controls.GetSettings(), waveFunction);

    while (!WindowShouldClose() && !controls.ShouldClose()) {
        const auto actions = controls.Draw(scene.IsSimulationStarted());
        if (actions.settingsChanged) scene.ApplySettings(controls.GetSettings(), waveFunction);
        if (actions.start) scene.StartSimulation();
        if (actions.restart) scene.RestartSimulation();
        scene.Update(dt, steps);

        BeginDrawing();
        ClearBackground({20, 20, 20, 255});
        scene.Draw();
        EndDrawing();
    }
    return 0;
}

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 720, "Window");
    SetWindowMinSize(640, 400);
    SetTargetFPS(60);
    const int exitCode = RunSimulation();
    CloseWindow();
    return exitCode;
}
