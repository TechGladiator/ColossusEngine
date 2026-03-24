#include "Renderer/EditorCamera.h"

#include "Platform/Input.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include <algorithm>

namespace Colossus
{
    EditorCamera::EditorCamera(float fovDegrees, float aspectRatio, float nearClip, float farClip)
        : m_FOV(fovDegrees), m_AspectRatio(aspectRatio), m_NearClip(nearClip), m_FarClip(farClip)
    {
        UpdateProjection();
        UpdateView();
    }

    void EditorCamera::OnUpdate(Timestep timestep)
    {
        const glm::vec2 mousePosition {Input::GetMouseX(), Input::GetMouseY()};
        const glm::vec2 delta = (mousePosition - m_InitialMousePosition) * 0.003f;
        m_InitialMousePosition = mousePosition;

        if (Input::IsKeyPressed(GLFW_KEY_LEFT_ALT))
        {
            if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_MIDDLE))
            {
                MousePan(delta);
            }
            else if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
            {
                MouseRotate(delta);
            }
            else if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
            {
                MouseZoom(delta.y);
            }
        }
        else if (Input::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
        {
            const float moveSpeed = 6.0f * timestep.GetSeconds();
            MouseRotate(delta * 0.6f);

            if (Input::IsKeyPressed(GLFW_KEY_W))
            {
                m_FocalPoint += GetForwardDirection() * moveSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_S))
            {
                m_FocalPoint -= GetForwardDirection() * moveSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_A))
            {
                m_FocalPoint -= GetRightDirection() * moveSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_D))
            {
                m_FocalPoint += GetRightDirection() * moveSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_Q))
            {
                m_FocalPoint -= GetUpDirection() * moveSpeed;
            }
            if (Input::IsKeyPressed(GLFW_KEY_E))
            {
                m_FocalPoint += GetUpDirection() * moveSpeed;
            }
        }

        UpdateView();
    }

    void EditorCamera::OnEvent(Event& event)
    {
        EventDispatcher dispatcher(event);
        dispatcher.Dispatch<MouseScrolledEvent>([this](MouseScrolledEvent& scrolledEvent)
        {
            return OnMouseScrolled(scrolledEvent);
        });
    }

    void EditorCamera::SetViewportSize(float width, float height)
    {
        if (height <= 0.0f)
        {
            return;
        }

        m_AspectRatio = width / height;
        UpdateProjection();
    }

    bool EditorCamera::OnMouseScrolled(MouseScrolledEvent& event)
    {
        MouseZoom(event.GetYOffset() * 0.3f);
        UpdateView();
        return false;
    }

    void EditorCamera::UpdateProjection()
    {
        m_Projection = glm::perspective(glm::radians(m_FOV), m_AspectRatio, m_NearClip, m_FarClip);
    }

    void EditorCamera::UpdateView()
    {
        m_Position = CalculatePosition();

        const glm::quat orientation = GetOrientation();
        const glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_Position) * glm::toMat4(orientation);
        m_ViewMatrix = glm::inverse(transform);
    }

    void EditorCamera::MousePan(const glm::vec2& delta)
    {
        const auto [xSpeed, ySpeed] = PanSpeed();
        m_FocalPoint -= GetRightDirection() * delta.x * xSpeed * m_Distance;
        m_FocalPoint += GetUpDirection() * delta.y * ySpeed * m_Distance;
    }

    void EditorCamera::MouseRotate(const glm::vec2& delta)
    {
        const float yawSign = GetUpDirection().y < 0.0f ? -1.0f : 1.0f;
        m_Yaw += yawSign * delta.x * RotationSpeed();
        m_Pitch += delta.y * RotationSpeed();
    }

    void EditorCamera::MouseZoom(float delta)
    {
        m_Distance -= delta * ZoomSpeed();
        if (m_Distance < 1.0f)
        {
            m_FocalPoint += GetForwardDirection();
            m_Distance = 1.0f;
        }
    }

    glm::vec3 EditorCamera::CalculatePosition() const
    {
        return m_FocalPoint - GetForwardDirection() * m_Distance;
    }

    glm::quat EditorCamera::GetOrientation() const
    {
        return glm::quat(glm::vec3(-m_Pitch, -m_Yaw, 0.0f));
    }

    glm::vec3 EditorCamera::GetUpDirection() const
    {
        return glm::rotate(GetOrientation(), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    glm::vec3 EditorCamera::GetRightDirection() const
    {
        return glm::rotate(GetOrientation(), glm::vec3(1.0f, 0.0f, 0.0f));
    }

    glm::vec3 EditorCamera::GetForwardDirection() const
    {
        return glm::rotate(GetOrientation(), glm::vec3(0.0f, 0.0f, -1.0f));
    }

    std::pair<float, float> EditorCamera::PanSpeed() const
    {
        const float x = std::min(m_AspectRatio / 2.0f, 2.4f);
        const float xFactor = 0.0366f * (x * x) - 0.1778f * x + 0.3021f;
        const float y = std::min(1.0f / 2.0f, 2.4f);
        const float yFactor = 0.0366f * (y * y) - 0.1778f * y + 0.3021f;
        return {xFactor, yFactor};
    }

    float EditorCamera::RotationSpeed() const
    {
        return 0.8f;
    }

    float EditorCamera::ZoomSpeed() const
    {
        float distance = m_Distance * 0.2f;
        distance = std::max(distance, 0.0f);
        float speed = distance * distance;
        return std::min(speed, 100.0f);
    }
}
