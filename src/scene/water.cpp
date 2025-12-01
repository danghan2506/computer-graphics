#include "water.h"

Water::Water(float _size) : size(_size) {
    modelMatrix = Matrix4x4::identity();
    // Water is at y = 0, so no translation needed initially
}

void Water::draw(const Matrix4x4& viewProjection, float time) {
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Matrix4x4 finalMat = viewProjection.multiply(modelMatrix);
    glLoadMatrixf(finalMat.data());

    glColor4f(0.0f, 0.3f, 0.8f, 0.6f); // Blue, semi-transparent

    float halfSize = size / 2.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-halfSize, 0.0f, -halfSize);
    glVertex3f(-halfSize, 0.0f, halfSize);
    glVertex3f(halfSize, 0.0f, halfSize);
    glVertex3f(halfSize, 0.0f, -halfSize);
    glEnd();

    glDisable(GL_BLEND);
}
