#pragma once

#include <string>

#include "Engine/Core/Base.h"
#include "Engine/Core/LayerStack.h"
#include "Engine/Platform/Window.h"

namespace Colossus
{
    struct ApplicationSpecification
    {
        std::string Name = "Colossus Engine";
        uint32_t Width = 1600;
        uint32_t Height = 900;
    };

    class Application
    {
    public:
        explicit Application(const ApplicationSpecification& specification);
        virtual ~Application() = default;

        void Run();
        void Close();
        void OnEvent(Event& event);

        void PushLayer(const std::shared_ptr<Layer>& layer);
        void PushOverlay(const std::shared_ptr<Layer>& overlay);

        Window& GetWindow() const { return *m_Window; }

        static Application& Get() { return *s_Instance; }

    protected:
        virtual bool BeginGuiFrame() { return false; }
        virtual void EndGuiFrame() {}
        void RenderLayerGui();

    private:
        bool OnWindowClose(WindowCloseEvent&);
        bool OnWindowResize(WindowResizeEvent& event);

        inline static Application* s_Instance = nullptr;

        Scope<Window> m_Window;
        LayerStack m_LayerStack;
        bool m_Running = true;
        bool m_Minimized = false;
        float m_LastFrameTime = 0.0f;
    };
}
