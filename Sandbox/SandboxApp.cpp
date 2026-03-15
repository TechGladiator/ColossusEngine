#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "Engine/Core/Application.h"
#include "Engine/Core/Layer.h"
#include "Engine/Renderer/SceneRenderer.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    class SandboxLayer final : public Layer
    {
    public:
        SandboxLayer()
            : Layer("SandboxLayer")
        {
        }

        void OnAttach() override
        {
            m_Scene = CreateRef<Scene>();

            Entity camera = m_Scene->CreateEntity("Sandbox Camera");
            camera.Camera() = CameraComponent {};
            camera.Transform().Translation = { 0.0f, 1.5f, 5.0f };

            Entity light = m_Scene->CreateEntity("Sandbox Sun");
            light.Light() = LightComponent {};
            light.Light()->Direction = { -0.45f, -1.0f, -0.25f };
            light.Light()->Intensity = 1.2f;

            Entity cube = m_Scene->CreateEntity("Sandbox Cube");
            cube.MeshRenderer() = MeshRendererComponent {};
            cube.Transform().Translation = { 0.0f, 0.5f, 0.0f };
        }

        void OnUpdate(Timestep timestep) override
        {
            m_Rotation += timestep.GetSeconds() * 0.75f;

            Entity cube = m_Scene->GetEntity(m_Scene->GetEntityOrder().back());
            cube.Transform().Rotation.y = m_Rotation;

            Entity cameraEntity = m_Scene->GetPrimaryCameraEntity();
            if (!cameraEntity || !cameraEntity.Camera().has_value())
            {
                return;
            }

            const float width = static_cast<float>(Application::Get().GetWindow().GetWidth());
            const float height = static_cast<float>(Application::Get().GetWindow().GetHeight());
            const glm::mat4 projection = glm::perspective(glm::radians(cameraEntity.Camera()->FieldOfView), width / height, cameraEntity.Camera()->NearClip, cameraEntity.Camera()->FarClip);
            const glm::mat4 view = glm::inverse(cameraEntity.Transform().GetTransform());

            glViewport(0, 0, static_cast<GLsizei>(width), static_cast<GLsizei>(height));
            glEnable(GL_DEPTH_TEST);
            glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            m_Renderer.RenderGrid(projection * view);
            m_Renderer.RenderScene(*m_Scene, projection * view, cameraEntity.Transform().Translation);
        }

    private:
        Ref<Scene> m_Scene;
        SceneRenderer m_Renderer;
        float m_Rotation = 0.0f;
    };

    class SandboxApplication final : public Application
    {
    public:
        SandboxApplication()
            : Application({ .Name = "Colossus Engine Sandbox", .Width = 1280, .Height = 720 })
        {
            PushLayer(CreateRef<SandboxLayer>());
        }
    };
}

int main()
{
    Colossus::SandboxApplication application;
    application.Run();
    return 0;
}
