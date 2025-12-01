#include "math_utils.h"
#include <cstring> // for memset, memcpy

// --- Vec3 Implementation ---

Vec3 Vec3::operator+(const Vec3& other) const {
    return Vec3(x + other.x, y + other.y, z + other.z);
}

Vec3 Vec3::operator-(const Vec3& other) const {
    return Vec3(x - other.x, y - other.y, z - other.z);
}

Vec3 Vec3::operator*(float scalar) const {
    return Vec3(x * scalar, y * scalar, z * scalar);
}

Vec3 Vec3::operator/(float scalar) const {
    return Vec3(x / scalar, y / scalar, z / scalar);
}

float Vec3::dot(const Vec3& other) const {
    return x * other.x + y * other.y + z * other.z;
}

Vec3 Vec3::cross(const Vec3& other) const {
    return Vec3(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}

float Vec3::length() const {
    return std::sqrt(x * x + y * y + z * z);
}

Vec3 Vec3::normalize() const {
    float len = length();
    if (len > 0) return *this / len;
    return *this;
}

// --- Matrix4x4 Implementation ---

Matrix4x4::Matrix4x4() {
    // Initialize to identity by default
    std::memset(m, 0, 16 * sizeof(float));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

Matrix4x4 Matrix4x4::identity() {
    return Matrix4x4();
}

Matrix4x4 Matrix4x4::translate(float x, float y, float z) {
    Matrix4x4 res;
    // Column 3 (indices 12, 13, 14) holds the translation
    res.m[12] = x;
    res.m[13] = y;
    res.m[14] = z;
    return res;
}

Matrix4x4 Matrix4x4::scale(float sx, float sy, float sz) {
    Matrix4x4 res;
    res.m[0] = sx;
    res.m[5] = sy;
    res.m[10] = sz;
    return res;
}

Matrix4x4 Matrix4x4::rotateX(float angleDegrees) {
    Matrix4x4 res;
    float rad = angleDegrees * DEG2RAD;
    float c = std::cos(rad);
    float s = std::sin(rad);
    
    res.m[5] = c;
    res.m[6] = s;
    res.m[9] = -s;
    res.m[10] = c;
    return res;
}

Matrix4x4 Matrix4x4::rotateY(float angleDegrees) {
    Matrix4x4 res;
    float rad = angleDegrees * DEG2RAD;
    float c = std::cos(rad);
    float s = std::sin(rad);
    
    res.m[0] = c;
    res.m[2] = -s;
    res.m[8] = s;
    res.m[10] = c;
    return res;
}

Matrix4x4 Matrix4x4::rotateZ(float angleDegrees) {
    Matrix4x4 res;
    float rad = angleDegrees * DEG2RAD;
    float c = std::cos(rad);
    float s = std::sin(rad);
    
    res.m[0] = c;
    res.m[1] = s;
    res.m[4] = -s;
    res.m[5] = c;
    return res;
}

Matrix4x4 Matrix4x4::multiply(const Matrix4x4& other) const {
    Matrix4x4 res;
    // Reset to 0 first because default constructor sets to identity
    std::memset(res.m, 0, 16 * sizeof(float));
    
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                // m[col * 4 + row] is element at (row, col)
                // this(row, k) * other(k, col)
                // Index = column * 4 + row
                float a = m[k * 4 + row];
                float b = other.m[col * 4 + k];
                sum += a * b;
            }
            res.m[col * 4 + row] = sum;
        }
    }
    return res;
}

Vec4 Matrix4x4::multiply(const Vec4& v) const {
    float x = m[0]*v.x + m[4]*v.y + m[8]*v.z + m[12]*v.w;
    float y = m[1]*v.x + m[5]*v.y + m[9]*v.z + m[13]*v.w;
    float z = m[2]*v.x + m[6]*v.y + m[10]*v.z + m[14]*v.w;
    float w = m[3]*v.x + m[7]*v.y + m[11]*v.z + m[15]*v.w;
    return Vec4(x, y, z, w);
}

Matrix4x4 Matrix4x4::lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
    Vec3 f = (center - eye).normalize(); // Forward
    Vec3 s = f.cross(up).normalize();    // Side (Right)
    Vec3 u = s.cross(f);                 // Up (recalculated)

    Matrix4x4 res;
    // Row 0: s.x, s.y, s.z, -dot(s, eye)
    // Row 1: u.x, u.y, u.z, -dot(u, eye)
    // Row 2: -f.x, -f.y, -f.z, dot(f, eye)
    // Row 3: 0, 0, 0, 1
    
    // Column-major:
    // Col 0: s.x, u.x, -f.x, 0
    res.m[0] = s.x;
    res.m[1] = u.x;
    res.m[2] = -f.x;
    res.m[3] = 0.0f;
    
    // Col 1: s.y, u.y, -f.y, 0
    res.m[4] = s.y;
    res.m[5] = u.y;
    res.m[6] = -f.y;
    res.m[7] = 0.0f;
    
    // Col 2: s.z, u.z, -f.z, 0
    res.m[8] = s.z;
    res.m[9] = u.z;
    res.m[10] = -f.z;
    res.m[11] = 0.0f;
    
    // Col 3: -dot(s, eye), -dot(u, eye), dot(f, eye), 1
    res.m[12] = -s.dot(eye);
    res.m[13] = -u.dot(eye);
    res.m[14] = f.dot(eye);
    res.m[15] = 1.0f;
    
    return res;
}

Matrix4x4 Matrix4x4::perspective(float fovY, float aspect, float near, float far) {
    Matrix4x4 res;
    std::memset(res.m, 0, 16 * sizeof(float));
    
    float tanHalfFovy = std::tan(fovY / 2.0f * DEG2RAD);
    
    res.m[0] = 1.0f / (aspect * tanHalfFovy);
    res.m[5] = 1.0f / tanHalfFovy;
    res.m[10] = -(far + near) / (far - near);
    res.m[11] = -1.0f;
    res.m[14] = -(2.0f * far * near) / (far - near);
    
    return res;
}

void Matrix4x4::print() const {
    for (int row = 0; row < 4; ++row) {
        std::cout << "| ";
        for (int col = 0; col < 4; ++col) {
            std::cout << m[col * 4 + row] << " ";
        }
        std::cout << "|" << std::endl;
    }
}
