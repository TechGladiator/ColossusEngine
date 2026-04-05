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
    namespace
    {
        std::variant<float, int, bool, std::string> DeserializeNativeScriptValue(const YAML::Node& valueNode, NativeScriptFieldType type)
        {
            switch (type)
            {
            case NativeScriptFieldType::Float:
                return valueNode ? valueNode.as<float>() : 0.0f;
            case NativeScriptFieldType::Int:
                return valueNode ? valueNode.as<int>() : 0;
            case NativeScriptFieldType::Bool:
                return valueNode ? valueNode.as<bool>() : false;
            case NativeScriptFieldType::String:
                return valueNode ? valueNode.as<std::string>() : std::string {};
            }

            return 0.0f;
        }
    }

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

            if (data->Rigidbody.has_value())
            {
                out << YAML::Key << "Rigidbody" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Enabled" << YAML::Value << data->Rigidbody->Enabled;
                out << YAML::Key << "Dynamic" << YAML::Value << data->Rigidbody->Dynamic;
                out << YAML::Key << "UseGravity" << YAML::Value << data->Rigidbody->UseGravity;
                out << YAML::Key << "Mass" << YAML::Value << data->Rigidbody->Mass;
                out << YAML::Key << "Velocity" << YAML::Value << data->Rigidbody->Velocity;
                out << YAML::Key << "Constraints" << YAML::Value << static_cast<uint32_t>(data->Rigidbody->Constraints);
                out << YAML::EndMap;
            }

            if (data->BoxCollider.has_value())
            {
                out << YAML::Key << "BoxCollider" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "HalfExtents" << YAML::Value << data->BoxCollider->HalfExtents;
                out << YAML::Key << "Offset" << YAML::Value << data->BoxCollider->Offset;
                out << YAML::Key << "IsTrigger" << YAML::Value << data->BoxCollider->IsTrigger;
                out << YAML::EndMap;
            }

            if (data->AudioSource.has_value())
            {
                out << YAML::Key << "AudioSource" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Enabled" << YAML::Value << data->AudioSource->Enabled;
                out << YAML::Key << "PlayOnStart" << YAML::Value << data->AudioSource->PlayOnStart;
                out << YAML::Key << "Looping" << YAML::Value << data->AudioSource->Looping;
                out << YAML::Key << "Muted" << YAML::Value << data->AudioSource->Muted;
                out << YAML::Key << "Volume" << YAML::Value << data->AudioSource->Volume;
                out << YAML::Key << "ClipPath" << YAML::Value << data->AudioSource->ClipPath;
                out << YAML::EndMap;
            }

            if (data->AudioListener.has_value())
            {
                out << YAML::Key << "AudioListener" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Primary" << YAML::Value << data->AudioListener->Primary;
                out << YAML::Key << "MasterGain" << YAML::Value << data->AudioListener->MasterGain;
                out << YAML::EndMap;
            }

            if (data->NativeScript.has_value())
            {
                out << YAML::Key << "NativeScript" << YAML::Value << YAML::BeginMap;
                out << YAML::Key << "Enabled" << YAML::Value << data->NativeScript->Enabled;
                out << YAML::Key << "ClassName" << YAML::Value << data->NativeScript->ClassName;
                out << YAML::Key << "Parameters" << YAML::Value << YAML::BeginSeq;
                for (const auto& parameter : data->NativeScript->Parameters)
                {
                    out << YAML::BeginMap;
                    out << YAML::Key << "Name" << YAML::Value << parameter.Name;
                    out << YAML::Key << "Type" << YAML::Value << static_cast<int>(parameter.Type);
                    out << YAML::Key << "Value";
                    switch (parameter.Type)
                    {
                    case NativeScriptFieldType::Float:
                        out << YAML::Value << std::get<float>(parameter.Value);
                        break;
                    case NativeScriptFieldType::Int:
                        out << YAML::Value << std::get<int>(parameter.Value);
                        break;
                    case NativeScriptFieldType::Bool:
                        out << YAML::Value << std::get<bool>(parameter.Value);
                        break;
                    case NativeScriptFieldType::String:
                        out << YAML::Value << std::get<std::string>(parameter.Value);
                        break;
                    }
                    out << YAML::EndMap;
                }
                out << YAML::EndSeq;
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

        try
        {
            const YAML::Node root = YAML::LoadFile(path.string());
            const YAML::Node entities = root["Entities"];
            if (!entities)
            {
                COLOSSUS_WARN("Scene file is missing an Entities list: " + path.string());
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

                if (const auto rigidbodyNode = entityNode["Rigidbody"])
                {
                    entity.Rigidbody() = RigidbodyComponent {};
                    entity.Rigidbody()->Enabled = rigidbodyNode["Enabled"].as<bool>();
                    entity.Rigidbody()->Dynamic = rigidbodyNode["Dynamic"].as<bool>();
                    entity.Rigidbody()->UseGravity = rigidbodyNode["UseGravity"].as<bool>();
                    entity.Rigidbody()->Mass = rigidbodyNode["Mass"].as<float>();
                    entity.Rigidbody()->Velocity = rigidbodyNode["Velocity"].as<glm::vec3>();
                    if (rigidbodyNode["Constraints"])
                    {
                        entity.Rigidbody()->Constraints = static_cast<RigidbodyConstraints>(rigidbodyNode["Constraints"].as<uint32_t>());
                    }
                }

                if (const auto colliderNode = entityNode["BoxCollider"])
                {
                    entity.BoxCollider() = BoxColliderComponent {};
                    entity.BoxCollider()->HalfExtents = colliderNode["HalfExtents"].as<glm::vec3>();
                    entity.BoxCollider()->Offset = colliderNode["Offset"].as<glm::vec3>();
                    entity.BoxCollider()->IsTrigger = colliderNode["IsTrigger"].as<bool>();
                }

                if (const auto audioSourceNode = entityNode["AudioSource"])
                {
                    entity.AudioSource() = AudioSourceComponent {};
                    entity.AudioSource()->Enabled = audioSourceNode["Enabled"].as<bool>();
                    entity.AudioSource()->PlayOnStart = audioSourceNode["PlayOnStart"].as<bool>();
                    entity.AudioSource()->Looping = audioSourceNode["Looping"].as<bool>();
                    entity.AudioSource()->Muted = audioSourceNode["Muted"].as<bool>();
                    entity.AudioSource()->Volume = audioSourceNode["Volume"].as<float>();
                    entity.AudioSource()->ClipPath = audioSourceNode["ClipPath"].as<std::string>();
                }

                if (const auto listenerNode = entityNode["AudioListener"])
                {
                    entity.AudioListener() = AudioListenerComponent {};
                    entity.AudioListener()->Primary = listenerNode["Primary"].as<bool>();
                    entity.AudioListener()->MasterGain = listenerNode["MasterGain"].as<float>();
                }

                if (const auto nativeScriptNode = entityNode["NativeScript"])
                {
                    entity.NativeScript() = NativeScriptComponent {};
                    entity.NativeScript()->Enabled = nativeScriptNode["Enabled"].as<bool>();
                    entity.NativeScript()->ClassName = nativeScriptNode["ClassName"].as<std::string>();
                    if (const auto parametersNode = nativeScriptNode["Parameters"]; parametersNode && parametersNode.IsSequence())
                    {
                        entity.NativeScript()->Parameters.reserve(parametersNode.size());
                        for (const auto& parameterNode : parametersNode)
                        {
                            NativeScriptField parameter;
                            parameter.Name = parameterNode["Name"] ? parameterNode["Name"].as<std::string>() : std::string {};
                            parameter.Type = static_cast<NativeScriptFieldType>(parameterNode["Type"] ? parameterNode["Type"].as<int>() : 0);
                            parameter.Value = DeserializeNativeScriptValue(parameterNode["Value"], parameter.Type);
                            entity.NativeScript()->Parameters.push_back(std::move(parameter));
                        }
                    }
                }
            }
        }
        catch (const YAML::Exception& exception)
        {
            COLOSSUS_ERROR("Failed to deserialize scene '" + path.string() + "': " + exception.what());
            return false;
        }

        return true;
    }
}
