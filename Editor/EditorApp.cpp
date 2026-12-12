#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "Editor/EditorLayer.h"
#include "Engine/Core/Application.h"
#include "Engine/Scripting/ScriptingSystem.h"
#include "Sandbox/Scripts/SandboxScripts.h"

namespace Colossus
{
    // Application entry type that boots the editor layer stack.
    class EditorApplication final : public Application
    {
    public:
        EditorApplication()
            : Application({ .Name = "Colossus Engine Editor", .Width = 1600, .Height = 900 })
        {
            IMGUI_CHECKVERSION();
            ImGui::CreateContext();

            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

            ImGui::StyleColorsDark();
            auto& colors = ImGui::GetStyle().Colors;
            colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.11f, 1.0f);
            colors[ImGuiCol_Header] = ImVec4(0.18f, 0.22f, 0.27f, 1.0f);
            colors[ImGuiCol_HeaderHovered] = ImVec4(0.24f, 0.29f, 0.36f, 1.0f);
            colors[ImGuiCol_Button] = ImVec4(0.17f, 0.21f, 0.26f, 1.0f);
            colors[ImGuiCol_ButtonHovered] = ImVec4(0.24f, 0.29f, 0.36f, 1.0f);
            colors[ImGuiCol_FrameBg] = ImVec4(0.11f, 0.13f, 0.16f, 1.0f);
            colors[ImGuiCol_Tab] = ImVec4(0.12f, 0.14f, 0.18f, 1.0f);
            colors[ImGuiCol_TabSelected] = ImVec4(0.17f, 0.21f, 0.26f, 1.0f);

            ImGui_ImplGlfw_InitForOpenGL(GetWindow().GetNativeWindow(), true);
            ImGui_ImplOpenGL3_Init("#version 450");

            if (auto* scripting = GetModuleRegistry().Get<ScriptingSystem>())
            {
                RegisterSandboxScripts(*scripting);
            }

            PushLayer(CreateRef<EditorLayer>());
        }

        ~EditorApplication() override
        {
            ImGui_ImplOpenGL3_Shutdown();
            ImGui_ImplGlfw_Shutdown();
            ImGui::DestroyContext();
        }

    protected:
        bool BeginGuiFrame() override
        {
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();
            return true;
        }

        void EndGuiFrame() override
        {
            ImGuiIO& io = ImGui::GetIO();
            io.DisplaySize = ImVec2(static_cast<float>(GetWindow().GetWidth()), static_cast<float>(GetWindow().GetHeight()));

            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        }
    };
}

int main()
{
    Colossus::EditorApplication application;
    application.Run();
    return 0;
}
