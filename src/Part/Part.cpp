#include "Part.hpp"
#include "raylib.h"
#include <raymath.h>
#include <string>

using namespace std;

Part::Part(Vector3 position, Vector3 size, Color color, string textureName)
    : position(position), size(size), color(color), textureName(textureName) {
    string texturePath = string("textures/") + textureName + string(".png");
    texture = LoadTexture(texturePath.c_str());
    SetTextureWrap(texture, TEXTURE_WRAP_REPEAT);

    Mesh mesh = GenMeshCube(size.x, size.y, size.z);

    if (mesh.texcoords != nullptr && mesh.normals != nullptr) {

        for (int i = 0; i < mesh.vertexCount; i++) {
            int uvIndex = i * 2;
            int normalIndex = i * 3;

            float nx = mesh.normals[normalIndex];
            float ny = mesh.normals[normalIndex + 1];
            float nz = mesh.normals[normalIndex + 2];

            if (abs(ny) > 0.5f) {
                mesh.texcoords[uvIndex] *= size.z;
                mesh.texcoords[uvIndex + 1] *= -size.x;
            } else if (abs(nz) > 0.5f) {
                mesh.texcoords[uvIndex] *= size.x;
                mesh.texcoords[uvIndex + 1] *= -size.y;
            } else if (abs(nx) > 0.5f) {
                mesh.texcoords[uvIndex] *= size.z;
                mesh.texcoords[uvIndex + 1] *= -size.y;
            }
        }

        UpdateMeshBuffer(mesh, 1, mesh.texcoords,
                         mesh.vertexCount * 2 * sizeof(float), 0);
    }

    model = LoadModelFromMesh(mesh);

    model.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = texture;

    boundingBox = GetModelBoundingBox(model);
    boundingBox.min = Vector3Add(boundingBox.min, position);
    boundingBox.max = Vector3Add(boundingBox.max, position);
}

void Part::unload() {
    UnloadTexture(texture);
    UnloadModel(model);
}

void Part::draw() { DrawModel(model, position, 1.f, color); }
