#include "Engine/Serialization/SceneSerializer.h"

#include <fstream>

#include <yaml-cpp/yaml.h>

#include "Engine/Core/Log.h"
#include "Engine/Scene/Scene.h"

namespace YAML
{
    template <>
    struct convert<glm::vec3>
    {
        static Node encode(const glm::vec3& value)
        {
            Node node;
            node.push_back(value.x);
            node.push_back(value.y);
            node.push_back(value.z);
            return node;
        }

        static bool decode(const Node& node, glm::vec3& value)
        {
            if (!node.IsSequence() || node.size() != 3)
            {
                return false;
            }

            value.x = node[0].as<float>();
            value.y = node[1].as<float>();
            value.z = node[2].as<float>();
            return true;
        }
    };

    template <>
    struct convert<glm::vec4>
    {
        static Node encode(const glm::vec4& value)
        {
            Node node;
            node.push_back(value.x);
            node.push_back(value.y);
            node.push_back(value.z);
            node.push_back(value.w);
            return node;
        }

        static bool decode(const Node& node, glm::vec4& value)
        {
            if (!node.IsSequence() || node.size() != 4)
            {
                return false;
            }

            value.x = node[0].as<float>();
            value.y = node[1].as<float>();
            value.z = node[2].as<float>();
            value.w = node[3].as<float>();
            return true;
        }
    };
}

namespace Colossus
{
    SceneSerializer::SceneSerializer(const Ref<Scene>& scene)
        : m_Scene(scene)
    {
    }

    static YAML::Emitter& operator<<(YAML::Emitter& out, const glm::vec3& value)
    {
        out << YAML::Flow << YAML::BeginSeq << value.x << value.y << value.z << YAML::EndSeq;
        return out;
    }

    static YAML::Emitter& operator<<(YAML::Emitter& out, const glm::vec4& value)
    {
        out << YAML::Flow << YAML::BeginSeq << value.x << value.y << value.z << value.w << YAML::EndSeq;
        return out;
    }

    bool SceneSerializer::Serialize(const std::filesystem::path& path) const
    {
        YAML::Emitter out;
        out << YAML::BeginMap;
        out << YAML::Key << "Scene" << YAML::Value << "Colossus Scene";
        out << YAML::Key << "Entities" << YAML::Value << YAML::BeginSeq;

        for (const UUID id : m_Scene->GetEntityOrder())
        {
            const auto* data = m_Scene->TryGetEntityData(id);
            if (data == nullptr)
            {
                continue;
            }

            out << YAML::BeginMap;
            out << YAML::Key << "Entity" << YAML::Value << static_cast<uint64_t>(data->Id);
            out << YAML::Key << "Tag" << YAML::Value << data->Tag.Tag;

            out << YAML::Key << "Transform" << YAML::Value << YAML::BeginMap;
            out << YAML::Key << "Translation" << YAML::Value << data->Transform.Translation;
            out << YAML::Key << "Rotation" << YAML::Value << data->Transform.Rotation;
            out << YAML::Key << "Scale" << YAML::Value << data->Transform.Scale;
            out << YAML::EndMap;

            if (data->Camera.has_value())
            {
                out << YAML::Key << "Camera" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Primary" << YAML::Value << data->Camera->Primary;
                out << YAML::Key << "FieldOfView" << YAML::Value << data->Camera->FieldOfView;
                out << YAML::Key << "NearClip" << YAML::Value << data->Camera->NearClip;
                out << YAML::Key << "FarClip" << YAML::Value << data->Camera->FarClip;
                out << YAML::EndMap;
            }

            if (data->Light.has_value())
            {
                out << YAML::Key << "Light" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Type" << YAML::Value << static_cast<int>(data->Light->Type);
                out << YAML::Key << "Color" << YAML::Value << data->Light->Color;
                out << YAML::Key << "Intensity" << YAML::Value << data->Light->Intensity;
                out << YAML::Key << "Direction" << YAML::Value << data->Light->Direction;
                out << YAML::Key << "Range" << YAML::Value << data->Light->Range;
                out << YAML::EndMap;
            }

            if (data->MeshRenderer.has_value())
            {
                out << YAML::Key << "MeshRenderer" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Primitive" << YAML::Value << static_cast<int>(data->MeshRenderer->Primitive);
                out << YAML::Key << "MeshAsset" << YAML::Value << static_cast<uint64_t>(data->MeshRenderer->MeshAsset);
                out << YAML::Key << "AlbedoTextureAsset" << YAML::Value << static_cast<uint64_t>(data->MeshRenderer->AlbedoTextureAsset);
                out << YAML::Key << "AlbedoColor" << YAML::Value << data->MeshRenderer->AlbedoColor;
                out << YAML::EndMap;
            }

            if (data->Spin.has_value())
            {
                out << YAML::Key << "Spin" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Axis" << YAML::Value << data->Spin->Axis;
                out << YAML::Key << "Speed" << YAML::Value << data->Spin->Speed;
                out << YAML::EndMap;
            }

            out << YAML::EndMap;
        }

        out << YAML::EndSeq;
        out << YAML::EndMap;

        std::ofstream stream(path);
        if (!stream.is_open())
        {
            COLOSSUS_ERROR("Failed to open scene file for writing: " + path.string());
            return false;
        }

        stream << out.c_str();
        return true;
    }

