#include "Editor/EditorLayer.h"

#include <cstdio>
#include <cstring>
#include <filesystem>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

#ifdef COLOSSUS_HAS_IMGUIZMO
#include <ImGuizmo.h>
#endif

#include "Engine/Core/Application.h"
#include "Engine/Core/Log.h"
#include "Engine/Audio/AudioSystem.h"
#include "Engine/Platform/Input.h"
#include "Engine/Physics/PhysicsSystem.h"
#include "Engine/Scripting/ScriptingSystem.h"
#include "Engine/Serialization/SceneSerializer.h"

namespace Colossus
{
    namespace
    {
        bool DecomposeTransform(const glm::mat4& transform, glm::vec3& translation, glm::vec3& rotation, glm::vec3& scale)
        {
            translation = glm::vec3(transform[3]);

            glm::vec3 basisX = glm::vec3(transform[0]);
            glm::vec3 basisY = glm::vec3(transform[1]);
            glm::vec3 basisZ = glm::vec3(transform[2]);

            scale.x = glm::length(basisX);
            scale.y = glm::length(basisY);
            scale.z = glm::length(basisZ);

            if (scale.x <= 0.0f || scale.y <= 0.0f || scale.z <= 0.0f)
            {
                return false;
            }

            basisX /= scale.x;
            basisY /= scale.y;
            basisZ /= scale.z;

            glm::mat3 rotationMatrix;
            rotationMatrix[0] = basisX;
            rotationMatrix[1] = basisY;
            rotationMatrix[2] = basisZ;

            rotation = glm::eulerAngles(glm::quat_cast(rotationMatrix));
            return true;
        }
    }

    EditorLayer::EditorLayer()
        : Layer("EditorLayer"),
          m_AssetManager(std::filesystem::path(COLOSSUS_PROJECT_ROOT) / "Sandbox/Assets"),
          m_Framebuffer({ 1600, 900 })
    {
    }

    void EditorLayer::OnAttach()
    {
        m_AssetManager.ScanAssets();
        CreateDefaultScene();
        m_SceneHierarchyPanel.SetContext(m_EditorScene);
        m_ContentBrowserPanel.SetAssetRoot(m_AssetManager.GetAssetRoot());
    }

    void EditorLayer::OnUpdate(Timestep timestep)
    {
        const glm::vec2 viewportSize = m_ViewportPanel.GetSize();
        if (viewportSize.x > 0.0f && viewportSize.y > 0.0f &&
            (m_Framebuffer.GetSpecification().Width != static_cast<uint32_t>(viewportSize.x) ||
                m_Framebuffer.GetSpecification().Height != static_cast<uint32_t>(viewportSize.y)))
        {
            m_Framebuffer.Resize(static_cast<uint32_t>(viewportSize.x), static_cast<uint32_t>(viewportSize.y));
            m_EditorCamera.SetViewportSize(viewportSize.x, viewportSize.y);
        }

        m_EditorCamera.OnUpdate(timestep, m_ViewportPanel.IsHovered() && m_SceneState == SceneState::Edit);

        Ref<Scene> scene = GetActiveScene();
        if (m_SceneState == SceneState::Play && scene != nullptr)
        {
            scene->OnUpdateRuntime(timestep);
        }

        m_Framebuffer.Bind();
        glEnable(GL_DEPTH_TEST);
        glClearColor(0.08f, 0.09f, 0.11f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_SceneRenderer.RenderGrid(m_EditorCamera.GetViewProjection());
        if (scene != nullptr)
        {
            m_SceneRenderer.RenderScene(*scene, m_AssetManager, m_EditorCamera.GetViewProjection(), m_EditorCamera.GetPosition());
        }
        m_Framebuffer.Unbind();
    }

    void EditorLayer::OnImGuiRender()
    {
        DrawDockspace();
        DrawMenuBar();
        DrawToolbar();

        m_SceneHierarchyPanel.OnImGuiRender(m_SelectionContext);
        m_InspectorPanel.OnImGuiRender(m_SelectionContext, m_AssetManager, m_SelectedAsset);
        m_ContentBrowserPanel.OnImGuiRender(m_AssetManager, m_SelectedAsset);
        m_ViewportPanel.OnImGuiRender(m_Framebuffer.GetColorAttachmentRendererId());
        DrawConsole();
        DrawGizmos();

        if (m_ShowDemoWindow)
        {
            ImGui::ShowDemoWindow(&m_ShowDemoWindow);
        }

        ImGui::End();
    }

    void EditorLayer::OnEvent(Event& event)
    {
        m_EditorCamera.OnEvent(event);

        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<KeyPressedEvent>([this](KeyPressedEvent& e) { return OnKeyPressed(e); });
    }

    bool EditorLayer::OnKeyPressed(KeyPressedEvent& event)
    {
        if (event.GetRepeatCount() > 0)
        {
            return false;
        }

        const bool control = Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL) || Input::IsKeyPressed(GLFW_KEY_RIGHT_CONTROL);

        switch (event.GetKeyCode())
        {
        case GLFW_KEY_P:
            if (control)
            {
                if (m_SceneState == SceneState::Edit)
                {
                    OnScenePlay();
                }
                else
                {
                    OnSceneStop();
                }
                return true;
            }
            break;
        case GLFW_KEY_N:
            if (control)
            {
                NewScene();
                return true;
            }
            break;
        case GLFW_KEY_O:
            if (control)
            {
                OpenScene(m_ScenePathBuffer);
                return true;
            }
            break;
        case GLFW_KEY_S:
            if (control)
            {
                SaveScene(m_ScenePathBuffer);
                return true;
            }
            break;
        case GLFW_KEY_Q:
            m_GizmoOperation = 7;
            break;
        case GLFW_KEY_W:
            m_GizmoOperation = 0;
            break;
        case GLFW_KEY_E:
            m_GizmoOperation = 1;
            break;
        case GLFW_KEY_R:
            m_GizmoOperation = 2;
            break;
        default:
            break;
        }

        return false;
    }

