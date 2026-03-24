#include "Scene/SceneCamera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace Colossus
{
    SceneCamera::SceneCamera()
    {
        RecalculateProjection();
    }

    void SceneCamera::SetViewportSize(uint32_t width, uint32_t height)
    {
        if (height == 0)
        {
            return;
        }

        m_AspectRatio = static_cast<float>(width) / static_cast<float>(height);
        RecalculateProjection();
    }

    void SceneCamera::SetPerspective(float verticalFovDegrees, float nearClip, float farClip)
    {
        m_VerticalFOV = verticalFovDegrees;
        m_NearClip = nearClip;
        m_FarClip = farClip;
        RecalculateProjection();
    }

    void SceneCamera::RecalculateProjection()
    {
        m_Projection = glm::perspective(glm::radians(m_VerticalFOV), m_AspectRatio, m_NearClip, m_FarClip);
    }
}
