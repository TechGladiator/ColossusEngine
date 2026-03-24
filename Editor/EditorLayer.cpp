#include "Editor/EditorLayer.h"

#include "Assets/AssetManager.h"
#include "Core/Application.h"
#include "Core/ImGuiLayer.h"
#include "Core/Log.h"
#include "Platform/Input.h"
#include "Renderer/Framebuffer.h"
#include "Scene/Components.h"
#include "Scene/Scene.h"
#include "Scene/SceneSerializer.h"
#include "Utilities/FileDialogs.h"

#include <imgui.h>
#include <ImGuizmo.h>
#include <GLFW/glfw3.h>
#include <glm/gtx/matrix_decompose.hpp>
#include <glm/gtx/quaternion.hpp>

namespace Colossus
{
    namespace
    {
        static bool DecomposeTransform(const glm::mat4& transform, glm::vec3& translation, glm::vec3& rotation, glm::vec3& scale)
        {
            using namespace glm;

            vec3 skew;
            vec4 perspective;
            quat orientation;
            decompose(transform, scale, orientation, translation, skew, perspective);
            rotation = degrees(eulerAngles(orientation));
            return true;
        }
    }

    EditorLayer::EditorLayer()
        : Layer("EditorLayer"), m_EditorCamera(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f)
    {
    }

    void EditorLayer::OnAttach()
    {
        AssetManager::SetAssetDirectory("Sandbox/Assets");
        m_Framebuffer = CreateRef<Framebuffer>(FramebufferSpecification {1280, 720});
        NewScene();
        m_GizmoType = ImGuizmo::TRANSLATE;
    }

    void EditorLayer::OnUpdate(Timestep timestep)
    {
        if (m_ViewportSize.x > 0.0f && m_ViewportSize.y > 0.0f)
        {
            const auto& specification = m_Framebuffer->GetSpecification();
            if (specification.Width != static_cast<uint32_t>(m_ViewportSize.x) || specification.Height != static_cast<uint32_t>(m_ViewportSize.y))
            {
                m_Framebuffer->Resize(static_cast<uint32_t>(m_ViewportSize.x), static_cast<uint32_t>(m_ViewportSize.y));
                m_EditorCamera.SetViewportSize(m_ViewportSize.x, m_ViewportSize.y);
                m_ActiveScene->OnViewportResize(static_cast<uint32_t>(m_ViewportSize.x), static_cast<uint32_t>(m_ViewportSize.y));
            }
        }

        if (m_ViewportFocused || m_ViewportHovered)
        {
            m_EditorCamera.OnUpdate(timestep);
        }

        m_Framebuffer->Bind();
        m_ActiveScene->OnUpdateEditor(timestep, m_EditorCamera);
        m_Framebuffer->Unbind();
    }

    void EditorLayer::OnImGuiRender()
    {
        DrawDockspace();
        DrawToolbar();
        m_SceneHierarchyPanel.OnImGuiRender();
        m_ContentBrowserPanel.OnImGuiRender();
        m_ConsolePanel.OnImGuiRender();
        DrawViewport();
    }

    void EditorLayer::OnEvent(Event& event)
    {
        m_EditorCamera.OnEvent(event);

        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<KeyPressedEvent>([this](KeyPressedEvent& keyEvent)
        {
            return OnKeyPressed(keyEvent);
        });
    }

