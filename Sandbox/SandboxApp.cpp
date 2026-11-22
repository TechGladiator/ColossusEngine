#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include "Engine/Assets/AssetManager.h"
#include "Engine/Audio/AudioSystem.h"
#include "Engine/Core/Application.h"
#include "Engine/Core/Layer.h"
#include "Engine/Physics/PhysicsSystem.h"
#include "Engine/Serialization/SceneSerializer.h"
#include "Engine/Renderer/SceneRenderer.h"
#include "Engine/Scene/Scene.h"
#include "Engine/Scripting/ScriptingSystem.h"
#include "Sandbox/Scripts/SandboxScripts.h"

namespace Colossus
{
    // Runtime-only sample layer demonstrating scene loading and rendering.
    class SandboxLayer final : public Layer
    {
    public:
        SandboxLayer()
            : Layer("SandboxLayer"),
              m_AssetManager(std::filesystem::path(COLOSSUS_PROJECT_ROOT) / "Sandbox/Assets")
        {
        }

        void OnAttach() override
        {
            m_AssetManager.ScanAssets();

            m_Scene = CreateRef<Scene>();
            SceneSerializer serializer(m_Scene);
            if (!serializer.Deserialize(std::filesystem::path(COLOSSUS_PROJECT_ROOT) / "Sandbox/Assets/Scenes/DarkSoulsPrototype.colscene"))
            {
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
                cube.Spin() = SpinComponent {};
            }

            if (auto* physics = Application::Get().GetModuleRegistry().Get<PhysicsSystem>())
            {
                physics->OnRuntimeStart(*m_Scene);
            }
            if (auto* audio = Application::Get().GetModuleRegistry().Get<AudioSystem>())
            {
                audio->OnRuntimeStart(*m_Scene);
            }
            if (auto* scripting = Application::Get().GetModuleRegistry().Get<ScriptingSystem>())
            {
                scripting->OnRuntimeStart(*m_Scene);
            }
        }

        void OnDetach() override
        {
            if (auto* scripting = Application::Get().GetModuleRegistry().Get<ScriptingSystem>())
            {
                scripting->OnRuntimeStop(*m_Scene);
            }
            if (auto* audio = Application::Get().GetModuleRegistry().Get<AudioSystem>())
            {
                audio->OnRuntimeStop(*m_Scene);
            }
            if (auto* physics = Application::Get().GetModuleRegistry().Get<PhysicsSystem>())
            {
                physics->OnRuntimeStop(*m_Scene);
            }
        }

        void OnUpdate(Timestep timestep) override
        {
            m_Scene->OnUpdateRuntime(timestep);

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
            m_Renderer.RenderScene(*m_Scene, m_AssetManager, projection * view, cameraEntity.Transform().Translation);
        }

    private:
        AssetManager m_AssetManager;
        Ref<Scene> m_Scene;
        SceneRenderer m_Renderer;
    };

    // Application entry type for running the sandbox executable.
    class SandboxApplication final : public Application
    {
    public:
        SandboxApplication()
            : Application({ .Name = "Colossus Engine Sandbox", .Width = 1280, .Height = 720 })
        {
            if (auto* scripting = GetModuleRegistry().Get<ScriptingSystem>())
            {
                RegisterSandboxScripts(*scripting);
            }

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
