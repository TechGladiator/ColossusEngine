#pragma once

#include <array>
#include <cstdint>

#include <glm/vec2.hpp>

#include "Engine/Utilities/UUID.h"

struct ImDrawList;

namespace Colossus::Editor
{
    enum class ViewportTool
    {
        Select = 0,
        Translate,
        Rotate,
        Scale
    };

    struct ViewportResult
    {
        UUID DroppedAsset;
        bool ToolChanged = false;
        ViewportTool RequestedTool = ViewportTool::Select;
    };

    // Hosts the rendered framebuffer and reports viewport interaction state.
    class ViewportPanel
    {
    public:
        ViewportResult OnImGuiRender(uint32_t textureId, ViewportTool activeTool, bool allowEditing);

        const glm::vec2& GetSize() const { return m_Size; }
        bool IsFocused() const { return m_IsFocused; }
        bool IsHovered() const { return m_IsHovered; }
        bool IsContentHovered() const { return m_IsContentHovered; }
        const std::array<glm::vec2, 2>& GetBounds() const { return m_Bounds; }
        ImDrawList* GetDrawList() const { return m_DrawList; }

    private:
        glm::vec2 m_Size { 0.0f, 0.0f };
        std::array<glm::vec2, 2> m_Bounds {};
        ImDrawList* m_DrawList = nullptr;
        bool m_IsFocused = false;
        bool m_IsHovered = false;
        bool m_IsContentHovered = false;
    };
}
