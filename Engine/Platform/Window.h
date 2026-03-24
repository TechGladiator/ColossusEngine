#pragma once

#include "Core/Base.h"
#include "Core/Event.h"

#include <functional>
#include <string>

namespace Colossus
{
    struct WindowProps
    {
        std::string Title = "Colossus Engine";
        uint32_t Width = 1600;
        uint32_t Height = 900;
    };

    class Window
    {
    public:
        using EventCallbackFn = std::function<void(Event&)>;

        virtual ~Window() = default;

        virtual void OnUpdate() = 0;
        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
        virtual float GetTime() const = 0;

        virtual void SetEventCallback(const EventCallbackFn& callback) = 0;
        virtual void SetVSync(bool enabled) = 0;
        virtual bool IsVSync() const = 0;
        virtual void* GetNativeWindow() const = 0;

        static Scope<Window> Create(const WindowProps& props = {});
    };
}
