# Tropical Island 3D

A 3D graphics application rendering a tropical island using C++ and OpenGL (Legacy Profile).
This project demonstrates manual implementation of 3D math (Matrix/Vector) and the Graphics Pipeline (Model-View-Projection), avoiding built-in OpenGL matrix functions like `gluLookAt`, `glTranslatef`, `glRotatef`, `glScalef`.

## Features

- **Manual Math Library**: Custom `Vec3`, `Vec4`, and `Matrix4x4` classes.
- **Orbit Camera**: Spherical coordinate-based camera control.
- **Procedural Terrain**: Sine/Cosine wave heightmap with height-based coloring.
- **Water**: Transparent water plane with alpha blending.
- **Hierarchical Trees**: Trees built from cylinders and cones using matrix stacks logic.
- **Software Lighting**: Simple Gouraud shading calculated on CPU.

## Build Instructions

### Linux (Requirements: `freeglut3-dev`)

```bash
cd tropical-island-3d
make
./tropical-island
```

### Windows (Visual Studio)

1. Create a new C++ Console Project.
2. Add all files from `src/` and `src/scene/` to the project.
3. Link against `freeglut.lib` and `opengl32.lib`.
4. Build and Run.

## Controls

- **Left Mouse Drag**: Rotate Camera (Orbit).
- **Mouse Scroll**: Zoom In/Out.

## Implementation Details

### Matrix System (`src/math_utils.cpp`)

We implemented a column-major 4x4 matrix class to be compatible with `glLoadMatrixf`.
- **LookAt**: Calculated using Forward, Side, and Up vectors.
- **Perspective**: Standard perspective projection matrix derivation.

### Lighting (`src/renderer.cpp`)

Lighting is calculated per-vertex on the CPU:
`Color = Ambient + (MaterialColor * max(dot(Normal, LightDir), 0.0))`
The resulting color is passed to OpenGL via `glColor3f`.

## Directory Structure

- `src/`: Core source code (Main, Math, Camera, Renderer).
- `src/scene/`: Scene objects (Terrain, Water, Tree).
