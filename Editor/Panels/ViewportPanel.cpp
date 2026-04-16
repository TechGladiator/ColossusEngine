#include "Editor/Panels/ViewportPanel.h"

#include <cmath>

#include <imgui.h>

namespace Colossus::Editor
{
    namespace
    {
        constexpr const char* AssetPayloadType = "COLOSSUS_ASSET_HANDLE";
        constexpr float ToolOverlayPadding = 10.0f;
        constexpr float ToolOverlayInset = 12.0f;
        constexpr float ToolButtonSize = 30.0f;
        constexpr float ToolButtonSpacing = 6.0f;
        constexpr float ToolButtonRounding = 6.0f;

        ImVec2 operator+(const ImVec2& lhs, const ImVec2& rhs)
        {
            return { lhs.x + rhs.x, lhs.y + rhs.y };
        }

        ImVec2 operator-(const ImVec2& lhs, const ImVec2& rhs)
        {
            return { lhs.x - rhs.x, lhs.y - rhs.y };
        }

        ImVec2 operator*(const ImVec2& value, float scalar)
        {
            return { value.x * scalar, value.y * scalar };
        }

        ImVec2 Normalize(const ImVec2& value)
        {
            const float length = std::sqrt(value.x * value.x + value.y * value.y);
            if (length <= 0.0001f)
            {
                return { 0.0f, 0.0f };
            }

            return { value.x / length, value.y / length };
        }

        void DrawArrowHead(ImDrawList* drawList, const ImVec2& tip, const ImVec2& direction, float size, ImU32 color)
        {
            const ImVec2 forward = Normalize(direction);
            const ImVec2 side = { -forward.y, forward.x };
            const ImVec2 base = tip - forward * size;
            drawList->AddTriangleFilled(tip, base + side * (size * 0.55f), base - side * (size * 0.55f), color);
        }

