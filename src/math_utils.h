#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <cmath>
#include <iostream>

const float PI = 3.14159265359f;
const float DEG2RAD = PI / 180.0f;
const float RAD2DEG = 180.0f / PI;

struct Vec3 {
    float x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vec3 operator+(const Vec3& other) const;
    Vec3 operator-(const Vec3& other) const;
    Vec3 operator*(float scalar) const;
    Vec3 operator/(float scalar) const;
    
    // Dot product
    float dot(const Vec3& other) const;
    
    // Cross product
    Vec3 cross(const Vec3& other) const;
    
    float length() const;
    Vec3 normalize() const;
};

struct Vec4 {
    float x, y, z, w;

    Vec4() : x(0), y(0), z(0), w(1) {}
    Vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

class Matrix4x4 {
public:
    float m[16]; // Column-major order for OpenGL

    Matrix4x4();

    static Matrix4x4 identity();
    static Matrix4x4 translate(float x, float y, float z);
    static Matrix4x4 scale(float sx, float sy, float sz);
    static Matrix4x4 rotateX(float angleDegrees);
    static Matrix4x4 rotateY(float angleDegrees);
    static Matrix4x4 rotateZ(float angleDegrees);
    
    Matrix4x4 multiply(const Matrix4x4& other) const;
    Vec4 multiply(const Vec4& v) const; // Transform vector

    // Camera & Projection
    static Matrix4x4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up);
    static Matrix4x4 perspective(float fovY, float aspect, float near, float far);

    // Helper to print for debugging
    void print() const;
    
    // Pointer to data for glLoadMatrixf
    const float* data() const { return m; }
};

#endif
