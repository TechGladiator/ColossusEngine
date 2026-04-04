#include "Editor/Panels/ViewportPanel.h"

#include <imgui.h>

namespace Colossus::Editor
{
    namespace
    {
        constexpr const char* AssetPayloadType = "COLOSSUS_ASSET_HANDLE";
    }

    ViewportResult ViewportPanel::OnImGuiRender(uint32_t textureId)
    {
        ViewportResult result;
        ImGui::Begin("Viewport");

        m_IsFocused = ImGui::IsWindowFocused();
        m_IsHovered = ImGui::IsWindowHovered();

        const ImVec2 cursorPosition = ImGui::GetCursorPos();
        const ImVec2 windowPosition = ImGui::GetWindowPos();
        const ImVec2 availableRegion = ImGui::GetContentRegionAvail();
        m_Size = { availableRegion.x, availableRegion.y };
        m_Bounds[0] = { windowPosition.x + cursorPosition.x, windowPosition.y + cursorPosition.y };
        m_Bounds[1] = { m_Bounds[0].x + m_Size.x, m_Bounds[0].y + m_Size.y };

        ImGui::Image(reinterpret_cast<void*>(static_cast<uint64_t>(textureId)), availableRegion, ImVec2 { 0.0f, 1.0f }, ImVec2 { 1.0f, 0.0f });
        if (ImGui::BeginDragDropTarget())
        {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(AssetPayloadType))
            {
                result.DroppedAsset = UUID(*static_cast<const uint64_t*>(payload->Data));
            }
            ImGui::EndDragDropTarget();
        }
        ImGui::End();
        return result;
    }
}
