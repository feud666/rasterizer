// Raster.h - PERSON B
#ifndef RASTER_H
#define RASTER_H

#include "Scene.h"
#include "FrameBuffer.h"

// Midpoint line algorithm from a to b, for ALL slopes (|m|<=1 and |m|>1,
// both directions). Linearly interpolate color AND depth along the line
// and write through fb.setPixel (so the depth test applies).
void drawLine(FrameBuffer &fb, const ScreenVertex &a, const ScreenVertex &b);

// Fill triangle abc using barycentric coordinates:
//  - loop over the bounding box clamped to the image,
//  - compute alpha, beta, gamma with the line equations f01, f12, f20,
//  - pixel is inside if all three are >= 0,
//  - color = alpha*ca + beta*cb + gamma*cc, same for depth z.
void fillTriangle(FrameBuffer &fb, const ScreenVertex &a, const ScreenVertex &b,
                  const ScreenVertex &c);

#endif
