#ifndef RENDERER_H
#define RENDERER_H

#include "math_utils.h"
#include <GL/glut.h>
#include <vector>

struct Vertex {
    Vec3 position;
    Vec3 normal;
    Vec3 color; // Base color
};

class Renderer {
public:
    // Light direction (Directional light)
    static Vec3 lightDir;
    static Vec3 ambientColor;

    // Calculate color with simple Gouraud shading
    static Vec3 calculateLighting(const Vec3& normal, const Vec3& materialColor) {
        // Diffuse
        float diff = std::max(normal.dot(lightDir), 0.0f);
        
        // Combine
        Vec3 finalColor = materialColor * 0.3f + materialColor * diff; // 0.3 ambient
        
        // Clamp
        if (finalColor.x > 1.0f) finalColor.x = 1.0f;
        if (finalColor.y > 1.0f) finalColor.y = 1.0f;
        if (finalColor.z > 1.0f) finalColor.z = 1.0f;
        
        return finalColor;
    }
};

#endif
