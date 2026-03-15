#include "Engine/Scene/Scene.h"

#include <algorithm>

namespace Colossus
{
    Entity::Entity(UUID uuid, Scene* scene)
        : m_UUID(uuid), m_Scene(scene)
    {
    }

    bool Entity::IsValid() const
    {
        return m_Scene != nullptr && m_Scene->TryGetEntityData(m_UUID) != nullptr;
    }

    TagComponent& Entity::Tag() const
    {
        return m_Scene->TryGetEntityData(m_UUID)->Tag;
    }

    TransformComponent& Entity::Transform() const
    {
        return m_Scene->TryGetEntityData(m_UUID)->Transform;
    }

    std::optional<CameraComponent>& Entity::Camera() const
    {
        return m_Scene->TryGetEntityData(m_UUID)->Camera;
    }

    std::optional<LightComponent>& Entity::Light() const
    {
        return m_Scene->TryGetEntityData(m_UUID)->Light;
    }

    std::optional<MeshRendererComponent>& Entity::MeshRenderer() const
    {
        return m_Scene->TryGetEntityData(m_UUID)->MeshRenderer;
    }

    std::optional<SpinComponent>& Entity::Spin() const
    {
        return m_Scene->TryGetEntityData(m_UUID)->Spin;
    }

    Entity Scene::CreateEntity(const std::string& name)
    {
        return CreateEntityWithUUID(UUID(), name);
    }

    Entity Scene::CreateEntityWithUUID(UUID uuid, const std::string& name)
    {
        SceneEntityData data;
        data.Id = uuid;
        data.Tag.Tag = name;

        m_EntityOrder.push_back(uuid);
        m_Entities.emplace(uuid, data);
        return Entity(uuid, this);
    }

    void Scene::DestroyEntity(Entity entity)
    {
        if (!entity)
        {
            return;
        }

        m_Entities.erase(entity.GetUUID());
        std::erase(m_EntityOrder, entity.GetUUID());
    }

    Entity Scene::DuplicateEntity(Entity entity)
    {
        if (!entity)
        {
            return {};
        }

        const auto* source = TryGetEntityData(entity.GetUUID());
        Entity duplicate = CreateEntity(source->Tag.Tag + " Copy");
        auto* destination = TryGetEntityData(duplicate.GetUUID());
        destination->Transform = source->Transform;
        destination->Camera = source->Camera;
        destination->Light = source->Light;
        destination->MeshRenderer = source->MeshRenderer;
        destination->Spin = source->Spin;
        return duplicate;
    }

    Entity Scene::GetEntity(UUID uuid)
    {
        return TryGetEntityData(uuid) != nullptr ? Entity(uuid, this) : Entity();
    }

    const SceneEntityData* Scene::TryGetEntityData(UUID uuid) const
    {
        const auto iterator = m_Entities.find(uuid);
        return iterator != m_Entities.end() ? &iterator->second : nullptr;
    }

    SceneEntityData* Scene::TryGetEntityData(UUID uuid)
    {
        const auto iterator = m_Entities.find(uuid);
        return iterator != m_Entities.end() ? &iterator->second : nullptr;
    }

    Entity Scene::GetPrimaryCameraEntity()
    {
        for (const auto id : m_EntityOrder)
        {
            auto* data = TryGetEntityData(id);
            if (data != nullptr && data->Camera.has_value() && data->Camera->Primary)
            {
                return Entity(id, this);
            }
        }

        return {};
    }

    glm::mat4 Scene::GetEntityWorldTransform(Entity entity) const
    {
        const auto* data = TryGetEntityData(entity.GetUUID());
        return data != nullptr ? data->Transform.GetTransform() : glm::mat4(1.0f);
    }

    Ref<Scene> Scene::Copy() const
    {
        Ref<Scene> newScene = CreateRef<Scene>();
        for (const auto id : m_EntityOrder)
        {
            const auto* data = TryGetEntityData(id);
            auto& newData = newScene->m_Entities[id];
            newData = *data;
            newScene->m_EntityOrder.push_back(id);
        }

        return newScene;
    }

    void Scene::OnUpdateRuntime(Timestep timestep)
    {
        for (const auto id : m_EntityOrder)
        {
            auto* data = TryGetEntityData(id);
            if (data == nullptr || !data->Spin.has_value())
            {
                continue;
            }

            const glm::vec3 axis = glm::length(data->Spin->Axis) > 0.0f ? glm::normalize(data->Spin->Axis) : glm::vec3(0.0f, 1.0f, 0.0f);
            data->Transform.Rotation += axis * data->Spin->Speed * timestep.GetSeconds();
        }
    }

    void Scene::Clear()
    {
        m_Entities.clear();
        m_EntityOrder.clear();
    }
}
