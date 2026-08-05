#include "PartManager.hpp"
#include "../RaycastInfo/RaycastInfo.hpp"
#include <raylib.h>

#include <limits>

PartManager::PartManager() {}

void PartManager::addPart(Part part) { parts.push_back(part); }

RaycastInfo PartManager::getRayCollision(Ray ray) {
    RaycastInfo closestHit = {
        false, 0.f, {0.f, 0.f, 0.f}, {0.f, 0.f, 0.f}, nullptr};
    float closestHitDistance = numeric_limits<float>::max();

    for (Part &part : parts) {
        RayCollision rc = GetRayCollisionBox(ray, part.boundingBox);

        if (rc.hit) {
            if (rc.distance < closestHitDistance) {
                RaycastInfo rci = RaycastInfo{rc.hit, rc.distance, rc.point,
                                              rc.normal, &part};

                closestHit = rci;
                closestHitDistance = rc.distance;
            }
        }
    }

    return closestHit;
}

void PartManager::draw() {
    for (Part &part : parts) {
        part.draw();
    }
}

void PartManager::unload() {
    for (Part &part : parts) {
        part.unload();
    }
}
