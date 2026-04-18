#include "Engine/Audio/AudioSystem.h"
#include "Engine/Core/Log.h"
#include "Engine/Physics/PhysicsSystem.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Scripting/ScriptingSystem.h"
#include "Tests/TestUtils.h"

namespace
{
    class TestScript final : public Colossus::NativeScriptInstance
    {
    };
}

void RunRuntimeDiagnosticsTests()
{
    using namespace Colossus;

    {
        Scene scene;

        Entity left = scene.CreateEntity("Left Collider");
        left.BoxCollider() = BoxColliderComponent {};

        Entity right = scene.CreateEntity("Right Collider");
        right.BoxCollider() = BoxColliderComponent {};

        PhysicsSystem physics;
        physics.OnRuntimeStart(scene);
        Require(physics.GetRuntimeStats().ActiveCollisionPairCount == 0, "Physics stats should start with zero active collision pairs");

        physics.Simulate(scene, Timestep(1.0f / 60.0f));
        Require(physics.GetRuntimeStats().ActiveCollisionPairCount == 1, "Physics stats should report one overlapping collision pair");

        right.Transform().Translation.x = 5.0f;
        physics.Simulate(scene, Timestep(1.0f / 60.0f));
        Require(physics.GetRuntimeStats().ActiveCollisionPairCount == 0, "Physics stats should clear collision pairs after separation");

        physics.OnRuntimeStop(scene);
        Require(physics.GetRuntimeStats().ActiveCollisionPairCount == 0, "Physics stats should reset on runtime stop");
    }

    {
        Scene scene;
        Entity enabledScript = scene.CreateEntity("Enabled Script");
        enabledScript.NativeScript() = NativeScriptComponent {};
        enabledScript.NativeScript()->ClassName = "TestScript";

        Entity disabledScript = scene.CreateEntity("Disabled Script");
        disabledScript.NativeScript() = NativeScriptComponent {};
        disabledScript.NativeScript()->ClassName = "TestScript";
        disabledScript.NativeScript()->Enabled = false;

        ScriptingSystem scripting;
        scripting.RegisterScript("TestScript", []() { return std::make_unique<TestScript>(); });

        scripting.OnRuntimeStart(scene);
        Require(scripting.GetRuntimeStats().LiveScriptInstanceCount == 1, "Scripting stats should count enabled live script instances");
        Require(enabledScript.NativeScript()->RuntimeInstance != nullptr, "Enabled script should create a runtime instance");
        Require(disabledScript.NativeScript()->RuntimeInstance == nullptr, "Disabled script should not create a runtime instance");

        disabledScript.NativeScript()->Enabled = true;
        scripting.UpdateScene(scene, Timestep(1.0f / 60.0f));
        Require(scripting.GetRuntimeStats().LiveScriptInstanceCount == 2, "Scripting stats should update when a script becomes enabled at runtime");
        Require(disabledScript.NativeScript()->RuntimeInstance != nullptr, "Runtime update should create instances for newly enabled scripts");

        scripting.OnRuntimeStop(scene);
        Require(scripting.GetRuntimeStats().LiveScriptInstanceCount == 0, "Scripting stats should reset on runtime stop");
        Require(enabledScript.NativeScript()->RuntimeInstance == nullptr, "Runtime stop should destroy script instances");
        Require(disabledScript.NativeScript()->RuntimeInstance == nullptr, "Runtime stop should clear instances created during play");
    }

    {
        Scene scene;
        Entity sourceA = scene.CreateEntity("Play On Start");
        sourceA.AudioSource() = AudioSourceComponent {};
        sourceA.AudioSource()->PlayOnStart = true;

        Entity sourceB = scene.CreateEntity("Muted Source");
        sourceB.AudioSource() = AudioSourceComponent {};
        sourceB.AudioSource()->PlayOnStart = true;

        AudioSystem audio;
        audio.OnRuntimeStart(scene);
        Require(audio.GetRuntimeStats().ActiveVoiceCount == 2, "Audio stats should count simulated active voices after runtime start");

        sourceB.AudioSource()->Muted = true;
        audio.UpdateScene(scene, Timestep(1.0f / 60.0f));
        Require(audio.GetRuntimeStats().ActiveVoiceCount == 1, "Audio stats should drop muted voices");
        Require(!sourceB.AudioSource()->SimulatedPlaying, "Muted sources should stop simulated playback");

        audio.OnRuntimeStop(scene);
        Require(audio.GetRuntimeStats().ActiveVoiceCount == 0, "Audio stats should reset on runtime stop");
        Require(!sourceA.AudioSource()->SimulatedPlaying, "Runtime stop should clear simulated audio state");
    }

    {
        Ref<Scene> editorScene = CreateRef<Scene>();
        Entity editorEntity = editorScene->CreateEntity("Runtime Clone");
        editorEntity.AudioSource() = AudioSourceComponent {};
        editorEntity.AudioSource()->PlayOnStart = true;
        editorEntity.NativeScript() = NativeScriptComponent {};
        editorEntity.NativeScript()->ClassName = "TestScript";

        Ref<Scene> runtimeScene = editorScene->Copy();
        Entity runtimeEntity = runtimeScene->GetEntity(editorEntity.GetUUID());

        ScriptingSystem scripting;
        scripting.RegisterScript("TestScript", []() { return std::make_unique<TestScript>(); });
        AudioSystem audio;

        scripting.OnRuntimeStart(*runtimeScene);
        audio.OnRuntimeStart(*runtimeScene);

        Require(editorEntity.NativeScript()->RuntimeInstance == nullptr, "Edit scene should not receive runtime script instances");
        Require(!editorEntity.AudioSource()->SimulatedPlaying, "Edit scene should not receive runtime audio state");
        Require(runtimeEntity.NativeScript()->RuntimeInstance != nullptr, "Runtime clone should own script instance state");
        Require(runtimeEntity.AudioSource()->SimulatedPlaying, "Runtime clone should own simulated audio state");

        audio.OnRuntimeStop(*runtimeScene);
        scripting.OnRuntimeStop(*runtimeScene);

        Require(runtimeEntity.NativeScript()->RuntimeInstance == nullptr, "Runtime stop should discard runtime-only script state");
        Require(!runtimeEntity.AudioSource()->SimulatedPlaying, "Runtime stop should discard runtime-only audio state");
        Require(editorEntity.NativeScript()->RuntimeInstance == nullptr, "Edit scene script state should remain untouched after runtime stop");
        Require(!editorEntity.AudioSource()->SimulatedPlaying, "Edit scene audio state should remain untouched after runtime stop");
    }

    {
        Log::Clear();

        Scene scene;
        Entity entity = scene.CreateEntity("Missing Script Entity");
        entity.NativeScript() = NativeScriptComponent {};
        entity.NativeScript()->ClassName = "MissingScript";

        ScriptingSystem scripting;
        scripting.OnRuntimeStart(scene);

        const auto entries = Log::GetEntries();
        Require(!entries.empty(), "Missing script binding should produce a log entry");
        const LogEntry& entry = entries.back();
        Require(entry.Context.has_value(), "Scripting runtime errors should include log context");
        Require(entry.Context->EntityUuid.has_value() && entry.Context->EntityUuid.value() == entity.GetUUID(), "Log context should capture the related entity UUID");
        Require(entry.Context->EntityTag.has_value() && entry.Context->EntityTag.value() == "Missing Script Entity", "Log context should capture the related entity tag");
    }
}
