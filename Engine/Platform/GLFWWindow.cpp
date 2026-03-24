#include "Platform/GLFWWindow.h"

#include "Core/Event.h"
#include "Core/Log.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace Colossus
{
    namespace
    {
        bool s_GLFWInitialized = false;
    }

    static void GLFWErrorCallback(int error, const char* description)
    {
        COLOSSUS_CORE_ERROR("GLFW reported an error.");
        std::cerr << "GLFW error (" << error << "): " << description << std::endl;
    }

    Scope<Window> Window::Create(const WindowProps& props)
    {
        return CreateScope<GLFWWindow>(props);
    }

    GLFWWindow::GLFWWindow(const WindowProps& props)
    {
        Init(props);
    }

    GLFWWindow::~GLFWWindow()
    {
        Shutdown();
    }

    void GLFWWindow::Init(const WindowProps& props)
    {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;

        if (!s_GLFWInitialized)
        {
            glfwSetErrorCallback(GLFWErrorCallback);
            COLOSSUS_ASSERT(glfwInit() != 0, "Failed to initialize GLFW.");
            s_GLFWInitialized = true;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_Window = glfwCreateWindow(static_cast<int>(props.Width), static_cast<int>(props.Height), m_Data.Title.c_str(), nullptr, nullptr);
        COLOSSUS_ASSERT(m_Window != nullptr, "Failed to create GLFW window.");

        glfwMakeContextCurrent(m_Window);
        COLOSSUS_ASSERT(gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) != 0, "Failed to initialize GLAD.");

        glfwSetWindowUserPointer(m_Window, &m_Data);
        SetVSync(true);

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_CULL_FACE);

        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            WindowCloseEvent event;
            data.EventCallback(event);
        });

        glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* window, int width, int height)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            data.Width = static_cast<uint32_t>(width);
            data.Height = static_cast<uint32_t>(height);
            WindowResizeEvent event(data.Width, data.Height);
            data.EventCallback(event);
        });

        glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int, int action, int)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            if (action == GLFW_PRESS)
            {
                KeyPressedEvent event(key, false);
                data.EventCallback(event);
            }
            else if (action == GLFW_REPEAT)
            {
                KeyPressedEvent event(key, true);
                data.EventCallback(event);
            }
            else if (action == GLFW_RELEASE)
            {
                KeyReleasedEvent event(key);
                data.EventCallback(event);
            }
        });

        glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            if (action == GLFW_PRESS)
            {
                MouseButtonPressedEvent event(button);
                data.EventCallback(event);
            }
            else if (action == GLFW_RELEASE)
            {
                MouseButtonReleasedEvent event(button);
                data.EventCallback(event);
            }
        });

        glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            MouseScrolledEvent event(static_cast<float>(xOffset), static_cast<float>(yOffset));
            data.EventCallback(event);
        });

        glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPosition, double yPosition)
        {
            auto& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
            MouseMovedEvent event(static_cast<float>(xPosition), static_cast<float>(yPosition));
            data.EventCallback(event);
        });
    }

    void GLFWWindow::Shutdown()
    {
        glfwDestroyWindow(m_Window);
    }

    void GLFWWindow::OnUpdate()
    {
        glfwPollEvents();
        glfwSwapBuffers(m_Window);
    }

    float GLFWWindow::GetTime() const
    {
        return static_cast<float>(glfwGetTime());
    }

    void GLFWWindow::SetVSync(bool enabled)
    {
        glfwSwapInterval(enabled ? 1 : 0);
        m_Data.VSync = enabled;
    }
}
