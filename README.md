# Software rasterizer

Renders JSON scenes to PPM images with the forward rendering pipeline.

Build: `make`  ->  `./rasterizer scene.json`

One image per camera is written to the current directory.

## Files

| File | Owner | Contents |
|---|---|---|
| main.cpp | shared | runs the pipeline for each camera |
| Math.h/.cpp | shared | Vec3, Vec4, Matrix4 |
| Scene.h | shared | scene structs |
| Parser.h/.cpp | shared | JSON reader |
| PPM.h/.cpp | shared | P3 image writer |
| Transforms.h/.cpp | A | modeling, camera, projection and viewport matrices |
| Culling.h/.cpp | A | backface test |
| FrameBuffer.h/.cpp | B | color buffer and depth test |
| Clipping.h/.cpp | B | Liang-Barsky line clipping before the divide by w (wireframe only) |
| Raster.h/.cpp | B | midpoint lines, barycentric triangle fill |

## Conventions
- Column vectors, `p' = M * p`. "Apply A then B" = `B * A`.
- All indices stored in structs are 0-based (JSON id - 1). The parser converts them.
- Colors stay `double` until the PPM writer clamps and truncates.
- Depth: smaller z = closer; depth buffer starts at +infinity.
- Pixel (0,0) is bottom-left; the PPM writer handles writing the top row first.
