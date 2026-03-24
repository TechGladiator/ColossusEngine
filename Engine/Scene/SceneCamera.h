#pragma once

#include <glm/glm.hpp>

#include <cstdint>

namespace Colossus
{
    class SceneCamera
    {
    public:
        SceneCamera();

        void SetViewportSize(uint32_t width, uint32_t height);
        void SetPerspective(float verticalFovDegrees, float nearClip, float farClip);

        const glm::mat4& GetProjection() const { return m_Projection; }
        float GetVerticalFOV() const { return m_VerticalFOV; }
        float GetNearClip() const { return m_NearClip; }
        float GetFarClip() const { return m_FarClip; }

    private:
        void RecalculateProjection();

    private:
        glm::mat4 m_Projection {1.0f};
        float m_VerticalFOV = 45.0f;
        float m_NearClip = 0.1f;
        float m_FarClip = 1000.0f;
        float m_AspectRatio = 1.778f;
    };
}
