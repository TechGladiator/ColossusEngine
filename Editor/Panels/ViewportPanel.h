#pragma once

#include <array>
#include <cstdint>

#include <glm/vec2.hpp>

#include "Engine/Utilities/UUID.h"

namespace Colossus::Editor
{
    struct ViewportResult
    {
        UUID DroppedAsset;
    };

    // Hosts the rendered framebuffer and reports viewport interaction state.
    class ViewportPanel
    {
    public:
        ViewportResult OnImGuiRender(uint32_t textureId);

        const glm::vec2& GetSize() const { return m_Size; }
        bool IsFocused() const { return m_IsFocused; }
        bool IsHovered() const { return m_IsHovered; }
        const std::array<glm::vec2, 2>& GetBounds() const { return m_Bounds; }

    private:
        glm::vec2 m_Size { 0.0f, 0.0f };
        std::array<glm::vec2, 2> m_Bounds {};
        bool m_IsFocused = false;
        bool m_IsHovered = false;
    };
}
