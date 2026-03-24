#pragma once

#include "Core/UUID.h"
#include "Scene/Components.h"
#include "Scene/Scene.h"

#include <entt/entt.hpp>

namespace Colossus
{
    class Scene;

    class Entity
    {
    public:
        Entity() = default;
        Entity(entt::entity handle, Scene* scene)
            : m_EntityHandle(handle), m_Scene(scene)
        {
        }

        template<typename TComponent, typename... Args>
        TComponent& AddComponent(Args&&... args)
        {
            return m_Scene->Registry().emplace<TComponent>(m_EntityHandle, std::forward<Args>(args)...);
        }

        template<typename TComponent>
        TComponent& GetComponent()
        {
            return m_Scene->Registry().get<TComponent>(m_EntityHandle);
        }

        template<typename TComponent>
        const TComponent& GetComponent() const
        {
            return m_Scene->Registry().get<TComponent>(m_EntityHandle);
        }

        template<typename TComponent>
        bool HasComponent() const
        {
            return m_Scene->Registry().all_of<TComponent>(m_EntityHandle);
        }

        template<typename TComponent>
        void RemoveComponent()
        {
            m_Scene->Registry().remove<TComponent>(m_EntityHandle);
        }

        UUID GetUUID() const { return GetComponent<IDComponent>().ID; }
        std::string& GetName() { return GetComponent<TagComponent>().Tag; }
        const std::string& GetName() const { return GetComponent<TagComponent>().Tag; }

        operator bool() const { return m_EntityHandle != entt::null; }
        operator entt::entity() const { return m_EntityHandle; }
        bool operator==(const Entity& other) const { return m_EntityHandle == other.m_EntityHandle && m_Scene == other.m_Scene; }
        bool operator!=(const Entity& other) const { return !(*this == other); }

    private:
        entt::entity m_EntityHandle {entt::null};
        Scene* m_Scene = nullptr;
    };
}
