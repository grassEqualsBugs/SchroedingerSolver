#pragma once

struct GLFWwindow;

enum class PotentialType { Free, Harmonic, SquareWell };

struct SimulationSettings {
    double sigma = 1.0;
    double center = 0.0;
    double momentum = 0.0;
    PotentialType potential = PotentialType::Free;
};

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
    const SimulationSettings& GetSettings() const { return settings; }

private:
    float extent;
    SimulationSettings settings;
    GLFWwindow* simulationWindow = nullptr;
    GLFWwindow* window = nullptr;
    bool contextReady = false;
    bool platformReady = false;
    bool rendererReady = false;
};
