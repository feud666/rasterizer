// Math.h - shared math types. FULLY IMPLEMENTED (in Math.cpp). Owned by both.
#ifndef MATH_H
#define MATH_H

#include <ostream>

struct Vec3 {
    double x, y, z;
    Vec3() : x(0), y(0), z(0) {}
    Vec3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}

    Vec3 operator+(const Vec3 &o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator*(double s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator/(double s) const { return Vec3(x / s, y / s, z / s); }
};

double dot(const Vec3 &a, const Vec3 &b);
Vec3 cross(const Vec3 &a, const Vec3 &b);
double length(const Vec3 &v);
Vec3 normalize(const Vec3 &v);   // returns v unchanged if its length is ~0

struct Vec4 {
    double x, y, z, w;
    Vec4() : x(0), y(0), z(0), w(1) {}
    Vec4(double x_, double y_, double z_, double w_) : x(x_), y(y_), z(z_), w(w_) {}
    explicit Vec4(const Vec3 &p, double w_ = 1.0) : x(p.x), y(p.y), z(p.z), w(w_) {}

    double operator[](int i) const;
    double &operator[](int i);
    Vec3 xyz() const { return Vec3(x, y, z); }
    // Perspective divide: (x/w, y/w, z/w). Use after projection.
    Vec3 divideByW() const { return Vec3(x / w, y / w, z / w); }
};

// Row-major 4x4 matrix: m[row][col]. Points are column vectors: p' = M * p.
// So "apply A then B" is the matrix B * A.
struct Matrix4 {
    double m[4][4];

    Matrix4();                       // zero matrix
    static Matrix4 identity();

    Matrix4 operator*(const Matrix4 &o) const;
    Vec4 operator*(const Vec4 &v) const;
};

std::ostream &operator<<(std::ostream &os, const Vec3 &v);
std::ostream &operator<<(std::ostream &os, const Vec4 &v);
std::ostream &operator<<(std::ostream &os, const Matrix4 &m);

#endif
