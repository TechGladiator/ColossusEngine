#pragma once

#include "Core/Base.h"
#include "Core/Event.h"
#include "Core/LayerStack.h"
#include "Core/Timestep.h"

#include <filesystem>
#include <string>

namespace Colossus
{
    class ImGuiLayer;
    class Window;
    class WindowCloseEvent;
    class WindowResizeEvent;

    struct ApplicationSpecification
    {
        std::string Name = "Colossus Application";
        std::filesystem::path WorkingDirectory;
        uint32_t Width = 1600;
        uint32_t Height = 900;
        bool VSync = true;
        bool EnableImGui = true;
    };

    class Application
    {
    public:
        explicit Application(const ApplicationSpecification& specification);
        virtual ~Application();

        void Run();
        void Close();
        void OnEvent(Event& event);

        void PushLayer(Layer* layer);
        void PushOverlay(Layer* layer);

        Window& GetWindow() { return *m_Window; }
        ImGuiLayer* GetImGuiLayer() { return m_ImGuiLayer; }
        const ApplicationSpecification& GetSpecification() const { return m_Specification; }

        static Application& Get() { return *s_Instance; }

    protected:
        virtual void OnInit() {}
        virtual void OnShutdown() {}

    private:
        bool OnWindowClose(WindowCloseEvent& event);
        bool OnWindowResize(WindowResizeEvent& event);

    private:
        ApplicationSpecification m_Specification;
        Scope<Window> m_Window;
        LayerStack m_LayerStack;
        ImGuiLayer* m_ImGuiLayer = nullptr;
        bool m_Running = true;
        bool m_Minimized = false;
        float m_LastFrameTime = 0.0f;

        static Application* s_Instance;
    };
}
