#pragma once

#include <array>
#include <filesystem>

#include "Editor/Panels/InspectorPanel.h"
#include "Editor/Panels/SceneHierarchyPanel.h"
#include "Editor/Panels/ViewportPanel.h"
#include "Engine/Core/Layer.h"
#include "Engine/Renderer/EditorCamera.h"
#include "Engine/Renderer/Framebuffer.h"
#include "Engine/Renderer/SceneRenderer.h"
#include "Engine/Scene/Scene.h"

namespace Colossus
{
    class EditorLayer final : public Layer
    {
    public:
        EditorLayer();

        void OnAttach() override;
        void OnUpdate(Timestep timestep) override;
        void OnImGuiRender() override;
        void OnEvent(Event& event) override;

    private:
        bool OnKeyPressed(KeyPressedEvent& event);

        void NewScene();
        void OpenScene(const std::filesystem::path& path);
        void SaveScene(const std::filesystem::path& path);
        void CreateDefaultScene();
        void DrawDockspace();
        void DrawMenuBar();
        void DrawToolbar();
        void DrawConsole();
        void DrawGizmos();

        Ref<Scene> m_EditorScene;
        Entity m_SelectionContext;
        Editor::SceneHierarchyPanel m_SceneHierarchyPanel;
        Editor::InspectorPanel m_InspectorPanel;
        Editor::ViewportPanel m_ViewportPanel;
        Framebuffer m_Framebuffer;
        SceneRenderer m_SceneRenderer;
        EditorCamera m_EditorCamera;

        char m_ScenePathBuffer[260] = "Sandbox/Assets/Scenes/Default.colscene";
        int m_GizmoOperation = 7;
        bool m_ShowDemoWindow = false;
    };
}
