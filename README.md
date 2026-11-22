# Colossus Engine

[![Tests](https://github.com/techgladiator/colossusengine/actions/workflows/cmake-multi-platform.yml/badge.svg)](https://github.com/techgladiator/colossusengine/actions/workflows/cmake-multi-platform.yml)

Colossus Engine is an experimental C++ game engine and visual editor built for fast solo-developer prototyping. It is intentionally small in scope: the goal is a practical, understandable, extensible foundation for simple 3D games, not feature parity with Unreal, Unity, or Godot.

This project is being built using Cursor (now Grok Build) and Grok Bot.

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

## Current Phase 3 Additions

- application-owned module registry for engine subsystems and future plugin-style extensions
- physics scaffolding with `Rigidbody` and `BoxCollider` scene components plus placeholder velocity/gravity integration
- audio scaffolding with `AudioSource` and `AudioListener` scene components plus simulated runtime state
- native scripting scaffolding with behavior-name-based `NativeScript` components
- built-in `HoverSpin` sample script for quick runtime tests
- editor inspector support for all new Phase 3 components

## Dark Souls-Inspired Sandbox Prototype

The sandbox now boots into `Sandbox/Assets/Scenes/DarkSoulsPrototype.colscene`, a combat-focused micro vertical slice that demonstrates how far the current runtime systems can already be pushed without introducing a separate gameplay framework.

Player and enemy controllers live in `Sandbox/Scripts` and are registered by both the sandbox and the editor before runtime starts. `HoverSpin` remains the engine's built-in sample script.

### What It Demonstrates

- scripted player controller with movement, dodge bursts, and attack-state feedback
- enemy behaviors implemented as native scripts with collision-driven lunge reactions
- fixed-timestep rigidbody motion and collider overlap events driving script callbacks
- scene-authored atmosphere setup (directional light, arena floor, bonfire prop)
- serialized tuning values for script parameters that can be edited from the inspector

### Sandbox Controls

- `W / A / S / D`: move the player knight
- `Space`: dodge burst
- `Left Mouse`: attack pulse (visualized through emissive color shift)

This is intentionally a **prototype slice**, not a full commercial Soulslike implementation; the goal is to showcase the current engine architecture and editor workflow in a recognizable, gameplay-forward format.

## Current Phase 4 Progress

- instance-backed native script lifecycle with `OnCreate`, `OnDestroy`, `OnUpdate`, `OnCollisionEnter`, and `OnCollisionExit`
- per-entity native script parameter editing in the inspector for `float`, `int`, `bool`, and `string` values
- native script parameter serialization so tuning data persists in scene files
- fixed-timestep runtime physics stepping at 60 Hz instead of direct per-frame integration
- lightweight overlap-based collision enter/exit dispatch routed into native scripts
- inspector support for rigidbody constraints and box collider trigger mode
- play mode scene cloning and teardown so runtime state does not overwrite edit scene data

## Phase 4 Status (Gameplay + Runtime Foundations)

### Goals

- turn Phase 3 scaffolding into practical gameplay systems usable in small prototype levels
- improve runtime determinism and component update flow to reduce editor/play inconsistencies
- establish a stable path for moving from test scenes to reusable gameplay content

### Status Snapshot (April 16, 2026)

1. **Native Script Lifecycle v1** - Mostly Complete
   - instance-backed lifecycle is implemented with runtime-created script instances and `OnCreate`, `OnDestroy`, and `OnUpdate`
   - collision hooks are implemented and routed through `OnCollisionEnter` and `OnCollisionExit`
   - inspector editing and scene serialization exist for per-entity `float`, `int`, `bool`, and `string` parameters
   - runtime safety checks and console errors exist for missing class bindings, missing registered classes, and lifecycle exceptions
   - remaining gap: parameter editing is generic/manual rather than driven by per-script field definitions

2. **Physics Step Improvements** - Mostly Complete
   - play mode uses a fixed 60 Hz accumulator-based simulation step
   - collision enter/exit events are tracked and forwarded to native scripts
   - rigidbody constraints and collider trigger mode are exposed in the inspector and serialized
   - remaining gaps: physics is still overlap-only with no collision resolution, and trigger mode currently exists as data/UI without specialized trigger behavior

3. **Audio Playback Backend Integration** - Not Complete
   - audio is still a stub backend with simulated playing state only
   - `play/stop/loop/volume/pitch` backend behavior is not fully implemented
   - one-shot SFX playback from scripts/components is not implemented
   - listener synchronization with an active runtime camera/entity is not implemented

4. **Prefab Prototype Pipeline** - Not Started
   - no prefab asset type exists yet
   - no prefab save/apply/revert workflow exists yet
   - no prefab linkage or override indicators exist in the hierarchy or inspector

5. **Play Mode Reliability & Debug Tooling** - Partial
   - edit/play scene duplication and runtime teardown are in place
   - runtime systems now expose lightweight diagnostics for script instances, collision pairs, and audio voices
   - runtime errors can now carry optional entity context in log entries for future editor/debug tooling
   - remaining gaps: no dedicated runtime debug panel, no clickable object-context console flow yet, and no automated repeated play-mode reset stress coverage yet

### Planned Deliverables

1. **Native Script Lifecycle v1**
   - replace behavior-name lookup with instance-backed script lifecycle (`OnCreate`, `OnDestroy`, `OnUpdate`)
   - allow per-entity script parameter editing in inspector for simple tuning values (float/int/bool/string)
   - add runtime safety checks and clear console errors for missing/invalid script bindings

2. **Physics Step Improvements**
   - convert placeholder per-frame integration to fixed-timestep simulation in play mode
   - add collision event hooks (`OnCollisionEnter` / `OnCollisionExit`) routed to native scripts
   - expose rigidbody constraints and collider trigger mode in inspector

3. **Audio Playback Backend Integration**
   - replace simulated audio state with a minimal real backend (play/stop/loop/volume/pitch)
   - support one-shot SFX playback from scripts and scene components
   - ensure listener synchronization with active runtime camera/entity

4. **Prefab Prototype Pipeline**
   - introduce prefab asset type for reusable entity hierarchies
   - implement save/apply/revert workflow between scene instances and prefab source
   - show prefab linkage and override indicators in hierarchy/inspector

5. **Play Mode Reliability & Debug Tooling**
   - add deterministic scene clone/reset rules across repeated play sessions
   - create a lightweight runtime debug panel (entity count, script count, physics contacts, audio voices)
   - improve runtime error surfacing with clickable object context where possible

### Remaining Phase 4 Work (Dependency Order)

1. **Add runtime diagnostics plumbing**
   - expose script instance counts, active collision pair counts, and audio voice counts from runtime systems
   - extend log entries with optional entity/object context so editor UI can target the source of runtime errors
   - status: implemented for engine/runtime plumbing; editor-facing panel and interaction still pending

2. **Finish the audio backend**
   - replace simulated audio state with a minimal real playback path
   - add `play`, `stop`, `loop`, `volume`, and `pitch` support on `AudioSource`
   - add one-shot SFX playback hooks usable from scripts and runtime components
   - sync the active listener to the runtime camera or primary listener entity

3. **Add play-mode reliability regression coverage**
   - create automated coverage for repeated play/stop cycles
   - verify runtime-only state is discarded and edit-scene data remains unchanged after repeated sessions

4. **Implement prefab assets and serialization**
   - introduce a prefab asset type for reusable entity hierarchies
   - support prefab instancing and source data round-tripping

5. **Build prefab editor workflow**
   - add save/apply/revert flows between prefab instances and prefab sources
   - surface prefab links and override state in the hierarchy and inspector

6. **Add the runtime debug panel**
   - build a lightweight panel on top of the diagnostics data above
   - show entity count, script count, physics contacts, audio voices, and recent runtime errors with object context where possible

### Success Criteria

- one sample prototype scene can be built using scripts + physics + audio without engine code changes
- entering/exiting play mode 20 consecutive times leaves edit scene data unchanged
- prefab workflow supports creating a prefab, instancing it multiple times, and applying source changes
- runtime debug panel exposes enough information to diagnose common script/physics/audio issues

### Deferred Out of Phase 4

- full visual scripting
- advanced physics backend features (continuous collision, joints, character controller)
- animation state machines
- network replication
- shipping/export pipeline

## Why The Scope Is Intentionally Limited

Colossus Engine is being shaped for one developer. That means the first milestone focuses on a narrow but solid vertical slice:

- create entities
- edit transforms
- render a simple 3D scene
- save and load scenes
- keep the codebase easy to extend later

Advanced rendering, physics, asset pipelines, animation systems, and scripting are roadmap items, not Phase 1 requirements.

## Windows Setup From Scratch

This project is built with CMake, Visual Studio 2022, and `vcpkg`.

### 1. Install required tools

Install these components on a new machine:

- Visual Studio 2022 with the `Desktop development with C++` workload
- CMake 3.24 or newer
- Git

### 2. Clone the repository

```powershell
git clone https://github.com/TechGladiator/ColossusEngine.git
cd ColossusEngine
```

### 3. Install `vcpkg`

Clone and bootstrap `vcpkg` somewhere stable on your machine:

```powershell
git clone https://github.com/microsoft/vcpkg E:\dev\vcpkg
E:\dev\vcpkg\bootstrap-vcpkg.bat
```

Install the libraries used by Colossus Engine:

```powershell
E:\dev\vcpkg\vcpkg install glfw3 glad glm yaml-cpp "imgui[core,docking-experimental,glfw-binding,opengl3-binding]" imguizmo --triplet x64-windows
```

> `ColossusEditor` requires Dear ImGui docking + GLFW/OpenGL backend headers (for example `imgui_impl_glfw.h`), so the `imgui` features above are required.
>
> If you previously installed `imgui` without these features, run:
> `vcpkg remove imgui --triplet <triplet>` and then re-run the install command.
>
> Keep the package spec quoted exactly as shown, especially in shells like `zsh` that treat `[]` as glob patterns.

### 4. Point CMake at `vcpkg`

Choose one of these options.

Option A: set `VCPKG_ROOT` system-wide or in the shell you use for builds.

```powershell
$env:VCPKG_ROOT = "E:\dev\vcpkg"
```

Option B: create a local `CMakeUserPresets.json` in the repository root if your `vcpkg` path is machine-specific.

```json
{
  "version": 6,
  "include": [
    "CMakePresets.json"
  ],
  "configurePresets": [
    {
      "name": "windows-vs2022-local",
      "inherits": "colossus-windows-base",
      "cacheVariables": {
        "CMAKE_TOOLCHAIN_FILE": "E:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake"
      }
    }
  ],
  "buildPresets": [
    {
      "name": "local-debug",
      "configurePreset": "windows-vs2022-local",
      "configuration": "Debug"
    }
  ]
}
```

The repository already includes `CMakePresets.json`, which uses `VCPKG_ROOT`. The local user preset is optional and is ignored by Git.

### 5. Generate the Visual Studio solution

```powershell
.\GenerateProjectFiles.bat
```

This generates:

- `ColossusEngine.sln`
- `ProjectFiles\ColossusEditor.vcxproj`
- `ProjectFiles\ColossusSandbox.vcxproj`

### 6. Build the project

Command line:

```powershell
cmake --preset windows-vs2022
cmake --build --preset debug
```

If you created `CMakeUserPresets.json`, use:

```powershell
cmake --preset windows-vs2022-local
cmake --build --preset local-debug
```

Visual Studio:

1. Open `ColossusEngine.sln`.
2. Select `Debug | x64`.
3. Build `ColossusEditor`, `ColossusSandbox`, or `ColossusBuild`.

Targets:

- `ColossusEditor`
- `ColossusSandbox`

Build outputs:

- `build\bin\Debug\ColossusEditor.exe`
- `build\bin\Debug\ColossusSandbox.exe`

### 7. Clean rebuild if configuration gets out of sync

```powershell
Remove-Item -Recurse -Force .\build
cmd /C ".\ProjectFiles\InvokeTargetBuild.cmd" Build __ALL__ Debug
```

## Linux Setup From Scratch (Ubuntu/Debian)

This project builds on Linux with CMake + Ninja and `vcpkg`.

### 1. Install required system packages

Install the compiler toolchain, CMake/Ninja, and OpenGL/X11 development packages GLFW needs:

```bash
sudo apt update
sudo apt install -y \
  build-essential git cmake ninja-build pkg-config \
  xorg-dev libgl1-mesa-dev
```

### 2. Clone the repository

```bash
git clone https://github.com/TechGladiator/ColossusEngine.git
cd ColossusEngine
```

### 3. Install `vcpkg`

Clone and bootstrap `vcpkg` in a stable location:

```bash
mkdir -p "$HOME/dev"
git clone https://github.com/microsoft/vcpkg "$HOME/dev/vcpkg"
"$HOME/dev/vcpkg/bootstrap-vcpkg.sh"
```

Install Colossus dependencies for Linux:

```bash
"$HOME/dev/vcpkg/vcpkg" install glfw3 glad glm yaml-cpp "imgui[core,docking-experimental,glfw-binding,opengl3-binding]" imguizmo --triplet x64-linux
```

> `ColossusEditor` requires Dear ImGui docking + GLFW/OpenGL backend headers (for example `imgui_impl_glfw.h`), so the `imgui` features above are required.
>
> If you previously installed `imgui` without these features, run:
> `vcpkg remove imgui --triplet <triplet>` and then re-run the install command.
>
> Keep the package spec quoted exactly as shown, especially in shells like `zsh` that treat `[]` as glob patterns.

### 4. Configure CMake with the `vcpkg` toolchain

Set `VCPKG_ROOT` in your shell:

```bash
export VCPKG_ROOT="$HOME/dev/vcpkg"
```

Configure a debug build with Ninja:

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DVCPKG_TARGET_TRIPLET=x64-linux
```

### 5. Build the project

```bash
cmake --build build -j
```

Targets:

- `ColossusEditor`
- `ColossusSandbox`

Build outputs:

- `build/bin/ColossusEditor`
- `build/bin/ColossusSandbox`

### 6. Run editor or sandbox

```bash
./build/bin/ColossusEditor
# or
./build/bin/ColossusSandbox
```

### 7. Clean rebuild if configuration gets out of sync

```bash
rm -rf build
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DVCPKG_TARGET_TRIPLET=x64-linux
cmake --build build -j
```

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
- real physics backend integration
- real audio playback/mixing backend
- plugin/module loading
- prefabs
- animation
- particles
- terrain
- packaging/export pipeline
- better editor tooling
- improved materials and PBR
