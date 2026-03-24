#include "Core/Application.h"

#include "Core/ImGuiLayer.h"
#include "Core/Log.h"
#include "Platform/Window.h"

#include <glad/glad.h>

namespace Colossus
{
    Application* Application::s_Instance = nullptr;

    Application::Application(const ApplicationSpecification& specification)
        : m_Specification(specification)
    {
        COLOSSUS_ASSERT(s_Instance == nullptr, "Application already exists.");
        s_Instance = this;

        if (!m_Specification.WorkingDirectory.empty())
        {
            std::filesystem::current_path(m_Specification.WorkingDirectory);
        }

        Log::Init();
        COLOSSUS_CORE_INFO("Starting Colossus Engine.");

        m_Window = Window::Create({m_Specification.Name, m_Specification.Width, m_Specification.Height});
        m_Window->SetEventCallback(COLOSSUS_BIND_EVENT_FN(OnEvent));
        m_Window->SetVSync(m_Specification.VSync);

        if (m_Specification.EnableImGui)
        {
            m_ImGuiLayer = new ImGuiLayer();
            PushOverlay(m_ImGuiLayer);
        }

        OnInit();
    }

    Application::~Application()
    {
        OnShutdown();
    }

    void Application::Run()
    {
        while (m_Running)
        {
            const float time = m_Window->GetTime();
            const Timestep timestep(time - m_LastFrameTime);
            m_LastFrameTime = time;

            if (!m_Minimized)
            {
                for (Layer* layer : m_LayerStack)
                {
                    layer->OnUpdate(timestep);
                }
            }

            if (m_ImGuiLayer != nullptr)
            {
                m_ImGuiLayer->Begin();
                for (Layer* layer : m_LayerStack)
                {
                    layer->OnImGuiRender();
                }
                m_ImGuiLayer->End();
            }

            m_Window->OnUpdate();
        }
    }

    void Application::Close()
    {
        m_Running = false;
    }

    void Application::OnEvent(Event& event)
    {
        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<WindowCloseEvent>(COLOSSUS_BIND_EVENT_FN(OnWindowClose));
        dispatcher.Dispatch<WindowResizeEvent>(COLOSSUS_BIND_EVENT_FN(OnWindowResize));

        for (auto iterator = m_LayerStack.rbegin(); iterator != m_LayerStack.rend(); ++iterator)
        {
            (*iterator)->OnEvent(event);
            if (event.Handled)
            {
                break;
            }
        }
    }

    void Application::PushLayer(Layer* layer)
    {
        m_LayerStack.PushLayer(layer);
        layer->OnAttach();
    }

    void Application::PushOverlay(Layer* layer)
    {
        m_LayerStack.PushOverlay(layer);
        layer->OnAttach();
    }

    bool Application::OnWindowClose(WindowCloseEvent&)
    {
        m_Running = false;
        return true;
    }

    bool Application::OnWindowResize(WindowResizeEvent& event)
    {
        if (event.GetWidth() == 0 || event.GetHeight() == 0)
        {
            m_Minimized = true;
            return false;
        }

        m_Minimized = false;
        glViewport(0, 0, static_cast<int>(event.GetWidth()), static_cast<int>(event.GetHeight()));
        return false;
    }
}
