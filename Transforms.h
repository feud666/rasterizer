// Transforms.h - PERSON A
// Every function returns a 4x4 matrix for column vectors (p' = M * p).
#ifndef TRANSFORMS_H
#define TRANSFORMS_H

#include "Scene.h"

// Translation by t.
Matrix4 translationMatrix(const Translation &t);

// Scaling by s (about the origin).
Matrix4 scalingMatrix(const Scaling &s);

// Rotation of r.angle DEGREES, counter-clockwise when looking down the
// axis direction toward the origin, around the axis through (0,0,0) and
// r.axis. Normalize the axis first. Either the Rodrigues formula or the
// "align axis to x/z, rotate, undo" method from the lectures works.
Matrix4 rotationMatrix(const Rotation &r);

// Compose an instance's transformations IN THE ORDER LISTED:
// for each ref: M = T_ref * M  (later transforms multiply on the left).
Matrix4 modelingMatrix(const Scene &scene, const Instance &inst);

// Camera (viewing) transform. g = normalize(gaze), u = normalize(g x up),
// v = normalize(u x g), w = -g. Result = R(u,v,w) * T(-position).
Matrix4 cameraMatrix(const Camera &cam);

// Orthographic projection mapping the box l..r, b..t, -n..-f to [-1,1]^3.
Matrix4 orthographicMatrix(const Camera &cam);

// Perspective projection = Ortho * P2O (perspective-to-orthographic).
// The result needs a divide by w afterwards (Vec4::divideByW).
Matrix4 perspectiveMatrix(const Camera &cam);

// Chooses orthographicMatrix or perspectiveMatrix by cam.type.
Matrix4 projectionMatrix(const Camera &cam);

// Viewport: maps NDC [-1,1] to pixel coordinates
// x in [-0.5, horRes-0.5], y in [-0.5, verRes-0.5], z in [0,1].
Matrix4 viewportMatrix(const Camera &cam);

#endif
