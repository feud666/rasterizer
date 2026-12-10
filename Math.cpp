#include "Math.h"
#include <cmath>

double dot(const Vec3 &a, const Vec3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

Vec3 cross(const Vec3 &a, const Vec3 &b) {
    return Vec3(a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x);
}

double length(const Vec3 &v) { return std::sqrt(dot(v, v)); }

Vec3 normalize(const Vec3 &v) {
    double len = length(v);
    if (len < 1e-12) return v;
    return v / len;
}

double Vec4::operator[](int i) const { return i == 0 ? x : i == 1 ? y : i == 2 ? z : w; }
double &Vec4::operator[](int i) { return i == 0 ? x : i == 1 ? y : i == 2 ? z : w; }

Matrix4::Matrix4() {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) m[i][j] = 0.0;
}

Matrix4 Matrix4::identity() {
    Matrix4 r;
    for (int i = 0; i < 4; ++i) r.m[i][i] = 1.0;
    return r;
}

Matrix4 Matrix4::operator*(const Matrix4 &o) const {
    Matrix4 r;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            double s = 0.0;
            for (int k = 0; k < 4; ++k) s += m[i][k] * o.m[k][j];
            r.m[i][j] = s;
        }
    return r;
}

Vec4 Matrix4::operator*(const Vec4 &v) const {
    Vec4 r(0, 0, 0, 0);
    for (int i = 0; i < 4; ++i) {
        double s = 0.0;
        for (int k = 0; k < 4; ++k) s += m[i][k] * v[k];
        r[i] = s;
    }
    return r;
}

std::ostream &operator<<(std::ostream &os, const Vec3 &v) {
    return os << "(" << v.x << ", " << v.y << ", " << v.z << ")";
}
std::ostream &operator<<(std::ostream &os, const Vec4 &v) {
    return os << "(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
}
std::ostream &operator<<(std::ostream &os, const Matrix4 &mat) {
    for (int i = 0; i < 4; ++i) {
        os << "[ ";
        for (int j = 0; j < 4; ++j) os << mat.m[i][j] << " ";
        os << "]\n";
    }
    return os;
}
