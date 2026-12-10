#include "Transforms.h"

// All stubs return identity so the program builds and runs.

Matrix4 translationMatrix(const Translation &t) {
    (void)t;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 scalingMatrix(const Scaling &s) {
    (void)s;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 rotationMatrix(const Rotation &r) {
    (void)r;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 modelingMatrix(const Scene &scene, const Instance &inst) {
    (void)scene; (void)inst;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 cameraMatrix(const Camera &cam) {
    (void)cam;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 orthographicMatrix(const Camera &cam) {
    (void)cam;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 perspectiveMatrix(const Camera &cam) {
    (void)cam;
    return Matrix4::identity();  // TODO (A)
}

Matrix4 projectionMatrix(const Camera &cam) {
    return cam.type == PERSPECTIVE ? perspectiveMatrix(cam) : orthographicMatrix(cam);
}

Matrix4 viewportMatrix(const Camera &cam) {
    (void)cam;
    return Matrix4::identity();  // TODO (A)
}
