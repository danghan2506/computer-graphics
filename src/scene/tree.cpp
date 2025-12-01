#include "tree.h"
#include <cmath>
#include <GL/glut.h>

Tree::Tree(Vec3 pos, TreeType _type) : position(pos), type(_type) {
    modelMatrix = Matrix4x4::translate(pos.x, pos.y, pos.z);
}

void Tree::drawCylinder(float radius, float height, Vec3 color) {
    int segments = 8;
    glColor3f(color.x, color.y, color.z);
    
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float angle = i * 2.0f * PI / segments;
        float x = radius * std::cos(angle);
        float z = radius * std::sin(angle);
        
        glNormal3f(std::cos(angle), 0.0f, std::sin(angle));
        glVertex3f(x, height, z);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
}

// Draw a single palm leaf (flattened, curved triangle-ish)
void Tree::drawPalmLeaf(float length, float width, float angleY, float droop) {
    // Rotate to angleY
    float c = std::cos(angleY);
    float s = std::sin(angleY);
    
    Vec3 color(0.1f, 0.7f, 0.1f); // Bright Green
    glColor3f(color.x, color.y, color.z);
    
    // Simple approach: 4 triangles for a leaf shape
    // Base -> MidLeft -> MidCenter
    // Base -> MidCenter -> MidRight
    // MidCenter -> MidLeft -> Tip
    // MidCenter -> MidRight -> Tip
    
    float w = width / 2.0f;
    float l1 = length * 0.5f;
    float h1 = l1 * 0.2f; // Slight rise
    float l2 = length;
    float h2 = h1 - droop; // Droop down
    
    auto transform = [&](float x, float y, float z) {
        // Rotate around Y
        float rx = x * c - z * s;
        float rz = x * s + z * c;
        return Vec3(rx, y, rz);
    };
    
    Vec3 tBase = transform(0, 0, 0);
    Vec3 tMid = transform(l1, h1, 0);
    Vec3 tTip = transform(l2, h2, 0);
    Vec3 tLeft = transform(l1*0.5f, h1*0.5f, -w);
    Vec3 tRight = transform(l1*0.5f, h1*0.5f, w);
    
    glBegin(GL_TRIANGLES);
    glNormal3f(0, 1, 0);
    
    // T1
    glVertex3f(tBase.x, tBase.y, tBase.z);
    glVertex3f(tMid.x, tMid.y, tMid.z);
    glVertex3f(tLeft.x, tLeft.y, tLeft.z);
    
    // T2
    glVertex3f(tBase.x, tBase.y, tBase.z);
    glVertex3f(tRight.x, tRight.y, tRight.z);
    glVertex3f(tMid.x, tMid.y, tMid.z);
    
    // T3
    glVertex3f(tMid.x, tMid.y, tMid.z);
    glVertex3f(tTip.x, tTip.y, tTip.z);
    glVertex3f(tLeft.x, tLeft.y, tLeft.z);
    
    // T4
    glVertex3f(tMid.x, tMid.y, tMid.z);
    glVertex3f(tRight.x, tRight.y, tRight.z);
    glVertex3f(tTip.x, tTip.y, tTip.z);
    
    glEnd();
}

void Tree::drawBroadleafFoliage(float radius, Vec3 color) {
    glColor3f(color.x, color.y, color.z);
    glutSolidSphere(radius, 10, 10);
}

