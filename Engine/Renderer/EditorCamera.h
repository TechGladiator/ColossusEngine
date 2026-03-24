#pragma once

#include <glm/glm.hpp>

#include "Engine/Core/Events.h"
#include "Engine/Core/Timestep.h"

namespace Colossus
{
    // Orbit/fly hybrid camera used by the editor viewport.
    class EditorCamera
    {
    public:
        EditorCamera(float fieldOfView = 45.0f, float nearClip = 0.1f, float farClip = 1000.0f);

        void OnUpdate(Timestep timestep, bool canControl);
        void OnEvent(Event& event);

        void SetViewportSize(float width, float height);
        void Focus(const glm::vec3& focalPoint, float distance);

        const glm::mat4& GetProjection() const { return m_Projection; }
        glm::mat4 GetViewMatrix() const;
        glm::mat4 GetViewProjection() const;
        glm::vec3 GetPosition() const { return m_Position; }
        glm::vec3 GetForwardDirection() const;

    private:
        bool OnMouseScrolled(MouseScrolledEvent& event);

        void MousePan(const glm::vec2& delta);
        void MouseRotate(const glm::vec2& delta);
        void MouseZoom(float delta);
        void RecalculateProjection();
        void RecalculateView();

        glm::vec3 GetUpDirection() const;
        glm::vec3 GetRightDirection() const;

        float m_FieldOfView;
        float m_NearClip;
        float m_FarClip;
        float m_AspectRatio = 1.778f;

        glm::mat4 m_Projection { 1.0f };
        glm::mat4 m_ViewMatrix { 1.0f };

        glm::vec3 m_Position { 0.0f, 3.0f, 8.0f };
        glm::vec3 m_FocalPoint { 0.0f, 0.0f, 0.0f };
        glm::vec2 m_InitialMousePosition { 0.0f, 0.0f };

        float m_Distance = 8.0f;
        float m_Pitch = 0.35f;
        float m_Yaw = -0.55f;
    };
}
