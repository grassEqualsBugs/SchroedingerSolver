#include "include/ControlsWindow.hpp"
#include "include/Scene1D.hpp"
#include "include/Scene2D.hpp"
#include "include/raylib.h"

static int RunSimulation() {
    constexpr double dt = 1.f / 2500;
    constexpr int steps = 150;

    ControlsWindow controls(defaultExtent);
    if (!controls.IsReady()) return 1;

    Scene1D scene1D(defaultExtent);
    Scene2D scene2D(defaultExtent);
    auto& wave1D = scene1D.AddWaveFunction();
    auto& wave2D = scene2D.AddWaveFunction();
    scene1D.ApplySettings(controls.GetSettings(), wave1D);
    scene2D.ApplySettings(controls.GetSettings2D(), wave2D);

    while (!WindowShouldClose() && !controls.ShouldClose()) {
        bool started = controls.Is2D() ? scene2D.IsSimulationStarted() : scene1D.IsSimulationStarted();
        bool paused = controls.Is2D() ? scene2D.IsPaused() : scene1D.IsPaused();
        bool hasWave = controls.Is2D() ? wave2D.HasWave():wave1D.HasWave();
        const auto actions = controls.Draw(started, paused, hasWave);
        auto update = [&](auto& scene, auto& wave, const auto& settings) {
            if (actions.settingsChanged) scene.ApplySettings(settings, wave);
            if (actions.start) scene.StartSimulation();
            if (actions.togglePause) scene.TogglePause();
            if (actions.restart) scene.RestartSimulation();
            scene.Update(dt, steps);
        };

        if (controls.Is2D()) {
            const auto& settings = controls.GetSettings2D();
            update(scene2D, wave2D, settings);
        } else {
            update(scene1D, wave1D, controls.GetSettings());
        }

        BeginDrawing();
        ClearBackground({20, 20, 20, 255});
        if (controls.Is2D()) scene2D.Draw(controls.DisplayAveragePosition());
        else scene1D.Draw(controls.DisplayAveragePosition());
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
