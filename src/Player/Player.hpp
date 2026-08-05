#pragma once

#include "../PartManager/PartManager.hpp"
#include <raylib.h>

struct Player {
    Vector3 position;

    float yAccel = 0.f;
    float yVel = 0.f;
    Vector3 camMovement = {0.f, 0.f, 0.f};

    Camera3D camera;

    bool isCursorLocked = true;
    int inputWarmupFrames = 0;

    Player(Vector3 position = {0.f, 0.f, 0.f});

    void updateCamera();
    void update(PartManager &partManager);
};
