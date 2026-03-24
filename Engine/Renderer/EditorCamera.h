#pragma once

#include "Core/Event.h"
#include "Core/Timestep.h"

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace Colossus
{
    class EditorCamera
    {
    public:
        EditorCamera(float fovDegrees, float aspectRatio, float nearClip, float farClip);

        void OnUpdate(Timestep timestep);
        void OnEvent(Event& event);

        void SetViewportSize(float width, float height);

        const glm::mat4& GetViewMatrix() const { return m_ViewMatrix; }
        const glm::mat4& GetProjection() const { return m_Projection; }
        glm::mat4 GetViewProjection() const { return m_Projection * m_ViewMatrix; }
        const glm::vec3& GetPosition() const { return m_Position; }
        const glm::vec3& GetFocalPoint() const { return m_FocalPoint; }

    private:
        bool OnMouseScrolled(MouseScrolledEvent& event);
        void UpdateProjection();
        void UpdateView();

        void MousePan(const glm::vec2& delta);
        void MouseRotate(const glm::vec2& delta);
        void MouseZoom(float delta);

        glm::vec3 CalculatePosition() const;
        glm::quat GetOrientation() const;
        glm::vec3 GetUpDirection() const;
        glm::vec3 GetRightDirection() const;
        glm::vec3 GetForwardDirection() const;
        std::pair<float, float> PanSpeed() const;
        float RotationSpeed() const;
        float ZoomSpeed() const;

    private:
        glm::mat4 m_ViewMatrix {1.0f};
        glm::mat4 m_Projection {1.0f};
        glm::vec3 m_Position {0.0f, 3.0f, 8.0f};
        glm::vec3 m_FocalPoint {0.0f, 0.0f, 0.0f};
        glm::vec2 m_InitialMousePosition {0.0f};

        float m_FOV = 45.0f;
        float m_AspectRatio = 1.778f;
        float m_NearClip = 0.1f;
        float m_FarClip = 1000.0f;
        float m_Distance = 8.0f;
        float m_Pitch = 0.35f;
        float m_Yaw = 0.75f;
    };
}
