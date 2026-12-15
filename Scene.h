// Scene.h - shared scene structs, filled by the parser (Person A),
// read by everyone. Agree on this file before splitting up.
#ifndef SCENE_H
#define SCENE_H

#include <string>
#include <vector>
#include "Math.h"

// Colors are kept as doubles during interpolation; clamp + truncate only
// when writing the PPM.
struct Color {
    double r, g, b;
    Color() : r(0), g(0), b(0) {}
    Color(double r_, double g_, double b_) : r(r_), g(g_), b(b_) {}
    Color operator+(const Color &o) const { return Color(r + o.r, g + o.g, b + o.b); }
    Color operator-(const Color &o) const { return Color(r - o.r, g - o.g, b - o.b); }
    Color operator*(double s) const { return Color(r * s, g * s, b * s); }
};

struct Vertex {
    Vec3 position;
    Color color;
};

enum ProjectionType { ORTHOGRAPHIC, PERSPECTIVE };

struct Camera {
    int id;
    ProjectionType type;
    Vec3 position, gaze, up;
    double left, right, bottom, top, near, far;
    int horRes, verRes;
    std::string outputName;
};

struct Translation {  // tx, ty, tz
    Vec3 value;
    Translation() {}
    Translation(double x, double y, double z) : value(x, y, z) {}
    explicit Translation(const Vec3 &v) : value(v) {}
};
struct Scaling {  // sx, sy, sz
    Vec3 value;
    Scaling() {}
    Scaling(double x, double y, double z) : value(x, y, z) {}
    explicit Scaling(const Vec3 &v) : value(v) {}
};
struct Rotation    { double angle; Vec3 axis; }; // degrees, CCW around axis through origin

struct Triangle { int v[3]; };  // 0-based indices into Scene::vertices (convert from 1-based ids!)

struct Mesh {
    int id;
    std::vector<Triangle> triangles;
};

enum TransformType { TRANSLATION, SCALING, ROTATION };

struct TransformRef {
    TransformType type;
    int index;  // 0-based index into the matching Scene list (id - 1)
};

enum RenderMode { WIREFRAME, SOLID };

struct Instance {
    int id;
    int meshIndex;  // 0-based (meshId - 1)
    RenderMode mode;
    std::vector<TransformRef> transformations;  // apply in this order
};

struct Scene {
    Color backgroundColor;
    bool cullingEnabled;
    std::vector<Camera> cameras;
    std::vector<Vertex> vertices;
    std::vector<Translation> translations;
    std::vector<Scaling> scalings;
    std::vector<Rotation> rotations;
    std::vector<Mesh> meshes;
    std::vector<Instance> instances;

    Scene() : cullingEnabled(false) {}
};

// A vertex after the viewport transform: x, y in pixel units,
// z = depth (smaller is closer), plus its color.
struct ScreenVertex {
    double x, y, z;
    Color color;
};

#endif
