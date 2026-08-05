#pragma once

#include <raylib.h>
#include <string>

using namespace std;

struct Part {
    Vector3 position;
    Vector3 size;
    Color color;
    string textureName;
    BoundingBox boundingBox;

    Texture2D texture;
    Model model;

    Part(Vector3 position = {0.f, 0.f, 0.f}, Vector3 size = {4.f, 1.f, 2.f},
         Color color = WHITE, string textureName = "default");

    void draw();
    void unload();
};
