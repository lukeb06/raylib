#include <math.h>
#include <raylib.h>
#include <stdio.h>

int main(void) {
    InitWindow(800, 600, "Game");
    SetTargetFPS(60);

    SetWindowState(FLAG_WINDOW_RESIZABLE);
    // ToggleBorderlessWindowed();

    Camera3D camera = {.position = (Vector3){0.0f, 10.0f, 10.0f},
                       .target = (Vector3){0.0f, 0.0f, 0.0f},
                       .up = (Vector3){0.0f, 1.0f, 0.0f},
                       .fovy = 45.0f,
                       .projection = CAMERA_PERSPECTIVE};

    while (!WindowShouldClose()) {
        UpdateCamera(&camera, CAMERA_ORBITAL);

        BeginDrawing();

        ClearBackground(SKYBLUE);
        BeginMode3D(camera);

        DrawCubeV((Vector3){0.f, 0.f, 0.f}, (Vector3){4.f, 1.f, 2.f}, RED);
        DrawCubeWiresV((Vector3){0.f, 0.f, 0.f}, (Vector3){4.f, 1.f, 2.f},
                       BLACK);

        EndMode3D();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
