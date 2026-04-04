#include "Engine/Platform/GlfwWindow.h"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <stdexcept>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <yaml-cpp/yaml.h>

#ifdef _WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <windows.h>
#endif

#include "Engine/Core/Log.h"

namespace Colossus
{
    namespace
    {
        struct PersistedWindowState
        {
            int X = 0;
            int Y = 0;
            int Width = 0;
            int Height = 0;
            bool Maximized = false;
            bool HasBounds = false;
        };

        uint32_t s_GlfwWindowCount = 0;

        std::filesystem::path GetWindowStateDirectory()
        {
            return std::filesystem::path(COLOSSUS_PROJECT_ROOT) / "Saved" / "WindowState";
        }

        std::string SanitizeWindowStateFileStem(const std::string& title)
        {
            std::string sanitized;
            sanitized.reserve(title.size());

            for (const char character : title)
            {
                if (std::isalnum(static_cast<unsigned char>(character)) != 0)
                {
                    sanitized.push_back(character);
                }
                else if (sanitized.empty() || sanitized.back() != '_')
                {
                    sanitized.push_back('_');
                }
            }

            while (!sanitized.empty() && sanitized.back() == '_')
            {
                sanitized.pop_back();
            }

            if (sanitized.empty())
            {
                sanitized = "Window";
            }

            return sanitized;
        }

        std::filesystem::path GetWindowStatePath(const std::string& title)
        {
            return GetWindowStateDirectory() / (SanitizeWindowStateFileStem(title) + ".yaml");
        }

        PersistedWindowState LoadPersistedWindowState(const std::string& title)
        {
            const std::filesystem::path path = GetWindowStatePath(title);
            if (!std::filesystem::exists(path))
            {
                return {};
            }

            try
            {
                const YAML::Node root = YAML::LoadFile(path.string());
                PersistedWindowState state;
                state.X = root["X"].as<int>(0);
                state.Y = root["Y"].as<int>(0);
                state.Width = root["Width"].as<int>(0);
                state.Height = root["Height"].as<int>(0);
                state.Maximized = root["Maximized"].as<bool>(false);
                state.HasBounds = state.Width > 0 && state.Height > 0;
                return state;
            }
            catch (const std::exception& exception)
            {
                COLOSSUS_WARN("Failed to load window state from " + path.string() + ": " + exception.what());
                return {};
            }
        }

#ifdef _WIN32
        bool IsWindowRectVisibleOnAnyMonitor(const RECT& windowRect)
        {
            return MonitorFromRect(&windowRect, MONITOR_DEFAULTTONULL) != nullptr;
        }

        void ApplyWindowState(GLFWwindow* window, const PersistedWindowState& state)
        {
            if (!state.HasBounds)
            {
                return;
            }

            const RECT windowRect
            {
                state.X,
                state.Y,
                state.X + state.Width,
                state.Y + state.Height
            };

            if (!IsWindowRectVisibleOnAnyMonitor(windowRect))
            {
                return;
            }

            WINDOWPLACEMENT placement {};
            placement.length = sizeof(WINDOWPLACEMENT);
            placement.flags = 0;
            placement.showCmd = state.Maximized ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
            placement.rcNormalPosition = windowRect;

            const HWND nativeWindow = glfwGetWin32Window(window);
            SetWindowPlacement(nativeWindow, &placement);
        }

        PersistedWindowState QueryWindowState(GLFWwindow* window)
        {
            PersistedWindowState state;

            const HWND nativeWindow = glfwGetWin32Window(window);
            WINDOWPLACEMENT placement {};
            placement.length = sizeof(WINDOWPLACEMENT);
            if (GetWindowPlacement(nativeWindow, &placement) == 0)
            {
                return state;
            }

            const RECT& bounds = placement.rcNormalPosition;
            state.X = bounds.left;
            state.Y = bounds.top;
            state.Width = bounds.right - bounds.left;
            state.Height = bounds.bottom - bounds.top;
            state.Maximized = placement.showCmd == SW_SHOWMAXIMIZED;
            state.HasBounds = state.Width > 0 && state.Height > 0;
            return state;
        }
#endif

        void SavePersistedWindowState(const std::string& title, GLFWwindow* window)
        {
            PersistedWindowState state;

#ifdef _WIN32
            state = QueryWindowState(window);
#else
            glfwGetWindowPos(window, &state.X, &state.Y);
            glfwGetWindowSize(window, &state.Width, &state.Height);
            state.Maximized = false;
            state.HasBounds = state.Width > 0 && state.Height > 0;
#endif

            if (!state.HasBounds)
            {
                return;
            }

            const std::filesystem::path path = GetWindowStatePath(title);

            try
            {
                std::filesystem::create_directories(path.parent_path());

                YAML::Emitter out;
                out << YAML::BeginMap;
                out << YAML::Key << "X" << YAML::Value << state.X;
                out << YAML::Key << "Y" << YAML::Value << state.Y;
                out << YAML::Key << "Width" << YAML::Value << state.Width;
                out << YAML::Key << "Height" << YAML::Value << state.Height;
                out << YAML::Key << "Maximized" << YAML::Value << state.Maximized;
                out << YAML::EndMap;

                std::ofstream file(path, std::ios::out | std::ios::trunc);
                if (!file.is_open())
                {
                    COLOSSUS_WARN("Failed to open window state file for writing: " + path.string());
                    return;
                }

                file << out.c_str();
            }
            catch (const std::exception& exception)
            {
                COLOSSUS_WARN("Failed to save window state to " + path.string() + ": " + exception.what());
            }
        }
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
        const PersistedWindowState initialState = LoadPersistedWindowState(specification.Title);
        const uint32_t initialWidth = initialState.HasBounds ? static_cast<uint32_t>(initialState.Width) : specification.Width;
        const uint32_t initialHeight = initialState.HasBounds ? static_cast<uint32_t>(initialState.Height) : specification.Height;

        m_Data.Title = specification.Title;
        m_Data.Width = initialWidth;
        m_Data.Height = initialHeight;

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

        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        m_Window = glfwCreateWindow(static_cast<int>(initialWidth), static_cast<int>(initialHeight), m_Data.Title.c_str(), nullptr, nullptr);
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

#ifdef _WIN32
        ApplyWindowState(m_Window, initialState);
#endif
        glfwShowWindow(m_Window);

        COLOSSUS_INFO("Created window: " + specification.Title);
    }

    void GlfwWindow::Shutdown()
    {
        if (m_Window != nullptr)
        {
            SavePersistedWindowState(m_Data.Title, m_Window);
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
