#include "Clipping.h"

bool clipLine(Vec4 &p0, Color &c0, Vec4 &p1, Color &c1) {
    double dx= p1.x-p0.x;
    double dy= p1.y-p0.y;
    double dz= p1.z-p0.z;
    double dw= p1.w-p0.w;

    double p[6]= {-(dw+dx), -(dw-dx),-(dw+dy), -(dw-dy),-(dw+dz),-(dw-dz) };
    double q[6]= { p0.w+ p0.x, p0.w- p0.x,p0.w+ p0.y, p0.w- p0.y,
                    p0.w+ p0.z, p0.w-p0.z };

    double tEnt= 0.0;
    double tLeave= 1.0;

    for (int i= 0; i < 6; i++) {
        if (p[i] == 0) {
            if (q[i]< 0) return false;
        }
         else {
            double t= q[i]/p[i];
            if (p[i] < 0) {
                if (t> tEnt) tEnt= t;
            } 
            else {
                if (t< tLeave) tLeave= t;
            }
        }
    }

    if (tEnt > tLeave) return false;

    Vec4 start= p0;
    Color startColor= c0;
    Color dc= c1- c0;

    p0= Vec4(start.x + dx * tEnt, start.y + dy * tEnt, start.z + dz * tEnt, start.w + dw * tEnt);
    c0= startColor+ dc*tEnt;
    p1= Vec4(start.x + dx * tLeave, start.y + dy*tLeave, start.z + dz*tLeave, start.w + dw*tLeave);
    c1= startColor+ dc*tLeave;

    return true;
}