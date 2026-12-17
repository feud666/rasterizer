#ifndef SCENE_H
#define SCENE_H

#include <ostream>
#include <string>
#include <vector>
#include "Math.h"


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
// ezgi kanka buraya constructor ekledim bakarsın
struct Translation {  
    Vec3 value;
    Translation() {}
    Translation(double x, double y, double z) : value(x, y, z) {}
    explicit Translation(const Vec3 &v) : value(v) {}
};
struct Scaling {  
    Vec3 value;
    Scaling() {}
    Scaling(double x, double y, double z) : value(x, y, z) {}
    explicit Scaling(const Vec3 &v) : value(v) {}
};
struct Rotation    { double angle; Vec3 axis; };

struct Triangle { int v[3]; };  

struct Mesh {
    int id;
    std::vector<Triangle> triangles;
};

enum TransformType { TRANSLATION, SCALING, ROTATION };

struct TransformRef {
    TransformType type;
    int index;  
};

enum RenderMode { WIREFRAME, SOLID };

struct Instance {
    int id;
    int meshIndex;  
    RenderMode mode;
    std::vector<TransformRef> transformations;  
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


struct ScreenVertex {
    double x, y, z;
    Color color;
};

#endif
