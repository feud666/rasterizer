#include "Clipping.h"

bool clipLine(Vec3 &p0, Color &c0, Vec3 &p1, Color &c1) {
    double dx= p1.x-p0.x;
    double dy= p1.y-p0.y;
    double dz= p1.z-p0.z;

    double p[6]= {-dx, dx,-dy, dy,-dz,dz };
    double q[6]= { p0.x+ 1, 1- p0.x,p0.y+ 1, 1- p0.y,
                    p0.z+ 1, 1- p0.z };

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

    Vec3 start= p0;
    Color startColor= c0;
    Color dc= c1- c0;

    p0= Vec3(start.x + dx * tEnt, start.y + dy * tEnt, start.z + dz * tEnt);
    c0= startColor+ dc*tEnt;
    p1= Vec3(start.x + dx * tLeave, start.y + dy*tLeave, start.z + dz*tLeave);
    c1= startColor+ dc*tLeave;

    return true;
}