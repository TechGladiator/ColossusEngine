#include "Scene/Scene.h"

#include "Renderer/EditorCamera.h"
#include "Renderer/SceneRenderer.h"
#include "Scene/Components.h"
#include "Scene/Entity.h"

#include <glm/gtc/matrix_transform.hpp>

namespace Colossus
{
    Entity Scene::CreateEntity(const std::string& name)
    {
        return CreateEntityWithUUID(UUID(), name);
    }

    Entity Scene::CreateEntityWithUUID(UUID uuid, const std::string& name)
    {
        Entity entity {m_Registry.create(), this};
        entity.AddComponent<IDComponent>(uuid);
        entity.AddComponent<TransformComponent>();
        entity.AddComponent<TagComponent>(name.empty() ? "Entity" : name);
        return entity;
    }

    void Scene::DestroyEntity(Entity entity)
    {
        m_Registry.destroy(entity);
    }

    void Scene::OnUpdateEditor(Timestep, const EditorCamera& camera)
    {
        SceneRenderer::RenderEditorScene(*this, camera);
    }

    void Scene::OnUpdateRuntime(Timestep)
    {
        const Entity primaryCamera = GetPrimaryCameraEntity();
        if (!primaryCamera)
        {
            return;
        }

        const auto& cameraComponent = primaryCamera.GetComponent<CameraComponent>();
        const auto& transform = primaryCamera.GetComponent<TransformComponent>();
        const glm::mat4 view = glm::inverse(transform.GetTransform());
        const glm::vec3 cameraPosition = transform.Translation;

        SceneRenderer::RenderRuntimeScene(*this, cameraComponent.Camera.GetProjection(), view, cameraPosition);
    }

    void Scene::OnViewportResize(uint32_t width, uint32_t height)
    {
        m_ViewportWidth = width;
        m_ViewportHeight = height;

        auto view = m_Registry.view<CameraComponent>();
        for (auto entity : view)
        {
            auto& cameraComponent = view.get<CameraComponent>(entity);
            if (!cameraComponent.FixedAspectRatio)
            {
                cameraComponent.Camera.SetViewportSize(width, height);
            }
        }
    }

    Entity Scene::GetPrimaryCameraEntity()
    {
        auto view = m_Registry.view<CameraComponent>();
        for (auto entity : view)
        {
            const auto& camera = view.get<CameraComponent>(entity);
            if (camera.Primary)
            {
                return {entity, this};
            }
        }

        return {};
    }
}
