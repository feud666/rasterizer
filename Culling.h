#ifndef CULLING_H
#define CULLING_H

#include "Scene.h"

bool isBackface(const Vec3 &a, const Vec3 &b, const Vec3 &c, const Camera &cam);

#endif
