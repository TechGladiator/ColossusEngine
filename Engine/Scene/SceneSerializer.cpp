#include "Scene/SceneSerializer.h"

#include "Scene/Components.h"
#include "Scene/Entity.h"
#include "Scene/Scene.h"
#include "Serialization/JsonHelpers.h"

#include <fstream>
#include <nlohmann/json.hpp>

namespace Colossus
{
    SceneSerializer::SceneSerializer(const Ref<Scene>& scene)
        : m_Scene(scene)
    {
    }

    bool SceneSerializer::Serialize(const std::filesystem::path& filepath) const
    {
        nlohmann::json root;
        root["scene"] = "ColossusScene";
        root["entities"] = nlohmann::json::array();

        auto view = m_Scene->Registry().view<IDComponent, TagComponent, TransformComponent>();
        for (auto entityHandle : view)
        {
            Entity entity {entityHandle, m_Scene.get()};
            nlohmann::json serializedEntity;
            serializedEntity["id"] = static_cast<uint64_t>(entity.GetComponent<IDComponent>().ID);
            serializedEntity["tag"] = entity.GetComponent<TagComponent>().Tag;

            const auto& transform = entity.GetComponent<TransformComponent>();
            serializedEntity["transform"] = {
                {"translation", SerializeVec3(transform.Translation)},
                {"rotation", SerializeVec3(transform.Rotation)},
                {"scale", SerializeVec3(transform.Scale)}
            };

            if (entity.HasComponent<CameraComponent>())
            {
                const auto& camera = entity.GetComponent<CameraComponent>();
                serializedEntity["camera"] = {
                    {"primary", camera.Primary},
                    {"fixedAspectRatio", camera.FixedAspectRatio},
                    {"verticalFov", camera.Camera.GetVerticalFOV()},
                    {"nearClip", camera.Camera.GetNearClip()},
                    {"farClip", camera.Camera.GetFarClip()}
                };
            }

            if (entity.HasComponent<LightComponent>())
            {
                const auto& light = entity.GetComponent<LightComponent>();
                serializedEntity["light"] = {
                    {"type", static_cast<int>(light.Type)},
                    {"direction", SerializeVec3(light.Direction)},
                    {"color", SerializeVec3(light.Color)},
                    {"intensity", light.Intensity},
                    {"range", light.Range}
                };
            }

            if (entity.HasComponent<MeshRendererComponent>())
            {
                const auto& meshRenderer = entity.GetComponent<MeshRendererComponent>();
                serializedEntity["meshRenderer"] = {
                    {"primitive", static_cast<int>(meshRenderer.Primitive)},
                    {"visible", meshRenderer.Visible},
                    {"albedoColor", SerializeVec4(meshRenderer.Material.AlbedoColor)}
                };
            }

            root["entities"].push_back(serializedEntity);
        }

        std::ofstream stream(filepath);
        if (!stream.is_open())
        {
            return false;
        }

        stream << root.dump(4);
        return true;
    }

    bool SceneSerializer::Deserialize(const std::filesystem::path& filepath) const
    {
        std::ifstream stream(filepath);
        if (!stream.is_open())
        {
            return false;
        }

        nlohmann::json root;
        stream >> root;

        m_Scene->Registry().clear();

        for (const auto& serializedEntity : root["entities"])
        {
            Entity entity = m_Scene->CreateEntityWithUUID(UUID(serializedEntity["id"].get<uint64_t>()), serializedEntity["tag"].get<std::string>());

            auto& transform = entity.GetComponent<TransformComponent>();
            transform.Translation = DeserializeVec3(serializedEntity["transform"]["translation"]);
            transform.Rotation = DeserializeVec3(serializedEntity["transform"]["rotation"]);
            transform.Scale = DeserializeVec3(serializedEntity["transform"]["scale"]);

            if (serializedEntity.contains("camera"))
            {
                auto& camera = entity.AddComponent<CameraComponent>();
                camera.Primary = serializedEntity["camera"]["primary"].get<bool>();
                camera.FixedAspectRatio = serializedEntity["camera"]["fixedAspectRatio"].get<bool>();
                camera.Camera.SetPerspective(
                    serializedEntity["camera"]["verticalFov"].get<float>(),
                    serializedEntity["camera"]["nearClip"].get<float>(),
                    serializedEntity["camera"]["farClip"].get<float>());
            }

            if (serializedEntity.contains("light"))
            {
                auto& light = entity.AddComponent<LightComponent>();
                light.Type = static_cast<LightType>(serializedEntity["light"]["type"].get<int>());
                light.Direction = DeserializeVec3(serializedEntity["light"]["direction"]);
                light.Color = DeserializeVec3(serializedEntity["light"]["color"]);
                light.Intensity = serializedEntity["light"]["intensity"].get<float>();
                light.Range = serializedEntity["light"]["range"].get<float>();
            }

            if (serializedEntity.contains("meshRenderer"))
            {
                auto& meshRenderer = entity.AddComponent<MeshRendererComponent>();
                meshRenderer.Primitive = static_cast<MeshPrimitive>(serializedEntity["meshRenderer"]["primitive"].get<int>());
                meshRenderer.Visible = serializedEntity["meshRenderer"]["visible"].get<bool>();
                meshRenderer.Material.AlbedoColor = DeserializeVec4(serializedEntity["meshRenderer"]["albedoColor"]);
            }
        }

        return true;
    }
}
