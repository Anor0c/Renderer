# CLAUDE.md

## Build

`cmake` is not on PATH. Use the copy bundled with Visual Studio (the one `build/CMakeCache.txt` was configured with):
`C:/Program Files/Microsoft Visual Studio/18/Community/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe`

### Running

CMake defines `PROJECT_ROOT` (the absolute source dir) for the target. Shader and texture paths are built from it (e.g. `PROJECT_ROOT "/src/shaders/vertex.txt"`, `PROJECT_ROOT "/texture/Voronoi.jpg"`), so they work regardless of the working directory. Use the same pattern for new asset loads.

If a shader fails to load or compile, NVIDIA drivers still draw the geometry, untransformed and in white. A centred white square means the shader program is broken; check the console output.

## Architecture

- **Entities** are plain `unsigned int` IDs with no registry object. `Factory::entities_made` is the only ID allocator (monotonically increasing; no reuse/destruction).
- `src/Triangle.cpp`, `src/Material.cpp`, `src/LinearAlgebra.cpp` are leftover from the pre-ECS version of the tutorial. They're still compiled into the target (see `CMakeLists.txt`) but are dead code — nothing calls them, though `main.cpp` still `#include`s `Triangle.h` and `Material.h`.
