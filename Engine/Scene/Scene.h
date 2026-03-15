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
    struct SceneEntityData
    {
        UUID Id;
        TagComponent Tag;
        TransformComponent Transform;
        std::optional<CameraComponent> Camera;
        std::optional<LightComponent> Light;
        std::optional<MeshRendererComponent> MeshRenderer;
        std::optional<SpinComponent> Spin;
    };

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

        Entity GetPrimaryCameraEntity();
        glm::mat4 GetEntityWorldTransform(Entity entity) const;

        Ref<Scene> Copy() const;

        void OnUpdateRuntime(Timestep timestep);

        void Clear();

    private:
        std::unordered_map<UUID, SceneEntityData> m_Entities;
        std::vector<UUID> m_EntityOrder;
    };
}
