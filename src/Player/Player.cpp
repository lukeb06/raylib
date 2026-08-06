#include "Player.hpp"
#include "raylib.h"
#include "raymath.h"
#include <cmath>

Player::Player(Vector3 position) : position(position) {
    Vector3 camPos = {position.x, position.y + 1.5f, position.z};

    camera = {.position = camPos,
              .target = (Vector3){camPos.x, camPos.y, camPos.z - 1.0f},
              .up = (Vector3){0.0f, 1.0f, 0.0f},
              .fovy = 90.0f,
              .projection = CAMERA_PERSPECTIVE};

    DisableCursor();
    isCursorLocked = true;
}

void Player::updateCamera() {
    // Toggle cursor lock with P
    if (IsKeyPressed(KEY_P)) {
        isCursorLocked = !isCursorLocked;
        if (isCursorLocked) {
            DisableCursor();
            inputWarmupFrames = 0;
        } else {
            EnableCursor();
        }
    }

    if (isCursorLocked) {
        Vector2 mouseDelta = GetMouseDelta();
        float sensitivity = 0.15f;

        // Suppress initial mouse jerk when re-locking cursor
        if ((mouseDelta.x != 0.0f || mouseDelta.y != 0.0f) &&
            inputWarmupFrames < 2) {
            mouseDelta = (Vector2){0.0f, 0.0f};
            inputWarmupFrames++;
        }

        // Update Yaw (horizontal look) and Pitch (vertical look)
        yaw += mouseDelta.x * sensitivity;
        pitch -= mouseDelta.y * sensitivity; // Inverted Y for standard FPS look

        // Clamp vertical look angle (prevent camera flipping)
        if (pitch > 89.0f)
            pitch = 89.0f;
        if (pitch < -89.0f)
            pitch = -89.0f;
    }

    // Calculate forward vector from Yaw and Pitch angles
    Vector3 forward;
    forward.x = cosf(DEG2RAD * yaw) * cosf(DEG2RAD * pitch);
    forward.y = sinf(DEG2RAD * pitch);
    forward.z = sinf(DEG2RAD * yaw) * cosf(DEG2RAD * pitch);
    forward = Vector3Normalize(forward);

    // Sync camera position to Player base position + Eye Height (1.5 units)
    camera.position = (Vector3){position.x, position.y + 1.5f, position.z};
    camera.target = Vector3Add(camera.position, forward);
}

void Player::update(PartManager &partManager) {
    float dt = GetFrameTime();

    // -------------------------------------------------------------------------
    // 1. Grounded & Vertical Physics
    // -------------------------------------------------------------------------
    Vector3 eyePos = {position.x, position.y + 1.5f, position.z};
    Ray downRay = {eyePos, (Vector3){0.0f, -1.0f, 0.0f}};
    RaycastInfo rc = partManager.getRayCollision(downRay);

    bool isGrounded = rc.hit && (rc.distance <= 1.5f);
    // bool isGrounded = rc.hit && (rc.distance <= 0.f);

    if (isGrounded) {
        if (vel.y < 0.0f)
            vel.y = 0.0f;

        if (IsKeyDown(KEY_SPACE)) {
            vel.y = 10.0f; // Instant jump impulse
            isGrounded = false;
        }
    } else {
        float gravity = 35.0f;
        vel.y -= gravity * dt;
    }

    // -------------------------------------------------------------------------
    // 2. Camera-Relative Input Direction
    // -------------------------------------------------------------------------
    // Flattened horizontal forward vector (X-Z plane)
    Vector3 forward = {cosf(DEG2RAD * yaw), 0.0f, sinf(DEG2RAD * yaw)};
    forward = Vector3Normalize(forward);

    // Perpendicular right vector
    Vector3 right = {-forward.z, 0.0f, forward.x};

    Vector3 inputDir = {0.0f, 0.0f, 0.0f};
    if (IsKeyDown(KEY_W))
        inputDir = Vector3Add(inputDir, forward);
    if (IsKeyDown(KEY_S))
        inputDir = Vector3Subtract(inputDir, forward);
    if (IsKeyDown(KEY_D))
        inputDir = Vector3Add(inputDir, right);
    if (IsKeyDown(KEY_A))
        inputDir = Vector3Subtract(inputDir, right);

    if (Vector3Length(inputDir) > 0.0f) {
        inputDir = Vector3Normalize(inputDir);
    }

    // -------------------------------------------------------------------------
    // 3. Horizontal Physics (Framerate-Independent Exponential Decay)
    // -------------------------------------------------------------------------
    Vector2 horizVel = {vel.x, vel.z};

    if (isGrounded) {
        float maxSpeed = defaultMoveSpeed;

        float accelRate = 20.0f;    // Acceleration responsiveness
        float frictionRate = 25.0f; // Ground friction responsiveness

        if (Vector3Length(inputDir) > 0.0f) {
            Vector2 targetVel = {inputDir.x * maxSpeed, inputDir.z * maxSpeed};

            // Exponential lerp formula: current + (target - current) * (1 -
            // exp(-rate * dt))
            float t = 1.0f - expf(-accelRate * dt);
            horizVel = Vector2Lerp(horizVel, targetVel, t);
        } else {
            // Exponential friction decay toward zero
            float t = 1.0f - expf(-frictionRate * dt);
            horizVel = Vector2Lerp(horizVel, (Vector2){0.0f, 0.0f}, t);
        }

        // Hard cap to prevent float accumulation from ever exceeding maxSpeed
        if (Vector2Length(horizVel) > maxSpeed) {
            horizVel = Vector2Scale(Vector2Normalize(horizVel), maxSpeed);
        }

    } else {
        // --- AIR PHYSICS ---
        float airAccelRate = 5.0f;
        float airDragRate = 4.0f;

        if (Vector3Length(inputDir) > 0.0f) {
            Vector2 targetVel = {inputDir.x * inAirMoveSpeed,
                                 inputDir.z * inAirMoveSpeed};
            float currentSpeed = Vector2Length(horizVel);

            if (currentSpeed > inAirMoveSpeed) {
                // Preserve sprint jump speed, gently bleed excess speed while
                // allowing air steering
                float tDrag = 1.0f - expf(-(airDragRate * 0.5f) * dt);
                horizVel = Vector2Lerp(horizVel, (Vector2){0.0f, 0.0f}, tDrag);

                Vector2 wishDir = {inputDir.x, inputDir.z};
                horizVel =
                    Vector2Add(horizVel, Vector2Scale(wishDir, 15.0f * dt));
            } else {
                float t = 1.0f - expf(-airAccelRate * dt);
                horizVel = Vector2Lerp(horizVel, targetVel, t);
            }
        } else {
            // Releasing WASD mid-air applies exponential air friction
            float t = 1.0f - expf(-airDragRate * dt);
            horizVel = Vector2Lerp(horizVel, (Vector2){0.0f, 0.0f}, t);
        }
    }

    // Write back horizontal velocity
    vel.x = horizVel.x;
    vel.z = horizVel.y;

    // -------------------------------------------------------------------------
    // 4. Update Position & Ground Collision Snap
    // -------------------------------------------------------------------------
    position.x += vel.x * dt;
    position.y += vel.y * dt;
    position.z += vel.z * dt;

    // Snap to terrain if grounded
    if (position.y < rc.point.y && rc.hit) {
        float floorY = rc.point.y;
        if (position.y < floorY) {
            position.y = floorY;
        }
    }

    // 5. Update camera position and orientation
    updateCamera();
}