        ImVec2 GetRectCenter(const ImVec2& min, const ImVec2& max)
        {
            return { (min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f };
        }

        float GetRectWidth(const ImVec2& min, const ImVec2& max)
        {
            return max.x - min.x;
        }

        void DrawSelectIcon(ImDrawList* drawList, const ImVec2& rectMin, const ImVec2& rectMax, ImU32 color)
        {
            const ImVec2 min = rectMin + ImVec2(7.0f, 5.0f);
            const ImVec2 max = rectMax - ImVec2(7.0f, 5.0f);
            ImVec2 points[7] = {
                { min.x, min.y },
                { min.x, max.y - 4.0f },
                { min.x + 4.0f, max.y - 8.0f },
                { min.x + 7.0f, max.y - 1.0f },
                { min.x + 10.0f, max.y - 2.5f },
                { min.x + 7.0f, max.y - 9.0f },
                { max.x, max.y - 9.0f }
            };

            drawList->AddConvexPolyFilled(points, IM_ARRAYSIZE(points), color);
        }

        void DrawTranslateIcon(ImDrawList* drawList, const ImVec2& rectMin, const ImVec2& rectMax, ImU32 color)
        {
            const ImVec2 center = GetRectCenter(rectMin, rectMax);
            const float extent = (GetRectWidth(rectMin, rectMax) * 0.5f) - 6.0f;
            const float thickness = 1.7f;

            drawList->AddLine({ center.x - extent, center.y }, { center.x + extent, center.y }, color, thickness);
            drawList->AddLine({ center.x, center.y - extent }, { center.x, center.y + extent }, color, thickness);

            DrawArrowHead(drawList, { center.x + extent, center.y }, { 1.0f, 0.0f }, 4.0f, color);
            DrawArrowHead(drawList, { center.x - extent, center.y }, { -1.0f, 0.0f }, 4.0f, color);
            DrawArrowHead(drawList, { center.x, center.y - extent }, { 0.0f, -1.0f }, 4.0f, color);
            DrawArrowHead(drawList, { center.x, center.y + extent }, { 0.0f, 1.0f }, 4.0f, color);
            drawList->AddCircleFilled(center, 2.0f, color);
        }

        void DrawRotateIcon(ImDrawList* drawList, const ImVec2& rectMin, const ImVec2& rectMax, ImU32 color)
        {
            const ImVec2 center = GetRectCenter(rectMin, rectMax);
            const float radius = (GetRectWidth(rectMin, rectMax) * 0.5f) - 6.0f;
            const float startAngle = 0.35f;
            const float endAngle = 5.45f;
            const float thickness = 1.8f;

            drawList->PathArcTo(center, radius, startAngle, endAngle, 32);
            drawList->PathStroke(color, false, thickness);

            const ImVec2 tip = {
                center.x + std::cos(endAngle) * radius,
                center.y + std::sin(endAngle) * radius
            };
            const ImVec2 tangent = {
                -std::sin(endAngle),
                std::cos(endAngle)
            };
            DrawArrowHead(drawList, tip, tangent, 5.0f, color);
        }

        void DrawScaleIcon(ImDrawList* drawList, const ImVec2& rectMin, const ImVec2& rectMax, ImU32 color)
        {
            const ImVec2 min = rectMin + ImVec2(7.0f, 7.0f);
            const ImVec2 max = rectMax - ImVec2(7.0f, 7.0f);
            const float thickness = 1.7f;

            drawList->AddRect(min, max, color, 3.0f, 0, thickness);
            drawList->AddLine({ min.x + 3.0f, max.y - 3.0f }, { max.x - 1.5f, min.y + 1.5f }, color, thickness);
            DrawArrowHead(drawList, { max.x - 1.5f, min.y + 1.5f }, { 1.0f, -1.0f }, 4.5f, color);
        }

        void DrawToolIcon(ImDrawList* drawList, ViewportTool tool, const ImVec2& rectMin, const ImVec2& rectMax, ImU32 color)
        {
            switch (tool)
            {
            case ViewportTool::Select:
                DrawSelectIcon(drawList, rectMin, rectMax, color);
                break;
            case ViewportTool::Translate:
                DrawTranslateIcon(drawList, rectMin, rectMax, color);
                break;
            case ViewportTool::Rotate:
                DrawRotateIcon(drawList, rectMin, rectMax, color);
                break;
            case ViewportTool::Scale:
                DrawScaleIcon(drawList, rectMin, rectMax, color);
                break;
            }
        }

        bool DrawToolButton(const char* id, ViewportTool tool, ViewportTool activeTool, const char* tooltip, bool enabled)
        {
            const bool active = tool == activeTool;
            const ImVec4 idleColor { 0.10f, 0.12f, 0.15f, 0.82f };
            const ImVec4 hoverColor { 0.18f, 0.22f, 0.27f, 0.95f };
            const ImVec4 activeColor { 0.19f, 0.38f, 0.60f, 0.96f };
            const ImVec4 activeHoverColor { 0.24f, 0.46f, 0.71f, 1.0f };

            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, ToolButtonRounding);
            ImGui::PushStyleColor(ImGuiCol_Button, active ? activeColor : idleColor);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, active ? activeHoverColor : hoverColor);
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, active ? activeHoverColor : hoverColor);

            if (!enabled)
            {
                ImGui::BeginDisabled();
            }

            const bool clicked = ImGui::Button(id, ImVec2(ToolButtonSize, ToolButtonSize));
            const ImVec2 rectMin = ImGui::GetItemRectMin();
            const ImVec2 rectMax = ImGui::GetItemRectMax();
            const ImU32 iconColor = ImGui::GetColorU32(enabled ? ImGuiCol_Text : ImGuiCol_TextDisabled);
            DrawToolIcon(ImGui::GetWindowDrawList(), tool, rectMin, rectMax, iconColor);

            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            {
                ImGui::SetTooltip("%s", tooltip);
            }

