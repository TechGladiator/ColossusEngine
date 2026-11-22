---
name: Move gameplay scripts
overview: Move the Dark Souls controllers out of the engine and register them from the sandbox and the editor before runtime starts. HoverSpin stays in the engine as the built-in sample script.
todos:
  - id: extract-scripts
    content: Move SoulsPlayerController and SoulsEnemyKnight into Sandbox/Scripts and expose RegisterSandboxScripts
    status: completed
  - id: trim-engine
    content: Leave only HoverSpin registered inside ScriptingSystem
    status: completed
  - id: register-apps
    content: Register sandbox scripts from SandboxApplication and EditorApplication before PushLayer
    status: completed
  - id: build-and-test
    content: Compile the script file into both executables and the test target, and assert the two class names register
    status: completed
isProject: false
---

# Move gameplay scripts out of the engine

`ScriptingSystem` keeps the lifecycle and the `RegisterScript` API. The two Dark Souls classes leave [Engine/Scripting/ScriptingSystem.cpp](Engine/Scripting/ScriptingSystem.cpp). `HoverSpin` stays there, because [Default.colscene](Sandbox/Assets/Scenes/Default.colscene), [Test01.colscene](Sandbox/Assets/Scenes/Test01.colscene), the bonfire in [DarkSoulsPrototype.colscene](Sandbox/Assets/Scenes/DarkSoulsPrototype.colscene), and `EditorLayer::CreateDefaultScene` all bind the class name `HoverSpin`.

Both executables register the moved scripts. The sandbox boots straight into the prototype scene, and the editor is how that scene is played and inspected. Registering only inside `ColossusSandbox` would make play mode report missing classes.

## Startup order

`Application::Application` already constructs `ScriptingSystem` and calls `InitializeAll()` before a derived constructor body runs. `PushLayer` calls `OnAttach` immediately, and `SandboxLayer::OnAttach` calls `OnRuntimeStart`. A virtual hook inside the base constructor cannot reach the derived app. Registration belongs in each derived constructor, after the base constructor and before `PushLayer`.

```mermaid
sequenceDiagram
    participant AppCtor as ApplicationCtor
    participant Derived as SandboxOrEditorCtor
    participant Layer as LayerOnAttach
    AppCtor->>AppCtor: InitializeAll registers HoverSpin
    Derived->>Derived: RegisterSandboxScripts
    Derived->>Layer: PushLayer
    Layer->>Layer: OnRuntimeStart looks up class names
```

## Code changes

- Add [Sandbox/Scripts/SandboxScripts.h](Sandbox/Scripts/SandboxScripts.h) with `void RegisterSandboxScripts(ScriptingSystem& scripting);`
- Add [Sandbox/Scripts/SandboxScripts.cpp](Sandbox/Scripts/SandboxScripts.cpp) by moving `SoulsPlayerControllerScript` and `SoulsEnemyKnightScript` unchanged, including their `GLFW_KEY_*` input and the same factory names: `SoulsPlayerController`, `SoulsEnemyKnight`.
- In [Engine/Scripting/ScriptingSystem.cpp](Engine/Scripting/ScriptingSystem.cpp), delete those two classes and their `RegisterScript` calls. `RegisterBuiltInScripts` keeps only `HoverSpin`. Drop the GLFW and `Input` includes once nothing in that file uses them.
- Call `RegisterSandboxScripts` from the `SandboxApplication` constructor in [Sandbox/SandboxApp.cpp](Sandbox/SandboxApp.cpp) and the `EditorApplication` constructor in [Editor/EditorApp.cpp](Editor/EditorApp.cpp), before `PushLayer`.
- Compile `Sandbox/Scripts/SandboxScripts.cpp` into `ColossusSandbox`, `ColossusEditor`, and `ColossusEngineTests`. List the file on each target. [Editor](Editor/CMakeLists.txt) is added before [Sandbox](Sandbox/CMakeLists.txt), so a new library defined in the sandbox subdirectory would not be visible to the editor without reordering.
- Add a test that calls `RegisterSandboxScripts` and checks `HasScript` for both class names. Existing serializer and diagnostics tests stay as they are: they use the string `HoverSpin` or register their own `TestScript`.
- Adjust the README scripting note so the built-in registry is `HoverSpin`, and the Souls controllers are sandbox scripts registered by both apps.

No scene YAML changes. Class names and parameter names stay the same.