#pragma once

#include "raylib.h"

class OrbitCamera {
public:
    Camera3D GetCamera() const;
    void Update();

private:
    Vector3 target = {0.0f, 0.0f, 0.0f};
    float yaw = -0.8f;
    float pitch = 0.85f;
    float distance = 20.0f;
};
