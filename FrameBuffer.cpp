#include "FrameBuffer.h"

FrameBuffer::FrameBuffer(int width, int height)
    : w(width), h(height), color(width * height), depth(width * height) {}

void FrameBuffer::clear(const Color &bg) {
    (void)bg;
    // TODO (B): fill color with bg, depth with std::numeric_limits<double>::infinity()
}

void FrameBuffer::setPixel(int x, int y, double z, const Color &c) {
    (void)x; (void)y; (void)z; (void)c;
    // TODO (B): bounds check + depth test, then write
}
