#pragma once

#include "../Part/Part.hpp"
#include "../RaycastInfo/RaycastInfo.hpp"
#include "raylib.h"

#include <vector>

using namespace std;

struct PartManager {
    vector<Part> parts;

    PartManager();

    void addPart(Part part);
    RaycastInfo getRayCollision(Ray ray);

    void draw();
    void unload();
};
