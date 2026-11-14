#define GL_SILENCE_DEPRECATION
#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "include/ControlsWindow.hpp"
#include "include/raylib.h"
#include <algorithm>
#include <cmath>

ControlsWindow::ControlsWindow(float extent) : extent(extent) {
    simulationWindow = glfwGetCurrentContext();
    if (!simulationWindow) return;

    glfwDefaultWindowHints();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
    constexpr int controlsWidth = 320;
    constexpr int controlsHeight = 240;
    window = glfwCreateWindow(controlsWidth, controlsHeight, "Controls", nullptr, nullptr);
    if (!window) {
        TraceLog(LOG_ERROR, "Could not create the controls window");
        return;
    }
    glfwSetWindowSizeLimits(window, 300, 240, GLFW_DONT_CARE, GLFW_DONT_CARE);
    int x, y, width, height;
    glfwGetWindowPos(simulationWindow, &x, &y);
    glfwGetWindowSize(simulationWindow, &width, &height);
    int workX, workY, workWidth, workHeight;
    glfwGetMonitorWorkarea(glfwGetPrimaryMonitor(), &workX, &workY, &workWidth, &workHeight);
    glfwSetWindowPos(window, std::clamp(x + width + 12, workX, workX + std::max(0, workWidth - controlsWidth)),
                     std::clamp(y, workY, workY + std::max(0, workHeight - controlsHeight)));
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    contextReady = true;
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    float scaleX, scaleY;
    glfwGetWindowContentScale(window, &scaleX, &scaleY);
    static constexpr ImWchar glyphRanges[] = {0x0020, 0x00ff, 0x221e, 0x221e, 0};
    ImFontConfig font;
    font.SizePixels = 12.0f * scaleX;
    if (!io.Fonts->AddFontFromFileTTF(
            TextFormat("%sassets/fonts/DejaVuSans.ttf", GetApplicationDirectory()),
            font.SizePixels, nullptr, glyphRanges)) {
        io.Fonts->AddFontDefault(&font);
    }
    io.FontGlobalScale = 1.0f / scaleX;
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowPadding = ImVec2(14, 12);
    style.ItemSpacing = ImVec2(7, 6);
    style.FramePadding = ImVec2(6, 3);
    style.FrameRounding = 3.0f;
    style.DisabledAlpha = 0.4f;
    platformReady = ImGui_ImplGlfw_InitForOpenGL(window, true);
    if (platformReady) rendererReady = ImGui_ImplOpenGL3_Init("#version 330");
    if (!rendererReady) TraceLog(LOG_ERROR, "Could not initialize Dear ImGui");
    glfwMakeContextCurrent(simulationWindow);
}

ControlsWindow::~ControlsWindow() {
    if (!window) return;
    glfwMakeContextCurrent(window);
    if (rendererReady) ImGui_ImplOpenGL3_Shutdown();
    if (platformReady) ImGui_ImplGlfw_Shutdown();
    if (contextReady) ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwMakeContextCurrent(simulationWindow);
}

bool ControlsWindow::ShouldClose() const {
    return !window || glfwWindowShouldClose(window);
}

ControlsWindow::Actions ControlsWindow::Draw(bool simulationStarted) {
    Actions actions;
    glfwMakeContextCurrent(window);
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::BeginDisabled(simulationStarted);
    ImGui::PushItemWidth(-1);
    auto input = [&](const char* label, const char* id, double& value, double step, double minimum, double maximum) {
        ImGui::TextUnformatted(label);
        double previous = value;
        if (!ImGui::InputDouble(id, &value, step, step * 10.0, "%.3f")) return;
        value = std::isfinite(value) ? std::clamp(value, minimum, maximum) : previous;
        actions.settingsChanged |= value != previous;
    };
    input("Sigma", "##sigma", settings.sigma, 0.1, 0.01, extent * 2.0);
    input("Center", "##center", settings.center, 0.1, -extent, extent);
    input("Initial momentum", "##momentum", settings.momentum, 0.1, -100.0, 100.0);
    ImGui::TextUnformatted("Potential");
    const char* potentials[] = {"Particle in a box",
                                "Harmonic oscillator", "Finite square well"};
    int selected = static_cast<int>(settings.potential);
    if (ImGui::Combo("##potential", &selected, potentials, 3)) {
        settings.potential = static_cast<PotentialType>(selected);
        actions.settingsChanged = true;
    }
    ImGui::PopItemWidth();
    ImGui::EndDisabled();

    switch (settings.potential) {
    case PotentialType::Free:
        ImGui::TextDisabled("V = 0 for |x| < %.0f, V = \u221e outside", extent);
        break;
    case PotentialType::Harmonic:
        ImGui::TextDisabled("V(x) = x^2 / 2");
        break;
    case PotentialType::SquareWell:
        ImGui::TextDisabled("V = 0 for |x| < %.0f, V = 20 outside", extent / 2.0f);
        break;
    }
    ImGui::Separator();
    if (simulationStarted) {
        actions.restart = ImGui::Button("Restart / Edit", ImVec2(-1, 0));
    } else {
        actions.start = ImGui::Button("Start Simulation", ImVec2(-1, 0));
    }
    if (!ImGui::GetIO().WantTextInput && !ImGui::IsAnyItemActive()) {
        actions.start |= !simulationStarted && ImGui::IsKeyPressed(ImGuiKey_Space, false);
        actions.restart |= simulationStarted && ImGui::IsKeyPressed(ImGuiKey_R, false);
    }
    ImGui::End();
    ImGui::Render();
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glClearColor(0.f, 0.f, 0.f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
    glfwMakeContextCurrent(simulationWindow);
    return actions;
}
