#include <algorithm>

#include "Engine/Renderer/EditorCamera.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Engine/Platform/Input.h"

namespace Colossus
{
    EditorCamera::EditorCamera(float fieldOfView, float nearClip, float farClip)
        : m_FieldOfView(fieldOfView), m_NearClip(nearClip), m_FarClip(farClip)
    {
        RecalculateProjection();
        RecalculateView();
    }

    void EditorCamera::OnUpdate(Timestep timestep, bool canControl)
    {
        const glm::vec2 mouse = Input::GetMousePosition();
        glm::vec2 delta = (mouse - m_InitialMousePosition) * 0.003f;
        m_InitialMousePosition = mouse;

        if (!canControl)
        {
            return;
        }

        if (Input::IsKeyPressed(GLFW_KEY_LEFT_ALT))
        {
            if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
            {
                MouseRotate(delta);
            }
            else if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_MIDDLE))
            {
                MousePan(delta);
            }
            else if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
            {
                MouseZoom(delta.y * 12.0f);
            }
        }
        else if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
        {
            MouseRotate(delta * 1.35f);

            constexpr float speed = 6.0f;
            const float frameSpeed = speed * timestep.GetSeconds();

            if (Input::IsKeyPressed(GLFW_KEY_W))
            {
                m_Position += GetForwardDirection() * frameSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_S))
            {
                m_Position -= GetForwardDirection() * frameSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_A))
            {
                m_Position -= GetRightDirection() * frameSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_D))
            {
                m_Position += GetRightDirection() * frameSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_Q))
            {
                m_Position -= GetUpDirection() * frameSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_E))
            {
                m_Position += GetUpDirection() * frameSpeed;
            }

            m_FocalPoint = m_Position + GetForwardDirection() * m_Distance;
        }
        else
        {
            m_Position = m_FocalPoint - GetForwardDirection() * m_Distance;
        }

        RecalculateView();
    }

    void EditorCamera::OnEvent(Event& event)
    {
        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<MouseScrolledEvent>([this](MouseScrolledEvent& e) { return OnMouseScrolled(e); });
    }

    void EditorCamera::SetViewportSize(float width, float height)
    {
        if (width <= 0.0f || height <= 0.0f)
        {
            return;
        }

        m_AspectRatio = width / height;
        RecalculateProjection();
    }

    void EditorCamera::Focus(const glm::vec3& focalPoint, float distance)
    {
        m_FocalPoint = focalPoint;
        m_Distance = std::max(distance, 1.5f);
        RecalculateView();
    }

    glm::mat4 EditorCamera::GetViewMatrix() const
    {
        return m_ViewMatrix;
    }

    glm::mat4 EditorCamera::GetViewProjection() const
    {
        return m_Projection * m_ViewMatrix;
    }

    bool EditorCamera::OnMouseScrolled(MouseScrolledEvent& event)
    {
        MouseZoom(event.GetYOffset() * 0.75f);
        RecalculateView();
        return false;
    }

    void EditorCamera::MousePan(const glm::vec2& delta)
    {
        const float speed = 0.8f * m_Distance;
        m_FocalPoint += -GetRightDirection() * delta.x * speed;
        m_FocalPoint += GetUpDirection() * delta.y * speed;
    }

    void EditorCamera::MouseRotate(const glm::vec2& delta)
    {
        m_Yaw += delta.x;
        m_Pitch += delta.y;
    }

    void EditorCamera::MouseZoom(float delta)
    {
        m_Distance -= delta;
        m_Distance = std::max(m_Distance, 1.5f);
        m_Position = m_FocalPoint - GetForwardDirection() * m_Distance;
    }

    void EditorCamera::RecalculateProjection()
    {
        m_Projection = glm::perspective(glm::radians(m_FieldOfView), m_AspectRatio, m_NearClip, m_FarClip);
    }

    void EditorCamera::RecalculateView()
    {
        m_Position = m_FocalPoint - GetForwardDirection() * m_Distance;
        m_ViewMatrix = glm::lookAt(m_Position, m_FocalPoint, GetUpDirection());
    }

    glm::vec3 EditorCamera::GetUpDirection() const
    {
        return glm::quat(glm::vec3(-m_Pitch, -m_Yaw, 0.0f)) * glm::vec3(0.0f, 1.0f, 0.0f);
    }

    glm::vec3 EditorCamera::GetRightDirection() const
    {
        return glm::quat(glm::vec3(-m_Pitch, -m_Yaw, 0.0f)) * glm::vec3(1.0f, 0.0f, 0.0f);
    }

    glm::vec3 EditorCamera::GetForwardDirection() const
    {
        return glm::quat(glm::vec3(-m_Pitch, -m_Yaw, 0.0f)) * glm::vec3(0.0f, 0.0f, -1.0f);
    }
}