    bool EditorLayer::OnKeyPressed(KeyPressedEvent& event)
    {
        if (event.IsRepeat())
        {
            return false;
        }

        const bool control = Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL) || Input::IsKeyPressed(GLFW_KEY_RIGHT_CONTROL);
        switch (event.GetKeyCode())
        {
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
                OpenScene();
                return true;
            }
            break;
        case GLFW_KEY_S:
            if (control)
            {
                SaveSceneAs();
                return true;
            }
            break;
        case GLFW_KEY_Q:
            m_GizmoType = -1;
            break;
        case GLFW_KEY_W:
            m_GizmoType = ImGuizmo::TRANSLATE;
            break;
        case GLFW_KEY_E:
            m_GizmoType = ImGuizmo::ROTATE;
            break;
        case GLFW_KEY_R:
            m_GizmoType = ImGuizmo::SCALE;
            break;
        default:
            break;
        }

        return false;
    }

    void EditorLayer::NewScene()
    {
        m_ActiveScene = CreateRef<Scene>();
        m_SceneHierarchyPanel.SetContext(m_ActiveScene);
        CreateDefaultScene();
        m_ActiveScene->OnViewportResize(static_cast<uint32_t>(m_ViewportSize.x), static_cast<uint32_t>(m_ViewportSize.y));
        m_EditorScenePath.clear();
    }

    void EditorLayer::OpenScene()
    {
        const auto path = FileDialogs::OpenFile("Colossus Scene (*.colossus)\0*.colossus\0All Files (*.*)\0*.*\0");
        if (!path.empty())
        {
            OpenScene(path);
        }
    }

    void EditorLayer::OpenScene(const std::filesystem::path& path)
    {
        Ref<Scene> scene = CreateRef<Scene>();
        SceneSerializer serializer(scene);
        if (serializer.Deserialize(path))
        {
            m_ActiveScene = scene;
            m_ActiveScene->OnViewportResize(static_cast<uint32_t>(m_ViewportSize.x), static_cast<uint32_t>(m_ViewportSize.y));
            m_SceneHierarchyPanel.SetContext(m_ActiveScene);
            m_EditorScenePath = path;
            COLOSSUS_EDITOR_INFO("Opened scene.");
        }
        else
        {
            COLOSSUS_EDITOR_ERROR("Failed to open scene.");
        }
    }

    void EditorLayer::SaveSceneAs()
    {
        auto path = FileDialogs::SaveFile("Colossus Scene (*.colossus)\0*.colossus\0All Files (*.*)\0*.*\0");
        if (path.empty())
        {
            return;
        }

        if (path.extension() != ".colossus")
        {
            path += ".colossus";
        }

        if (!path.parent_path().empty())
        {
            std::filesystem::create_directories(path.parent_path());
        }

        SceneSerializer serializer(m_ActiveScene);
        if (serializer.Serialize(path))
        {
            m_EditorScenePath = path;
            COLOSSUS_EDITOR_INFO("Saved scene.");
        }
        else
        {
            COLOSSUS_EDITOR_ERROR("Failed to save scene.");
        }
    }

    void EditorLayer::CreateDefaultScene()
    {
        Entity camera = m_ActiveScene->CreateEntity("Camera");
        camera.GetComponent<TransformComponent>().Translation = {0.0f, 2.0f, 6.0f};
        camera.GetComponent<TransformComponent>().Rotation = {-15.0f, 0.0f, 0.0f};
        auto& cameraComponent = camera.AddComponent<CameraComponent>();
        cameraComponent.Primary = true;

        Entity light = m_ActiveScene->CreateEntity("Directional Light");
        auto& lightComponent = light.AddComponent<LightComponent>();
        lightComponent.Direction = {-0.4f, -1.0f, -0.2f};
        lightComponent.Intensity = 1.2f;

        Entity cube = m_ActiveScene->CreateEntity("Prototype Cube");
        auto& meshRenderer = cube.AddComponent<MeshRendererComponent>();
        meshRenderer.Material.AlbedoColor = {0.72f, 0.19f, 0.14f, 1.0f};
    }

    void EditorLayer::DrawDockspace()
    {
        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);
        windowFlags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        windowFlags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::Begin("ColossusDockspace", nullptr, windowFlags);
        ImGui::PopStyleVar(2);

        ImGui::DockSpace(ImGui::GetID("ColossusDockspaceRoot"), ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);

        if (ImGui::BeginMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("New Scene", "Ctrl+N"))
                {
                    NewScene();
                }

                if (ImGui::MenuItem("Open Scene...", "Ctrl+O"))
                {
                    OpenScene();
                }

                if (ImGui::MenuItem("Save Scene As...", "Ctrl+S"))
                {
                    SaveSceneAs();
                }

                if (ImGui::MenuItem("Exit"))
                {
                    Application::Get().Close();
                }

                ImGui::EndMenu();
            }

            ImGui::EndMenuBar();
        }

        ImGui::End();
    }

    void EditorLayer::DrawToolbar()
    {
        ImGui::Begin("Toolbar");
        if (ImGui::Button("Translate"))
        {
            m_GizmoType = ImGuizmo::TRANSLATE;
        }
        ImGui::SameLine();
        if (ImGui::Button("Rotate"))
        {
            m_GizmoType = ImGuizmo::ROTATE;
        }
        ImGui::SameLine();
        if (ImGui::Button("Scale"))
        {
            m_GizmoType = ImGuizmo::SCALE;
        }
        ImGui::SameLine();
        ImGui::TextDisabled("Play mode arrives in Phase 2");
        ImGui::End();
    }

    void EditorLayer::DrawViewport()
    {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2 {0.0f, 0.0f});
        ImGui::Begin("Viewport");

        m_ViewportFocused = ImGui::IsWindowFocused();
        m_ViewportHovered = ImGui::IsWindowHovered();

        if (auto* imguiLayer = Application::Get().GetImGuiLayer())
        {
            imguiLayer->SetBlockEvents(!(m_ViewportFocused || m_ViewportHovered));
        }

        const ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
        m_ViewportSize = {viewportPanelSize.x, viewportPanelSize.y};

        const uint32_t textureId = m_Framebuffer->GetColorAttachmentRendererID();
        ImGui::Image(reinterpret_cast<void*>(static_cast<uintptr_t>(textureId)), viewportPanelSize, ImVec2 {0.0f, 1.0f}, ImVec2 {1.0f, 0.0f});

        DrawGizmos();

        ImGui::End();
        ImGui::PopStyleVar();
    }

    void EditorLayer::DrawGizmos()
    {
        Entity selectedEntity = m_SceneHierarchyPanel.GetSelectedEntity();
        if (!selectedEntity || m_GizmoType == -1)
        {
            return;
        }

        ImGuizmo::SetOrthographic(false);
        ImGuizmo::SetDrawlist();

        const ImVec2 windowPosition = ImGui::GetWindowPos();
        const ImVec2 windowSize = ImGui::GetWindowSize();
        ImGuizmo::SetRect(windowPosition.x, windowPosition.y, windowSize.x, windowSize.y);

        auto& transformComponent = selectedEntity.GetComponent<TransformComponent>();
        glm::mat4 transform = transformComponent.GetTransform();

        const bool snap = Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL) || Input::IsKeyPressed(GLFW_KEY_RIGHT_CONTROL);
        float snapValue = 0.5f;
        if (m_GizmoType == ImGuizmo::ROTATE)
        {
            snapValue = 45.0f;
        }
        float snapValues[3] = {snapValue, snapValue, snapValue};

        glm::mat4 view = m_EditorCamera.GetViewMatrix();
        glm::mat4 projection = m_EditorCamera.GetProjection();

        ImGuizmo::Manipulate(
            &view[0][0],
            &projection[0][0],
            static_cast<ImGuizmo::OPERATION>(m_GizmoType),
            ImGuizmo::LOCAL,
            &transform[0][0],
            nullptr,
            snap ? snapValues : nullptr);

        if (ImGuizmo::IsUsing())
        {
            glm::vec3 translation;
            glm::vec3 rotation;
            glm::vec3 scale;
            DecomposeTransform(transform, translation, rotation, scale);

            transformComponent.Translation = translation;
            transformComponent.Rotation = rotation;
            transformComponent.Scale = scale;
        }
    }
}
