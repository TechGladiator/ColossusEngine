# Colossus Engine

Colossus Engine is an experimental C++ game engine and visual editor built for fast solo-developer prototyping. It is intentionally small in scope: the goal is a practical, understandable, extensible foundation for simple 3D games, not feature parity with Unreal, Unity, or Godot.

## Project Goals

- keep the engine small but real
- prioritize editor-first workflow and rapid iteration
- support simple 3D scene assembly early
- keep architecture clean enough for later physics, scripting, audio, and rendering upgrades
- avoid AAA-scale complexity and overengineering

## Current Phase 1 Features

- CMake-based multi-target project layout
- engine runtime with application loop, layers, events, logging, and GLFW windowing
- OpenGL bootstrap through GLAD
- simple scene model with UUID entities and core components
- YAML scene serialization and deserialization
- visual editor shell with dockspace, hierarchy, inspector, viewport, toolbar, and console
- editor camera with fly/orbit style controls
- off-screen viewport rendering with a lit cube and editor grid
- sandbox runtime executable demonstrating engine usage

## Current Phase 2 Additions

- filesystem-backed asset registry with stable UUID handles derived from asset paths
- content browser panel for browsing `Sandbox/Assets`
- basic OBJ static mesh import
- basic texture loading for `.ppm`, `.png`, `.jpg`, and `.bmp`
- simple material flow with albedo tint and optional texture assignment
- mesh and texture assignment from the inspector using the selected content browser asset
- edit/play mode switching with scene duplication so edit data is preserved
- lightweight runtime behavior through a `SpinComponent` for prototype testing

## Why The Scope Is Intentionally Limited

Colossus Engine is being shaped for one developer. That means the first milestone focuses on a narrow but solid vertical slice:

- create entities
- edit transforms
- render a simple 3D scene
- save and load scenes
- keep the codebase easy to extend later

Advanced rendering, physics, asset pipelines, animation systems, and scripting are roadmap items, not Phase 1 requirements.

## Build Instructions (Windows)

Recommended setup uses CMake and `vcpkg`.

Install dependencies:

- `glfw3`
- `glad`
- `glm`
- `yaml-cpp`
- `imgui`
- `imguizmo`

Example configure step:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Debug
```

Targets:

- `ColossusEditor`
- `ColossusSandbox`

## Folder Structure

```text
/ColossusEngine
  /CMake
  /Engine
    /Core
    /Platform
    /Renderer
    /Scene
    /Serialization
    /Assets
    /ECS
    /Physics
    /Audio
    /Scripting
    /Utilities
  /Editor
    /Panels
    /Widgets
    /Commands
    /Resources
  /Sandbox
  /ThirdParty
```

## Roadmap

Planned follow-up work after the foundation is stable:

- mesh and texture import through Assimp
- richer material system
- native gameplay component pattern
- physics integration hook-up
- audio system integration
- plugin/module registration
- prefabs
- animation
- particles
- terrain
- packaging/export pipeline
- better editor tooling
- improved materials and PBR
