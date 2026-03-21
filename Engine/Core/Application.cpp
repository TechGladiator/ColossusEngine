#include "Engine/Core/Application.h"

#include <GLFW/glfw3.h>

#include "Engine/Audio/AudioSystem.h"
#include "Engine/Core/Log.h"
#include "Engine/Physics/PhysicsSystem.h"
#include "Engine/Scripting/ScriptingSystem.h"

namespace Colossus
{
    Application::Application(const ApplicationSpecification& specification)
        : m_ModuleRegistry(*this)
    {
        s_Instance = this;
        Log::Initialize();

        m_ModuleRegistry.EmplaceModule<PhysicsSystem>();
        m_ModuleRegistry.EmplaceModule<AudioSystem>();
        m_ModuleRegistry.EmplaceModule<ScriptingSystem>();

        WindowSpecification windowSpec;
        windowSpec.Title = specification.Name;
        windowSpec.Width = specification.Width;
        windowSpec.Height = specification.Height;

        m_Window = Window::Create(windowSpec);
        m_Window->SetEventCallback([this](Event& event) { OnEvent(event); });
        m_ModuleRegistry.InitializeAll();
    }

    Application::~Application()
    {
        m_ModuleRegistry.ShutdownAll();
    }

    void Application::Run()
    {
        while (m_Running)
        {
            const float time = static_cast<float>(glfwGetTime());
            const Timestep timestep(time - m_LastFrameTime);
            m_LastFrameTime = time;

            m_Window->PollEvents();

            if (!m_Minimized)
            {
                m_ModuleRegistry.UpdateAll(timestep);

                for (const auto& layer : m_LayerStack)
                {
                    layer->OnUpdate(timestep);
                }
            }

            if (BeginGuiFrame())
            {
                RenderLayerGui();
                EndGuiFrame();
            }

            m_Window->SwapBuffers();
        }
    }

    void Application::Close()
    {
        m_Running = false;
    }

    void Application::OnEvent(Event& event)
    {
        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& e) { return OnWindowClose(e); });
        dispatcher.Dispatch<WindowResizeEvent>([this](WindowResizeEvent& e) { return OnWindowResize(e); });

        for (auto iterator = m_LayerStack.rbegin(); iterator != m_LayerStack.rend(); ++iterator)
        {
            (*iterator)->OnEvent(event);
            if (event.Handled)
            {
                break;
            }
        }
    }

    void Application::PushLayer(const std::shared_ptr<Layer>& layer)
    {
        m_LayerStack.PushLayer(layer);
    }

    void Application::PushOverlay(const std::shared_ptr<Layer>& overlay)
    {
        m_LayerStack.PushOverlay(overlay);
    }

    void Application::RenderLayerGui()
    {
        for (const auto& layer : m_LayerStack)
        {
            layer->OnImGuiRender();
        }
    }

    bool Application::OnWindowClose(WindowCloseEvent&)
    {
        m_Running = false;
        return true;
    }

    bool Application::OnWindowResize(WindowResizeEvent& event)
    {
        m_Minimized = event.GetWidth() == 0 || event.GetHeight() == 0;
        return false;
    }
}
