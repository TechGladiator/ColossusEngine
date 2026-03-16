#pragma once

#include <sstream>
#include <string>

namespace Colossus
{
    // Enumerates all engine event payload types currently dispatched.
    enum class EventType
    {
        None = 0,
        WindowClose,
        WindowResize,
        KeyPressed,
        KeyReleased,
        MouseButtonPressed,
        MouseButtonReleased,
        MouseMoved,
        MouseScrolled
    };

    // Base event interface consumed by application and layers.
    class Event
    {
    public:
        virtual ~Event() = default;

        bool Handled = false;

        virtual EventType GetEventType() const = 0;
        virtual const char* GetName() const = 0;
        virtual std::string ToString() const { return GetName(); }
    };

    // Type-safe helper for dispatching concrete events from a generic Event&.
    class EventDispatcher
    {
    public:
        explicit EventDispatcher(Event& event)
            : m_Event(event)
        {
        }

        template <typename TEvent, typename TFunction>
        bool Dispatch(const TFunction& function)
        {
            if (m_Event.GetEventType() == TEvent::GetStaticType())
            {
                m_Event.Handled |= function(static_cast<TEvent&>(m_Event));
                return true;
            }

            return false;
        }

    private:
        Event& m_Event;
    };

    // Signals that the active window requested shutdown.
    class WindowCloseEvent final : public Event
    {
    public:
        static EventType GetStaticType() { return EventType::WindowClose; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "WindowCloseEvent"; }
    };

    // Signals a size change for the active window framebuffer.
    class WindowResizeEvent final : public Event
    {
    public:
        WindowResizeEvent(unsigned int width, unsigned int height)
            : m_Width(width), m_Height(height)
        {
        }

        static EventType GetStaticType() { return EventType::WindowResize; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "WindowResizeEvent"; }

        unsigned int GetWidth() const { return m_Width; }
        unsigned int GetHeight() const { return m_Height; }

        std::string ToString() const override
        {
            std::stringstream stream;
            stream << GetName() << ": " << m_Width << ", " << m_Height;
            return stream.str();
        }

    private:
        unsigned int m_Width;
        unsigned int m_Height;
    };

    // Shared key event payload storing platform key code.
    class KeyEvent : public Event
    {
    public:
        int GetKeyCode() const { return m_KeyCode; }

    protected:
        explicit KeyEvent(int keyCode)
            : m_KeyCode(keyCode)
        {
        }

        int m_KeyCode;
    };

    // Key press event with repeat count metadata.
    class KeyPressedEvent final : public KeyEvent
    {
    public:
        KeyPressedEvent(int keyCode, int repeatCount)
            : KeyEvent(keyCode), m_RepeatCount(repeatCount)
        {
        }

        static EventType GetStaticType() { return EventType::KeyPressed; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "KeyPressedEvent"; }

        int GetRepeatCount() const { return m_RepeatCount; }

    private:
        int m_RepeatCount;
    };

    // Key release event with no repeat count.
    class KeyReleasedEvent final : public KeyEvent
    {
    public:
        explicit KeyReleasedEvent(int keyCode)
            : KeyEvent(keyCode)
        {
        }

        static EventType GetStaticType() { return EventType::KeyReleased; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "KeyReleasedEvent"; }
    };

    // Mouse move event with current cursor coordinates.
    class MouseMovedEvent final : public Event
    {
    public:
        MouseMovedEvent(float x, float y)
            : m_MouseX(x), m_MouseY(y)
        {
        }

        static EventType GetStaticType() { return EventType::MouseMoved; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "MouseMovedEvent"; }

        float GetX() const { return m_MouseX; }
        float GetY() const { return m_MouseY; }

    private:
        float m_MouseX;
        float m_MouseY;
    };

    // Mouse scroll event with X/Y wheel deltas.
    class MouseScrolledEvent final : public Event
    {
    public:
        MouseScrolledEvent(float xOffset, float yOffset)
            : m_XOffset(xOffset), m_YOffset(yOffset)
        {
        }

        static EventType GetStaticType() { return EventType::MouseScrolled; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "MouseScrolledEvent"; }

        float GetXOffset() const { return m_XOffset; }
        float GetYOffset() const { return m_YOffset; }

    private:
        float m_XOffset;
        float m_YOffset;
    };

    // Shared mouse-button payload storing button id.
    class MouseButtonEvent : public Event
    {
    public:
        int GetMouseButton() const { return m_Button; }

    protected:
        explicit MouseButtonEvent(int button)
            : m_Button(button)
        {
        }

        int m_Button;
    };

    // Mouse button press event.
    class MouseButtonPressedEvent final : public MouseButtonEvent
    {
    public:
        explicit MouseButtonPressedEvent(int button)
            : MouseButtonEvent(button)
        {
        }

        static EventType GetStaticType() { return EventType::MouseButtonPressed; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "MouseButtonPressedEvent"; }
    };

    // Mouse button release event.
    class MouseButtonReleasedEvent final : public MouseButtonEvent
    {
    public:
        explicit MouseButtonReleasedEvent(int button)
            : MouseButtonEvent(button)
        {
        }

        static EventType GetStaticType() { return EventType::MouseButtonReleased; }
        EventType GetEventType() const override { return GetStaticType(); }
        const char* GetName() const override { return "MouseButtonReleasedEvent"; }
    };
}
