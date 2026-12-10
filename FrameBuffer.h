// FrameBuffer.h - PERSON B
// Color image plus depth buffer for one camera. Pixel (0,0) is BOTTOM-LEFT.
#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <vector>
#include "Scene.h"

class FrameBuffer {
public:
    FrameBuffer(int width, int height);

    int width() const { return w; }
    int height() const { return h; }

    // Fill every pixel with bg and every depth value with +infinity.
    // Called once per camera so each image starts fresh.
    void clear(const Color &bg);

    // Depth test: if (x,y) is inside the image and z < depth(x,y),
    // store z and color c. Ignore out-of-range pixels.
    void setPixel(int x, int y, double z, const Color &c);

    const Color &getColor(int x, int y) const { return color[index(x, y)]; }

private:
    int w, h;
    std::vector<Color> color;
    std::vector<double> depth;
    int index(int x, int y) const { return y * w + x; }
};

#endif
