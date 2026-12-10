// PPM.cpp - DONE (shared).
#include "PPM.h"
#include <cstdio>
#include <iostream>
#include <string>

namespace {
int toByte(double v) {
    if (v < 0.0) v = 0.0;
    if (v > 255.0) v = 255.0;
    return (int)v;  // truncation, as the spec asks (254.9 -> 254)
}
}  // namespace

void writePPM(const FrameBuffer &fb, const std::string &filename) {
    const int w = fb.width(), h = fb.height();
    std::string out;
    out.reserve((size_t)w * h * 12 + 64);

    char buf[64];
    out += "P3\n# ";
    out += filename;
    std::snprintf(buf, sizeof buf, "\n%d %d\n255\n", w, h);
    out += buf;

    for (int y = h - 1; y >= 0; --y) {  // top row first
        for (int x = 0; x < w; ++x) {
            const Color &c = fb.getColor(x, y);
            int n = std::snprintf(buf, sizeof buf, x ? " %d %d %d" : "%d %d %d",
                                  toByte(c.r), toByte(c.g), toByte(c.b));
            out.append(buf, n);
        }
        out += '\n';
    }

    FILE *f = std::fopen(filename.c_str(), "wb");
    if (!f) {
        std::cerr << "Cannot write " << filename << "\n";
        return;
    }
    std::fwrite(out.data(), 1, out.size(), f);
    std::fclose(f);
}