    void EditorLayer::NewScene()
    {
        if (m_SceneState == SceneState::Play)
        {
            OnSceneStop();
        }

        CreateDefaultScene();
        m_SelectionContext = {};
        m_SceneHierarchyPanel.SetContext(m_EditorScene);
    }

    void EditorLayer::OpenScene(const std::filesystem::path& path)
    {
        if (m_SceneState == SceneState::Play)
        {
            OnSceneStop();
        }

        Ref<Scene> newScene = CreateRef<Scene>();
        SceneSerializer serializer(newScene);
        if (serializer.Deserialize(path))
        {
            m_EditorScene = newScene;
            m_SelectionContext = {};
            m_SceneHierarchyPanel.SetContext(m_EditorScene);
            std::snprintf(m_ScenePathBuffer, sizeof(m_ScenePathBuffer), "%s", path.string().c_str());
            COLOSSUS_INFO("Loaded scene: " + path.string());
        }
    }

    void EditorLayer::SaveScene(const std::filesystem::path& path)
    {
        std::filesystem::create_directories(path.parent_path());
        SceneSerializer serializer(m_EditorScene);
        if (serializer.Serialize(path))
        {
            std::snprintf(m_ScenePathBuffer, sizeof(m_ScenePathBuffer), "%s", path.string().c_str());
            COLOSSUS_INFO("Saved scene: " + path.string());
        }
    }

    void EditorLayer::OnScenePlay()
    {
        if (m_SceneState == SceneState::Play || m_EditorScene == nullptr)
        {
            return;
        }

        m_RuntimeScene = m_EditorScene->Copy();

        if (auto* physics = Application::Get().GetModuleRegistry().Get<PhysicsSystem>())
        {
            physics->OnRuntimeStart(*m_RuntimeScene);
        }
        if (auto* audio = Application::Get().GetModuleRegistry().Get<AudioSystem>())
        {
            audio->OnRuntimeStart(*m_RuntimeScene);
        }
        if (auto* scripting = Application::Get().GetModuleRegistry().Get<ScriptingSystem>())
        {
            scripting->OnRuntimeStart(*m_RuntimeScene);
        }

        m_SceneState = SceneState::Play;
        m_SelectionContext = {};
        m_SceneHierarchyPanel.SetContext(m_RuntimeScene);
        COLOSSUS_INFO("Entered Play mode.");
    }