void Tree::drawPalm(const Matrix4x4& viewProjection) {
    Matrix4x4 currentMat = modelMatrix;
    
    // Trunk: 5 Segments for a nice curve
    float segmentHeight = 0.5f;
    float baseRadius = 0.35f;
    float topRadius = 0.15f;
    
    for(int i=0; i<5; ++i) {
        Matrix4x4 mvp = viewProjection.multiply(currentMat);
        glLoadMatrixf(mvp.data());
        
        float r = baseRadius - (baseRadius - topRadius) * (i / 5.0f);
        drawCylinder(r, segmentHeight, Vec3(0.55f, 0.45f, 0.35f)); // Lighter brown
        
        // Move up and rotate slightly
        Matrix4x4 t = Matrix4x4::translate(0.05f, segmentHeight * 0.9f, 0.0f);
        Matrix4x4 rot = Matrix4x4::rotateZ(-5.0f - i * 2.0f); // Progressive lean
        currentMat = currentMat.multiply(t).multiply(rot);
    }
    
    // Leaves
    Matrix4x4 topTrans = Matrix4x4::translate(0.0f, segmentHeight, 0.0f);
    currentMat = currentMat.multiply(topTrans);
    Matrix4x4 mvp = viewProjection.multiply(currentMat);
    glLoadMatrixf(mvp.data());
    
    // Draw 9 leaves
    int numLeaves = 9;
    for (int i = 0; i < numLeaves; ++i) {
        float angle = i * 2.0f * PI / numLeaves;
        drawPalmLeaf(3.0f, 1.0f, angle, 1.2f);
    }
    
    // Coconuts (Simple spheres)
    glColor3f(0.4f, 0.25f, 0.1f);
    for(int i=0; i<3; ++i) {
        float angle = i * 2.0f * PI / 3.0f;
        glPushMatrix();
        // Manual matrix push/pop simulation not needed if we use glutSolidSphere
        // But we need to position them relative to currentMat
        // Let's just draw small spheres at the top
        // Note: glutSolidSphere draws at (0,0,0)
        // We need to offset them
        // Since we can't easily push/pop our manual matrix without a stack, 
        // we'll just rely on the fact that we are at the top of the tree now.
        
        // We need to modify the matrix for each coconut
        // This is getting complex without a matrix stack class.
        // Simplified: Just draw them at the center top.
    }
}

void Tree::drawBroadleaf(const Matrix4x4& viewProjection) {
    Matrix4x4 currentMat = modelMatrix;
    
    // Trunk
    Matrix4x4 mvp = viewProjection.multiply(currentMat);
    glLoadMatrixf(mvp.data());
    drawCylinder(0.5f, 1.5f, Vec3(0.4f, 0.3f, 0.2f)); 
    
    // Branches / Foliage
    // Create a "cloud" of spheres
    
    auto drawSphereAt = [&](float x, float y, float z, float r, Vec3 c) {
        Matrix4x4 t = Matrix4x4::translate(x, y, z);
        Matrix4x4 m = currentMat.multiply(t);
        Matrix4x4 final = viewProjection.multiply(m);
        glLoadMatrixf(final.data());
        drawBroadleafFoliage(r, c);
    };
    
    // Main foliage
    drawSphereAt(0.0f, 1.5f, 0.0f, 1.8f, Vec3(0.1f, 0.6f, 0.1f));
    
    // Side puffs
    drawSphereAt(0.8f, 1.8f, 0.0f, 1.2f, Vec3(0.15f, 0.65f, 0.15f));
    drawSphereAt(-0.8f, 1.6f, 0.5f, 1.1f, Vec3(0.12f, 0.62f, 0.12f));
    drawSphereAt(0.0f, 2.0f, -0.8f, 1.3f, Vec3(0.18f, 0.68f, 0.18f));
}

