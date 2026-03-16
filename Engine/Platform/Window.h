#pragma once

#include <functional>
#include <string>

#include "Engine/Core/Base.h"
#include "Engine/Core/Events.h"

struct GLFWwindow;

namespace Colossus
{
    // Platform-agnostic window creation and presentation settings.
    struct WindowSpecification
    {
        std::string Title = "Colossus Engine";
        uint32_t Width = 1600;
        uint32_t Height = 900;
        bool VSync = true;
    };

    // Abstract window interface implemented by platform backends.
    class Window
    {
    public:
        using EventCallbackFn = std::function<void(Event&)>;

        virtual ~Window() = default;

        virtual void PollEvents() = 0;
        virtual void SwapBuffers() = 0;
        virtual void SetEventCallback(const EventCallbackFn& callback) = 0;
        virtual void SetVSync(bool enabled) = 0;
        virtual bool IsVSync() const = 0;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
        virtual GLFWwindow* GetNativeWindow() const = 0;

        static Scope<Window> Create(const WindowSpecification& specification);
    };
}
