// main.cpp - TOGETHER. Wires the pipeline; should need few changes once
// the modules are implemented.
//
// Parsing (done) -> per camera:
//   model (A) -> [culling (A)] -> camera (A) -> projection (A)
//   -> divide by w -> [wireframe: clip (B)] -> viewport (A)
//   -> rasterize lines / triangles with depth test (B) -> PPM (done)
#include <iostream>
#include "Scene.h"
#include "Parser.h"
#include "Transforms.h"
#include "Culling.h"
#include "FrameBuffer.h"
#include "Clipping.h"
#include "Raster.h"
#include "PPM.h"

static ScreenVertex toScreen(const Matrix4 &viewport, const Vec3 &ndc, const Color &c) {
    Vec4 p = viewport * Vec4(ndc, 1.0);
    ScreenVertex sv;
    sv.x = p.x;
    sv.y = p.y;
    sv.z = p.z;
    sv.color = c;
    return sv;
}

static void renderCamera(const Scene &scene, const Camera &cam) {
    FrameBuffer fb(cam.horRes, cam.verRes);
    fb.clear(scene.backgroundColor);  // fresh image + depth buffer per camera

    const Matrix4 viewProj = projectionMatrix(cam) * cameraMatrix(cam);
    const Matrix4 viewport = viewportMatrix(cam);

    for (size_t i = 0; i < scene.instances.size(); ++i) {
        const Instance &inst = scene.instances[i];
        const Mesh &mesh = scene.meshes[inst.meshIndex];
        const Matrix4 model = modelingMatrix(scene, inst);
        const Matrix4 mvp = viewProj * model;

        for (size_t t = 0; t < mesh.triangles.size(); ++t) {
            const Triangle &tri = mesh.triangles[t];
            Vec3 world[3], ndc[3];
            Color col[3];
            for (int k = 0; k < 3; ++k) {
                const Vertex &v = scene.vertices[tri.v[k]];
                world[k] = (model * Vec4(v.position, 1.0)).xyz();
                ndc[k] = (mvp * Vec4(v.position, 1.0)).divideByW();
                col[k] = v.color;
            }

            if (scene.cullingEnabled && isBackface(world[0], world[1], world[2], cam))
                continue;

            if (inst.mode == SOLID) {
                // Spec: solid meshes are fully visible, no clipping needed.
                fillTriangle(fb,
                             toScreen(viewport, ndc[0], col[0]),
                             toScreen(viewport, ndc[1], col[1]),
                             toScreen(viewport, ndc[2], col[2]));
            } else {
                for (int e = 0; e < 3; ++e) {
                    int a = e, b = (e + 1) % 3;
                    Vec3 p0 = ndc[a], p1 = ndc[b];
                    Color c0 = col[a], c1 = col[b];
                    if (clipLine(p0, c0, p1, c1))
                        drawLine(fb, toScreen(viewport, p0, c0), toScreen(viewport, p1, c1));
                }
            }
        }
    }

    writePPM(fb, cam.outputName);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <scene.json>\n";
        return 1;
    }
    Scene scene = parseScene(argv[1]);
    for (size_t i = 0; i < scene.cameras.size(); ++i)
        renderCamera(scene, scene.cameras[i]);
    return 0;
}
