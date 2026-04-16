#include "Editor/EditorLayer.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <limits>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <glm/geometric.hpp>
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
#ifdef COLOSSUS_HAS_IMGUIZMO
        ImGuizmo::OPERATION ToImGuizmoOperation(Editor::ViewportTool tool)
        {
            switch (tool)
            {
            case Editor::ViewportTool::Translate:
                return ImGuizmo::TRANSLATE;
            case Editor::ViewportTool::Rotate:
                return ImGuizmo::ROTATE;
            case Editor::ViewportTool::Scale:
                return ImGuizmo::SCALE;
            case Editor::ViewportTool::Select:
            default:
                return ImGuizmo::TRANSLATE;
            }
        }
#endif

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

        bool IntersectRayAabb(const glm::vec3& origin, const glm::vec3& direction, const glm::vec3& boundsMin, const glm::vec3& boundsMax, float& distance)
        {
            constexpr float epsilon = 1e-6f;
            float nearDistance = std::numeric_limits<float>::lowest();
            float farDistance = std::numeric_limits<float>::max();

            for (int axis = 0; axis < 3; ++axis)
            {
                const float rayOrigin = origin[axis];
                const float rayDirection = direction[axis];

                if (std::abs(rayDirection) <= epsilon)
                {
                    if (rayOrigin < boundsMin[axis] || rayOrigin > boundsMax[axis])
                    {
                        return false;
                    }

                    continue;
                }

                float axisNear = (boundsMin[axis] - rayOrigin) / rayDirection;
                float axisFar = (boundsMax[axis] - rayOrigin) / rayDirection;
                if (axisNear > axisFar)
                {
                    std::swap(axisNear, axisFar);
                }

                nearDistance = glm::max(nearDistance, axisNear);
                farDistance = glm::min(farDistance, axisFar);
                if (nearDistance > farDistance)
                {
                    return false;
                }
            }

            distance = nearDistance >= 0.0f ? nearDistance : farDistance;
            return distance >= 0.0f;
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

        m_EditorCamera.OnUpdate(timestep, m_ViewportPanel.IsContentHovered() && !m_IsUsingGizmo && m_SceneState == SceneState::Edit);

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
        const bool allowEditing = m_SceneState == SceneState::Edit;

        DrawDockspace();
        DrawMenuBar();
        DrawToolbar();

        const auto hierarchyResult = m_SceneHierarchyPanel.OnImGuiRender(m_SelectionContext, allowEditing);
        if (hierarchyResult.SceneModified)
        {
            MarkSceneDirty();
        }

        if (m_InspectorPanel.OnImGuiRender(m_SelectionContext, m_AssetManager, m_SelectedAsset, allowEditing))
        {
            MarkSceneDirty();
        }
        const auto contentBrowserResult = m_ContentBrowserPanel.OnImGuiRender(m_AssetManager, m_SelectedAsset);
        if (!contentBrowserResult.SceneToOpen.empty())
        {
            RequestOpenScene(contentBrowserResult.SceneToOpen);
        }
        const auto viewportResult = m_ViewportPanel.OnImGuiRender(m_Framebuffer.GetColorAttachmentRendererId(), m_ActiveViewportTool, allowEditing);
        if (viewportResult.DroppedAsset.Value() != 0)
        {
            CreateEntityFromAsset(viewportResult.DroppedAsset);
        }
        if (viewportResult.ToolChanged)
        {
            m_ActiveViewportTool = viewportResult.RequestedTool;
        }
        DrawConsole();
        DrawGizmos();
        ProcessPendingViewportPick();
        DrawUnsavedChangesPopup();

        if (m_ShowDemoWindow)
        {
            ImGui::ShowDemoWindow(&m_ShowDemoWindow);
        }

        ImGui::End();
    }

    void EditorLayer::OnEvent(Event& event)
    {
        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<MouseButtonPressedEvent>([this](MouseButtonPressedEvent& e) { return OnMouseButtonPressed(e); });
        dispatcher.Dispatch<MouseScrolledEvent>([this](MouseScrolledEvent& e) { return OnMouseScrolled(e); });
        dispatcher.Dispatch<KeyPressedEvent>([this](KeyPressedEvent& e) { return OnKeyPressed(e); });
    }

    bool EditorLayer::OnKeyPressed(KeyPressedEvent& event)
    {
        if (event.GetRepeatCount() > 0)
        {
            return false;
        }

        const bool control = Input::IsKeyPressed(GLFW_KEY_LEFT_CONTROL) || Input::IsKeyPressed(GLFW_KEY_RIGHT_CONTROL);
        const bool shift = Input::IsKeyPressed(GLFW_KEY_LEFT_SHIFT) || Input::IsKeyPressed(GLFW_KEY_RIGHT_SHIFT);
        const bool alt = Input::IsKeyPressed(GLFW_KEY_LEFT_ALT) || Input::IsKeyPressed(GLFW_KEY_RIGHT_ALT);
        const bool canSwitchViewportTools =
            m_SceneState == SceneState::Edit &&
            !control &&
            !shift &&
            !alt &&
            !ImGui::GetIO().WantTextInput &&
            (m_ViewportPanel.IsHovered() || m_ViewportPanel.IsFocused()) &&
            !m_IsUsingGizmo &&
            !Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT);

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
                RequestNewScene();
                return true;
            }
            break;
        case GLFW_KEY_O:
            if (control)
            {
                RequestOpenScene(m_ScenePathBuffer);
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
        case GLFW_KEY_D:
            if (control && m_SceneState == SceneState::Edit)
            {
                return DuplicateSelectedEntity();
            }
            break;
        case GLFW_KEY_DELETE:
            if (m_SceneState == SceneState::Edit)
            {
                return DeleteSelectedEntity();
            }
            break;
        case GLFW_KEY_F:
            FocusSelectedEntity();
            return true;
        case GLFW_KEY_Q:
            if (canSwitchViewportTools)
            {
                m_ActiveViewportTool = Editor::ViewportTool::Select;
                return true;
            }
            break;
        case GLFW_KEY_W:
            if (canSwitchViewportTools)
            {
                m_ActiveViewportTool = Editor::ViewportTool::Translate;
                return true;
            }
            break;
        case GLFW_KEY_E:
            if (canSwitchViewportTools)
            {
                m_ActiveViewportTool = Editor::ViewportTool::Rotate;
                return true;
            }
            break;
        case GLFW_KEY_R:
            if (canSwitchViewportTools)
            {
                m_ActiveViewportTool = Editor::ViewportTool::Scale;
                return true;
            }
            break;
        default:
            break;
        }

        return false;
    }

    bool EditorLayer::OnMouseScrolled(MouseScrolledEvent& event)
    {
        if (m_SceneState != SceneState::Edit || m_IsUsingGizmo || !IsMouseOverViewport())
        {
            return false;
        }

        m_EditorCamera.OnEvent(event);
        return event.Handled;
    }

    bool EditorLayer::OnMouseButtonPressed(MouseButtonPressedEvent& event)
    {
        if (event.GetMouseButton() != GLFW_MOUSE_BUTTON_LEFT)
        {
            return false;
        }

        if (m_SceneState != SceneState::Edit ||
            !m_ViewportPanel.IsContentHovered() ||
            !IsMouseOverViewport() ||
            m_IsUsingGizmo ||
            Input::IsKeyPressed(GLFW_KEY_LEFT_ALT) ||
            Input::IsKeyPressed(GLFW_KEY_RIGHT_ALT) ||
            Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
        {
            return false;
        }

        m_HasPendingViewportPick = true;
        m_PendingViewportPickMousePosition = Input::GetMousePosition();
        return true;
    }

    bool EditorLayer::IsMouseOverViewport() const
    {
        const glm::vec2 viewportSize = m_ViewportPanel.GetSize();
        if (viewportSize.x <= 0.0f || viewportSize.y <= 0.0f)
        {
            return false;
        }

        const auto& bounds = m_ViewportPanel.GetBounds();
        const glm::vec2 mousePosition = Input::GetMousePosition();
        return mousePosition.x >= bounds[0].x && mousePosition.x <= bounds[1].x &&
            mousePosition.y >= bounds[0].y && mousePosition.y <= bounds[1].y;
    }

    bool EditorLayer::PickViewportSelection(const glm::vec2& mousePosition)
    {
        Ref<Scene> scene = GetActiveScene();
        if (scene == nullptr)
        {
            return false;
        }

        const auto& bounds = m_ViewportPanel.GetBounds();
        const float viewportWidth = bounds[1].x - bounds[0].x;
        const float viewportHeight = bounds[1].y - bounds[0].y;
        if (viewportWidth <= 0.0f || viewportHeight <= 0.0f)
        {
            return false;
        }

        const float normalizedX = ((mousePosition.x - bounds[0].x) / viewportWidth) * 2.0f - 1.0f;
        const float normalizedY = 1.0f - ((mousePosition.y - bounds[0].y) / viewportHeight) * 2.0f;

        const glm::mat4 inverseViewProjection = glm::inverse(m_EditorCamera.GetProjection() * m_EditorCamera.GetViewMatrix());
        glm::vec4 nearPoint = inverseViewProjection * glm::vec4(normalizedX, normalizedY, -1.0f, 1.0f);
        glm::vec4 farPoint = inverseViewProjection * glm::vec4(normalizedX, normalizedY, 1.0f, 1.0f);
        if (std::abs(nearPoint.w) <= 0.0001f || std::abs(farPoint.w) <= 0.0001f)
        {
            return false;
        }

        nearPoint /= nearPoint.w;
        farPoint /= farPoint.w;

        const glm::vec3 rayOrigin = glm::vec3(nearPoint);
        const glm::vec3 rayDirection = glm::normalize(glm::vec3(farPoint - nearPoint));

        Entity hitEntity;
        float closestHitDistance = std::numeric_limits<float>::max();

        for (const UUID id : scene->GetEntityOrder())
        {
            const SceneEntityData* data = scene->TryGetEntityData(id);
            if (data == nullptr || !data->MeshRenderer.has_value())
            {
                continue;
            }

            glm::vec3 boundsMin(-0.5f);
            glm::vec3 boundsMax(0.5f);
            if (Ref<Mesh> mesh = m_AssetManager.GetMesh(data->MeshRenderer->MeshAsset))
            {
                boundsMin = mesh->GetBoundsMin();
                boundsMax = mesh->GetBoundsMax();
            }
            else if (data->MeshRenderer->Primitive == PrimitiveMesh::Plane)
            {
                boundsMin = { -0.5f, -0.01f, -0.5f };
                boundsMax = { 0.5f, 0.01f, 0.5f };
            }

            const glm::mat4 model = data->Transform.GetTransform();
            const glm::mat4 inverseModel = glm::inverse(model);

            const glm::vec3 localOrigin = glm::vec3(inverseModel * glm::vec4(rayOrigin, 1.0f));
            const glm::vec3 localDirection = glm::normalize(glm::vec3(inverseModel * glm::vec4(rayDirection, 0.0f)));

            float localHitDistance = 0.0f;
            if (!IntersectRayAabb(localOrigin, localDirection, boundsMin, boundsMax, localHitDistance))
            {
                continue;
            }

            const glm::vec3 localHitPoint = localOrigin + localDirection * localHitDistance;
            const glm::vec3 worldHitPoint = glm::vec3(model * glm::vec4(localHitPoint, 1.0f));
            const float worldHitDistance = glm::length(worldHitPoint - rayOrigin);
            if (worldHitDistance < closestHitDistance)
            {
                closestHitDistance = worldHitDistance;
                hitEntity = scene->GetEntity(id);
            }
        }

        if (hitEntity == m_SelectionContext)
        {
            return static_cast<bool>(hitEntity);
        }

        m_SelectionContext = hitEntity;
        return static_cast<bool>(hitEntity);
    }

    void EditorLayer::ProcessPendingViewportPick()
    {
        if (!m_HasPendingViewportPick)
        {
            return;
        }

        m_HasPendingViewportPick = false;

        if (m_SceneState != SceneState::Edit || m_IsUsingGizmo || m_IsHoveringGizmo)
        {
            return;
        }

        PickViewportSelection(m_PendingViewportPickMousePosition);
    }

    void EditorLayer::RequestNewScene()
    {
        if (m_SceneState == SceneState::Play)
        {
            OnSceneStop();
        }

        QueuePendingSceneAction(PendingSceneAction::New);
    }

    void EditorLayer::RequestOpenScene(const std::filesystem::path& path)
    {
        if (m_SceneState == SceneState::Play)
        {
            OnSceneStop();
        }

        QueuePendingSceneAction(PendingSceneAction::Open, path);
    }

    void EditorLayer::NewScene()
    {
        CreateDefaultScene();
        m_SelectionContext = {};
        m_SceneHierarchyPanel.SetContext(m_EditorScene);
        m_SceneDirty = false;
        COLOSSUS_INFO("Created new scene.");
    }

    bool EditorLayer::OpenScene(const std::filesystem::path& path)
    {
        if (path.empty())
        {
            COLOSSUS_WARN("Open Scene skipped because no path was provided.");
            return false;
        }

        Ref<Scene> newScene = CreateRef<Scene>();
        SceneSerializer serializer(newScene);
        if (serializer.Deserialize(path))
        {
            m_EditorScene = newScene;
            m_SelectionContext = {};
            m_SceneHierarchyPanel.SetContext(m_EditorScene);
            std::snprintf(m_ScenePathBuffer, sizeof(m_ScenePathBuffer), "%s", path.string().c_str());
            m_SceneDirty = false;
            COLOSSUS_INFO("Loaded scene: " + path.string());
            return true;
        }

        return false;
    }

    bool EditorLayer::SaveScene(const std::filesystem::path& path)
    {
        if (path.empty())
        {
            COLOSSUS_WARN("Save Scene skipped because no path was provided.");
            return false;
        }

        if (path.has_parent_path())
        {
            std::filesystem::create_directories(path.parent_path());
        }

        SceneSerializer serializer(m_EditorScene);
        if (serializer.Serialize(path))
        {
            std::snprintf(m_ScenePathBuffer, sizeof(m_ScenePathBuffer), "%s", path.string().c_str());
            m_SceneDirty = false;
            COLOSSUS_INFO("Saved scene: " + path.string());
            return true;
        }

        return false;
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
        importedMesh.NativeScript()->ClassName = "HoverSpin";

        Entity listener = m_EditorScene->CreateEntity("Audio Listener");
        listener.AudioListener() = AudioListenerComponent {};

        Entity source = m_EditorScene->CreateEntity("Ambient Source");
        source.AudioSource() = AudioSourceComponent {};
        source.AudioSource()->PlayOnStart = true;
        source.AudioSource()->ClipPath = "Audio/placeholder.wav";
        source.Transform().Translation = { -2.0f, 0.5f, 0.0f };

        m_SceneDirty = false;
    }

    Entity EditorLayer::CreateEntity(const std::string& name)
    {
        if (m_SceneState != SceneState::Edit || m_EditorScene == nullptr)
        {
            return {};
        }

        m_SelectionContext = m_EditorScene->CreateEntity(name);
        MarkSceneDirty();
        return m_SelectionContext;
    }

    Entity EditorLayer::CreatePrimitiveEntity(PrimitiveMesh primitive, const std::string& name)
    {
        Entity entity = CreateEntity(name);
        if (entity)
        {
            entity.MeshRenderer() = MeshRendererComponent {};
            entity.MeshRenderer()->Primitive = primitive;
        }
        return entity;
    }

    Entity EditorLayer::CreateCubeEntity(const std::string& name)
    {
        return CreatePrimitiveEntity(PrimitiveMesh::Cube, name);
    }

    Entity EditorLayer::CreatePlaneEntity(const std::string& name)
    {
        return CreatePrimitiveEntity(PrimitiveMesh::Plane, name);
    }

    Entity EditorLayer::CreateSphereEntity(const std::string& name)
    {
        return CreatePrimitiveEntity(PrimitiveMesh::Sphere, name);
    }

    Entity EditorLayer::CreateCameraEntity(const std::string& name)
    {
        Entity entity = CreateEntity(name);
        if (entity)
        {
            entity.Camera() = CameraComponent {};
        }
        return entity;
    }

    Entity EditorLayer::CreatePointLightEntity(const std::string& name)
    {
        Entity entity = CreateEntity(name);
        if (entity)
        {
            entity.Light() = LightComponent {};
            entity.Light()->Type = LightType::Point;
            entity.Light()->Intensity = 3.0f;
            entity.Light()->Range = 8.0f;
            entity.Transform().Translation = { 0.0f, 2.0f, 0.0f };
        }
        return entity;
    }

    bool EditorLayer::CreateEntityFromAsset(UUID assetHandle)
    {
        if (m_SceneState != SceneState::Edit || assetHandle.Value() == 0)
        {
            return false;
        }

        const AssetMetadata* metadata = m_AssetManager.GetMetadata(assetHandle);
        if (metadata == nullptr || metadata->Type != AssetType::Mesh)
        {
            return false;
        }

        Entity entity = CreateEntity(metadata->FilePath.stem().string());
        if (!entity)
        {
            return false;
        }

        entity.MeshRenderer() = MeshRendererComponent {};
        entity.MeshRenderer()->MeshAsset = assetHandle;
        entity.Transform().Translation = m_EditorCamera.GetPosition() + m_EditorCamera.GetForwardDirection() * 4.0f;
        if (entity.Transform().Translation.y < 0.5f)
        {
            entity.Transform().Translation.y = 0.5f;
        }
        m_SelectionContext = entity;
        return true;
    }

    Entity EditorLayer::CreateDirectionalLightEntity(const std::string& name)
    {
        Entity entity = CreateEntity(name);
        if (entity)
        {
            entity.Light() = LightComponent {};
        }
        return entity;
    }

    bool EditorLayer::DuplicateSelectedEntity()
    {
        if (m_SceneState != SceneState::Edit || !m_SelectionContext || m_EditorScene == nullptr)
        {
            return false;
        }

        m_SelectionContext = m_EditorScene->DuplicateEntity(m_SelectionContext);
        MarkSceneDirty();
        return true;
    }

    bool EditorLayer::DeleteSelectedEntity()
    {
        if (m_SceneState != SceneState::Edit || !m_SelectionContext || m_EditorScene == nullptr)
        {
            return false;
        }

        m_EditorScene->DestroyEntity(m_SelectionContext);
        m_SelectionContext = {};
        MarkSceneDirty();
        return true;
    }

    void EditorLayer::FocusSelectedEntity()
    {
        if (!m_SelectionContext)
        {
            return;
        }

        const glm::vec3& position = m_SelectionContext.Transform().Translation;
        const glm::vec3& scale = m_SelectionContext.Transform().Scale;
        const float distance = glm::max(glm::max(scale.x, scale.y), glm::max(scale.z, 1.0f)) * 4.0f;
        m_EditorCamera.Focus(position, distance);
    }

    void EditorLayer::MarkSceneDirty()
    {
        if (m_SceneState == SceneState::Edit)
        {
            m_SceneDirty = true;
        }
    }

    void EditorLayer::QueuePendingSceneAction(PendingSceneAction action, std::filesystem::path path)
    {
        m_PendingSceneAction = action;
        m_PendingScenePath = std::move(path);

        if (m_SceneDirty && m_SceneState == SceneState::Edit)
        {
            m_OpenUnsavedChangesPopup = true;
            return;
        }

        ExecutePendingSceneAction();
    }

    void EditorLayer::ExecutePendingSceneAction()
    {
        switch (m_PendingSceneAction)
        {
        case PendingSceneAction::New:
            NewScene();
            break;
        case PendingSceneAction::Open:
            OpenScene(m_PendingScenePath);
            break;
        case PendingSceneAction::None:
        default:
            break;
        }

        m_PendingSceneAction = PendingSceneAction::None;
        m_PendingScenePath.clear();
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
                    RequestNewScene();
                }
                if (ImGui::MenuItem("Open Scene", "Ctrl+O"))
                {
                    RequestOpenScene(m_ScenePathBuffer);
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
                const bool allowEditing = m_SceneState == SceneState::Edit;
                if (ImGui::MenuItem("Create Cube", nullptr, false, allowEditing))
                {
                    CreateCubeEntity();
                }
                if (ImGui::MenuItem("Create Plane", nullptr, false, allowEditing))
                {
                    CreatePlaneEntity();
                }
                if (ImGui::MenuItem("Create Sphere", nullptr, false, allowEditing))
                {
                    CreateSphereEntity();
                }
                if (ImGui::MenuItem("Create Camera", nullptr, false, allowEditing))
                {
                    CreateCameraEntity();
                }
                if (ImGui::MenuItem("Create Directional Light", nullptr, false, allowEditing))
                {
                    CreateDirectionalLightEntity();
                }
                if (ImGui::MenuItem("Create Point Light", nullptr, false, allowEditing))
                {
                    CreatePointLightEntity();
                }
                if (ImGui::MenuItem("Duplicate Selected", "Ctrl+D", false, allowEditing && static_cast<bool>(m_SelectionContext)))
                {
                    DuplicateSelectedEntity();
                }
                if (ImGui::MenuItem("Delete Selected", "Delete", false, allowEditing && static_cast<bool>(m_SelectionContext)))
                {
                    DeleteSelectedEntity();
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
            RequestNewScene();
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
        ImGui::TextUnformatted(m_SceneState == SceneState::Edit ? (m_SceneDirty ? "Edit*" : "Edit") : "Play");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputText("##ScenePath", m_ScenePathBuffer, sizeof(m_ScenePathBuffer));
        ImGui::End();
    }

    void EditorLayer::DrawConsole()
    {
        ImGui::Begin("Console");
        if (ImGui::Button("Clear"))
        {
            Log::Clear();
            m_LastVisibleConsoleEntryCount = 0;
        }
        ImGui::SameLine();

        int filterLevel = static_cast<int>(m_ConsoleFilterLevel);
        if (ImGui::Combo("Level", &filterLevel, "Trace\0Info\0Warning\0Error\0"))
        {
            m_ConsoleFilterLevel = static_cast<LogLevel>(filterLevel);
        }
        ImGui::SameLine();
        ImGui::Checkbox("Auto-scroll", &m_ConsoleAutoScroll);

        ImGui::Separator();
        ImGui::BeginChild("ConsoleOutput", ImVec2(0.0f, 0.0f), false, ImGuiWindowFlags_HorizontalScrollbar);

        const auto entries = Log::GetEntries();
        std::size_t visibleEntryCount = 0;
        for (const auto& entry : entries)
        {
            if (static_cast<int>(entry.Level) < static_cast<int>(m_ConsoleFilterLevel))
            {
                continue;
            }

            ++visibleEntryCount;
            ImGui::TextUnformatted(entry.Message.c_str());
        }

        if (m_ConsoleAutoScroll && visibleEntryCount > m_LastVisibleConsoleEntryCount)
        {
            ImGui::SetScrollHereY(1.0f);
        }

        m_LastVisibleConsoleEntryCount = visibleEntryCount;
        ImGui::EndChild();
        ImGui::End();
    }

    void EditorLayer::DrawGizmos()
    {
#ifdef COLOSSUS_HAS_IMGUIZMO
        m_IsUsingGizmo = false;
        m_IsHoveringGizmo = false;

        if (!m_SelectionContext || m_ActiveViewportTool == Editor::ViewportTool::Select || m_SceneState != SceneState::Edit)
        {
            return;
        }

        ImDrawList* drawList = m_ViewportPanel.GetDrawList();
        if (drawList == nullptr)
        {
            return;
        }

        const auto& bounds = m_ViewportPanel.GetBounds();
        const float viewportWidth = bounds[1].x - bounds[0].x;
        const float viewportHeight = bounds[1].y - bounds[0].y;
        if (viewportWidth <= 0.0f || viewportHeight <= 0.0f)
        {
            return;
        }

        ImGuizmo::SetOrthographic(false);
        ImGuizmo::SetDrawlist(drawList);

        drawList->PushClipRect(ImVec2(bounds[0].x, bounds[0].y), ImVec2(bounds[1].x, bounds[1].y), true);
        ImGuizmo::SetRect(bounds[0].x, bounds[0].y, viewportWidth, viewportHeight);

        glm::mat4 transform = m_SelectionContext.Transform().GetTransform();
        glm::mat4 view = m_EditorCamera.GetViewMatrix();
        glm::mat4 projection = m_EditorCamera.GetProjection();

        if (ImGuizmo::Manipulate(glm::value_ptr(view), glm::value_ptr(projection), ToImGuizmoOperation(m_ActiveViewportTool), ImGuizmo::LOCAL, glm::value_ptr(transform)))
        {
            glm::vec3 translation;
            glm::vec3 rotation;
            glm::vec3 scale;
            if (DecomposeTransform(transform, translation, rotation, scale))
            {
                m_SelectionContext.Transform().Translation = translation;
                m_SelectionContext.Transform().Rotation = rotation;
                m_SelectionContext.Transform().Scale = scale;
                MarkSceneDirty();
            }
        }

        m_IsHoveringGizmo = ImGuizmo::IsOver();
        m_IsUsingGizmo = ImGuizmo::IsUsing();
        drawList->PopClipRect();
#endif
    }

    void EditorLayer::DrawUnsavedChangesPopup()
    {
        if (m_OpenUnsavedChangesPopup)
        {
            ImGui::OpenPopup("Unsaved Changes");
            m_OpenUnsavedChangesPopup = false;
        }

        if (ImGui::BeginPopupModal("Unsaved Changes", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::TextUnformatted("The current scene has unsaved changes.");
            ImGui::TextUnformatted("Save before continuing?");
            ImGui::Separator();

            if (ImGui::Button("Save and Continue", ImVec2(140.0f, 0.0f)))
            {
                if (SaveScene(m_ScenePathBuffer))
                {
                    ExecutePendingSceneAction();
                    ImGui::CloseCurrentPopup();
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Discard Changes", ImVec2(140.0f, 0.0f)))
            {
                m_SceneDirty = false;
                ExecutePendingSceneAction();
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(100.0f, 0.0f)))
            {
                m_PendingSceneAction = PendingSceneAction::None;
                m_PendingScenePath.clear();
                ImGui::CloseCurrentPopup();
            }

            ImGui::EndPopup();
        }
    }
}
