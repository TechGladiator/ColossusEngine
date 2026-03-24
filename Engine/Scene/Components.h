#pragma once

#include "Core/UUID.h"
#include "Renderer/Material.h"
#include "Scene/SceneCamera.h"

#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include <string>

namespace Colossus
{
    struct IDComponent
    {
        IDComponent() = default;
        explicit IDComponent(UUID id)
            : ID(id)
        {
        }

        UUID ID;
    };

    struct TagComponent
    {
        TagComponent() = default;
        explicit TagComponent(std::string tag)
            : Tag(std::move(tag))
        {
        }

        std::string Tag;
    };

    struct TransformComponent
    {
        glm::vec3 Translation {0.0f, 0.0f, 0.0f};
        glm::vec3 Rotation {0.0f, 0.0f, 0.0f};
        glm::vec3 Scale {1.0f, 1.0f, 1.0f};

        glm::mat4 GetTransform() const
        {
            const glm::mat4 rotation = glm::toMat4(glm::quat(glm::radians(Rotation)));
            return glm::translate(glm::mat4(1.0f), Translation) * rotation * glm::scale(glm::mat4(1.0f), Scale);
        }
    };

    struct CameraComponent
    {
        SceneCamera Camera;
        bool Primary = true;
        bool FixedAspectRatio = false;
    };

    enum class LightType
    {
        Directional = 0,
        Point = 1
    };

    struct LightComponent
    {
        LightType Type = LightType::Directional;
        glm::vec3 Direction {-0.4f, -1.0f, -0.2f};
        glm::vec3 Color {1.0f, 0.98f, 0.92f};
        float Intensity = 1.0f;
        float Range = 10.0f;
    };

    enum class MeshPrimitive
    {
        Cube = 0
    };

    struct MeshRendererComponent
    {
        MeshPrimitive Primitive = MeshPrimitive::Cube;
        Material Material;
        bool Visible = true;
    };
}
