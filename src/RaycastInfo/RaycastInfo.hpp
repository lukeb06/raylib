#pragma once

#include "../Part/Part.hpp"
#include <raylib.h>

struct RaycastInfo {
    bool hit;
    float distance;
    Vector3 point;
    Vector3 normal;
    Part *part;
};
