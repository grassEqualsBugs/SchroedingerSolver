#include "include/raylib.h"
#include "include/Scene1D.hpp"
#include "include/ControlsWindow.hpp"

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const char* WINDOW_TITLE = "Window";
constexpr float extent = 8.f;

int main() {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetWindowMinSize(640, 400);
    SetTargetFPS(60);
    int exitCode = 0;
    {
        ControlsWindow controls(extent);
        if (!controls.IsReady()) {
            exitCode = 1;
        } else {
            Scene1D scene(extent, 12.f);
            WaveFunction1D& waveFunction = scene.AddWaveFunction();
            auto applySettings = [&]{
                const SimulationSettings& settings = controls.GetSettings();
                waveFunction.InitializeGaussian(settings.sigma, settings.center, settings.momentum);
                switch (settings.potential) {
                case PotentialType::Free:
                    scene.SetFreePotential();
                    break;
                case PotentialType::Harmonic:
                    scene.SetHarmonicPotential(0.0, 1.0);
                    break;
                case PotentialType::SquareWell:
                    scene.SetSquareWellPotential(0.0, extent, 20.0);
                    break;
                }
            };
            applySettings();

            while (!WindowShouldClose() && !controls.ShouldClose()) {
                ControlsWindow::Actions actions = controls.Draw(scene.IsSimulationStarted());
                if (actions.settingsChanged) applySettings();
                if (actions.start) scene.StartSimulation();
                if (actions.restart) scene.RestartSimulation();
                for (int i = 0; i < 30; i++) scene.Update(1.f / 1100);

                BeginDrawing();
                ClearBackground({20, 20, 20, 255});
                scene.Draw();
                EndDrawing();
            }
        }
    }
    CloseWindow();
    return exitCode;
}