    bool SceneSerializer::Deserialize(const std::filesystem::path& path) const
    {
        if (!std::filesystem::exists(path))
        {
            COLOSSUS_WARN("Scene file does not exist: " + path.string());
            return false;
        }

        const YAML::Node root = YAML::LoadFile(path.string());
        const YAML::Node entities = root["Entities"];
        if (!entities)
        {
            return false;
        }

        m_Scene->Clear();

        for (const auto& entityNode : entities)
        {
            const UUID id(entityNode["Entity"].as<uint64_t>());
            const std::string name = entityNode["Tag"].as<std::string>();
            Entity entity = m_Scene->CreateEntityWithUUID(id, name);

            auto& transform = entity.Transform();
            const YAML::Node transformNode = entityNode["Transform"];
            transform.Translation = transformNode["Translation"].as<glm::vec3>();
            transform.Rotation = transformNode["Rotation"].as<glm::vec3>();
            transform.Scale = transformNode["Scale"].as<glm::vec3>();

            if (const auto cameraNode = entityNode["Camera"])
            {
                entity.Camera() = CameraComponent {};
                entity.Camera()->Primary = cameraNode["Primary"].as<bool>();
                entity.Camera()->FieldOfView = cameraNode["FieldOfView"].as<float>();
                entity.Camera()->NearClip = cameraNode["NearClip"].as<float>();
                entity.Camera()->FarClip = cameraNode["FarClip"].as<float>();
            }

            if (const auto lightNode = entityNode["Light"])
            {
                entity.Light() = LightComponent {};
                entity.Light()->Type = static_cast<LightType>(lightNode["Type"].as<int>());
                entity.Light()->Color = lightNode["Color"].as<glm::vec3>();
                entity.Light()->Intensity = lightNode["Intensity"].as<float>();
                entity.Light()->Direction = lightNode["Direction"].as<glm::vec3>();
                entity.Light()->Range = lightNode["Range"].as<float>();
            }

            if (const auto meshNode = entityNode["MeshRenderer"])
            {
                entity.MeshRenderer() = MeshRendererComponent {};
                entity.MeshRenderer()->Primitive = static_cast<PrimitiveMesh>(meshNode["Primitive"].as<int>());
                if (meshNode["MeshAsset"])
                {
                    entity.MeshRenderer()->MeshAsset = UUID(meshNode["MeshAsset"].as<uint64_t>());
                }
                if (meshNode["AlbedoTextureAsset"])
                {
                    entity.MeshRenderer()->AlbedoTextureAsset = UUID(meshNode["AlbedoTextureAsset"].as<uint64_t>());
                }
                entity.MeshRenderer()->AlbedoColor = meshNode["AlbedoColor"].as<glm::vec4>();
            }

            if (const auto spinNode = entityNode["Spin"])
            {
                entity.Spin() = SpinComponent {};
                entity.Spin()->Axis = spinNode["Axis"].as<glm::vec3>();
                entity.Spin()->Speed = spinNode["Speed"].as<float>();
            }
        }

        return true;
    }
}
