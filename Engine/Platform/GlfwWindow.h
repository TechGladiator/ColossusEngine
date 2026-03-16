#pragma once

#include "Engine/Platform/Window.h"

struct GLFWwindow;

namespace Colossus
{
    // GLFW-backed native window implementation used on desktop targets.
    class GlfwWindow final : public Window
    {
    public:
        explicit GlfwWindow(const WindowSpecification& specification);
        ~GlfwWindow() override;

        void PollEvents() override;
        void SwapBuffers() override;
        void SetEventCallback(const EventCallbackFn& callback) override;
        void SetVSync(bool enabled) override;
        bool IsVSync() const override;

        uint32_t GetWidth() const override;
        uint32_t GetHeight() const override;
        GLFWwindow* GetNativeWindow() const override;

    private:
        void Initialize(const WindowSpecification& specification);
        void Shutdown();

        // Mutable state mirrored from GLFW callbacks into engine-friendly data.
        struct WindowData
        {
            std::string Title;
            uint32_t Width = 0;
            uint32_t Height = 0;
            bool VSync = true;
            EventCallbackFn EventCallback;
        };

        GLFWwindow* m_Window = nullptr;
        WindowData m_Data;
    };
}
