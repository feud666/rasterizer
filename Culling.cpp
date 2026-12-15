#include "Culling.h"

bool isBackface(const Vec3 &a, const Vec3 &b, const Vec3 &c, const Camera &cam) {

    const Vec3 n = cross(b -a, c-a);
    return dot(n, a-cam.position)> 0;  
}
