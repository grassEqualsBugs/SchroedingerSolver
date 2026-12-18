#define GL_SILENCE_DEPRECATION
#define GLFW_INCLUDE_GLCOREARB
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "include/ControlsWindow.hpp"
#include "include/raylib.h"
#include <algorithm>
#include <cfloat>
#include <cmath>

// all controls stuff (this and ControlsWindow.hpp) is written by claude btw
// im not tryna learn DearImGUI...
ControlsWindow::ControlsWindow(float extent)
    : extent(extent), settings1D(extent), settings2D(extent) {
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

static bool EditPacketList(std::vector<Gaussian>& packets, int& selected) {
    ImGui::Separator();
    ImGui::SetNextItemWidth(-125);
    int count = static_cast<int>(packets.size());
    if (ImGui::BeginCombo("##packet", TextFormat("Packet %d of %d", selected+1, count))) {
        for(int i=0; i<count; i++) {
            if (ImGui::Selectable(TextFormat("Packet %d", i+1), selected==i)) selected = i;
            if (selected==i) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    bool add = ImGui::Button("Add", ImVec2(45,0));
    ImGui::SameLine();
    ImGui::BeginDisabled(count==1);
    bool remove = ImGui::Button("Remove", ImVec2(-1, 0));
    ImGui::EndDisabled();
    if (add) {
        packets.emplace_back();
        selected = count;
    } else if (remove) {
        packets.erase(packets.begin()+selected);
        selected = std::min(selected, count-2);
    }
    return add || remove;
}

ControlsWindow::Actions ControlsWindow::Draw(bool simulationStarted, bool paused, bool hasWave) {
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
    auto input = [&](const char* label, const char* id, double& value, double step,
                     double minimum, double maximum, const char* format = "%.3f") {
        ImGui::TextUnformatted(label);
        ImGui::SetNextItemWidth(-1);
        double previous = value;
        if (!ImGui::InputDouble(id, &value, step, step*10.0, format)) return;
        value = std::isfinite(value) ? std::clamp(value, minimum, maximum) : previous;
        actions.settingsChanged |= value != previous;
    };
    if (ImGui::RadioButton("1D", !is2D)) is2D = false;
    ImGui::SameLine();
    if (ImGui::RadioButton("2D", is2D)) is2D = true;

    auto& settings = is2D ? settings2D.x : settings1D;
    const double left = settings.potential == PotentialType::Box ? settings.box.left : -extent;
    const double right = settings.potential == PotentialType::Box ? settings.box.right : extent;
    int& current = is2D ? selected2D : selected1D;
    actions.settingsChanged = EditPacketList(settings.packets, current);
    auto& packet = settings.packets[current];
    if (ImGui::BeginTable("##packetFields", 2, ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableNextColumn();
        input(is2D ? "Center X" : "Center", "##center", packet.centerX, 0.1, left, right);
        if (is2D) {
            ImGui::TableNextColumn();
            input("Center Y", "##centerY", packet.centerY, 0.1, left, right);
        }
        ImGui::TableNextColumn();
        input(is2D ? "Momentum X" : "Momentum", "##momentum", packet.momentumX, 0.1, -100, 100);
        if (is2D) {
            ImGui::TableNextColumn();
            input("Momentum Y", "##momentumY", packet.momentumY, 0.1, -100, 100);
        }
        ImGui::TableNextColumn();
        input("Sigma", "##sigma", packet.sigma, 0.1, 0.01, extent*2);
        ImGui::TableNextColumn();
        input("Amplitude", "##amplitude", packet.amplitude, 0.1, 0, 100);
        ImGui::EndTable();
    }
    input("Phase (rad)", "##phase", packet.phase, 0.1, -DBL_MAX, DBL_MAX, "%.15g");
    ImGui::Separator();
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
        const double minWidth = is2D ? extent / 32.0 : 0.1;
        if (ImGui::BeginTable("##bounds", 2, ImGuiTableFlags_SizingStretchSame)) {
            ImGui::TableNextColumn();
            input(is2D ? "Lower (X, Y)" : "Left bound", "##left", bounds.left, 0.1, -extent, bounds.right-minWidth);
            ImGui::TableNextColumn();
            input(is2D ? "Upper (X, Y)" : "Right bound", "##right", bounds.right, 0.1, bounds.left+minWidth, extent);
            ImGui::EndTable();
        }
        for (auto& p : settings.packets) {
            p.centerX = std::clamp(p.centerX, bounds.left, bounds.right);
            if (is2D) p.centerY = std::clamp(p.centerY, bounds.left, bounds.right);
        }
        description = TextFormat(is2D ? "V = 0 inside the square (%g, %g) on each axis"
                                      : "V = 0 for %g < x < %g; V = \u221e outside",
                                 settings.box.left, settings.box.right);
        break;
    }
    case PotentialType::Harmonic:
        input("Strength", "##strength", settings.harmonicStrength, 0.1, 0.0, 1000.0);
        description = TextFormat(is2D ? "V(x,y) = %g (x^2 + y^2) / 2" : "V(x) = %g x^2 / 2", settings.harmonicStrength);
        break;
    case PotentialType::SquareWell:
    case PotentialType::Barrier: {
        const bool isWell = settings.potential == PotentialType::SquareWell;
        auto& potential = isWell ? settings.well : settings.barrier;
        const double centerLimit = extent - potential.width / 2.0;
        input(is2D ? "Potential center X" : "Potential center", "##potentialCenter", potential.center, 0.1, -centerLimit, centerLimit);
        double maxOffset = std::abs(potential.center);
        if (is2D && isWell) {
            input("Potential center Y", "##potentialY", settings2D.wellCenterY, 0.1, -centerLimit, centerLimit);
            maxOffset = std::max(maxOffset, std::abs(settings2D.wellCenterY));
        } else if (is2D) {
            input("Potential center Y", "##barrierY", settings2D.barrierCenterY, 0.1, -extent, extent);
        }
        const double maxWidth = 2.0 * (extent - maxOffset);
        input(is2D && !isWell ? "Width X" : "Width", "##width", potential.width, 0.1, 0.1, std::max(0.1, maxWidth));
        if (is2D && !isWell) input("Width Y", "##widthY", settings2D.barrierWidthY, 0.1, 0.1, 2.0 * extent);
        input(isWell ? "Well height" : "Barrier height", "##height", potential.height, 1.0, 0.0, 1000.0);
        const double left = potential.center - potential.width / 2.0;
        const double right = potential.center + potential.width / 2.0;
        description = isWell
            ? TextFormat("V = 0 for %g < x < %g; V = %g outside", left, right, potential.height)
            : TextFormat("V = %g for %g < x < %g; V = 0 outside", potential.height, left, right);
        if (is2D && isWell) description = TextFormat("V = 0 inside the square, V = %g outside", potential.height);
        if (is2D && !isWell) description = TextFormat("V = %g inside the rectangle, V = 0 outside", potential.height);
        break;
    }
    }
    ImGui::PopItemWidth();
    ImGui::EndDisabled();
    ImGui::Checkbox("Display average position", &displayAveragePosition);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("%s", description);
    ImGui::PopTextWrapPos();
    ImGui::Separator();
    if (simulationStarted) {
        actions.togglePause = ImGui::Button(paused ? "Resume (Space)" : "Pause (Space)", ImVec2(-1, 0));
        actions.restart = ImGui::Button("Restart / Edit", ImVec2(-1, 0));
    } else {
        if (!hasWave) ImGui::TextUnformatted("Zero wave function");
        ImGui::BeginDisabled(!hasWave);
        actions.start = ImGui::Button("Start Simulation", ImVec2(-1, 0));
        ImGui::EndDisabled();
    }
    if (!ImGui::GetIO().WantTextInput && !ImGui::IsAnyItemActive()) {
        if (ImGui::Shortcut(ImGuiKey_Space)) {
            if (simulationStarted) actions.togglePause = true;
            else actions.start = hasWave;
        }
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
