#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H
#include "Scene.h"

class FrameBuffer {
public:
    FrameBuffer(int width, int height);
    int width() const { return w; }
    int height() const { return h; }
    void clear(const Color &bg);
    void setPixel(int x, int y, double z, const Color &c);
    const Color &getColor(int x, int y) const { return color[index(x, y)]; }
private:
    int w, h;
    std::vector<Color> color;
    std::vector<double> depth;
    int index(int x, int y) const { return y * w + x; }
};

#endif
