#include "Core/Application.h"
#include "Core/Layer.h"
#include "Platform/Window.h"
#include "Scene/Components.h"
#include "Scene/Entity.h"
#include "Scene/Scene.h"

using namespace Colossus;

namespace
{
    class SandboxLayer : public Layer
    {
    public:
        SandboxLayer()
            : Layer("SandboxLayer")
        {
        }

        void OnAttach() override
        {
            m_Scene = CreateRef<Scene>();

            Entity camera = m_Scene->CreateEntity("Runtime Camera");
            auto& cameraTransform = camera.GetComponent<TransformComponent>();
            cameraTransform.Translation = {0.0f, 2.0f, 6.0f};
            cameraTransform.Rotation = {-15.0f, 0.0f, 0.0f};
            auto& cameraComponent = camera.AddComponent<CameraComponent>();
            cameraComponent.Primary = true;

            Entity light = m_Scene->CreateEntity("Directional Light");
            auto& lightComponent = light.AddComponent<LightComponent>();
            lightComponent.Direction = {-0.3f, -1.0f, -0.1f};
            lightComponent.Intensity = 1.2f;

            m_Cube = m_Scene->CreateEntity("Runtime Cube");
            auto& meshRenderer = m_Cube.AddComponent<MeshRendererComponent>();
            meshRenderer.Material.AlbedoColor = {0.18f, 0.52f, 0.74f, 1.0f};
        }

        void OnUpdate(Timestep timestep) override
        {
            auto& window = Application::Get().GetWindow();
            m_Scene->OnViewportResize(window.GetWidth(), window.GetHeight());

            auto& transform = m_Cube.GetComponent<TransformComponent>();
            transform.Rotation.y += 45.0f * timestep.GetSeconds();

            m_Scene->OnUpdateRuntime(timestep);
        }

    private:
        Ref<Scene> m_Scene;
        Entity m_Cube;
    };
}

int main()
{
    ApplicationSpecification specification;
    specification.Name = "Colossus Engine Sandbox";
    specification.WorkingDirectory = std::filesystem::current_path();
    specification.Width = 1600;
    specification.Height = 900;
    specification.EnableImGui = false;

    Application application(specification);
    application.PushLayer(new SandboxLayer());
    application.Run();
    return 0;
}
