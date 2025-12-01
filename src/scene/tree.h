#ifndef TREE_H
#define TREE_H

#include "math_utils.h"
#include "renderer.h"
#include <vector>

enum TreeType {
    PALM,
    BROADLEAF,
    PINE,
    WILLOW
};

class Tree {
public:
    Tree(Vec3 position, TreeType type = PALM);
    void draw(const Matrix4x4& viewProjection);

private:
    Vec3 position;
    TreeType type;
    Matrix4x4 modelMatrix;

    // Helper to draw cylinder (trunk)
    void drawCylinder(float radius, float height, Vec3 color);
    // Draw Palm Leaf
    void drawPalmLeaf(float length, float width, float angleY, float droop);
    // Draw Broadleaf Foliage
    void drawBroadleafFoliage(float radius, Vec3 color);
    
    // Draw specific tree types
    void drawPalm(const Matrix4x4& viewProjection);
    void drawBroadleaf(const Matrix4x4& viewProjection);
    void drawPine(const Matrix4x4& viewProjection);
    void drawWillow(const Matrix4x4& viewProjection);
    
    // Deprecated but kept for compatibility
    void drawCone(float radius, float height, Vec3 color);
};

#endif
