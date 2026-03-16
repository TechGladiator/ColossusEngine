#pragma once

#include <optional>

#include "Engine/Scene/Components.h"
#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    class Scene;

    // Lightweight scene handle that exposes component accessors by UUID.
    class Entity
    {
    public:
        Entity() = default;
        Entity(UUID uuid, Scene* scene);

        UUID GetUUID() const { return m_UUID; }
        bool IsValid() const;

        explicit operator bool() const { return IsValid(); }

        bool operator==(const Entity& other) const = default;

        TagComponent& Tag() const;
        TransformComponent& Transform() const;
        std::optional<CameraComponent>& Camera() const;
        std::optional<LightComponent>& Light() const;
        std::optional<MeshRendererComponent>& MeshRenderer() const;
        std::optional<SpinComponent>& Spin() const;

    private:
        UUID m_UUID {};
        Scene* m_Scene = nullptr;
    };
}
