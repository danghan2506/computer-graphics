#ifndef TERRAIN_H
#define TERRAIN_H

#include "math_utils.h"
#include "renderer.h"
#include <vector>

class Terrain {
public:
    Terrain(int size, float scale);
    void draw(const Matrix4x4& viewProjection);
    
    // Static helper for height calculation (shared with main.cpp for trees)
    static float getHeight(float x, float z);

private:
    int size;
    float scale;
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    Matrix4x4 modelMatrix;

    void generateMesh();
};

#endif
