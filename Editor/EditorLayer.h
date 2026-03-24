#pragma once

#include "Core/Layer.h"
#include "Core/Timestep.h"
#include "Editor/Panels/ConsolePanel.h"
#include "Editor/Panels/ContentBrowserPanel.h"
#include "Editor/Panels/SceneHierarchyPanel.h"
#include "Renderer/EditorCamera.h"

#include <filesystem>

namespace Colossus
{
    class Framebuffer;
    class Scene;

    class EditorLayer : public Layer
    {
    public:
        EditorLayer();
        ~EditorLayer() override = default;

        void OnAttach() override;
        void OnUpdate(Timestep timestep) override;
        void OnImGuiRender() override;
        void OnEvent(Event& event) override;

    private:
        bool OnKeyPressed(KeyPressedEvent& event);
        void NewScene();
        void OpenScene();
        void OpenScene(const std::filesystem::path& path);
        void SaveSceneAs();
        void CreateDefaultScene();
        void DrawDockspace();
        void DrawToolbar();
        void DrawViewport();
        void DrawGizmos();

    private:
        Ref<Framebuffer> m_Framebuffer;
        Ref<Scene> m_ActiveScene;
        EditorCamera m_EditorCamera;
        SceneHierarchyPanel m_SceneHierarchyPanel;
        ContentBrowserPanel m_ContentBrowserPanel;
        ConsolePanel m_ConsolePanel;
        std::filesystem::path m_EditorScenePath;
        glm::vec2 m_ViewportSize {0.0f, 0.0f};
        bool m_ViewportFocused = false;
        bool m_ViewportHovered = false;
        int m_GizmoType = -1;
    };
}
