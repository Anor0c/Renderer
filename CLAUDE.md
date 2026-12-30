# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Purpose

This is a learning project: the user is learning OpenGL by following a tutorial. The goal is for the user to understand and write the code themselves.

- Do not modify files on your own initiative; let the user make the changes. Only edit when the user explicitly asks you to make the edit. A question, a bug report or "how do I do X" is not such a request.
- Instead, explain: point to the relevant `file:line`, say what is wrong or what to change and why, and describe the OpenGL concept involved. Short illustrative snippets in the reply are fine.
- Reading files, building and running to diagnose a problem are fine.

The tutorial is GetIntoGameDev's OpenGL series (link in `README.md`).

## Build

`cmake` is not on PATH (neither is `git`). Use the copy bundled with Visual Studio, from PowerShell:

```powershell
$cmake = "C:/Program Files/Microsoft Visual Studio/18/Community/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe"
& $cmake -S . -B build                              # first time, or if build/ is missing
& $cmake --build build --config Release --parallel  # -> build/Release/window_tut.exe
```

New `.cpp` files must be added by hand to `add_executable` in `CMakeLists.txt`. There are no tests and no linter.

### Running

CMake defines `PROJECT_ROOT` (the absolute source dir) for the target. Shader, mesh and texture paths are built from it (e.g. `PROJECT_ROOT "/src/shaders/main.vert"`), so they work regardless of the working directory. Use the same pattern for new asset loads. Shaders are read at startup, so editing one needs a restart but no rebuild.

If a shader fails to load or compile, NVIDIA drivers still draw the geometry, untransformed and in white. A centred white square means the shader program is broken; check the console output.

## Architecture

`App` owns the window, the shader programs, the `ComponentSet`s and the systems. `Factory` and the systems hold references to those sets. `main.cpp` spawns entities through `Factory`, then calls `set_up_opengl()` before `make_systems()`: the system constructors look up uniforms in the compiled shaders. Each frame runs motion, camera (which also handles input), animation, then render.

- **Entities** are plain `unsigned int` IDs with no registry object. `Factory::entities_made` is the only ID allocator (monotonically increasing; no reuse/destruction).
- **`ComponentSet<T>`** keeps parallel `entities`/`components` vectors sorted by ID.
  - `insert` only works in ascending ID order: its shift loop never decrements `i`, so an out-of-order insert hangs.
  - `get_component` does not report a missing entity; it returns some other entity's component.
- **Shaders are identified by their index** in `App::shaders`: 0 = sky, 1 = static geometry (vertices already in world space, no `model` uniform), 2 = per-object models. `CameraSystem` and `RenderSystem` hardcode these indices, so the order in `App::set_up_opengl` matters.
- **Texture units**: 0 = `material` (2D array), 1 = `sky` (cubemap).
- **Meshes are batched** by `RenderSystem` into two VAO/texture-array pairs: index 0 is the static scene (`build_geometry`), index 1 is all the movable models (`build_models`).
  - Models are drawn from the shared index buffer using `offsets[objectType][animType]` and `elementCounts[objectType]`. `MeshFactory::elementCount` accumulates, so it must be reset between models.
  - Animation frames are consecutive meshes in that buffer, so every frame must have the same element count. The frame count (19) is repeated in `Factory::make_revy`.
  - The texture layer is baked into each vertex as the third texture coordinate.
- **Adding a model** touches `ObjectType` in `config.h`, `RenderSystem::build_models` (mesh, offset, element count, texture layer and array size), a `Factory::make_*` method and `main.cpp`.
- **Textures** go into fixed 1024x1024 storage (arrays and cubemap), and `TextureFactory` does not check for load failures or size.
- **Conventions**: Z is up; `eulers` are in degrees, with z = yaw and y = pitch. Rendering applies only yaw to models.
- `src/LinearAlgebra.cpp` is left over from the pre-ECS version. It is still compiled but nothing uses it.
