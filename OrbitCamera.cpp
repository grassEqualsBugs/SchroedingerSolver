#include "include/OrbitCamera.hpp"
#include "include/raymath.h"
#include <algorithm>
#include <cmath>

Camera3D OrbitCamera::GetCamera() const {
    Vector3 offset = {
        distance * std::cos(pitch) * std::sin(yaw),
        -distance * std::cos(pitch) * std::cos(yaw),
        distance * std::sin(pitch)
    };
    return {Vector3Add(target, offset), target, {0.0f, 0.0f, 1.0f},
            45.0f, CAMERA_PERSPECTIVE};
}

void OrbitCamera::Update() {
    if (IsKeyPressed(KEY_R)) *this = OrbitCamera{};
    if (IsKeyPressed(KEY_T)) {
        yaw = 0.0f;
        pitch = PI / 2.0f - 0.001f;
    }

    Vector2 delta = GetMouseDelta();
    bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    bool pan = IsMouseButtonDown(MOUSE_BUTTON_MIDDLE) ||
               IsMouseButtonDown(MOUSE_BUTTON_RIGHT) ||
               (shift && IsMouseButtonDown(MOUSE_BUTTON_LEFT));

    if (pan) {
        Camera3D camera = GetCamera();
        Vector3 forward = Vector3Normalize(Vector3Subtract(target, camera.position));
        Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, camera.up));
        Vector3 up = Vector3CrossProduct(right, forward);
        float scale = 2.0f * distance * std::tan(camera.fovy * DEG2RAD / 2.0f) /
                      std::max(GetScreenHeight(), 1);
        target = Vector3Add(target, Vector3Scale(right, -delta.x * scale));
        target = Vector3Add(target, Vector3Scale(up, delta.y * scale));
    } else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        yaw -= delta.x * 0.006f;
        pitch = std::clamp(pitch + delta.y * 0.006f, 0.05f, PI / 2.0f - 0.001f);
    }

    distance = std::clamp(distance * std::exp(-GetMouseWheelMove() * 0.12f),
                          2.0f, 80.0f);
}
