#pragma once

#include <array>
#include <filesystem>
#include <cstddef>

#include <glm/vec2.hpp>

#include "Editor/Panels/ContentBrowserPanel.h"
#include "Editor/Panels/InspectorPanel.h"
#include "Editor/Panels/SceneHierarchyPanel.h"
#include "Editor/Panels/ViewportPanel.h"
#include "Engine/Assets/AssetManager.h"
#include "Engine/Core/Layer.h"
#include "Engine/Core/Log.h"
#include "Engine/Renderer/EditorCamera.h"
#include "Engine/Renderer/Framebuffer.h"
#include "Engine/Renderer/SceneRenderer.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    // Main editor layer: orchestrates scene editing, rendering, and all docked panels.
    class EditorLayer final : public Layer
    {
    public:
        EditorLayer();

        void OnAttach() override;
        void OnUpdate(Timestep timestep) override;
        void OnImGuiRender() override;
        void OnEvent(Event& event) override;

    private:
        enum class PendingSceneAction
        {
            None = 0,
            New,
            Open
        };

        // Controls whether the editor is authoring data or simulating runtime behavior.
        enum class SceneState
        {
            Edit = 0,
            Play
        };

        bool OnKeyPressed(KeyPressedEvent& event);
        bool OnMouseButtonPressed(MouseButtonPressedEvent& event);
        bool OnMouseScrolled(MouseScrolledEvent& event);
        bool IsMouseOverViewport() const;
        bool PickViewportSelection(const glm::vec2& mousePosition);
        void ProcessPendingViewportPick();

        void RequestNewScene();
        void RequestOpenScene(const std::filesystem::path& path);
        void NewScene();
        bool OpenScene(const std::filesystem::path& path);
        bool SaveScene(const std::filesystem::path& path);
        void OnScenePlay();
        void OnSceneStop();
        void CreateDefaultScene();
        Entity CreateEntity(const std::string& name);
        Entity CreatePrimitiveEntity(PrimitiveMesh primitive, const std::string& name);
        Entity CreateCubeEntity(const std::string& name = "Cube");
        Entity CreatePlaneEntity(const std::string& name = "Plane");
        Entity CreateSphereEntity(const std::string& name = "Sphere");
        Entity CreateCameraEntity(const std::string& name = "Camera");
        Entity CreateDirectionalLightEntity(const std::string& name = "Directional Light");
        Entity CreatePointLightEntity(const std::string& name = "Point Light");
        bool CreateEntityFromAsset(UUID assetHandle);
        bool DuplicateSelectedEntity();
        bool DeleteSelectedEntity();
        void FocusSelectedEntity();
        void MarkSceneDirty();
        void QueuePendingSceneAction(PendingSceneAction action, std::filesystem::path path = {});
        void ExecutePendingSceneAction();
        Ref<Scene> GetActiveScene() const;
        void DrawDockspace();
        void DrawMenuBar();
        void DrawToolbar();
        void DrawConsole();
        void DrawGizmos();
        void DrawUnsavedChangesPopup();

        AssetManager m_AssetManager;
        Ref<Scene> m_EditorScene;
        Ref<Scene> m_RuntimeScene;
        Entity m_SelectionContext;
        Editor::SceneHierarchyPanel m_SceneHierarchyPanel;
        Editor::InspectorPanel m_InspectorPanel;
        Editor::ContentBrowserPanel m_ContentBrowserPanel;
        Editor::ViewportPanel m_ViewportPanel;
        Framebuffer m_Framebuffer;
        SceneRenderer m_SceneRenderer;
        EditorCamera m_EditorCamera;

        char m_ScenePathBuffer[260] = "Sandbox/Assets/Scenes/Default.colscene";
        Editor::ViewportTool m_ActiveViewportTool = Editor::ViewportTool::Select;
        bool m_ShowDemoWindow = false;
        UUID m_SelectedAsset;
        SceneState m_SceneState = SceneState::Edit;
        PendingSceneAction m_PendingSceneAction = PendingSceneAction::None;
        std::filesystem::path m_PendingScenePath;
        bool m_SceneDirty = false;
        bool m_OpenUnsavedChangesPopup = false;
        LogLevel m_ConsoleFilterLevel = LogLevel::Trace;
        bool m_ConsoleAutoScroll = true;
        std::size_t m_LastVisibleConsoleEntryCount = 0;
        bool m_IsUsingGizmo = false;
        bool m_IsHoveringGizmo = false;
        bool m_HasPendingViewportPick = false;
        glm::vec2 m_PendingViewportPickMousePosition = glm::vec2(0.0f);
    };
}
