#ifndef RASTER_H
#define RASTER_H

#include "Scene.h"
#include "FrameBuffer.h"
void drawLine(FrameBuffer &fb, const ScreenVertex &a, const ScreenVertex &b);
void fillTriangle(FrameBuffer &fb, const ScreenVertex &a, const ScreenVertex &b,
                  const ScreenVertex &c);

#endif
