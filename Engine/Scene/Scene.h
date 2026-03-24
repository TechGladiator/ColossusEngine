#pragma once

#include "Core/Base.h"
#include "Core/Timestep.h"
#include "Core/UUID.h"

#include <entt/entt.hpp>

namespace Colossus
{
    class EditorCamera;
    class Entity;

    class Scene
    {
    public:
        Scene() = default;

        Entity CreateEntity(const std::string& name = "Entity");
        Entity CreateEntityWithUUID(UUID uuid, const std::string& name);
        void DestroyEntity(Entity entity);

        void OnUpdateEditor(Timestep timestep, const EditorCamera& camera);
        void OnUpdateRuntime(Timestep timestep);
        void OnViewportResize(uint32_t width, uint32_t height);

        Entity GetPrimaryCameraEntity();
        entt::registry& Registry() { return m_Registry; }
        const entt::registry& Registry() const { return m_Registry; }

    private:
        entt::registry m_Registry;
        uint32_t m_ViewportWidth = 0;
        uint32_t m_ViewportHeight = 0;
    };
}
