#include "Core/ImGuiLayer.h"

#include "Core/Application.h"
#include "Platform/Window.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

namespace Colossus
{
    ImGuiLayer::ImGuiLayer()
        : Layer("ImGuiLayer")
    {
    }

    void ImGuiLayer::OnAttach()
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

        ImGui::StyleColorsDark();
        SetDarkThemeColors();

        GLFWwindow* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 450");
    }

    void ImGuiLayer::OnDetach()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    void ImGuiLayer::OnEvent(Event& event)
    {
        if (!m_BlockEvents)
        {
            return;
        }

        ImGuiIO& io = ImGui::GetIO();
        event.Handled |= event.IsInCategory(EventCategoryMouse) && io.WantCaptureMouse;
        event.Handled |= event.IsInCategory(EventCategoryKeyboard) && io.WantCaptureKeyboard;
    }

    void ImGuiLayer::Begin()
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void ImGuiLayer::End()
    {
        ImGuiIO& io = ImGui::GetIO();
        const auto& window = Application::Get().GetWindow();
        io.DisplaySize = ImVec2(static_cast<float>(window.GetWidth()), static_cast<float>(window.GetHeight()));

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            GLFWwindow* backupContext = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backupContext);
        }
    }

    void ImGuiLayer::SetDarkThemeColors()
    {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 6.0f;
        style.FrameRounding = 4.0f;
        style.PopupRounding = 4.0f;
        style.TabRounding = 4.0f;

        ImVec4* colors = style.Colors;
        colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.11f, 1.0f);
        colors[ImGuiCol_Header] = ImVec4(0.17f, 0.18f, 0.22f, 1.0f);
        colors[ImGuiCol_HeaderHovered] = ImVec4(0.28f, 0.30f, 0.35f, 1.0f);
        colors[ImGuiCol_HeaderActive] = ImVec4(0.36f, 0.39f, 0.46f, 1.0f);
        colors[ImGuiCol_Button] = ImVec4(0.19f, 0.20f, 0.25f, 1.0f);
        colors[ImGuiCol_ButtonHovered] = ImVec4(0.31f, 0.34f, 0.41f, 1.0f);
        colors[ImGuiCol_ButtonActive] = ImVec4(0.38f, 0.42f, 0.50f, 1.0f);
        colors[ImGuiCol_FrameBg] = ImVec4(0.13f, 0.14f, 0.18f, 1.0f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.20f, 0.25f, 1.0f);
        colors[ImGuiCol_FrameBgActive] = ImVec4(0.23f, 0.25f, 0.31f, 1.0f);
        colors[ImGuiCol_Tab] = ImVec4(0.12f, 0.13f, 0.17f, 1.0f);
        colors[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.27f, 0.33f, 1.0f);
        colors[ImGuiCol_TabActive] = ImVec4(0.18f, 0.19f, 0.24f, 1.0f);
        colors[ImGuiCol_TitleBg] = ImVec4(0.09f, 0.10f, 0.12f, 1.0f);
        colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.13f, 0.17f, 1.0f);
    }
}
