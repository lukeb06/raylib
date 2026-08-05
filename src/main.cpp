#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include <vector>

#include "Part/Part.hpp"
#include "PartManager/PartManager.hpp"
#include "Player/Player.hpp"
#include "RaycastInfo/RaycastInfo.hpp"

using namespace std;

int main(void) {
    InitWindow(1280, 960, "Game");

    // SetTargetFPS(60);

    SetWindowState(FLAG_WINDOW_RESIZABLE);
    // ToggleBorderlessWindowed();

    Player player({0.f, 5.5f, 0.f});

    PartManager partManager;

    Color GRASS = ColorFromHSV(120.f, 0.3f, 0.7f);

    Part part1({0.f, -0.5f, 0.f}, {15.f, 1.f, 15.f}, GRASS, "grass");
    partManager.addPart(part1);

    Part part2({0.f, 1.f, -5.f}, {1.f, 2.f, 1.f}, WHITE);
    partManager.addPart(part2);

    Part part3({2.f, 0.5f, -5.f}, {1.f, 1.f, 1.f}, WHITE);
    partManager.addPart(part3);

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground(SKYBLUE);
        BeginMode3D(player.camera);
        player.update(partManager);

        float frameTime = GetFrameTime();
        printf("Frame time: %f\n", frameTime);

        partManager.draw();

        EndMode3D();

        EndDrawing();
    }

    partManager.unload();
    CloseWindow();
    return 0;
}
