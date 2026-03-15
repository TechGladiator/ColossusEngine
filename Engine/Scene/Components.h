#pragma once

#include <optional>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    struct TagComponent
    {
        std::string Tag = "Entity";
    };

    struct TransformComponent
    {
        glm::vec3 Translation { 0.0f, 0.0f, 0.0f };
        glm::vec3 Rotation { 0.0f, 0.0f, 0.0f };
        glm::vec3 Scale { 1.0f, 1.0f, 1.0f };

        glm::mat4 GetTransform() const
        {
            const glm::mat4 rotation = glm::mat4_cast(glm::quat(Rotation));
            return glm::translate(glm::mat4(1.0f), Translation) * rotation * glm::scale(glm::mat4(1.0f), Scale);
        }
    };

    struct CameraComponent
    {
        bool Primary = true;
        float FieldOfView = 45.0f;
        float NearClip = 0.1f;
        float FarClip = 1000.0f;
    };

    enum class LightType
    {
        Directional = 0,
        Point
    };

    struct LightComponent
    {
        LightType Type = LightType::Directional;
        glm::vec3 Color { 1.0f, 1.0f, 1.0f };
        float Intensity = 1.0f;
        glm::vec3 Direction { -0.5f, -1.0f, -0.3f };
        float Range = 10.0f;
    };

    enum class PrimitiveMesh
    {
        Cube = 0
    };

    struct MeshRendererComponent
    {
        PrimitiveMesh Primitive = PrimitiveMesh::Cube;
        UUID MeshAsset {};
        UUID AlbedoTextureAsset {};
        glm::vec4 AlbedoColor { 0.75f, 0.75f, 0.8f, 1.0f };
    };

    struct SpinComponent
    {
        glm::vec3 Axis { 0.0f, 1.0f, 0.0f };
        float Speed = 1.0f;
    };
}
