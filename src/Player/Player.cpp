#include "Player.hpp"
#include "raylib.h"

Player::Player(Vector3 position) : position(position) {
    Vector3 camPos = {position.x, position.y + 1.5f, position.z};
    Vector3 camTarget = {camPos.x, camPos.y, camPos.z - 10.f};

    camera = {.position = camPos,
              .target = camTarget,
              .up = (Vector3){0.0f, 1.0f, 0.0f},
              .fovy = 90.0f,
              .projection = CAMERA_PERSPECTIVE};

    DisableCursor();
}

void Player::updateCamera() {
    if (IsKeyPressed(KEY_P)) {
        if (isCursorLocked) {
            EnableCursor();
            isCursorLocked = false;
            inputWarmupFrames = 0;
        } else {
            DisableCursor();
            isCursorLocked = true;
        }
    }

    Vector3 rotation = {0.f, 0.f, 0.f};

    if (isCursorLocked) {
        float moveSpeed = 5.f;

        if (IsKeyDown(KEY_W))
            camMovement.x += moveSpeed * GetFrameTime();
        if (IsKeyDown(KEY_S))
            camMovement.x -= moveSpeed * GetFrameTime();
        if (IsKeyDown(KEY_D))
            camMovement.y += moveSpeed * GetFrameTime();
        if (IsKeyDown(KEY_A))
            camMovement.y -= moveSpeed * GetFrameTime();

        Vector2 mouseDelta = GetMouseDelta();
        float sensitivity = 4.f;

        if ((mouseDelta.x > 0 || mouseDelta.y > 0) && inputWarmupFrames < 2) {
            mouseDelta = (Vector2){0.0f, 0.0f};
            inputWarmupFrames++;
        }

        rotation = {mouseDelta.x * sensitivity * GetFrameTime(),
                    mouseDelta.y * sensitivity * GetFrameTime(), 0.f};
    }

    UpdateCameraPro(&camera, camMovement, rotation, 0.0f);
    position.x = camera.position.x;
    position.y = camera.position.y - 1.5f;
    position.z = camera.position.z;

    camMovement = {0.f, 0.f, 0.f};
}

void Player::update(PartManager &partManager) {
    Ray downRay = Ray{camera.position, Vector3{0.f, -1.f, 0.f}};

    RaycastInfo rc = partManager.getRayCollision(downRay);

    if (!rc.hit || rc.distance > 1.5f) {
        // camMovement.z -= 2.f * GetFrameTime();
        yAccel -= 0.98f * GetFrameTime();
    } else {
        yAccel = 0.f;
        yVel = 0.f;
    }

    if (IsKeyDown(KEY_SPACE)) {
        if (rc.hit && rc.distance <= 1.5f) {
            yVel += 5.f * GetFrameTime();
        }
    }

    yVel += yAccel * GetFrameTime();

    camMovement.z = yVel;

    if (rc.hit) {
        if (camera.position.y + camMovement.z < rc.point.y + 1.5f) {
            camMovement.z = (rc.point.y + 1.5f) - camera.position.y;
        }
    }

    // if (rc.hit && rc.distance < 1.f) {
    //     Vector3 movement = {0.f, 0.f, 1.f - rc.distance};
    //     Vector3 rotation = {0.f, 0.f, 0.f};
    //     UpdateCameraPro(&camera, movement, rotation, 0.0f);
    // }

    updateCamera();
}
