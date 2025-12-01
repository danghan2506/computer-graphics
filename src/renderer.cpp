#include "renderer.h"

// Default light direction (coming from top-right-front)
Vec3 Renderer::lightDir = Vec3(0.5f, 1.0f, 0.5f).normalize();
Vec3 Renderer::ambientColor = Vec3(0.2f, 0.2f, 0.2f);
