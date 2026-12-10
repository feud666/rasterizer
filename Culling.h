// Culling.h - PERSON A
#ifndef CULLING_H
#define CULLING_H

#include "Scene.h"

// Returns true if the triangle (world-space, CCW from the front) faces
// away from the camera and should be culled.
//   n = cross(b - a, c - a)          (front-face normal)
//   view = a - camera.position       (camera -> triangle)
//   backface if dot(n, view) > 0
// Works for both orthographic and perspective cameras.
// Only called when scene.cullingEnabled is true.
bool isBackface(const Vec3 &a, const Vec3 &b, const Vec3 &c, const Camera &cam);

#endif
