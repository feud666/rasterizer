#include "Transforms.h"
#include <cmath>

Matrix4 translationMatrix(const Translation &t) {
    return Matrix4(
                1,0,0,t.value.x,
                0,1,0,t.value.y,
                0,0,1,t.value.z,
                0,0,0,1
                        );  
}

Matrix4 scalingMatrix(const Scaling &s) {
    return Matrix4(
                    s.value.x,0,0,0,
                    0,s.value.y,0,0,
                    0,0,s.value.z,0,
                    0,0,0,1
                        );  
}

Matrix4 rotationMatrix(const Rotation &r) {
    double theta = r.angle * M_PI / 180.0;
    Vec3 u = normalize(r.axis);
    double ux = u.x;
    double uy = u.y;
    double uz = u.z;

    double c = std::cos(theta);
    double s = std::sin(theta);
    double t = 1 - c;

    return Matrix4(
        t*ux*ux + c,     t*ux*uy - s*uz,  t*ux*uz + s*uy,  0,
        t*ux*uy + s*uz,  t*uy*uy + c,     t*uy*uz - s*ux,  0,
        t*ux*uz - s*uy,  t*uy*uz + s*ux,  t*uz*uz + c,     0,
        0,               0,               0,               1
    );
}

Matrix4 modelingMatrix(const Scene &scene, const Instance &inst) {
    Matrix4 model = Matrix4::identity();
    for (const TransformRef &t : inst.transformations) {
        if (t.type == TRANSLATION) {
            model =  translationMatrix(scene.translations[t.index]) * model ;
        }
        else if (t.type == SCALING) {
            model = scalingMatrix(scene.scalings[t.index])* model ;
        }
        else if (t.type == ROTATION) {
            model =  rotationMatrix(scene.rotations[t.index])* model ;
        }
    }
    return model;
}

Matrix4 cameraMatrix(const Camera &cam) {

    Vec3 w = -normalize(cam.gaze);
    Vec3 u = normalize(cross(-w, cam.up));
    Vec3 v = normalize(cross(u, -w));

    Matrix4 rotation(
        u.x, u.y, u.z, 0,
        v.x, v.y, v.z, 0,
        w.x, w.y, w.z, 0,
        0,   0,   0,   1
    );

    return rotation * translationMatrix(Translation(-cam.position));
}

Matrix4 orthographicMatrix(const Camera &cam) {
    auto r = cam.right;
    auto l = cam.left;
    auto b = cam.bottom;
    auto t = cam.top;
    auto f = cam.far;
    auto n = cam.near;

    auto sx = 2/(r-l);
    auto sy = 2/(t-b);
    auto sz = -2/(f-n);

    auto tx = -(r+l)/(r-l);
    auto ty = -(t+b)/(t-b);
    auto tz = -(f+n)/(f-n);

    return translationMatrix(Translation(tx,ty,tz))*scalingMatrix(Scaling(sx,sy,sz));  
}

Matrix4 perspectiveMatrix(const Camera &cam) {
    auto f = cam.far;
    auto n = cam.near;

    return Matrix4(
                    n,0,0,0,
                    0,n,0,0,
                    0,0,f+n,f*n,
                    0,0,-1,0
                        ); 
}

Matrix4 projectionMatrix(const Camera &cam) {
    return cam.type == PERSPECTIVE ? perspectiveMatrix(cam) : orthographicMatrix(cam);
}

Matrix4 viewportMatrix(const Camera &cam) {

auto nx = cam.horRes ;
auto  ny = cam.verRes;

return translationMatrix(Translation((nx-1)/2.0,(ny-1)/2.0,0.5))*scalingMatrix(Scaling(nx/2.0,ny/2.0,0.5));
 
}