    void EditorLayer::OnSceneStop()
    {
        if (m_SceneState == SceneState::Edit)
        {
            return;
        }

        if (m_RuntimeScene != nullptr)
        {
            if (auto* scripting = Application::Get().GetModuleRegistry().Get<ScriptingSystem>())
            {
                scripting->OnRuntimeStop(*m_RuntimeScene);
            }
            if (auto* audio = Application::Get().GetModuleRegistry().Get<AudioSystem>())
            {
                audio->OnRuntimeStop(*m_RuntimeScene);
            }
            if (auto* physics = Application::Get().GetModuleRegistry().Get<PhysicsSystem>())
            {
                physics->OnRuntimeStop(*m_RuntimeScene);
            }
        }

        m_RuntimeScene.reset();
        m_SceneState = SceneState::Edit;
        m_SelectionContext = {};
        m_SceneHierarchyPanel.SetContext(m_EditorScene);
        COLOSSUS_INFO("Returned to Edit mode.");
    }

    void EditorLayer::CreateDefaultScene()
    {
        m_EditorScene = CreateRef<Scene>();
        m_RuntimeScene.reset();
        m_SceneState = SceneState::Edit;

        Entity camera = m_EditorScene->CreateEntity("Editor Camera");
        camera.Camera() = CameraComponent {};
        camera.Transform().Translation = { 0.0f, 2.5f, 6.0f };

        Entity light = m_EditorScene->CreateEntity("Sun");
        light.Light() = LightComponent {};
        light.Light()->Direction = { -0.4f, -1.0f, -0.25f };
        light.Light()->Intensity = 1.3f;

        Entity cube = m_EditorScene->CreateEntity("Prototype Cube");
        cube.MeshRenderer() = MeshRendererComponent {};
        cube.Transform().Translation = { 0.0f, 0.5f, 0.0f };
        cube.MeshRenderer()->AlbedoColor = { 0.75f, 0.7f, 0.6f, 1.0f };
        cube.Spin() = SpinComponent {};
        cube.Spin()->Speed = 1.2f;
        cube.Rigidbody() = RigidbodyComponent {};
        cube.Rigidbody()->UseGravity = false;

        Entity importedMesh = m_EditorScene->CreateEntity("Imported Pyramid");
        importedMesh.MeshRenderer() = MeshRendererComponent {};
        importedMesh.Transform().Translation = { 2.0f, 0.0f, 0.0f };
        importedMesh.MeshRenderer()->MeshAsset = m_AssetManager.GetHandleForPath("Models/PrototypePyramid.obj");
        importedMesh.MeshRenderer()->AlbedoTextureAsset = m_AssetManager.GetHandleForPath("Textures/Checkerboard.ppm");
        importedMesh.MeshRenderer()->AlbedoColor = { 0.9f, 0.9f, 0.95f, 1.0f };
        importedMesh.NativeScript() = NativeScriptComponent {};
        importedMesh.NativeScript()->BehaviorName = "HoverSpin";

        Entity listener = m_EditorScene->CreateEntity("Audio Listener");
        listener.AudioListener() = AudioListenerComponent {};

        Entity source = m_EditorScene->CreateEntity("Ambient Source");
        source.AudioSource() = AudioSourceComponent {};
        source.AudioSource()->PlayOnStart = true;
        source.AudioSource()->ClipPath = "Audio/placeholder.wav";
        source.Transform().Translation = { -2.0f, 0.5f, 0.0f };
    }

    Ref<Scene> EditorLayer::GetActiveScene() const
    {
        return m_SceneState == SceneState::Play ? m_RuntimeScene : m_EditorScene;
    }

    void EditorLayer::DrawDockspace()
    {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);
        ImGui::SetNextWindowViewport(viewport->ID);

        constexpr ImGuiWindowFlags windowFlags =
            ImGuiWindowFlags_MenuBar |
            ImGuiWindowFlags_NoDocking |
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoNavFocus;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::Begin("ColossusDockspace", nullptr, windowFlags);
        ImGui::PopStyleVar(2);

