#pragma once

#include "../PartManager/PartManager.hpp"
#include <raylib.h>

struct Player {
    Vector3 position;

    float defaultMoveSpeed = 5.f;
    float inAirMoveSpeed = 5.f;
    float moveSpeed = defaultMoveSpeed;
    float yAccel = 0.f;
    Vector3 accel = {0.f, 0.f, 0.f};
    Vector3 vel = {0.f, 0.f, 0.f};
    float yVel = 0.f;
    Vector3 camMovement = {0.f, 0.f, 0.f};
    float yaw = -90.0f;
    float pitch = 0.0f;

    Camera3D camera;

    bool isCursorLocked = true;
    int inputWarmupFrames = 0;

    Player(Vector3 position = {0.f, 0.f, 0.f});

    void updateCamera();
    void update(PartManager &partManager);
};
