#ifndef CAMERA_H
#define CAMERA_H

#include "math_utils.h"

class Camera {
public:
    Camera();

    void update();
    Matrix4x4 getViewMatrix();
    Vec3 getPosition();

    // Input handling
    void mouseMove(int x, int y);
    void mousePress(int button, int state, int x, int y);
    void mouseWheel(int button, int dir, int x, int y);

    // Setters
    void setAspect(float aspect);

private:
    // Spherical coordinates
    float radius;
    float theta; // Horizontal angle (degrees)
    float phi;   // Vertical angle (degrees)

    Vec3 center; // Look at point (usually 0,0,0)
    Vec3 eye;    // Calculated position
    Vec3 up;

    // Mouse state
    int lastX, lastY;
    bool isDragging;
};

#endif
