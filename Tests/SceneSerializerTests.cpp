#include "Engine/Core/Base.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Serialization/SceneSerializer.h"
#include "Tests/TestUtils.h"

#include <filesystem>

namespace
{
    void CleanupFile(const std::filesystem::path& path)
    {
        std::error_code errorCode;
        std::filesystem::remove(path, errorCode);
    }
}

void RunSceneSerializerTests()
{
    using namespace Colossus;

    const std::filesystem::path testScenePath = std::filesystem::temp_directory_path() / "colossus_native_script_roundtrip.colscene";
    CleanupFile(testScenePath);

    Ref<Scene> sourceScene = CreateRef<Scene>();
    Entity entity = sourceScene->CreateEntity("Native Script Entity");
    entity.NativeScript() = NativeScriptComponent {};
    entity.NativeScript()->Enabled = true;
    entity.NativeScript()->ClassName = "HoverSpin";
    entity.NativeScript()->Parameters = {
        NativeScriptField { "RotationSpeed", NativeScriptFieldType::Float, 1.5f },
        NativeScriptField { "HoverCount", NativeScriptFieldType::Int, 3 },
        NativeScriptField { "EnabledFlag", NativeScriptFieldType::Bool, true },
        NativeScriptField { "Label", NativeScriptFieldType::String, std::string("demo") }
    };

    const SceneSerializer serializer(sourceScene);
    Require(serializer.Serialize(testScenePath), "Scene serialization should succeed");
    Require(std::filesystem::exists(testScenePath), "Serialized scene file should exist");

    Ref<Scene> loadedScene = CreateRef<Scene>();
    const SceneSerializer loadedSerializer(loadedScene);
    Require(loadedSerializer.Deserialize(testScenePath), "Scene deserialization should succeed");

    Entity loadedEntity = loadedScene->GetEntity(entity.GetUUID());
    Require(static_cast<bool>(loadedEntity), "Deserialized entity should exist");
    Require(loadedEntity.NativeScript().has_value(), "Deserialized entity should have a native script component");

    const auto& nativeScript = *loadedEntity.NativeScript();
    Require(nativeScript.Enabled, "Native script should stay enabled");
    Require(nativeScript.ClassName == "HoverSpin", "Native script class name should round-trip");
    Require(nativeScript.Parameters.size() == 4, "Native script parameter count should round-trip");

    Require(nativeScript.Parameters[0].Name == "RotationSpeed", "First native script parameter name should round-trip");
    Require(nativeScript.Parameters[0].Type == NativeScriptFieldType::Float, "First native script parameter type should round-trip");
    Require(std::get<float>(nativeScript.Parameters[0].Value) == 1.5f, "First native script parameter value should round-trip");

    Require(nativeScript.Parameters[1].Name == "HoverCount", "Second native script parameter name should round-trip");
    Require(nativeScript.Parameters[1].Type == NativeScriptFieldType::Int, "Second native script parameter type should round-trip");
    Require(std::get<int>(nativeScript.Parameters[1].Value) == 3, "Second native script parameter value should round-trip");

    Require(nativeScript.Parameters[2].Name == "EnabledFlag", "Third native script parameter name should round-trip");
    Require(nativeScript.Parameters[2].Type == NativeScriptFieldType::Bool, "Third native script parameter type should round-trip");
    Require(std::get<bool>(nativeScript.Parameters[2].Value), "Third native script parameter value should round-trip");

    Require(nativeScript.Parameters[3].Name == "Label", "Fourth native script parameter name should round-trip");
    Require(nativeScript.Parameters[3].Type == NativeScriptFieldType::String, "Fourth native script parameter type should round-trip");
    Require(std::get<std::string>(nativeScript.Parameters[3].Value) == "demo", "Fourth native script parameter value should round-trip");

    CleanupFile(testScenePath);
}
