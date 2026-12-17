#ifndef TRANSFORMS_H
#define TRANSFORMS_H

#include "Scene.h"

Matrix4 translationMatrix(const Translation &t);

Matrix4 scalingMatrix(const Scaling &s);

Matrix4 rotationMatrix(const Rotation &r);

Matrix4 modelingMatrix(const Scene &scene, const Instance &inst);

Matrix4 cameraMatrix(const Camera &cam);

Matrix4 orthographicMatrix(const Camera &cam);

Matrix4 perspectiveMatrix(const Camera &cam);

Matrix4 projectionMatrix(const Camera &cam);

Matrix4 viewportMatrix(const Camera &cam);

#endif
