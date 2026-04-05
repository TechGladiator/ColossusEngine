#include "Engine/Core/Base.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Serialization/SceneSerializer.h"

#include <cassert>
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
    assert(serializer.Serialize(testScenePath));
    assert(std::filesystem::exists(testScenePath));

    Ref<Scene> loadedScene = CreateRef<Scene>();
    const SceneSerializer loadedSerializer(loadedScene);
    assert(loadedSerializer.Deserialize(testScenePath));

    Entity loadedEntity = loadedScene->GetEntity(entity.GetUUID());
    assert(loadedEntity);
    assert(loadedEntity.NativeScript().has_value());

    const auto& nativeScript = *loadedEntity.NativeScript();
    assert(nativeScript.Enabled);
    assert(nativeScript.ClassName == "HoverSpin");
    assert(nativeScript.Parameters.size() == 4);

    assert(nativeScript.Parameters[0].Name == "RotationSpeed");
    assert(nativeScript.Parameters[0].Type == NativeScriptFieldType::Float);
    assert(std::get<float>(nativeScript.Parameters[0].Value) == 1.5f);

    assert(nativeScript.Parameters[1].Name == "HoverCount");
    assert(nativeScript.Parameters[1].Type == NativeScriptFieldType::Int);
    assert(std::get<int>(nativeScript.Parameters[1].Value) == 3);

    assert(nativeScript.Parameters[2].Name == "EnabledFlag");
    assert(nativeScript.Parameters[2].Type == NativeScriptFieldType::Bool);
    assert(std::get<bool>(nativeScript.Parameters[2].Value));

    assert(nativeScript.Parameters[3].Name == "Label");
    assert(nativeScript.Parameters[3].Type == NativeScriptFieldType::String);
    assert(std::get<std::string>(nativeScript.Parameters[3].Value) == "demo");

    CleanupFile(testScenePath);
}
