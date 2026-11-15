#pragma once

#include "SimulationSettings1D.hpp"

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
    const SimulationSettings1D& GetSettings() const { return settings; }

private:
    float extent;
    SimulationSettings1D settings;
    GLFWwindow* simulationWindow = nullptr;
    GLFWwindow* window = nullptr;
    bool contextReady = false;
    bool platformReady = false;
    bool rendererReady = false;
};
