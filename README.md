# Renderer

A small OpenGL 4.2 renderer in C++20, built around a simple Entity-Component-System (ECS) architecture. It renders a walled, textured scene with a cubemap skybox, static models and a frame-by-frame animated character, viewed through a first-person camera.

## Features

- **ECS architecture**: entities are plain integer IDs; components live in sorted `ComponentSet<T>` containers; systems update them each frame.
- **OBJ mesh loading** with per-mesh pre-transforms, batched into shared vertex/element buffers.
- **Texture arrays** (`GL_TEXTURE_2D_ARRAY`) so several textures are drawn from one bound texture.
- **Cubemap skybox** (`texture/sky_*.png`).
- **Vertex animation**: the running character cycles through 19 OBJ keyframes (`mesh/Revy_run_*.obj`).
- **First-person camera** with mouse look and WASD movement.
- FPS counter in the window title.

## Requirements

- Windows with Visual Studio (MSVC, x64)
- CMake 3.12 or newer
- A GPU and driver supporting OpenGL 4.2 core profile

All third-party code is included in the repository:

| Dependency | Location |
|---|---|
| GLFW (headers + prebuilt static lib) | `dependencies/GLFW/`, `glfw3.lib` |
| glad (OpenGL loader) | `dependencies/glad/`, `src/glad.c` |
| GLM (math) | `dependencies/glm/` |
| stb_image (image loading) | `src/stb_image.h` |

## Building

```sh
cmake -S . -B build
cmake --build build --config Release
```

If `cmake` is not on your `PATH`, use the copy bundled with Visual Studio, e.g.
`C:/Program Files/Microsoft Visual Studio/18/Community/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe`.

The executable is `build/Release/window_tut.exe` (or `build/Debug/` for a Debug build).

## Running

Run the executable from any directory. Shader and asset paths are built at compile time from the `PROJECT_ROOT` define (the absolute source directory), so the working directory does not matter.

### Controls

| Input | Action |
|---|---|
| `W` / `S` | Move forward / backward |
| `A` / `D` | Strafe left / right |
| Mouse | Look around |
| `Esc` | Quit |

### Troubleshooting

If a shader fails to load or compile, some drivers (notably NVIDIA) still draw the geometry untransformed and in white. A centred white square means the shader program is broken; check the console output for the error.

## Project layout

```
src/
  main.cpp                 Entry point: creates the App, spawns entities, runs the loop
  config.h / config.cpp    Shared includes, ObjectType / AnimationType enums, helpers
  controller/app.*         Window + OpenGL setup, shader creation, main loop, frame timing
  components/              Plain data structs (transform, physics, render, animation, camera)
                           and ComponentSet<T>, the sorted entity→component store
  factories/factory.*      Creates entities and attaches their components
  factories/mesh_factory.* OBJ parsing and GPU buffer building
  factories/texture_factory.*  Texture array and cubemap loading
  systems/                 Motion, camera, animation and render systems
  view/shader.*            Shader compile/link helpers
  shaders/                 GLSL: sky, static geometry, and per-object shaders
mesh/                      OBJ models
texture/                   Textures and skybox faces
dependencies/              Vendored headers (GLFW, glad, KHR, GLM)
```

`src/LinearAlgebra.*` is left over from an earlier, pre-ECS version of the project and is not used.

## Adding an object

1. Add a value to `ObjectType` in `src/config.h`.
2. Load its mesh and texture in `RenderSystem::build_models()` (`src/systems/render_system.cpp`), recording its offset and element count.
3. Add a `make_*` method to `Factory` that allocates an entity and inserts its transform, render (and optionally physics/animation) components.
4. Call it from `main.cpp`.

Load any new asset with the `PROJECT_ROOT "/path/to/asset"` pattern.
