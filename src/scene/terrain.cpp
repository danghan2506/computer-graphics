#include "terrain.h"
#include <cmath>
#include <cstdlib> // for rand

Terrain::Terrain(int _size, float _scale) : size(_size), scale(_scale) {
    modelMatrix = Matrix4x4::identity();
    generateMesh();
}

// Fractal noise function for organic terrain
float Terrain::getHeight(float x, float z) {
    // Single Large Circular Island centered at origin
    float dist = std::sqrt(x * x + z * z);
    float maxRadius = 90.0f; // Large island radius
    
    // Create smooth circular mask with falloff
    float mask = 1.0f - (dist / maxRadius);
    if (mask < 0.0f) mask = 0.0f;
    // Smoothstep for natural falloff
    mask = mask * mask * (3.0f - 2.0f * mask);
    
    if (mask <= 0.001f) return -2.0f; // Deep ocean outside island

    // Fractal Sum of Sines for varied terrain
    float height = 0.0f;
    
    // Low frequency - large hills
    height += 5.0f * std::sin(x * 0.06f + z * 0.08f);
    height += 4.0f * std::cos(x * 0.09f - z * 0.07f);
    
    // Medium frequency - rolling hills
    height += 2.0f * std::sin(x * 0.25f + z * 0.3f);
    height += 1.5f * std::cos(x * 0.35f - z * 0.25f);
    
    // High frequency - detail
    height += 0.6f * std::sin(x * 0.7f + z * 0.8f);
    height += 0.5f * std::cos(x * 0.9f - z * 0.7f);
    
    // Apply mask and scale height
    // Adjust base height and scaling to create varied terrain
    float finalHeight = (height + 4.0f) * mask * 1.2f - 0.5f;
    
    return finalHeight;
}

void Terrain::generateMesh() {
    // Generate grid
    // x, z from -size/2 to size/2
    float offset = size * scale / 2.0f;

    for (int z = 0; z <= size; ++z) {
        for (int x = 0; x <= size; ++x) {
            float xPos = x * scale - offset;
            float zPos = z * scale - offset;
            
            float yPos = getHeight(xPos, zPos);
            
            Vertex v;
            v.position = Vec3(xPos, yPos, zPos);
            
            // Calculate Normal (Finite Difference)
            // Since our function is complex, finite difference is easier and robust
            float eps = 0.1f;
            float hL = getHeight(xPos - eps, zPos);
            float hR = getHeight(xPos + eps, zPos);
            float hD = getHeight(xPos, zPos - eps);
            float hU = getHeight(xPos, zPos + eps);
            
            // Tangent X approx: (2*eps, hR - hL, 0)
            // Tangent Z approx: (0, hU - hD, 2*eps)
            // Normal = Cross(Z, X) -> (-dx, 2*eps, -dz) roughly
            
            v.normal = Vec3(hL - hR, 2.0f * eps, hD - hU).normalize();
            
            // Color based on height with smooth gradients
            // Palette:
            // - Deep Water (< -1.0): Dark Blue
            // - Shallow Water (-1.0 to 0.0): Turquoise
            // - Beach (0.0 to 0.5): Sand
            // - Low Vegetation (0.5 to 1.5): Lush Green
            // - High Vegetation (1.5 to 3.0): Dark Green
            // - Mountain (3.0+): Rock Grey/Brown (NO SNOW)
            
            Vec3 deepWater(0.0f, 0.0f, 0.4f);
            Vec3 shallowWater(0.0f, 0.4f, 0.8f);
            Vec3 sand(0.94f, 0.87f, 0.65f);
            Vec3 grassLow(0.2f, 0.6f, 0.1f);
            Vec3 grassHigh(0.1f, 0.4f, 0.1f);
            Vec3 rock(0.4f, 0.35f, 0.3f);
            Vec3 darkRock(0.3f, 0.25f, 0.2f);
            
            auto mix = [](Vec3 a, Vec3 b, float t) {
                if (t < 0.0f) t = 0.0f;
                if (t > 1.0f) t = 1.0f;
                return a * (1.0f - t) + b * t;
            };
            
            if (yPos < -1.0f) {
                v.color = deepWater;
            } else if (yPos < 0.0f) {
                float t = (yPos + 1.0f) / 1.0f;
                v.color = mix(deepWater, shallowWater, t);
            } else if (yPos < 0.5f) {
                float t = yPos / 0.5f;
                v.color = mix(shallowWater, sand, t);
            } else if (yPos < 1.5f) {
                float t = (yPos - 0.5f) / 1.0f;
                v.color = mix(sand, grassLow, t);
            } else if (yPos < 3.0f) {
                float t = (yPos - 1.5f) / 1.5f;
                v.color = mix(grassLow, grassHigh, t);
            } else if (yPos < 5.0f) {
                float t = (yPos - 3.0f) / 2.0f;
                v.color = mix(grassHigh, rock, t);
            } else {
                // Cap at dark rock for highest elevations - NO SNOW
                float t = (yPos - 5.0f) / 2.0f;
                if (t > 1.0f) t = 1.0f;
                v.color = mix(rock, darkRock, t);
            }
            
            // Add some noise to color to break uniformity
            float colorNoise = (std::rand() % 100) / 5000.0f; // Small variation
            v.color.x += colorNoise;
            v.color.y += colorNoise;
            v.color.z += colorNoise;
            
            vertices.push_back(v);
        }
    }

    // Generate indices for GL_TRIANGLES
    for (int z = 0; z < size; ++z) {
        for (int x = 0; x < size; ++x) {
            int topLeft = z * (size + 1) + x;
            int topRight = topLeft + 1;
            int bottomLeft = (z + 1) * (size + 1) + x;
            int bottomRight = bottomLeft + 1;

            // Triangle 1
            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);

            // Triangle 2
            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }
}

void Terrain::draw(const Matrix4x4& viewProjection) {
    // Calculate Final Matrix
    Matrix4x4 finalMat = viewProjection.multiply(modelMatrix);
    glLoadMatrixf(finalMat.data());

    glBegin(GL_TRIANGLES);
    for (unsigned int i : indices) {
        const Vertex& v = vertices[i];
        
        // Calculate Lighting
        Vec3 litColor = Renderer::calculateLighting(v.normal, v.color);
        
        glColor3f(litColor.x, litColor.y, litColor.z);
        glVertex3f(v.position.x, v.position.y, v.position.z);
    }
    glEnd();
}
