# Rasterizer skeleton

Build: `make`  ->  `./rasterizer scene.json`

## Status and split

| File | Owner | Status |
|---|---|---|
| Math.h/.cpp | shared | done (Vec3, Vec4, Matrix4) |
| Scene.h | shared | done (all scene structs) |
| Parser.h/.cpp | shared | **done** (JSON reader) |
| PPM.h/.cpp | shared | **done** (P3 writer, clamp + truncate, top row first) |
| main.cpp | together | pipeline wired |
| Transforms.h/.cpp | **A** | TODO: translation, scaling, rotation around any axis, modeling matrix, camera, orthographic, perspective, viewport |
| Culling.h/.cpp | **A** | TODO: backface test |
| FrameBuffer.h/.cpp | **B** | TODO: clear, depth-tested setPixel |
| Clipping.h/.cpp | **B** | TODO: Liang-Barsky in NDC (wireframe only) |
| Raster.h/.cpp | **B** | TODO: midpoint line (all slopes), barycentric triangle fill, color and depth interpolation |

**Person A: geometry, from the scene to screen space.** Everything in
`Transforms` plus `isBackface`. Test by printing matrices with
`std::cout << M` and checking a few vertices of `sample.json` by hand.

**Person B: pixels, from screen space to the image.** `FrameBuffer`,
`clipLine`, `drawLine`, `fillTriangle`. You can test before A is done:
in a scratch main, make a `FrameBuffer`, draw hand-written `ScreenVertex`
lines and triangles, and save them with `writePPM`.

Until FrameBuffer::clear is written, the program outputs an all-black image
of the right size for every camera.

## Conventions
- Column vectors, `p' = M * p`. "Apply A then B" = `B * A`.
- All indices stored in structs are 0-based (JSON id - 1). The parser converts them.
- Colors stay `double` until the PPM writer clamps and truncates.
- Depth: smaller z = closer; depth buffer starts at +infinity.
- Pixel (0,0) is bottom-left; the PPM writer handles writing the top row first.
