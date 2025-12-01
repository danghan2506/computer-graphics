#include "camera.h"
#include <algorithm>
#include <GL/glut.h> // For mouse constants if needed, though we pass ints

Camera::Camera() 
    : radius(20.0f), theta(45.0f), phi(45.0f), 
      center(0, 0, 0), up(0, 1, 0), 
      lastX(0), lastY(0), isDragging(false) {
    update();
}

void Camera::update() {
    // Convert spherical to Cartesian
    // y is up.
    // x = r * sin(phi) * cos(theta)
    // z = r * sin(phi) * sin(theta)
    // y = r * cos(phi)
    // Note: phi is angle from Y axis (0 to 180).
    // Let's adjust so phi is elevation from XZ plane (-90 to 90) for easier control?
    // Or stick to standard spherical: phi from Z axis?
    // Let's use:
    // x = r * cos(phi) * sin(theta)
    // y = r * sin(phi)
    // z = r * cos(phi) * cos(theta)
    
    // Clamp phi to avoid flipping
    if (phi > 89.0f) phi = 89.0f;
    if (phi < -89.0f) phi = -89.0f;

    float r_theta = theta * DEG2RAD;
    float r_phi = phi * DEG2RAD;

    eye.x = radius * std::cos(r_phi) * std::sin(r_theta);
    eye.y = radius * std::sin(r_phi);
    eye.z = radius * std::cos(r_phi) * std::cos(r_theta);

    // Look at center (0,0,0)
}

Matrix4x4 Camera::getViewMatrix() {
    update();
    return Matrix4x4::lookAt(eye, center, up);
}

Vec3 Camera::getPosition() {
    return eye;
}

void Camera::mousePress(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            isDragging = true;
            lastX = x;
            lastY = y;
        } else {
            isDragging = false;
        }
    }
    // Mouse wheel is often handled as buttons 3 and 4 in GLUT
    if (button == 3) { // Wheel Up
        radius -= 1.0f;
        if (radius < 2.0f) radius = 2.0f;
    } else if (button == 4) { // Wheel Down
        radius += 1.0f;
    }
}

void Camera::mouseMove(int x, int y) {
    if (isDragging) {
        float dx = (float)(x - lastX);
        float dy = (float)(y - lastY);

        theta -= dx * 0.5f;
        phi += dy * 0.5f;

        lastX = x;
        lastY = y;
        
        glutPostRedisplay();
    }
}
