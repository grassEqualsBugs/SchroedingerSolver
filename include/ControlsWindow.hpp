#pragma once

#include "SimulationSettings2D.hpp"

struct GLFWwindow;

class ControlsWindow {
public:
    struct Actions {
        bool settingsChanged = false;
        bool start = false;
        bool restart = false;
    };

    explicit ControlsWindow(float extent);
    ~ControlsWindow();
    ControlsWindow(const ControlsWindow&) = delete;
    ControlsWindow& operator=(const ControlsWindow&) = delete;

    bool IsReady() const { return rendererReady; }
    bool ShouldClose() const;
    Actions Draw(bool simulationStarted);
    bool Is2D() const { return is2D; }
    const SimulationSettings2D& GetSettings2D() const { return settings2D; }
    const SimulationSettings1D& GetSettings() const { return settings1D; }

private:
    float extent;
    bool is2D = false;
    SimulationSettings1D settings1D;
    SimulationSettings2D settings2D;
    GLFWwindow* simulationWindow = nullptr;
    GLFWwindow* window = nullptr;
    bool contextReady = false;
    bool platformReady = false;
    bool rendererReady = false;
};
