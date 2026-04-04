#include "Engine/Platform/GlfwWindow.h"

#include <stdexcept>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Engine/Core/Log.h"

namespace Colossus
{
    namespace
    {
        uint32_t s_GlfwWindowCount = 0;
    }

    Scope<Window> Window::Create(const WindowSpecification& specification)
    {
        return CreateScope<GlfwWindow>(specification);
    }

    GlfwWindow::GlfwWindow(const WindowSpecification& specification)
    {
        Initialize(specification);
    }

    GlfwWindow::~GlfwWindow()
    {
        Shutdown();
    }

    void GlfwWindow::Initialize(const WindowSpecification& specification)
    {
        m_Data.Title = specification.Title;
        m_Data.Width = specification.Width;
        m_Data.Height = specification.Height;

        if (s_GlfwWindowCount == 0)
        {
            if (glfwInit() == GLFW_FALSE)
            {
                throw std::runtime_error("Failed to initialize GLFW.");
            }

            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        }

        m_Window = glfwCreateWindow(static_cast<int>(specification.Width), static_cast<int>(specification.Height), m_Data.Title.c_str(), nullptr, nullptr);
        if (m_Window == nullptr)
        {
            throw std::runtime_error("Failed to create GLFW window.");
        }

        ++s_GlfwWindowCount;

        glfwMakeContextCurrent(m_Window);

        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
        {
            throw std::runtime_error("Failed to initialize GLAD.");
        }

        glfwSetWindowUserPointer(m_Window, &m_Data);
        SetVSync(specification.VSync);

        glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* window, int width, int height)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            data.Width = static_cast<uint32_t>(width);
            data.Height = static_cast<uint32_t>(height);

            WindowResizeEvent event(static_cast<uint32_t>(width), static_cast<uint32_t>(height));
            if (data.EventCallback)
            {
                data.EventCallback(event);
            }
        });

        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            WindowCloseEvent event;
            if (data.EventCallback)
            {
                data.EventCallback(event);
            }
        });

        glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int, int action, int)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            switch (action)
            {
            case GLFW_PRESS:
            {
                KeyPressedEvent event(key, 0);
                if (data.EventCallback)
                {
                    data.EventCallback(event);
                }
                break;
            }
            case GLFW_RELEASE:
            {
                KeyReleasedEvent event(key);
                if (data.EventCallback)
                {
                    data.EventCallback(event);
                }
                break;
            }
            case GLFW_REPEAT:
            {
                KeyPressedEvent event(key, 1);
                if (data.EventCallback)
                {
                    data.EventCallback(event);
                }
                break;
            }
            default:
                break;
            }
        });

        glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            if (action == GLFW_PRESS)
            {
                MouseButtonPressedEvent event(button);
                if (data.EventCallback)
                {
                    data.EventCallback(event);
                }
            }
            else if (action == GLFW_RELEASE)
            {
                MouseButtonReleasedEvent event(button);
                if (data.EventCallback)
                {
                    data.EventCallback(event);
                }
            }
        });

        glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            MouseMovedEvent event(static_cast<float>(xPos), static_cast<float>(yPos));
            if (data.EventCallback)
            {
                data.EventCallback(event);
            }
        });

        glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            MouseScrolledEvent event(static_cast<float>(xOffset), static_cast<float>(yOffset));
            if (data.EventCallback)
            {
                data.EventCallback(event);
            }
        });

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);

        COLOSSUS_INFO("Created window: " + specification.Title);
    }

    void GlfwWindow::Shutdown()
    {
        if (m_Window != nullptr)
        {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
            --s_GlfwWindowCount;
        }

        if (s_GlfwWindowCount == 0)
        {
            glfwTerminate();
        }
    }

    void GlfwWindow::PollEvents()
    {
        glfwPollEvents();
    }

    void GlfwWindow::SwapBuffers()
    {
        glfwSwapBuffers(m_Window);
    }

    void GlfwWindow::SetEventCallback(const EventCallbackFn& callback)
    {
        m_Data.EventCallback = callback;
    }

    void GlfwWindow::SetVSync(bool enabled)
    {
        glfwSwapInterval(enabled ? 1 : 0);
        m_Data.VSync = enabled;
    }

    bool GlfwWindow::IsVSync() const
    {
        return m_Data.VSync;
    }

    uint32_t GlfwWindow::GetWidth() const
    {
        return m_Data.Width;
    }

    uint32_t GlfwWindow::GetHeight() const
    {
        return m_Data.Height;
    }

    GLFWwindow* GlfwWindow::GetNativeWindow() const
    {
        return m_Window;
    }
}