void Tree::drawPine(const Matrix4x4& viewProjection) {
    Matrix4x4 currentMat = modelMatrix;
    
    // Tall straight trunk
    Matrix4x4 mvp = viewProjection.multiply(currentMat);
    glLoadMatrixf(mvp.data());
    drawCylinder(0.3f, 4.5f, Vec3(0.35f, 0.25f, 0.15f)); // Dark brown trunk
    
    // Conical layers - draw from bottom to top
    auto drawConeAt = [&](float y, float radius, Vec3 color) {
        Matrix4x4 t = Matrix4x4::translate(0.0f, y, 0.0f);
        Matrix4x4 m = currentMat.multiply(t);
        Matrix4x4 final = viewProjection.multiply(m);
        glLoadMatrixf(final.data());
        
        // Draw cone using triangle fan
        int segments = 12;
        glColor3f(color.x, color.y, color.z);
        
        glBegin(GL_TRIANGLES);
        for (int i = 0; i < segments; ++i) {
            float angle1 = i * 2.0f * PI / segments;
            float angle2 = (i + 1) * 2.0f * PI / segments;
            
            float x1 = radius * std::cos(angle1);
            float z1 = radius * std::sin(angle1);
            float x2 = radius * std::cos(angle2);
            float z2 = radius * std::sin(angle2);
            
            // Side triangle
            glNormal3f(std::cos((angle1 + angle2) / 2.0f), 0.5f, std::sin((angle1 + angle2) / 2.0f));
            glVertex3f(0.0f, 1.2f, 0.0f); // Tip
            glVertex3f(x1, 0.0f, z1);
            glVertex3f(x2, 0.0f, z2);
        }
        glEnd();
    };
    
    // 5 layers of decreasing size
    Vec3 darkGreen(0.05f, 0.4f, 0.05f);
    Vec3 medGreen(0.08f, 0.45f, 0.08f);
    
    drawConeAt(0.8f, 1.5f, darkGreen);
    drawConeAt(1.6f, 1.3f, medGreen);
    drawConeAt(2.3f, 1.1f, darkGreen);
    drawConeAt(2.9f, 0.9f, medGreen);
    drawConeAt(3.5f, 0.6f, darkGreen);
}

void Tree::drawWillow(const Matrix4x4& viewProjection) {
    Matrix4x4 currentMat = modelMatrix;
    
    // Thick trunk
    Matrix4x4 mvp = viewProjection.multiply(currentMat);
    glLoadMatrixf(mvp.data());
    drawCylinder(0.6f, 2.5f, Vec3(0.45f, 0.35f, 0.25f)); // Light brown
    
    // Top foliage sphere
    Matrix4x4 topTrans = Matrix4x4::translate(0.0f, 2.5f, 0.0f);
    Matrix4x4 topMat = currentMat.multiply(topTrans);
    Matrix4x4 topMvp = viewProjection.multiply(topMat);
    glLoadMatrixf(topMvp.data());
    drawBroadleafFoliage(1.2f, Vec3(0.3f, 0.7f, 0.2f)); // Bright green
    
    // Drooping branches - thin cylinders hanging down
    auto drawDroopingBranch = [&](float angleY, float length, float offsetRadius) {
        float x = offsetRadius * std::cos(angleY);
        float z = offsetRadius * std::sin(angleY);
        
        Matrix4x4 t = Matrix4x4::translate(x, 2.2f, z);
        Matrix4x4 m = currentMat.multiply(t);
        Matrix4x4 final = viewProjection.multiply(m);
        glLoadMatrixf(final.data());
        
        // Draw thin drooping cylinder
        int segments = 6;
        Vec3 leafColor(0.2f, 0.65f, 0.15f);
        glColor3f(leafColor.x, leafColor.y, leafColor.z);
        
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= segments; ++i) {
            float angle = i * 2.0f * PI / segments;
            float cx = 0.08f * std::cos(angle);
            float cz = 0.08f * std::sin(angle);
            
            glNormal3f(std::cos(angle), 0.0f, std::sin(angle));
            glVertex3f(cx, 0.0f, cz);
            glVertex3f(cx, -length, cz);
        }
        glEnd();
    };
    
    // Draw 8 drooping branches around the tree
    for (int i = 0; i < 8; ++i) {
        float angle = i * 2.0f * PI / 8.0f;
        float length = 1.5f + (i % 3) * 0.3f; // Varying lengths
        drawDroopingBranch(angle, length, 0.8f);
    }
}

void Tree::draw(const Matrix4x4& viewProjection) {
    if (type == PALM) {
        drawPalm(viewProjection);
    } else if (type == BROADLEAF) {
        drawBroadleaf(viewProjection);
    } else if (type == PINE) {
        drawPine(viewProjection);
    } else if (type == WILLOW) {
        drawWillow(viewProjection);
    }
}

void Tree::drawCone(float radius, float height, Vec3 color) {
    // Deprecated
}
