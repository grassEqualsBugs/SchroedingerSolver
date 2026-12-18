#pragma once

#include "SimulationSettings2D.hpp"

struct GLFWwindow;

class ControlsWindow {
public:
    struct Actions {
        bool settingsChanged = false;
        bool start = false;
        bool togglePause = false;
        bool restart = false;
    };

    explicit ControlsWindow(float extent);
    ~ControlsWindow();
    ControlsWindow(const ControlsWindow&) = delete;
    ControlsWindow& operator=(const ControlsWindow&) = delete;

    bool IsReady() const { return rendererReady; }
    bool ShouldClose() const;
    Actions Draw(bool simulationStarted, bool paused, bool hasWave);
    bool DisplayAveragePosition() const { return displayAveragePosition; }
    bool Is2D() const { return is2D; }
    const SimulationSettings2D& GetSettings2D() const { return settings2D; }
    const SimulationSettings1D& GetSettings() const { return settings1D; }

private:
    float extent;
    bool displayAveragePosition = false;
    bool is2D = true;
    int selected1D = 0, selected2D = 0;
    SimulationSettings1D settings1D;
    SimulationSettings2D settings2D;
    GLFWwindow* simulationWindow = nullptr;
    GLFWwindow* window = nullptr;
    bool contextReady = false;
    bool platformReady = false;
    bool rendererReady = false;
};
