#pragma once

#include <string>

#include "Engine/Core/Base.h"
#include "Engine/Core/LayerStack.h"
#include "Engine/Platform/Window.h"

namespace Colossus
{
    // Startup options used by both the editor and the sandbox runtime.
    struct ApplicationSpecification
    {
        std::string Name = "Colossus Engine";
        uint32_t Width = 1600;
        uint32_t Height = 900;
    };

    // Owns the main loop, window lifecycle, event dispatch, and layer updates.
    class Application
    {
    public:
        explicit Application(const ApplicationSpecification& specification);
        virtual ~Application() = default;

        // Starts the engine main loop and updates all registered layers.
        void Run();
        // Requests the application to exit on the next frame.
        void Close();
        // Routes platform/window events to the layer stack.
        void OnEvent(Event& event);

        // Adds a standard layer (updated before overlays).
        void PushLayer(const std::shared_ptr<Layer>& layer);
        // Adds an overlay layer (typically UI and diagnostics).
        void PushOverlay(const std::shared_ptr<Layer>& overlay);

        Window& GetWindow() const { return *m_Window; }

        static Application& Get() { return *s_Instance; }

    protected:
        // Optional hook used by derived apps to begin an immediate-mode GUI frame.
        virtual bool BeginGuiFrame() { return false; }
        // Optional hook used by derived apps to end GUI rendering.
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
