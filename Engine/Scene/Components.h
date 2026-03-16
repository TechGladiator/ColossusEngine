#pragma once

#include <optional>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    // Human-readable entity name used by hierarchy and serialization.
    struct TagComponent
    {
        std::string Tag = "Entity";
    };

    // Local-space transform used to place entities in the scene.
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

    // Camera settings used when this entity is the primary view.
    struct CameraComponent
    {
        bool Primary = true;
        float FieldOfView = 45.0f;
        float NearClip = 0.1f;
        float FarClip = 1000.0f;
    };

    // Supported built-in light archetypes.
    enum class LightType
    {
        Directional = 0,
        Point
    };

    // Basic light parameters consumed by the forward renderer.
    struct LightComponent
    {
        LightType Type = LightType::Directional;
        glm::vec3 Color { 1.0f, 1.0f, 1.0f };
        float Intensity = 1.0f;
        glm::vec3 Direction { -0.5f, -1.0f, -0.3f };
        float Range = 10.0f;
    };

    // Built-in primitive mesh options available without imported assets.
    enum class PrimitiveMesh
    {
        Cube = 0
    };

    // Renderable mesh/material assignment for an entity.
    struct MeshRendererComponent
    {
        PrimitiveMesh Primitive = PrimitiveMesh::Cube;
        UUID MeshAsset {};
        UUID AlbedoTextureAsset {};
        glm::vec4 AlbedoColor { 0.75f, 0.75f, 0.8f, 1.0f };
    };

    // Runtime test behavior that rotates an entity over time.
    struct SpinComponent
    {
        glm::vec3 Axis { 0.0f, 1.0f, 0.0f };
        float Speed = 1.0f;
    };
}
