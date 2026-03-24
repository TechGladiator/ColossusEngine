# Colossus Engine

Colossus Engine is an experimental C++ game engine and visual editor built for one developer who wants a real 3D prototyping workflow without dragging in AAA scope. The project is intentionally small, practical, and editor-first: enough structure to build simple prototype games now, and enough separation to extend rendering, physics, scripting, audio, and tooling later.

The branding direction comes from TechGladiator: a combination of practical engineering and heavy, durable tooling. Colossus Engine is not trying to compete with Unreal, Unity, or Godot on feature breadth. The goal is a manageable foundation that opens fast, renders a scene, edits entities cleanly, and stays understandable as it grows.

## Current Phase 1 Features

- CMake-based project layout for engine, editor, and sandbox applications
- Core application loop with layers, timestep handling, logging, and events
- GLFW window/bootstrap and OpenGL initialization through GLAD
- Dear ImGui dockspace editor shell with a dark theme
- Editor panels:
  - Scene Hierarchy
  - Inspector
  - Content Browser
  - Console
  - Viewport
- Minimal scene/entity system powered by EnTT
- Built-in components:
  - UUID / ID
  - Tag
  - Transform
  - Camera
  - Light
  - Mesh Renderer
- Simple 3D scene rendering:
  - static cube mesh
  - directional lighting
  - editor grid
  - editor camera orbit/fly controls
- Scene serialization to a human-readable JSON-based `.colossus` format
- Sandbox runtime app showing how gameplay code can sit on top of the engine
- Future-facing stubs for physics, audio, and scripting

## Scope

Colossus Engine is deliberately constrained.

- It is a prototype-friendly engine foundation, not a full production engine.
- It prioritizes a few complete workflows over many incomplete systems.
- It avoids advanced rendering, complex physics, visual scripting, and large pipeline work in v1.
- It is designed so one developer can realistically maintain and extend it.

## Folder Structure

```text
ColossusEngine/
├─ Engine/
│  ├─ Core/
│  ├─ Platform/
│  ├─ Renderer/
│  ├─ Scene/
│  ├─ Assets/
│  ├─ Serialization/
│  ├─ ECS/
│  ├─ Utilities/
│  ├─ Physics/
│  ├─ Audio/
│  └─ Scripting/
├─ Editor/
│  ├─ Panels/
│  ├─ Widgets/
│  └─ Commands/
├─ Sandbox/
│  └─ Assets/
├─ ThirdParty/
├─ CMake/
├─ CMakeLists.txt
└─ README.md
```

## Dependencies

The engine expects the following libraries:

- OpenGL
- GLFW
- GLAD
- GLM
- EnTT
- Dear ImGui with GLFW + OpenGL3 bindings
- ImGuizmo
- nlohmann-json

The default CMake files are aimed at a Windows desktop workflow and work best with `vcpkg`.

Recommended `vcpkg` packages:

```powershell
vcpkg install glad glfw3 glm entt nlohmann-json imgui[glfw-binding,opengl3-binding] imguizmo
```

If `ImGuizmo` is not available through your package setup, vendor it under `ThirdParty/ImGuizmo`.

## Build Instructions (Windows)

Example configure/build flow with `vcpkg`:

```powershell
cmake -S . -B build `
  -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake

cmake --build build --config Debug
```

Expected binaries:

- `build/bin/ColossusEditor.exe`
- `build/bin/ColossusSandbox.exe`

## Phase 1 Workflow

After building, the current target workflow is:

1. Launch `ColossusEditor`
2. Create or open a scene
3. Add entities from the hierarchy context menu
4. Select entities and edit transforms/components in the Inspector
5. Use translate/rotate/scale gizmos in the viewport
6. Save the scene as a `.colossus` file
7. Launch `ColossusSandbox` to inspect runtime-side engine usage

## Roadmap

Planned next steps after this foundation:

- Play mode with scene duplication and restore
- Better content browser and asset registry workflows
- Assimp mesh import and texture import
- Material improvements and a cleaner asset pipeline
- Native gameplay module patterns and lightweight scripting hooks
- Physics integration layer
- Audio system integration layer
- Prefabs
- Animation
- Particle systems
- Terrain
- Navigation / navmesh
- Better editor tooling and scene workflows
- PBR / improved material model
- Packaging / export pipeline
- Plugin and module registration
- Visual scripting as future work only after the core stays stable

## Notes

- Rendering is intentionally simple and readable.
- Realism-focused rendering is out of scope for Phase 1.
- The current content browser is intentionally lightweight.
- Physics, audio, and scripting files are scaffolds for future implementation, not production systems yet.
