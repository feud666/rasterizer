#include "Raster.h"
#include <cmath>
#include <algorithm>
#include <cstdio>


static int clampToRange(int value, int maxValue) {
    return std::max(0, std::min(value, maxValue));
}

void drawLine(FrameBuffer &fb, const ScreenVertex &a, const ScreenVertex &b) {
    int x0= clampToRange((int)std::round(a.x), fb.width()-1);
    int y0= clampToRange((int)std::round(a.y), fb.height()-1);
    int x1= clampToRange((int)std::round(b.x), fb.width()-1);
    int y1= clampToRange((int)std::round(b.y), fb.height()-1);

    int dx= std::abs(x1-x0);
    int dy= std::abs(y1-y0);

    bool mostlyHorizontal= dx>=dy;
    bool wrongDirection= mostlyHorizontal ? x1<x0 : y1<y0;
    if (wrongDirection) {
        drawLine(fb, b, a);
        return;
    }

    int step_x= (x1>=x0) ? 1:-1;
    int step_y= (y1>= y0) ? 1:-1;
    int steps= (dx>dy) ? dx: dy;

    int x= x0;
    int y= y0;
    int error= 0;

    for (int i= 0; i <= steps; i++) {
        double t= (steps==0) ? 0.0 : (double)i / steps;
        Color color(std::fma(b.color.r - a.color.r, t, a.color.r),
                    std::fma(b.color.g - a.color.g, t, a.color.g),
                    std::fma(b.color.b - a.color.b, t, a.color.b));
        double z= a.z + (b.z-a.z)*t;

        fb.setPixel(x, y, z, color);

        if (dx>dy) {
            x += step_x;
            error += 2*dy;
            if (error>dx) {
                y += step_y;
                error -= 2*dx;
            }

        }
         else {
            y += step_y;
            error += 2*dx;
            if (error>dy) {
                x += step_x;
                error-= 2*dy;
            }
        }
    }
}

static double line_value(const ScreenVertex &p, const ScreenVertex &q,
                         double x, double y) {
    return x*(p.y-q.y) +    y*(q.x-p.x) + p.x*q.y-p.y*q.x;
}

void fillTriangle(FrameBuffer &fb, const ScreenVertex &a, const ScreenVertex &b,
                  const ScreenVertex &c) {

    int min_x= (int)std::floor(std::min({a.x, b.x, c.x}));
    int max_x= (int)std::ceil(std::max({a.x, b.x, c.x}));
    int min_y= (int)std::floor(std::min({a.y, b.y, c.y}));
    int max_y= (int)std::ceil(std::max({a.y, b.y, c.y}));

    if (min_x<0) min_x= 0;
    if (min_y<0) min_y= 0;
    if (max_x>fb.width()-1)  max_x= fb.width()-1;
    if (max_y>fb.height()-1) max_y= fb.height()-1;
    double full_a= line_value(b, c, a.x, a.y);
    double full_b= line_value(c, a, b.x, b.y);
    double full_c= line_value(a, b, c.x, c.y);
    //printf("a=(%.2f,%.2f,%.3f) b=(%.2f,%.2f,%.3f) c=(%.2f,%.2f,%.3f)\n", a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z);
    //printf("box x=[%d,%d] y=[%d,%d] full=(%.3f,%.3f,%.3f)\n", min_x, max_x, min_y, max_y, full_a, full_b, full_c);


    if (full_a==0 || full_b==0 || full_c==0) return;



    for (int y= min_y; y <= max_y; y++) {
        for (int x= min_x; x <= max_x; x++) {
            double alpha= line_value(b,c,x,y) / full_a;
            double beta= line_value(c,a,x,y) / full_b;
            double gamma= line_value(a,b,x,y) / full_c;
//
//            if (x==200 && y==150) printf("alpha=%.3f beta=%.3f gamma=%.3f sum=%.3f\n", alpha, beta, gamma, alpha+beta+gamma);
//
            if (alpha >= 0 && beta >= 0 && gamma >= 0) {
                Color color= a.color + (b.color-a.color)*beta + (c.color-a.color)*gamma;
                double z= a.z + (b.z-a.z)*beta + (c.z-a.z)*gamma;
                fb.setPixel(x, y, z, color);
            }
        }
    }
}