            if (!enabled)
            {
                ImGui::EndDisabled();
            }

            ImGui::PopStyleColor(3);
            ImGui::PopStyleVar();
            return clicked;
        }
    }

    ViewportResult ViewportPanel::OnImGuiRender(uint32_t textureId, ViewportTool activeTool, bool allowEditing)
    {
        ViewportResult result;
        ImGui::Begin("Viewport");

        m_DrawList = ImGui::GetWindowDrawList();
        m_IsFocused = ImGui::IsWindowFocused();
        m_IsHovered = ImGui::IsWindowHovered();
        m_IsContentHovered = false;

        const ImVec2 cursorPosition = ImGui::GetCursorPos();
        const ImVec2 windowPosition = ImGui::GetWindowPos();
        const ImVec2 availableRegion = ImGui::GetContentRegionAvail();
        m_Size = { availableRegion.x, availableRegion.y };
        m_Bounds[0] = { windowPosition.x + cursorPosition.x, windowPosition.y + cursorPosition.y };
        m_Bounds[1] = { m_Bounds[0].x + m_Size.x, m_Bounds[0].y + m_Size.y };

        ImGui::Image(reinterpret_cast<void*>(static_cast<uint64_t>(textureId)), availableRegion, ImVec2 { 0.0f, 1.0f }, ImVec2 { 1.0f, 0.0f });
        m_IsContentHovered = ImGui::IsItemHovered();
        if (ImGui::BeginDragDropTarget())
        {
            if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(AssetPayloadType))
            {
                result.DroppedAsset = UUID(*static_cast<const uint64_t*>(payload->Data));
            }
            ImGui::EndDragDropTarget();
        }

        if (availableRegion.x > 0.0f && availableRegion.y > 0.0f)
        {
            ImDrawList* drawList = ImGui::GetWindowDrawList();
            const ImVec2 overlayMin = {
                m_Bounds[0].x + ToolOverlayInset,
                m_Bounds[0].y + ToolOverlayInset
            };
            const ImVec2 overlayMax = {
                overlayMin.x + (ToolButtonSize * 4.0f) + (ToolButtonSpacing * 3.0f) + (ToolOverlayPadding * 2.0f),
                overlayMin.y + ToolButtonSize + (ToolOverlayPadding * 2.0f)
            };

            drawList->AddRectFilled(overlayMin, overlayMax, IM_COL32(12, 15, 19, 185), 8.0f);
            drawList->AddRect(overlayMin, overlayMax, IM_COL32(255, 255, 255, 28), 8.0f);

            ImGui::SetCursorScreenPos(overlayMin + ImVec2(ToolOverlayPadding, ToolOverlayPadding));
            if (DrawToolButton("##ViewportToolSelect", ViewportTool::Select, activeTool, "Select (Q)", allowEditing))
            {
                result.ToolChanged = true;
                result.RequestedTool = ViewportTool::Select;
            }
            ImGui::SameLine(0.0f, ToolButtonSpacing);
            if (DrawToolButton("##ViewportToolTranslate", ViewportTool::Translate, activeTool, "Translate (W)", allowEditing))
            {
                result.ToolChanged = true;
                result.RequestedTool = ViewportTool::Translate;
            }
            ImGui::SameLine(0.0f, ToolButtonSpacing);
            if (DrawToolButton("##ViewportToolRotate", ViewportTool::Rotate, activeTool, "Rotate (E)", allowEditing))
            {
                result.ToolChanged = true;
                result.RequestedTool = ViewportTool::Rotate;
            }
            ImGui::SameLine(0.0f, ToolButtonSpacing);
            if (DrawToolButton("##ViewportToolScale", ViewportTool::Scale, activeTool, "Scale (R)", allowEditing))
            {
                result.ToolChanged = true;
                result.RequestedTool = ViewportTool::Scale;
            }
        }

        ImGui::End();
        return result;
    }
}
