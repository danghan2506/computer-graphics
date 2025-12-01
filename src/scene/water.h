#ifndef WATER_H
#define WATER_H

#include "math_utils.h"
#include "renderer.h"

class Water {
public:
    Water(float size);
    void draw(const Matrix4x4& viewProjection, float time);

private:
    float size;
    Matrix4x4 modelMatrix;
};

#endif
