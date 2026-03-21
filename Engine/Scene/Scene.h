#pragma once

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include <glm/glm.hpp>

#include "Engine/Core/Base.h"
#include "Engine/Core/Timestep.h"
#include "Engine/Scene/Components.h"
#include "Engine/Scene/Entity.h"
#include "Engine/Utilities/UUID.h"

namespace Colossus
{
    // POD storage for all components currently supported by an entity.
    struct SceneEntityData
    {
        UUID Id;
        TagComponent Tag;
        TransformComponent Transform;
        std::optional<CameraComponent> Camera;
        std::optional<LightComponent> Light;
        std::optional<MeshRendererComponent> MeshRenderer;
        std::optional<SpinComponent> Spin;
        std::optional<RigidbodyComponent> Rigidbody;
        std::optional<BoxColliderComponent> BoxCollider;
        std::optional<AudioSourceComponent> AudioSource;
        std::optional<AudioListenerComponent> AudioListener;
        std::optional<NativeScriptComponent> NativeScript;
    };

    // Lightweight scene graph/state container used by both editor and runtime.
    class Scene
    {
    public:
        Scene() = default;

        Entity CreateEntity(const std::string& name = "Entity");
        Entity CreateEntityWithUUID(UUID uuid, const std::string& name);
        void DestroyEntity(Entity entity);
        Entity DuplicateEntity(Entity entity);

        Entity GetEntity(UUID uuid);
        const std::vector<UUID>& GetEntityOrder() const { return m_EntityOrder; }
        const SceneEntityData* TryGetEntityData(UUID uuid) const;
        SceneEntityData* TryGetEntityData(UUID uuid);

        // Returns the entity tagged as the active game camera.
        Entity GetPrimaryCameraEntity();
        // Builds world-space transform for rendering and gizmo manipulation.
        glm::mat4 GetEntityWorldTransform(Entity entity) const;

        // Deep-copy helper for edit/play scene duplication.
        Ref<Scene> Copy() const;

        // Runs lightweight runtime-only behavior and subsystem simulation hooks.
        void OnUpdateRuntime(Timestep timestep);

        // Removes all entities and resets scene state.
        void Clear();

    private:
        std::unordered_map<UUID, SceneEntityData> m_Entities;
        std::vector<UUID> m_EntityOrder;
    };
}
