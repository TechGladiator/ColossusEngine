#pragma once

#include <optional>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    class NativeScriptInstance;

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
        Cube = 0,
        Plane,
        Sphere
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

    enum class RigidbodyConstraints : uint32_t
    {
        None = 0,
        FreezePositionX = 1 << 0,
        FreezePositionY = 1 << 1,
        FreezePositionZ = 1 << 2,
        FreezeRotationX = 1 << 3,
        FreezeRotationY = 1 << 4,
        FreezeRotationZ = 1 << 5
    };

    inline constexpr RigidbodyConstraints operator|(RigidbodyConstraints left, RigidbodyConstraints right)
    {
        using Underlying = std::underlying_type_t<RigidbodyConstraints>;
        return static_cast<RigidbodyConstraints>(static_cast<Underlying>(left) | static_cast<Underlying>(right));
    }

    inline constexpr RigidbodyConstraints operator&(RigidbodyConstraints left, RigidbodyConstraints right)
    {
        using Underlying = std::underlying_type_t<RigidbodyConstraints>;
        return static_cast<RigidbodyConstraints>(static_cast<Underlying>(left) & static_cast<Underlying>(right));
    }

    inline constexpr RigidbodyConstraints operator~(RigidbodyConstraints value)
    {
        using Underlying = std::underlying_type_t<RigidbodyConstraints>;
        return static_cast<RigidbodyConstraints>(~static_cast<Underlying>(value));
    }

    inline constexpr RigidbodyConstraints& operator|=(RigidbodyConstraints& left, RigidbodyConstraints right)
    {
        left = left | right;
        return left;
    }

    inline constexpr RigidbodyConstraints& operator&=(RigidbodyConstraints& left, RigidbodyConstraints right)
    {
        left = left & right;
        return left;
    }

    inline constexpr bool HasRigidbodyConstraint(RigidbodyConstraints constraints, RigidbodyConstraints flag)
    {
        return (constraints & flag) != RigidbodyConstraints::None;
    }

    struct RigidbodyComponent
    {
        bool Enabled = true;
        bool Dynamic = true;
        bool UseGravity = false;
        float Mass = 1.0f;
        glm::vec3 Velocity { 0.0f, 0.0f, 0.0f };
        RigidbodyConstraints Constraints = RigidbodyConstraints::None;
    };

    struct BoxColliderComponent
    {
        glm::vec3 HalfExtents { 0.5f, 0.5f, 0.5f };
        glm::vec3 Offset { 0.0f, 0.0f, 0.0f };
        bool IsTrigger = false;
    };

    struct AudioSourceComponent
    {
        bool Enabled = true;
        bool PlayOnStart = false;
        bool Looping = false;
        bool Muted = false;
        float Volume = 1.0f;
        std::string ClipPath;
        bool SimulatedPlaying = false;
    };

    struct AudioListenerComponent
    {
        bool Primary = true;
        float MasterGain = 1.0f;
    };

    enum class NativeScriptFieldType
    {
        Float = 0,
        Int,
        Bool,
        String
    };

    struct NativeScriptField
    {
        std::string Name;
        NativeScriptFieldType Type = NativeScriptFieldType::Float;
        std::variant<float, int, bool, std::string> Value = 0.0f;
    };

    struct NativeScriptComponent
    {
        bool Enabled = true;
        std::string ClassName;
        std::vector<NativeScriptField> Parameters;
        NativeScriptInstance* RuntimeInstance = nullptr;
    };
}
