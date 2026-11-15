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
    settings.box = {-extent, extent};
    settings.well.width = extent;
    settings.barrier.width = extent / 8.0;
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
    ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                 ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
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
    input("Packet center", "##center", settings.center, 0.1,
          settings.potential == PotentialType::Box ? settings.box.left : -extent,
          settings.potential == PotentialType::Box ? settings.box.right : extent);
    input("Initial momentum", "##momentum", settings.momentum, 0.1, -100.0, 100.0);
    ImGui::TextUnformatted("Potential");
    const char* potentials[] = {"Particle in a box", "Harmonic oscillator",
                                "Finite square well", "Finite barrier (tunneling)"};
    int selected = static_cast<int>(settings.potential);
    if (ImGui::Combo("##potential", &selected, potentials, IM_ARRAYSIZE(potentials))) {
        settings.potential = static_cast<PotentialType>(selected);
        actions.settingsChanged = true;
    }
    const char* description = "";
    switch (settings.potential) {
    case PotentialType::Box: {
        auto& bounds = settings.box;
        if (ImGui::BeginTable("##bounds", 2, ImGuiTableFlags_SizingStretchSame)) {
            ImGui::TableNextColumn();
            ImGui::PushItemWidth(-1);
            input("Left bound", "##left", bounds.left, 0.1, -extent, bounds.right - 0.1);
            ImGui::PopItemWidth();
            ImGui::TableNextColumn();
            ImGui::PushItemWidth(-1);
            input("Right bound", "##right", bounds.right, 0.1, bounds.left + 0.1, extent);
            ImGui::PopItemWidth();
            ImGui::EndTable();
        }
        const double center = std::clamp(settings.center, settings.box.left, settings.box.right);
        actions.settingsChanged |= center != settings.center;
        settings.center = center;
        description = TextFormat("V = 0 for %g < x < %g; V = \u221e outside",
                                 settings.box.left, settings.box.right);
        break;
    }
    case PotentialType::Harmonic:
        input("Strength", "##strength", settings.harmonicStrength, 0.1, 0.0, 1000.0);
        description = TextFormat("V(x) = %g x^2 / 2", settings.harmonicStrength);
        break;
    case PotentialType::SquareWell:
    case PotentialType::Barrier: {
        const bool isWell = settings.potential == PotentialType::SquareWell;
        auto& potential = isWell ? settings.well : settings.barrier;
        const double centerLimit = extent - potential.width / 2.0;
        input("Potential center", "##potentialCenter", potential.center, 0.1, -centerLimit, centerLimit);
        const double maxWidth = 2.0 * (extent - std::abs(potential.center));
        input("Width", "##width", potential.width, 0.1, 0.1, std::max(0.1, maxWidth));
        input(isWell ? "Well height" : "Barrier height", "##height", potential.height, 1.0, 0.0, 1000.0);
        const double left = potential.center - potential.width / 2.0;
        const double right = potential.center + potential.width / 2.0;
        description = isWell
            ? TextFormat("V = 0 for %g < x < %g; V = %g outside", left, right, potential.height)
            : TextFormat("V = %g for %g < x < %g; V = 0 outside", potential.height, left, right);
        break;
    }
    }
    ImGui::PopItemWidth();
    ImGui::EndDisabled();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("%s", description);
    ImGui::PopTextWrapPos();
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
    const ImGuiStyle& style = ImGui::GetStyle();
    const int contentHeight = static_cast<int>(std::ceil(
        ImGui::GetCursorPosY() - style.ItemSpacing.y + style.WindowPadding.y));
    ImGui::End();
    ImGui::Render();
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glClearColor(0.f, 0.f, 0.f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
    int windowWidth, windowHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    const int desiredHeight = std::max(240, contentHeight);
    if (windowHeight != desiredHeight && !glfwGetWindowAttrib(window, GLFW_ICONIFIED)) {
        glfwSetWindowSize(window, windowWidth, desiredHeight);
    }
    glfwMakeContextCurrent(simulationWindow);
    return actions;
}
