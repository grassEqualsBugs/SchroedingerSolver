#include "include/SimulationControls.hpp"

void SimulationControls::Draw(Font font) const {
    const Color color = {230, 230, 230, 255};
    constexpr float padding = 20.0f;
    constexpr float fontSize = 12.0f;
    const char* prompt = simulationStarted ? "Press R to Restart"
                                          : "Press Space to Start Simulation";
    DrawTextEx(font, prompt, {padding, padding}, fontSize, 0.0f, color);

    const char* fps = TextFormat("%d", GetFPS());
    float fpsWidth = MeasureTextEx(font, fps, fontSize, 0.0f).x;
    DrawTextEx(font, fps, {GetScreenWidth() - padding - fpsWidth, padding},
               fontSize, 0.0f, color);
}
