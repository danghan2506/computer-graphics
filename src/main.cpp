#include <GL/glut.h>
#include <iostream>
#include "math_utils.h"
#include "camera.h"
#include "scene/terrain.h"
#include "scene/water.h"
#include "scene/tree.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>

Camera camera;
Terrain* terrain;
Water* water;
std::vector<Tree*> trees;
int windowWidth = 800;
int windowHeight = 600;

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 1. Projection Matrix
    Matrix4x4 proj = Matrix4x4::perspective(45.0f, (float)windowWidth / windowHeight, 0.1f, 1000.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(proj.data());

    // 2. View Matrix
    Matrix4x4 view = camera.getViewMatrix();
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(view.data());

    // 3. Draw a test object (Cube)
    // We can't use glutSolidCube because it modifies the matrix internally? 
    // Actually glutSolidCube just draws geometry. But we want to test our matrix system.
    // Let's draw a simple triangle or axis manually.
    
    // Draw Axis
    glBegin(GL_LINES);
    // X Axis (Red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(5.0f, 0.0f, 0.0f);
    // Y Axis (Green)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 5.0f, 0.0f);
    // Z Axis (Blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 5.0f);
    glEnd();

    // Draw Terrain
    // ViewProjection = Proj * View
    
    // IMPORTANT: We are calculating the full MVP matrix (Proj * View * Model) manually.
    // If we load this into GL_MODELVIEW while GL_PROJECTION still has 'proj', 
    // the projection will be applied TWICE.
    // So we must set GL_PROJECTION to identity before drawing our objects.
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    
    Matrix4x4 viewProj = proj.multiply(view);
    if (terrain) {
        terrain->draw(viewProj);
    }
    
    // Draw Water
    if (water) {
        // Simple time animation for water if needed, but for now just 0
        water->draw(viewProj, 0.0f);
    }
    
    // Draw Trees
    for (Tree* tree : trees) {
        tree->draw(viewProj);
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
}

void mouse(int button, int state, int x, int y) {
    camera.mousePress(button, state, x, y);
    glutPostRedisplay();
}

void motion(int x, int y) {
    camera.mouseMove(x, y);
}

// Helper removed, using Terrain::getHeight


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Tropical Island 3D");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glClearColor(0.5f, 0.7f, 1.0f, 1.0f); // Sky blue
    glEnable(GL_DEPTH_TEST);

    // Initialize Scene
    terrain = new Terrain(100, 1.5f); // 100x100 grid, scale 1.5 for larger detailed island
    water = new Water(200.0f); // Large water plane to cover entire area
    
    // Add procedural trees with varied types for aesthetic appeal
    std::srand(std::time(0));
    int numTrees = 180; // Good density for lush island
    
    int attempts = 0;
    int maxAttempts = numTrees * 30; // Prevent infinite loop
    
    while (trees.size() < (size_t)numTrees && attempts < maxAttempts) {
        attempts++;
        
        // Random position within island radius (~90 units)
        float x = ((float)std::rand() / RAND_MAX) * 180.0f - 90.0f;
        float z = ((float)std::rand() / RAND_MAX) * 180.0f - 90.0f;
        
        float y = terrain->getHeight(x, z);
        
        // Only place trees on land (above water level)
        if (y > 0.5f && y < 8.0f) {
            // Check surrounding terrain is relatively flat (not too steep)
            float y_check1 = terrain->getHeight(x + 1.5f, z);
            float y_check2 = terrain->getHeight(x - 1.5f, z);
            float y_check3 = terrain->getHeight(x, z + 1.5f);
            float y_check4 = terrain->getHeight(x, z - 1.5f);
            
            // Ensure all surrounding points are also on land
            if (y_check1 > 0.3f && y_check2 > 0.3f && y_check3 > 0.3f && y_check4 > 0.3f) {
                // Calculate slope
                float maxHeightDiff = std::max({
                    std::abs(y - y_check1),
                    std::abs(y - y_check2),
                    std::abs(y - y_check3),
                    std::abs(y - y_check4)
                });
                
                // Only place if slope is reasonable
                if (maxHeightDiff < 1.5f) {
                    TreeType type;
                    
                    // Smart distribution based on elevation for aesthetics
                    if (y < 1.5f) {
                        // Beach/Low elevation - mostly Palm trees
                        type = (std::rand() % 100 < 75) ? PALM : BROADLEAF;
                    } else if (y < 3.5f) {
                        // Mid elevation - mixed forest
                        int r = std::rand() % 100;
                        if (r < 35) type = BROADLEAF;
                        else if (r < 60) type = WILLOW;
                        else if (r < 85) type = PALM;
                        else type = PINE;
                    } else {
                        // High elevation - mostly Pine and Broadleaf
                        type = (std::rand() % 100 < 70) ? PINE : BROADLEAF;
                    }
                    
                    trees.push_back(new Tree(Vec3(x, y, z), type));
                }
            }
        }
    }
    
    std::cout << "Generated " << trees.size() << " trees on the island" << std::endl;

    std::cout << "Controls:\nLeft Mouse Drag: Rotate\nScroll: Zoom" << std::endl;

    glutMainLoop();
    return 0;
}
