// Clipping.h - PERSON B
#ifndef CLIPPING_H
#define CLIPPING_H

#include "Scene.h"

// Liang-Barsky line clipping against the NDC cube [-1,1]^3.
// Input: the two endpoints AFTER the perspective divide (NDC) with colors.
// On return, p0/p1 are moved to the clipped endpoints and their colors are
// linearly interpolated by the same t parameter.
// Returns false if the whole segment is outside (draw nothing).
// Used in WIREFRAME mode only.
bool clipLine(Vec3 &p0, Color &c0, Vec3 &p1, Color &c1);

#endif