        ImGuiID dockspaceId = ImGui::GetID("ColossusDockspaceRoot");
        ImGui::DockSpace(dockspaceId, ImVec2 { 0.0f, 0.0f }, ImGuiDockNodeFlags_PassthruCentralNode);
    }

    void EditorLayer::DrawMenuBar()
    {
        if (ImGui::BeginMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("New Scene", "Ctrl+N"))
                {
                    NewScene();
                }
                if (ImGui::MenuItem("Open Scene", "Ctrl+O"))
                {
                    OpenScene(m_ScenePathBuffer);
                }
                if (ImGui::MenuItem("Save Scene", "Ctrl+S"))
                {
                    SaveScene(m_ScenePathBuffer);
                }
                if (ImGui::MenuItem("Play/Stop", "Ctrl+P"))
                {
                    if (m_SceneState == SceneState::Edit)
                    {
                        OnScenePlay();
                    }
                    else
                    {
                        OnSceneStop();
                    }
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Exit"))
                {
                    Application::Get().Close();
                }
                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("Entity"))
            {
                if (ImGui::MenuItem("Create Cube"))
                {
                    m_SelectionContext = m_EditorScene->CreateEntity("Cube");
                    m_SelectionContext.MeshRenderer() = MeshRendererComponent {};
                }
                if (ImGui::MenuItem("Create Camera"))
                {
                    m_SelectionContext = m_EditorScene->CreateEntity("Camera");
                    m_SelectionContext.Camera() = CameraComponent {};
                }
                if (ImGui::MenuItem("Create Directional Light"))
                {
                    m_SelectionContext = m_EditorScene->CreateEntity("Directional Light");
                    m_SelectionContext.Light() = LightComponent {};
                }
                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("View"))
            {
                ImGui::MenuItem("ImGui Demo", nullptr, &m_ShowDemoWindow);
                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("Assets"))
            {
                if (ImGui::MenuItem("Refresh Asset Registry"))
                {
                    m_AssetManager.ScanAssets();
                }
                ImGui::EndMenu();
            }

            ImGui::EndMenuBar();
        }
    }

    void EditorLayer::DrawToolbar()
    {
        ImGui::Begin("Toolbar");
        if (ImGui::Button("New"))
        {
            NewScene();
        }
        ImGui::SameLine();
        if (ImGui::Button("Save"))
        {
            SaveScene(m_ScenePathBuffer);
        }
        ImGui::SameLine();
        if (m_SceneState == SceneState::Edit)
        {
            if (ImGui::Button("Play"))
            {
                OnScenePlay();
            }
        }
        else
        {
            if (ImGui::Button("Stop"))
            {
                OnSceneStop();
            }
        }
        ImGui::SameLine();
        ImGui::TextUnformatted(m_SceneState == SceneState::Edit ? "Edit" : "Play");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputText("##ScenePath", m_ScenePathBuffer, sizeof(m_ScenePathBuffer));
        ImGui::End();
    }

    void EditorLayer::DrawConsole()
    {
        ImGui::Begin("Console");
        const auto entries = Log::GetEntries();
        for (const auto& entry : entries)
        {
            ImGui::TextUnformatted(entry.Message.c_str());
        }
        ImGui::End();
    }

    void EditorLayer::DrawGizmos()
    {
#ifdef COLOSSUS_HAS_IMGUIZMO
        if (!m_SelectionContext || m_GizmoOperation == 7 || !m_ViewportPanel.IsHovered() || m_SceneState != SceneState::Edit)
        {
            return;
        }

        ImGuizmo::SetOrthographic(false);
        ImGuizmo::SetDrawlist();

        const auto& bounds = m_ViewportPanel.GetBounds();
        ImGuizmo::SetRect(bounds[0].x, bounds[0].y, bounds[1].x - bounds[0].x, bounds[1].y - bounds[0].y);

        glm::mat4 transform = m_SelectionContext.Transform().GetTransform();
        glm::mat4 view = m_EditorCamera.GetViewMatrix();
        glm::mat4 projection = m_EditorCamera.GetProjection();

        if (ImGuizmo::Manipulate(glm::value_ptr(view), glm::value_ptr(projection), static_cast<ImGuizmo::OPERATION>(m_GizmoOperation), ImGuizmo::LOCAL, glm::value_ptr(transform)))
        {
            glm::vec3 translation;
            glm::vec3 rotation;
            glm::vec3 scale;
            if (DecomposeTransform(transform, translation, rotation, scale))
            {
                m_SelectionContext.Transform().Translation = translation;
                m_SelectionContext.Transform().Rotation = rotation;
                m_SelectionContext.Transform().Scale = scale;
            }
        }
#endif
    }
}
