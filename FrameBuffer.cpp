#include "FrameBuffer.h"
#include <limits>
#include <algorithm>

FrameBuffer::FrameBuffer(int width, int height)
    : w(width), h(height), color(width*height), depth(width*height) {}

void FrameBuffer::clear(const Color &bg) {
    std::fill(color.begin(),color.end(),bg);
    std::fill(depth.begin(),depth.end(),std::numeric_limits<double>::infinity());
}

void FrameBuffer::setPixel(int x, int y, double z, const Color &c) {
    if (x<0 || x>=w || y<0 || y>=h) return;
    int i = index(x,y);
    if (z < depth[i]) {
        depth[i]= z; color[i]= c;
    }
}
